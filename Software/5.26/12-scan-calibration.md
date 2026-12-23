# Scan calibration, JEOL's procedure

For wrong picture size, wrong shape, or a new scan board. The order and the values come from the Japanese texts inside JEOL's tool `Scanmag4_32.exe`, translated here. The boards are described in [scan generator](../../Boards/CH-scan-generator/README.md) (CH, JEOL: SCAN GEN B.) and [scan drive](../../Boards/CF-scan-drive/README.md) (CF, JEOL: SCAN DRIVE B.).

> **⚠ ±48 V on the scan drive board, at the fuses too.** Switch the microscope off before you open a fuse for the ammeter or unplug CF1. HT stays off for steps 1 to 3, 5 and 8.

**Save `adjust.ini` first.** The tool writes the values there with STORE.

| Step | Adjust | Do | Goal | Values in `adjust.ini` |
|---|---|---|---|---|
| 1 | Offset current | Unplug CF1. Ammeter in place of fuse F1 (horizontal), then F4 (vertical) | **0 A** | `[MAG]` `HOROFFSET…`, `VERTOFFSET…` |
| 2 | Horizontal gain of each range | **1.2 V DC into CF1**, from a test plug. Ammeter at F1 | ×1: **250 mA**, ×10: **25.0 mA**, ×100: **2.50 mA**, ×1000: **0.25 mA**. Only at the [magnifications below](#magnification-for-steps-2-and-3) | `[MAG]` `HORGAIN1` to `1000` |
| 3 | Vertical gain of each range | The same at F4 | The same currents *[I: JEOL's text for this step has no list]* | `[MAG]` `VERTGAIN1` to `1000` |
| 4 | Horizontal size, Photo 2 | Picture of a scale at ×1000 | Right size | `[PHOTO2]` `HORGAIN…` |
| 5 | Horizontal position, Photo 2 | Oscilloscope at **TP10 of CH** | Middle of the waveform at **0 V** | `[PHOTO2]` `HOROFFSET…` |
| 6 | Vertical gain against horizontal | **S2 on CH to CROSS.** Correct with VERT GAIN | The picture has the same size as in step 4 *[I]* | `[MAG]` `VERTGAIN…` |
| 7 | Vertical size, Photo 2 | Picture at ×1000 | New value = present value × present size ÷ wanted size. The tool has a calculator | `[PHOTO2]` `VERTGAIN…` |
| 8 | Vertical position, Photo 2 | **S1-3 on CH to ON.** Oscilloscope at **TP9 of CH** | **0 V** | `[PHOTO2]` `VERTOFFSET…` |
| 9 | Horizontal size and position, Photo 1 | Picture at ×1000 | The same as Photo 2 | `[PHOTO1]` |
| 10 | Scan 3, 2, 1 | Pictures. Scan 3: ranges ×1 and ×10. Scan 2: all four ranges, and vertical position at ×10. Scan 1: all four ranges | The same as Photo 2 | `[SLOW3]`, `[SLOW2]`, `[SLOW1]` |
| 11 | Only with scan rotation: size at ×1, Photo 2 | Tick SRT in the tool, do step 11, go back to step 10 for ×1 | Right size | `[SRT]` |

**In step 8 the goal is 0 V.** An earlier version of this page said 3.0 V. That was a misreading: the "3." is the number of JEOL's third line, "adjust to 0 V". The circuit gives the same: with the values of 2002 it calculates to 0.00 to 0.02 V.

### Magnification for steps 2 and 3

**Press Adjust.** Only then the tool sets the magnification and the Photo 2 scan: *[E: virtual-sem]*

| Range | Magnification | Message |
|---|---|---|
| ×1 | ×100 | `0D 18` |
| ×10 | ×1,000 | `0D 38` |
| ×100 | ×10,000 | `0D 58` |
| ×1000 | ×100,000 | `0D 78` |

At all four, EOS puts the same number, 552, into the magnification converter. So only the range changes. **At any other magnification the currents are different.**

**Afterwards: S2 back to NOR and all switches of S1 OFF.** With S1-3 on, the vertical scan stands still.

The column with the setting names is inferred from the values the windows show. *[E: virtual-sem, with the supplied `adjust.ini`]*

## What this tells you without the tool

- **A quick test of the scan drive board, without beam and without CH:** CF1 unplugged must give 0 A, and 1.2 V DC must give the currents of step 2. **First choose ×100, ×1,000, ×10,000 or ×100,000 in the main window,** because the range and the current depend on it. If one range is wrong, see [ranges](../../Boards/CF-scan-drive/README.md#ranges).
- From one range to the next the current falls by exactly 10.
- Photo 2 is JEOL's reference. All other scans are matched to it. So if only one scan speed has a wrong size, its section in `adjust.ini` is wrong, not a board.

`scanmag2_32.exe` is the older tool for the same values. It names the same test points, `TP9` and `TP10` of PP02134.
