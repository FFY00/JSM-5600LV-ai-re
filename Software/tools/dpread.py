#!/usr/bin/env python3
"""dpread.py REPORT.dp1 ... : shows what is in a report of JEOL's DTP.exe and writes its pictures as REPORT-1.bmp and so on.
Format: Software/5.26/8-file-formats.md. The number in the file ending (1 to 5) decides the layout."""
import struct, sys

PRINT = 'subject name logo date mag kV signal WD spot pressure bar file text'.split()
TEXT, INFO, VALUES, LOGO = 0x1200, 0x13A, 0xE4, 0x104
def s(b): return b.split(b'\0')[0].decode('cp1252', 'replace')
def text(b):
    return {'subject': s(b[0:0x102]), 'date': s(b[0x102:0x144]), 'name': s(b[0x144:0x186]), 'text': s(b[0x186:0x1188]), 'fonts': [s(b[a + 28:a + 60]) for a in (0x1188, 0x11C4)]}
def info(b):
    y, mo, d, h, mi, w, hh, col = struct.unpack('<8i', b[0x11A:0x13A])
    return {'used': struct.unpack('<i', b[:4])[0] != 0, 'file': s(b[0x0C:0x110]), 'bytes': int(struct.unpack('<d', b[0x112:0x11A])[0]), 'saved': '%04d-%02d-%02d %02d:%02d' % (y, mo, d, h, mi), 'pixels': (w, hh), 'colours': col}
def values(b):
    return dict(zip(('mag', 'kV', 'signal', 'WD', 'spot', 'pressure', '20 mm are'), (s(b[i:i + 32]) for i in range(0, 0xE0, 32))), unit={1: 'mm', 2: 'um', 3: 'nm'}.get(struct.unpack('<i', b[0xE0:0xE4])[0]))
def read(name, data):
    kind = int(name[-1]); p = 0; out = []
    def take(n):
        nonlocal p
        p += n; return data[p - n:p]
    if kind in (1, 2, 3):
        n = 2 if kind == 2 else 1
        on = struct.unpack('<13i', take(0x50)[:52]); out.append(('not printed', [k for k, v in zip(PRINT, on) if not v]))
        out += [('text %d' % (i + 1), text(take(TEXT))) for i in range(n)]
        infos = [info(take(INFO)) for i in range(n)]
        old = kind == 3 and data[0x148E:0x1490] == b'BM'          # files of an older version have no values
        vals = [] if old else [values(take(VALUES)) for i in range(n)]
        logo = s(take(LOGO))
        for i in range(n): out += [('picture %d' % (i + 1), infos[i])] + [('values %d' % (i + 1), v) for v in vals[i:i + 1]]
        out.append(('logo', logo))
    else:
        infos = [info(take(INFO)) for i in range(4 if kind == 5 else 1)]
        out += [('picture %d' % (i + 1), x) for i, x in enumerate(infos)]
    pics = []
    for i, x in enumerate(infos):
        if x['used'] and data[p:p + 2] == b'BM': pics.append((i + 1, take(struct.unpack('<I', data[p + 2:p + 6])[0])))
    return out, pics, len(data) - p
if __name__ == '__main__':
    if len(sys.argv) < 2: sys.exit(__doc__)
    for f in sys.argv[1:]:
        out, pics, rest = read(f, open(f, 'rb').read()); print(f)
        for k, v in out: print('  %-14s' % k, v)
        for n, b in pics:
            o = '%s-%d.bmp' % (f[:-4], n); open(o, 'wb').write(b); print('  wrote', o)
        if rest: print('  %d bytes left over' % rest)
