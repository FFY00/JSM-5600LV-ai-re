#!/usr/bin/env python3
"""Situations played through with the V3.14 firmware in fisemu314.py. Use: scenarios314.py [NAME ...]

The situations that also exist for V1.32 are taken from ../../../NM-image-processor/FIS-V1.32/tools/scenarios.py,
so the two results can be compared line by line. Bytes sent by another board have its address in front (25>FA).
"""
import subprocess, sys
from concurrent.futures import ThreadPoolExecutor
import fisemu314

from unicorn.x86_const import UC_X86_REG_EFLAGS
import scenarios as old
from scenarios import *

Machine = old.Machine = fisemu314.Machine


def new_values(m):
    r = m.scsi([0xD0, 0, 0, 0, 152, 0])[1]
    return ' '.join('%02X=%04X' % (r[i + 1], r[i + 2] | r[i + 3] << 8) for i in range(0, len(r), 4) if r[i]) or 'none'
def reset(m):
    m.mu.reg_write(UC_X86_REG_EFLAGS, 2); m.jump(0xFFFF, 0); m.imr = 0xFF; m.uart.mask = 3; m.uart.cmd = 0; m.uart.drive(0)
    m.w(0x4F7C, 0); m.armed = False; m.run(9_000_000)
old.new_values, old.reset = new_values, reset


def fa(m, data, send=1, wait=0, **k):
    return m.begin([0xFA, 0, 0, 0, 0, 0, 0, (len(data) + 4) >> 8, (len(data) + 4) & 255, 0],
                   bytes([send, wait, len(data) >> 8, len(data) & 255]) + bytes(data), **k)
def finish(m, c, wait=3_000_000):
    m.run(wait, lambda: 'done' in c); m.sc = None; m.run(2000)
    return 'status %s after %.0f ms' % (c.get('status'), (c.get('t', m.now) - c['t0']) / 1000)
def sense(m): q = m.scsi([3, 0, 0, 0, 18, 0])[1]; return 'key %X code %02X' % (q[2], q[12])


def bus_start():
    m = up(FIXED + [0x31])
    i = next(k for k, x in enumerate(m.bus.log) if x[2] == 0xFD)
    P('first bytes:', text(m, 0, 16)); P('last part of the search and first rounds:', text(m, i - 6, i + 34))
    t = [a for a, n, v in m.bus.log if n == 'FIS' and v == 0x31][-10:]
    P('time from switching on to the first turn: %.2f s' % (next(a for a, n, v in m.bus.log if v == 0xFE) / 1e6))
    P('one token round: %.0f ms' % ((t[-1] - t[0]) / 9000))
def cable_out():
    """A board keeps running but its bus cable is out for a while."""
    for who, dur in ((0x22, 300_000), (0x22, 1_500_000), (0x25, 1_500_000), (0x25, 5_000_000), (0x31, 1_500_000)):
        m = up(FIXED + [0x31]); n, real, out = node(m, who), m.bus.deliver, [True]
        def cut(src, v):
            if not out[0]: return real(src, v)
            if src is n.uart: return
            keep, m.bus.ports = m.bus.ports, [p for p in m.bus.ports if p is not n.uart]; real(src, v); m.bus.ports = keep
        m.bus.deliver = cut; m.run(dur); out[0] = False; t = m.now; m.run(9_000_000)
        fe = [a for a, s, v in m.bus.log if a > t and s == 'FIS' and v == 0xFE]
        P('%02X out for %.1f s: bus runs again %s; now' % (who, dur / 1e6, 'after %.2f s' % ((fe[-1] - t) / 1e6) if fe else 'NOT'), text(m, -10))
def back_again():
    m = up(); n = node(m, 0x25); n.on = False; m.run(5_000_000); n.on = True; t = m.now; m.run(6_000_000)
    P('bus running %.2f s after 25 answers again' % ((next(a for a, s, v in m.bus.log if a > t and s == 'FIS' and v == 0xFE) - t) / 1e6))
    P(text(m, -12))
def machine_types():
    for v in range(8):
        m = Machine([0x21], s1=v).boot(); m.run(4_000_000)
        r = m.scsi([0xCC, 0x81, 0, 0, 4, 0])[1]
        P('S1 low bits %d: model number %d, bus runs with AUTO alone: %s' % (v, r[2] << 8 | r[3], any(x[2] == 0xFE for x in m.bus.log)))
def debug_text():
    m = Machine(FIXED, s1=0x82).boot(); m.run(1_000_000); c = fa(m, [0x42, 1], wait=1); finish(m, c); P('sent on RS-232C:', bytes(m.serial))
def fa_send():
    m = up(); t = m.now; P('without waiting:', finish(m, fa(m, [0x42, 1]))); m.run(200_000); P(frames(m, t))
def fa_wait():
    """Byte 1 of the data = 1: the command is only finished when a board has reported the value."""
    for title, cmd, reply, delay in (('0D 05, answer 8D 05', [0x0D, 5], [0x8D, 5], 300_000), ('63, answer 63', [0x63, 1], [0x63, 1], 300_000),
                                     ('1E 10, answer 1E 10', [0x1E, 0x10, 0, 4], [0x1E, 0x10, 0, 4], 300_000),
                                     ('30 01, answer 90 01', [0x30, 1], [0x90, 1], 300_000), ('0D 05, no answer', [0x0D, 5], None, 0),
                                     ('70 02, answer 70 02', [0x70, 2], [0x70, 2], 300_000)):
        m = up(); c = fa(m, cmd, wait=1)
        if reply: m.run(delay); node(m, 0x22).send(reply)
        P(title + ':', finish(m, c), sense(m))
def pc_silent():
    """5.26 style: HT on and panel off sent with FA, polling for 3 s, then the PC is silent for 20 s."""
    for title, op in (('sent with FA', 0xFA), ('sent with C0', 0xC0)):
        m = up(); t = m.now
        for data, dest in (([0x40, 2], 2), ([0x77, 0xE0], 6)):
            if op == 0xFA: finish(m, fa(m, data, send=dest))
            else: pc_send(m, *data)
        for k in range(6): m.run(500_000); m.scsi([2, 0, 0, 0, 0, 0])
        m.run(20_000_000); P(title + ', PC silent from 3.0 s:', frames(m, t))
def evac_asks_again():
    """The PC polls, then goes silent, and EVAC asks for the pump-down permission 5 s later. Then the same with a polling PC."""
    for silent in (True, False):
        m = up(); t = m.now
        for k in range(20):
            if not silent or k < 6: m.scsi([2, 0, 0, 0, 0, 0])
            if k == 16: node(m, 0x25).send([0x42, 0x80])
            m.run(500_000)
        P('PC silent:' if silent else 'PC polling:', frames(m, t))
def pump_down_poll_type():
    """EVAC asks for the pump-down permission while the PC polls with 02, or only with D0 as software 5.26 does."""
    for name, cdb in (('02', [2, 0, 0, 0, 0, 0]), ('D0', [0xD0, 0, 0, 0, 152, 0])):
        m = up(); m.scsi([0xD0, 0, 0, 0, 152, 0]); t = m.now; node(m, 0x25).send([0x42, 0x80]); fb = []
        for _ in range(30):
            m.run(50_000); r = m.scsi(cdb)[1]
            if name == 'D0': fb += [i for i in range(0, len(r), 4) if r[i] and r[i + 1] == 0xFB]
        P('PC polls with %s: %s; register FB %s' % (name, frames(m, t), 'set' if fb or 'FB=' in new_values(m) else 'not set'))
def panel_poll_type():
    """Panel switched off with C0, then 8 s of polling with 02 or with D0."""
    for name, cdb in (('02', [2, 0, 0, 0, 0, 0]), ('D0', [0xD0, 0, 0, 0, 152, 0])):
        m = up(); t = m.now; pc_send(m, 0x77, 0xE0)
        for _ in range(16): m.run(500_000); m.scsi(cdb)
        P('PC polls with %s: %s' % (name, frames(m, t)))
def optional_returns():
    """LV (31) goes silent for 10 s: its cable was out, or it lost power and starts again."""
    for how in ('cable out', 'power lost'):
        m = up(FIXED + [0x31]); n, real, out = node(m, 0x31), m.bus.deliver, [True]
        def cut(src, v):
            if not out[0]: return real(src, v)
            if src is n.uart: return
            keep, m.bus.ports = m.bus.ports, [p for p in m.bus.ports if p is not n.uart]; real(src, v); m.bus.ports = keep
        m.bus.deliver = cut; m.run(10_000_000); quiet = m.bus.log[-1][2]; out[0] = False
        if how == 'power lost': n.uart.rx = None; n.call(*n.INIT, [0x31])
        t = m.now; m.run(8_000_000); fe = [a for a, s, v in m.bus.log if a > t and s == 'FIS' and v == 0xFE]
        P(how + ': bus runs again', '%.2f s after LV is back' % ((fe[-1] - t) / 1e6) if fe else 'NOT', '| now', text(m, -12))
def refused_message():
    """A message from FIS arrives damaged, once: at one board, at all boards with the F9 bytes one after the other,
    and at all boards with the F9 bytes at the same time, so that FIS gets one byte with a framing error."""
    ALLB = [0x21, 0x22, 0x24, 0x25]
    for who, crash in (([0x25], False), (ALLB, False), (ALLB, True)):
        m = up(); real, st = m.bus.deliver, dict(n=0, hit=False, f9=0, err=False)
        def deliver(src, v):
            if src is m.uart and not st['hit'] and v == 0x42 and st['n']:
                st['hit'] = True; bad = [node(m, a).uart for a in who]; keep = m.bus.ports
                m.bus.ports = [p for p in keep if p not in bad]; real(src, v); m.bus.ports = bad; real(src, v ^ 1); m.bus.ports = keep
                m.bus.log.pop()
            elif crash and v == 0xF9 and st['f9'] < 4:
                st['f9'] += 1
                if st['f9'] == 1: m.bus.log.append((m.now, 'collision', v)); m.uart.rx = v; st['err'] = True
            else: st['n'] = v == 2 and src is m.uart; real(src, v)
        def inp(p, n, old=m.inp):
            if p == 0xF812 and st['err']: st['err'] = False; return 0x10
            return old(p, n)
        m.inp = inp; m.bus.deliver = deliver; i = len(m.bus.log); pc_send(m, 0x42, 1); m.run(1_500_000)
        P('%d board(s) refuse%s: %s' % (len(who), ', F9 bytes collide' if crash else '', text(m, i, i + 50)))
        P('  times 42 01 was taken by 21, 22, 24, 25:', *[sum(g == b'\x42\1' for g in node(m, a).got) for a in ALLB])
def fa_destination():
    for d in (0, 1, 2, 3, 0x20, 0xFF):
        m = up(); t = m.now; r = finish(m, fa(m, [0x42, 1], send=d)); m.run(200_000); P('data byte 0 = %02X: %s, on the bus: %s' % (d, r, frames(m, t)))
def curve_and_profile():
    """Search curve from AUTO, read with ED 84. D4 and D5 do nothing."""
    m = up(); n = node(m, 0x21); s = lambda c: m.scsi(c)
    def snd(*b): n.send(list(b)); m.run(150_000)
    def show(x): P('%s: complete %d, size %d' % (x, s([0xCE, 0x83, 0, 0, 4, 0])[1][3], s([0xCE, 0x85, 0, 0, 4, 0])[1][3]))
    show('before'); snd(0x6E, 8, 0, 4); show('after 6E08 0004')
    for k in range(9, 0x13): snd(0x6E, k, k, 1, k, 2, k, 3); show('after 6E%02X with 3 words' % k)
    snd(0x6E, 8, 0, 2); show('after 6E08 0002'); r = s([0xED, 0x84, 0, 0, 0, 0, 0, 0, 26, 0])[1]; P('ED 84:', ' '.join('%04X' % (r[i] | r[i + 1] << 8) for i in range(0, len(r), 2))); show('after reading')
    s([3, 0, 0, 0, 18, 0]); a = s([0x12, 0, 0, 0, 36, 0])[0], s([0xD4, 0, 0, 0, 8, 0]); b = s([2])[0], s([0xD5, 0, 0, 0, 8, 0]); P('D4 after status %d: status %d, %d bytes. D5 after status %d: status %d, %d bytes' % (a[0], a[1][0], len(a[1][1]), b[0], b[1][0], len(b[1][1])))
    old.profile(m, n)
def photo_text():
    """The text under the picture, read from the character memory after settings of C3 01. = is a graphic character, INV an inverse line."""
    m = up(); n = node(m, 0x22)
    def show(title):
        m.run(400_000); b = m.banks[0x9D]; P(title)
        for r in range(32):
            l = b[r * 64:r * 64 + 64]
            if any(c != 32 for c in l): P('  row %2d |%s|%s' % (r, ''.join(chr(c & 127) if 32 <= c & 127 < 127 else '=' for c in l[:40]), ' INV' if any(c & 128 for c in l) else ''))
    c3 = lambda *b: m.scsi([0xC3, 0, 0, 0, len(b), 0], bytes(b))[0]
    show('after power-on')
    for b in ([0x80, 0x0F], [0x8D, 0x30], [0x1F, 0, 0, 0xC8], [0x88, 0, 8, 0], [0x4F, 0x80]): n.send(b); m.run(150_000)
    c3(1, 0, 0x1F, 2); show('01 00 1F 02'); c3(1, 1, *b'0012', 0); c3(1, 2, *b'TITLE 1234', 0); c3(1, 3, *b'SECOND 12', 0); show('01 01 "0012", 01 02 "TITLE 1234", 01 03 "SECOND 12"')
    for k in (0, 1, 0x82): c3(1, 0, 0x1F, k); show('01 00 1F %02X' % k)
    for k in (0x10, 8, 4, 2, 1): c3(1, 0, k, 2); show('01 00 %02X 02' % k)
    label = 1, 5, 0x0F, 0x30, *b'0034\0', *b'LABEL TEXT\0', *b'SECOND 34\0', 0, 0xC8, 8, 0, 0x20, 0, 50
    c3(1, 0, 0x1F, 2); c3(*label); show('01 05 with a complete label'); m.run(2_000_000); show('2 s later'); c3(1, 6, 0x40, 0); c3(1, 4); show('01 06 40 00, 01 04'); c3(*label); show('the label again')
    c3(3, 0, 0x41, 10, 5); show('03 00 41 0A 05'); c3(4, 0); show('04 00')
def code_ff():
    """First byte FF, or 1E FF, equals the program's own mark for 'waiting for nothing'. Register 13 shows whether values arrive."""
    reg = lambda: m.scsi([0xC6, 0x13, 0, 0, 4, 0])
    for msg in ([0x1E, 0xFF, 0, 1], [0xFF, 1]):
        m = up(); n = node(m, 0x25); n.send(msg); m.run(1_000_000); P('after %s: main program waiting at %05X' % (bytes(msg).hex(' ').upper(), m.pc()))
        for k in range(3): r = m.scsi([0x12, 0, 0, 0, 36, 0]); P('  inquiry %d: status %s, %d bytes' % (k + 1, r[0], len(r[1])))
    a = next(int(x[1], 16) for x in re.finditer(r'(?m)^D:(\w{4}) reg_13_value', open(os.path.join(os.path.dirname(os.path.abspath(sys.argv[0])), 'names.txt')).read())) + 0x400
    for count in (5, 60):
        m = up(); n = node(m, 0x25); n.send([0xFF, 1]); m.run(500_000); got = []
        for k in range(count): n.send([0x82, k + 1]); m.run(100_000)
        for k in range(3): m.scsi([0x12, 0, 0, 0, 36, 0]); m.run(1_000_000); got.append(m.mu.mem_read(a, 1)[0])
        P('%d values sent during the wait, the last is %d. Register 13 after PC command 1, 2, 3:' % (count, count), *got)
def queue_full():
    m = up([0x22, 0x24, 0x21]); r = [finish(m, fa(m, [0x42, 1])).split()[1] for _ in range(50)]
    P('status of 50 FA sends while EVAC is missing:', *r); P(sense(m)); P('C0:', pc_send(m, 0x42, 1), sense(m))
    P('the PC still gets an answer:', m.scsi([0x12, 0, 0, 0, 36, 0])[1][8:].decode())
def newer_commands():
    m = up(); t = m.now
    for c, d in (([0xFA, 0, 0, 0, 0, 0, 0, 0, 6, 0], b'\1\0\0\2\x42\1'), ([0xD1, 0, 0, 0, 30, 0], b''), ([0xC1, 0, 0, 0, 4, 0], b'\0\1\5\5')):
        P('%02X: status %d, read %d bytes, took %d of %d' % ((c[0],) + (lambda r: (r[0], len(r[1]), r[2]))(m.scsi(c, d)) + (len(d),)))
    m.run(500_000); P(frames(m, t))
def versions():
    m = up(); node(m, 0x25).send([0xEF, 0x25, 2, 0, 7, 1, 4, 0x10]); m.run(200_000)
    for i in (0, 5): P(m.scsi([0xDE, i, 0, 0, 24, 0])[1].decode())
    P('CC 80:', m.scsi([0xCC, 0x80, 0, 0, 4, 0])[1].hex(), ' CC 81:', m.scsi([0xCC, 0x81, 0, 0, 4, 0])[1].hex())
def board_names():
    """Under which name is the version of each address stored? Each address sends a made-up version, SCSI DE reads them."""
    ids = [0x21, 0x22, 0x23, 0x24, 0x25, 0x30, 0x31, 0x32, 0x33]; m = up(ids)
    for k, a in enumerate(ids): node(m, a).send([0xEF, a, 0x20 + k, k, 1, 1, 0, 1]); m.run(400_000)
    for k, a in enumerate(ids): P('address %02X sent version byte %02X:' % (a, 0x20 + k), m.scsi([0xDE, k + 1, 0, 0, 24, 0])[1].decode())
def scan_modes():
    m = up()
    for emp in (2, 4):
        node(m, 0x22).send([0x77, 0xD0 | emp]); m.run(200_000)
        for hz in (50, 60):
            node(m, 0x25).send([0x57, 2 if hz == 50 else 4]); m.run(200_000)
            for k in range(17):
                if emp == 4 and k not in (0, 1): continue
                m.io, m.trace = [], True; m.scsi([0xC2, 0, 0, 0, k, 0]); m.trace = False
                o = {p: v for _, p, v in m.io if p in (0x216, 0x218)}
                P('77D%d %d Hz mode %2d: 218=%02X 216=%02X' % (emp, hz, k, o[0x218], o[0x216]))
def abort():
    """The PC disappears in the middle of a transfer. With and without a SCSI bus reset afterwards."""
    m = up(); c = m.begin([0x12, 0, 0, 0, 36, 0], abort=True); m.run(100_000); m.run(3_000_000)
    P('PC gone during a transfer, 3 s later: waiting at %05X' % m.pc()); i = len(m.bus.log); m.run(500_000)
    P('bus bytes in 0.5 s:', len(m.bus.log) - i); m.sc = None; m.bus_reset(); m.run(300_000)
    P('after a SCSI bus reset:'); 
    for k in range(4):
        r = m.scsi([0x12, 0, 0, 0, 36, 0], wait=1_000_000); P('  inquiry %d: status %s, %d bytes' % (k + 1, r[0], len(r[1])))
def abort_waiting():
    """The PC resets the SCSI bus while an FA command waits for a board."""
    m = up(); c = fa(m, [0x0D, 5], wait=1); m.run(100_000); m.sc = None; m.bus_reset(); m.run(2_000_000)
    for k in range(4):
        r = m.scsi([0x12, 0, 0, 0, 36, 0], wait=1_000_000); P('  inquiry %d: status %s, %d bytes' % (k + 1, r[0], len(r[1])))


def port_log(m, c, d=b''):
    """One command, and what it writes to the image ports."""
    m.io, m.trace = [], True; r = m.scsi(c, d, wait=60_000_000); m.trace = False
    return r, ' '.join('%X=%02X' % (p, v) for _, p, v in m.io if 0x210 <= p <= 0x21E or p == 0x160)
def frame(m, n=1):
    for _ in range(n): m.vblank(); m.run(33_000)
def table_name(m):
    t = table(m); q = lambda o, n: t[(o << 8 | n) * 2]; p = [(o, n) for o in range(0, 256, 5) for n in range(0, 256, 5)]
    return 'new picture' if all(q(*x) == x[1] for x in p) else 'hold' if all(q(*x) == x[0] for x in p) else 'other'
def pc_scan_and_freeze():
    """The commands of software 5.26 for a scan and a freeze (SEM32 10019B06, 1001A0B4), with the picture end in between."""
    m = up(); C3 = lambda *b: ([0xC3, 0, 0, 0, len(b), 0], bytes(b))
    scan = [('no report at the picture end', *C3(8, 0)), ('scan off', *C3(7, 0)), ('live picture on', *C3(6, 1)), ('memory open', [0xC2, 1, 0, 0, 0, 0]), ('mode 2', [0xC2, 0, 0, 0, 2, 0]), ('scan on', *C3(7, 1)),
            ('scan off', *C3(7, 0)), ('scan on again', *C3(7, 1)), ('report the picture end', *C3(8, 1))]
    freeze = [('live picture stays', *C3(6, 0)), ('memory frozen', [0xC2, 1, 0, 0, 1, 0]), ('no report', *C3(8, 0))]
    for name, *c in scan: r, o = port_log(m, *c); P('  %-30s %-18s %-14s status %s  %s' % (name, bytes(c[0]).hex(' '), c[1].hex(' ') if len(c) > 1 else '', r[0], o))
    m.scsi([0xD0, 0, 0, 0, 152, 0]); m.run(500_000); P('register D0 new before the picture end:', 0xD0 in m.regs()); m.vblank(); t = m.now; m.run(2_000_000, lambda: 0xD0 in m.regs()); P('and %.0f ms after it: %s' % ((m.now - t) / 1000, 0xD0 in m.regs()))
    for name, *c in freeze: r, o = port_log(m, *c); P('  %-30s %-18s %-14s status %s  %s' % (name, bytes(c[0]).hex(' '), c[1].hex(' ') if len(c) > 1 else '', r[0], o))
ONE = lambda m, n: m.scsi([0xC1, 0, 0, 0, 6, 0], bytes((1, 0, 0, 0, n, 0)))
FROZEN = lambda m: m.r(0x2A12) == 1
def frames_to_freeze(m, limit=300):
    for k in range(1, limit):
        frame(m)
        if FROZEN(m): return k
def capture_frames():
    """C1 01: after how many frames is the picture frozen?"""
    for n in (1, 2, 10, 0):
        m = up(); m.scsi([0xC2, 0, 0, 0, 1, 0]); r = ONE(m, n); P('n = %3d: status %s, frozen at frame %s, 218=%02X, register D0 %s' % (n, r[0], frames_to_freeze(m), m.ports[0x218], 'new' if (m.run(300_000), 0xD0 in m.regs())[1] else 'not new'))
    m = up(); m.scsi([0xC2, 0, 0, 0, 2, 0]); ONE(m, 1); t = m.now; m.run(1_000_000, lambda: not m.imr & 0x80); P('slow scan (mode 2): FIS starts to count %.0f ms after the command' % ((m.now - t) / 1000))
def capture_interrupted():
    """A capture for 10 frames is given up after 6. What happens to the next one?"""
    for name, c, d, n in (('new capture for 10', None, None, 10), ('new capture for 3', None, None, 3), ('run, C2 01 00', [0xC2, 1, 0, 0, 0, 0], b'', 0), ('new scan mode, C2 00', [0xC2, 0, 0, 0, 1, 0], b'', 0), ('interrupt off first, C3 08 00', [0xC3, 0, 0, 0, 2, 0], b'\x08\0', 0)):
        m = up(); m.scsi([0xC2, 0, 0, 0, 1, 0]); ONE(m, 10); frame(m, 6); m.scsi(c, d) if c else ONE(m, n); P('%-30s frozen at frame %s after it' % (name, frames_to_freeze(m)))
def capture_disturbed():
    """A capture for 5 frames is running. After 2 frames the PC sends another command. Is the picture still whole?"""
    c3 = lambda *b: ([0xC3, 0, 0, 0, len(b), 0], bytes(b))
    for name, c in (('no command', None), ('D0', ([0xD0, 0, 0, 0, 152, 0], b'')), ('E8, 64 KB', ([0xE8] + [0] * 9, b'')), ('E0, new table', ([0xE0] + [0] * 9, bytes(65536))), ('C3 06 00, hold live picture', c3(6, 0)), ('C3 05, cursor', c3(5, 1, 0, 10, 0)),
                    ('EA, 4 bytes', ([0xEA, 0, 0, 0, 0, 0, 0, 0, 4, 0], bytes(4))), ('D2 00', ([0xD2, 0, 0, 0, 0, 0], b'')), ('D3 00', ([0xD3, 0, 0, 0, 0, 0], b''))):
        m = up(); m.scsi([0xC2, 0, 0, 0, 1, 0]); m.scsi([0xD0, 0, 0, 0, 152, 0]); ONE(m, 5); frame(m, 2); n, held = 2, False
        if c:
            m.io, m.trace = [], True; b = m.begin(*c)
            while 'done' not in b: m.run(33_000); m.vblank(); n += 1
            m.sc = None; m.run(1000); m.trace = False; held = any(p == 0x218 and v & 8 for _, p, v in m.io)
        early = bool(c) and FROZEN(m)
        while n < 5: frame(m); n += 1
        m.run(300_000); P('%-30s %s, register D0 %s' % (name, 'memory frozen by the command' if early else 'memory held during the command' if held else 'not disturbed', 'new' if 0xD0 in m.regs() else 'not new'))
def record():
    """The recording of the EPSON route: C1 00 01 (frame counts), C1 00 00 (start)."""
    m = up(); m.scsi([0xC2, 0, 0, 0, 1, 0]); m.scsi([0xC1, 0, 0, 0, 8, 0], bytes((0, 1, 0, 4, 3, 2, 0, 0))); r, o = port_log(m, [0xC1, 0, 0, 0, 4, 0], bytes(4)); P('3 frames ahead, 2 to record. Start:', r[0], o)
    for k in range(1, 6):
        m.io, m.trace = [], True; frame(m); m.trace = False; P('frame %d: %s | table: %s' % (k, ' '.join('%X=%02X' % (p, v) for _, p, v in m.io if 0x210 <= p <= 0x21E or p == 0x160), table_name(m)))
    t = m.now; m.run(3_000_000, lambda: 0xD0 in m.regs() and table_name(m) == 'hold'); P('table changed to "hold", %.1f s after the last frame' % ((m.now - t) / 1e6)); m.run(3_000_000)
    r = m.scsi([0xC2, 0, 0, 0, 1, 0], wait=60_000_000); P('a new scan mode: status %s, table still: %s, picture memory cleared: %s' % (r[0], table_name(m), not any(memory(m, 0))))


def too_long():
    old.too_long((('C0', 131), ('C0', 200), ('C0', 255), ('C1', 64), ('C1', 70), ('C1', 255), ('C3', 64), ('C3', 70), ('C3', 100), ('C3', 255), ('DD', 10), ('DD', 100), ('FA', 1024), ('FA', 1100), ('FA', 3000)))


ALL = {k: v for k, v in {**old.ALL, **globals()}.items() if callable(v) and getattr(v, '__module__', '') in (__name__, 'scenarios')
       and v.__code__.co_argcount == 0 and k not in ('P', 'reset', 'ONE', 'optional_late', 'lv_tables')}   # cable_out replaces optional_late
if __name__ == '__main__':
    if len(sys.argv) == 2: P('##', sys.argv[1]); ALL[sys.argv[1]](); P()
    else:
        with ThreadPoolExecutor(8) as ex:
            run = lambda n: subprocess.run([sys.executable, '-B', __file__, n], capture_output=True, text=True)
            for r in ex.map(run, sys.argv[1:] or ALL): print(r.stdout, r.stderr[-600:], sep='', end='')
