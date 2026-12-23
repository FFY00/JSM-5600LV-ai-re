#!/usr/bin/env python3
"""Check a copy of U29 or U65 (XC17S40 with the contents of an XCS40).

  python3 check_copy.py copy1 [copy2 ...]     check each, and compare them
  python3 check_copy.py copy1 -o u29.bin      also write the 41,164 useful bytes, first bit = highest bit
  python3 check_copy.py trace.csv --csv CLK DATA     a logic analyser recording: names or numbers (from 0) of the columns

A copy can be a binary file from a programmer, the text that xc17_reader.ino prints, or a CSV recording.
Bit order and inversion are found by themselves.

The format is in Xilinx DS060, tables 16 and 17: 1076 frames of 306 bits, each with 4 check bits at its end.
How the check bits are calculated is not in the data sheet. It was worked out by Project Combine
(prjcombine, public/xilinx-bitstream, licence 0BSD) and is written again here.
So a single wrong bit is always found. It is in the first frame that is named, or one or two frames before it.
"""
import argparse, csv, re, sys

SIZES = {'XCS40': (1076, 301), 'XCS40XL': (1077, 302)}      # frames, bits per frame without start and check bits


def from_csv(path, clk, data):
    """DATA at every rising edge of CLK."""
    rows = csv.reader(l for l in open(path, newline='') if l.strip() and l[0] != ';')      # sigrok writes remarks with ;
    head = next(rows)
    col = lambda c: int(c) if c.isdigit() else [h.strip() for h in head].index(c)
    c, d = col(clk), col(data)
    level = lambda s: float(s) > 0.5
    bits, old = [], None
    prev = None                                             # DATA just before the edge: it changes after the edge
    for r in rows:
        if len(r) <= max(c, d): continue
        k, v = level(r[c]), level(r[d])
        if old is False and k: bits.append('1' if (prev if prev is not None else v) else '0')
        old, prev = k, v
    return ''.join(bits)


def load(path, cols):
    if cols: return from_csv(path, *cols)
    raw = open(path, 'rb').read()
    text = raw.decode('latin-1')
    if 'BEGIN' in text and 'END' in text:
        body, end = text.split('BEGIN', 1)[1].split('END', 1)
        raw = bytes.fromhex(re.sub(r'\s', '', body))
        want = int(end.split()[0], 16) & 0xffff
        if sum(raw) & 0xffff != want: print('  WARNING: the sum of the text does not fit. Characters were lost on the way.')
    return ''.join('{:08b}'.format(b) for b in raw)


def views(bits):
    flip = str.maketrans('01', '10')
    rev = ''.join(bits[i:i + 8][::-1] for i in range(0, len(bits), 8))
    yield 'first bit = highest bit', bits
    yield 'first bit = lowest bit', rev
    yield 'inverted', bits.translate(flip)
    yield 'inverted, first bit = lowest bit', rev.translate(flip)


def step(crc, b):
    top = (crc >> 15 ^ b) & 1
    return (crc << 1 & 0xffff) ^ (0x8005 if top else 0)


def check(bits):
    """(what it is, list of bad frames, list of remarks, useful bits) or None if there is no header."""
    for m in re.finditer('(?=1{8}0010([01]{24})1111)', bits[:4000]):
        start, length = m.start(), int(m.group(1), 2)
        for name, (frames, n) in SIZES.items():
            if abs(length - (40 + frames * (n + 5) + 8)) <= 64: break       # tools count the filling a little differently
        else: continue
        b = bits[start:]
        total = 40 + frames * (n + 5) + 8
        size = (total + 8 + 7) // 8 * 8
        if len(b) < total: return name, None, ['only %d of %d bits are there' % (len(b), total)], b
        pos, crc, bad, notes = 40, 0, [], []
        with_crc = b[pos + 2] == '0'
        for f in range(frames):
            fr = b[pos:pos + n + 5]; pos += n + 5
            if with_crc:
                feed = ('1' + fr[1] * 2 + fr[3:]) if f == 0 else fr
                for c in feed: crc = step(crc, c == '0')           # the bits go in inverted
                ok = fr[0] == '0' and crc & 15 == 0
                if f == frames - 1: ok = ok and crc & 0x7ff == 0
                if not ok: bad.append(f)
            elif fr[0] != '0' or fr[-4:] != '0110': bad.append(f)
        notes.append('check bits: ' + ('calculated for each frame' if with_crc else 'fixed pattern 0110. They find lost bits, but not every wrong one'))
        if b[pos:pos + 8] != '01111111': notes.append('the end mark is wrong')
        if start: notes.append('%d bits before the start' % start)
        return name, bad, notes, b[:size].ljust(size, '1')
    return None


def main():
    a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    a.add_argument('copy', nargs='+'); a.add_argument('-o', '--out'); a.add_argument('--csv', nargs=2, metavar=('CLK', 'DATA'))
    a = a.parse_args()
    good, seen = True, []
    for path in a.copy:
        print(path)
        bits = load(path, a.csv)
        print('  %d bits' % len(bits))
        if not bits or len(set(bits)) == 1:
            print('  BAD: all bits are the same. The chip was not enabled, or not connected.'); good = False; continue
        for name, v in views(bits):
            r = check(v)
            if r: break
        else:
            print('  BAD: no start mark of an XCS40 found.'); good = False; continue
        kind, bad, notes, useful = r
        print('  contents for: %s, %s' % (kind, name))
        for n in notes: print('  ' + n)
        if bad is None or bad or 'the end mark is wrong' in notes:
            good = False
            if bad: print('  BAD: %d frames with errors, the first is frame %d' % (len(bad), bad[0]))
            else: print('  BAD')
        else: print('  GOOD: all %d frames are right' % SIZES[kind][0])
        seen.append((path, useful))
    for path, u in seen[1:]:
        n = sum(x != y for x, y in zip(seen[0][1], u)) + abs(len(seen[0][1]) - len(u))
        print('%s and %s: %s' % (seen[0][0], path, 'identical' if not n else '%d bits differ' % n)); good = good and not n
    if a.out and seen:
        u = seen[0][1]
        open(a.out, 'wb').write(bytes(int(u[i:i + 8], 2) for i in range(0, len(u) - 7, 8))); print('written:', a.out)
    return 0 if good else 1


if __name__ == '__main__': sys.exit(main())
