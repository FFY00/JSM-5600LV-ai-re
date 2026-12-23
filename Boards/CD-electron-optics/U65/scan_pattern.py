#!/usr/bin/env python3
"""Decode and check the figure-eight scan pattern chips CD U65 (V) and U75 (H).

    python3 scan_pattern.py           check the dumps against the formulas, simulate the sequencer
    python3 scan_pattern.py --write   also write scan-pattern.csv and the pictures

Needs numpy; --write also needs matplotlib. See README.md for the evidence.
"""
import csv, sys
from pathlib import Path
import numpy as np

HERE = Path(__file__).resolve().parent
FW = HERE.parents[2] / "Firmware" / "terminus" / "CD"
V = np.fromfile(FW / "8-SCAN-CD-U65-V1.00-TR0101-004.bin", np.uint8).astype(int)
H = np.fromfile(FW / "8-SCAN-CD-U75-V1.00-TR0101-004.bin", np.uint8).astype(int)

# first page, last page, V cycles, H cycles, H period in points
PATTERNS = [(0, 0, 2, 1, 128), (1, 2, 2, 1, 256), (3, 5, 2, 1, 384),
            (6, 9, 2, 1, 512), (10, 11, 4, 3, 85), (12, 15, 4, 3, 171)]


def wave(fn, step_deg, n):
    """127.5 + 128 * fn(angle), starting at 1 degree, rounded and limited to 8 bits."""
    a = np.radians(np.arange(n) * step_deg + 1)
    return np.clip(np.rint(127.5 + 128 * fn(a)), 0, 255).astype(int)


def sequencer(sc):
    """Logic of sheets 22-23 with the GAL equations of U19, U31, U38, U49, for LSP = 0.
    sc is the byte written to port 00. Returns the DAC writes (half period of 2S_CLK, axis, address)."""
    first, last = sc & 15, sc >> 4
    on, sclk, u44, im, held, loaded, page = 1, 1, 0, 0, True, False, 0
    writes, old_add, old_u45 = [], 0, 1
    for t in range(1, 20000):
        s2 = t & 1
        if not s2:                              # 2S_CLK falls: U55 toggles, U44 counts S_CLK rises
            sclk ^= 1
            u44 += sclk
        add = u44 & 1                           # ADDCLK
        if old_add and not add:                 # HC4040 counts on the falling edge
            if held: held = False               # U39 releases the counter one edge late
            else: im += 1
        u45 = int(not add and im & 127 == 0)    # U49 pin 18
        if u45 and not old_u45:
            page = (page + 1) & 15 if loaded else first
            loaded = True
        old_add, old_u45 = add, u45
        if sclk and not s2:                     # 7528-WE low
            writes.append((t, "V" if add else "H", page << 7 | im & 127))
        if add and not sclk and not held and im & 127 == 127 and page == last:
            return writes, t                    # U31 pin 17, SMPL_OFF
    raise RuntimeError("no end")


def check():
    ok = True
    for a, b, cv, ch, per in PATTERNS:
        s, n = a * 128, (b - a + 1) * 128
        dv = np.abs(V[s:s + n] - wave(np.sin, 360 * cv / n, n))
        dh = np.abs(H[s:s + n] - wave(np.cos, 360 / per, n))
        print(f"{s:04X}-{s+n-1:04X} {n:3d} points  V:H {cv}:{ch}  bytes off by one: V {np.count_nonzero(dv)}, "
              f"H {np.count_nonzero(dh)}  largest error {max(dv.max(), dh.max())}")
        ok &= max(dv.max(), dh.max()) <= 1
        w, end = sequencer(b << 4 | a)
        for ax in "HV":
            got = list(dict.fromkeys(x[2] for x in w if x[1] == ax and x[0] > 4))   # t = 4 is the lead-in write
            ok &= got == list(range(s, s + n))
        print(f"          port 00 = {b << 4 | a:02X}: both axes step through every address once, plus under one point of lead-in")
    for name, d in (("U65", V), ("U75", H)):
        rest = [i for i in range(0x800, 0x8000) if d[i] != 255]
        print(name, "bytes other than FF from 0800 on:", [f"{i:04X}={d[i]:02X}" for i in rest])
    print("PASS" if ok else "FAIL")
    return ok


def pictures():
    import matplotlib
    matplotlib.use("Agg")
    import matplotlib.pyplot as plt
    plt.rcParams.update({"font.size": 9, "axes.spines.top": False, "axes.spines.right": False})
    BLUE, RED, GREY = "#2a6fb5", "#c8502d", "#b8b8b8"

    def panel(ax, x, y, title, colour=BLUE, ref=None):
        if ref is not None: ax.plot(*ref, color=GREY, lw=1)
        ax.plot(x, y, "-", color=colour, lw=.8); ax.plot(x, y, ".", color=colour, ms=2.5)
        ax.set(title=title, xlim=(-8, 263), ylim=(-8, 263), aspect="equal", xticks=[0, 128, 255], yticks=[0, 128, 255])

    used = {0: "used", 1: "in the code, but never called", 3: "never selected", 6: "used", 10: "used most", 12: "used"}
    fig, axs = plt.subplots(2, 3, figsize=(10, 7), dpi=150)
    for ax, (a, b, *_r) in zip(axs.flat, PATTERNS):
        s, e = a * 128, (b + 1) * 128
        panel(ax, H[s:e], V[s:e], f"port 00 = {b << 4 | a:02X}, {e - s} points\n({used[a]})")
    for ax in axs[1]: ax.set_xlabel("U75 byte (AUTO H)")
    for ax in axs[:, 0]: ax.set_ylabel("U65 byte (AUTO V)")
    fig.tight_layout(); fig.savefig(HERE / "patterns.png"); plt.close(fig)

    for d, name, out in ((V, "U65", HERE), (H, "U75", HERE.parent / "U75")):
        fig, ax = plt.subplots(figsize=(10, 2.8), dpi=150)
        ax.plot(np.arange(0x800), d[:0x800], color=BLUE, lw=1)
        for a, b, *_r in PATTERNS:
            ax.axvline(a * 128, color=GREY, lw=.8)
            ax.text((a + b + 1) * 64, 266, f"{b << 4 | a:02X}", ha="center", color="#555")
        ax.set(xlim=(0, 0x800), ylim=(-5, 285), ylabel="byte", yticks=[0, 128, 255],
               xticks=[p[0] * 128 for p in PATTERNS] + [0x800],
               xlabel=f"{name} address (hex). Labels at the top: byte written to port 00")
        ax.set_xticklabels([f"{p[0]*128:03X}" for p in PATTERNS] + ["800"])
        fig.tight_layout(); fig.savefig(out / f"{name.lower()}-bytes.png"); plt.close(fig)

        s, e = 0x500, 0x600
        good = d[s:e]
        cases = [("all FF (erased chip)", np.full(256, 255)), ("data bit 7 stuck low", good & 127),
                 ("data bit 4 stuck high", good | 16), ("address pin A5 stuck low", d[np.arange(s, e) & ~32])]
        fig, axs = plt.subplots(1, 4, figsize=(12, 3.4), dpi=150)
        for ax, (t, bad) in zip(axs, cases):
            x, y = (H[s:e], bad) if name == "U65" else (bad, V[s:e])
            panel(ax, x, y, f"{name}: {t}", RED, (H[s:e], V[s:e])); ax.set_xlabel("AUTO H")
        axs[0].set_ylabel("AUTO V")
        fig.tight_layout(); fig.savefig(out / f"{name.lower()}-faults.png"); plt.close(fig)


if __name__ == "__main__":
    good = check()
    if "--write" in sys.argv:
        with open(HERE / "scan-pattern.csv", "w", newline="") as f:
            w = csv.writer(f, lineterminator="\n"); w.writerow(["address", "port00", "point", "u65_v", "u75_h"])
            for a, b, *_r in PATTERNS:
                for i in range(a * 128, (b + 1) * 128):
                    w.writerow([f"{i:04X}", f"{b << 4 | a:02X}", i - a * 128, V[i], H[i]])
        pictures()
    sys.exit(not good)
