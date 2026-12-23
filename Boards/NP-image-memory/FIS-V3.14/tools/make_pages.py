#!/usr/bin/env python3
"""Writes 5-routines.md and 6-memory-map.md from the program and its names file.

  make_pages.py JOINED.bin MEMORY.ram NAMES.txt OUTPUT_FOLDER

JOINED.bin and MEMORY.ram come from Tools/v50dis.py --bin and Tools/v50boot.py. The
script is used for FIS V3.14 and V1.32. Change the names file, not the pages.
"""
import sys, os, re, argparse, bisect
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '../../../../Tools'))
import v50dis

binf, ram, names, out = sys.argv[1:5]
d = v50dis.build(argparse.Namespace(files=[binf, 'x'], bin=None, base=None, ds='40', ram=ram, names=names, no_scan=False, ports=False))
code, data, port = d.names
fs = sorted(d.funcs); of = lambda a: fs[bisect.bisect(fs, a) - 1]
nm = lambda f: code.get(f, f'{f:05X}')
note, order = {}, []
for l in open(names):
    k, _, c = l.partition('#'); k = k.split()
    if len(k) > 1 and k[0][:2] in ('D:', 'P:'): note[k[0]] = c.strip()
    if l.startswith('# File '): 
        s, t = l[7:].strip().split(' ', 1); order.append((int(s, 16), t))
files = dict(order)

# who is reached from reset and the interrupts
call = {f: set() for f in fs}; who = {f: set() for f in fs}; ptr = set(d.ptr.values())
for t, xs in d.xref.items():
    if t in call:
        for a, k in xs:
            if k in 'cC': call[of(a)].add(t); who[t].add(of(a))
seen, todo = set(), [f for f in fs if nm(f) == 'start' or nm(f).startswith('isr_') and 'unused' not in nm(f)]
while todo:
    f = todo.pop()
    if f in seen: continue
    seen.add(f); todo += call[f]

def users(s, n=4):
    s = sorted(nm(f) for f in s)
    return ', '.join(s[:n]) + (f' and {len(s)-n} more' if len(s) > n else '')

o = ['# Every routine', '',
     f'All {len(fs)} routines of the program, by source file. A source file is one code segment, so the grouping is JEOL\'s own. Made by [make_pages.py](' + os.path.relpath(os.path.abspath(__file__), os.path.abspath(out)).replace(' ', '%20') + ') from the listing and [names.txt](tools/names.txt).', '',
     f'- **{len(fs)-len(seen)} routines are never used.** Nothing calls them from the reset or an interrupt. They are marked "unused".',
     '- The names and purposes are from reading the code *[F]*. Names of registers are JEOL\'s, from the PC program *[D]*. Titles of the files are ours.',
     '- Address = linear address, as in the [listing](listings).', '']
last = None
for f in fs:
    cs = d.funcs[f]; title = files.get(cs, '?')
    if title != last:
        segs = [x for x in sorted(set(d.funcs.values())) if files.get(x) == title]
        o += ['', f'## {segs[0]:04X}' + (f' to {segs[-1]:04X}' if len(segs) > 1 else '') + f': {title}', '', '| Address | Name | What it does | Called from |', '|---|---|---|---|']; last = title
    w = users(who[f]) or ('interrupt' if nm(f).startswith('isr_') and f in seen else 'reset' if nm(f) == 'start' else '')
    p = v50dis.PURPOSE.get(f, '')
    o.append(f'| {f:05X} | {nm(f)} | {p[:1].upper() + p[1:]} | {w if f in seen else "**unused**" + (", " + w if w else "")} |')
open(os.path.join(out, '5-routines.md'), 'w').write('\n'.join(o) + '\n')

w, r = {}, {}
for off, xs in d.dref.items():
    for a, k in xs: (w if k == 'w' else r).setdefault(off, set()).add(of(a))
D = sorted(data)
hand = '<!-- hand -->\n<!-- end -->'          # this part of the page is written by hand and kept
if os.path.exists(os.path.join(out, '6-memory-map.md')):
    m = re.search(r'<!-- hand -->.*<!-- end -->', open(os.path.join(out, '6-memory-map.md')).read(), re.S)
    if m: hand = m[0]
def merge(t, i):
    lo = D[i]; hi = D[i + 1] if i + 1 < len(D) else lo + 1
    return set().union(*(t.get(x, set()) for x in range(lo, hi) if x in t)) if any(x in t for x in range(lo, hi)) else set()
o = ['# Memory map', '',
     'Variables, tables and ports of the program. Made by the same script as [the routines](5-routines.md), from [names.txt](tools/names.txt).', '',
     '## Whole memory', '', hand, '',
     '## Data segment', '',
     'Offsets in segment 0040. Linear address = offset + 400 (hex). The first part is copied from the ROM at start-up, the rest starts at 0. Tables of 2 or more bytes are given at their first byte.', '',
     '| Offset | Name | Meaning | Written by | Read by |', '|---|---|---|---|---|']
for i, off in enumerate(D):
    n = data[off]
    if re.match(r'reg_.._(new|value)$', n): continue
    o.append(f'| {off:04X} | {n} | {note.get(f"D:{off:04X}", "")} | {users(merge(w, i), 3)} | {users(merge(r, i), 3)} |')
o += ['', '## Registers in memory', '', 'Each has 4 bytes: new mark, number, value (low byte first). What they mean: [registers](4-firmware.md#registers).', '',
      '| Offset | Register | Set by |', '|---|---|---|']
for i, off in enumerate(D):
    m = re.match(r'reg_(..)_new$', data[off])
    if m:
        s = {f for x in (off, off + 2) for f in w.get(x, ())}
        t = note.get(f'D:{off:04X}', '').split(',')[-1].split(':')[0].strip()
        o.append(f'| {off:04X} | {m[1]} {t} | {users(s, 4) or "never"} |')
o += ['', '## Ports', '', '| Port | Name | Used by |', '|---|---|---|']
P = {}
for p, us in d.ports.items():
    if p is not None:
        for a, k, v in us: P.setdefault(p, set()).add((of(a), k))
for p in sorted(P):
    a = {f for f, k in P[p] if 'i' in k or 'r' in k}; b = {f for f, k in P[p]} - a
    o.append(f'| {p:04X} | {port.get(p, "")} {note.get(f"P:{p:04X}", "")} | {users(a | b, 5)} |')
open(os.path.join(out, '6-memory-map.md'), 'w').write('\n'.join(o) + '\n')
print(len(fs), 'routines,', len(fs) - len(seen), 'unused,', sum(1 for f in fs if f not in code), 'without a name')
