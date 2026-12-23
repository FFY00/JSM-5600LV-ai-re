#!/usr/bin/env python3
"""Check galdis.py with a second, separately written model of the GAL16V8.

  galcheck.py FILE.jed [...]
  galcheck.py --selftest FILE.jed [...]   change one fuse at a time and see if it is noticed

galdis.py turns each fuse row into a list of inputs. This model instead follows
the data sheet: it builds the 64 x 32 fuse matrix, feeds true and inverted
levels into the columns through each output cell's feedback selector, and
evaluates every row for a whole vector of input patterns at once.
Up to 2^16 patterns are tried per chip: all of them if the chip uses 16 inputs or fewer.
"""
import os, re, sys
import numpy as np
sys.dont_write_bytecode = True
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import galdis


def load(path):
    """Fuses as a plain array. Parsed line by line, unlike galdis."""
    f = np.zeros(2194, dtype=np.uint8)
    for line in open(path, encoding='latin1'):
        w = line.strip().strip('*').split()
        if w and re.fullmatch(r'L\d+', w[0]):
            bits = np.frombuffer(''.join(w[1:]).encode(), dtype=np.uint8) - 48
            f[int(w[0][1:]):int(w[0][1:]) + len(bits)] = bits
    return f


def feedback(cell, syn, ac0):
    """Pin that the odd column pair of a cell listens to (cell 0 = pin 19)."""
    pin, above = 19 - cell, 20 - cell           # own pin, neighbour one step up
    if ac0 and not syn: return pin              # registered: own pin or own flip-flop
    if ac0: return {0: 1, 7: 11}.get(cell, pin) # complex: own pin, outer cells take pins 1 and 11
    if cell == 0: return 1                      # simple: outer cells take pins 1 and 11,
    if cell == 7: return 11                     # upper half the pin above, lower half the pin below
    return above if cell <= 3 else pin - 1


def model(f, level):
    """level: dict pin -> bool vector. Returns pin -> (value, enable)."""
    syn, ac0 = int(f[2192]), int(f[2193])
    n = len(level[1])
    col = np.empty((32, n), dtype=bool)
    for i in range(8):
        a, b = level[2 + i], level[feedback(i, syn, ac0)]
        col[4 * i], col[4 * i + 1], col[4 * i + 2], col[4 * i + 3] = a, ~a, b, ~b
    blown = f[:2048].reshape(64, 32) == 1
    out = {}
    for c in range(8):
        rows = np.array([np.all(col | blown[8 * c + r][:, None], axis=0) & bool(f[2128 + 8 * c + r]) for r in range(8)])
        ac1, xor = f[2120 + c], bool(f[2048 + c])
        if not ac0:
            if ac1: continue                    # input only
            en, s = np.ones(n, bool), rows.any(0)
        elif syn or ac1:
            en, s = rows[0], rows[1:].any(0)
        else:
            en, s = ~level[11], rows.any(0)     # value = what the flip-flop loads
        out[19 - c] = (s ^ (not xor), en)
    return out


def used(f):
    """Pins with an intact fuse in any row that can be true. Taken from the fuses, not from galdis."""
    syn, ac0, pins = int(f[2192]), int(f[2193]), {11}
    for r in range(64):
        fuse = f[32 * r:32 * r + 32]
        if not f[2128 + r] or any(fuse[c] == 0 and fuse[c + 1] == 0 for c in range(0, 32, 2)): continue
        for i in range(8):
            if not fuse[4 * i:4 * i + 2].all(): pins.add(2 + i)
            if not fuse[4 * i + 2:4 * i + 4].all(): pins.add(feedback(i, syn, ac0))
    return pins


def check(path, f=None):
    """f: compare with these fuses instead of the file's own (used by --selftest)."""
    g = galdis.Gal(path)
    f = load(path) if f is None else f
    ins = sorted(used(f) | {q for c in g.cells.values() for t in c['terms'] + [c['oe'] or {}] for q in t})
    n = 1 << min(len(ins), 16)
    idx = np.arange(n) if len(ins) <= 16 else np.random.default_rng(1).integers(0, 1 << len(ins), n)
    level = {p: np.zeros(n, bool) for p in range(1, 20)}
    for k, p in enumerate(ins): level[p] = (idx >> k & 1).astype(bool)
    m, bad = model(f, level), []
    if sorted(m) != sorted(p for p in g.cells if g.cells[p]['kind'] == 'output' or p in m and not m[p][1].any()):
        bad.append('different set of outputs')
    for p in g.outputs():
        c = g.cells[p]
        def ev(terms):
            r = np.zeros(n, bool)
            for t in terms:
                x = np.ones(n, bool)
                for q, v in t.items(): x &= level[q] == bool(v)
                r |= x
            return r
        if not np.array_equal(ev(c['terms']) ^ (not c['high']), m[p][0]): bad.append(f'pin {p} value')
        if not np.array_equal(ev([c['oe']]), m[p][1]): bad.append(f'pin {p} enable')
    return n, len(ins), bad


def selftest(path):
    """Change every fuse of every used row, one at a time. Returns (tried, noticed)."""
    f, tried, seen = load(path), 0, 0
    for r in range(64):
        row = f[32 * r:32 * r + 32]
        if not f[2128 + r] or row.all() or any(row[c] == 0 and row[c + 1] == 0 for c in range(0, 32, 2)): continue
        for c in range(32):
            g = f.copy(); g[32 * r + c] ^= 1
            tried += 1; seen += bool(check(path, g)[2])
    return tried, seen


if __name__ == '__main__':
    if len(sys.argv) < 2: raise SystemExit(__doc__)
    if sys.argv[1] == '--selftest':
        t = [selftest(p) for p in sys.argv[2:]]
        raise SystemExit(print(f'{sum(a for a, b in t)} single fuse changes, {sum(b for a, b in t)} noticed'))
    fail = 0
    for path in sys.argv[1:]:
        n, k, bad = check(path)
        fail += bool(bad)
        print(f'{os.path.basename(path):<28} {k:2} inputs {n:6} patterns  {"; ".join(bad) or "same"}')
    print(f'{len(sys.argv) - 1} chips, {fail} with differences')
