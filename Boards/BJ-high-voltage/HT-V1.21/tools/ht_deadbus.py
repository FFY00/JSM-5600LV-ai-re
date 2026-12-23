#!/usr/bin/env python3
"""HT V1.21 and V1.18 while the bus is dead, as when EOS hangs: what do a loss of HT READY and a reset do?

  python3 -B ht_deadbus.py        all cases, both versions, about half a minute
Start: 20 kV, filament 200, HT on. Then no board is called any more except EOS, at one of 8 moments:
  silent    no byte at all
  FIS 3.14  FA FB 21 21 FB 22 every 33 ms        FIS 1.32  FA FB 22 every 23 ms
Load current: steady, or changing every 0.2 s, so that reports fill the send queue that nobody empties.
What the PC hears afterwards: ht_deadbus_all.py, with all boards.
A real reset also stops the processor for a while. This file starts at the release of the reset."""
import multiprocessing as mp, os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '../../HT-V1.18/tools'))
import ht_sim as H
DUMPS = os.path.join(HERE, '../../../../Firmware')
ROMS = {'V1.21': DUMPS + '/FFY00/BJ/HT-BJ-U21-V1.21-PS00010.bin', 'V1.18': H.ROM}
CALLS = {'silent': ((), .033), 'FIS 3.14': ((0xfa, 0xfb, 0x21, 0x21, 0xfb, 0x22), .033), 'FIS 1.32': ((0xfa, 0xfb, 0x22), .023)}
PIN = {'HT': 0x80, 'DET': 0x20, 'PMT': 0x01}


def off(s):
    p = s.L.emu_peek(0xffc1)
    return {n: bool(p & m) for n, m in PIN.items()} | {'ACC': bool(s.L.emu_peek(0xffb3) & 1), 'FIL0': s.L.get_latch(1) == 0}


def dead(s, bus, d, moving, stop=None):
    """d seconds of dead bus. stop: end when it returns true. Gives the time passed"""
    call, gap = CALLS[bus]; t = s.L.emu_now(); k = 0; nxt = t
    while s.L.emu_now() - t < d:
        if s.L.emu_now() >= nxt: s.put(call); nxt += gap
        if moving: s.G.load = 60 + 40 * (int((s.L.emu_now() - t) / .2) % 2)
        s.run(.0002 if stop else .002)
        if stop and stop(): break
    return s.L.emu_now() - t


def start(rom, i):
    s = H.Sim(open(rom, 'rb').read(), ''); s.volt(10); s.send(0x01c8); s.send(0x4001, after=3.5); s.G.load = 60; s.bus(1 + i * .037); return s


def job(a):
    ver, bus, moving, what, i = a; s = start(ROMS[ver], i); r = {}
    dead(s, bus, 60, moving); r['still on'] = not any(list(off(s).values()))
    done = lambda: all(off(s).values())
    if what == 'READY':                      # contact opens for 5 ms, then closes again
        s.G.evac_ok = 0; t = dead(s, bus, .005, moving, done); dead(s, bus, .005 - t, moving); s.G.evac_ok = 1
    else:                                    # reset released, HT READY comes back 1 s later
        rom = open(ROMS[ver], 'rb').read(); s.L.emu_init(rom, len(rom)); s.seen = 0; s.tx = []; s.G.evac_ok = 0
        t = dead(s, bus, 3, 0, done); dead(s, bus, 1, 0); s.G.evac_ok = 1
    r['ms'] = t * 1000; r['off'] = done(); r['pins'] = off(s)
    dead(s, bus, 30, moving and what == 'READY'); r['30 s'] = done()
    r['bad'] = s.L.emu_bad()
    return a, r


if __name__ == '__main__':
    subprocess.run(['gcc', '-O2', '-shared', '-fPIC', '-o', H.SO, os.path.join(HERE, '../../HT-V1.18/tools/ht_board.c'), '-lm'], check=True)
    jobs = [(v, b, m, w, i) for v in ROMS for w in ('READY', 'reset') for b in CALLS for m in (0, 1) for i in range(8)]
    with mp.get_context('fork').Pool(maxtasksperchild=1) as p: res = p.map(job, jobs, chunksize=1)
    print('version  event  bus       load     tries  on after 60 s  all off  slowest ms  off 30 s later')
    for k in dict.fromkeys(j[:4] for j in jobs):
        g = [r for a, r in res if a[:4] == k]; n = lambda f: sum(bool(r[f]) for r in g)
        print('%-7s  %-5s  %-8s  %-7s  %5d  %13d  %7d  %10.1f  %14d' % (k[0], k[3], k[1], 'moving' if k[2] else 'steady', len(g), n('still on'), n('off'), max(r['ms'] for r in g), n('30 s')))
        left = {m for r in g for m, x in r['pins'].items() if not x}
        if left: print('         left on in some tries: ' + ', '.join('%s %d' % (m, sum(not r['pins'][m] for r in g)) for m in sorted(left)))
    print('unknown instructions:', [hex(r['bad']) for a, r in res if r['bad']] or 'none')
