#!/usr/bin/env python3
"""NP board line address table: EPROMs U63 (high byte) and U64 (low byte).

Checks both dumps against the rule, writes the decoded table, and draws the plots.

  python3 line_table.py U63.bin U64.bin                 check only
  python3 line_table.py U63.bin U64.bin --out FOLDER    also write CSV and PNGs

The check needs only Python 3. The plots need numpy, matplotlib and Pillow.
"""
import argparse, csv, os, sys

LINES = 4096                      # one bank = 4096 line numbers (A0-A11)
UNIT = 16                         # 16-bit words per table step (inferred)
#        bank: (first line, scan lines, scan lines per display row, name)
BANKS = {0: (8, 480, 1, "480 lines"), 1: (20, 960, 2, "960 lines"),
         2: (40, 1920, 4, "1920 lines"), 3: (4, 240, 1, "240 lines, centre")}

def row_address(row):
    """Start of a display row: even rows in the first half, odd in the second."""
    return row // 2 * 20 + row % 2 * 4800

def expected(bank, line):
    if bank not in BANKS:
        return 0
    first, count, per_row, _ = BANKS[bank]
    base = 1205 if bank == 3 else 0
    n = line - first
    return base + (row_address(n // per_row) if 0 <= n < count else 0)

def decode(value):
    """Table value -> (display row, first pixel)."""
    half, rest = divmod(value, 4800)
    return rest // 20 * 2 + half, rest % 20 * 32

def check(words):
    bad = [i for i, w in enumerate(words) if w != expected(i // LINES, i % LINES)]
    for i in bad[:20]:
        print(f"  bank {i//LINES} line {i%LINES}: {words[i]:04X}, rule says "
              f"{expected(i//LINES, i%LINES):04X}")
    print(f"{len(words)-len(bad)} of {len(words)} words match the rule")
    return not bad

def write_csv(words, path):
    with open(path, "w", newline="") as f:
        c = csv.writer(f, lineterminator="\n")
        c.writerow("bank scan_line rom_offset_hex u63_hex u64_hex value display_row first_pixel".split())
        for bank, (first, count, _, _) in BANKS.items():
            for line in range(first, first + count):
                i = bank * LINES + line; w = words[i]
                c.writerow([bank, line, f"{i:04X}", f"{w>>8:02X}", f"{w&255:02X}", w, *decode(w)])

INK, MUTED, GRID, BLUE, SURFACE = "#191919", "#666666", "#efefef", "#257de0", "#ffffff"

def setup():
    import matplotlib
    matplotlib.use("Agg")
    import matplotlib.pyplot as plt
    plt.rcParams.update({"figure.facecolor": SURFACE, "axes.facecolor": SURFACE,
        "text.color": INK, "axes.labelcolor": MUTED, "xtick.color": MUTED, "ytick.color": MUTED,
        "axes.edgecolor": GRID, "axes.grid": True, "grid.color": GRID, "axes.axisbelow": True,
        "axes.spines.top": False, "axes.spines.right": False, "font.size": 10})
    return plt

def plot_values(series, title, ylabel, path):
    plt = setup()
    fig, axes = plt.subplots(2, 2, figsize=(11, 7), sharey=True)
    for ax, (bank, (first, count, _, name)) in zip(axes.flat, BANKS.items()):
        end = first + count
        xs = range(0, end + first)
        ax.plot(xs, [series[bank * LINES + x] for x in xs], ".", ms=3, color=BLUE)
        ax.set_title(f"Bank {bank}: {name}", loc="left", fontsize=11, color=INK)
        ax.set_xlabel("Scan line (A0-A11)")
    for ax in axes[:, 0]:
        ax.set_ylabel(ylabel)
    fig.suptitle(title, x=0.01, ha="left", fontsize=13)
    fig.tight_layout(); fig.savefig(path, dpi=130); plt.close(fig)

def test_picture():
    import numpy as np
    from PIL import Image, ImageDraw, ImageFont
    im = Image.new("L", (640, 480)); d = ImageDraw.Draw(im)
    im.paste(Image.fromarray(np.tile(np.linspace(60, 170, 640).astype("uint8"), (480, 1))))
    for x in range(0, 640, 80): d.line((x, 0, x, 479), fill=30, width=2)
    for y in range(0, 480, 60): d.line((0, y, 639, y), fill=30, width=2)
    d.ellipse((140, 60, 500, 420), outline=255, width=8)
    d.line((0, 0, 639, 479), fill=235, width=5)
    font = ImageFont.load_default(64)
    for t, p in (("TOP", (30, 20)), ("END", (490, 390)), ("SEM", (250, 200))):
        d.text(p, t, fill=255, font=font)
    return np.array(im)

def simulate(hi, lo, bank, pic):
    """Write each scan line where the table says, then read the frame back normally."""
    import numpy as np
    size = 1 << 18                                   # words in the display memory chip
    mem = np.zeros((size, 2), "uint8")
    first, count, per_row, _ = BANKS[bank]
    width = 640 if bank != 3 else 320
    src = pic if bank != 3 else pic[::2, ::2]
    for n in range(count):
        i = bank * LINES + first + n
        start = (hi[i] << 8 | lo[i]) * UNIT
        mem[(start + np.arange(width // 2)) % size] = src[n // per_row].reshape(-1, 2)
    out = np.zeros((480, 640), "uint8")
    for row in range(480):
        s = row_address(row) * UNIT
        out[row] = mem[s:s + 320].reshape(-1)
    return out

def plot_faults(hi, lo, which, path):
    plt = setup()
    low = lambda d, b: [x & ~(1 << b) for x in d]
    high = lambda d, b: [x | 1 << b for x in d]
    ff = [255] * len(hi)
    if which == "U63":
        cases = [("Healthy, bank 0", hi, lo, 0), ("Healthy, bank 3", hi, lo, 3),
                 ("D0 stuck low", low(hi, 0), lo, 0), ("D2 stuck low", low(hi, 2), lo, 0),
                 ("D4 stuck low", low(hi, 4), lo, 0), ("D5 stuck low", low(hi, 5), lo, 0),
                 ("D5 stuck high", high(hi, 5), lo, 0), ("U63 reads all FF", ff, lo, 0)]
    else:
        cases = [("Healthy, bank 0", hi, lo, 0), ("D1 stuck high", hi, high(lo, 1), 0),
                 ("D2 stuck low", hi, low(lo, 2), 0), ("D4 stuck low", hi, low(lo, 4), 0),
                 ("D5 stuck low", hi, low(lo, 5), 0), ("D7 stuck low", hi, low(lo, 7), 0),
                 ("U64 reads all FF", hi, ff, 0), ("U63 and U64 swapped", lo, hi, 0)]
    pic = test_picture()
    fig, axes = plt.subplots(2, 4, figsize=(15, 6.6))
    for ax, (name, h, l, bank) in zip(axes.flat, cases):
        ax.imshow(simulate(h, l, bank, pic), cmap="gray", vmin=0, vmax=255)
        ax.set_title(name, loc="left", fontsize=11); ax.axis("off")
    fig.suptitle(f"SIMULATED live image with a faulty {which} (black = never written)",
                 x=0.01, ha="left", fontsize=13)
    fig.tight_layout(); fig.savefig(path, dpi=100); plt.close(fig)

def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("u63"); p.add_argument("u64"); p.add_argument("--out")
    a = p.parse_args()
    hi, lo = open(a.u63, "rb").read(), open(a.u64, "rb").read()
    if len(hi) != 32768 or len(lo) != 32768:
        sys.exit("both files must be 32768 bytes")
    words = [h << 8 | l for h, l in zip(hi, lo)]
    ok = check(words)
    if a.out:
        j = lambda n: os.path.join(a.out, n)
        write_csv(words, j("line-table.csv"))
        plot_values(words, "Line start address, U63 and U64 together", "Table value", j("line-table.png"))
        for d, n in ((hi, "U63"), (lo, "U64")):
            plot_values(d, f"{n} alone", "Byte value", j(f"{n.lower()}-bytes.png"))
            plot_faults(hi, lo, n, j(f"{n.lower()}-faults.png"))
    sys.exit(0 if ok else 1)

if __name__ == "__main__":
    main()
