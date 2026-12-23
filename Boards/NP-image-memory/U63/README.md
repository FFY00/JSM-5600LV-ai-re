# NP U63: display line address table, high byte

`FIS-B-NP-U63-V1.00-PS00024.bin`, a 32 KB EPROM (AM27C256-120) on the FIS board (NP). It works as a pair with [U64](../U64/README.md), which holds the low byte. This page explains the pair; the U64 page covers only what is specific to that chip.

**In short:** for every line the beam scans, the pair gives the place in display memory where that line of the live image starts. It is a pure data table. It holds no program code, text, calibration or checksum.

## How far to trust each statement

| Mark | Meaning |
|---|---|
| **D** | Proven from the dump. `line_table.py` rebuilds all 32,768 words of the pair from the rule below, with no differences |
| **F: address** | Proven. Read in the FIS CPU program (NM U28 and U31, V1.32) at that CPU address. The two chips are interleaved and start at E0000 |
| **S: sheet** | Drawn on that schematic sheet (PDF page = sheet + 3), **but for a later board, see below** |
| **P** | Seen in the board photo `NP.jpg` |
| **M** | JEOL manual, scan speed table, and MP-65270 (image memory expansion), p. 1 |
| **I** | Inferred. Likely, but not proven |

Nothing here has been measured on the microscope.

## The schematic is for a different board

Sheets 49–56 show drawing PK02183 of May 2000, built around Xilinx chips. The board in the photo is PP02182-3, built from GALs and standard logic. *[S, P]* **Part numbers do not carry over:** on those sheets U63 and U64 are RAM chips.

The newer board has two EPROM pairs on sheet 51 that do this kind of job:

| Newer board | Address inputs | Outputs | Counterpart here *[I]* |
|---|---|---|---|
| U35, U36 | V0–V11 on A0–A11, MD0–MD2 on A12–A14 | DWALD D8–D15, D0–D7 | **U63, U64** |
| U33, U34 | V0–V11 on A0–A11, PH MOD0–2 on A12–A14 | S8–S15, S0–S7 | U55, U81 |

Filipe's U35 and U36 have since been dumped: [they follow the same rule](../U35/README.md), with other first lines and three more banks. There, the outputs go only to a logic chip and never to the CPU bus, and the EPROMs are always enabled. *[S: 51]*

## Contents

The upper address bits select a bank of 4096 bytes. The lower 12 bits are the scan line number. *[D; the pin use is S: 51 and I for this board]*

| Bank | File offset | Active lines | Scan lines per display row | Fills | Other lines read |
|---|---|---|---|---|---|
| 0 | 0000–0FFF | 8–487 (480) | 1 | Full screen | 0 |
| 1 | 1000–1FFF | 20–979 (960) | 2 | Full screen | 0 |
| 2 | 2000–2FFF | 40–1959 (1920) | 4 | Full screen | 0 |
| 3 | 3000–3FFF | 4–243 (240) | 1 | Centre, half width and half height | 1205 |
| 4–7 | 4000–7FFF | none | – | Unused | 0 |

![Table values by bank](line-table.png)

The two lines in each plot are even and odd rows. Values are U63 × 256 + U64:

```
row   = (scan line - first active line) / scan lines per row, rounded down
value = (row / 2, rounded down) * 20  +  4800 if the row is odd
bank 3 adds 1205
```

- **20 per row, 9600 for the frame.** If one step is 16 memory words of two pixels, a row is 640 pixels and a frame is 640 × 480. *[I]*
- **Even rows fill the first half of memory, odd rows the second half.** This is how an interlaced TV picture is read out, one field after the other. *[layout D, reason I]*
- **1205 = 60 × 20 + 5**, which is row 120, pixel 160. Bank 3 therefore covers rows 120–359 and pixels 160–479, the exact centre. *[D, pixels I]*

[line-table.csv](line-table.csv) lists every active line with both bytes, the row and the first pixel.

### U63 on its own

U63 steps up by one about every 26 scan lines in bank 0. Its highest value is 25 hex, so D6 and D7 are always 0. *[D]*

![U63 bytes](u63-bytes.png)

## Why this is the live image table

1. **Scan sizes match the manual.** Dividing frame time by line time gives the total lines per frame, and each bank fits with a few lines to spare. *[M, D; the pairing is I]*

   | Scan | Pixels | Total lines | Bank | Last active line |
   |---|---|---|---|---|
   | SCAN1 | 320 × 240 | 64 / 0.256 = 250 | 3 | 243 |
   | SCAN2 | 640 × 480 | 128 / 0.256 = 500 | 0 | 487 |
   | SCAN3 | 640 × 480 | 10 s / 20 ms = 500 | 0 | 487 |
   | SCAN4, PHOTO | 1280 × 960 | 80 s / 80 ms = 1000 | 1 | 979 |
   | SCAN4, PHOTO with MP-65270 | 2560 × 1920 | 160 s / 80 ms = 2000 | 2 | 1959 |

2. **The CPU program knows the same three sizes:** 640 × 480, 1280 × 960 and 2560 × 1920. *[F: F63DD, F63E9, F63F5]* The largest needs the MP-65270 option, whose manual gives the display size as 640 × 480 "averaged". *[M]*
3. **The frame fits the display memory.** At 16 words per step it needs 153,600 words, and the TMS55160 video memory on the board holds 262,144. *[P, I]*
4. **The larger images cannot be stored through this table.** Every bank ends within the same 640 × 480 frame. Several scan lines go to one row, so a fine scan is only previewed here. The full image needs the [U55/U81 table](../U55/README.md), whose bank 3 spans far more than the video memory. *[D, I]*
5. **The parts beside the chips fit.** Five 74F163 counters (U45–U49) sit next to U63 and U64, giving 20 bits: 16 loaded from the table plus 4 counted below them. The newer board also uses a 20-bit address, DWA0–DWA19. *[P, S: 51; the wiring is I]*

## What selects the bank

The CPU routine at F68DA sets the scan mode, a command from 0 to 13. It writes a 3-bit code to port 218, bits 7–5, and a byte to port 216. *[F: F68DA–F6A2B, jump table F68F5]*

| Command | Port 218 bits 7–5 | Port 216 (alternative) | U55/U81 bank with the 218 number | U63/U64 bank it needs *[I]* |
|---|---|---|---|---|
| 0 | 7 | 00 | 240 lines | 3 |
| 1, 9 | 0 | 0C | 480 lines | 0 |
| 2, 12 | 0 | 51 (55) | 480 lines | 0 |
| 3, 7, 13 | 1 | 9A (9E) | 960 lines | 1 |
| 4 | 1 | E2 (E6) | 960 lines | 1 |
| 10 | 1 | 0A (0E) | 960 lines | 1 |
| 5, 8 | 3 | EB (EF) | 1920 lines | 2 |
| 11 | 3 | 0B (0F) | 1920 lines | 2 |
| 6 | 4 | 9A (9E) | 960 lines, 2 per row | 1 |

What each command is used for is in the [FIS V1.32 list](../../NM-image-processor/FIS-V1.32/4-firmware.md#scan-modes). Command 6 is the photo of a frozen 640 x 480 picture. The low digit of port 216 gives the line count in every row: 0 = 240, C, 1 or 5 = 480, A, E, 2 or 6 = 960, B or F = 1920. The lowest two bits are 01, 10 and 11 for 480, 960 and 1920. *[F]*

The five 218 codes are exactly the five banks that are filled in U55/U81. Each needs a U63/U64 bank with the same first line and line count, which leaves only the choice in the last column. The bank numbers differ, so the 218 code cannot drive U63/U64 directly.

**Best candidate for the translation: GAL V35 (PA00444A).** Two of its outputs are *[proven from its dump]*:

```
pin 15 = p4 or (p9 and p1)          would be A13
pin 16 = p4 or (p9 and not p1)      would be A12
```

With p9 = port 216 bit 1 (960 lines or more), p1 = port 216 bit 0 and p4 = "240 lines", this gives the needed bank for every command and both port 216 values. *[I]* The match is not unique: p1 could also be port 218 bit 6, and GALs U1, V37 and NM U26 can be made to fit with other pin assignments. V35 is preferred because it needs the simplest one, and because its neighbour V44 takes the same two bits of port 216 on the same pins 9 and 1 *[[GALs](../GALs/README.md#scan-lines-v44)]*. p4 can simply be **bit 7 of port 218**, which is 1 for every 240-line scan. *[F; I]* Only a continuity check can prove it.

No CPU access to this table was found, and no check of its contents. **A bad chip would therefore give a bad picture and no error message.** *[I]*

## What a fault looks like

Because the table only says where each line is stored, a fault moves whole lines. It does not change brightness, noise or focus. The pictures are **simulated** from the dump and the model above, with SCAN2 or SCAN3 (bank 0).

![Simulated faults](u63-faults.png)

| Fault in U63 | Effect on the live image |
|---|---|
| D0 or D1 stuck low | Repeating black or stale bands, with strips moved about 26 or 51 rows and split sideways |
| D2, D3 or D4 stuck low | Large blocks missing or on top of each other |
| D5 stuck low | Bottom third is drawn over the top, bottom shows only half its rows |
| D5 stuck high | Only half the rows of the bottom third appear |
| D6 or D7 stuck high | Probably nothing: these bits lie above the video memory's range |
| Chip missing or reads FF | No live image, or the last one stays frozen |

**Telling it apart from other faults** *[I]*

| Observation | Points to |
|---|---|
| Live image scrambled, saved or photo image good | U63, U64 or the circuit after them |
| Live image good, saved image scrambled | U55 or U81 |
| Both scrambled the same way | The line counter that feeds all four chips |
| Only one scan speed is wrong | Bank selection, or damage in one bank |
| Text overlay wrong, image good | Not this table |

Reseat the chip first: it is socketed. Then read it and compare. A good U63 has SHA-256 `709bc7602a81a47b51ca1857266d6b2e8a112c7e5a1def2a060b757712d487bf`. A replacement can be programmed from the dump.

```bash
python3 "Output/Boards/NP-image-memory/U63/line_table.py" U63.bin U64.bin
```

It lists the first wrong entries by bank and line. Add `--out FOLDER` to redraw the plots and the CSV.

## Open questions

| Question | What settles it |
|---|---|
| Do A12–A14 carry the bank? On the newer board they do *[S: 51]*, which is only a hint for this one | Scope U63 pins 2, 26 and 27 while changing scan speed. Expected (A13, A12): SCAN1 = 1 1, SCAN2 and SCAN3 = 0 0, SCAN4 = 0 1, with A14 low |
| Do A0–A11 carry the scan line? On the newer board they do *[S: 51]*, which is only a hint for this one | Scope pin 10 (A0). It should change once per scanned line, every 0.256 ms in SCAN2 |
| Do the outputs load U45–U49? | Power off, check continuity from U63 and U64 pins 11–13 and 15–19 to pins 3–6 of those counters |
| Does GAL V35 select the bank? | Power off, continuity from V35 pin 16 to U63 pin 2 (A12), and V35 pin 15 to U63 pin 26 (A13). If not, try U1 and V37 |
| Is bank 2 used on this machine? | Only with the MP-65270 option, a software release. Look for 2560 x 1920 in the list for scan 4 (Setup, Frame Store). In software 5.26 it is the line `EIM=ON` in `sem.ini` |
| Are the lines that share a row averaged, or does the last one win? The MP-65270 manual says averaged. V35 pins 14, 17 and 18 look like a gate that passes 1 of 2 × 2 pixels at 960 lines and 1 of 4 × 4 at 1920, which would mean skipped *[[GALs](../GALs/README.md#live-picture-format-v35)]*. The simulation keeps the last one | Compare the live and saved image of a fine horizontal pattern in SCAN4 |
| Is the memory written outside the active lines? Those entries point to the first row | Scope the video memory write pulse during vertical blanking |

## Files

| File | Contents |
|---|---|
| `line_table.py` | Check, decoder, plots and fault simulation |
| `line-table.csv` | All 3600 active lines, decoded |
| `line-table.png`, `u63-bytes.png`, `u63-faults.png` | Plots |
