#!/usr/bin/env python3
"""Runs the start-up code of a V50 program and saves the memory it leaves.

  v50boot.py [--until SEG:OFF] [--in PORT=VALUE ...] [--max N] JOINED.bin OUT.ram

The image must end at FFFFF. Run it from the reset vector until SEG:OFF is reached, or for
N million instructions (default 30). OUT.ram is memory from address 0 up to the ROM, for
v50dis.py --ram. It gives the disassembler the initialised variables and strings.

Inputs read 0 unless --in gives a value (hex). Interrupts never happen. A program that waits
for hardware gets stuck: the last address is printed, so --in can be set to let it pass.
Choose --until just before the main program is called, so only initial values are saved.

Needs the Python package unicorn.
"""
import argparse
from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_INSN, UC_HOOK_MEM_INVALID, UcError
from unicorn.x86_const import (UC_X86_INS_IN, UC_X86_INS_OUT, UC_X86_REG_CS, UC_X86_REG_IP, UC_X86_REG_DS, UC_X86_REG_SS)


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('--until', default='')
    p.add_argument('--in', dest='inp', action='append', default=[])
    p.add_argument('--max', type=float, default=30)
    p.add_argument('rom'); p.add_argument('out')
    a = p.parse_args()
    rom = open(a.rom, 'rb').read()
    base = 0x100000 - len(rom)
    given = {int(x.split('=')[0], 16): int(x.split('=')[1], 16) for x in a.inp}
    until = sum(int(v, 16) * m for v, m in zip(a.until.split(':'), (16, 1))) if a.until else 0
    mu = Uc(UC_ARCH_X86, UC_MODE_16)
    mu.mem_map(0, 0x100000); mu.mem_write(base, rom)
    outs = []
    mu.hook_add(UC_HOOK_INSN, lambda uc, port, n, v, u: outs.append((port, v)), None, 1, 0, UC_X86_INS_OUT)
    mu.hook_add(UC_HOOK_INSN, lambda uc, port, n, u: given.get(port, 0), None, 1, 0, UC_X86_INS_IN)
    mu.hook_add(UC_HOOK_MEM_INVALID, lambda uc, t, addr, n, v, u: print('access outside memory:', hex(addr)) and False)
    mu.reg_write(UC_X86_REG_CS, 0xFFFF)
    try: mu.emu_start(0xFFFF0, until, count=int(a.max * 1e6))
    except UcError as e: print('stopped:', e)
    r = lambda x: mu.reg_read(x)
    pc = r(UC_X86_REG_CS) * 16 + r(UC_X86_REG_IP)
    print('ended at %04X:%04X%s, DS=%04X SS=%04X, %d port writes' % (r(UC_X86_REG_CS), r(UC_X86_REG_IP),
          ' (as asked)' if pc == until else '', r(UC_X86_REG_DS), r(UC_X86_REG_SS), len(outs)))
    print(' '.join('%X=%X' % o for o in outs[:60]) + (' ...' if len(outs) > 60 else ''))
    open(a.out, 'wb').write(bytes(mu.mem_read(0, base)))


if __name__ == '__main__': main()
