#!/usr/bin/env python3
"""Makes the file to program into a NEW, blank H8/338 from an EVAC dump, or checks a read of such a chip. It programs nothing.

  make_image.py DUMP.bin IMAGE.bin        0000-BFFF from the dump, FF from C000 to 1FFFF
  make_image.py --check DUMP.bin READ.bin compares 0000-BFFF of a read with the dump

The chip has 48 KB. The dump holds random filler above that, and the H8/338 manual says that C000-1FFFF must stay FF.
"""
import sys
ROM, SIZE = 0xC000, 0x20000
a = sys.argv[1:]; check = a[:1] == ['--check']; a = a[check:]
if len(a) != 2: sys.exit(__doc__)
d = open(a[0], 'rb').read()
if len(d) < ROM: sys.exit('The dump is shorter than 48 KB.')
if all(d[i:i + 0x400] == d[i + 0x400:i + 0x800] for i in range(0, ROM, 0x800)):
    sys.exit('Refused: every second 1 KB block is a copy of the one before (A10 stuck). This dump is not complete.')
if check:
    r = open(a[1], 'rb').read()
    if len(r) < ROM: sys.exit('The read is shorter than 48 KB.')
    n = [i for i in range(ROM) if d[i] != r[i]]
    sys.exit('BAD: %d bytes differ, the first at %04X' % (len(n), n[0]) if n else print('OK: all 48 KB are equal'))
try: f = open(a[1], 'xb')
except FileExistsError: sys.exit('Refused: %s exists already.' % a[1])
with f: f.write(d[:ROM] + b'\xff' * (SIZE - ROM))
print('Written: %d bytes kept, %d set to FF, sum of all bytes %06X' % (ROM, SIZE - ROM, sum(d[:ROM]) + 255 * (SIZE - ROM)))
