#!/usr/bin/env python3
"""Random PC commands to the FIS firmware in the emulator, to find commands that make it stop.

  random_commands.py 3.14|1.32 [SEED [COUNT]]

Left out, because they are known to stop it or can: DD (writes to any port), C0, C1 and C3 with length 0 or more than 64 bytes,
D2 with a size above 2, and bus messages that start with FF. After every tenth command the bus must still be running.
"""
import os, random, sys
V = sys.argv[1] if len(sys.argv) > 1 else '3.14'
SEED, COUNT = (int(x) for x in (sys.argv[2:4] + ['1', '300'][len(sys.argv[2:4]):]))
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, *['..'] * 3, 'NM-image-processor', 'FIS-V1.32', 'tools'))
if V == '3.14': sys.path.insert(0, HERE); import scenarios314
import scenarios as s

pick = random.choice
byte = lambda: random.randrange(256)
some = lambda n: [byte() for _ in range(n)]
OPS = [0, 2, 3, 0x12, 0xC0, 0xC1, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7, 0xC8, 0xCA, 0xCB, 0xCC, 0xCE, 0xD0, 0xD1, 0xD2, 0xD3, 0xD4, 0xD5,
       0xDC, 0xDE, 0xE0, 0xE8, 0xEA, 0xEC, 0xED, 0xFA]


def message(): return [random.randrange(1, 0xF0)] + some(pick([1, 2, 3, 4, 7]))


def command():
    o = pick(OPS)
    if o == 0xFA: b = message(); b = [pick([0, 1, 2, 3]), pick([0, 0, 0, 1]), 0, len(b)] + b; return [o] + [0] * 7 + [len(b), 0], b
    if o == 0xC0: b = message() + [0]; return [o, 0, 0, 0, len(b), 0], b
    if o == 0xC1: b = [byte() % 8 for _ in range(random.randrange(2, 65))]; return [o, 0, 0, 0, len(b), 0], b
    if o == 0xC2: return [o, pick([0, 1, 2, 0x10, byte()]), 0, 0, pick([0, 1, byte() % 20]), 0], []
    if o == 0xC3: b = [random.randrange(10), byte() % 7] + some(random.randrange(63)); return [o, 0, 0, 0, len(b), 0], b
    if o == 0xD2: return [o, byte() % 3, 0, 0, 0, 0], []
    if o >= 0xE0:
        n = pick([2, 4, 16, 64, 256, 640, 2048]); size = [n >> 8, n & 255, 0]
        if o == 0xE0: return [o, 0, byte() % 2, 0, 0, 0, 0] + size, some(n)
        return [o, 0 if o in (0xE8, 0xEA) else pick([0, 1, byte()]), 0, byte() % 20, 0, byte(), 0] + size, some(n) if o == 0xEA else []
    return [o, pick([0, 1, 2, byte()]), pick([0] * 9 + [byte()]), 0, pick([1, 2, 4, 8, 18, 30, 64, 100, 255]), 0], []


random.seed(SEED); m = s.up(); last = []; bad = 0
for i in range(COUNT):
    cdb, data = command(); last = last[-10:] + [bytes(cdb).hex(' ') + (' | ' + bytes(data[:12]).hex(' ') if data else '')]
    status = m.scsi(cdb, bytes(data), wait=20_000_000)[0]; m.run(pick([1000, 20_000, 100_000])); why = None if status in (0, 2) else 'no answer within 20 s'
    if not why and i % 10 == 9:
        n = len(m.bus.log); m.run(200_000)
        if len(m.bus.log) == n: m.run(4_000_000); why = 'the bus has stopped' if len(m.bus.log) == n else None
    if why: bad += 1; print('command %d: %s. The last ones, newest at the end:' % (i, why), *last[-4:], sep='\n  ', flush=True); m = s.up()
print('FIS V%s, series %d: %d commands, %d problems' % (V, SEED, i + 1, bad))
