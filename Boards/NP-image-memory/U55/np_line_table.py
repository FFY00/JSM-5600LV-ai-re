#!/usr/bin/env python3
"""Decode NP board EPROMs U55 (high byte) and U81 (low byte).

  np_line_table.py check         rebuild both chips from the rules below and compare
  np_line_table.py csv OUT.csv   every programmed line as a table
  np_line_table.py plot OUTDIR   table, byte and simulated-fault plots (needs numpy, matplotlib)
"""
import sys, os, csv
HERE = os.path.dirname(os.path.abspath(__file__))
FW = os.path.join(HERE, '..', '..', '..', 'Firmware', 'terminus', 'NP', 'FIS-B-NP-%s-V1.00-PS00023.bin')

# mode (A14-A12): (first image line, image lines, step, scan lines per image row, width)
MODES = {0: (8, 480, 5, 1, 640), 1: (20, 960, 10, 1, 1280), 3: (40, 1920, 20, 1, 2560),
         4: (20, 960, 5, 2, 640), 7: (4, 240, 5, 1, 640)}
UNIT = 128      # bytes of image memory per table step


def load():
    return [open(FW % u, 'rb').read() for u in ('U55', 'U81')]


def words():
    hi, lo = load()
    return [h << 8 | l for h, l in zip(hi, lo)]


def model():
    w = [0xFFFF] * 0x8000
    for m, (first, n, step, rep, _) in MODES.items():
        for i in range(n):
            w[m << 12 | first + i] = i // rep * step
    for a in range(0x7F80, 0x8000):   # leftovers, see README
        w[a] = 0
    w[0x7FC8], w[0x7FCA] = 0x4D, 0x01
    return w


def check():
    w, m = words(), model()
    bad = [a for a in range(0x8000) if w[a] != m[a]]
    print('words that differ from the rules:', len(bad), [hex(a) for a in bad[:10]])
    for k, (first, n, step, rep, width) in MODES.items():
        s = w[k << 12 | first:(k << 12 | first) + n]
        assert step * UNIT == width
        print(f'mode {k}: lines {first}-{first+n-1}, values {s[0]}-{s[-1]}, '
              f'{width} bytes per row, memory chips {s[0]>>12}-{s[-1]>>12}, '
              f'{(s[-1]+step)*UNIT} bytes')
    return bool(bad)


def write_csv(out):
    w = words()
    with open(out, 'w', newline='') as f:
        c = csv.writer(f, lineterminator='\n')
        c.writerow('rom_address mode scan_line u55 u81 value image_row byte_address memory_chip'.split())
        for m, (first, n, step, rep, _) in MODES.items():
            for i in range(n):
                a = m << 12 | first + i
                v = w[a]
                c.writerow([f'{a:04X}', m, first + i, f'{v>>8:02X}', f'{v&255:02X}', v,
                            v // step, v * UNIT, v >> 12])


def plot(outdir):
    import numpy as np
    import matplotlib
    matplotlib.use('Agg')
    import matplotlib.pyplot as plt
    plt.rcParams.update({'font.size': 9, 'text.color': '#222', 'axes.edgecolor': '#999',
                         'axes.labelcolor': '#444', 'xtick.color': '#555', 'ytick.color': '#555'})
    w = np.array(words())
    names = {7: '240 rows', 0: '480 rows', 4: '480 rows, two lines each', 1: '960 rows', 3: '1920 rows'}
    fig, ax = plt.subplots(1, 5, figsize=(14, 3.8), sharey=True, layout='constrained')
    for a, m in zip(ax, (7, 0, 4, 1, 3)):
        first, n, step, rep, width = MODES[m]
        x = np.arange(first, first + n)
        a.plot(x, w[m * 4096 + x], color='#2a78d6', lw=2)
        a.set_title(f'Mode {m}: {names[m]}', loc='left', fontsize=9.5)
        a.set_xlim(0, 2000)
        a.set_ylim(0, 40960)
        a.set_yticks(range(0, 40961, 4096))
        a.grid(axis='y', color='#e4e4e4', lw=.7)
        a.spines[['top', 'right']].set_visible(False)
        a.set_xlabel('scan line (A0-A11)')
        end = w[m * 4096 + x[-1]]
        a.annotate(f'line {x[-1]}\nvalue {end}', (x[-1], end), textcoords='offset points',
                   xytext=(-34, 4) if m == 3 else (6, 8), ha='right' if m == 3 else 'left',
                   va='top' if m == 3 else 'bottom', fontsize=8.5)
    ax[0].set_ylabel('table value (one gridline = one memory chip)')
    fig.suptitle('U55 and U81: where each scan line starts in image memory', x=.01, ha='left', weight='bold')
    fig.savefig(os.path.join(outdir, 'table.png'), dpi=130)

    # The bytes of each chip on their own, start of mode 1
    for u, data, sub in (('U55', load()[0], 'high byte: a slow staircase'),
                         ('U81', load()[1], 'low byte: a sawtooth')):
        fig, a = plt.subplots(figsize=(8, 2.8), layout='constrained')
        x = np.arange(0, 301)
        a.step(x, list(data[4096:4096 + 301]), where='mid', color='#2a78d6', lw=1.5)
        a.set_title(f'{u}, mode 1 (ROM 1000-112C), {sub}', loc='left', weight='bold')
        a.set_xlabel('scan line')
        a.set_ylabel('byte')
        a.set_xlim(0, 300)
        a.set_ylim(0, 260)
        a.set_yticks(range(0, 257, 64))
        a.grid(axis='y', color='#e4e4e4', lw=.7)
        a.spines[['top', 'right']].set_visible(False)
        a.annotate('lines 0-19 blank (FF)', (19, 255), xytext=(6, -4), textcoords='offset points',
                   va='top', fontsize=8.5, bbox=dict(fc='white', ec='none', pad=1))
        fig.savefig(os.path.join(outdir, f'{u.lower()}-bytes.png'), dpi=120)

    # Simulated faults: write a test picture through a damaged mode 1 table, show memory row by row
    first, n, step, rep, width = MODES[1]
    yy, xx = np.mgrid[0:n, 0:width]
    pic = 70 + 90 * yy / n + 25 * ((xx // 160 + yy // 120) % 2)
    pic[(xx - 640) ** 2 + (yy - 480) ** 2 < 300 ** 2] = 225
    pic[abs(xx * .75 - yy) < 6] = 20
    good = w[4096:8192]
    lines = np.arange(4096)
    cases = [('Healthy', good),
             ('U55 reads all FF: nothing stored', good | 0xFF00),
             ('U81 reads all FF', good | 0x00FF),
             ('U55 data bit 0 stuck low', good & ~0x0100),
             ('U81 data bit 7 stuck low', good & ~0x0080),
             ('Address A5 stuck low on both', good[lines & ~32])]
    fig, ax = plt.subplots(2, 3, figsize=(11, 6.2), layout='constrained')
    for a, (t, tab) in zip(ax.flat, cases):
        mem = np.zeros(65536 * UNIT + width, 'u1')
        for i in range(n):
            s = int(tab[first + i])
            if s >> 12 < 10:
                mem[s * UNIT:s * UNIT + width] = pic[i]
        a.imshow(mem[:n * width].reshape(n, width), cmap='gray', vmin=0, vmax=255)
        a.set_title(t, loc='left', fontsize=9.5)
        a.axis('off')
    fig.suptitle('SIMULATED faults, 1280 x 960 scan, memory cleared to black first', x=.01, ha='left', weight='bold')
    fig.savefig(os.path.join(outdir, 'simulated-faults.png'), dpi=110)


if __name__ == '__main__':
    a = sys.argv[1:]
    if a == ['check']:
        sys.exit(check())
    elif len(a) == 2 and a[0] == 'csv':
        write_csv(a[1])
    elif len(a) == 2 and a[0] == 'plot':
        plot(a[1])
    else:
        sys.exit(__doc__)
