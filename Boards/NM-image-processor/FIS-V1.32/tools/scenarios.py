#!/usr/bin/env python3
"""Situations played through with the FIS CPU firmware in fisemu.py.

  scenarios.py            run all, several at a time
  scenarios.py NAME ...   run these

Bus traffic is printed as bytes. Bytes sent by another board have its address in front (25>FA).
"""
import subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from fisemu import Machine

FIXED = [0x22, 0x24, 0x21, 0x25]          # EOS, HT, AUTO, EVAC
P = lambda *a: print(*a, flush=True)


def up(nodes=FIXED, wait=4_000_000):
    m = Machine(nodes).boot(); m.run(wait); return m
def text(m, a, b=None): return ' '.join(('' if n == 'FIS' else n + '>') + '%02X' % v for _, n, v in m.bus.log[a:b])
def node(m, a): return next(n for n in m.nodes if n.addr == a)
def pc_send(m, *b): return m.scsi([0xC0, 0, 0, 0, len(b) + 1, 0], bytes(b) + b'\0')[0]
def new_values(m):
    r = m.scsi([0xD0, 0, 0, 0, 142, 0])[1]
    return ' '.join('%02X=%04X' % (r[i + 1], r[i + 2] | r[i + 3] << 8) for i in range(0, 568, 4) if r[i]) or 'none'
def frames(m, t0):
    out, cur = [], None
    for t, n, v in m.bus.log:
        if t < t0: continue
        if v == 0xF1: cur = (t, n, [])
        elif cur and n == cur[1]:
            d = cur[2]
            if v or d: d.append(v)
            if d and len(d) == d[0] + 2: out.append('%.2f s %s sends %s' % ((t - t0) / 1e6, n, bytes(d[1:-1]).hex())); cur = None
        elif cur: cur = None
    return '; '.join(out) or 'no messages'


def reset(m):
    from unicorn.x86_const import UC_X86_REG_EFLAGS
    m.mu.reg_write(UC_X86_REG_EFLAGS, 2); m.jump(0xFFFF, 0); m.imr = 0xFF; m.uart.mask = 3; m.uart.cmd = 0; m.uart.drive(0)
    m.w(0x2A88, 0); m.run(9_000_000)


def bus_start():
    m = up(FIXED + [0x31])
    i = next(k for k, x in enumerate(m.bus.log) if x[2] == 0xFD)
    P('last part of the search and first rounds:', text(m, i - 6, i + 34))
    P('node list:', bytes(m.mu.mem_read(0x400 + 0x29D6, 7)).hex(' '))
    t = [a for a, n, v in m.bus.log if n == 'FIS' and v == 0x31][-10:]
    P('one token round: %.0f ms' % ((t[-1] - t[0]) / 9000))
def missing(a):
    m = up([x for x in FIXED + [0x31] if x != a])
    P('traffic:', text(m, -24)); pc_send(m, 0x42, 1); m.nodes[-1].send([0x63, 1]); m.run(1_000_000)
    P('messages that arrived anywhere:', sum(len(n.got) for n in m.nodes), '| new values:', new_values(m))
def missing_22(): missing(0x22)
def missing_24(): missing(0x24)
def missing_21(): missing(0x21)
def missing_25(): missing(0x25)
def optional_dies():
    m = up(FIXED + [0x31]); node(m, 0x31).on = False; t = m.now; m.run(6_000_000)
    P('new search after %.2f s' % ((next(a for a, n, v in m.bus.log if a > t and n == 'FIS' and v == 0xFB) - t) / 1e6))
    P('6 s later:', text(m, -24)); pc_send(m, 0x42, 1); m.run(500_000)
    P('messages that arrived anywhere:', sum(len(n.got) for n in m.nodes))
    reset(m); P('after a reset of FIS, 31 still off:', text(m, -12))
def restart_order():
    m = up(); n = node(m, 0x25); n.on = False; i = len(m.bus.log); m.run(2_500_000)
    P('after 25 falls silent:', text(m, i))
def optional_late():
    m = Machine(FIXED + [0x31]).boot(); n = node(m, 0x31); n.on = False; m.run(4_000_000)
    n.on = True; m.run(4_000_000); P('31 switched on late:', text(m, -12))
    k = node(m, 0x22); k.on = False; m.run(1_500_000); k.on = True; m.run(6_000_000)
    P('after a pause of 22:', text(m, -12))
def back_again():
    m = up(); n = node(m, 0x25); n.on = False; m.run(5_000_000); n.on = True; t = m.now; m.run(4_000_000)
    P('bus running %.2f s after 25 answers again' % ((next(a for a, s, v in m.bus.log if a > t and s == 'FIS' and v == 0xFD) - t) / 1e6))
    P(text(m, -12))
def damaged_frame():
    m = up(); real, hit = m.bus.deliver, []
    def noisy(src, v):
        if src.name == '25' and v == 0x64 and not hit: hit.append(1); v = 0x65
        real(src, v)
    m.bus.deliver = noisy; i = len(m.bus.log); node(m, 0x25).send([0x64, 0x25]); m.run(1_500_000)
    P(text(m, i, i + 64)); P('new values:', new_values(m))
def dies_talking():
    """A board loses power in the middle of its own message."""
    for who in (0x25, 0x31):
        m = up(FIXED + [0x31]); n, real = node(m, who), m.bus.deliver
        def cut(src, v):
            real(src, v)
            if src is n.uart and v == 0x64: n.on = False; n.uart.mask |= 2; n.uart.hold = None
        m.bus.deliver = cut; n.send([0x64, 0x25]); m.run(4_000_000)
        P('%02X dies:' % who, text(m, -9)); P('  bytes in the last 3 s:', sum(x[0] > m.now - 3_000_000 for x in m.bus.log))
def short_frame():
    m = up(); real, last = m.bus.deliver, {}
    def h8(src, v):                                      # the H8 boards leave out the 00 after F1
        if src.name != 'FIS' and last.get(src.name) == 0xF1 and v == 0: last[src.name] = 0; return
        last[src.name] = v; real(src, v)
    m.bus.deliver = h8; i = len(m.bus.log); node(m, 0x25).send([0x63, 1]); m.run(60_000)
    P(text(m, i, i + 16)); P('new values:', new_values(m))
def queue_full():
    m = up([0x22, 0x24, 0x21]); P('status of 50 sends while EVAC is missing:', *[pc_send(m, 0x42, 1) for _ in range(50)])
    P('the PC still gets an answer:', m.scsi([0x12, 0, 0, 0, 36, 0])[1][8:].decode())
def evac_no_pc():
    m = up(); t = m.now; node(m, 0x25).send([0x42, 0x80]); m.run(1_500_000); P(frames(m, t)); P('new values:', new_values(m))
def evac_with_pc():
    m = up(); t = m.now; node(m, 0x25).send([0x42, 0x80])
    for _ in range(6): m.run(200_000); m.scsi([2])
    P(frames(m, t)); P('new values:', new_values(m))
def pc_stops():
    m = up(); t = m.now; pc_send(m, 0x77, 0xE0); m.run(6_000_000); P(frames(m, t))
def pc_polls_once():
    m = up(); t = m.now; pc_send(m, 0x77, 0xE0); m.run(1_000_000); m.scsi([2]); m.run(6_000_000); P(frames(m, t))
def polling():
    m = up(); rs = lambda: m.scsi([3, 0, 0, 0, 18, 0])[1]
    for what in ('after power-on', 'again', 'after a message', 'after reading the values'):
        if what == 'after a message': node(m, 0x22).send([0x8D, 5]); m.run(200_000)
        if what == 'after reading the values': P('read: ', new_values(m))
        s = m.scsi([2])[0]; q = rs(); P('%-25s status %d, key %X, code %02X' % (what, s, q[2], q[12]))
def newer_commands():
    m = up(); t = m.now
    for c, d in (([0xFA, 0, 0, 0, 0, 0, 0, 0, 6, 0], b'\1\1\0\2\x42\1'), ([0xD1], b''), ([0xC1, 0, 0, 0, 2, 0], b'\1\2')):
        P('%02X: status %d, read %d bytes, took %d of %d' % ((c[0],) + (lambda r: (r[0], len(r[1]), r[2]))(m.scsi(c, d)) + (len(d),)))
    m.run(500_000); P(frames(m, t))
def versions():
    m = up(); node(m, 0x25).send([0xEF, 0x25, 2, 0, 1, 0x99, 5, 0x20]); m.run(200_000)
    for i in (0, 5): P(m.scsi([0xDE, i, 0, 0, 24, 0])[1].decode())
    P('CC 80:', m.scsi([0xCC, 0x80, 0, 0, 4, 0])[1].hex(), ' CC 81:', m.scsi([0xCC, 0x81, 0, 0, 4, 0])[1].hex())
def ports():
    m = up(); m.ports[0x200] = 0x5B; P('read 200:', m.scsi([0xDC, 0, 2, 0, 2, 0])[1].hex())
    m.trace = True; m.scsi([0xDD, 0, 2, 0x1A, 2, 0], [0x77, 0]); P('writes to 21A:', ['%02X' % v for _, p, v in m.io if p == 0x21A])
def images():
    m = up(); d = bytes(range(16)); m.scsi([0xEA, 0, 0, 4, 0, 16, 0, 0, 16, 0], d)
    P('written and read back:', m.scsi([0xE8, 0, 0, 4, 0, 16, 0, 0, 16, 0])[1] == d)
    P('test picture:', m.scsi([0xD2, 0])[0], m.scsi([0xE8, 0, 0, 0, 0, 0, 0, 0, 16, 0])[1].hex())
def scan_modes():
    m = up()
    for hz in (50, 60):
        node(m, 0x25).send([0x57, 2 if hz == 50 else 4]); m.run(200_000)
        for k in range(14):
            m.io, m.trace = [], True; m.scsi([0xC2, 0, 0, 0, k, 0]); m.trace = False
            o = {p: v for _, p, v in m.io if p in (0x216, 0x218)}
            P('%d Hz mode %2d: 218=%02X 216=%02X' % (hz, k, o[0x218], o[0x216]))
def abort():
    m = up(); m.sc = {'cdb': [0x12, 0, 0], 'out': b'', 'in': b'', 'took': 0}; m.ints |= 0x80
    m.run(100_000, lambda: not m.sc['cdb']); m.sc, m.ack = None, 0
    m.run(2_000_000); P('waiting at %05X' % m.pc()); i = len(m.bus.log); node(m, 0x22).send([0x8D, 5]); m.run(500_000)
    P('bus bytes in 0.5 s:', len(m.bus.log) - i, '| value of 50 taken in:', m.r(0x14B4 + 4 * 35, 4) != 0 or 50 in m.regs())
    m.ints |= 1; m.run(200_000); P('after a SCSI bus reset: %05X, inquiry:' % m.pc(), m.scsi([0x12, 0, 0, 0, 36, 0], wait=1_000_000)[0])
def np_not_ready():
    m = Machine(FIXED); m.ports[0x150] = 0; m.run(9_000_000)
    P('waiting at %05X, bytes sent on the bus: %d, inquiry:' % (m.pc(), sum(n == 'FIS' for _, n, v in m.bus.log)), m.scsi([0x12, 0, 0, 0, 36, 0], wait=500_000)[0])


ALL = {k: v for k, v in list(globals().items()) if callable(v) and getattr(v, '__module__', '') == __name__
       and v.__code__.co_argcount == 0 and k != 'P'}
if __name__ == '__main__':
    if len(sys.argv) == 2: P('##', sys.argv[1]); ALL[sys.argv[1]](); P()
    else:
        with ThreadPoolExecutor(8) as ex:
            run = lambda n: subprocess.run([sys.executable, '-B', __file__, n], capture_output=True, text=True)
            for r in ex.map(run, sys.argv[1:] or ALL): print(r.stdout, r.stderr[-600:], sep='', end='')
