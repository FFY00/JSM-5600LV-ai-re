#!/usr/bin/env python3
"""What the real HT programs do when their message is refused on the bus.

HT is asked for its version. Right after its answer another board sends F9 ("refused"), as every board
does after a damaged message. Uses the HT emulator in ../../../BJ-high-voltage/HT-V1.18/tools. Needs gcc.
"""
import multiprocessing as mp, os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); OUT = os.path.join(HERE, '../../../..')
sys.path.insert(0, os.path.join(OUT, 'Boards/BJ-high-voltage/HT-V1.18/tools'))
import ht_sim as H

def one(job):
    ver, delay, byte = job
    s = H.Sim(open(os.path.join(OUT, 'Firmware/%s/BJ/HT-BJ-U21-%s-PS00010.bin' % ({'V1.18': 'terminus', 'V1.21': 'FFY00'}[ver], ver)), 'rb').read(), '')
    s.bus(1)                                          # normal traffic first
    s.put([0xF1, 2, 0x6F, 0x24, 0x6B]); s.run(.02)     # ask for the version
    s.tx = []; first = []
    for _ in range(10):
        s.put([0x24])
        if s.wait(1) and s.tx[0] == 0xF1: s.wait(2); s.wait(s.tx[1] + 3, .1); break
        s.run(.02); s.tx = []
    n = s.tx[1] + 3; first = s.tx[:n]
    s.run(delay)
    if byte is not None: s.put([byte])
    s.run(.03); reply = s.tx[n:]
    s.tx = []; s.put([0x24]); s.run(.03)              # the next turn
    return '%s, %-12s %.0f ms after the message: message %s, then %s; next turn: %s' % (ver, 'nothing' if byte is None else '%02X' % byte,
        delay * 1000, bytes(first).hex(' '), bytes(reply).hex(' ') or 'nothing', bytes(s.tx).hex(' '))

if __name__ == '__main__':
    subprocess.run(['gcc', '-O2', '-shared', '-fPIC', '-o', H.SO, os.path.join(OUT, 'Boards/BJ-high-voltage/HT-V1.18/tools/ht_board.c'), '-lm'], check=True)
    jobs = [(v, d, b) for v in ('V1.18', 'V1.21') for d, b in ((0, None), (0, 0xF9), (.002, 0xF9), (.004, 0xF9), (.008, 0xF9), (.012, 0xF9))]
    with mp.get_context('fork').Pool(8, maxtasksperchild=1) as p:
        for r in p.imap(one, jobs, chunksize=1): print(r)
