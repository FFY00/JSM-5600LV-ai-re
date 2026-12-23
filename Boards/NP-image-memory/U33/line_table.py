#!/usr/bin/env python3
"""Decode U33 (high byte) and U34 (low byte) of Filipe's NP board PP02183-1.

  line_table.py check [U33.bin U34.bin]   rebuild both chips from the rule below and compare
  line_table.py csv OUT.csv               every table entry that is not unused
  line_table.py plot OUTDIR               table and simulated-fault plots (needs numpy, matplotlib)

Without file names, the dumps are looked for in Output/Firmware/FFY00/NP, then in the original folder.
"""
import csv, glob, os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, '..', '..', '..')
UNIT = 128                      # bytes of image memory per table step
MEMORY = 8 << 20                # bytes in U37

# mode (A14-A12): (scan line of image row 0, image rows, table step, scan lines per row, row width)
MODES = {0: (4, 480, 5, 1, 640), 1: (8, 960, 10, 1, 1280), 3: (16, 1920, 20, 1, 2560),
         4: (8, 480, 5, 2, 640), 7: (2, 240, 5, 1, 640)}


def find(chip):
    for d in (os.path.join(OUT, 'Firmware', 'FFY00', 'NP'), os.path.join(OUT, '..', 'Firmware (FFY00)')):
        hit = sorted(glob.glob(os.path.join(glob.escape(d), f'*NP-{chip}-*.bin')))
        if hit:
            return hit[0]
    sys.exit(f'no dump of {chip} found')


def words(files=()):
    hi, lo = [open(f, 'rb').read() for f in (files or (find('U33'), find('U34')))]
    if len(hi) != 0x8000 or len(lo) != 0x8000:
        sys.exit('each file must be 32768 bytes')
    return [h << 8 | l for h, l in zip(hi, lo)]


def model():
    """The rule. The table runs on for twice the image height, and keeps only 16 bits."""
    w = [0xFFFF] * 0x8000
    for m, (first, rows, step, rep, _) in MODES.items():
        for line in range(first + 2 * rows * rep):
            w[m << 12 | line] = max(0, line - first) // rep * step & 0xFFFF
    return w


def check(files):
    w, m = words(files), model()
    bad = [a for a in range(0x8000) if w[a] != m[a]]
    print('words that differ from the rule:', len(bad))
    for a in bad[:20]:
        print(f'  {a:04X} mode {a >> 12} line {a & 4095}: read {w[a]:04X}, expected {m[a]:04X}')
    for k, (first, rows, step, rep, width) in MODES.items():
        assert step * UNIT == width
        last = first + rows * rep - 1
        print(f'mode {k}: image lines {first}-{last}, values 0-{w[k << 12 | last]}, '
              f'{width} bytes per row, {rows * width} bytes')
    return bool(bad)


def write_csv(out):
    w = words()
    with open(out, 'w', newline='') as f:
        c = csv.writer(f, lineterminator='\n')
        c.writerow('rom_address mode scan_line u33 u34 value byte_address image_row part'.split())
        for m, (first, rows, step, rep, _) in MODES.items():
            for line in range(first + 2 * rows * rep):
                a = m << 12 | line
                row = (line - first) // rep
                part = 'before' if line < first else 'image' if row < rows else 'after'
                c.writerow([f'{a:04X}', m, line, f'{w[a] >> 8:02X}', f'{w[a] & 255:02X}', w[a],
                            w[a] * UNIT, row if part == 'image' else '', part])


def plot(outdir):
    import numpy as np
    import matplotlib
    matplotlib.use('Agg')
    import matplotlib.pyplot as plt
    plt.rcParams.update({'font.size': 9, 'text.color': '#222', 'axes.edgecolor': '#999',
                         'axes.labelcolor': '#444', 'xtick.color': '#555', 'ytick.color': '#555'})
    w = np.array(words())
    fig, ax = plt.subplots(1, 5, figsize=(14, 3.9), sharey=True, layout='constrained')
    for a, m in zip(ax, (7, 0, 4, 1, 3)):
        first, rows, step, rep, width = MODES[m]
        end = first + rows * rep
        x = np.arange(0, end)
        y = np.arange(end, first + 2 * rows * rep)
        a.plot(x, w[m * 4096 + x], color='#2a78d6', lw=2.4, label='image')
        v = w[m * 4096 + y].astype(float)
        v[1:][np.diff(v) < 0] = np.nan
        a.plot(y, v, color='#d9822b', lw=1.4, ls='--', label='lines after the image')
        a.set_title(f'Mode {m}: {width} x {rows}' + (', 2 lines' if rep == 2 else ''),
                    loc='left', fontsize=9)
        a.set_xlim(0, 4096)
        a.set_ylim(0, 65536)
        a.set_xticks(range(0, 4097, 1024))
        a.set_yticks(range(0, 65537, 8192))
        a.grid(axis='y', color='#e4e4e4', lw=.7)
        a.spines[['top', 'right']].set_visible(False)
        a.set_xlabel('scan line (A0-A11)')
    ax[0].set_ylabel('table value (8192 = 1 MB)')
    ax[0].legend(loc='upper left', frameon=False, fontsize=8.5)
    fig.suptitle('U33 and U34: where each scan line starts in the 8 MB image memory', x=.01, ha='left', weight='bold')
    fig.savefig(os.path.join(outdir, 'table.png'), dpi=120)

    first, rows, step, rep, width = MODES[1]
    yy, xx = np.mgrid[0:rows, 0:width]
    pic = 70 + 90 * yy / rows + 25 * ((xx // 160 + yy // 120) % 2)
    pic[(xx - 640) ** 2 + (yy - 480) ** 2 < 300 ** 2] = 225
    pic[abs(xx * .75 - yy) < 6] = 20
    good = w[4096:8192]
    lines = np.arange(4096)
    cases = [('Healthy', good),
             ('U33 reads all FF: nothing in the image', good | 0xFF00),
             ('U34 reads all FF', good | 0x00FF),
             ('U33 data bit 0 (S8) stuck low', good & ~0x0100),
             ('U34 data bit 7 (S7) stuck low', good & ~0x0080),
             ('Address A5 stuck low on both', good[lines & ~32])]
    fig, ax = plt.subplots(2, 3, figsize=(11, 6.2), layout='constrained')
    for a, (t, tab) in zip(ax.flat, cases):
        mem = np.zeros(MEMORY, 'u1')
        for i in range(first + rows):
            s = int(tab[i]) * UNIT
            mem[(s + np.arange(width)) % MEMORY] = pic[max(0, i - first)]
        a.imshow(mem[:rows * width].reshape(rows, width), cmap='gray', vmin=0, vmax=255)
        a.set_title(t, loc='left', fontsize=9.5)
        a.axis('off')
    fig.suptitle('SIMULATED faults, 1280 x 960 scan, memory cleared to black first', x=.01, ha='left', weight='bold')
    fig.savefig(os.path.join(outdir, 'simulated-faults.png'), dpi=100)


if __name__ == '__main__':
    a = sys.argv[1:]
    if a[:1] == ['check'] and len(a) in (1, 3):
        sys.exit(check(a[1:]))
    elif len(a) == 2 and a[0] == 'csv':
        write_csv(a[1])
    elif len(a) == 2 and a[0] == 'plot':
        plot(a[1])
    else:
        sys.exit(__doc__)
