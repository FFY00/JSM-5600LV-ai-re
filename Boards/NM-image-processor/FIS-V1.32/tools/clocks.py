#!/usr/bin/env python3
"""How long does the real V50 need? Counts clocks for the FIS program from NEC's own tables.

The emulator takes every instruction as 1 us. This tool adds up the clocks of each instruction that runs:
  - Clocks for even addresses: NEC, 16-bit V series instruction manual U11301EJ5V0UM00 (June 1997), table 2-8, column V50
  - Wait states: as the program sets them (ports FFF4 to FFF6). 0 for 00000-7FFFF and E0000-FFFFF, 1 for 80000-DFFFF and I/O
  - Refresh: one bus cycle of 4 clocks in every 152 (port FFF2)
  - Clock: 9.8304 MHz, half of the 19.6608 MHz oscillator (sheet 49; for the NM board an assumption)
Left out: waiting for the next instruction to be fetched, extra waits that the board asks for with READY,
and DMA. So the result is a lower limit. Use it as "at least this long".

  python3 -B clocks.py          V1.32, a list of commands
  python3 -B clocks.py 3.14     the same for V3.14
Needs: python3 with unicorn and capstone.
"""
import collections, os, sys
import capstone
from capstone import x86
from unicorn import UC_HOOK_CODE

MHZ, REFRESH = 9.8304, 152 / 148
MD = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_16); MD.detail = True
RMW = {'add', 'sub', 'adc', 'sbb', 'and', 'or', 'xor'}
SHIFT = {'shl', 'shr', 'sar', 'sal', 'rol', 'ror', 'rcl', 'rcr'}
# repeated string instructions: (start, per item, memory accesses per item)
REP = {'stos': (5, 4, 1), 'movs': (9, 8, 2), 'lods': (7, 9, 1), 'scas': (7, 10, 1), 'cmps': (7, 14, 2)}
FIXED = {'cbw': 2, 'cwde': 2, 'cdq': 5, 'cwd': 5, 'nop': 3, 'ret': 15, 'retf': 21, 'iret': 27, 'pushf': 6, 'popf': 8, 'cli': 2, 'sti': 2,
         'cld': 2, 'std': 2, 'clc': 2, 'stc': 2, 'cmc': 2, 'leave': 6, 'enter': 12, 'lahf': 2, 'sahf': 3, 'xlatb': 9, 'pusha': 33,
         'pushaw': 33, 'popa': 43, 'popaw': 43, 'hlt': 2, 'lea': 4, 'les': 17, 'lds': 17, 'int': 38}


def clocks(i, taken):
    """(clocks, memory accesses, I/O accesses) of one instruction. String instructions are counted per item."""
    m, ops = i.mnemonic.split()[-1], i.operands
    mem = [k for k, o in enumerate(ops) if o.type == x86.X86_OP_MEM]
    imm = [k for k, o in enumerate(ops) if o.type == x86.X86_OP_IMM]
    big = ops and ops[-1].size == 2
    if m[:4] in REP and m[4:] in ('b', 'w'):
        a, b, n = REP[m[:4]]
        return (b, n, 0) if i.prefix[0] in (0xF3, 0xF2) else (b + 3, n, 0)
    if m in ('ret', 'retf') and ops: return (20 if m == 'ret' else 24), 1, 0
    if m in FIXED: return FIXED[m], {'ret': 1, 'retf': 2, 'iret': 3, 'les': 2, 'lds': 2, 'leave': 1}.get(m, 0), 0
    if m == 'jmp': return ((19, 1, 0) if mem else (15, 0, 0) if len(i.bytes) == 5 else (12, 0, 0))
    if m == 'ljmp': return (26, 2, 0) if mem else (15, 0, 0)
    if m == 'call': return (23, 2, 0) if mem else (16, 1, 0)
    if m == 'lcall': return (31, 4, 0) if mem else (21, 2, 0)
    if m == 'loop' or m == 'jcxz': return (13 if taken else 5), 0, 0
    if m in ('loope', 'loopne'): return (14 if taken else 5), 0, 0
    if m[0] == 'j': return (14 if taken else 4), 0, 0
    if m == 'in': return (9 if imm else 8), 0, 1
    if m == 'out': return 8, 0, 1
    if m == 'push': return (15, 2, 0) if mem else (5 if imm else 6, 1, 0)
    if m == 'pop': return (16, 2, 0) if mem else (8, 1, 0)
    if m == 'mov':
        if not mem: return (4 if imm else 2), 0, 0
        if i.opcode[0] in (0xA0, 0xA1): return 10, 1, 0      # accumulator, fixed address
        if i.opcode[0] in (0xA2, 0xA3): return 9, 1, 0
        if mem == [0]: return (9 if imm else 7), 1, 0
        return 10, 1, 0
    if m == 'xchg': return (16, 2, 0) if mem else (3, 0, 0)
    if m in RMW: return ((15 if imm else 13), 2, 0) if mem == [0] else (10, 1, 0) if mem else ((4 if imm else 2), 0, 0)
    if m == 'cmp': return ((12 if imm else 10), 1, 0) if mem else ((4 if imm else 2), 0, 0)
    if m == 'test': return ((10 if imm else 9), 1, 0) if mem else ((4 if imm else 2), 0, 0)
    if m in ('inc', 'dec', 'neg', 'not'): return (13, 2, 0) if mem else (2, 0, 0)
    if m in SHIFT:
        n = ops[1].imm if imm else 4                       # shifts by CL: 4 places taken as typical
        if imm and n == 1: return (13, 2, 0) if mem else (6, 0, 0)
        return (16 + n, 2, 0) if mem else (7 + n, 0, 0)
    if m == 'mul': return ((35 if big else 27), 1, 0) if mem else ((30 if big else 22), 0, 0)
    if m == 'imul': return ((49 if big else 41), 1, 0) if mem else ((44 if big else 36), 0, 0)
    if m == 'div': return ((30 if big else 24), 1, 0) if mem else ((25 if big else 19), 0, 0)
    if m == 'idiv': return ((46 if big else 37), 1, 0) if mem else ((41 if big else 32), 0, 0)
    raise ValueError('no clocks for %s %s' % (i.mnemonic, i.op_str))


class Counter:
    """Attach to a Machine before it runs. Code that has already run is not seen by unicorn's hook."""
    def __init__(s, m):
        s.m, s.on, s.last, s.pairs = m, False, None, collections.Counter()
        m.mu.hook_add(UC_HOOK_CODE, s.hook)
    def hook(s, mu, a, n, u):
        if s.on:
            if s.last is not None: s.pairs[s.last, a] += 1
            s.last = a
    def result(s):
        """(instructions, clocks). Accesses to 80000-DFFFF are not in it: add one wait each."""
        n = c = 0
        cache = {}
        for (a, b), k in s.pairs.items():
            if a not in cache: cache[a] = next(MD.disasm(bytes(s.m.mu.mem_read(a, 8)), a & 0xffff, 1))
            i = cache[a]
            t, _, io = clocks(i, b != a + i.size)
            n += k; c += k * (t + io)
        return n, c * REFRESH


def main():
    here = os.path.dirname(os.path.abspath(__file__))
    new = '3.14' in sys.argv
    if new: sys.path.insert(0, os.path.join(here, '..', '..', '..', 'NP-image-memory', 'FIS-V3.14', 'tools'))
    import fisemu
    if new: import fisemu314 as E
    else: E = fisemu
    from unicorn import UC_HOOK_MEM_WRITE, UC_HOOK_MEM_READ
    m = E.Machine((0x21, 0x22, 0x24, 0x25)); k = Counter(m)
    win = [0]
    def touch(mu, access, a, size, v, u):
        if k.on: win[0] += 1
    for h in (UC_HOOK_MEM_WRITE, UC_HOOK_MEM_READ): m.mu.hook_add(h, touch, None, 0x80000, 0xDFFFF)
    m.boot(); m.run(2_000_000)
    print('%-34s %12s %10s %10s %8s' % ('Command', 'instructions', 'emulator', 'V50', 'us each'))
    for name, cdb, data in TESTS:
        k.pairs.clear(); k.last = None; win[0] = 0
        t = m.now; k.on = True; st = m.scsi(cdb, data); k.on = False
        n, c = k.result(); us = (c + win[0]) / MHZ
        print('%-34s %12d %7.1f ms %7.1f ms %8.2f   status %s' % (name, n, (m.now - t) / 1000, us / 1000, us / n, st[0]))
        m.run(50_000)
    k.pairs.clear(); k.last = None; win[0] = 0; k.on = True; m.run(1_000_000); k.on = False
    n, c = k.result()
    print('%-34s %12d %7.1f ms %7.1f ms %8.2f' % ('1 s of normal running', n, 1000, c / MHZ / 1000, c / MHZ / n))


TESTS = [('first command after power-on', [0], b''), ('00, test unit ready', [0], b''), ('02', [2], b''), ('12, name', [0x12, 0, 0, 0, 36], b''), ('D0, all values', [0xD0, 0, 0, 2, 0], b''),
         ('DE, version of FIS', [0xDE, 0x20, 0, 0, 16], b''), ('C2 00, scan mode 1', [0xC2, 0, 0, 0, 1], b''), ('C2 00, scan mode 4', [0xC2, 0, 0, 0, 4], b''),
         ('E0, 64 KB table', [0xE0, 0, 0, 0, 0, 0, 1, 0, 0, 0], bytes(65536))]

if __name__ == '__main__': main()
