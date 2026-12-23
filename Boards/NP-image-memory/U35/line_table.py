#!/usr/bin/env python3
"""Filipe's NP board (PP02183-1): live picture line table, EPROMs U35 (high byte) and U36 (low byte).

  python3 line_table.py U35.bin U36.bin                 check only
  python3 line_table.py U35.bin U36.bin --out FOLDER    also write the CSV and the U35 plots
  add --out36 FOLDER for the U36 plot

The check needs only Python 3. The plots need numpy, matplotlib and Pillow, and use the
drawing and simulation functions of ../U63/line_table.py (terminus' version of this table).
"""
import argparse, csv, importlib.util, os, sys

LINES = 4096                      # one bank = 4096 line numbers (V0-V11 on A0-A11)
#        bank: (first line, scan lines, scan lines per picture row, start value, name)
BANKS = {0: (4, 480, 1, 0, "480 lines, full screen"),
         1: (8, 960, 2, 0, "960 lines, full screen"),
         2: (16, 1920, 4, 0, "1920 lines, full screen"),
         3: (2, 240, 1, 1205, "240 lines, centre"),
         4: (2, 240, 1, 0, "240 lines, from row 0"),
         5: (2, 240, 1, 2400, "240 lines, from row 240"),
         6: (2, 240, 1, 1200, "240 lines, from row 120")}

def row_address(row):
    """Start of a picture row: even rows in the first half, odd rows in the second."""
    return row // 2 * 20 + row % 2 * 4800

def expected(bank, line):
    if bank not in BANKS:
        return 0xFFFF
    first, count, per_row, start, _ = BANKS[bank]
    n = line - first
    return start + (row_address(n // per_row) if 0 <= n < count else 0)

def decode(value):
    """Table value -> (picture row, first pixel)."""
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
        c.writerow("bank scan_line rom_offset_hex u35_hex u36_hex value picture_row first_pixel".split())
        for bank, (first, count, *_) in BANKS.items():
            for line in range(first, first + count):
                i = bank * LINES + line; w = words[i]
                c.writerow([bank, line, f"{i:04X}", f"{w>>8:02X}", f"{w&255:02X}", w, *decode(w)])

def terminus_module():
    """Drawing and simulation code of the terminus version, set to the banks of this one."""
    path = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "U63", "line_table.py")
    spec = importlib.util.spec_from_file_location("u63_line_table", path)
    m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
    m.BANKS = {b: (f, c, p, n) for b, (f, c, p, _, n) in BANKS.items()}
    return m

def plot_values(m, words, path):
    plt = m.setup()
    fig, axes = plt.subplots(2, 4, figsize=(15, 7), sharey=True)
    for ax, (bank, (first, count, _, _, name)) in zip(axes.flat, BANKS.items()):
        xs = range(first + count + first)
        ax.plot(xs, [words[bank * LINES + x] for x in xs], ".", ms=3, color=m.BLUE)
        ax.set_title(f"Bank {bank}: {name}", loc="left", fontsize=10, color=m.INK)
        ax.set_xlabel("Scan line (V0-V11)")
    axes.flat[7].axis("off")
    for ax in axes[:, 0]:
        ax.set_ylabel("Table value")
    fig.suptitle("Line start address, U35 and U36 together", x=0.01, ha="left", fontsize=13)
    fig.tight_layout(); fig.savefig(path, dpi=110); plt.close(fig)

def plot_faults(m, hi, lo, which, path):
    plt = m.setup()
    low = lambda d, b: [x & ~(1 << b) for x in d]
    high = lambda d, b: [x | 1 << b for x in d]
    ff = [255] * len(hi)
    if which == "U35":
        cases = [("Healthy, bank 0", hi, lo, 0), ("Healthy, bank 3", hi, lo, 3),
                 ("D0 stuck low", low(hi, 0), lo, 0), ("D2 stuck low", low(hi, 2), lo, 0),
                 ("D4 stuck low", low(hi, 4), lo, 0), ("D5 stuck low", low(hi, 5), lo, 0),
                 ("D5 stuck high", high(hi, 5), lo, 0), ("U35 reads all FF", ff, lo, 0)]
    else:
        cases = [("Healthy, bank 0", hi, lo, 0), ("D1 stuck high", hi, high(lo, 1), 0),
                 ("D2 stuck low", hi, low(lo, 2), 0), ("D4 stuck low", hi, low(lo, 4), 0),
                 ("D5 stuck low", hi, low(lo, 5), 0), ("D7 stuck low", hi, low(lo, 7), 0),
                 ("U36 reads all FF", hi, ff, 0), ("U35 and U36 swapped", lo, hi, 0)]
    pic = m.test_picture()
    fig, axes = plt.subplots(2, 4, figsize=(15, 6.6))
    for ax, (name, h, l, bank) in zip(axes.flat, cases):
        ax.imshow(m.simulate(h, l, bank, pic), cmap="gray", vmin=0, vmax=255)
        ax.set_title(name, loc="left", fontsize=11); ax.axis("off")
    fig.suptitle(f"SIMULATED live picture with a faulty {which} (black = never written)",
                 x=0.01, ha="left", fontsize=13)
    fig.tight_layout(); fig.savefig(path, dpi=100); plt.close(fig)

def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("u35"); p.add_argument("u36"); p.add_argument("--out"); p.add_argument("--out36")
    a = p.parse_args()
    hi, lo = open(a.u35, "rb").read(), open(a.u36, "rb").read()
    if len(hi) != 32768 or len(lo) != 32768:
        sys.exit("both files must be 32768 bytes")
    words = [h << 8 | l for h, l in zip(hi, lo)]
    ok = check(words)
    if a.out or a.out36:
        m = terminus_module()
    if a.out:
        write_csv(words, os.path.join(a.out, "line-table.csv"))
        plot_values(m, words, os.path.join(a.out, "line-table.png"))
        plot_faults(m, hi, lo, "U35", os.path.join(a.out, "u35-faults.png"))
    if a.out36:
        plot_faults(m, hi, lo, "U36", os.path.join(a.out36, "u36-faults.png"))
    sys.exit(0 if ok else 1)

if __name__ == "__main__":
    main()
