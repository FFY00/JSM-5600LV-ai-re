# CD U65: auto-function scan pattern, vertical axis

`8-SCAN-CD-U65-V1.00-TR0101-004.bin`, 32 KB EPROM on the EOS I/O B. SHA-256 `302b3628…86e40db`. Its partner is [U75](../U75/README.md), the horizontal axis.

**U65 is a table of sine waves, not a program. During auto focus, auto stigmator and auto contrast/brightness, the beam does not scan a normal picture. It traces a figure eight or a denser Lissajous curve, and U65 supplies the up-and-down half of it.** "8-SCAN" most likely means "figure-eight scan" *[I]*.

![The six patterns](patterns.png)

This page covers the shared circuit, patterns, use and measurements. The [U75 page](../U75/README.md) covers what is specific to that chip.

| File | Contents |
|---|---|
| [scan-pattern.csv](scan-pattern.csv) | Every point of all six patterns, both axes |
| [scan_pattern.py](scan_pattern.py) | Rebuilds the tables, simulates the address logic, draws the pictures |

**Why not a normal picture?** JEOL's patent of 1993 says that a figure eight needs less current and time than a full raster, but can miss a detail that lies off its path. *[[Patents](../../../Research/automatic-functions.md#jeols-patents)]*

## Which microscopes this covers

**Filipe's chip (FFY00) is identical to terminus', so this page applies to both microscopes.** All 32,768 bytes match, for U65 and for U75. *[D]*

- Filipe's file is `8-SCAN-CD-U65-V1.00-TR0101-004-5600.bin`. Both of Filipe's chips are ST M27C256B, 32 KB, so the files are full reads. *[P: Filipe's CD board]*
- Filipe's V50-AUTO is V2.05, not V1.24. It selects patterns with the same codes: BA, 00, FC, 96 and 21. *[F, V2.05: 2238 and its callers]* See the [V50-AUTO V2.05 pages](../V50-AUTO-V2.05/README.md).
- The program addresses below are for V1.24. **V2.05 uses the patterns in the same way:** BA for contrast and brightness, FC for the stigmator, 00 for averages, gun alignment and the Z sensor. Focus changes pattern at the same magnification, code 42 hex (×2000). *[F, V2.05: B6E8, B826, B8E6, 791A, 7B6E]* New is contrast for the low vacuum detector, with BA and 00. *[F, V2.05: 6F7F, 7033, 6D67]* [Table for V2.05](../V50-AUTO-V2.05/1-hardware.md#scan-pattern-sheet-23)

## Key findings

1. **U65 is vertical (AUTO V), U75 is horizontal (AUTO H).** *[S: sheet 23; G: U49]*
2. **There is no code in either chip.** Formulas reproduce 0000–07FF. The rest is FF, apart from two unreachable bytes. *[D]*
3. **The V50-AUTO program (CD U22/U23) chooses the pattern but cannot read these chips.** It can never report a bad one. *[S: sheets 21–23; F]*
4. **A fault here cannot disturb the normal picture.** The scan generator uses these signals only while the V50 has switched it to AUTO. *[S: sheet 37; F: 29C4, 2A0E]*
5. **The outputs can be checked with an oscilloscope at TP11 (H) and TP13 (V)** on the CD board. *[S: sheet 23; P]*

## How far to trust each statement

| Mark | Meaning |
|---|---|
| **D** | Proven. Read from the chip dumps |
| **F: address** | Proven. Read in the V50-AUTO program V1.24. Offset in the joined image (U22 = even bytes, U23 = odd). The processor sees it at E0000 + offset |
| **G: chip** | Proven. Logic equation decoded from that GAL's dump |
| **S: sheet** | Drawn on that schematic sheet (PDF page = sheet + 3) |
| **T** | Simulated. The address logic was run with the GAL equations, without real gate delays |
| **P** | Seen in the board photo `CD.jpg` |
| **I** | Inferred. Likely, but not proven |

Nothing here has been measured on the microscope.

## Contents

![U65 bytes](u65-bytes.png)

| Addresses | Port 00 | Points | V cycles | H cycles | Shape | Used by the program |
|---|---|---|---|---|---|---|
| 000–07F | 00 | 128 | 2 | 1 | Figure eight | Yes |
| 080–17F | 21 | 256 | 2 | 1 | Figure eight | No. Only routine AA36 selects it, and nothing calls that routine |
| 180–2FF | 53 | 384 | 2 | 1 | Figure eight | No, never selected |
| 300–4FF | 96 | 512 | 2 | 1 | Figure eight | Yes |
| 500–5FF | BA | 256 | 4 | 3 | Lissajous 4:3 | Yes, by far the most often |
| 600–7FF | FC | 512 | 4 | 3 | Lissajous 4:3 | Yes |

*[D; F]* For point `i` of `N`, with `c` = V cycles:

`U65 = 127.5 + 128 × sin(360° × c × i / N + 1°)`, rounded and limited to 0–255. **This matches all 2,048 bytes exactly.** *[D]*

Everything from 0800 up is FF, except 0805 and 0806, which are 00 in both chips. The program never selects that area *[D; F]*. They are probably leftovers *[I]*.

## How the chips are read

| EPROM pins | Signal | Source |
|---|---|---|
| A0–A6 | IM0–IM6 | Point counter U46, steps on each ADDCLK |
| A7–A10 | STA0–STA3 | Page counter U45, 128 points per page |
| A11–A14 | SM0–SM3 | Mode register U26, port 04 bits 4–7 |
| CE | \*ADDCLK on U65, ADDCLK on U75 | The chips take turns on one data bus, SD0–SD7 |

*[S: sheets 21–23]*

- **Port 00** (SC_SET, latch U30): low digit = first page, high digit = last page. `BA` means pages A to B, which is 500–5FF. *[S: sheet 23; G: U53, U31]*
- **Port 04** (MOD_CS): the program only writes 00, 02, 08, 09 and 0D here, so A11–A14 are always 0. *[F: 0803, 2A73, 43F8, 9C98, 12EA9, 12EBA]*
- **Port 0C** (SMPL_ON) starts one pass. It stops by itself after the last point. *[F: 2A56; G: U31, U49]*
- **While ADDCLK is low**, U75 drives the bus and DAC A of U74 (TLC7528) is written. That is H. **While it is high**, U65 and DAC B are used. That is V. So V follows H by half a point. *[S: sheet 23; G: U49, U38, U19; [TLC7528 datasheet](https://www.ti.com/lit/ds/symlink/tlc7528.pdf)]*
- For each code in the table, both axes step once through exactly the listed addresses. One extra V value from address 000 comes first. *[T]*
- **Between passes** H rests on U75 address 000, which is its right-hand maximum. V stays on its last value, near the middle. *[T]*

### Speed

One point takes 4 × N / 4.9152 MHz, where N is the count in V50 timer 2. *[F: 03F4; G: U38; S: sheets 21–22. The 4.9152 MHz comes from the 19.6608 MHz oscillator and the V50 clock divider as modelled in [MAME](https://github.com/mamedev/mame/blob/master/src/devices/cpu/nec/v5x.cpp), not from an NEC manual]*

| N | Point | 128 points | 256 points | 512 points |
|---|---|---|---|---|
| 40 | 32.6 µs | 4.2 ms | 8.3 ms | 16.7 ms |
| 60 | 48.8 µs | 6.2 ms | 12.5 ms | 25.0 ms |
| 80 | 65.1 µs | 8.3 ms | 16.7 ms | 33.3 ms |
| 200 | 163 µs | 20.8 ms | 41.7 ms | 83.3 ms |

These are durations, not a list of the combinations in use. The program uses N from 40 to 320, and 80 with pattern BA is the most common pair. That pass lasts one 60 Hz mains period, perhaps to cancel hum *[I]*.

### What an oscilloscope should show

All combinations that both versions of the program use. Frequencies in Hz, decimal. They follow from the point time and the cycles in the table above (C).

| Function | Pattern | N (hex) | One pass | TP13, V | TP11, H |
|---|---|---|---|---|---|
| Brightness | BA | 28 | 8.3 ms | 480 | 360 |
| **Contrast (ACB)** | BA | 50 | 16.7 ms | **240** | **180** |
| Check before focus, second medium focus | BA | 3C | 12.5 ms | 320 | 240 |
| First, wide focus. Full focus below ×2000 and above ×70,000 | BA | 64 | 20.8 ms | 192 | 144 |
| COMPO, fine brightness | BA | 78 | 25 ms | 160 | 120 |
| **Fine focus** | BA | C8 | 41.7 ms | **96** | **72** |
| **No function running, 1 of 3.** Also quick contrast | 00 | 28 | 4.2 ms | **480** | **240** |
| **No function running, 2 of 3** | FC | FA | 104 ms | **38** | **29** |
| **No function running, 3 of 3** | BA | 140 | 66.7 ms | **60** | **45** |
| **Gun alignment,** medium focus | 00 | 3C | 6.3 ms | **320** | **160** |
| Full focus, ×2000 to ×70,000 | 00 | 50 | 8.3 ms | 240 | 120 |
| **Stigmator** | FC | 82 | 54.2 ms | **74** | **55** |
| Finest focus | FC | C8 | 83.3 ms | 48 | 36 |
| Focus with LVSE (V2.05), 00 | 00 | 113 | 28.6 ms | 70 | 35 |
| Focus with LVSE (V2.05), BA | BA | 113 | 57.3 ms | 70 | 52 |
| Medium focus below ×2000 | 96 or FC | 78 or 46 | 50 or 29.2 ms | 40 to 137 | 20 to 103 |
| Fine focus below ×2000 | 96 | E6 or B4 | 95.8 or 75 ms | 21 or 27 | 10 or 13 |

*[F: every caller of the pattern routine, listed in the [algorithm page](../V50-AUTO-V2.05/6-algorithms.md)]*

**U65 and U75 can be checked completely without starting a function.** While nothing runs, the program repeats three passes about five times per second, and together they use every page of the chips that the program needs, except page 6 to 9. *[F: E00A6; E: `idle` in [conditions](../V50-AUTO-V2.05/listings/emulator-conditions.txt)]* **No bursts at all on TP11 and TP13 means that the V50 is not running or hangs,** or that a line scan is active.

Between two passes there is a pause while the lens or detector settles, so look at one burst. A frequency that is wrong by the same factor on both test points means a wrong sample clock (U38, timer 2). A wrong ratio between V and H means the wrong page of the pattern (U45, U30).

## What the pattern is used for

1. The V50 sets the AUTO bit on the scan generator (CH). U17 there swaps the normal ramps for AUTO H and AUTO V, through cable CD13–CH11. *[F: 29C4; S: sheets 35, 37]*
2. It starts a pass. The video signal is digitised twice per point into the V50's memory. *[S: sheet 22; G: U38]*
3. It adds up how far the samples lie from a reference level. More detail gives a higher score. *[F: 2A92, 2B0E]*
4. It changes one setting, repeats, and keeps the best. For fine focus, that setting is the AFC coil on the lens board *[F: 35E6, 2998; S: sheets 28, 30]*. Wider searches move the objective lens itself *[[V50-AUTO page](../V50-AUTO-V1.24/2-auto-functions.md#afd-focus)]*.

The stigmator outputs *[F: 724A, 7256; S: sheet 28]* and video board settings *[F: 4098, 4222, 429C]* are adjusted by routines that use the same passes.

A curve crosses details in several directions and has no flyback, which suits focus and astigmatism better than horizontal lines *[I]*.

**Magnification changes the pattern.** The focus searches compare the magnification code at RAM 0040:017C with 42 hex, which is ×2000. Below ×2000 the medium and fine searches use the 512-point patterns 96 and FC. From ×2000 up they use the shorter 00 and BA, and FC for the finest search. *[F: B04A, B16E, B1E4; the code's meaning is from the [V50-AUTO page](../V50-AUTO-V1.24/4-firmware.md), its scale from `_MAG.DAT` in the JSM-5610 V5.26 PC program]*

The [V50-AUTO page](../V50-AUTO-V1.24/1-hardware.md#scan-pattern-sheet-23) lists which function uses which pattern: mainly BA for contrast, brightness and fine focus, FC for the stigmator, and 00 for gun alignment, medium focus and the Z sensor.

## Expected signals

| | TP11, AUTO H (U75) | TP13, AUTO V (U65) |
|---|---|---|
| Byte 00 | −1.54 V | −1.54 V |
| Middle | −0.2 to −0.1 V | +0.3 to +0.4 V |
| Byte FF | +1.2 to +1.4 V | +2.1 to +2.4 V |
| Between passes | Resting at the FF level | Resting near the middle |

Calculated from the resistors on sheet 23. The range is there because U74 loads its own reference by an amount that varies between chips. V is larger and off-centre as drawn. R43 and R40 on CH reduce it to about 69% there. *[S: sheets 23, 37; I]*

## What a fault would look like

![Simulated U65 faults](u65-faults.png)

**Normal pictures stay perfect in every case.** Only auto functions suffer, and no fault code points here. The pattern shapes are calculated from the dump. The effects on the microscope are inferred from tests of the real program in the emulator, with an invented sample. *[E: `faults`; I]*

| Fault | At TP13 | On the machine |
|---|---|---|
| U65 erased, or reads all FF | Flat at the FF level | The beam runs along one horizontal line. **On a sample with detail in all directions everything still works.** On horizontal lines the beam sees no detail: contrast goes too high, focus and stigmator are wrong |
| U65 missing or not driving | Unpredictable, the bus floats. It may copy H | As above, or a diagonal line |
| Upper data bit stuck | Large jumps, half the height | Poor or inconsistent auto results |
| Lower data bit stuck | Small steps on the curve | Probably not noticeable |
| Address pin stuck | Repeated or missing parts of the curve | Depends on the pin. A7–A10 mix up the patterns |
| **Both TP11 and TP13 wrong** | | Not one EPROM. Suspect U74, U72, U73, the +2.5 V reference, the counters or the GALs |
| TP11 and TP13 good, auto still fails | | Look at cable CD13–CH11, U17 on CH, or the video input |
| The beam does not move at all (cable, U17) | Good | Contrast rises to about AE0, focus and stigmator are wrong every time. Gun alignment still works, because it only needs the brightness |
| U65 and U75 swapped | H and V exchanged | Nothing noticeable. The curve lies on its side, and every function still works |

### Checking and replacing the chip

1. Look at TP11 and TP13, with ground on AG1. [No function needs to run](#what-an-oscilloscope-should-show). In X-Y mode the scope should draw the shapes at the top of this page.
2. With power off, reseat U65. It is in a socket *[P]*.
3. Read it as a 27C256 and compare the SHA-256 with the dump here.
4. A new 27C256 can be programmed directly from the `.bin`. **Do not swap U65 and U75.** The patterns would lie on their side. Everything would seem to work, and a later search for a fault would be confusing.

## Open questions

| Question | What settles it |
|---|---|
| Do the real voltages match the table, including the V offset? | Scope TP11 and TP13 during auto focus |
| Is timer 2 clocked at 4.9152 MHz? | Time one pass at TP13. With BA and N = 80 it should last 16.7 ms and show 4 cycles |

## How this was checked

- `scan_pattern.py` rebuilds both tables and runs the address logic for all six codes. Result: PASS.
- The five GALs were decoded twice, with a separate decoder and with [`galdis.py`](../../../Tools/galdis.py). The equations agree.
- The pattern codes were first predicted from the table layout. 00, 21, 96, BA and FC were then found in the program. A self-test style loop also uses 10, which covers 000–0FF *[F: 08A5, 08C2]*.
- The program was read from a plain disassembly, so code reached only through indirect calls could have been missed. The full V50-AUTO analysis of [V1.24](../V50-AUTO-V1.24/README.md) and [V2.05](../V50-AUTO-V2.05/README.md) followed the message tables too, and also found no caller for the routine with pattern 21.
- Seven faults of the scan and video path were run with the real V50-AUTO program, both versions. *[E: `faults` in [conditions](../V50-AUTO-V2.05/listings/emulator-conditions.txt)]*
