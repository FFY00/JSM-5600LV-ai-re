#!/usr/bin/env python3
"""Can the send queue of the HT board stop at a length byte FF or FE by itself? That stops the whole bus, and then HT OFF from the PC does not arrive.
usage: ht_stuck.py [--old] [--version] [tries per case, default 400]       --old = V1.18, --version = the answer to 6F24, asked at a start of FIS or the PC, is hit instead
The filament slider is moved a few times, so real reports fill the 32-byte ring. Then one load current report (5 ms interrupt) is queued in the middle of the
4-byte answer 77C0 02xx, as in ht_extra.py --queue. Only that one moment is set by hand. Then 200 turns of the bus. One board, no other boards.
  no FF       settings 40-200, load current below 150
  slider max  the slider passes the end, setting 255
  slider 254  the slider passes 254
  overload    the load current is near the end of the scale (62DD, 62F5), then the filament is turned down
  open        an open filament was reported once (61FF), then the slider is moved
STUCK = the reading position stands still. At FF the board sends F1 00 at every turn. At FE it sends F1 FE and 254 bytes again and again and never gives up the line.
same message for ever = a length byte 1F, 3F, ... DF: length + 1 is a multiple of 32, so the reading position comes back to the same place."""
import multiprocessing as mp, os, random, subprocess, sys
from collections import Counter
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ht_extra as X
CASES = ('no FF', 'slider max', 'slider 254', 'overload', 'open')
KINDS = ('recovered', 'old messages go on', 'same message for ever', 'STUCK at FF', 'STUCK at FE', 'still, other byte', 'not tried')


def one(job):
    rom, case, k, ver = job; X.ROM = rom; R = random.Random('%s%d' % (case, k)); s = X.H.Sim(open(rom, 'rb').read(), ''); X.ready(s)
    p, q, d = s.L.emu_peek, s.L.emu_poke, -s.shift + 2; new = rom == X.NEW; rd, wr, ring = (0xf8a5, 0xf8a8, 0xf884) if new else (0xf8a3, 0xf8a6, 0xf882)
    assert (0xf8a5 - d, 0xf8a8 - d, 0xf884 - d) == (rd, wr, ring)
    val = lambda: R.randint(40, 200)
    def go(x, n):
        X.turn(s, (0x100 | x,))
        for _ in range(n): X.turn(s)
    s.G.load = 60; s.bus(1); hist = [val() for _ in range(R.randint(1, 5))]
    if case == 'slider max': hist[R.randrange(len(hist))] = 255
    if case == 'slider 254': hist[R.randrange(len(hist))] = 254
    if case == 'overload': s.G.load = 255; s.bus(R.uniform(.7, 1.5))
    if case == 'open': s.G.fil_ok = 0; X.turn(s, (0x01c8,)); s.bus(2.5)
    for h in hist:
        go(h, R.randint(1, 12))
        if case in ('no FF', 'slider max', 'slider 254'): s.G.load = R.randint(30, 149)
    held = [p(ring + i) for i in range(32)]; f = [2, 0x6f, 0x24] if ver else [2, 1, val()]; s.put([0xf1] + f + [-sum(f) & 255]); a = 0x187e if new else 0x187a; t = s.L.emu_now()
    while s.L.emu_pc() != a:
        s.L.emu_run(2.1e-7)
        if s.L.emu_now() - t > .5: return case, 'not tried', 0
    for _ in range(R.randint(60, 190) if ver else 76 + R.randint(-8, 8)): s.L.emu_run(2.1e-7)
    new_load = R.randint(150, 254) if case == 'overload' else 0 if case == 'open' else R.randint(30, 149)
    s.G.load = new_load; q(0xf868, new_load); q(0xf869, new_load ^ 0x20); q(0xf8fd - d, 0x3f); q(0xff91, p(0xff91) | 8); s.run(.01); seen = []
    for n in range(200):
        x, _ = X.turn(s); seen.append((p(rd), bytes(x) if x else b''))
    still = len({r for r, _ in seen[-20:]}) == 1 and p(rd) != p(wr); at = p(ring + p(rd)); ff = 0xff in held or 0xfe in held
    r = 'STUCK at %02X' % at if still and at > 0xfd else 'same message for ever' if still and at % 32 == 31 else 'still, other byte' if still else 'old messages go on' if any(len(b) > 11 for _, b in seen[-60:]) else 'recovered'
    if os.environ.get('SHOW'): print(case, k, r, bytes(held).hex(), ' '.join(b.hex()[:24] for _, b in seen if b)[:400], flush=True)
    return case, r, ff


if __name__ == '__main__':
    rom = X.OLD if '--old' in sys.argv else X.NEW; n = int(next((a for a in sys.argv[1:] if a.isdigit()), 400)); C = Counter()
    subprocess.run(['gcc', '-O2', '-shared', '-fPIC', '-o', X.H.SO, os.path.join(X.HERE, '../../HT-V1.18/tools/ht_board.c'), '-lm'], check=True)
    with mp.get_context('fork').Pool(maxtasksperchild=1) as P:
        for c, r, ff in P.imap_unordered(one, [(rom, c, k, '--version' in sys.argv) for c in CASES for k in range(n)]): C[c, r] += 1; C[c, 'FF'] += ff
    print('V1.18' if '--old' in sys.argv else 'V1.21')
    for c in CASES: print('  %-10s  FF or FE in the ring before: %4d.  %s' % (c, C[c, 'FF'], ', '.join('%s %d' % (r, C[c, r]) for r in KINDS if C[c, r])))
