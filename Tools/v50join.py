#!/usr/bin/env python3
"""Checks a pair of V50 program EPROM dumps and joins them into one file.

  python3 v50join.py EVEN.bin ODD.bin [JOINED.bin]
  python3 v50join.py --again FIRST.bin SECOND.bin     compare two reads of one chip

EVEN is the chip on D0-D7, ODD the chip on D8-D15. 32 KB files are joined too, with a warning. NP board: U20, U21. NM: U28, U31. CD: U22, U23.
"""
import re, sys


def stuck(d):
    """Address lines that make no difference anywhere: the usual sign of a bad contact."""
    out = []
    for bit in range(len(d).bit_length() - 1):
        s = 1 << bit
        if all(d[i:i + s] == d[i + s:i + 2 * s] for i in range(0, len(d), 2 * s)): out.append('A%d' % bit)
    return out


def data_lines(d):
    a = o = d[0]
    for b in d: a &= b; o |= b
    return ['D%d always %d' % (i, a >> i & 1) for i in range(8) if a >> i & 1 or not o >> i & 1]


def start(j):
    """The V50 starts at FFFF0. A far jump there (EA) must lead into the ROM."""
    b = j[-16:]
    if b[0] != 0xEA: return None
    a = (b[3] | b[4] << 8) * 16 + (b[1] | b[2] << 8)
    return a if 0x100000 - len(j) <= a < 0x100000 else None


def main(a):
    if a[:1] == ['--again']:
        x, y = (open(f, 'rb').read() for f in a[1:3])
        n = sum(p != q for p, q in zip(x, y)) + abs(len(x) - len(y))
        print('identical' if not n else '%d bytes differ: a contact or the chip is unreliable' % n); return n > 0
    e, o = (open(f, 'rb').read() for f in a[:2]); bad = 0
    half = len(e) == len(o) == 32768
    for name, d in (('even', e), ('odd', o)):
        faults = [] if len(d) == 65536 or half else ['size is %d, a 27C512 has 65536 bytes' % len(d)]
        if len(set(d)) == 1: faults.append('empty, every byte is %02X' % d[0])
        elif d: faults += ['address line %s has no effect' % x for x in stuck(d)] + data_lines(d)
        bad += len(faults); print('%-5s %s' % (name, '; '.join(faults) or 'ok'))
    if len(e) != len(o) or not e: return 1
    if half: print('NOTE  32 KB files: right for a 27C256. A 27C512 holds 64 KB, so then half of each chip is missing')
    j = bytes(b for p in zip(e, o) for b in p); s = start(j)
    if s is not None: print('start ok, jumps to %05X' % s)
    else:
        bad += 1; w = start(bytes(b for p in zip(o, e) for b in p))
        print('start WRONG: ' + ('the two chips are swapped' if w is not None else 'no far jump at FFFF0'))
    for m in re.finditer(rb'[ -~]{0,16}[Vv]er ?\d\.\d\d[ -~]{0,16}', j): print('text  %s' % m[0].decode().strip())
    if len(a) > 2 and not bad: open(a[2], 'wb').write(j); print('written', a[2])
    elif len(a) > 2: print('not written')
    return bad > 0


if __name__ == '__main__':
    if len(sys.argv) < 3: sys.exit(__doc__)
    sys.exit(main(sys.argv[1:]))
