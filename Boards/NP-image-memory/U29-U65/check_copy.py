#!/usr/bin/env python3
"""Check a copy of U29 or U65 (XC17S40 with the contents of an XCS40).

  python3 check_copy.py copy1 [copy2 ...]     check each, and compare them
  python3 check_copy.py copy1 -o u29.bin      also write the 41,164 useful bytes, first bit = highest bit
  python3 check_copy.py start.bin --raw 0 1          a recording from sigrok-cli -O binary: channel numbers of clock and data
  python3 check_copy.py start.csv --csv CLK DATA     a recording as CSV: names or numbers (from 0) of the columns

A copy can be a binary file from a programmer, the text that xc17_reader.ino prints, or a recording.
Bit order and inversion are found by themselves.

The format is in Xilinx DS060, tables 16 and 17: 1076 frames of 306 bits, each with 4 check bits at its end.
How the check bits are calculated is not in the data sheet. It was worked out by Project Combine
(prjcombine, public/xilinx-bitstream, licence 0BSD) and is written again here.
So a single wrong bit is always found, and nearly always its exact place. The file written with -o is not corrected.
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


def from_raw(path, clk, data, least):
    """The same from raw samples, one byte each. A clock level shorter than 'least' samples is taken for noise."""
    letter = bytes(99 if s >> clk & 1 else 97 + (s >> data & 1) for s in range(256))      # c = clock high, a and b = low with data 0 and 1
    s = open(path, 'rb').read().translate(letter)
    if least > 1:
        k = least - 1
        s = re.sub(rb'(?<=[ab])c{1,%d}([ab])' % k, lambda m: m.group(1) * len(m.group()), s)
        s = re.sub(rb'(?<=c)[ab]{1,%d}(?=c)' % k, lambda m: b'c' * len(m.group()), s)
    return b''.join(re.findall(rb'([ab])c', s)).translate(bytes.maketrans(b'ab', b'01')).decode()


def load(path, a):
    if a.csv: return from_csv(path, *a.csv)
    if a.raw: return from_raw(path, *a.raw, a.least)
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


def run(b, crc, f, frames, size):
    """The check value after frame f, and whether the frame is right."""
    fr = b[40 + f * size:40 + (f + 1) * size]
    for c in ('1' + fr[1] * 2 + fr[3:]) if f == 0 else fr: crc = step(crc, c == '0')           # the bits go in inverted
    return crc, fr[0] == '0' and not crc & (0x7ff if f == frames - 1 else 15)


def find_bit(b, crcs, f, frames, size):
    """Positions where changing one bit makes frame f and those after it right. The check value carries on
    from frame to frame, so one wrong bit spoils nearly everything behind it."""
    first, found = max(0, f - 3), []
    for pos in range(40 + first * size, 40 + (f + 1) * size):
        if pos == 42: continue                                                                # this one switches the check bits on
        x = b[:pos] + '10'[int(b[pos])] + b[pos + 1:40 + (f + 11) * size]
        g = (pos - 40) // size; crc = crcs[g]
        while g < min(frames, f + 10):
            crc, ok = run(x, crc, g, frames, size)
            if not ok: break
            g += 1
        else: found.append(pos)
    return found


def check(bits):
    """(what it is, good or not, list of remarks, useful bits) or None if there is no header."""
    for m in re.finditer('(?=1{8}0010([01]{24})1111)', bits[:100000]):
        start, length = m.start(), int(m.group(1), 2)
        for name, (frames, n) in SIZES.items():
            if abs(length - (40 + frames * (n + 5) + 8)) <= 64: break       # tools count the filling a little differently
        else: continue
        b, size = bits[start:], n + 5
        total = 40 + frames * size + 8
        if len(b) < total: return name, False, ['only %d of %d bits are there' % (len(b), total)], b
        useful = b[:(total + 15) // 8 * 8]
        good, notes = True, []
        if start: notes.append('%d bits before the start' % start)
        if b[42] == '0':
            notes.append('check bits: calculated for each frame')
            crcs, f = [0], 0
            while f < frames:
                crc, ok = run(b, crcs[f], f, frames, size)
                if ok: crcs.append(crc); f += 1; continue
                good = False
                at = find_bit(b, crcs, f, frames, size)
                if len(at) != 1 or len(notes) > 40:
                    notes.append('frame %d: %s. The rest was not checked' % (f, 'more than one place could be the wrong bit' if at else
                                 'no single wrong bit explains it. Either bits are missing or added here, or several are wrong'))
                    break
                k = at[0]
                notes.append('frame %d: ONE WRONG BIT, number %d from the start mark, byte %05X. It was read as %s' % ((k - 40) // size, k, k // 8, b[k]))
                b = b[:k] + '10'[int(b[k])] + b[k + 1:]
                f = (k - 40) // size; del crcs[f + 1:]
        else:
            notes.append('check bits: fixed pattern 0110. They find lost bits, but not every wrong one. Make a third copy under other conditions')
            bad = [f for f in range(frames) if b[40 + f * size] != '0' or b[36 + (f + 1) * size:40 + (f + 1) * size] != '0110']
            if bad: good = False; notes.append('%d frames without their marks, the first is frame %d' % (len(bad), bad[0]))
        if b[total - 8:total] != '01111111': good = False; notes.append('the end mark is wrong')
        return name, good, notes, useful
    return None


def main():
    a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    a.add_argument('copy', nargs='+'); a.add_argument('-o', '--out'); a.add_argument('--csv', nargs=2, metavar=('CLK', 'DATA'))
    a.add_argument('--raw', nargs=2, type=int, metavar=('CLK', 'DATA')); a.add_argument('--least', type=int, default=1, metavar='SAMPLES')
    a = a.parse_args()
    good, seen = True, []
    for path in a.copy:
        print(path)
        bits = load(path, a)
        print('  %d bits' % len(bits))
        if not bits or len(set(bits)) == 1:
            print('  BAD: all bits are the same. The chip was not enabled, or not connected.'); good = False; continue
        for name, v in views(bits):
            r = check(v)
            if r: break
        else:
            print('  BAD: no start mark of an XCS40 found.'); good = False; continue
        kind, ok, notes, useful = r
        print('  contents for: %s, %s' % (kind, name))
        for n in notes: print('  ' + n)
        if ok: print('  GOOD: all %d frames are right' % SIZES[kind][0])
        else: good = False; print('  BAD')
        seen.append((path, useful))
    for path, u in seen[1:]:
        n = sum(x != y for x, y in zip(seen[0][1], u)) + abs(len(seen[0][1]) - len(u))
        print('%s and %s: %s' % (seen[0][0], path, 'identical' if not n else '%d bits differ' % n)); good = good and not n
    if a.out and seen:
        u = seen[0][1]
        open(a.out, 'wb').write(bytes(int(u[i:i + 8], 2) for i in range(0, len(u) - 7, 8))); print('written:', a.out)
    return 0 if good else 1


if __name__ == '__main__': sys.exit(main())
