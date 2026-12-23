#!/usr/bin/env python3
"""Runs the real HT firmware (H8/338 emulator) through scenarios and prints what it does.

  python3 -B ht_sim.py              all scenarios
  python3 -B ht_sim.py on ready_lost
  python3 -B ht_sim.py --rom OTHER.bin on

The gun is invented (see ht_board.c). Firmware decisions and firmware delays are evidence, the size
of the load current and the setting where the filament starts to conduct are not.
The host here plays the EOS board: it hands out the bus token and listens. Nobody acknowledges a frame, F9 asks for a repeat."""
import ctypes as C, os, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
ROM = os.path.join(HERE, '../../../../Firmware/terminus/BJ/HT-BJ-U21-V1.18-PS00010.bin')
SO = os.path.join(tempfile.mkdtemp(prefix='ht_sim_'), 'ht_board.so')
P9 = [(7, 'HT-ON'), (5, 'DET-ON'), (4, 'BEI'), (3, 'HIGH-RANGE'), (2, 'SERIES'), (1, 'COLL-LOW'), (0, 'PMT-ON')]
LATCH = {1: 'ACC', 2: 'FIL', 3: 'BIAS-COARSE', 4: 'BIAS-FINE'}


class Gun(C.Structure):
    _fields_ = [(n, C.c_int) for n in ('evac_ok', 'fil_ok', 'fil_min', 'load')]


class Ev(C.Structure):
    _fields_ = [('t', C.c_double), ('kind', C.c_int), ('a', C.c_int), ('b', C.c_int)]


def kv(i): return '%g kV' % (30 - i if i <= 26 else (57 - i) / 10)


class Sim:
    def __init__(s, rom, title):
        s.L = C.CDLL(SO); s.L.emu_run.argtypes = [C.c_double]
        s.L.emu_now.restype = s.L.emu_run.restype = C.c_double; s.L.emu_ev.restype = C.POINTER(Ev)
        s.L.emu_init(rom, len(rom)); s.G = Gun.in_dll(s.L, 'G')
        s.shift = 2 if rom[0x3500] != 0xff else 0    # V1.21 keeps the same variables 2 bytes higher
        s.seen = 0; s.tx = []; s.q = []; s.out = []; s.words = []; s.quiet = 0; s.t0 = 0; s.fil = None; s.quiet = 1; s.title = title
        s.run(.05)
        for part in ([0xfa, 0xfb, 0x24, 0xfd], [0x20], [0x24], [0xfe]):   # bus login
            s.put(part); s.run(.012)
        s.out = []; s.words = []; s.quiet = 0; s.t0 = s.L.emu_now()

    def say(s, t, x): s.out.append('%9.3f s  %s' % (t - s.t0, x))
    def flush(s):
        if s.fil: s.say(s.fil[0], 'filament latch %d -> %d (ended here)' % (s.fil[1], s.fil[2])); s.fil = None

    def run(s, d):
        s.L.emu_run(d); e = s.L.emu_ev()
        for i in range(s.seen, s.L.emu_nev()):
            t, k, a, b = e[i].t, e[i].kind, e[i].a & 255, e[i].b & 255
            if k == 7:
                if b: s.tx.append(a)
            elif k == 2:                         # a ramp is folded into one line
                if s.fil and t - s.fil[0] < .7: s.fil = (t, s.fil[1], b)
                else: s.flush(); s.fil = (t, a, b)
            elif k in LATCH: s.say(t, '%s latch %02X -> %02X' % (LATCH[k], a, b))
            elif k == 6: s.say(t, 'ACC-ON ' + ('off' if b else 'on'))
            elif k == 5: s.say(t, ', '.join('%s %s' % (n, 'off' if b >> i & 1 else 'on') for i, n in P9 if (a ^ b) >> i & 1))
        s.seen = s.L.emu_nev()
        if s.seen > 100000: C.c_int.in_dll(s.L, 'nev').value = s.seen = 0      # all read: empty the event list before it is full (200,000)
        if s.quiet: s.out = []; s.fil = None
        if s.fil and s.L.emu_now() - s.fil[0] > .7: s.flush()

    def put(s, bs):
        for b in bs: s.L.bus_put(b)

    def wait(s, n, limit=.03):
        t = s.L.emu_now()
        while len(s.tx) < n and s.L.emu_now() - t < limit: s.run(.0005)
        return len(s.tx) >= n

    def cycle(s):
        if s.q:
            w = s.q.pop(0); f = [2 * len(w)] + [x for v in w for x in (v >> 8, v & 255)]
            s.say(s.L.emu_now(), 'PC/EOS -> HT  ' + ' '.join('%04X' % v for v in w))
            s.put([0xf1] + f + [-sum(f) & 255])
            while not s.L.bus_idle(): s.run(.0005)
        s.tx = []; s.put([0x24])                 # token to HT
        if s.wait(1) and s.tx[0] == 0xf1 and s.wait(2) and s.wait(s.tx[1] + 3, .5):
            d = s.tx[1:s.tx[1] + 3]; assert sum(d) & 255 == 0, d
            w = [d[i] << 8 | d[i + 1] for i in range(1, d[0], 2)]; s.words += w
            s.say(s.L.emu_now(), 'HT -> PC/EOS  ' + ' '.join('%04X' % v for v in w))
            s.tx = []
        t = s.L.emu_now()                        # HT passes the token to 20, the node below it
        while 0x20 not in s.tx and s.L.emu_now() - t < .05: s.run(.0005)
        s.run(.005)                              # HT opens its receiver about 3 ms after its token byte

    def bus(s, d):
        t = s.L.emu_now()
        while s.L.emu_now() - t < d: s.cycle()

    def send(s, *w, after=.3): s.q.append(w); s.bus(after)
    def at(s, x): s.say(s.L.emu_now(), '** ' + x)
    def state(s):
        p = s.L.emu_peek; s.flush()
        n = p(0xffc1)
        s.at('state: %s; ACC %02X, FIL %d, bias %02X/%02X' % (' '.join(m for i, m in P9 if not n >> i & 1), *(s.L.get_latch(i) for i in range(4))))
    def volt(s, i): s.send(0x0000 | i, after=.1); s.send(0x6000, after=2.5)


def on(s):
    """Normal start: 20 kV, filament 200, HT ON, then HT OFF"""
    s.volt(10); s.send(0x0100 | 200); s.send(0x4001, after=3.5); s.state(); s.send(0x4000, after=.5); s.state()
def on_no_kv(s):
    """HT ON straight after reset, with no kV command"""
    s.send(0x4001, after=.5); s.state()
def not_ready(s):
    """HT ON while EVAC does not give HT READY"""
    s.G.evac_ok = 0; s.send(0x4001, after=1); s.state()
def ready_lost(s):
    """HT READY drops for 2 ms while HT is on, then comes back"""
    s.volt(10); s.send(0x01c8); s.send(0x4001, after=3); s.at('HT READY lost'); s.G.evac_ok = 0; s.run(.002)
    s.G.evac_ok = 1; s.at('HT READY back'); s.bus(2); s.state()
def kv_on(s):
    """kV steps with HT on: 20, 8, 3, 0.5 kV and back to 20"""
    s.volt(10); s.send(0x01c8); s.send(0x4001, after=3)
    for i in (22, 27, 52, 10): s.at(kv(i)); s.volt(i); s.bus(1); s.state()
def open_fil(s):
    """Filament breaks while HT is on"""
    s.volt(10); s.send(0x01c8); s.send(0x4001, after=3.5); s.at('filament broken'); s.G.fil_ok = 0; s.bus(4); s.state()
def no_fil(s):
    """HT ON with an open filament from the start"""
    s.G.fil_ok = 0; s.volt(10); s.send(0x01c8); s.send(0x4001, after=6); s.state()
def test_ok(s):
    """Filament test (6180) with a good filament, set at 50"""
    s.volt(10); s.send(0x0132); s.send(0x4001, after=2); s.send(0x6180, after=8); s.state()
def test_open(s):
    """Filament test (6180) with an open filament"""
    s.G.fil_ok = 0; s.volt(10); s.send(0x0132); s.send(0x4001, after=2); s.send(0x6180, after=8); s.state()
def test_cut(s):
    """HT OFF in the middle of a filament test, then a new filament setting"""
    s.volt(10); s.send(0x0132); s.send(0x4001, after=2); s.send(0x6180, after=.5); s.send(0x4000, after=1)
    s.send(0x01c8, after=1); s.at('F90A (test state) = %d, setting F8FE = %d' % (s.L.emu_peek(0xf90a + s.shift), s.L.emu_peek(0xf8fe + s.shift)))
    s.send(0x4001, after=8); s.send(0x01c8, after=3); s.state()
def off_in_ramp(s):
    """HT OFF while the filament is being lowered, then HT ON again"""
    s.volt(10); s.send(0x01c8); s.send(0x4001, after=3.5); s.send(0x0164, after=.4); s.send(0x4000, after=1); s.state()
    s.at('F901 (filament now) = %d' % s.L.emu_peek(0xf901 + s.shift)); s.send(0x4001, after=3); s.state()
def fil_stuck(s):
    """Filament setting to 0, HT OFF 0.4 s later, then 60 s of waiting with HT off"""
    s.volt(10); s.send(0x01c8); s.send(0x4001, after=3.5); s.send(0x0100, after=.4); s.send(0x4000, after=1); s.state(); s.bus(60); s.at('60 s later'); s.state()
def fil_wait(s):
    """The same, but HT OFF 3 s after the setting was lowered"""
    s.volt(10); s.send(0x01c8); s.send(0x4001, after=3.5); s.send(0x0100, after=3); s.send(0x4000, after=1); s.state()
def clear_on_off(s):
    """Filament stuck at 255, then HT ON, 4 s wait, HT OFF"""
    s.volt(10); s.send(0x01c8); s.send(0x4001, after=3.5); s.send(0x0164, after=.4); s.send(0x4000, after=1); s.state(); s.send(0x4001, after=4); s.state(); s.send(0x4000, after=1); s.state()
def clear_slider(s):
    """Filament stuck at 255, then a filament setting and a kV change with HT off"""
    s.volt(10); s.send(0x01c8); s.send(0x4001, after=3.5); s.send(0x0164, after=.4); s.send(0x4000, after=1); s.send(0x0100, after=3); s.volt(15); s.state()
def off_twice(s):
    """The same, with a second HT OFF command before HT ON"""
    s.volt(10); s.send(0x01c8); s.send(0x4001, after=3.5); s.send(0x0164, after=.4); s.send(0x4000, after=1); s.send(0x4000, after=1); s.state()
def lost_in_ramp(s):
    """HT READY is lost just after a filament test, while the filament cools back to its setting, then HT ON"""
    s.volt(10); s.send(0x0132); s.send(0x4001, after=2); s.send(0x6180, after=3); s.at('HT READY lost'); s.G.evac_ok = 0; s.bus(1)
    s.G.evac_ok = 1; s.at('HT READY back'); s.send(0x4001, after=3); s.state()
def lab6(s):
    """LaB6 mode: slow heating"""
    s.send(0x7704); s.volt(10); s.send(0x01c8); s.send(0x4001, after=60); s.state(); s.send(0x4000, after=.5)
def overload(s):
    """Load current at full scale"""
    s.volt(10); s.send(0x01c8); s.send(0x4001, after=3.5); s.at('load current at ADC full scale'); s.G.load = 245; s.bus(3); s.state()
def bus_dead(s):
    """Bus goes silent while HT is on"""
    s.volt(10); s.send(0x01c8); s.send(0x4001, after=3.5); s.at('bus silent for 30 s'); s.run(30); s.state()
    s.at('HT READY lost'); s.G.evac_ok = 0; s.run(.1); s.state()
def signals(s):
    """BEI/SEI, LV flag, and 6901/6900, which only V1.21 knows. HT stays off"""
    s.send(0x4f80); s.state(); s.send(0x4f81); s.state(); s.send(0x4f80); s.send(0x4404); s.state(); s.send(0x4f80); s.state()
    s.send(0x4402); s.send(0x4f80); s.state(); s.send(0x6901); s.state(); s.send(0x6900); s.state()
def version(s):
    """Version request"""
    s.send(0x6f24)
def store(s):
    """Store the bias for 20 kV, for tungsten and for LaB6, and compare the tables between grid points"""
    pk = lambda a: ' '.join('%02X' % s.L.emu_peek(a + i) for i in range(0, 21))
    names = {0xf780: 'W coarse', 0xf7b5: 'W fine', 0xf7fa: 'LaB6 coarse', 0xf82f: 'LaB6 fine'}
    def show():
        for a, n in names.items(): s.at('%-11s 30..10 kV: %s' % (n, pk(a)))
    show(); s.volt(10); s.send(0x0240); s.send(0x0380); s.send(0x1f02, after=1); show()
    s.send(0x1f0b, after=1); show()
def store_bad(s):
    """Store the bias at 19 kV, which is not a grid point"""
    s.volt(11); s.send(0x1f02, after=.5)


ALL = [on, on_no_kv, not_ready, ready_lost, kv_on, open_fil, no_fil, test_ok, test_open, test_cut, off_in_ramp, fil_stuck, fil_wait, clear_on_off, clear_slider, off_twice, lost_in_ramp, lab6, overload, bus_dead, signals, version, store, store_bad]


def one(job):
    name, path = job; f = globals()[name]; s = Sim(open(path, 'rb').read(), f.__doc__); f(s); s.flush()
    bad = s.L.emu_bad()
    s.out.append('unknown instructions: ' + ('none' if not bad else hex(bad)))
    s.out[:-1] = sorted(s.out[:-1], key=lambda x: float(x.split()[0]))
    return '==== %s: %s\n%s\n' % (name, f.__doc__, '\n'.join(s.out))


if __name__ == '__main__':
    import multiprocessing as mp
    a = sys.argv[1:]
    if '--rom' in a: i = a.index('--rom'); ROM = a[i + 1]; del a[i:i + 2]
    subprocess.run(['gcc', '-O2', '-shared', '-fPIC', '-o', SO, os.path.join(HERE, 'ht_board.c'), '-lm'], check=True)
    with mp.get_context('fork').Pool(maxtasksperchild=1) as p:
        for r in p.imap(one, [(n, ROM) for n in (a or [f.__name__ for f in ALL])]): print(r)
