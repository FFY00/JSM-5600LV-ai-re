#!/usr/bin/env python3
"""What U34 and U35 send to the vertical D/A converter, for all S1 settings and line counts."""
import glob, os, sys
sys.dont_write_bytecode = True
out = os.path.join(os.path.dirname(os.path.abspath(__file__)), '../../..')
sys.path.insert(0, os.path.join(out, 'Tools'))
import galdis

# counter pins (pin: bit), D/A pins from the lowest bit up, first bit
WIRING = {'U34': ({6: 0, 5: 1, 4: 2, 3: 3, 2: 4, 1: 5}, (18, 17, 16, 15, 14, 13), 0),
          'U35': ({5: 6, 4: 7, 7: 8, 3: 9, 2: 10, 1: 11}, (13, 14, 15, 16, 17, 18), 6)}

def table(folder):
    chips = {c: galdis.Gal(glob.glob(os.path.join(folder, f'CH-{c}-*.jed'))[0]) for c in WIRING}
    res = {}
    for n in range(16):
        s1 = [1 - (n >> i & 1) for i in range(4)]              # a switch that is ON pulls its pin to 0
        res[n] = []
        for count in range(4096):
            v = 0
            for c, (inp, outp, base) in WIRING.items():
                lv = dict.fromkeys(range(1, 20), 0)
                lv.update({p: count >> b & 1 for p, b in inp.items()})
                lv.update(zip((9, 12, 19, 11), s1))
                v |= sum(chips[c].value(p, lv) << (base + i) for i, p in enumerate(outp))
            res[n].append(v)
    return res

for folder in sys.argv[1:] or [os.path.join(out, 'Firmware', s, 'CH') for s in ('terminus', 'FFY00')]:
    print(folder)
    for n, r in table(folder).items():
        on = '+'.join(str(i + 1) for i in range(4) if n >> i & 1) or 'none'
        diff = [c for c in range(4096) if r[c] != c]
        if len(set(r)) == 1: text = f'always {r[0]}'
        elif not diff: text = 'the line count'
        else: text = f'the line count, except {diff[0]}-{diff[-1]} ({len(diff)} values), which give {min(r[c] for c in diff)}-{max(r[c] for c in diff)}'
        print(f'  S1 ON: {on:8} {text}')
