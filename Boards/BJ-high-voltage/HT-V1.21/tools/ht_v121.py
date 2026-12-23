#!/usr/bin/env python3
"""Extra scenarios for HT V1.21. Uses the simulator and board model of V1.18 unchanged.

  python3 -B ht_v121.py                the extra scenarios below
  python3 -B ht_v121.py fil_stuck      one of them
  python3 -B ht_v121.py --sweep        filament fault: HT OFF at 100 different moments of a ramp
The 24 common scenarios: python3 -B ../../HT-V1.18/tools/ht_sim.py --rom <V1.21 dump>"""
import multiprocessing as mp, os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '../../HT-V1.18/tools'))
import ht_sim as H
ROM = os.path.join(HERE, '../../../../Firmware/FFY00/BJ/HT-BJ-U21-V1.21-PS00010.bin')
fil = lambda s: s.L.get_latch(1)


def fault(s):
    s.volt(10); s.send(0x01c8); s.send(0x4001, after=3.5); s.send(0x0100, after=.4); s.send(0x4000, after=1)


def fil_stuck(s):
    """Filament slider to 0, HT OFF 0.4 s later, then nothing for 60 s"""
    fault(s); s.state(); s.bus(60); s.at('60 s later'); s.state()
def fil_wait(s):
    """The same, but HT OFF 3 s after moving the slider"""
    s.volt(10); s.send(0x01c8); s.send(0x4001, after=3.5); s.send(0x0100, after=3); s.send(0x4000, after=1); s.state()
def clear_on_off(s):
    """Fault, then HT ON, 4 s wait, HT OFF"""
    fault(s); s.state(); s.send(0x4001, after=4); s.state(); s.send(0x4000, after=1); s.state()
def clear_slider(s):
    """Fault, then a filament setting and a kV change while HT is off"""
    fault(s); s.state(); s.send(0x0150, after=3); s.at('after 0150'); s.state(); s.send(0x0100, after=3); s.at('after 0100'); s.state()
    s.volt(15); s.at('after a kV change'); s.state()
def fault_kv(s):
    """Fault caused by a kV decrease only: 30 to 4 kV at filament 200, HT OFF during the filament correction"""
    s.volt(0); s.send(0x01c8); s.send(0x4001, after=3.5); s.send(0x001a, after=.1); s.send(0x6000, after=0)
    t = s.L.emu_now()
    while fil(s) == 200 and s.L.emu_now() - t < 4: s.cycle()
    s.send(0x4000, after=1); s.state()
def fault_evac(s):
    """Fault caused by loss of HT READY (vacuum, vent) 0.4 s after lowering the slider; it does not come back"""
    s.volt(10); s.send(0x01c8); s.send(0x4001, after=3.5); s.send(0x0100, after=.4); s.at('HT READY lost'); s.G.evac_ok = 0; s.bus(5); s.state()
def collector(s):
    """Collector relay: kV steps, then 6901/6900 with SEI, BEI and LV"""
    s.send(0x4f80); s.volt(10); s.send(0x4001, after=1); s.volt(25); s.state(); s.send(0x6901); s.state()
    s.send(0x4f81); s.state(); s.send(0x4f80); s.state(); s.send(0x6900); s.state(); s.send(0x4404); s.send(0x6901); s.state()
def tests(s):
    """Filament test with each code, good and then open filament"""
    s.volt(10); s.send(0x0132); s.send(0x4001, after=2)
    for c in (0x80, 0x90, 0xa0, 0xb0): s.send(0x6100 | c, after=6)
    s.at('filament broken'); s.G.fil_ok = 0; s.bus(2)
    for c in (0x80, 0x90, 0xa0, 0xb0): s.send(0x6100 | c, after=6)
    s.state()


def running(s, load=100):
    """HT on at 20 kV, filament 200, low collector voltage chosen"""
    s.volt(10); s.send(0x01c8); s.send(0x4f80); s.send(0x4001, after=3.5); s.send(0x6901); s.G.load = load; s.bus(1); s.state()
def outs(s, bus):
    """Ten minutes, reporting any change of the outputs, then HT READY lost"""
    p = lambda: (s.L.emu_peek(0xffc1), s.L.emu_peek(0xffb3) & 1, *(s.L.get_latch(i) for i in range(4)))
    a = p(); n = 0
    for i in range(600):
        (s.bus if bus else s.run)(1)
        if p() != a: n += 1; s.at('outputs changed: %s' % (p(),)); a = p()
    s.at('600 s later, output changes: %d' % n); s.state(); s.at('HT READY lost'); s.G.evac_ok = 0
    (s.bus if bus else s.run)(1); s.state()
def pc_silent(s):
    """Bus keeps running, but no command arrives for 10 minutes"""
    running(s); outs(s, 1)
def bus_silent(s):
    """The bus stops completely for 10 minutes"""
    running(s); outs(s, 0)
def bus_cut_frame(s):
    """The bus stops in the middle of an HT OFF message, for 10 minutes"""
    running(s); s.put([0xf1, 0x02, 0x40]); outs(s, 0)
def silent_overload(s):
    """PC silent and load current at the top of the scale for 10 minutes"""
    running(s, 255); outs(s, 1)
def silent_then_off(s):
    """HT OFF after silence: PC silent, bus stopped, bus stopped and logged in again"""
    running(s); s.bus(60); s.send(0x4000, after=1); s.at('after 60 s PC silence and 4000'); s.state()
    s.send(0x4001, after=3); s.run(60); s.send(0x4000, after=1); s.at('after 60 s bus stop and 4000, no log-in'); s.state()
    for part in ([0xfa, 0xfb, 0x24, 0xfd], [0x20], [0x24], [0xfe]): s.put(part); s.run(.012)
    s.send(0x4000, after=1); s.at('after a new log-in and 4000'); s.state()

def off_repeat(s):
    """Fault, then HT OFF again 1 s later, as the PC library does when no 40xx report arrives"""
    fault(s); s.state(); s.send(0x4000, after=1); s.at('after the second HT OFF'); s.state(); s.bus(10); s.at('10 s later'); s.state()
def restart(s):
    """Only this board restarts at 20 kV, filament 200, HT on. The PC sends nothing. Then HT ON"""
    s.volt(10); s.send(0x01c8); s.send(0x4001, after=3.5); s.state(); s.flush()
    t = s.L.emu_now(); r = open(ROM, 'rb').read(); s.L.emu_init(r, len(r)); s.seen = 0; s.tx = []; s.t0 -= t - s.L.emu_now()
    s.at('board restarted'); s.run(.05)
    for part in ([0xfa, 0xfb, 0x24, 0xfd], [0x20], [0x24], [0xfe]): s.put(part); s.run(.012)
    s.bus(5); s.at('logged in again, 5 s later'); s.state(); s.send(0x4001, after=3); s.state()


ALL = [fil_stuck, fil_wait, clear_on_off, clear_slider, fault_kv, fault_evac, collector, tests, pc_silent, bus_silent, bus_cut_frame, silent_overload, silent_then_off, off_repeat, restart]


def one(n):
    f = globals()[n]; s = H.Sim(open(ROM, 'rb').read(), f.__doc__); f(s); s.flush(); bad = s.L.emu_bad()
    return '==== %s: %s\n%s\nunknown instructions: %s\n' % (n, f.__doc__, '\n'.join(sorted(s.out, key=lambda x: float(x.split()[0]))), hex(bad) if bad else 'none')


def sweep(i):
    s = H.Sim(open(ROM, 'rb').read(), ''); s.volt(10); s.send(0x01c8); s.send(0x4001, after=3.5); s.send(0x0100, after=.05 + i * .0185)
    before = fil(s); s.send(0x4000, after=1); first = fil(s); s.send(0x4000, after=1)
    return i, before, first, fil(s)


if __name__ == '__main__':
    a = sys.argv[1:]
    subprocess.run(['gcc', '-O2', '-shared', '-fPIC', '-o', H.SO, os.path.join(HERE, '../../HT-V1.18/tools/ht_board.c'), '-lm'], check=True)
    with mp.get_context('fork').Pool(maxtasksperchild=1) as p:
        if a == ['--sweep']:
            r = p.map(sweep, range(100)); mov = [x for x in r if x[1]]
            print('HT OFF during the ramp: %d tries, filament latch left at 255 in %d' % (len(mov), sum(x[2] == 255 for x in mov)))
            print('HT OFF after the ramp:  %d tries, left at 255 in %d' % (len(r) - len(mov), sum(x[2] == 255 for x in r if not x[1])))
            print('after a second HT OFF 1 s later: left at 255 in %d of %d' % (sum(x[3] == 255 for x in r), len(r)))
            print('exceptions:', [x for x in r if (x[2] == 255) != (x[1] > 0)])
        else:
            for t in p.imap(one, a or [f.__name__ for f in ALL]): print(t)
