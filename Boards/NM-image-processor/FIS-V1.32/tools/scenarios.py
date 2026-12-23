#!/usr/bin/env python3
"""Situations played through with the FIS CPU firmware in fisemu.py.

  scenarios.py            run all, several at a time
  scenarios.py NAME ...   run these

Bus traffic is printed as bytes. Bytes sent by another board have its address in front (25>FA).
"""
import os, re, subprocess, sys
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
def memory(m, b): return bytes(m.mu.mem_read(0x80000, 0x40000)) if m.bank == b else m.banks.get(b, bytes(0x40000))
def table(m): return memory(m, 0x1E)[:65536] + memory(m, 0x1F)[:65536]
def timed(m, cdb, data=b''): t = m.now; r = m.scsi(cdb, data, wait=60_000_000); return r, (m.now - t) / 1000
def p218(m): return '218=%02X' % m.ports.get(0x218, 0)
def image_addresses():
    """Which bytes of E8 and EA matter, and blocks that cross a 64 KB or a 256 KB border."""
    m = up(); full = b''.join((i * 4).to_bytes(4, 'big') for i in range(0x30000)); m.scsi([0xC2, 0, 0, 0, 1, 0], wait=60_000_000)
    for b in range(3): m.banks[b] = full[b << 18:(b + 1) << 18]
    P('before:', p218(m))
    for name, a, n in (('start', 0, 16), ('odd address', 5, 7), ('over 64 KB', 0xFFF0, 32), ('over 256 KB', 0x3FFF0, 32), ('length 0', 0x20000, 0), ('64 KB over 256 KB', 0x38000, 0)):
        m.io, m.trace = [], True; (s, d, _), t = timed(m, [0xE8, 0, 0, a >> 16, a >> 8 & 255, a & 255, 0, n >> 8, n & 255, 0]); m.trace = False
        P('E8 %-18s %05X: status %s, %5d bytes, right: %s, %3.0f ms, 218 meanwhile %s' % (name, a, s, len(d), d == full[a:a + (n or 65536)], t, ' '.join('%02X' % v for _, p, v in m.io if p == 0x218)))
    for i in range(1, 10):
        c = [0xE8] + [0] * 9; c[8] = 4; c[i] = c[i] or 0; c[i] ^= 8 if i == 8 else 1; d = m.scsi(c)[1]; P('byte %d changed by %d: %d bytes from address %06X' % (i, 8 if i == 8 else 1, len(d), int.from_bytes(d[:4], 'big')) if i != 5 else 'byte 5 changed by 1: starts one byte later: %s' % (d == full[1:5]))
    P('after reading:', p218(m)); d = bytes(range(200, 232)); r = m.scsi([0xEA, 0, 0, 3, 0xFF, 0xF0, 0, 0, 32, 0], d)
    P('EA over 256 KB: status %s, right: %s, afterwards %s' % (r[0], memory(m, 0)[-16:] + memory(m, 1)[:16] == d, p218(m)))
    m.scsi([0xC2, 1, 0, 0, 0, 0]); P('after C2 01 00:', p218(m))
def test_pictures():
    """D2 draws a ramp, D3 fills one bank. What is really in the memory afterwards?"""
    m = up()
    for k, w, h in ((0, 640, 480), (1, 1280, 960), (2, 2560, 1920)):
        n = (w * h + 0x3FFFF) >> 18
        for b in range(n): m.banks[b] = b'\xEE' * 0x40000
        (s, _, _), t = timed(m, [0xD2, k, 0, 0, 0, 0]); d = b''.join(memory(m, b) for b in range(n))[:w * h]
        bad = [i for i in range(w * h) if d[i] != i % w & 255]; P('D2 %d: %4.0f ms, %d of %d pixels are not x mod 256, first at line %s column %s, %s' % (k, t, len(bad), w * h, *(divmod(bad[0], w) if bad else ('-', '-')), p218(m)))
    m.banks[2] = b'\xEE' * 0x40000; (s, _, _), t = timed(m, [0xD3, 2, 0x55, 0, 0, 0]); d = memory(m, 2)
    P('D3 bank 2 with 55: %.0f ms, filled:' % t, ' '.join('%05X-%05X' % (a, a + 0x7FFF) for a in range(0, 0x40000, 0x8000) if d[a:a + 0x8000] == b'\x55' * 0x8000), '| untouched:', ' '.join('%05X-%05X' % (a, a + 0x7FFF) for a in range(0, 0x40000, 0x8000) if d[a:a + 0x8000] == b'\xEE' * 0x8000), p218(m))
def averaging_table():
    """Where E0 puts its data, and what the table holds after the start."""
    m = up(); t = table(m); q = lambda o, n: tuple(t[(o << 8 | n) * 2:][:2])
    P('after the start: result = new value for all 65536 pairs:', all(q(o, n) == (n, n) for o in range(256) for n in range(256)))
    K = 1024 // 4; tab = bytes(v for o in range(256) for n in range(256) for v in [K * n + (1024 - K) * o >> 10] * 2)
    for half in (0, 1): (s, _, k), ms = timed(m, [0xE0, 0, half, 0, 0, 0, 0, 0, 0, 0], tab[half << 16:(half + 1) << 16]); P('E0 half %d: status %s, %d bytes taken, %.0f ms' % (half, s, k, ms))
    P('table for 4 pictures arrived: first 64 KB in bank 1E: %s, second in 1F: %s' % (memory(m, 0x1E)[:65536] == tab[:65536], memory(m, 0x1F)[:65536] == tab[65536:]), p218(m))
def odd_lengths():
    """Commands with a length that does not fit."""
    m = up()
    for name, c, d in (('C0 length 0', [0xC0, 0, 0, 0, 0], b''), ('C0 length 1', [0xC0, 0, 0, 0, 1], b'\x42'), ('C0 length 40', [0xC0, 0, 0, 0, 40], bytes(40)), ('C3 length 0', [0xC3, 0, 0, 0, 0], b''),
                       ('C3 unknown 77', [0xC3, 0, 0, 0, 4], b'\x77\1\0\0'), ('C2 unknown 55', [0xC2, 0x55, 0, 0, 1], b''), ('C2 mode 99', [0xC2, 0, 0, 0, 99], b''), ('D0 4 bytes', [0xD0, 0, 0, 0, 1], b''), ('12 5 bytes', [0x12, 0, 0, 0, 5], b''), ('unknown 1B', [0x1B, 0, 0, 0, 1], b'')):
        i = m.now; r = m.scsi(c, d, wait=2_000_000); m.run(300_000); ok = len(m.scsi([0x12, 0, 0, 0, 36, 0], wait=2_000_000)[1]) == 36
        P('%-14s status %s, read %d, took %d | bus: %s' % (name, r[0], len(r[1]), r[2], frames(m, i)), '| still answers: %s' % ok)
        if not ok: m = up()                     # start again after a hang
def port_write():
    """DD with one byte, a word, no data and too much data. Only on port 170, the magnification code. Also C1 and FA without data."""
    m = up()
    for name, c, d in (('DD one byte 12', [0xDD, 0, 1, 0x70, 1], b'\x12'), ('DD word 34 56', [0xDD, 1, 1, 0x70, 2], b'\x34\x56'), ('DD mode 2', [0xDD, 2, 1, 0x70, 1], b'\x77'), ('DD length 0', [0xDD, 0, 1, 0x70, 0], b''), ('DD 255 bytes', [0xDD, 0, 1, 0x70, 255], bytes(range(1, 256))),
                       ('C1 length 0', [0xC1, 0, 0, 0, 0], b''), ('FA length 0', [0xFA] + [0] * 9, b''), ('EC length 0', [0xEC] + [0] * 9, b'')):
        got = []; old = m.out; m.out = lambda p, n, v: (got.append((p, n, v)) if p in (0x170, 0x171) else None, old(p, n, v))[1]
        r = m.scsi(c, d, wait=2_000_000); m.out = old
        m.run(300_000); ok = len(m.scsi([0x12, 0, 0, 0, 36, 0], wait=2_000_000)[1]) == 36
        P('%-14s status %s, port: %s | still answers: %s' % (name, r[0], ', '.join('%X = %0*X' % (p, 2 * n, v) for p, n, v in got) or 'nothing', ok))
        if not ok: m = up()
def fa_on_old_fis():
    """Software 5.26 sends board messages with FA. What reaches the bus: FA as it is, its data sent as if they were a SCSI command, and the same message with C0. Scan speed 1."""
    m = up(); inner = [3, 1, 0, 2, 0x4B, 1]
    for name, c, d in (('FA', [0xFA] + [0] * 7 + [6, 0], bytes(inner)), ('data as a command', inner, b''), ('C0', [0xC0, 0, 0, 0, 3, 0], bytes(inner[4:]) + b'\0')):
        i = m.now; r = m.scsi(c, d); m.run(300_000); P('%-18s status %s, bus: %s' % (name, r[0], frames(m, i)))
    for k in (0x80, 0x81): P('CC %02X: %s' % (k, m.scsi([0xCC, k, 0, 0, 4, 0])[1].hex(' ').upper()))
    P('C8 37, never reported: %s' % m.scsi([0xC8, 0x37, 0, 0, 4, 0])[1].hex(' ').upper()); node(m, 0x22).send([0x1F, 0, 0, 0xC9]); m.run(300_000); P('C8 38, reported C9:    %s' % m.scsi([0xC8, 0x38, 0, 0, 4, 0])[1].hex(' ').upper())
def cursor():
    """Horizontal cursor positions above 255: what reaches ports 21E and 21C?"""
    m = up()
    for n, port in ((1, 0x21E), (2, 0x21C), (3, 0x214), (4, 0x212)):
        for x in (100, 255, 256, 319):
            if n > 2 and x > 239: continue
            m.io, m.trace = [], True; m.scsi([0xC3, 0, 0, 0, 4, 0], bytes((5, n, x >> 8, x & 255))); m.trace = False
            P('C3 05 %02X, position %3d: %s' % (n, x, ' '.join('%X=%d (%s)' % (p, v, 'right' if v == x else 'WRONG') for _, p, v in m.io if p == port)))
def too_long(cases=(('C0', 131), ('C0', 200), ('C0', 255), ('C3', 64), ('C3', 70), ('C3', 100), ('C3', 255), ('DD', 10), ('DD', 100))):
    """More data than the command's buffer holds. A fresh start for each."""
    for name, n in cases:
        m = up(); c = int(name, 16); cdb = [c, 0, 0, 0, n, 0] if c < 0xE0 else [c, 0, 0, 0, 0, 0, 0, n >> 8, n & 255, 0]
        if c == 0xDD: cdb[2:4] = [3, 0xF0]             # a port that is not used
        d = b'\x41' * n if c != 0xFA else bytes((1, 0, 0, 2, 0x42, 1)) + b'\x41' * (n - 6)
        try: r = m.scsi(cdb, d, wait=2_000_000); m.run(500_000); ok = 'still answers: %s' % (len(m.scsi([0x12, 0, 0, 0, 36, 0], wait=2_000_000)[1]) == 36)
        except Exception: r, ok = ('none',), 'the program runs into nonsense and stops'
        P('%s with %4d bytes: status %s, %s' % (name, n, r[0], ok))
def abort():
    m = up(); m.sc = {'cdb': [0x12, 0, 0], 'out': b'', 'in': b'', 'took': 0}; m.ints |= 0x80
    m.run(100_000, lambda: not m.sc['cdb']); m.sc, m.ack = None, 0
    m.run(2_000_000); P('waiting at %05X' % m.pc()); i = len(m.bus.log); node(m, 0x22).send([0x8D, 5]); m.run(500_000)
    P('bus bytes in 0.5 s:', len(m.bus.log) - i, '| value of 50 taken in:', m.r(0x14B4 + 4 * 35, 4) != 0 or 50 in m.regs())
    m.ints |= 1; m.run(200_000); P('after a SCSI bus reset: %05X, inquiry:' % m.pc(), m.scsi([0x12, 0, 0, 0, 36, 0], wait=1_000_000)[0])
def status_left_over():
    """Which commands give the status of the command before instead of their own?"""
    m = up(); bad = lambda: m.scsi([0xC0, 0, 0, 0, 200, 0], bytes(200), wait=60_000_000)[0]
    for c, d in (([0xC2, 0, 0, 0, 1, 0], b''), ([0xC2, 1, 0, 0, 0, 0], b''), ([0xC2, 2, 0, 0, 0, 0], b''), ([0xC2, 5, 0, 0, 1, 0], b''), ([0xC2, 0x10, 0, 0, 0, 0], b''), ([0xC3, 0, 0, 0, 2, 0], bytes((4, 0))), ([0xC4, 0, 0, 0, 4, 0], b''),
                 ([0xD0, 0, 0, 0, 4, 0], b''), ([0xD2, 0, 0, 0, 0, 0], b''), ([0xDE, 0, 0, 0, 24, 0], b''), ([0xE8, 0, 0, 0, 0, 0, 0, 0, 4, 0], b''), ([0x99, 0, 0, 0, 0, 0], b'')):
        b = bad(); m.io, m.trace = [], True; s = m.scsi(c, d, wait=60_000_000)[0]; m.trace = False
        P('after a refused C0 (status %s): %-29s status %s%s' % (b, ' '.join('%02X' % x for x in c), s, ', scan mode still set: %s' % any(p == 0x216 for _, p, _ in m.io) if c[:2] == [0xC2, 0] else ''))
def single_reads():
    """Which command and number reads which register? Every number of C4 to CE is tried with two sets of marked values."""
    m = up(); names = os.path.join(os.path.dirname(os.path.abspath(sys.argv[0])), 'names.txt'); found = {}
    at = {int(x[2], 16): int(x[1], 16) + 0x400 for x in re.finditer(r'(?m)^D:(\w{4}) reg_(\w\w)_value', open(names).read())}
    def ask(op, k, mark):
        for r, a in at.items(): m.mu.mem_write(a, bytes((r, mark)))
        d = m.scsi([op, k, 0, 0, 4, 0], wait=60_000_000)[1]; return d[3] if len(d) > 3 and d[2] == mark else None
    for op in (0xC4, 0xC5, 0xC6, 0xC8, 0xCA, 0xCC, 0xCE):
        for k in range(256):
            r = ask(op, k, 0xA5)
            if r is not None and r == ask(op, k, 0x5A): found.setdefault(op, []).append((k, r))
    for op, l in found.items(): P('%02X:' % op, ' '.join('%02X' % k if k == r else '%02X=reg%02X' % (k, r) for k, r in l))
    P('only with D0:', ' '.join('%02X' % r for r in sorted(set(at) - {r for l in found.values() for _, r in l})))
def block_reads():
    """Commands that read more than one register: C5 10 (needle table of the low vacuum), C7 00, and in V3.14 also CB, D1, CE 80, ED 82."""
    m = up(); n = node(m, 0x25); g = lambda *c: m.scsi(list(c))[1].hex(' ')
    P('C5 11 before:', g(0xC5, 0x11, 0, 0, 4, 0))
    for i in range(50): n.send([0x71, 0xC1, i, 0x40 + i, 0x80 + i]); m.run(60_000)
    n.send([0x71, 0xCF]); m.run(200_000); P('C5 11 after 50 entries and 71 CF:', g(0xC5, 0x11, 0, 0, 4, 0))
    P('C5 10:', g(0xC5, 0x10, 0, 0, 100, 0)); P('C5 11 after reading:', g(0xC5, 0x11, 0, 0, 4, 0))
    for b in (0x04, 0x11, 0x22, 0x31, 0x41, 0x51, 0x61, 0x71): n.send([0x77, b]); m.run(120_000)
    P('C7 00 after 7704, 7711, 7722, 7731, 7741, 7751, 7761, 7771:', g(0xC7, 0, 0, 0, 18, 0)); P('C7 01:', g(0xC7, 1, 0, 0, 18, 0))
    for c in ((0xCB, 0xE5, 0, 0, 4, 0), (0xCB, 0xE6, 0, 0, 30, 0), (0xCB, 0xE7, 0, 0, 4, 0), (0xD1, 0, 0, 0, 30, 0), (0xCE, 0x80, 0, 0, 80, 0), (0xCE, 0x81, 0, 0, 4, 0), (0xED, 0x82, 0, 0, 0, 0, 0, 0, 16, 0)):
        P(' '.join('%02X' % x for x in c) + ':', g(*c) or 'no data')
def block_too_high():
    """A line profile message 6B with a block number above 39. Which stored values change?"""
    names = os.path.join(os.path.dirname(os.path.abspath(sys.argv[0])), 'names.txt')
    at = sorted((int(x[1], 16), x[2]) for x in re.finditer(r'(?m)^D:(\w{4}) (\S+)', open(names).read()))
    m = up(); n = node(m, 0x21); start = dict((b, a) for a, b in at)['line_profile']; hit = {}
    for b in range(40, 256):
        a = start + b * 16
        old = bytes(m.mu.mem_read(0x400 + a, 16)); n.send([0x6B, 0, b] + [x ^ 0xFF for x in old]); m.run(200_000)
        now = bytes(m.mu.mem_read(0x400 + a, 16)); m.mu.mem_write(0x400 + a, old)
        for k in range(16):
            if now[k] != old[k]: hit.setdefault([x for x in at if x[0] <= a + k][-1][1], []).append(b)
    for name, l in hit.items(): P('block%s %s: %s' % ('s' if l[0] != l[-1] else '', l[0] if l[0] == l[-1] else '%d to %d' % (l[0], l[-1]), name))
    P('still answers:', m.scsi([0x12, 0, 0, 0, 36, 0])[0] == 0)
def bus_noise():
    """One bit of a random byte on the bus is turned over, for all boards at once. 60 s, with one message per second in each direction."""
    import random
    for every in (0, 1000, 200, 50, 20):
        random.seed(5); m = up(); n = node(m, 0x25); real = m.bus.deliver; hits = [0]; stop = 0; wrong = 0
        def deliver(src, v):
            if every and random.randrange(every) == 0: hits[0] += 1; v ^= 1 << random.randrange(8)
            real(src, v)
        m.bus.deliver = deliver; n.got.clear(); there = 0
        for k in range(60):
            a = len(m.bus.log); pc_send(m, 0x42, k + 1); n.send([0x64, k + 1]); m.run(1_000_000); L = m.bus.log[a:] + [(m.now,)]
            stop += sum(y[0] - x[0] for x, y in zip(L, L[1:]) if y[0] - x[0] > 50_000)
            v = m.regs(True)[2]; there += v == k + 1; wrong += v not in range(k - 6, k + 2)
        want = [bytes([0x42, k + 1]) for k in range(60)]
        P('%-22s bytes hit %4d | from FIS: arrived %d of 60, twice %d, wrong %d | to FIS: in time %d of 60, wrong value %d | bus silent %.1f of 60 s' % (
            '1 of %d bytes bad:' % every if every else 'clean line:', hits[0], sum(w in n.got for w in want), sum(n.got.count(w) > 1 for w in want), sum(g not in want for g in n.got if g[0] == 0x42 or g[:1] not in b'\x42'), there, wrong, stop / 1e6))
def micron_bars():
    """The scale bar of all 136 magnification codes: text, length in dots of the font, and the picture width that follows."""
    m = Machine(); m.boot(); m.run(2_000_000); names = open(os.path.join(os.path.dirname(os.path.abspath(sys.argv[0])), 'names.txt')).read()
    at = {n: int(a, 16) + 0x400 for a, n in re.findall(r'(?m)^D:(\w{4}) (mag_table|scale_texts|scale_bar_shapes)\b', names)}
    get = lambda a, n: bytes(m.mu.mem_read(a, n)); word = lambda a: int.from_bytes(get(a, 2), 'little')
    d = os.path.join(os.path.dirname(os.path.abspath(__file__)), *['..'] * 4, 'Firmware', 'terminus', 'NP'); font = open(os.path.join(d, next(f for f in os.listdir(d) if 'U66' in f)), 'rb').read()
    off = []
    for c in range(136):
        e = at['mag_table'] + 6 * c; mag = get(word(e + 2) * 16 + word(e), 12).split(b'\0')[0].decode().strip(); text, bar = get(e + 4, 2)
        label = get(at['scale_texts'] + 5 * text, 5).replace(b'\x12', b'u').decode().strip(); dots = sum(any(font[ch * 8 + r] >> x & 1 for r in range(8)) for ch in get(at['scale_bar_shapes'] + 8 * bar, 8) for x in range(8))
        um = float(label.rstrip('unm')) * {'mm': 1000, 'um': 1, 'nm': .001}[label[-2:]]; M = int(mag[1:].replace(',', '')); off.append(dots - um * M / 400)
        if c % 9 == 0 or c == 135: P('code %02X %-9s %5s = %2d dots, 320 dots = %8.2f um = %.1f mm / magnification' % (c, mag, label, dots, um / dots * 320, um / dots * .32 * M))
    P('dots - (um x magnification / 400), all %d codes: %.2f to %.2f' % (len(off), min(off), max(off)))
def register_values():
    """Every message head that a board can send, and the registers it writes. Bytes after the head: 02 03 04 ... Messages with a special third or fourth byte follow."""
    m = up(); names = open(os.path.join(os.path.dirname(os.path.abspath(sys.argv[0])), 'names.txt')).read(); src = node(m, 0x22)
    at = {int(x[2], 16): int(x[1], 16) + 0x400 for x in re.finditer(r'(?m)^D:(\w{4}) reg_(\w\w)_value', names)}; at.pop(0xC1)
    def test(*b):
        for a in at.values(): m.mu.mem_write(a, b'\x5A\xA5')
        src.send(list(b)); m.run(120_000)
        g = {r: int.from_bytes(m.mu.mem_read(a, 2), 'little') for r, a in at.items() if bytes(m.mu.mem_read(a, 2)) != b'\x5A\xA5'}
        if g: P(' '.join('%02X' % x for x in b) + ':', ', '.join('reg %02X = %X' % x for x in g.items()))
    for h in range(0x40, 0x9A):
        if 0x4B == h or h in (0x6E, 0x6D, 0x6F): continue
        if h in range(0x61, 0x6C) or h >= 0x80 or h in (0x4C, 0x4F, 0x51): test(h, 2, 3, 4, 5, 6, 7, 8, 9, 10)
        else:
            for k in (2, 4, *((0x12, 0x14) if h == 0x48 else (0x92, 0x94, 0xA2, 0xA4, 0xB2, 0xB4) if h == 0x41 else (0x22, 0x24) if h == 0x43 else (0xF2, 0xF4) if h in (0x42, 0x44, 0x45, 0x46) else (0xEF, 0xFF, 0x14) if h in (0x72, 0x73, 0x74, 0x75) else ())): test(h, k)
    for b in ((0x4C, 0), (0x4C, 0xFF), (0x43, 0xF2), (0x43, 0xF4), (0x3D, 0), (0x3D, 0xFF), (0x3F, 2), (0x4B, 0x82), (0x69, 4), (0x71, 0, 0, 2), (0x71, 0, 0, 4), (0x71, 1, 0, 2), (0x71, 1, 0, 4), (0x71, 2, 0, 2), (0x71, 2, 0, 4), (0x71, 0x42, 2), (0x71, 0x42, 4), (0x71, 0x43, 2), (0x71, 0x43, 4), (0x71, 0x0A), (0x71, 9, 0, 0xFF), (0x71, 0xCF), *((h, k, 1, 0x23) for h, k in ((0x71, 7), (0x71, 8), (0x71, 0x0B), (0x71, 0x85), (0x71, 0x86), (0x89, 0), (0x89, 1), (0x1E, 0x80), (0x1E, 0x81), (0x1E, 0x82), (0x1E, 0x83), (0x1E, 0x84), (0x1E, 0x8E), (0x1E, 0x8F), (0x72, 0x90), (0x72, 0x91), (0x72, 0x92), (0x72, 0x93))), (0x77, 0xC0, 0, 0x33), (0x77, 0xC0, 2, 0x33), (0x77, 0xD2), (0x77, 0xD4),
              *((0x77, k) for k in (0x10, 0x11, 0x20, 0x21, 0x22, 0x30, 0x31, 0x40, 0x41, 0x50, 0x51, 0x60, 0x61, 0x70, 0x71)), (0x78, 0x80), (0x78, 0x83), (0x75, 0x91), (0x75, 0x23), *((0x72, k, 2, 0x34) for k in range(4)), *((0x1E, k, 0, 4) for k in (0x10, 0x12, 0x13, 0x14, 0x15, 0x16)), *((0x1E, k, x, 0x44) for k in (0x85, 0x86, 0x87) for x in (0, 1)), *((0x1F, k, 0x11, 0x23, 0x33, 0x44, 0x55, 0x66) for k in (0, 1, 3, 6, 10)), (0x6E, 8, 0, 0), (0x6E, 8, 0, 4)): test(*b)
def lv_tables():
    """The tables of messages 6E 08 to 6E 0C, and the line profile."""
    m = up(); n = node(m, 0x21)
    def snd(*b): n.send(list(b)); m.run(150_000)
    snd(0x6E, 8, 0, 4); snd(0x6E, 9, 0, 2); snd(0x6E, 0xA, 1, 0x11, 2, 0x22, 3, 0x33); snd(0x6E, 0xB, 4, 0x44)
    for k in range(4): snd(0x6E, 0xC, 0x50 + k, k)
    for t in range(4): P('table %d: head %s, values %s' % (t, m.scsi([0xD4, t, 0, 0, 10, 0])[1].hex(' '), m.scsi([0xD5, t, 0, 0, 4, 0])[1].hex(' ')))
    profile(m, n)
def profile(m, n):
    ec = lambda: m.scsi([0xEC, 0, 0, 0, 0, 0, 0, 2, 0x80, 0])[1]
    n.send([0x6B, 0, 0] + [0x10] * 16); m.run(150_000); n.send([0x6B, 0, 39] + [0xAA] * 16); m.run(150_000); r = ec()
    P('line profile: %d bytes, first %02X, last %02X' % (len(r), r[0], r[-1])); n.send([0x6B, 1, 0] + [0x20] * 16); m.run(150_000); P('  after 20 with averaging: first %02X' % ec()[0])
def np_not_ready():
    m = Machine(FIXED); m.ports[0x150] = 0; m.run(9_000_000)
    P('waiting at %05X, bytes sent on the bus: %d, inquiry:' % (m.pc(), sum(n == 'FIS' for _, n, v in m.bus.log)), m.scsi([0x12, 0, 0, 0, 36, 0], wait=500_000)[0])


ALL = {k: v for k, v in list(globals().items()) if callable(v) and getattr(v, '__module__', '') == __name__
       and v.__code__.co_argcount == 0 and k != 'P'}
ALL['too_long'] = too_long
if __name__ == '__main__':
    if len(sys.argv) == 2: P('##', sys.argv[1]); ALL[sys.argv[1]](); P()
    else:
        with ThreadPoolExecutor(8) as ex:
            run = lambda n: subprocess.run([sys.executable, '-B', __file__, n], capture_output=True, text=True)
            for r in ex.map(run, sys.argv[1:] or ALL): print(r.stdout, r.stderr[-600:], sep='', end='')
