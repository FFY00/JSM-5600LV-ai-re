#!/usr/bin/env python3
"""Runs the stage firmware JV4.01 on a model of boards EF and EH.

Usage: stage_sim.py DUMP             all scenarios, a few seconds
       stage_sim.py DUMP NAME...     only these
       stage_sim.py DUMP --send 'gM5\\r3\\r2\\r' [SECONDS]    your own bytes

Needs a C compiler. No serial port is opened. X and Y speeds are calculated from the firmware, Z, R and the clock are
assumed. Nothing was measured.
"""
import ctypes as C, inspect, multiprocessing, pathlib, subprocess, sys, tempfile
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
        for i in range(3): s.cnt[i], s.lo[i], s.hi[i], s.gain[i] = 0, -1e12, 1e12, 40; (C.c_int * 3).in_dll(s.L, 'stuck')[i] = 0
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
    s.ask(b'O-0.75\r-0.75\r\r', 2); s.ask(b'e48.75\r\r', 2); s.say('declared', s.ask(b'a')); s.move(b'gM21.500\r27.250\r20.000\r', 400); s.say('a', s.ask(b'a'))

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


ALL = [replies, axes_types, moves, path, bad_input, pc_backlash, pc_start, lost_letter, switch_move, jog_signs, jog_switch, pc_silent, cut_command, rescue, new_command, encoder_dead, set_position, power_cycle, origin, speeds, r_stage]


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
