#!/usr/bin/env python3
"""Search curves of AUTO V2.05 (answers to 6E08, 6E09 and 6E0A).

search_curves.py                 simulate all cases, print ../listings/search-curves.tsv
search_curves.py RECORDING.txt   decode a real recording: one message for each line, as hex words (6E0D 1A2B)

Columns: case, search, part, point, setting (X/Y for the stigmator), score or level, ratio to the median of the part.
The picture, noise and detector are invented. Only the program is real, so compare shapes, not heights."""
import statistics, sys
PART = {0x6E10: {0: 'objective', 2: 'coil, full range', 4: 'coil, medium', 6: 'coil, fine'}, 0x6E11: {0: 'stigmator grid'}, 0x6E12: {0: 'contrast', 2: 'brightness', 4: 'contrast, fine', 6: 'brightness, fine'}}
NAME = {0x6E08: 'focus', 0x6E09: 'stigmator', 0x6E0A: 'contrast and brightness'}


def decode(words):
    "messages -> [(search, part name, first, last, step, points, chosen, second, score)]"
    out = []; search = part = ''; first = last = step = 0; pts = []
    for w in words:
        w = list(w) + [0] * (4 - len(w))
        if w[0] in NAME and w[1] == 4: search = NAME[w[0]]
        elif w[0] in PART and not w[1] & 1: part = PART[w[0]].get(w[1], 'part %X' % w[1]); pts = []
        elif w[0] == 0x6E0B: first, last, step = w[1:4]
        elif w[0] == 0x6E0D: pts.append(w[1])
        elif w[0] == 0x6E0F: out.append((search, part, first, last, step, pts, *w[1:4]))
    return [unwrap(c) for c in out]


def unwrap(c):
    "Only the low 16 bits of each score are sent. If a point is above the chosen score, the scores have passed 65535: add one turn"
    if c[0] == 'contrast and brightness' or not c[5] or max(c[5]) <= c[8]: return c
    top = c[8]; return (*c[:5], [p + 65536 if p <= top else p for p in c[5]], *c[6:8], top + 65536)


def setting(c, i):
    "setting of point i. The brightness searches by halving do not send theirs"
    search, part, first, last, step, pts = c[:6]
    if search == 'stigmator': return '%03X/%03X' % (first + step * (i // 6), first + step * (i % 6))
    if part.startswith('brightness') and len(pts) - 1 != (last - first) // max(step, 1): return 'try %d' % (i + 1)
    if part == 'objective' and first < 0x800 and step == 0x10 and last == 0xFFF:   # wide search: half steps below 800
        a = first
        for _ in range(i): a += 8 if a < 0x800 else 16
        return '%03X' % a
    return '%03X' % (first + step * i)


def rows(case, curves):
    for c in curves:
        med = statistics.median(c[5]) if c[5] else 0
        for i, p in enumerate(c[5]): yield '\t'.join([case, c[0], c[1], str(i + 1), setting(c, i), str(p), '%.2f' % (p / med) if med else ''])
        yield '\t'.join([case, c[0], c[1], 'chosen', '%03X/%03X' % c[6:8] if c[0] == 'stigmator' else '%03X' % c[6], str(c[8]), ''])


def simulate():
    from conditions import scene, command
    def ask(m, w):
        k = len(m.sent); m.queue.append([w, 1]); m.run(until=lambda m: [w, 2] in [x for _, x in m.sent[k:]], seconds=30); return decode(x for _, x in m.sent[k:])
    def noscan(m): m.tabv = m.tabh = b'\x80' * 32768
    def novideo(m): old = m.sp.line; m.sp.line = lambda p, dc: bytearray(0x8E for b in old(p, dc))
    for case, kw, fault, first in (('good', {}, None, 0x5301), ('good, but ACB before the first focus', {}, None, 0x5201), ('noisy', dict(noise=1.0), None, 0x5201),
                                   ('very noisy', dict(noise=4.0), None, 0x5201), ('no scan', {}, noscan, 0x5201), ('no video', {}, novideo, 0x5201)):
        m = scene(20, stig=(0x820, 0x7E0), **kw)
        if fault: fault(m)
        if first == 0x5201: command(m, 0x5201, seconds=60); yield from rows(case, ask(m, 0x6E0A))
        command(m, 0x5301, seconds=60); yield from rows(case + ', first focus', ask(m, 0x6E08))
        command(m, 0x5301, seconds=60); yield from rows(case + ', second focus', ask(m, 0x6E08))
        command(m, 0x5401, seconds=60); yield from rows(case, ask(m, 0x6E09))


if __name__ == '__main__':
    print('case\tsearch\tpart\tpoint\tsetting\tscore\tscore / median')
    if sys.argv[1:]: r = rows('recorded', decode([[int(x, 16) for x in l.split()] for l in open(sys.argv[1]) if l.strip()]))
    else: r = simulate()
    for l in r: print(l, flush=True)
