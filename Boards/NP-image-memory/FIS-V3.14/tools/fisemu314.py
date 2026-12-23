#!/usr/bin/env python3
"""Run the FIS CPU firmware of Filipe's NP board (U20 + U21, V3.14) without the microscope.

Uses the V1.32 emulator (../../../NM-image-processor/FIS-V1.32/tools/fisemu.py) for the processor,
the RS485 bus and the memory window, and adds what is different on this board:
  - the uPD72611 SCSI controller at ports 122-128, as far as this program uses it
  - switch S1 at port 302 (default 2: only switch 2 OFF, as in Filipe's machine)
  - the addresses of this program's bus driver, so that other boards can be played by it
The two 64 KB dumps are joined to E0000-FFFFF. The program is in F0000-FFFFF, the rest is empty.

The SCSI model follows NEC's preliminary manual (February 1991) for the parts used here. It shows how the program decides, not how the
real chip reacts to faults. Limits otherwise as in fisemu.py.
"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.environ.get('OUTPUT_DIR') or os.path.join(HERE, *['..'] * 4)
sys.path.insert(0, os.path.join(OUT, 'Boards', 'NM-image-processor', 'FIS-V1.32', 'tools'))
import fisemu
from fisemu import *

FW = os.environ.get('FIS314_DUMPS') or os.path.join(OUT, 'Firmware', 'FFY00', 'NP')


def rom():
    names = sorted(os.listdir(FW))
    a, b = (open(os.path.join(FW, next(n for n in names if 'FIS' in n and 'NP-' + u in n)), 'rb').read() for u in ('U20', 'U21'))
    r = bytearray(len(a) + len(b)); r[0::2] = a; r[1::2] = b
    assert len(r) == 0x20000, 'U20 and U21 must have 64 KB each'
    return bytes(r)


fisemu.rom = rom


class Node(fisemu.Node):
    """Another board, played by this program's own bus driver."""
    INIT, SEND, SP = (0xFAEA, 8), (0xFAD3, 0xE), 0x6000
    def __init__(s, bus, addr):
        Core.__init__(s, bus, '%02X' % addr)
        s.addr, s.got, s.on = addr, [], True
        s.mu.reg_write(UC_X86_REG_SS, 0x40)
        s.call(*s.INIT, [addr])
    def call(s, cs, ip, args):
        s.mu.reg_write(UC_X86_REG_SP, s.SP)
        for a in reversed(args): s.push(a)
        s.push(0x0); s.push(0x500)
        s.jump(cs, ip); s.mu.emu_start(cs * 16 + ip, 0x500, count=100000)
        return s.mu.reg_read(UC_X86_REG_AX)
    def irq(s, vec):
        ip, cs = s.r(vec * 4 - 0x400, 2), s.r(vec * 4 - 0x3FE, 2)
        s.mu.reg_write(UC_X86_REG_SP, s.SP)
        s.push(2); s.push(0); s.push(0x500)
        s.jump(cs, ip); s.mu.emu_start(cs * 16 + ip, 0x500, count=100000)
    def send(s, data):
        s.mu.mem_write(0x600, bytes(data))
        return s.call(*s.SEND, [len(data), 0x600, 0]) & 0xff
    def step(s):
        if not s.on: s.uart.rx = None; return
        for _ in range(8):
            if s.uart.rx_int: s.irq(0xFE)
            elif s.uart.tx_int: s.irq(0xF9)
            else: break
        while s.r(0x4F7D) != s.r(0x4F7E):
            i = s.r(0x4F7D); n = s.r(0x4EF6 + i)
            s.got.append(bytes(s.r(0x4EF6 + (i + k) % 128) for k in range(1, n + 1)))
            s.w(0x4F7D, (i + n + 1) % 128)


class Machine(fisemu.Machine):
    REGS, COUNT = 0x4C86, 152
    def __init__(s, nodes=(), scsi_id=4, s1=2):
        super().__init__((), scsi_id)
        s.nodes = [Node(s.bus, a) for a in nodes]
        s.ports[0x302] = s1; s.ports[0x304] = 9
        s.idx, s.creg, s.irqs, s.armed, s.busy = 0, bytearray(64), [], False, False
        s.serial, s.conn = bytearray(), False
    def out2(s, p, n, v):
        if p == 0x140: s.serial.append(v)
        super().out2(p, n, v)
    def in2(s, p, n):
        if p == 0x122: return 0x80 if s.busy or s.armed else 0
        if p == 0x142: return 1
        if p == 0x124: return s.creg[s.idx]
        if p in (0x126, 0x127, 0x128):
            c = s.irqs[0] if s.irqs else (0, 0, 0)
            v = c[p - 0x126]
            if p == 0x126 and s.irqs: s.irqs.pop(0); s.ints = 0x80 if s.irqs else 0
            return v
        return super().in2(p, n)
    def raise_irq(s, main, phase=0, extra=0): s.irqs.append((main, phase, extra)); s.ints = 0x80
    def spc(s, p, v):
        c = s.sc
        if p == 0x123: s.idx = v & 63
        elif p == 0x124: s.creg[s.idx] = v
        elif p == 0x127:
            if s.busy or s.armed: return                    # commands are ignored while the chip is busy
            if v == 0x30: s.armed = True
            elif not s.conn: s.raise_irq(0, 0x10)           # not connected: 'invalid command'
            elif v in (0x28, 0x29) and c:
                a = s.dma.get(0xF824, 0) | s.dma.get(0xF825, 0) << 8 | s.dma.get(0xF826, 0) << 16
                n = s.creg[0x11] | s.creg[0x12] << 8 | s.creg[0x13] << 16
                n = min(n, (s.dma.get(0xF822, 0) | s.dma.get(0xF823, 0) << 8) + 1) if n else 0
                if c.get('abort'): s.busy = True; return
                if v == 0x29: c['in'] += s.mu.mem_read(a, n)
                else:
                    d = c['out'][:n]; c['out'] = c['out'][n:]; c['took'] += len(d)
                    s.mu.mem_write(a, bytes(d) + bytes(n - len(d)))
                    if len(d) < n: c['short'] = n - len(d)
            elif v == 0x31 and c:
                c['status'], c['msg'], c['done'], c['t'] = s.creg[0], s.creg[3], True, s.now
                s.conn = False
                s.raise_irq(0xA3)
    def boot(s):
        if not s.run(60_000_000, lambda: s.pc() >> 4 >= 0xF000 and s.r(0x4F7C) != 0): raise RuntimeError('no boot')
        return s
    def bus_reset(s): s.busy = s.armed = s.conn = False; s.raise_irq(0, 0x81)
    def begin(s, cdb, data=b'', **k):
        """Start a command. The CDB is in the chip's registers before the program is told."""
        cdb = list(cdb) + [0] * ((10 if cdb[0] >= 0xE0 else 6) - len(cdb))
        s.sc = dict(cdb=cdb, out=bytes(data), took=0, t0=s.now, **k); s.sc['in'] = b''
        s.creg[4:4 + len(cdb)] = bytes(cdb)
        if s.armed: s.armed, s.conn = False, True; s.raise_irq(0x73)
        return s.sc
    def scsi(s, cdb, data=b'', wait=3_000_000):
        c = s.begin(cdb, data)
        s.run(wait, lambda: 'done' in c)
        s.sc = None
        s.run(1000)
        return (c.get('status'), c['in'], c['took'])
    def regs(s, all=False):
        d = s.mu.mem_read(0x400 + s.REGS, s.COUNT * 4)
        return {d[i + 1]: d[i + 3] << 8 | d[i + 2] for i in range(0, len(d), 4) if all or d[i]}
