#!/usr/bin/env python3
"""Run groups of NP GALs together, straight from the terminus dumps.

  groups.py tv      V14, V21, V27, V13, U2: TV sync over one full frame
  groups.py frame   V44: what happens at which scan line, for each scan format
  groups.py memory  V1, U99, V15, U83: one image memory cycle, access and refresh
  groups.py bank    V4, V15, V24, V30, V32, U83: what each value of port 100 selects
  groups.py speed   V42: clock divider and line time for each value of port 216

Pin meanings come from pins.json. What is assumed is printed with each result.
"""
import glob, json, os, sys
here = os.path.dirname(os.path.abspath(__file__))
sys.dont_write_bytecode = True
sys.path.insert(0, os.path.join(here, '../../../Tools'))
import galdis
PINS = json.load(open(os.path.join(here, 'pins.json')))
CLOCK = 24.192  # MHz, crystal X1 (photo)


def gal(chip):
    return galdis.Gal(glob.glob(os.path.join(here, f'../../../Firmware/terminus/NP/NP-{chip}-*.jed'))[0])


def levels(high=()):
    return {p: int(p in high) for p in range(1, 20)}


def counter(chip, pins, length):
    """Output levels of a chip for every value of the counter on its C... pins."""
    g = gal(chip)
    w = {int(p): int(n[1:]) for p, n in PINS['NP-' + chip].items() if n[0] == 'C' and n[1:].isdigit()}
    return [[g.value(p, {q: int(bool(n & w.get(q, 0))) for q in range(1, 20)}) for p in pins] for n in range(length)]


def pulses(phase):
    """Lengths of the sync pulses of one frame: [length, count], in steps of 4 clocks."""
    v13, u2 = gal('V13'), gal('U2')
    H = counter('V14', (13, 14, 15, 16, 17), 384)
    Q = counter('V21', (13, 14, 15, 16), 2100)
    table = {}
    def sync(h, q):
        if (h, q) not in table:
            lv = levels()
            lv.update(zip((1, 2, 3, 4, 5, 8, 7, 9, 6), q + h))
            o = levels()
            o.update({3: v13.value(14, lv), 4: v13.value(16, lv), 5: v13.value(18, lv), 9: v13.value(15, lv)})
            table[h, q] = 1 - u2.value(15, o)
        return table[h, q]
    H, Q = [tuple(x) for x in H], [tuple(x) for x in Q]
    s = [sync(H[t % 384], Q[(t - phase) // 96 % 2100]) for t in range(384 * 525)]
    n, runs = len(s), []
    for i in range(n):
        if s[i] and not s[i - 1]:
            j = i
            while s[j % n]: j += 1
            if runs and runs[-1][0] == j - i: runs[-1][1] += 1
            else: runs.append([j - i, 1])
    return runs


def tv():
    fits = {p: r for p in range(0, 96, 4) if len(r := pulses(p)) <= 9}
    print('Assumed: V13 combines V14 and V21, U2 pin 15 adds the gaps. The free choice is where in a')
    print('quarter line the V21 counter steps.', len(fits), 'of 24 positions give clean pulses:', list(fits))
    for length, count in fits[list(fits)[len(fits) // 2]]:
        print(f'  {count:4} pulses of {length * 4 / CLOCK:5.2f} us')


FORMATS = {240: (0, 0, 0), 480: (0, 1, 0), 960: (1, 0, 0), 1920: (1, 1, 0)}


def frame():
    g = gal('V44')
    names = PINS['NP-V44']
    w = {int(p): int(n[1:]) for p, n in names.items() if n[0] == 'V' and n[1:].isdigit()}
    print('Assumed: pin 9 = port 216 bit 1, pin 1 = bit 0, pin 11 = bit 3 or 2; counter steps of 8 lines')
    for fmt, (p9, p1, p11) in FORMATS.items():
        print(f'{fmt} lines')
        for p in g.outputs():
            on = []
            for line in range(0, 4096, 8):
                lv = {q: int(bool(line & w.get(q, 0))) for q in range(1, 20)}
                lv.update({9: p9, 1: p1, 11: p11})
                if g.value(p, lv): on.append(line)
            print(f'  pin {p}  {names[str(p)]:14}', ' '.join(f'{a}-{a + 7}' for a in on) or 'never')


def memory():
    print('State 0 to 7 = pins 1-3 as a binary number, pin 1 lowest. Eight steps of the crystal =',
          f'{8000 / CLOCK:.1f} ns. L = low = active')
    v1, u99, v15, u83 = gal('V1'), gal('U99'), gal('V15'), gal('U83')
    for name, acc in (('access, memory chip 0', 1), ('refresh', 0)):
        rows = {'V1-18, U99-13': [], 'V1-16, V1-17': [], 'U99-14': [], 'U99-15': [], 'V15-18': [], 'V15-16': [], 'U83-18': []}
        for n in range(8):
            st = {1: n & 1, 2: n >> 1 & 1, 3: n >> 2}
            a = levels(); a.update(st); a.update({4: acc, 5: 1, 6: 0, 7: 0, 9: 1})
            cas = v1.value(16, a)
            b = levels(); b.update(st); b[9] = acc
            c = levels(); c.update({1: cas, 2: cas, 8: 1})
            for k, v in zip(rows, (v1.value(18, a), cas, u99.value(14, a), u99.value(15, a), v15.value(18, b), v15.value(16, b), u83.value(18, c))):
                rows[k].append('-L'[v == 0])
        print(name); print(f'  {"state":14} 01234567')
        for k, v in rows.items(): print(f'  {k:14}', ''.join(v))


def bank():
    print('Assumed: port 100 bits 1-4 drive the chip number of U83, V4 and V32, strobes low')
    for v in list(range(0x14)) + [0x1D, 0x1E, 0x1F]:
        n, hit = v >> 1 & 15, []
        for chip in ('U83', 'V4', 'V32'):
            g = gal(chip); lv = levels({8}); lv.update({4 + i: n >> i & 1 for i in range(4)})
            hit += [f'{chip}-{p}' for p in g.outputs() if g.value(p, lv) == 0]
        print(f'  {v:02X}  chip number {n:2}  low: {" ".join(hit)}')


def speed():
    g = gal('V42')
    w = {1: 128, 2: 64, 3: 32, 4: 16, 5: 8, 6: 4, 7: 2, 8: 1}
    print('Assumed: pins 8 to 1 = divider outputs of V34, 3.024 MHz in; pin 19 = bit 7 inverted, pin 12 = bit 6 inverted, pin 13 = bit 3')
    for v in (0x51, 0x52, 0x9A, 0xE2, 0xEB):
        lv = levels(); lv.update({19: 1 - (v >> 7), 12: 1 - (v >> 6 & 1), 13: v >> 3 & 1})
        for n in range(1, 256):
            lv.update({p: int(bool(n & x)) for p, x in w.items()})
            if g.value(15, lv) == 0: break
        f = CLOCK / 8 / n * 1000
        print(f'  216 = {v:02X}: divided by {n:3} = {f:5.1f} kHz, {20 * f:.0f} counts in 20 ms, {80 * f:.0f} in 80 ms, {160 * f:.0f} in 160 ms')


if __name__ == '__main__':
    todo = {'tv': tv, 'frame': frame, 'memory': memory, 'bank': bank, 'speed': speed}
    if len(sys.argv) != 2 or sys.argv[1] not in todo: raise SystemExit(__doc__)
    todo[sys.argv[1]]()
