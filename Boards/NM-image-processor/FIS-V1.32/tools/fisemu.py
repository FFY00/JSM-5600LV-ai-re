#!/usr/bin/env python3
"""Run the FIS CPU firmware (NM board, U28 + U31, V1.32) without the microscope.

The whole program runs in Unicorn, from the reset vector. Around it are simple models of:
  - the V50's interrupt controller, tick timer, serial port and DMA channel 0
  - the MB89352 SCSI controller, with a PC on the other side (Machine.scsi)
  - the RS485 bus, with other boards on it (Node): they run this same ROM's bus driver
    at another address, because the driver has the slave side in it too
  - the image, table and character memory behind the 80000 window (port 100)
Everything else reads 0, except port 150, which reads 80 (memory ready).

What it cannot show: real timing (one instruction is taken as 1 us), electrical faults,
and anything the NP board does with the values written to it.

Needs: python3 with unicorn.
"""
import heapq, os, sys
from unicorn import *
from unicorn.x86_const import *

HERE = os.path.dirname(os.path.abspath(__file__))
FW = os.path.join(HERE, '..', '..', '..', '..', 'Firmware', 'terminus', 'NM')
CHAR = 1042                     # one character at 9600 baud, in us


def rom():
    names = sorted(os.listdir(FW))
    a, b = (open(os.path.join(FW, next(n for n in names if u in n)), 'rb').read() for u in ('U28', 'U31'))
    r = bytearray(len(a) + len(b)); r[0::2] = a; r[1::2] = b
    return bytes(r)


class Uart:
    """The V50 serial port. Two bytes deep on the transmit side, like the 71051 it copies."""
    def __init__(s, bus): s.bus, s.mask, s.cmd, s.rx, s.hold, s.shift, s.de = bus, 3, 0, None, None, None, 0
    def write(s, v):
        if s.shift is None: s.start(v)
        else: s.hold = v
    def start(s, v):
        s.shift = [v, s.de]
        s.bus.at(CHAR, s.done)
    def done(s):
        v, ok = s.shift
        s.shift = None
        if ok and s.de: s.bus.deliver(s, v)
        if s.hold is not None:
            v, s.hold = s.hold, None
            s.start(v)
    def drive(s, v):
        s.de = v & 1
        if s.shift and not s.de: s.shift[1] = 0
    tx_int = property(lambda s: s.hold is None and not s.mask & 2 and s.cmd & 1)
    rx_int = property(lambda s: s.rx is not None)     # through pin SRDY and INTP6, not the mask


class Bus:
    def __init__(s): s.now, s.q, s.n, s.ports, s.log = 0, [], 0, [], []
    def at(s, dt, f): s.n += 1; heapq.heappush(s.q, (s.now + dt, s.n, f))
    def deliver(s, src, v):
        s.log.append((s.now, src.name, v))
        for p in s.ports:
            if p is not src and p.cmd & 4: p.rx = v
    def advance(s, t):
        while s.q and s.q[0][0] <= t:
            s.now, _, f = heapq.heappop(s.q); f()
        s.now = t


class Core:
    """A V50 with the serial port, shared by the full machine and the bus-only nodes."""
    def __init__(s, bus, name):
        s.bus, s.uart = bus, Uart(bus)
        s.uart.name = name; bus.ports.append(s.uart)
        s.imr = 0xff
        s.mu = mu = Uc(UC_ARCH_X86, UC_MODE_16)
        mu.mem_map(0, 0x100000); mu.mem_write(0xE0000, rom())
        mu.hook_add(UC_HOOK_INSN, lambda uc, p, n, v, u: s.out(p, n, v), None, 1, 0, UC_X86_INS_OUT)
        mu.hook_add(UC_HOOK_INSN, lambda uc, p, n, u: s.inp(p, n), None, 1, 0, UC_X86_INS_IN)
    def out(s, p, n, v):
        if p == 0xF810: s.uart.write(v)
        elif p == 0xF812: s.uart.cmd = v
        elif p == 0xF816: s.uart.mask = v
        elif p == 0xF802: s.imr = v
        elif p == 0x202: s.uart.drive(v)
        else: s.out2(p, n, v)
    def inp(s, p, n):
        if p == 0xF810:
            v, s.uart.rx = s.uart.rx, None
            return v or 0
        if p == 0xF812: return 0
        if p == 0xF816: return s.uart.mask
        if p == 0xF802: return s.imr
        return s.in2(p, n)
    def out2(s, p, n, v): pass
    def in2(s, p, n): return 0
    def r(s, a, n=1): return int.from_bytes(s.mu.mem_read(0x400 + a, n), 'little')
    def w(s, a, v, n=1): s.mu.mem_write(0x400 + a, v.to_bytes(n, 'little'))
    def push(s, v):
        sp = (s.mu.reg_read(UC_X86_REG_SP) - 2) & 0xffff
        s.mu.reg_write(UC_X86_REG_SP, sp)
        s.mu.mem_write(s.mu.reg_read(UC_X86_REG_SS) * 16 + sp, (v & 0xffff).to_bytes(2, 'little'))
    def jump(s, cs, ip): s.mu.reg_write(UC_X86_REG_CS, cs); s.mu.reg_write(UC_X86_REG_IP, ip)
    def pc(s): return s.mu.reg_read(UC_X86_REG_CS) * 16 + s.mu.reg_read(UC_X86_REG_IP)


class Node(Core):
    """Another board: only the bus driver runs, at its own address."""
    def __init__(s, bus, addr):
        super().__init__(bus, '%02X' % addr)
        s.addr, s.got, s.on = addr, [], True
        s.mu.reg_write(UC_X86_REG_SS, 0x40)
        s.call(0xF89A, 0xB, [addr])
    def call(s, cs, ip, args):
        s.mu.reg_write(UC_X86_REG_SP, 0x3c00)
        for a in reversed(args): s.push(a)
        s.push(0x0); s.push(0x500)
        s.jump(cs, ip); s.mu.emu_start(cs * 16 + ip, 0x500, count=100000)
        return s.mu.reg_read(UC_X86_REG_AX)
    def irq(s, cs, ip):
        s.mu.reg_write(UC_X86_REG_SP, 0x3c00)
        s.push(2); s.push(0); s.push(0x500)
        s.jump(cs, ip); s.mu.emu_start(cs * 16 + ip, 0x500, count=100000)
    def send(s, data):
        s.mu.mem_write(0x600, bytes(data))
        return s.call(0xF7F4, 0xA, [len(data), 0x600, 0]) & 0xff
    def step(s):
        if not s.on: s.uart.rx = None; return
        for _ in range(8):
            if s.uart.rx_int: s.irq(0xF83D, 0xA)
            elif s.uart.tx_int: s.irq(0xF804, 6)
            else: break
        while s.r(0x29FC) != s.r(0x2A87):          # read messages out of the receive ring
            i, n = s.r(0x29FC), 0
            n = s.r(0x2A00 + i)
            s.got.append(bytes(s.r(0x2A00 + (i + k) % 128) for k in range(1, n + 1)))
            s.w(0x29FC, (i + n + 1) % 128)


class Machine(Core):
    def __init__(s, nodes=(), scsi_id=4):
        super().__init__(Bus(), 'FIS')
        s.nodes = [Node(s.bus, a) for a in nodes]
        s.ports, s.io, s.trace = {0x150: 0x80, 0x200: ~scsi_id & 0xff}, [], False
        s.bank, s.banks = 0x80, {}
        s.sc, s.ints, s.ack, s.pctl, s.temp = None, 0, 0, 0, 0
        s.dma = {}
        s.tick, s.pend = 5000, set()
        s.loop = 0
        s.jump(0xFFFF, 0)
        s.now = 0
    # ports
    def out2(s, p, n, v):
        if s.trace: s.io.append((s.now, p, v))
        if p == 0x100: s.setbank(v)
        elif 0x120 <= p < 0x140: s.spc(p, v)
        elif 0xF820 <= p <= 0xF82F:
            s.dma[p] = v & 0xff
            if n == 2: s.dma[p + 1] = v >> 8
        else: s.ports[p] = v
    def in2(s, p, n):
        if p == 0x12A:
            if not s.sc: return 0
            return 8 | (s.pctl & 7) | (0x40 if s.ack else 0)
        if p == 0x128: return s.ints
        if p == 0x136: return s.temp
        if p == 0xF800: return 0
        return s.ports.get(p, 0)
    def setbank(s, v):
        if v == s.bank: return
        if s.bank != 0x80: s.banks[s.bank] = bytes(s.mu.mem_read(0x80000, 0x40000))
        s.bank = v
        if v != 0x80: s.mu.mem_write(0x80000, s.banks.get(v) or bytes(0x40000))
    # SCSI controller, target side
    def spc(s, p, v):
        c = s.sc
        if p == 0x130: s.pctl = v
        elif p == 0x128:
            s.ints &= ~v
        elif p == 0x136: s.temp = v
        elif p == 0x124 and c:
            ph = s.pctl & 7
            if v == 0xE0:
                if ph == 2: s.temp = c['cdb'].pop(0) if c['cdb'] else 0
                elif ph == 3: c['status'] = s.temp
                elif ph == 7: c['msg'] = s.temp
                s.ack = 1
            elif v == 0xC0: s.ack = 0
            elif v == 0x80:
                a = s.dma.get(0xF824, 0) | s.dma.get(0xF825, 0) << 8 | s.dma.get(0xF826, 0) << 16
                n = (s.dma.get(0xF822, 0) | s.dma.get(0xF823, 0) << 8) + 1
                if ph == 1: c['in'] += s.mu.mem_read(a, n)
                else:
                    d = c['out'][:n]; c['out'] = c['out'][n:]; c['took'] += len(d)
                    s.mu.mem_write(a, bytes(d) + bytes(n - len(d)))
                    if len(d) < n: c['short'] = n - len(d)
                s.ints |= 0x10
            elif v == 0 and 'status' in c: c['done'] = True
    # time
    def interrupt(s, vec):
        s.mu.reg_write(UC_X86_REG_EFLAGS, s.mu.reg_read(UC_X86_REG_EFLAGS))
        fl = s.mu.reg_read(UC_X86_REG_EFLAGS)
        s.push(fl); s.push(s.mu.reg_read(UC_X86_REG_CS)); s.push(s.mu.reg_read(UC_X86_REG_IP))
        s.mu.reg_write(UC_X86_REG_EFLAGS, fl & ~0x300)
        s.jump(s.r(vec * 4 - 0x400 + 2, 2), s.r(vec * 4 - 0x400, 2))
    def run(s, us, until=None):
        end = s.now + us
        while s.now < end:
            if s.mu.reg_read(UC_X86_REG_EFLAGS) & 0x200:
                for bit, on in ((0, 0 in s.pend), (1, s.uart.tx_int), (5, s.ints & 0x81), (6, s.uart.rx_int), (7, 7 in s.pend)):
                    if on and not s.imr >> bit & 1:
                        s.pend.discard(bit); s.interrupt(0xF8 + bit); break
            s.mu.emu_start(s.pc(), 0, count=100)
            s.now += 100
            if s.now // s.tick != (s.now - 100) // s.tick: s.pend.add(0)
            s.bus.advance(s.now)
            for n in s.nodes: n.step()
            if until and until(): return True
        return False
    def boot(s):
        if not s.run(60_000_000, lambda: s.pc() >> 4 >= 0xF000 and s.r(0x2A88) != 0): raise RuntimeError('no boot')
        return s
    def vblank(s): s.pend.add(7)
    def scsi(s, cdb, data=b'', wait=3_000_000):
        """One command from the PC. Returns (status, bytes read, bytes the FIS took)."""
        s.sc = c = {'cdb': list(cdb) + [0] * ((10 if cdb[0] >= 0xE0 else 6) - len(cdb)), 'out': bytes(data), 'in': b'', 'took': 0}
        s.ints |= 0x80
        s.run(wait, lambda: 'done' in c)
        s.sc = None
        return (c.get('status'), c['in'], c['took'])
    def regs(s, all=False):
        d = s.mu.mem_read(0x400 + 0x14B4, 142 * 4)
        return {d[i + 1]: d[i + 3] << 8 | d[i + 2]
                for i in range(0, 568, 4) if all or d[i]}
