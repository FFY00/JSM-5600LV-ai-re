#!/usr/bin/env python3
"""Print the counter values at which the NP timing GALs switch their outputs on.

Counter weights come from pins.json: a pin named C512 carries the bit worth 512.
"""
import glob, json, os, sys
here = os.path.dirname(os.path.abspath(__file__))
sys.dont_write_bytecode = True
sys.path.insert(0, os.path.join(here, '../../../Tools'))
import galdis

LENGTH = {'NP-V14': 384, 'NP-V21': 2100, 'NP-V23': 1536, 'NP-V27': 2100, 'NP-V29': 1536}
pins = json.load(open(os.path.join(here, 'pins.json')))
for chip, length in LENGTH.items():
    g = galdis.Gal(glob.glob(os.path.join(here, f'../../../Firmware/terminus/NP/{chip}-*.jed'))[0])
    names = pins[chip]
    weight = {int(p): int(n[1:]) for p, n in names.items() if n[0] == 'C' and n[1:].isdigit()}
    print(f'{chip}  counts 0-{length - 1}, other inputs low')
    for p in g.outputs():
        on = [g.value(p, {q: int(bool(n & weight.get(q, 0))) for q in range(1, 20)}) for n in range(length)]
        edges = [i for i in range(length + 1) if (on[i] if i < length else 0) != (on[i - 1] if i else 0)]
        runs = [f'{a}-{b - 1}' for a, b in zip(edges[::2], edges[1::2])]
        more = f' ... {len(runs)} ranges' if len(runs) > 6 else ''
        print(f'  pin {p} {names.get(str(p), ""):12} {" ".join(runs[:6])}{more}')
