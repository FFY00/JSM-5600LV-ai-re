# NP U35: live picture line table, high byte (Filipe's board)

**This page is for Filipe's NP board, PP02183-1.** Terminus' board has the same kind of table in [U63 and U64](../U63/README.md), with different contents.

U35 is a 32 KB EPROM, label "PS00024 5600, FIS B, NP U35, VER 1.01". It works as a pair with [U36](../U36/README.md), which holds the low byte. This page explains the pair.

**In short:** for every line the beam scans, the pair gives the place in display memory where that line of the live picture starts. It is a pure data table, with no program code, text, calibration or checksum.

![U36 and U35 on the board](../../../sem-ffy00-photos/np-u35-u36.jpg)

## Key findings

1. **The dump is complete and good.** The chips are ST M27C256B, which hold 32 KB, and both files have 32 KB. One short rule rebuilds all 32,768 entries with no difference, so a bad read is ruled out. *[P, D]*
2. **It is a revised version of terminus' table.** The four main banks use the same rule, but the picture starts at an earlier scan line. *[D]*
3. **Three banks are new:** 240-line pictures from the top, the middle and the lower half of the screen, all from the left edge. *[D]* No scan of a JSM-5600 seems to need them, see [below](#banks-4-5-and-6).
4. **A failed chip gives a wrong or missing live picture and no error message.** The outputs go only to logic chip U32, so the processor cannot read the table. *[S: 51; the effect is I]*

## How far to trust each statement

| Mark | Meaning |
|---|---|
| **D** | Proven from the dumps |
| **S: sheet** | Drawn on that schematic sheet (PDF page = sheet + 3). The sheets show this board |
| **P** | Seen in the board photo |
| **F: address** | Read in the [FIS program V3.14](../FIS-V3.14/README.md) (U20 and U21) at that CPU address |
| **D: PC** | Read in the PC software 5.26, `SEM32.DLL` |
| **M** | JEOL manual, PDF page |
| **I** | Inferred. Likely, but not proven |

Nothing here has been measured on the microscope.

## The circuit

| Signal | U35 and U36 pins | Comes from or goes to |
|---|---|---|
| V0–V11, scan line number | A0–A11: 10, 9, 8, 7, 6, 5, 4, 3, 25, 24, 21, 23 | From U32. Shared with U33 and U34 |
| MD0, MD1, MD2, bank | A12, A13, A14: 2, 26, 27 | From U32 pins 206, 205, 203 |
| DWALD D8–D15 | U35 outputs: 11, 12, 13, 15–19 | To U32 |
| DWALD D0–D7 | U36 outputs: the same pins | To U32 |
| Chip and output enable | 20, 22 | Ground. The chips are always on |

*[S: 51]*

The path of a line of the live picture:

1. U32 puts the scan line number on V0–V11.
2. U35 and U36 answer with a 16-bit number.
3. U32 loads it as the start address and counts up from there while the line is written. *[I, from the name DWALD and the address width: 16 bits from the table and 4 counted below them make the 20 lines DWA0–DWA19]*
4. The address goes to the display memory U58 on MDA0–MDA8. *[S: 51, 54]*
5. U58 feeds the converter U61, which makes the video signal for connectors NP3 and NP9. *[S: 54]*

DWA0–DWA19 also leave the board through U73–U76 on connector NP11. *[S: 56]* **Nothing is plugged into NP11 in the photo.** *[P]*

## Contents

The bank is the upper 3 address bits, the scan line the lower 12.

| Bank | File offset | Active lines | Scan lines per picture row | Picture rows | First pixel *[I]* | Other lines read |
|---|---|---|---|---|---|---|
| 0 | 0000–0FFF | 4–483 (480) | 1 | 0–479 | 0 | 0 |
| 1 | 1000–1FFF | 8–967 (960) | 2 | 0–479 | 0 | 0 |
| 2 | 2000–2FFF | 16–1935 (1920) | 4 | 0–479 | 0 | 0 |
| 3 | 3000–3FFF | 2–241 (240) | 1 | 120–359 | 160 | 1205 |
| 4 | 4000–4FFF | 2–241 (240) | 1 | 0–239 | 0 | 0 |
| 5 | 5000–5FFF | 2–241 (240) | 1 | 240–479 | 0 | 2400 |
| 6 | 6000–6FFF | 2–241 (240) | 1 | 120–359 | 0 | 1200 |
| 7 | 7000–7FFF | none | – | – | – | FFFF, blank |

*[D; "picture row" follows from the rule below]*

![Table values by bank](line-table.png)

The two lines in each plot are even and odd rows. Values are U35 × 256 + U36:

```
row   = (scan line - first active line) / scan lines per row, rounded down
value = start + (row / 2, rounded down) * 20  +  4800 if the row is odd
start = 0 in banks 0, 1, 2 and 4;  1205 in bank 3;  2400 in bank 5;  1200 in bank 6
```

- **One step is 32 pixels.** 20 steps make a row of 640 pixels, stored as 320 words of two pixels. *[I]* It fits: the frame then needs 153,600 of the 262,144 words in U58.
- **Even rows fill the first half, odd rows the second.** An interlaced TV picture is read out in this order. *[layout D, reason I]*

[line-table.csv](line-table.csv) lists all 4320 active lines, decoded.

## Compared with terminus' U63 and U64

| | terminus, V1.00 | Filipe, V1.01 |
|---|---|---|
| First active line, 480 / 960 / 1920 / 240 lines | 8 / 20 / 40 / 4 | **4 / 8 / 16 / 2** |
| Rule for banks 0 to 3 | the same | the same |
| Banks 4, 5, 6 | Empty, read 0 | **240 lines at three other positions** |
| Bank 7 | Empty, reads 0 | Blank, reads FFFF |

*[D]*

**Do not use terminus' files for this board.** The live picture would sit about 2 to 6 rows too high, and banks 4 to 6 would write every line to the top row. *[calculated from D]*

The pair is not a copy of U33 and U34 (terminus: U55 and U81). Those place the lines in the image memory, without splitting even and odd rows. **Both pairs on this board start at the same scan lines**, 4, 8, 16 and 2, so they belong together. *[D]*

## Which scan uses which bank

The program sets the scan with ports 218 and 216. *[F: F583D]* No port of the program is MD0–MD2. U32 is wired to the processor bus, sees both values and drives MD0–MD2 itself. *[S: 51]* How it does that is stored in U65, which has not been dumped. The banks below follow from the line counts.

| Port 218 bits 7–5 | Port 216, low digit | Scan modes | Lines | Bank *[I]* |
|---|---|---|---|---|
| 7 | 0 | 0, 15 | 240 | 3 |
| 0 | C, 1 or 5 | 1, 2, 9, 12, 16 | 480 | 0 |
| 1 or 4 | A, E, 2 or 6 | 3, 4, 6, 7, 10, 13, 14 | 960 | 1 |
| 3 | B or F | 5, 8, 11 | 1920 | 2 |

*[ports F: F583D–F5A28; line counts from the U33 and U34 table with the 218 number, D]*

**The low digit of port 216 alone gives the line count in every mode.** Its lowest two bits are 01 for 480, 10 for 960 and 11 for 1920 lines. 00 means 240, or 480 if the digit is C. So U32 can pick the bank from it, without port 218. *[F; I]* What each mode is used for is in the [FIS V3.14 list](../FIS-V3.14/4-firmware.md#scan-modes).

**Mode 0 is SCAN 1**, a 320 × 240 picture shown as "a small screen". Bank 3 puts it in the centre. *[M: scan speed table; I]*

### Banks 4, 5 and 6

**On a JSM-5600 with software 5.26 the program has no setting for them.** They hold 240-line pictures at other positions, and the program has only two settings with 240 lines:

| Setting | Used for |
|---|---|
| 216 = 00 | Scan 1 |
| 216 = 30 | Scan 1 in EMP mode (for LaB6 guns), or mode 15 for the LVSE detector. **5.26 skips modes 15 and 16 on the JSM-5500, 5510, 5600 and 5610** *[D: PC, 1001999D, 1002A157]* |

*[F: F583D; D: PC, 1001999D]*

- **Neither setting carries a position,** and there are three banks to choose from. *[F]*
- **Dual magnification is ruled out as a FIS function.** All scan commands are known, and none belongs to it. *[F: F3712]*
- **The best candidate is the JSM-5900.** Only on that model, and only for 240-line scans, the program also sets bits 1 and 2 of port 320, that is 06. Read as a bank number this is bank 6. *[F: F3712, F5B77; the reading is I]* V1.32 does not know port 320, and terminus' table has no banks 4 to 6. That fits. *[F, D; the link is I]*
- The split screens in the manual use saved files, not live scans. *[M: 151, 153]*

## What a fault looks like

The table only says where a line is stored, so a fault moves whole lines. It does not change brightness, noise or focus. The pictures are **simulated** from the dump and the rule above, for a 640 × 480 scan (bank 0).

![Simulated faults](u35-faults.png)

| Fault in U35 | Effect on the live picture |
|---|---|
| D0 or D1 stuck low | Repeating black or old bands, strips moved about 26 or 51 rows and split sideways |
| D2, D3 or D4 stuck low | Large blocks missing or on top of each other |
| D5 stuck low | Bottom third drawn over the top, bottom shows only half its rows |
| D5 stuck high | Only half the rows of the bottom third appear |
| D6 or D7 stuck high | Probably nothing: these bits lie above the size of U58 |
| Chip missing or reads FF | No live picture, or the last one stays frozen |

**Telling it apart from other faults** *[I]*

| Observation | Points to |
|---|---|
| Live picture scrambled, saved or photo image good | U35, U36, or U32 and U58 after them |
| Live picture good, saved image scrambled | U33 or U34 |
| Both scrambled the same way | The line number V0–V11, which feeds all four chips |
| Only one scan speed wrong | The bank signals MD0–MD2, or damage in one bank |
| Text wrong, picture good | Not this table. See the font [U70](../U70/README.md) |
| No live picture, no text and no stable video | U32 or its start-up memory U65, not this table |

### Checking the chip

1. Switch off, and reseat U35 and U36. They are socketed, look the same and must not be swapped.
2. If that does not help, read the chip as **ST M27C256B** and run the check. It lists the first wrong entries by bank and line. Run it in this folder:

```bash
python3 line_table.py U35.bin U36.bin
```

A good U35 has SHA-256 `b4f288329738768f3e32bbdfaa98d8cbbba832d2cb2de827c9d912239ce4f98b`. A replacement can be programmed from [the dump](../../../Firmware/FFY00/NP/FIS-B-NP-U35-V1.01-PS00024.bin).

## Open questions

| Question | What settles it |
|---|---|
| Does U32 choose the expected bank for each scan? The wires V0–V11 and MD0–MD2 are settled *[S: 51]*, only the inside of U32 is not | Logic probe on U35 pins 27, 26 and 2 (MD2, MD1, MD0). Expected: SCAN1 = 0 1 1, SCAN2 and SCAN3 = 0 0 0, SCAN4 = 0 0 1 |
| What uses banks 4, 5 and 6? | The contents of U65, or the same three pins in SCAN1 with EMP mode off and on. Expected on a JSM-5600: always 0 1 1, because its program and software have no other request. 1 0 0, 1 0 1 or 1 1 0 means one of them is in use |
| Does the table value start at DWA4? | With the power off this cannot be seen, because U32 is in between. In SCAN1, compare U36 pin 11 with DWA4 on U74 pin 18 at the start of a line: both should be high |
| Are the lines that share a row averaged, skipped, or does the last one win? The manual says averaged, but on terminus' board a logic chip [looks like it skips](../GALs/README.md#live-picture-format-v35). The simulation keeps the last one | Compare the live and saved picture of a fine horizontal pattern in SCAN4 |

## Files

| File | Contents |
|---|---|
| `line_table.py` | Check, decoder, plots and fault simulation. The plots use code from `../U63/line_table.py` |
| `line-table.csv` | All 4320 active lines, decoded |
| `line-table.png`, `u35-faults.png` | Plots |
