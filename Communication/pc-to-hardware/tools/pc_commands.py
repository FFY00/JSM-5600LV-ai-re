#!/usr/bin/env python3
"""Record the SCSI commands that JEOL's SEM32.DLL (5.26) builds. No microscope and no Windows needed.

  pc_commands.py SEM32.DLL INI-FOLDER start          the whole start-up (sem_InitSystem)
  pc_commands.py SEM32.DLL INI-FOLDER all            every exported function, called with several values
  pc_commands.py SEM32.DLL INI-FOLDER NAME [NUMBER]  one function, for example sem_SetHT 1

Meanings come from meanings.txt, arguments of the functions from signatures.txt.
"""
import os, struct, sys, itertools
from concurrent.futures import ProcessPoolExecutor
sys.dont_write_bytecode = True
from sem32emu import Sem32, FakeFis
HERE = os.path.dirname(os.path.abspath(__file__))
DEST = {0: 'FIS', 1: 'EVAC', 2: 'HT', 3: 'EOS', 4: 'AUTO', 5: 'LV', 6: 'PRD', 7: 'LBG', 8: 'OPTION', 0xF0: 'F0', 0xFF: 'FF'}
MEAN = {}
for l in open(HERE + '/meanings.txt'):
    if l.strip() and l[0] != '#': k, v = l.rstrip('\n').split('\t'); MEAN[k] = v
VALUES = [0, 1, 2, 3, 5, 16, 0x80, 0x123, -1]


def meaning(kind, b):
    h = bytes(b).hex().upper()
    return next((MEAN[kind + ' ' + h[:n]] for n in (6, 4, 2, 0) if kind + ' ' + h[:n] in MEAN), '')


def show(rec):
    """(short text, meaning) of one recorded command."""
    if rec[0] == 'ASPI': return 'ASPI host inquiry', ''
    _, c, data, n, st = rec
    if c[0] == 0xFA: return '%s[%d] %s' % (DEST.get(data[0], '%02X' % data[0]), data[1], data[4:].hex(' ').upper()), meaning('B', data[4:])
    t = c.hex(' ').upper()
    if data: t += ' < ' + data[:16].hex(' ').upper() + (' ... (%d bytes)' % len(data) if len(data) > 16 else '')
    elif n: t += ' > %d bytes' % n
    return t, meaning('S', bytes([c[0]]) + (data[:2] if c[0] in (0xC3, 0xC1) else c[1:3]))


def short(rec):
    if rec[0] != 'ASPI' and rec[1][0] != 0xFA:
        c, d = rec[1], rec[2]; k = {0xC3: 1, 0xE0: 3}.get(c[0], 5 if c[0] == 0xC2 else 2)
        return c[:k].hex(' ').upper() + (' < ' + d[:12].hex(' ').upper() + (' ...' if len(d) > 12 else '') if d else '')
    return show(rec)[0]


def vectors(sig):
    k = 0 if sig == '.' else len(sig)
    if k == 0: return [()]
    if k == 1: return [(v,) for v in VALUES]
    if k == 2: return list(itertools.product((0, 1, 2, 0x123), (0, 1, 0x80, 0x123)))
    return [(v,) * k for v in VALUES] + [tuple(range(1, k + 1))]


def every(job):
    dll, ini, names = job
    log, dev = [], FakeFis(); d = Sem32(dll, ini, dev, log); d.call('sem_InitSystem')
    img = bytes(d.mu.mem_read(d.base, d.pe.OPTIONAL_HEADER.SizeOfImage)); files = {k: dict(v) for k, v in d.ini.items()}; heap = d.heap; out = []
    for n, sig in names:
        for v in vectors(sig) if sig != '-' else []:
            d.mu.mem_write(d.base, img); d.ini = {k: dict(x) for k, x in files.items()}; d.heap = heap; del log[:]; args = []
            for t, x in zip(sig, v):
                if t == 'p': args.append(d.alloc(0x2000, struct.pack('<16h', *range(1, 17))))
                elif t == 'f': args.append(struct.unpack('<I', struct.pack('<f', x))[0])
                elif t == 'd': args += struct.unpack('<II', struct.pack('<d', x))
                else: args.append(x)
            try: d.call(n, *args, limit=30_000_000); bad = ''
            except Exception as e: bad = ' (stopped: %s)' % type(e).__name__
            out.append((n, sig, v, ' ; '.join(short(l) for l in log[:24]) + (' ; ... %d commands' % len(log) if len(log) > 24 else '') + bad))
    return out


if __name__ == '__main__':
    dll, ini, what = sys.argv[1:4]
    if what == 'all':
        S = [l.split() for l in open(HERE + '/signatures.txt') if l[0] != '#']
        with ProcessPoolExecutor(6) as ex: R = [x for r in ex.map(every, [(dll, ini, S[i::24]) for i in range(24)]) for x in r]
        R.sort(key=lambda x: x[0].lower()); quiet = []
        for n, g in itertools.groupby(R, key=lambda x: x[0]):
            g = list(g); seen = set()
            if not any(x[3] for x in g): quiet.append(n); continue
            print(n, '' if g[0][1] == '.' else '(%s)' % ', '.join({'i': 'int', 'p': 'pointer', 'f': 'float', 'd': 'double'}[t] for t in g[0][1]))
            for _, _, v, t in g:
                if t not in seen: seen.add(t); print('    %-12s %s' % (','.join(map(str, v)), t or 'nothing'))
        print('\nNo SCSI command with any of the tried values:\n' + ' '.join(quiet))
        print('\nNot called, they open windows or start programs:\n' + ' '.join(n for n, s in S if s == '-'))
    else:
        log = []; d = Sem32(dll, ini, FakeFis(), log); r = d.call('sem_InitSystem')
        if what != 'start': del log[:]; r = d.call(what, *[int(x, 0) for x in sys.argv[4:]])
        for i, l in enumerate(log): print('%3d  %-58s %s' % (i + 1, *show(l)))
        print('returned', r, '| message boxes:', d.boxes or 'none')
