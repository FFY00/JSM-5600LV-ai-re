#!/usr/bin/env python3
"""Runs the stage firmware JV4.01 on a model of boards EF and EH.

Usage: stage_sim.py DUMP             all scenarios, about a minute
       stage_sim.py DUMP NAME...     only these
       stage_sim.py DUMP --send 'gM5\\r3\\r2\\r' [SECONDS]    your own bytes

Needs a C compiler. No serial port is opened. X and Y speeds are calculated from the firmware, Z, R and the clock are
assumed. Nothing was measured.
"""
import ctypes as C, inspect, math, multiprocessing, pathlib, random, subprocess, sys, tempfile
HERE = pathlib.Path(__file__).resolve().parent
D3 = C.c_double * 3
STEP = (-.00025, -.00025, -.0001)          # mm for one count, from the firmware


def build():
    so = tempfile.mktemp(suffix='.so')
    subprocess.run(['cc', '-O2', '-shared', '-fPIC', '-I', str(HERE.parents[3] / 'Tools'), '-o', so, str(HERE / 'stage_board.c')], check=True)
    return so


class Stage:
    def __init__(s, so, rom, out):
        s.L = L = C.CDLL(so); s.rom, s.out = rom, out; L.run.argtypes = [C.c_double]; L.now.restype = C.c_double
        s.cnt, s.lo, s.hi, s.gain = (D3.in_dll(L, n) for n in ('cnt', 'lo', 'hi', 'gain'))
    def int(s, n): return C.c_int.in_dll(s.L, n)
    def say(s, *a): s.out.append(' '.join(str(x) for x in a))
    def fresh(s, axes=3, r=0):
        s.int('fitted').value, s.int('rjump').value = axes, r
        for i in range(3): s.cnt[i], s.lo[i], s.hi[i], s.gain[i] = 0, -1e12, 1e12, 40; (C.c_int * 3).in_dll(s.L, 'stuck')[i] = (C.c_int * 3).in_dll(s.L, 'reverse')[i] = 0
        s.L.boot(s.rom, 0xa5); s.run(3); s.tx()
    def run(s, t):
        r = s.L.run(t)
        if r: raise SystemExit('unknown instruction at %04X' % r)
    def tx(s):
        n = s.int('txn').value; b = bytes((C.c_ubyte * n).in_dll(s.L, 'tx')); s.int('txn').value = 0; return b
    def send(s, b): s.L.send(b, len(b))
    def ask(s, b, t=.5): s.tx(); s.send(b); s.run(t); return s.tx()
    def dac(s): return tuple(s.L.dacv(i) for i in range(3))
    def num(s, a):
        e, m = s.L.peek(a), s.L.peek(a + 1) << 16 | s.L.peek(a + 2) << 8 | s.L.peek(a + 3)
        return (m - (1 << 24 if m & 0x800000 else 0)) / 2 ** 23 * 2. ** (e - 256 if e > 127 else e)
    def put(s, a, v):
        m, e = math.frexp(v); m = round(m * 2 ** 23) & 0xffffff
        for i, b in enumerate((e if v else 0, m >> 16, m >> 8, m)): s.L.poke(a + i, b & 255)
    def lcd(s): b = (C.c_ubyte * 128).in_dll(s.L, 'lcd'); return ['%s' % ''.join(chr(c) if 32 <= c < 127 else '#' for c in b[a:a + 20]) for a in (0, 64)]
    def where(s): return [round(s.cnt[i] * (STEP[i] if i < 2 or not s.int('rjump').value else .0225), 3) + 0. for i in range(3)]
    def move(s, b, t=200):
        """Send, wait until all motors rest, print the end position and the extremes on the way."""
        s.tx(); s.send(b); T = s.L.now(); lo, hi, rest = s.where(), s.where(), 0
        while s.L.now() - T < t and rest < 30:
            s.run(.05); p = s.where(); lo = list(map(min, lo, p)); hi = list(map(max, hi, p)); rest = rest + 1 if not any(s.dac()) else 0
        s.say('%-32r ends at %s, lowest %s, highest %s%s' % (b, p, lo, hi, '' if rest >= 30 else '   STILL DRIVING after %d s, speed values %s' % (t, s.dac())))


def replies(s):
    """Every question, just after power-on"""
    s.fresh()
    for c in b'C?abhicjHM': s.say(chr(c), s.ask(bytes([c])))
    s.say('accesses outside the known circuit:', s.int('wild').value, '(all are writes to 900E by the division routine at A623, harmless)')

def axes_types(s):
    """How the program finds out which stage is fitted"""
    for a, r, t in ((2, 0, 'EH board missing'), (3, 0, 'EH board, link Z'), (3, 1, 'EH board, link R')): s.fresh(a, r); s.say(t, '-> C answers', s.ask(b'C'))

def moves(s):
    """Normal moves: overshoot below the target with gM and GM, none with gZ, GX, GY"""
    s.fresh()
    for b in (b'gZ10\r', b'gM5\r3\r5\r', b'gZ10\r', b'gZ5\r', b'GX7\r', b'GY-1\r', b'GM1\r1\r', b'w', b'L', b'x', b'z'): s.move(b)
    s.say('a', s.ask(b'a'))

def path(s):
    """All three axes run at the same time"""
    s.fresh(); s.send(b'gM5\r3\r2\r')
    for k in range(10): s.run(1); s.say(k + 1, 's', s.where(), 'speed values', s.dac())

def bad_input(s):
    """Wrong or extreme numbers"""
    s.fresh()
    for b in (b'GX1000\r', b'GX\r', b'GXabc\r', b'gZ1000\r', b'GQ5\r', b'gQ5\r', b'gX3\r', b'X101\r', b'gZ-98\r'): s.move(b, 15)

def pc_backlash(s):
    """Overshoot with the value of the supplied semmgr.ini, -0.05: F3 at PC start, F4 only with the backlash correction of MS.EXE"""
    s.fresh(); s.ask(b'F3-0.05\r', 2); s.move(b'gZ10\r'); s.move(b'gM5\r3\r5\r'); s.ask(b'F4-0.05\r', 2); s.move(b'gZ10\r'); s.move(b'gM5\r3\r5\r')

def pc_start(s):
    """What MS.EXE sends at start with the supplied semmgr.ini, on a Z stage: F3-0.05, then F55. And with RBACKLASH=0"""
    for r in (b'5', b'0'):
        s.fresh(); s.ask(b'F3-0.05\r', 2); s.move(b'F5' + r + b'\r'); s.say('   backlash XY, Z, R', *(round(s.num(a), 3) for a in (0x1830, 0x121c, 0x12e0)), 'answer to a', s.ask(b'a'))
    s.fresh(3, 1); s.move(b'F55\r'); s.say('   the same with an R stage: no movement')

def lost_letter(s):
    """DANGER: a move sent while a backlash loop is running. The first letter only aborts the loop, the rest is taken as a new command"""
    for first in (b'L', b'w', b'F55\r', b'gZ15\r', b'GX15\r'):
        for second in (b'gZ20.000\r', b'GX21.500\r', b'GM21.500\r27.250\r', b'gM21.500\r27.250\r20.000\r'):
            s.fresh(); s.send(first); s.run(.5); s.send(second); s.run(60); s.say('%-10r then %-32r after 60 s at %s, speed values %s' % (first, second, s.where(), s.dac()))
    s.fresh(); s.hi[2] = 30000; s.send(b'w'); s.run(.5); s.send(b'gZ20.000\r'); s.run(60); s.say('with a lower Z switch at -3: stops at', s.where(), s.dac())
    s.fresh(); s.send(b'w'); s.run(.5); s.send(b'A'); s.run(.5); s.send(b'gZ20.000\r'); s.run(60); s.say('w, then A, then gZ20: at', s.where(), s.dac())

def switch_move(s):
    """A limit switch in the way of a move, at X = 3"""
    s.fresh(); s.lo[0] = -12000; s.move(b'GX5\r'); s.say('?', s.ask(b'?')); s.move(b'GX-1\r'); s.say('?', s.ask(b'?'))

def jog_signs(s):
    """Direction of the speed commands"""
    for b in (b'X20\r', b'X-20\r', b'Y20\r', b'Z20\r', b'Z-20\r', b'W50\r0\r', b'W50\r90\r', b'W50\r180\r'): s.fresh(); s.send(b); s.run(3); s.say(b, s.where())

def jog_switch(s):
    """Z running into its lower switch at -1, then again, then away"""
    s.fresh(); s.hi[2] = 10000; s.send(b'Z20\r'); s.run(20); s.say(s.where(), s.dac(), s.ask(b'b'))
    s.send(b'Z20\r'); s.run(1); s.say('again', s.dac()); s.send(b'Z-20\r'); s.run(2); s.say('away', s.dac(), s.where())

def pc_silent(s):
    """A speed command when nothing more is sent"""
    s.fresh(); s.send(b'X20\r'); s.run(120); s.say('after 120 s', s.where(), s.dac()); s.ask(b'A'); s.say('after A', s.dac())

def cut_command(s):
    """Z running, switch at -1, then a command that breaks off: is the switch still watched, and does A work?"""
    for b in (b'X', b'W50\r', b'GX', b'gM5\r', b'F', b'F3', b'P', b'd', b'O'):
        s.fresh(); s.hi[2] = 10000; s.send(b'Z20\r'); s.run(1); s.send(b); s.run(20); r = [s.dac()[2]]; s.send(b'A'); s.run(3); r.append(s.dac()[2])
        s.say('%-9r 20 s later: Z speed value %3d, real Z %.2f, program thinks %.2f; after A: %d' % (b, r[0], s.where()[2], s.num(0x127c), r[1]))

STOP = b'A\r\r\r\r\rA'   # A first: quickest if the program listens. Five CR: end a half command. Then A again

def rescue(s):
    """Five CR, then A, after every kind of broken command"""
    bad = []
    for b in (b'', b'd', b'P', b'l', b'G', b'GX', b'GM', b'GM5\r', b'g', b'gM', b'gZ', b'k', b'kM', b'F', b'F1', b'F2', b'F3', b'F4', b'F5', b'F6', b'F7', b'F8', b'O', b'e', b'm', b'X', b'Y', b'Z', b'R', b'W', b'W50\r'):
        s.fresh(); s.send(b'Z20\r'); s.run(.6); s.send(b); s.run(2); s.send(b'\r\r\r\r\rA'); s.run(2)
        if any(s.dac()) or len(s.ask(b'a')) != 23: bad.append(b)
    s.say('31 cases, not stopped or not answering:', bad)

def new_command(s):
    """New commands during a move"""
    s.fresh(); s.send(b'GX5\r'); s.run(1); s.say('questions during a move', s.ask(b'?', .3), s.ask(b'H', .3)); s.ask(b'A', .3); s.say('A', s.dac(), s.where())
    s.send(b'GX5\r'); s.run(.5); s.move(b'GX-2\r'); s.send(b'GX5\r'); s.run(.5); s.send(b'X5\r'); s.run(12); s.say('X5 sent during GX5: ends at', s.where(), s.dac())

def encoder_dead(s):
    """An encoder gives no pulses: from the start of a move, or from 1 s into it. Also with a speed command"""
    for axis, b, q in ((0, b'GX15\r', b'?'), (2, b'gZ15\r', b'b')):
        for wait in (0, 1):
            s.fresh(); s.send(b) if wait else None; s.run(wait); (C.c_int * 3).in_dll(s.L, 'stuck')[axis] = 1; s.send(b) if not wait else None; r = []
            for t in (1, 9, 50, 60): s.run(t); r.append(s.dac()[axis])
            s.say(b, 'pulses stop after %d s: speed value after 1, 10, 60, 120 s' % wait, r, 'answer', s.ask(q)); s.ask(b'A'); s.say('   A', s.dac())
    s.fresh(); (C.c_int * 3).in_dll(s.L, 'stuck')[0] = 1; s.send(b'X20\r'); s.run(120); s.say(b'X20\r', 'speed value after 120 s', s.dac()[0])

def set_position(s):
    """O, e and T"""
    s.fresh(); s.ask(b'O12.5\r-3\r\r', 2); s.ask(b'e20\r\r', 2); s.say('after O12.5 -3 and e20', s.ask(b'a')); s.ask(b'T', 2); s.say('after T', s.ask(b'a'))

def power_cycle(s):
    """What survives switching off"""
    s.fresh(); s.move(b'gM3\r2\r1\r'); s.ask(b'F31.5\r', 3); s.say('XY backlash set to', round(s.num(0x1830), 3)); s.L.reboot(); s.run(3)
    s.say('after power-on: backlash', round(s.num(0x1830), 3), 'position', s.ask(b'a'))

def origin(s):
    """The origin search of MS.EXE 5.26 for an XYZ stage, with its exact bytes"""
    s.fresh(); s.hi[0] = s.hi[1] = 20000; s.lo[2] = -60000; s.move(b'gM-97.000\r-55.000\r60.000\r'); s.say('status', s.ask(b'H'), s.ask(b'b'))
    s.ask(b'O-0.75\r-0.75\r\r', 2); s.ask(b'e48.75\r\r', 2); s.say('declared', s.ask(b'a')); s.move(b'gM23.000\r25.000\r20.000\r', 400); s.say('a', s.ask(b'a'))

def speeds(s):
    """Calculated times, if the firmware's speed unit is mm/s. Z assumes the same counts/s as X and Y. Two clocks, because the real one is not known"""
    hz = C.c_double.in_dll(s.L, 'HZ')
    def rest(b, wait=.15):
        s.tx(); s.send(b); t = s.L.now(); last = t
        while s.L.now() - t < 200 and s.L.now() - last < 1.5:
            s.run(.02)
            if any(s.dac()): last = s.L.now()
        return round(last - t, 1)
    for f in (1e6, 2e6):
        hz.value = f; r = []
        for b in (b'GX1\r', b'GX5\r', b'GX25\r', b'gZ10\r'): s.fresh(); r.append('%s %s s' % (b.decode().strip(), rest(b)))
        for p in (b'', b'F3-0.05\r', b'F3-0.05\rF4-0.05\r'):
            for b in (b'L', b'w'):
                s.fresh(); s.ask(p, 3) if p else None; r.append('%s%s %s s' % (p.decode().replace('\r', ' '), b.decode(), rest(b)))
        s.say('%d MHz:' % (f / 1e6), ', '.join(r))
    hz.value = 2e6

def r_stage(s):
    """Rotation instead of Z. The invented motor speed matters most here"""
    s.fresh(3, 1); s.move(b'kR90\r'); s.say('h', s.ask(b'h')); s.move(b'kM1\r2\r45\r'); s.say('h', s.ask(b'h')); s.move(b'kR370\r', 10)


def every_byte(s):
    """Each of the 256 byte values alone, after power-on. The bytes > 9 A T o act too, but not in this state"""
    keep = {0x11e2: 'stage type', 0x1130: 'third axis', 0x1180: 'range', 0x2e77: 'Z/R percent', 0x1186: 'power switch', 0x1121: 'baud rate'}; quiet = 0
    for b in range(256):
        s.fresh(); old = {a: s.L.peek(a) for a in keep}; s.send(bytes([b])); run = set()
        for i in range(30): s.run(.1); run |= {'XYZ'[i] for i in range(3) if s.dac()[i]}
        a = s.tx(); new = [n for k, n in keep.items() if s.L.peek(k) != old[k]]; n, w = 0, s.ask(b'C')
        while w not in (b'1', b'2', b'3') and n < 9: s.ask(b'\r', .6); n += 1; w = s.ask(b'C')
        if a or run or new or n: s.say(repr(chr(b)), 'answer', a, *(['moves ' + ''.join(sorted(run))] if run else []), *(['changes ' + ', '.join(new)] if new else []), *(['waiting for more'] if n and not run else []))
        else: quiet += 1
    s.say(quiet, 'values without a visible effect')

def byte_in_move(s):
    """Each of the 256 byte values during the move GX15"""
    g = {}
    for b in range(256):
        s.fresh(); s.send(b'GX15\r'); s.run(1); s.tx(); s.send(bytes([b])); s.run(.4); a = s.tx()
        g.setdefault(('answered' if a else 'no answer') + (', move goes on' if s.dac()[0] else ', move STOPS'), []).append(chr(b))
    for k, v in g.items(): s.say(k + ':', ' '.join(v) if len(v) < 60 else '%d other values, C included. They are lost' % len(v))

def refused_number(s):
    """DANGER: the first number is refused. The rest is then read as new commands"""
    for b in (b'GM1000\r5\r', b'GM1000\r27.25\r', b'gM1000\r27.25\r20\r', b'gM5\r1000\r20\r', b'gM5\r3\r1000\r', b'gM\r3\r20\r', b'W101\r45\r', b'W\r45\r', b'W50\r360\r', b'W50\r\r'): s.fresh(); s.move(b, 20)

def number_text(s):
    """How numbers may be written"""
    for b in (b'GM5,3,', b'GX5\r\n', b'GX 5\r', b'GX+5\r', b'GX05.100\r', b'GX5.12345678\r', b'GX-0005.5\r', b'GX5~6\r', b'GX5-\r', b'GX--5\r', b'GX1e1\r', b'GX5.5.5\r'): s.fresh(); s.move(b, 40)

def wrong_axis(s):
    """Commands for an axis that is not fitted. R20 and Z20 drive the same motor"""
    for name, a, r, cmds in (('Z stage', 3, 0, (b'R20\r', b'R-20\r', b'kR10\r', b'v', b'r')), ('R stage', 3, 1, (b'Z20\r', b'gZ10\r', b'gM2\r1\r10\r', b'w', b'z')), ('XY stage', 2, 0, (b'gZ5\r', b'gM2\r1\r5\r', b'w', b'z'))):
        for b in cmds: s.fresh(a, r); s.move(b, 9); s.out[-1] = name + ' ' + s.out[-1]
    s.fresh(); s.move(b'kM2\r1\r10\r', 9); s.out[-1] += ' (before the first g)'; s.fresh(); s.move(b'gZ1\r'); s.move(b'kM2\r1\r10\r', 9); s.out[-1] += ' (after a g)'
    s.fresh(); s.ask(b'm45\r', 1); s.say('Z stage, m45, then a:', s.ask(b'a'))

def type_changed(s):
    """DANGER: n or F1 changes the stage type of a Z stage. The Z switches are then not watched. Lower Z switch at -1, hard end at -1.02"""
    for pre in (b'', b'n', b'F13', b'F11', b'no'):
        for b in (b'Z20\r', b'R20\r'):
            s.fresh(); s.hi[2] = 10000; s.ask(pre, 1); s.send(b); s.run(20); s.say('%-6r %-8r real Z %.3f, speed value %d%s' % (pre, b, s.where()[2], s.dac()[2], ' STILL DRIVING into the end' if s.dac()[2] else ''))

def long_z(s):
    """Z over more than 65.5 mm: the calculation overflows"""
    for b in (b'gZ65\r', b'gZ66\r', b'gZ80\r', b'GX80\r'): s.fresh(); s.move(b, 100)

def set_details(s):
    """O and e: limits, the value 999, missing numbers. Before each: O1 2, e3"""
    for b in (b'O-99\r-99\r', b'O-100\r5\r', b'O998.9\r999\r', b'O999\r5\r', b'O1000\r5\r', b'O5\r\r', b'O\r5\r', b'e-99\r', b'e998\r', b'e999\r', b'e\r'):
        s.fresh(); s.ask(b'O1\r2\r', 2); s.ask(b'e3\r', 2); s.ask(b, 5); s.say('%-16r' % b, s.ask(b'a'), 'speed values', s.dac())
    for b in (b'O', b'e5\r', b'm5\r', b'T', b'F9'): s.fresh(); s.ask(b'X20\r', 2); s.ask(b, 1); s.say('X running, then', b, 'speed values', s.dac())

def reply_width(s):
    """Answers keep their length for large values, but lose decimals"""
    for x, y, z in ((-99, 999, 998.9996), (-100.5, -1234.5, -150), (12345.678, 0, 0), (9.9999, 10.0001, 9.9995), (-9.9996, -0.0004, 100)):
        s.fresh(); [s.put(a, -v) for a, v in ((0x183c, x), (0x1840, y), (0x1844, z))]; s.run(.5); s.say((x, y, z), s.ask(b'a'), s.ask(b'?'), s.ask(b'b'))

def ranges(s):
    """P, d, l, < and >: speed value and range at 100 percent, without magnification code and at x18 and x2300"""
    for m in (0xff, 0, 0x44):
        for p in (b'', b'P1', b'P2', b'P3', b'P0', b'P\r', b'<', b'<<<', b'<<>', b'd1', b'd2', b'd3', b'l1', b'l2', b'l3'):
            s.fresh(); s.int('mag').value = m; s.run(.5); s.ask(p, 2); s.ask(b'X100\rZ100\r', 4); c = s.L.control()
            s.say('code %02X %-6r' % (m, p), 'X %3d range %d, Z %3d%s' % (s.dac()[0], 3 - (c >> 5 & 3), s.dac()[2], ', slow Z range' if c & 8 else '')); s.int('mag').value = 0xff

def mag_codes(s):
    """Every magnification code on EF5, answer to M. The code is five bits of digits and three bits of decade"""
    s.fresh(); r = []
    for c in range(0x89): s.int('mag').value = c; s.run(.1); r.append('%02X=%s' % (c, s.ask(b'M', .1).decode().strip()))
    for i in range(0, len(r), 16): s.say(*r[i:i + 16])
    for c in (0x18, 0x20, 0x38, 0x40, 0x4f, 0x58, 0x67, 0x78): s.fresh(); s.int('mag').value = c; s.run(.3); m = s.ask(b'M', .3).decode().strip(); s.ask(b'X100\r', 4); a = s.where()[0]; s.run(3); s.say('x' + m, 'X100: speed value %d, range %d, %.3f mm/s' % (s.dac()[0], 3 - (s.L.control() >> 5 & 3), (s.where()[0] - a) / 3))
    s.int('mag').value = 0xff

def menus(s):
    """F menus with good and bad values"""
    for b in (b'F2100\r2\r3\r100\r', b'F2300\r', b'F2\r\r\r1001\r', b'F2-5\r\r\r\r', b'F20\r\r\r\r', b'F2\r\r\r0\r', b'F31000\r', b'F6', b'F6\r', b'F7100\r5\r', b'F89600\r', b'F81234\r', b'F0', b'F\r', b'Fx'):
        s.fresh(); s.ask(b, 5); c = s.ask(b'C'); w = lambda a: (s.L.peek(a) << 8 | s.L.peek(a + 1)) - (65536 if s.L.peek(a) > 127 else 0)
        s.say('%-24r' % b, 'ready' if c else 'STILL WAITING', '| X largest, ramp up, smallest, ramp down', w(0x11e8), w(0x11ec), w(0x11e6), w(0x11ea), '| Z', w(0x11f6), w(0x11f4), '| backlash XY', round(s.num(0x1830), 3), '| baud number', s.L.peek(0x1121))
    for b in (b'F2-5\r\r\r\r', b'F20\r\r\r\r', b'F2\r\r\r0\r'): s.fresh(); s.ask(b, 4); s.send(b'GX2\r'); s.run(30); s.say(b, 'then GX2 for 30 s:', s.where()[0], s.ask(b'?'))
    s.fresh(); s.ask(b'F31000\r', 3); s.send(b'L'); s.run(30); s.say('F31000 then L for 30 s', s.where(), s.dac())

def stuck_switch(s):
    """One switch input stuck at active, after power-on"""
    for f, t in ((0x81, 'X+'), (0x82, 'X-'), (0x84, 'Y+'), (0x88, 'Y-'), (0x90, 'Z+'), (0xa0, 'Z-'), (0x83, 'X+ and X-'), (0xff, 'all')):
        s.fresh(); s.int('force').value = f; a = s.ask(b'H'), s.ask(b'c'); s.ask(b'gM2\r2\r2\r', 15); u = s.where(); s.ask(b'gM-2\r-2\r-2\r', 25); s.say('%-10s H, c' % t, *a, 'gM 2 2 2 reaches', u, 'then gM -2 -2 -2', s.where()); s.int('force').value = -1

def power_on_ports(s):
    """What the switch inputs read at power-on decides the stage type"""
    for f in (0x80, 0x90, 0xa0, 0xb0, 0xff, 0x7f, 0x00): s.int('force').value = f; s.fresh(); s.say('%02X' % f, 'C', s.ask(b'C'), 'H', s.ask(b'H'), 'c', s.ask(b'c'), 'b', s.ask(b'b')); s.int('force').value = -1

def reversed_encoder(s):
    """Encoder or motor connected the wrong way round: every move runs away, up to a switch at 5 mm"""
    for ax, b in ((0, b'GX2\r'), (0, b'GX-2\r'), (2, b'gZ2\r'), (2, b'gZ-2\r')):
        s.fresh(); (C.c_int * 3).in_dll(s.L, 'reverse')[ax] = 1; s.lo[0], s.hi[0], s.lo[2], s.hi[2] = -20000, 20000, -50000, 50000; s.move(b, 30); s.say('   answer', s.ask(b'?'), s.ask(b'b'))

def power_loss(s):
    """Power fails or the board resets while running"""
    for b in (b'gM5\r3\r5\r', b'X100\r', b'w'):
        for t in (1, 3): s.fresh(); s.send(b); s.run(t); s.L.reboot(); s.run(3); s.say(b, 'reset after', t, 's: real', s.where(), 'answer', s.ask(b'a'), 'speed values', s.dac())

def empty_memory(s):
    """IC5 empty or with random contents. Then the start of MS.EXE, or T"""
    def boot(f):
        s.fresh(); s.L.boot(s.rom, f if f >= 0 else 0)
        if f < 0: [s.L.poke(a, random.randrange(256)) for a in range(0x1000, 0x3000)]; s.L.reboot()
        s.run(3); s.tx()
    for f in (0, 0xff, 0x15, 1): boot(f); a = s.ask(b'C'), s.ask(b'a'); s.ask(b'F3-0.05\r', 2); s.ask(b'F55\r', 8); b = s.ask(b'a'); boot(f); s.ask(b'T', 2); s.say('filled with %02X:' % f, *a, 'after the start of MS.EXE', b, 'after T', s.ask(b'a'))
    random.seed(1); r = {}
    for n in range(100): boot(-1); a = s.ask(b'a'); k = 'zero' if a == b'  0.000   0.000   0.000' else 'wrong numbers' if len(a) == 23 else 'answer too short'; r[k] = r.get(k, 0) + 1
    s.say('100 random fillings, answer to a:', r)

def keypad(s):
    """The keypad and display that the program supports. The display is shown as two lines"""
    keys = [s.rom[0xa686 + 4 * r:0xa68a + 4 * r] for r in range(6)]; s.say('key rows', *keys)
    def press(t, hold=.1):
        for ch in t.encode():
            r = next(i for i in range(6) if ch in keys[i]); s.int('key').value = 16 << keys[r].index(ch) | r + 1; s.run(hold); s.int('key').value = 0; s.run(.3)
    s.fresh(); s.say('rest     ', s.lcd()); press('7'); s.say('7        ', s.lcd()); press('12\r'); s.say('1 2 Enter', s.lcd()); press('1\r'); s.run(6); s.say('1 Enter  ', s.lcd())
    press('0'); s.say('0        ', s.lcd()); press('>', 2); s.say('> held   ', s.lcd()); press('6'); s.say('6        ', s.lcd()); press('\r'); press('3'); s.say('3        ', s.lcd()); press('20\r'); s.run(1); s.say('20 Enter ', s.lcd()); press('9'); s.say('9        ', s.dac())
    s.int('mag').value = 0x44; s.run(.5); s.say('x2300    ', s.lcd()); s.int('mag').value = 0xff
    s.fresh(); s.move(b'gM3\r2\r1\r'); s.int('key').value = 16 | 4; s.L.reboot(); s.run(3); s.int('key').value = 0; s.run(.5); s.say('9 held at power-on: position', s.ask(b'a'), 'R direction', s.L.peek(0x11a3))
    s.fresh(); s.int('box').value = 4; s.run(.5); s.say('0800 reads 4: H, c, ?', s.ask(b'H'), s.ask(b'c'), s.ask(b'?')); s.int('box').value = 0
    for k in (1, 2, 4, 8, 15): s.int('key').value = -k; s.fresh(); a = s.ask(b'C'); s.ask(b'X50\r', 4); s.say('data lines of the keypad stuck at', k, ': C', a, 'range', s.L.peek(0x1180), 'X50 for 4 s', s.where()[0]); s.int('key').value = 0

def overflow(s):
    """More bytes than the buffer of 2048 holds"""
    for n in (1000, 2040, 2100, 5000): s.fresh(); s.send(b'H' * n); s.run(80); s.say(n, 'questions H at once:', len(s.tx()), 'answers')

def noise(s):
    """100 random bytes, 200 times, all switches at 20 mm: what a wrong baud rate or another program on this port can do"""
    random.seed(2); r = {'nothing moved': 0, 'moved': 0, 'still running after 6 s': 0}
    for n in range(200):
        s.fresh(); s.lo[:], s.hi[:] = [-80000] * 3, [80000] * 3; s.send(bytes(random.randrange(256) for i in range(100))); p = 0
        for i in range(12): s.run(.5); p = max(p, *map(abs, s.where()))
        r['still running after 6 s' if any(s.dac()) else 'moved' if p > .01 else 'nothing moved'] += 1
    s.say(r)

def odd_orders(s):
    """300 random series of 2 to 8 commands, whole and broken, at random moments. Then five CR and A. Fixed seed"""
    random.seed(3); cmds = [c.encode() for c in 'A|GX5\r|GY-3\r|GM2\r2\r|gM1\r2\r3\r|gZ4\r|L|w|x|y|z|v|r|X20\r|Y-30\r|Z10\r|Z-20\r|R10\r|W50\r200\r|P1|P3|d1|l2|F3-0.05\r|F40.1\r|F55\r|F6|F2\r\r\r\r|O1\r1\r|e5\r|m5\r|n|o|T|?|a|H|c|C|M|<|>|kR5\r|k|G|g|F|O|X|W|\r|5|7|F9|F0|GX|gM1\r'.split('|')]
    bad, over = [], 0
    for n in range(300):
        s.fresh(); s.lo[:], s.hi[:] = [-20000, -20000, -50000], [20000, 20000, 50000]; q = []
        for i in range(random.randrange(2, 9)): c = random.choice(cmds); q.append(c); s.send(c); s.run(random.choice((.05, .3, 1, 3)))
        s.run(4); over += any(s.cnt[i] > s.hi[i] + 150 or s.cnt[i] < s.lo[i] - 150 for i in range(3)); s.send(b'\r\r\r\r\rA'); s.run(2)
        if any(s.dac()) or s.ask(b'C') not in (b'2', b'3'): bad.append(q)
    s.say('not stopped or not answering:', bad); s.say('series that pushed an axis past its switch, because the program was waiting:', over)

def timing(s):
    """Processor cycles. Divide by the clock for seconds: 1000 thousand cycles are 1 s at 1 MHz. The clock is not known"""
    s.L.until.argtypes = [C.c_int, C.c_double]; s.L.cycles.restype = C.c_double
    for m, t in ((0xff, 'no magnification code'), (0x44, 'with code')):
        for name, b in (('at rest', b''), ('speed command', b'X20\r'), ('move', b'GX60\r')):
            s.fresh(); s.int('mag').value = m; s.send(b); s.run(1.5); s.L.until(0x3ffe, 1.); c = [s.L.until(0x3ffe, 1.) for i in range(20)]; s.say('%-22s %-14s one loop %5.1f to %5.1f thousand' % (t, name, min(c) / 1e3, max(c) / 1e3)); s.int('mag').value = 0xff
    for q in b'C?abHM':
        s.fresh(); s.send(bytes([q])); t = s.L.cycles()
        while not s.int('txn').value: s.run(.0002)
        s.say(chr(q), 'first byte of the answer after %.0f thousand' % ((s.L.cycles() - t) / 1e3))
    for b in (b'A', b'X20\r', b'gZ5.000\r', b'GM5.000\r5.000\r', b'gM5.000\r5.000\r5.000\r'):
        s.fresh(); s.ask(b'X20\r', 1) if b == b'A' else None; s.send(b); t = s.L.cycles()
        while any(s.dac()) == (b == b'A'): s.run(.001)
        s.say(b, 'motor reacts after %.0f thousand' % ((s.L.cycles() - t) / 1e3))

def fast_axis(s):
    """How fast an axis may turn before the program loses count"""
    for g in (40, 200, 400, 800): s.fresh(); s.gain[0] = g; s.ask(b'X100\r', 4); s.ask(b'A', .5); s.say('%.0f mm/s: real %.2f, answer' % (g * .05, s.where()[0]), s.ask(b'?'))

def model_number(s):
    """Three special stage models that the program knows from a number in IC5 (11E0). Nothing in the program writes it"""
    for m in (0, 7, 8, 10):
        s.fresh(); s.L.poke(0x11e0, 0); s.L.poke(0x11e1, m); s.L.reboot(); s.run(3); s.tx(); s.move(b'gM2\r1\r1\r', 30); a = s.ask(b'?'), 'drives ' + ('on' if s.L.control() & 16 else 'OFF'); s.ask(b'O-500\r1\r', 3); s.say('  model', m, *a, 'after O-500 1', s.ask(b'?'))
    s.L.poke(0x11e1, 0)


def origin_example(s):
    """The origin search from 5-serial-protocol.md"""
    s.fresh(); s.ask(b'O5\r5\r', 2); s.ask(b'e20\r', 2); s.lo[:], s.hi[:] = [-90000, -90000, -300000], [100000, 100000, 300000]
    for c, q, want in ((b'gZ70.000\r', b'c', b'3'), (b'GX-97.000\r', b'H', b'2'), (b'GY-55.000\r', b'H', b'8')):
        s.ask(b'A', .3); s.send(c); s.run(2); n = 0
        while s.ask(q, .3) != want and n < 300: n += 1
        s.say(c, 'switch', want, 'reached' if n < 300 else 'NOT reached', 'real', s.where())
    s.ask(b'A', .3); s.ask(b'O-0.750\r-0.750\r', 2); s.ask(b'e48.750\r', 2); s.say('position set', s.ask(b'a'))

def hunting(s):
    """Fine positioning of Z against the assumed clock and Z speed (at value 200). Six moves each. "never" = still driving after a long time"""
    for hz in (1e6, 2e6):
        C.c_double.in_dll(s.L, 'HZ').value = hz
        for g in (20, 40, 80, 120):
            for pre, q in ((b'', b''), (b'', b'a'), (b'F750\r2\r', b'a')):
                bad, err = 0, 0
                for d in (-7.3, 3.2, -4.1, 8, -8, 1.7):
                    s.fresh(); s.gain[2] = g; s.ask(pre, 3) if pre else None; s.send(b'gZ%.3f\r' % d); quiet, t = 0, s.L.now() + 25 + abs(d) * 100 / g * (4 if pre else 1)
                    while quiet < 1.6 and s.L.now() < t: s.send(q); s.run(.3); quiet = 0 if any(s.dac()) else quiet + .3
                    if quiet < 1.6: bad += 1
                    else: err = max(err, abs(s.where()[2] - d))
                s.say('clock %.0f MHz, Z %.1f mm/s, %s, %s' % (hz / 1e6, g * .02, 'position asked every 0.3 s' if q else 'nothing asked', 'after F7 50 2' if pre else 'normal settings'), '| never', bad, '| worst error %.3f' % err)
    C.c_double.in_dll(s.L, 'HZ').value = 2e6

def client(s):
    """tools/stage_client.py on the emulator: normal moves, and what it does with faults. Lower ends of the travel at -1"""
    client_at(s, 2e6); client_at(s, 1e6); C.c_double.in_dll(s.L, 'HZ').value = 2e6

def client_at(s, hz):
    C.c_double.in_dll(s.L, 'HZ').value = hz; s.say('processor clock %.0f MHz' % (hz / 1e6))
    sys.path.insert(0, str(HERE)); import stage_client as K
    class Port:
        def write(p, b): s.send(b)
        def reset_input_buffer(p): s.tx()
        def read(p, n):
            t = s.L.now()
            while s.int('txn').value < n and s.L.now() < t + 2: s.run(.002)
            return s.tx()[:n]
    for name, before, broken, moves in (
            ('normal', b'', None, ((5, 6, 20), (5, 6, 12), (1, 1, 30), (1, 1, 30))), ('outside', b'', None, ((5, 6, 4), (30, 6, 20), (0.2, 6, 20))),
            ('Z running at start', b'Z20\r', None, ((2, 2, 20),)), ('half command at start', b'gM5\r', None, ((2, 2, 20),)), ('F2 menu open at start', b'F2', None, ((2, 2, 20),)), ('backlash loop at start', b'w', None, ((2, 2, 20),)),
            ('switch at X = 3', b'', 'switch', ((5, 6, 20),)), ('Y encoder dead', b'', 'encoder', ((5, 6, 20),)), ('X encoder reversed', b'', 'reverse', ((5, 6, 20),))):
        s.fresh(); s.ask(b'O2\r2\r', 2); s.ask(b'e20\r', 2); s.lo[:] = [-90000, -90000, -210000]; s.hi[:] = [12000, 12000, 210000]; s.ask(before, .5 if before else 0)
        if broken == 'switch': s.lo[0] = -4000
        if broken == 'encoder': (C.c_int * 3).in_dll(s.L, 'stuck')[1] = 1
        if broken == 'reverse': (C.c_int * 3).in_dll(s.L, 'reverse')[0] = 1
        try:
            k = K.Stage(Port(), ((0, 25), (0, 25), (10, 45)), s.run, s.L.now)
            for m in moves:
                try: t = s.L.now(); k.move(*m); s.say('%-24s' % name, m, 'arrived', k.position(), 'in %.0f s' % (s.L.now() - t))
                except K.StageError as e: s.run(1); s.say('%-24s' % name, m, 'refused or stopped:', e, '| speed values', s.dac())
        except K.StageError as e: s.run(1); s.say('%-24s' % name, 'not started:', e, '| speed values', s.dac())

def stop_first(s):
    """A, five CR, A: after 47 kinds of command start in 6 stages, standing still and in 3 kinds of movement. Then the worst stop time of 25 moments"""
    n, bad, hz = 0, [], C.c_double.in_dll(s.L, 'HZ')
    for p in b'GM GX GY gM gZ gX gA kM kR O e m F1 F2 F3 F4 F5 F6 F7 F8 F9 F0 X Y Z R W P d l G g k F 0 1 2 3 4 7 8 - n o'.split():
        for q in (b'', b'5', b'5\r', b'5\r5', b'-', b'5\r5\r'):
            for run in (b'', b'X30\r', b'w', b'gM5\r5\r5\r'):
                s.fresh(); s.send(run); s.run(.7); s.send(p + q); s.run(1); s.send(STOP); s.run(3); n += 1
                if any(s.dac()) or s.ask(b'C', .6) not in (b'2', b'3') or s.L.peek(0x1121) != 15: bad.append((run, p + q))
    s.say(n, 'cases, not stopped or not answering:', bad)
    for f in (1e6, 2e6):
        hz.value = f
        for code, name in ((0xff, 'no magnification code'), (0x18, 'code 18')):
            for run in (b'X100\r', b'gM20\r20\r20\r', b'w'):
                r = []
                for q in (b'A', b'\r\r\r\r\rA', STOP):
                    w = 0
                    for i in range(25):
                        s.fresh(); s.int('mag').value = code; s.run(.2); s.send(run); s.run(1.6 + i * .0137)
                        if not any(s.dac()): continue
                        s.send(q); t = s.L.now()
                        while any(s.dac()) and s.L.now() - t < 5: s.run(.001)
                        w = max(w, s.L.now() - t)
                    r.append(round(w, 2))
                s.say('%d MHz, %s, during' % (f / 1e6, name), run, 's until the motors stop: A', r[0], '| five CR, A', r[1], '| A, five CR, A', r[2])
    hz.value = 2e6; s.int('mag').value = 0xff

def empty_baud(s):
    """F8 without a number takes the last whole number that was read"""
    for run in (b'', b'X20\r', b'X50\r', b'X75\r', b'X110\r', b'W50\r45\r'):
        s.fresh(); s.ask(run, 1); s.ask(b'F8\r', 2); s.say(run, 'then F8 CR: baud number', s.L.peek(0x1121), '(15 = 19200, 1 = 50)')
    s.fresh(); s.ask(b'X50\r', 1); s.ask(b'F8', .5); s.ask(STOP, 2); s.say('X50, then F8 cut off, then the stop bytes: baud number', s.L.peek(0x1121))

def r_numbers(s):
    """Numbers for R: which are taken, and what more than 360 does. Stage XYR"""
    for b in (b'm-5\r', b'm-0.001\r', b'm5\r', b'm370\r'): s.fresh(3, 1); s.ask(b'm7\r', 2); s.ask(b, 2); s.say('at 7:', b, s.ask(b'i'))
    for b in (b'kR-5\r', b'kR350\r', b'kR370\r', b'kR450\r'): s.fresh(3, 1); s.gain[2] = 10; s.ask(b'm7\r', 2); s.send(b); s.run(90); s.say('at 7:', b, 'after 90 s', s.ask(b'i'), s.dac())
    s.fresh(); s.ask(b'e7\r', 2); s.ask(b'm-5\r', 2); s.say('Z stage at 7: m-5', s.ask(b'b'))
    s.fresh(3, 1); s.gain[2] = 10; s.ask(b'm200\r', 2); s.send(b'kR370\r'); s.run(90); s.say('at 200: kR370 after 90 s', s.ask(b'i'))

def first_answer(s):
    """How long after power-on the first question is answered, for two clocks. And how long F8 shows its error message"""
    hz = C.c_double.in_dll(s.L, 'HZ')
    for f in (1e6, 2e6):
        hz.value = f; t = 0
        while True:
            t += .02; s.fresh(); s.L.boot(s.rom, 0xa5); s.run(t); s.tx()
            s.send(b'C'); w = s.L.now()
            while s.L.now() - w < .6 and not s.int('txn').value: s.run(.01)
            if s.tx(): t += s.L.now() - w; break
        s.fresh(); s.send(b'F81\r'); w = s.L.now(); s.run(.3); s.send(b'?')
        s.tx()
        while not s.tx() and s.L.now() - w < 10: s.run(.01)
        s.say('%d MHz: the first answer comes %.2f s after reset. A question after F81 CR waits %.1f s' % (f / 1e6, t, s.L.now() - w))
    hz.value = 2e6

def holder3(s):
    """MS.EXE 5.26 starts with holder 3 saved: F3, F5 and then e-10.000, because it has not read the position yet"""
    for r in (b'5', b'0'):
        s.fresh(); s.ask(b'O3\r2\r', 2); s.ask(b'e20\r', 2); a = s.ask(b'a'); s.send(b'F3-0.05\rF5' + r + b'\re-10.000\r\r'); s.run(12); s.say('RBACKLASH', r, ': before', a, 'after', s.ask(b'a'))
    s.L.reboot(); s.run(3); s.say('after power off and on', s.ask(b'a'))

def range_test(s):
    """Speeds to expect in the tests of the troubleshooting page: with and without a magnification code"""
    for code in (0xff, 0x18, 0x38, 0x58):
        r = []
        for p in (b'P1', b'P2', b'P3'):
            s.fresh(); s.int('mag').value = code; s.run(.3); s.ask(p, .8); s.send(b'X50\r'); s.run(1.5); a = s.where()[0]; s.run(4); r.append(round((s.where()[0] - a) / 4, 3)); s.ask(b'A', .3)
        s.say('magnification', s.ask(b'M'), 'X50 in mm/s with P1, P2, P3:', r)
        for c in (b'X20\r', b'Z-5\r'): s.fresh(); s.int('mag').value = code; s.run(.3); s.ask(b'P1', .8); s.send(c); s.run(2); s.ask(b'A', .3); s.say('   P1', c, 'for 2 s:', s.ask(b'a'))
    s.int('mag').value = 0xff

def speed_sequence(s):
    """Directions of W, speed commands one after another, reversing, and a switch that opens again"""
    for a in (0, 90, 180, 270): s.fresh(); s.send(b'W50\r%d\r' % a); s.run(3); s.ask(b'A', .3); s.say('W50 at', a, 'degrees for 3 s:', [round(v, 1) for v in s.where()])
    s.fresh(); s.send(b'X20\r'); s.run(1); s.send(b'Y-20\r'); s.run(1); s.say('X20 then Y-20: speed values', s.dac(), s.ask(b'?')); s.send(b'X0\r'); s.run(.6); s.say('then X0', s.dac()); s.send(b'Z20\r'); s.run(1); s.send(b'W0\r0\r'); s.run(1); s.say('then Z20 and W0 at 0', s.dac())
    s.fresh(); s.send(b'X100\r'); s.run(3); s.send(b'X-100\r'); r = []
    for i in range(20): s.run(.03); r.append(s.dac()[0])
    s.say('X100 then X-100: lowest speed value while turning round', min(r), 'position', s.where()[0], '->', end := (s.run(1), s.where()[0])[1])
    s.fresh(); s.lo[0] = s.cnt[0] - 8000; s.send(b'X50\r'); s.run(6); s.say('X50 into its switch', s.dac(), s.ask(b'?')); s.lo[0] = -1e12; s.run(3); s.say('switch free again', s.dac())
    for b in (b'GY1\r', b'gZ5\r'): s.fresh(); s.send(b'X20\r'); s.run(1); s.send(b); s.run(15); s.say('X20 then', b, s.where(), s.dac())


def sprite_driver(s):
    """Commands of Deben's older controller (Sprite JV3.01 manual, chapter 17), as a ready-made "Deben" driver would send them"""
    for n, b in (('go to 1.234 5.678', b'G1.234\r5.678\r'), ('go to 25 25', b'G25.000\r25.000\r'), ('go to 31 12.5', b'G31.000\r12.500\r'), ('five axes', b'G1.234\r5.678\r34.5\r360.0\r45.0\r'), ('move by 1 1', b'R1.000\r1.000\r'), ('move by 20 20', b'R20.000\r20.000\r'), ('recall 23', b'B23\r'), ('moving?', b'H')):
        s.fresh(); s.ask(b'O5\r3\r', 2); s.ask(b'e20\r', 2); s.tx(); s.send(b); s.run(30); r = s.tx(); d = s.dac(); s.say(n, b, 'answer', r, '| after 30 s: speed values', d, 'STILL RUNNING' if any(d) else 'still', '| a', s.ask(STOP + b'a'))
    for q in b'a': s.tx(); s.send(bytes([q])); s.run(.6); n = s.int('txn').value; g = [(C.c_double * n).in_dll(s.L, 'txtime')[i] for i in range(n)]; s.say(chr(q), 'time between answer bytes if the serial chip always says ready: min %.0f us, one byte takes 521 us' % min([(y - x) * 1e6 for x, y in zip(g, g[1:])] or [0]))


def stall_free(s):
    """An axis is stuck and comes free later: does the program remember anything? Also a switch that stays active, and one with both ends active"""
    st = (C.c_int * 3).in_dll(s.L, 'stuck')
    for t0 in (0, 1):
        for hold in (10, 600):
            s.fresh(); st[0] = not t0; s.send(b'GX15\r'); s.run(t0); st[0] = 1; s.run(hold); d = s.dac()[0]; q = s.ask(b'?'); st[0] = 0; s.run(120); s.say('GX15 stuck from %d s for %d s: speed value' % (t0, hold), d, 'answer', q, '| 120 s after it came free', s.where()[0], s.dac()[0])
    s.fresh(); st[0] = 1; s.send(b'GX15\r'); s.run(60); s.ask(b'A'); a = s.ask(b'?'); st[0] = 0; s.move(b'GX15\r'); s.say('   before that: stuck, 60 s, A, answer', a)
    s.fresh(); st[0] = 1; s.send(b'X100\r'); r = []
    for i in range(5): s.run(1); r.append(s.dac()[0])
    s.say('X100 while stuck: speed value each second', r, 'answer', s.ask(b'?'))
    for n, m in (('largest', 1), ('smallest', 2), ('both', 3)):
        for b in (b'GX5\r', b'GX-5\r', b'X20\r', b'X-20\r'):
            s.fresh(); s.int('force').value = m; s.send(b); s.run(2); w = s.where()[0]; d = s.dac()[0]; q = s.ask(b'H'); s.ask(b'A'); s.int('force').value = -1; s.send(b'GX3\r'); s.run(20); s.say('X switch active:', n, b, 'after 2 s', w, 'speed value', d, 'H', q, '| switch free, GX3 ->', s.where()[0])


ALL = [replies, axes_types, moves, path, bad_input, pc_backlash, pc_start, lost_letter, switch_move, jog_signs, jog_switch, pc_silent, cut_command, rescue, new_command, encoder_dead, set_position, power_cycle, origin, speeds, r_stage,
       every_byte, byte_in_move, refused_number, number_text, wrong_axis, type_changed, long_z, set_details, reply_width, ranges, mag_codes, menus, stuck_switch, power_on_ports, reversed_encoder, power_loss, empty_memory, keypad, overflow, noise, odd_orders, timing, fast_axis, model_number, origin_example, hunting, client, stop_first, empty_baud, r_numbers, first_answer, holder3, range_test, speed_sequence, sprite_driver, stall_free]


def job(a):
    so, rom, name = a; out = []; f = globals()[name]; f(Stage(so, rom, out)); return '== %s: %s' % (name, inspect.getdoc(f)), out


if __name__ == '__main__':
    if len(sys.argv) < 2: sys.exit(__doc__)
    rom, so, want = open(sys.argv[1], 'rb').read(), build(), sys.argv[2:]
    try:
        if want[:1] == ['--send']:
            s = Stage(so, rom, []); s.fresh(); s.move(want[1].encode().decode('unicode_escape').encode('latin1'), float(want[2]) if len(want) > 2 else 200); s.say('a', s.ask(b'a')); print(*s.out, sep='\n')
        else:
            with multiprocessing.Pool(min(4, multiprocessing.cpu_count())) as p:
                for h, o in p.imap(job, [(so, rom, f.__name__) for f in ALL if not want or f.__name__ in want]): print(h, *('   ' + x for x in o), '', sep='\n', flush=True)
    finally: pathlib.Path(so).unlink()
