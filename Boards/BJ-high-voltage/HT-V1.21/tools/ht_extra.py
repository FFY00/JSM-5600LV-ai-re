#!/usr/bin/env python3
"""Failures and unusual command orders, for HT V1.21 and V1.18. Uses the simulator of V1.18.

  python3 -B ht_extra.py                 every scenario on V1.21
  python3 -B ht_extra.py --old           the same on V1.18
  python3 -B ht_extra.py test_stuck2     one of them
  python3 -B ht_extra.py --kvsweep       second kV command at 60 moments of a kV change
  python3 -B ht_extra.py --race          interrupt inside the latch routine
  python3 -B ht_extra.py --patch         the filament fault with a corrected copy of the program, in memory only
  python3 -B ht_extra.py --fuzz          400 random series of valid commands, checked against 7 rules
  python3 -B ht_extra.py --words         all 65536 one-word messages with HT off: which ones have any effect
  python3 -B ht_extra.py --noise         random bytes and damaged messages on the bus with HT on
  python3 -B ht_extra.py --lost          48,000 commands of each kind (off, ramp, down, kv, or all) at random moments: is an output write lost?
  python3 -B ht_extra.py --qrace         the same for every kind of answer, with both interrupts that send reports
  python3 -B ht_extra.py --queue         a load current report queued in the middle of the answer to a filament setting
  python3 -B ht_extra.py --tables        latch values and test point voltages for every kV"""
import multiprocessing as mp, os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '../../HT-V1.18/tools'))
import ht_sim as H
FW = os.path.join(HERE, '../../../../Firmware')
NEW, OLD = FW + '/FFY00/BJ/HT-BJ-U21-V1.21-PS00010.bin', FW + '/terminus/BJ/HT-BJ-U21-V1.18-PS00010.bin'
ROM = NEW
ACC, FIL, BC, BF = 0, 1, 2, 3
lat = lambda s, i: s.L.get_latch(i)
v = lambda s, a: s.L.emu_peek(a if a < 0xf86a else a + s.shift - 2)      # a = address in V1.21. V1.18 keeps F86A and up 2 bytes lower
TEST, SET = 0xf90c, 0xf900


def show(s, x): s.at(x); s.state(); s.at('  test state %d, setting %d, output %d, kV code %d' % (v(s, TEST), v(s, SET), v(s, 0xf903), v(s, 0xf8ff)))
def ready(s, set_=200, k=10): s.volt(k); s.send(0x0100 | set_); s.send(0x4001, after=set_ * .01 + 1.2)


def test_off(s):
    """Filament test asked for with HT off"""
    s.volt(10); s.send(0x0132); n = len(s.words); s.send(0x6180, after=5); w = s.words[n:]; show(s, '5 s later: %d words sent by HT' % len(w))
    n = len(s.words); s.send(0x6f24, after=1); s.at('answer to a version request: %s' % (0xef24 in s.words[n:]))
    n = len(s.words); s.send(0x4001, after=5); s.at('4004 seen: %s, 4101 seen: %s' % (0x4004 in s.words[n:], 0x4101 in s.words[n:])); show(s, 'after HT ON, 5 s')
def test_stuck2(s):
    """HT OFF while the filament returns to its setting after a test, then normal use"""
    ready(s, 50); s.send(0x6180, after=0)
    t = s.L.emu_now()
    while v(s, TEST) != 2 and s.L.emu_now() - t < 9: s.bus(.02)
    s.bus(.2); show(s, 'returning to the setting'); s.send(0x4000, after=1); show(s, 'after HT OFF')
    s.send(0x4001, after=30); show(s, 'HT ON, 30 s later'); s.send(0x01a0, after=5); show(s, 'setting 160 sent')
    s.at('filament broken'); s.G.fil_ok = 0; n = len(s.words); s.bus(10); s.at('61FF within 10 s: %s' % (0x61ff in s.words[n:])); s.G.fil_ok = 1
    n = len(s.words); s.send(0x6180, after=8); s.at('new test, 4101 seen: %s' % (0x4101 in s.words[n:])); s.send(0x01a0, after=4); show(s, 'setting 160 sent again')
def test_lowered(s):
    """Slider moved from 200 to 50 and the test started while the filament is still above 128"""
    ready(s, 200); s.send(0x0132, after=.3); s.send(0x6180, after=30); show(s, '30 s later'); s.send(0x0190, after=5); show(s, 'setting 144 sent')
    n = len(s.words); s.send(0x6180, after=8); s.at('second test, 4101 seen: %s' % (0x4101 in s.words[n:])); s.send(0x0190, after=4); show(s, 'setting 144 sent again')
def test_twice(s):
    """A second filament test 0.5 s after the first, setting 50"""
    ready(s, 50); s.send(0x6180, after=.5); s.send(0x6180, after=12); show(s, '12 s later')
def test_kv(s):
    """Filament test at 1 kV and at 3 kV, where the output is only 87 and 89 % of the setting"""
    for k in (47, 27): s.volt(k); s.send(0x0132); s.send(0x4001, after=2.5); n = len(s.words); s.send(0x6180, after=8); s.at('%s: 4101 seen: %s' % (H.kv(k), 0x4101 in s.words[n:])); s.send(0x4000, after=1)
def broken_128(s):
    """Filament breaks at 3 kV, setting 128, then 144 (the setting of February 2002 was 128)"""
    ready(s, 128, 27); s.G.fil_ok = 0
    for x in (128, 143, 144): n = len(s.words); s.send(0x0100 | x, after=12); s.at('setting %d, output %d: 61FF seen: %s' % (x, v(s, 0xf903), 0x61ff in s.words[n:]))
    n = len(s.words); s.bus(60); s.at('61FF again in the next 60 s: %s' % (0x61ff in s.words[n:]))
def load_stale(s):
    """Load current after HT OFF and at the next HT ON with the same current"""
    s.G.load = 100; ready(s); s.bus(1); n = len(s.words); s.send(0x4000, after=5); s.at('62xx in 5 s after HT OFF: %s' % [hex(w) for w in s.words[n:] if w >> 8 == 0x62])
    n = len(s.words); s.send(0x4001, after=5); s.at('62xx in 5 s after HT ON: %s' % [hex(w) for w in s.words[n:] if w >> 8 == 0x62])
def kv_overlap(s):
    """30 kV to 20 kV, then 5 kV sent 1.8 s after the first change began"""
    s.volt(0); s.send(0x01c8); s.send(0x4001, after=3.5); s.send(0x000a, after=.05); s.send(0x6000, after=1.7); s.send(0x0019, after=.05); n = len(s.words); s.send(0x6000, after=10)
    s.at('80xx seen: %s' % [hex(w) for w in s.words[n:] if w >> 8 == 0x80]); show(s, '10 s later, PC asked for 5 kV'); s.send(0x0019, after=.1); s.send(0x6000, after=3); show(s, '5 kV sent once more')
def kv_no6000(s):
    """00xx without 6000, then a filament setting, bias store and HT ON"""
    s.volt(0); s.send(0x0100 | 200); s.send(0x001a); show(s, '4 kV code, no 6000'); s.send(0x4001, after=4); show(s, 'HT ON')
def kv_off(s):
    """HT OFF in the middle of a kV change"""
    ready(s); s.send(0x0019, after=.1); s.send(0x6000, after=.5); s.send(0x4000, after=3); show(s, '3 s later')
def kv_bad(s):
    """kV codes above 52, which no program sends"""
    for k in (53, 57, 58, 100, 128, 255): s.volt(k); s.state()
def kv_broken_range(s):
    """24 kV to 1.7 kV, with the second command in the blind half second of the first"""
    s.volt(0); s.send(0x01c8); s.send(0x4001, after=3.5); s.send(6, after=.05); s.send(0x6000, after=1.6); s.send(40, after=.05); s.send(0x6000, after=8); show(s, '8 s later, asked for %s' % H.kv(40))
def on_twice(s):
    """HT ON sent twice, then two HT OFF"""
    ready(s); s.send(0x4001, after=1); s.state(); s.send(0x4000, after=.5); s.send(0x4000, after=.5); s.state()
def off_on(s):
    """HT OFF and HT ON 20 ms apart while the filament goes down"""
    ready(s); s.send(0x0132, after=.3); s.send(0x4000, after=.02); s.send(0x4001, after=.05); s.state(); s.bus(3); s.state()
def bias_index(s):
    """Bias table entry with an index outside the table (index 200)"""
    p = lambda: bytes(s.L.emu_peek(0xf780 + i) for i in range(0x190)); a = p(); s.send(0x1f01, 0x00c8, 0x00aa, 0x00bb, after=1); b = p()
    s.at('changed RAM: %s' % ['%04X:%02X->%02X' % (0xf780 + i, x, y) for i, (x, y) in enumerate(zip(a, b)) if x != y and not 0xf884 <= 0xf780 + i <= 0xf8f7])
    ready(s); s.state()
def lab6_fault(s):
    """The filament fault in LaB6 mode"""
    s.send(0x7704); s.volt(10); s.send(0x01c8); s.send(0x4001, after=60); s.send(0x0100, after=.4); s.send(0x4000, after=1); s.state()
def ready_bounce(s):
    """HT READY opens and closes every 3 ms for 0.1 s while HT is off, then HT ON during bouncing"""
    s.volt(10); s.send(0x01c8)
    s.q.append((0x4001,))
    for i in range(30): s.G.evac_ok ^= 1; s.cycle() if i % 6 == 0 else s.run(.003)
    s.G.evac_ok = 1; s.bus(3); s.state()

def pc_kv(s):
    """Two kV choices in a row, as PC software 5.26 and FIS V3.14 send them: 30 to 20 kV, then 5 kV at once"""
    s.volt(0); s.send(0x01c8); s.send(0x4001, after=3.5)
    for k in (10, 25):
        t = s.L.emu_now(); n = len(s.words); s.at('PC asks for %s' % H.kv(k)); done = tries = 0
        while not done and tries < 8:                    # FIS waits 1 s for any 80xx, the library waits 0.1 s and repeats
            s.send(k, after=.05); s.send(0x6000, after=0); tries += 1; u = s.L.emu_now()
            while s.L.emu_now() - u < .95 and not done: s.bus(.02); done = any(w >> 8 == 0x80 for w in s.words[n:])
            if not done: s.bus(.1)
        s.at('80xx seen %.1f s after the request, sent %d times' % (s.L.emu_now() - t, tries))
    s.bus(5); show(s, '5 s later')
def pc_kv_old(s):
    """The same with FIS V1.32, which never repeats: the second choice 1.6 s after the first"""
    s.volt(0); s.send(0x01c8); s.send(0x4001, after=3.5); s.send(10, after=.05); s.send(0x6000, after=1.55); s.send(25, after=.05); s.send(0x6000, after=10); show(s, '10 s later, PC asked for 5 kV')


ALL = [test_off, test_stuck2, test_lowered, test_twice, test_kv, broken_128, load_stale, kv_overlap, kv_no6000, kv_off, kv_broken_range, kv_bad, on_twice, off_on, bias_index, lab6_fault, ready_bounce, pc_kv, pc_kv_old]


def one(n):
    f = globals()[n]; s = H.Sim(open(ROM, 'rb').read(), f.__doc__); f(s); s.flush(); bad = s.L.emu_bad()
    o = sorted(s.out, key=lambda x: float(x.split()[0]))
    if len(o) > 90: o = o[:45] + ['      ... %d lines left out ...' % (len(o) - 80)] + o[-35:]
    return '==== %s: %s\n%s\nunknown instructions: %s\n' % (n, f.__doc__, '\n'.join(o), hex(bad) if bad else 'none')


def kvsweep(i):
    s = H.Sim(open(ROM, 'rb').read(), ''); s.volt(0); s.send(0x01c8); s.send(0x4001, after=3); s.send(10, after=.05); t = s.L.emu_now(); s.send(0x6000, after=i * .05)
    s.send(25, after=.02); s.q.append((0x6000,)); s.cycle(); d = s.L.emu_now() - t; s.bus(6); return round(d, 2), lat(s, ACC), lat(s, BC), v(s, 0xf8ff)


def race(job):
    """One filament timer interrupt placed after instruction k of the latch routine (2D02), while the filament rises"""
    what, k = job; s = H.Sim(open(ROM, 'rb').read(), ''); s.volt(0); s.send(0x0100); s.send(0x4001, after=2); s.send(0x01ff, after=.02)
    w = 0x6000 if what == 'kV' else 0x4000
    if what == 'kV': s.send(25, after=.02)
    a = 0x2d02 if ROM == NEW else 0x2cc0; hit = 0
    f = [2, w >> 8, w & 255]; s.put([0xf1] + f + [-sum(f) & 255]); t = s.L.emu_now(); p = s.L.emu_peek; at = -1
    while s.L.emu_now() - t < 2.5:
        s.L.emu_run(2.1e-7)                              # one instruction
        if s.L.emu_pc() == a and not hit:
            for j in range(k): s.L.emu_run(2.1e-7)
            if v(s, 0xf90d) and (what == 'kV' and v(s, 0xf8fc) == 3 and v(s, 0xf865) == 1 or what == 'off' and v(s, 0xf8f8) == 0):
                at = v(s, 0xf903); s.L.emu_poke(0xffd1, p(0xffd1) | 0x40); hit = 1
    acc, fil = lat(s, ACC), lat(s, FIL); s.run(3); return what, k, hit, at, acc, fil, lat(s, ACC), lat(s, FIL), v(s, 0xf8f8)


def turn(s, words=()):
    """One turn of the bus, as real boards see it: a message to HT, then its turn, waiting for the end of a frame of any length"""
    if words: f = [2 * len(words)] + [x for w in words for x in (w >> 8, w & 255)]; s.put([0xf1] + f + [-sum(f) & 255])
    while not s.L.bus_idle(): s.run(.0005)
    s.tx = []; s.put([0x24]); r = None
    if s.wait(1) and s.tx[0] == 0xf1 and s.wait(2) and s.wait(s.tx[1] + 3, .5): r = s.tx[1:s.tx[1] + 3]; s.tx = []
    t = s.L.emu_now()
    while 0x20 not in s.tx and s.L.emu_now() - t < .05: s.run(.0005)
    ok = 0x20 in s.tx; s.run(.005); return r, ok


def collide(job):
    """Filament setting 01xx with HT on. The interrupt that queues a load current report comes k instructions after the answer 77C0 02xx begins to be queued"""
    k, val = job; s = H.Sim(open(ROM, 'rb').read(), ''); ready(s); s.G.load = 60; s.bus(1); p = s.L.emu_peek; q = s.L.emu_poke; d = -s.shift + 2
    a = 0x187e if ROM == NEW else 0x187a; f = [2, 1, val]; s.put([0xf1] + f + [-sum(f) & 255]); us = 0
    while s.L.emu_pc() != a: s.L.emu_run(2.1e-7)
    t = s.L.emu_now()
    for j in range(k): s.L.emu_run(2.1e-7)
    us = (s.L.emu_now() - t) * 1e6; s.G.load = 90; q(0xf868, 90); q(0xf869, 60); q(0xf8fd - d, 0x3f); q(0xff91, p(0xff91) | 8); s.run(.01); r = []; lost = 0
    for n in range(60):
        x, ok = turn(s); lost += not ok
        if x: r.append(bytes(x).hex() if len(x) < 20 else '%s... (%d bytes)' % (bytes(x[:8]).hex(), len(x)))
    dead = 0
    for n in range(8):
        turn(s, (0x4000,))
        if v(s, 0xf8f8): dead += 1
        else: break
    return k, us, r[:9], lost, dead, v(s, 0xf8f1)


def endless(job):
    """As collide, 45 us after the start, with another command some turns later. Does the board find its place in the queue again?"""
    val, n, w = job; s = H.Sim(open(ROM, 'rb').read(), ''); ready(s); s.G.load = 60; s.bus(1 + (val * 7 + n) % 11 * .37); p = s.L.emu_peek; q = s.L.emu_poke; d = -s.shift + 2
    a = 0x187e if ROM == NEW else 0x187a; f = [2, 1, val]; s.put([0xf1] + f + [-sum(f) & 255])
    while s.L.emu_pc() != a: s.L.emu_run(2.1e-7)
    for j in range(76): s.L.emu_run(2.1e-7)
    s.G.load = 90; q(0xf868, 90); q(0xf869, 60); q(0xf8fd - d, 0x3f); q(0xff91, p(0xff91) | 8); s.run(.01); t = s.L.emu_now(); last = 0; big = 0; late = 0
    for k in range(120):
        x, ok = turn(s, (w,) if k == n else ())
        if x: last = s.L.emu_now() - t; big += len(x) > 11
        if k == n and w == 0x4000: late = v(s, 0xf8f8)
    end = big > 10; turn(s, (0x4000,)); s.run(.05); return val, n, w, big, last, end, late, v(s, 0xf8f8)


def restart_heat():
    """DET-ON left on by HT OFF: how soon does the filament get power at the next HT ON, and from which output? By the drawings RY3 frees the oscillator with HT-ON"""
    for left in (0, 1):
        for fil in (0, 255):
            s = H.Sim(open(ROM, 'rb').read(), ''); ready(s); q = s.L.emu_poke; p = s.L.emu_peek
            if fil: s.send(0x0100, after=.5)
            s.send(0x4000, after=.5)
            if left: q(0xffc1, p(0xffc1) & ~0x20); q(0xf905 if ROM == NEW else 0xf903, 1)
            if fil: s.send(0x01c8, after=.3)
            old = lat(s, FIL); f = [2, 0x40, 1]; s.put([0xf1] + f + [-sum(f) & 255]); t = d = None
            for i in range(30000):
                s.L.emu_run(1e-4)
                a = p(0xffc1)
                if t is None and not a & 0x80: t = s.L.emu_now()
                if t is not None:
                    if d is None and not a & 0x20: d = s.L.emu_now() - t; first = lat(s, FIL)
                    if s.L.emu_now() - t > .5: break
                if i % 200 == 199: s.put([0x24])
            print('  DET-ON left %s, filament output %3d before HT ON: detector and filament can start %3.0f ms after HT-ON, output then %d, 0.5 s later %d' % (('off', 'on ')[left], old, d * 1000, first, lat(s, FIL)))


def lost(job):
    """Commands at random moments, nothing forced. off: HT OFF with the filament at rest; ramp, down: HT OFF while the filament rises or falls; kv: kV change while it moves"""
    import random; what, seed, n = job; R = random.Random(repr(job)); s = H.Sim(open(ROM, 'rb').read(), ''); p = s.L.emu_peek; bad = []
    s.volt(10); s.send(0x0100); s.G.load = 60
    if what == 'kv': s.send(0x4001, after=2)
    for i in range(n):
        if what == 'kv':
            k = R.randrange(53); s.send(0x01ff if i & 1 else 0x0110, after=.05); s.run(R.random() * .005); s.send(k, after=.05); s.send(0x6000, after=2.6)
            want = int((30 - k) * 255 / 30 + .5) if k < 27 else int((57 - k) * 255 / 30 + .5)
            for name, x, y in (('kV', lat(s, ACC), want), ('coarse bias', lat(s, BC), v(s, 0xf8f9)), ('fine bias', lat(s, BF), v(s, 0xf8fa))):
                if x != y: bad.append(('%s latch wrong' % name, i, x, y))
            continue
        s.send(0x4001, after=.15)
        if what == 'down': s.send(0x01c8, after=1.2)
        s.send(0x01c8 if what == 'ramp' else 0x0100, after=.05 + R.random() * (.4 if what == 'off' else .8)); s.run(R.random() * .005)
        s.words.clear(); s.send(0x4000, after=.05); a, b = p(0xffc1), p(0xffb3); rep = 0x4002 in s.words
        if v(s, 0xf8f8): bad.append(('command not received by the board', i, rep, 0)); break
        for name, x in (('HT-ON', a & 0x80), ('ACC-ON', b & 1), ('DET-ON', a & 0x20), ('PMT-ON', a & 1)):
            if not x: bad.append((name + ' stays on', i, rep, 0))
        if lat(s, FIL): bad.append(('filament latch at %d (the known filament fault)' % lat(s, FIL), i, rep, 0))
        if not rep: bad.append(('no 4002 report', i, 0, 0))
        if not a & 0x20 or lat(s, FIL):
            s.bus(2); w = 'after 2 s: DET-ON %s, filament latch %s' % ('off' if p(0xffc1) & 0x20 else 'still on', 'still wrong' if lat(s, FIL) else '0')
            s.send(0x4000, after=.05); bad.append((w + '; after a second HT OFF: DET-ON %s, filament latch %s' % ('off' if p(0xffc1) & 0x20 else 'still on', 'still wrong' if lat(s, FIL) else '0'), i, 0, 0))
    return job, bad


RACE = [('01xx answer 77C0 02xx, 4 bytes', 0x0170, 0), ('01xx answer 81xx, 2 bytes', 0x0170, 1), ('4001 again: 4004, 2 bytes', 0x4001, 0), ('4000 HT OFF: 4002, 2 bytes', 0x4000, 0),
        ('4000 HT OFF: 6100, 2 bytes', 0x4000, 1), ('22xx bias: 82xx, 2 bytes', 0x2280, 0), ('6F24 version, 8 bytes', 0x6f24, 0)]


def qrace(job):
    """An interrupt that sends a report comes k instructions after the main program begins to queue an answer. lab: the 4-byte filament report of LaB6 mode,
    otherwise the 2-byte load current. Then 60 turns, HT OFF, a new log-in, and a version request to see whether the board still answers"""
    lab, c, k = job; _, w, nth = RACE[c]
    if lab and c == 1 and ROM == OLD: return job, None                       # V1.18 sends 81xx only after the last filament step
    s = H.Sim(open(ROM, 'rb').read(), ''); s.volt(10)
    if lab: s.send(0x7704)
    s.send(0x0130 if lab else 0x01c8); s.send(0x4001, after=2)
    if lab: s.send(0x01c8, after=1)
    s.G.load = 60; s.bus(1.2); p = s.L.emu_peek; q = s.L.emu_poke; d = -s.shift + 2; a, e = (0x187e, 0x196c) if ROM == NEW else (0x187a, 0x1968)
    f = [2, w >> 8, w & 255]; s.put([0xf1] + f + [-sum(f) & 255])
    for n in range(nth + 1):
        t = s.L.emu_now()
        while s.L.emu_pc() != a:
            s.L.emu_run(2.1e-7)
            if s.L.emu_now() - t > .5: return job, None
        if n < nth: s.L.emu_run(2.1e-7)
    for j in range(k):
        s.L.emu_run(2.1e-7)
        if s.L.emu_pc() == e: return job, None
    if lab:
        if not p(0xffd0) & 0x40: return job, None                            # no filament step is pending
        for x, y in ((0xf874, 0), (0xf875, 1), (0xf876, 0), (0xf877, 1), (0xf903, 0x2f if p(0xf902 - d) == 1 else 0x31)): q(x - d, y)
        q(0xffd1, p(0xffd1) | 0x40)
    else:
        if not p(0xff90) & 8: return job, None                               # 5 ms interrupt already stopped by HT OFF
        s.G.load = 90; q(0xf868, 90); q(0xf869, 60); q(0xf8fd - d, 0x3f); q(0xff91, p(0xff91) | 8)
    s.run(.01); big = 0; busy = 0
    for n in range(60):
        x, ok = turn(s)
        if x: big = max(big, len(x) - 2); busy = n + 1
    turn(s, (0x4000,)); turn(s); hot = v(s, 0xf8f8) or not p(0xffc1) & 0x80
    def alive():
        r = [bytes(turn(s, (0x6f24,))[0] or b'').hex()]
        for n in range(12): r.append(bytes(turn(s)[0] or b'').hex())
        return any('ef24' in x[:8] for x in r)
    ok1 = alive(); s.run(1)                                                  # the bus stops, then all boards log in again
    for part in ([0xfa, 0xfb, 0x24, 0xfd], [0x20], [0x24], [0xfe]): s.put(part); s.run(.012)
    return job, (big, busy, hot, ok1, alive())


def patched(r):
    """HT OFF calls a small new routine that stops the ramp before it clears the filament latch. Paper study, never written to a file"""
    r = bytearray(r); new = r[0x3500] != 0xff; call, latch, free = (0x1e00, 0x2d02, 0x35a0) if new else (0x1e3e, 0x2cc0, 0x34b0); d = 2 if new else 0
    assert r[call:call + 4] == bytes((0x5e, 0, latch >> 8, latch & 255)) and set(r[free:free + 18]) == {0xff}
    w = lambda a: bytes((0x6a, 0x8d, a >> 8, a & 255))                       # mov.b r5l,@a
    code = b'\x6d\xf5\xfd\x00' + w(0xf900 + d) + w(0xf901 + d) + b'\x6d\x75' + bytes((0x5a, 0, latch >> 8, latch & 255))
    r[free:free + len(code)] = code; r[call + 2:call + 4] = bytes((free >> 8, free & 255)); return bytes(r), code


def psweep(job):
    i, fix, rise = job; r = open(ROM, 'rb').read(); r = patched(r)[0] if fix else r
    s = H.Sim(r, ''); s.volt(10); s.send(0x0100 | (0 if rise else 200)); s.send(0x4001, after=3.5); s.send(0x01c8 if rise else 0x0100, after=.05 + i * .0185)
    s.send(0x4000, after=1); a = lat(s, FIL); s.send(0x01c8); s.send(0x4001, after=0); m = 0
    for j in range(200): s.bus(.02); m = max(m, lat(s, FIL))
    return a, m, lat(s, FIL)


def same(n):
    r = open(ROM, 'rb').read(); o = []
    for x in (r, patched(r)[0]): s = H.Sim(x, ''); (getattr(H, n, None) or globals()[n])(s); s.flush(); o.append(s.out)
    return n, o[0] == o[1]


def fuzz(seed):
    """40 valid commands in random order at random moments, HT READY lost now and then. Afterwards 6 s of rest and the checks"""
    import random; R = random.Random(seed); s = H.Sim(open(ROM, 'rb').read(), ''); bad = set(); last = []
    for n in range(40):
        c = R.choice(['kv', 'kv', 'fil', 'fil', 'on', 'on', 'off', 'test', 'ready', 'bias', 'sig', 'store', 'hot'])
        last.append(c); gap = R.choice([.05, .2, .5, 1.6, 3])
        if c == 'kv': s.send(R.randrange(53), after=.05); s.send(0x6000, after=gap)
        elif c == 'fil': s.send(0x0100 | R.randrange(256), after=gap)
        elif c == 'on': s.send(0x4001, after=gap)
        elif c == 'off':
            s.send(0x4000, after=gap)
            if v(s, 0xf8f8): bad.add('HT still on after HT OFF')
        elif c == 'test': s.send(0x6100 | R.choice([0x80, 0xa0, 0xb0]), after=gap)
        elif c == 'ready': s.G.evac_ok = 0; s.run(.03); s.G.evac_ok = 1; bad |= {'HT on after loss of READY'} if v(s, 0xf8f8) else set(); s.bus(gap)
        elif c == 'bias': s.send(R.choice([0x0200, 0x0300]) | R.randrange(256), after=gap)
        elif c == 'sig': s.send(R.choice([0x4f80, 0x4f81, 0x4402, 0x4404, 0x6900, 0x6901]), after=gap)
        elif c == 'store': s.send(R.choice([0x1f02, 0x1f82]), after=gap)
        elif c == 'hot': s.send(0x01c8, after=2.5)
    s.bus(8); k = v(s, 0xf8ff); r = open(ROM, 'rb').read(); pct = r[(0x3562 if ROM == NEW else 0x346e) + k]
    n = int((30 - k) * 255 / 30 + .5) if k < 27 else int((57 - k) * 255 / 30 + .5); on = v(s, 0xf8f8); t = v(s, TEST)
    if s.L.emu_bad(): bad.add('unknown instruction')
    if lat(s, ACC) != n: bad.add('ACC latch does not fit the kV code')
    if not on and lat(s, FIL): bad.add('HT off, filament latch %s' % ('1' if lat(s, FIL) == 1 else '255' if lat(s, FIL) == 255 else 'other'))
    if on and lat(s, FIL) != v(s, SET) * pct // 100: bad.add('HT on, filament latch does not fit the setting')
    if on and t: bad.add('HT on, filament test pending in state %d' % t)
    if not on and t: bad.add('HT off, filament test pending in state %d' % t)
    if on != (not s.L.emu_peek(0xffc1) & 0x80): bad.add('HT-ON pin and flag differ')
    return seed, sorted(bad), last


def words(hi):
    """Every message hi00 to hiFF, one after the other, with HT off. Returns the ones with an answer or a change of variables or outputs"""
    s = H.Sim(open(ROM, 'rb').read(), ''); s.quiet = 1; s.volt(10); r = {}; base = 0xf8f8 + s.shift - 2; p = s.L.emu_peek
    state = lambda: [p(a) for a in range(0xf780, 0xf86a)] + [p(a) for a in range(base, 0xf912)] + [p(0xffc1), p(0xffb3) & 1] + [lat(s, i) for i in range(4)]
    for lo in range(256):
        a = state(); n = len(s.words); s.send(hi << 8 | lo, after=.1); b = state(); w = s.words[n:]
        if a != b or w: r[lo] = '%d change%s, %s' % (sum(x != y for x, y in zip(a, b)), '' if sum(x != y for x, y in zip(a, b)) == 1 else 's', ' '.join('%04X' % x for x in w) or 'no answer')
        if hi == 0x40 and lo == 1: s.send(0x4000, after=.2)
        if hi == 0x60 and lo == 0: s.bus(2.5)
        if hi == 0x61 and lo in (0x80, 0x90, 0xa0, 0xb0): s.send(0x4000, after=.3)
    return hi, r


def noise(seed):
    """HT on at 20 kV. 20 s of random bytes, cut and damaged messages. Outputs must stay, and HT OFF must work afterwards"""
    import random; R = random.Random(seed); s = H.Sim(open(ROM, 'rb').read(), ''); ready(s); p = lambda: (s.L.emu_peek(0xffc1), *(lat(s, i) for i in range(4))); a = p(); t = s.L.emu_now()
    while s.L.emu_now() - t < 20:
        k = R.randrange(4); f = [2] + [R.choice([0x40, 0x00, 0x60, 0x01]), R.randrange(2)]; f = [0xf1] + f + [-sum(f) & 255]
        if k == 0: s.put([R.randrange(256) for i in range(R.randrange(1, 30))])
        elif k == 1: f[R.randrange(1, 5)] ^= 1 << R.randrange(8); s.put(f)
        elif k == 2: s.put(f[:R.randrange(1, 5)])
        else: s.put([0x24])
        s.run(R.choice([.005, .03, .1]))
    b = p(); n = 0
    while v(s, 0xf8f8) and n < 5:                        # silence, log-in, HT OFF, as often as needed
        n += 1; s.run(.3)
        for part in ([0xfa, 0xfb, 0x24, 0xfd], [0x20], [0x24], [0xfe]): s.put(part); s.run(.012)
        s.send(0x4000, after=1)
    left = v(s, 0xf8f6) if v(s, 0xf8f8) else 0           # bytes it still wants to skip
    if left:
        for i in range(left + 1): s.put([0x20]); s.run(.003)
        s.run(.3)
        for part in ([0xfa, 0xfb, 0x24, 0xfd], [0x20], [0x24], [0xfe]): s.put(part); s.run(.012)
        s.send(0x4000, after=1)
    return seed, a == b, n, s.L.emu_bad(), v(s, 0xf8f8), left


W02 = {0: (99, 125), 5: (85, 100), 10: (75, 95), 15: (47, 80), 20: (40, 53), 25: (24, 30), 27: (14, 25), 32: (12, 17), 37: (0, 84), 42: (0, 60), 47: (0, 35)}
def tables():
    r = open(ROM, 'rb').read(); pct = 0x3562 if ROM == NEW else 0x346e
    dac = lambda n, z=10.0, f=4.99: n / 256 * z / 4.99 * f
    print('code  kV    ACC   TP1    pct  output/TP4 at setting 255   lowest setting that reports a broken filament')
    for k in range(53):
        n = int((30 - k) * 255 / 30 + .5) if k < 27 else int((57 - k) * 255 / 30 + .5); p = r[pct + k]; o = 255 * p // 100
        s0 = next((x for x in range(256) if x * p // 100 >= 128), None)
        print('%3d  %4s  %3d  %5.2f  %3d  %3d  %6.2f   %s' % (k, H.kv(k)[:-3], n, dac(n), p, o, -dac(o, 10, 3.32), s0))
    print('bias 2002: kV, coarse, TP6, fine, TP3')
    for k, (c, f) in W02.items(): print('%5s  %3d  %5.2f  %3d  %5.2f   built-in %3d %5.2f %3d %5.2f' % (H.kv(k), c, dac(c, 11, 3.01), f, dac(f, 11, 3.01), r[0x100 + k], dac(r[0x100 + k], 11, 3.01), r[0x135 + k], dac(r[0x135 + k], 11, 3.01)))
    print('load current: TP7 = 0.38 V + 0.050 V per uA')


if __name__ == '__main__':
    a = sys.argv[1:]
    if '--old' in a: a.remove('--old'); ROM = OLD
    subprocess.run(['gcc', '-O2', '-shared', '-fPIC', '-o', H.SO, os.path.join(HERE, '../../HT-V1.18/tools/ht_board.c'), '-lm'], check=True)
    if '--tables' in a: tables(); sys.exit()
    with mp.get_context('fork').Pool(maxtasksperchild=1) as p:
        if '--kvsweep' in a:
            for x in p.imap(kvsweep, range(60)): print('second 6000 at %.2f s: ACC %02X, bias %02X, kV code %d %s' % (*x, '' if x[1] == 0x2b else '<- NOT 5 kV'))
            sys.exit()
        if '--words' in a:
            for hi, r in p.imap(words, range(256)):
                g = []
                for lo, x in r.items():
                    if g and g[-1][1] == lo - 1 and (len(g[-1][3]) > 1 or len(r) > 40): g[-1][1] = lo; g[-1][3].append(x)
                    elif g and g[-1][1] == lo - 1 and len(r) > 40: g[-1][1] = lo
                    else: g.append([lo, lo, x, [x]])
                for i, j, x, _ in g: print('%02X%02X%s  %s' % (hi, i, '' if i == j else ' to %02X%02X' % (hi, j), x))
            sys.exit()
        if '--lost' in a:
            import collections
            for what, jobs, n in (('off', 800, 60), ('ramp', 800, 60), ('down', 800, 60), ('kv', 800, 60)):
                if a[1:] and what not in a: continue
                c = collections.Counter(); ex = {}
                for j, b in p.imap_unordered(lost, [(what, i, n) for i in range(jobs)]):
                    for x in b: c[x[0]] += 1; ex.setdefault(x[0], (j[1],) + x[1:])
                print({'off': 'HT OFF, filament at rest', 'ramp': 'HT OFF, filament rising', 'down': 'HT OFF, filament falling', 'kv': 'kV change, filament moving'}[what] + ': %d commands' % (jobs * n), '' if c else '- nothing lost')
                for x, m in c.most_common(): print('  %5d  %s   (first: %s)' % (m, x, ex[x]))
            print('Next HT ON'); restart_heat(); sys.exit()
        if '--qrace' in a:
            z = p.map(qrace, [(l, c, k) for l in (0, 1) for c in range(len(RACE)) for k in range(150)], 8)
            for l in (0, 1):
                print('Interrupt sends', ('the load current 62xx, 2 bytes', 'the LaB6 filament report 77C0 xxxx, 4 bytes')[l])
                for c, x in enumerate(RACE):
                    r = [y for j, y in z if j[0] == l and j[1] == c and y]
                    if not r: print('  %-32s cannot meet: that interrupt is off then' % x[0]); continue
                    print('  %-32s %3d moments: damaged length %3d, longest message %3d bytes, still sending at turn 60 %3d, HT OFF failed %d, no version answer %3d, after a new log-in %d' % (
                        x[0], len(r), sum(y[0] > 8 for y in r), max(y[0] for y in r), sum(y[1] == 60 for y in r), sum(bool(y[2]) for y in r), sum(not y[3] for y in r), sum(not y[4] for y in r)))
            sys.exit()
        if '--queue' in a:
            for val in (0x80, 0xa0, 0xc8):
                last = None
                for k, us, r, lost, dead, st in p.imap(collide, [(k, val) for k in range(56, 120)]):
                    if (r, lost, dead) != last: print('%02X, from %3d us: turns without answer %d, HT OFF ignored %d times, state %02X: %s' % (val, us, lost, dead, st, ' | '.join(r)))
                    last = (r, lost, dead)
            z = p.map(endless, [(val, n, w) for val in range(0x60, 0xe0, 8) for n in range(1, 8) for w in (0x4000, 0x0190, 0x4f80)])
            print('%d mixed reports, each followed by another command 1 to 7 turns later: up to %d long messages, no end within 120 turns in %d, HT OFF not carried out at once in %d, HT OFF failed at the end in %d; otherwise the last message of any kind after %.1f s at most' % (
                len(z), max(x[3] for x in z), sum(x[5] for x in z), sum(x[6] for x in z), sum(x[7] for x in z), max([x[4] for x in z if not x[5]] or [0]))); sys.exit()
        if '--noise' in a:
            z = p.map(noise, range(200)); from collections import Counter
            print('200 runs of 20 s: outputs changed in %d, unknown instructions in %d' % (sum(not x[1] for x in z), sum(x[3] != 0 for x in z)))
            print('log-ins tried: %s; still skipping a frame of a false length in %d, bytes left %s; HT still on after those bytes and one more log-in in %d' % (dict(sorted(Counter(x[2] for x in z).items())), sum(x[5] > 0 for x in z), [x[5] for x in z if x[5]], sum(x[4] for x in z))); sys.exit()
        if '--fuzz' in a:
            from collections import Counter; c = Counter(); first = {}
            for seed, bad, last in p.imap(fuzz, range(400)):
                for b in bad or ['nothing wrong']: c[b] += 1; first.setdefault(b, seed)
            for b, n in c.most_common(): print('%4d of 400  %s (first: series %d)' % (n, b, first[b]))
            sys.exit()
        if '--patch' in a:
            print('new code:', patched(open(ROM, 'rb').read())[1].hex(' '))
            for fix in (0, 1):
                for rise in (0, 1):
                    q = p.map(psweep, [(i, fix, rise) for i in range(100)])
                    print('%s, filament %s: latch after HT OFF %s; highest after the next HT ON at setting 200: %s, final %s' % (('original', 'corrected')[fix], ('falling', 'rising')[rise], {k: sum(x[0] == k for x in q) for k in sorted({x[0] for x in q})}, sorted({x[1] for x in q}), sorted({x[2] for x in q})))
            z = p.map(same, [f.__name__ for f in H.ALL + ALL]); print('scenarios with another result:', [n for n, k in z if not k], 'of', len(z)); sys.exit()
        if '--race' in a:
            for x in p.imap(race, [(w, k) for w in ('kV', 'off') for k in range(6, 21)]): print('%s, interrupt after instruction %d: placed %d at filament %d; ACC %02X, FIL %d; 3 s later ACC %02X, FIL %d, HT on %d' % x)
            sys.exit()
        for t in p.imap(one, a or [f.__name__ for f in ALL]): print(t)
