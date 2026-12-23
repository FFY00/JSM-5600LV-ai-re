# NP U55: image memory line table, high byte

`FIS-B-NP-U55-V1.00-PS00023.bin`, 32 KB EPROM on the FIS B. (frame store) board. SHA-256 `b6f4bbee…e975038de`.

**U55 is a lookup table, not a program. Together with [U81](../U81/README.md) it says where in image memory each scan line is stored.** U55 holds the high byte and U81 the low byte of one 16-bit number per line. This page covers the pair and what is specific to U55.

| File | Contents |
|---|---|
| [line-table.csv](line-table.csv) | All 4,560 programmed lines, decoded |
| [np_line_table.py](np_line_table.py) | Rebuilds both chips from the rules below, writes the CSV and the plots |

## Key findings

1. **All 32,768 words of the pair are explained.** A short set of rules rebuilds both chips byte for byte. There is no program code, text, checksum or version number in either. *[D: `np_line_table.py check`]*
2. **The top 3 address bits pick one of 8 scan modes, the lower 12 are the scan line number.** Five modes are filled: 0, 1, 3, 4 and 7. *[D; S: sheet 51, on the redesigned board]*
3. **One table step is 128 bytes of image memory**, so rows are 640, 1280 or 2560 bytes long and follow each other without gaps. *[I, from four independent matches, see below]*
4. **The top 4 bits, which are the top half of U55, pick one of the 10 memory chips.** *[I; the decoding itself is in the logic chips, D: PA00472–474]*
5. **640 x 480 images use only the first memory chip.** 1280 x 960 uses three and 2560 x 1920 uses all ten. A fault that shows only at high resolution therefore points at the memory chips or at U55, not at the camera chain. *[I]*

## How far to trust each statement

| Mark | Meaning |
|---|---|
| **D** | Proven. Read from the chip dumps |
| **F: address** | Proven. Read in the FIS CPU program (NM U28/U31, V1.32). Physical address, with the joined 128 KB image at E0000 |
| **S: sheet** | Drawn on that schematic sheet (PDF page = sheet + 3). **For this board it shows a later version**, see below |
| **P** | Seen in the board photo `NP.jpg` |
| **M** | JEOL manual |
| **I** | Inferred. Likely, but not proven |

Nothing here has been measured on the microscope.

**The schematic is not of this board.** Sheets 49–56 are drawing PK02183, dated 2000-05-30, where large programmable chips do most of the work. The board in the machine is PP02182-3, built from GALs and 74-series logic. The part numbers do not carry over: U55 on the drawing is an analog switch. The equivalent of this pair is **U33 (high) and U34 (low)** on sheet 51.

## Contents

![Table values for the five modes](table.png)

| Mode (A14–A12) | ROM addresses used | Blank lines first | Image lines | Step | Row length | Values | Memory chips |
|---|---|---|---|---|---|---|---|
| 0 | 0008–01E7 | 8 | 480 | 5 | 640 | 0–2395 | 0 |
| 1 | 1014–13D3 | 20 | 960 | 10 | 1280 | 0–9590 | 0–2 |
| 3 | 3028–37A7 | 40 | 1920 | 20 | 2560 | 0–38380 | 0–9 |
| 4 | 4014–43D3 | 20 | 960, two per row | 5 | 640 | 0–2395 | 0 |
| 7 | 7004–70F3 | 4 | 240 | 5 | 640 | 0–1195 | 0 |
| 2, 5, 6 | none | – | – | – | – | all FFFF | – |

*[D for the first five columns and the values. Row length and memory chips are I.]*

- **Value** = image row x step. **Byte address** = value x 128. **Memory chip** = value ÷ 4096, rounded down.
- **Lines before and after the image read FFFF**, which selects chip number 15. There are only 10 memory chips, and the logic chips decode number 15 to outputs of its own, not shared with any of the ten. So FFFF looks like "store nowhere". *[D: PA00473, PA00474; I]*
- **7F80–7FFF is leftover data.** It is zero except 004D at 7FC8 and 0001 at 7FCA. It would need line 3968 or later in mode 7, a mode with about 250 lines, so it is never used. *[D; I]*

### U55 on its own

![U55 bytes at the start of mode 1](u55-bytes.png)

U55 climbs by one roughly every 51 lines in modes 0 and 7, 102 in mode 4, 26 in mode 1 and 13 in mode 3. The largest value is 95 (hex). Any other value below FF means a bad read. *[D]*

### Why one step is 128 bytes

| Evidence | Match |
|---|---|
| Steps of 5, 10 and 20 x 128 | 640, 1280 and 2560, the image widths in the manuals *[M: manual PDF p. 23; MP-65270 p. 1]* |
| Largest image: 38,400 steps x 128 | 4,915,200 bytes = 2560 x 1920 |
| Ten TMS45160 memory chips of 512 KB *[P]* | 4096 steps each, so the top 4 bits count 0 to 9 exactly |
| The CPU clears 2, 5 or 19 banks of 256 KB before a 640, 1280 or 2560 scan *[F: F39E1–F3A1C, F6A75]* | Each is the smallest number of banks that holds the image |

The CPU's own test pattern also writes 640 x 480, 1280 x 960 and 2560 x 1920 pictures as rows with no gaps *[F: F6383–F653B]*.

## What selects the mode

The FIS CPU writes the mode into **bits 7–5 of I/O port 0218**, from the routine at F68DA. It takes a scan command from 0 to 13. *[F: F68DA, jump table F68F5]*

The link from those bits to A14–A12 is inferred. The only values the program ever writes are 0, 1, 3, 4 and 7, which are exactly the five modes filled in the chips. *[F, D; I]*

| Mode | Commands | Picture |
|---|---|---|
| 7 | 0 | Scan 1, 320 x 240 |
| 0 | 1, 2, 9, 12 | 640 x 480 |
| 1 | 3, 4, 7, 10, 13 | 1280 x 960 |
| 3 | 5, 8, 11 | 2560 x 1920 |
| 4 | 6 | Photo of a frozen 640 x 480 picture, two photo lines for each stored row |

*[Commands F: F68DA. Use: PC software 5.26, `SEM32.DLL`, which is newer than this firmware]* All commands with their port values are in the [FIS V1.32 list](../../NM-image-processor/FIS-V1.32/4-firmware.md#scan-modes). Port 216 has a second set of values for 60 Hz mains. *[F: F6B21, set by bus message 57]*

**In mode 4 the two lines are neither averaged nor replaced.** The PC sends command 6 only while the picture is frozen, and FIS does not erase the memory first. *[SEM32 10018D9D, 1001A3D2; F: F397E]* So each stored row is only read, twice. *[I]*

**The line counts fit the manual's scan times.** Frame time ÷ line time gives 250, 500, 1000 and 2000 lines. The tables use 240, 480, 960 and 1920 of them and leave 4, 8, 20 and 40 blank at the start. *[M: manual PDF p. 23, MP-65270 p. 1]*

## How it is wired

| Pins | Signal on the redesigned board, sheet 51 |
|---|---|
| A0–A11 | V0–V11, the scan line counter |
| A12, A13, A14 (pins 2, 26, 27) | PH MOD0, PH MOD1, PH MOD2 |
| D0–D7 | S8–S15 for the high chip (U33), S0–S7 for the low chip (U34) |
| /CE, /OE (pins 20, 22) | Ground, so always on |

On the real board, U55 and U81 sit next to six 74F163A counters (U78–U80, U85–U87) and six 74F257 selectors (U57–U59, U70–U72), beside the ten memory chips *[P]*. The likely path is: table value loads the counters at the start of a line, the counters step along the row, and the selectors feed the address to the memory in two halves *[I]*.

Six GALs decode a 4-bit memory chip number, each giving two active-low outputs per chip *[D]*:

| Chip number | First set (number on pins 4–7, pin 4 lowest) | Second set (number on pins 5–8, pin 5 lowest) |
|---|---|---|
| 0–3 | U83 (PA00472) | V15 (PA00462) |
| 4–6 | V4 (PA00473) | V24 (PA00464) |
| 7 | V32 (PA00474) | V24 (PA00464) |
| 8–9 | V32 (PA00474) | V30 (PA00466) |
| 10–14 | V4 pin 15, one shared output | none |
| 15 | V4 pin 14 and V32 pin 12 | none |

The second set can also switch all ten chips on together. Both sets make column strobes with the same timing, steps 4 to 7 of an access, and in a refresh both switch all chips on. *[D: [groups.py](../GALs/groups.py)]* The row strobe comes from V1 pin 18, U99 pin 13 and V2 pin 17. So the two sets look like two drivers for the same 20 lines: **the first for the processor** (number from port 100, bits 1 to 4), **the second for the scan** (number from this table). *[I, strong; [reasons](../GALs/README.md#which-chip-number-is-which-memory-chip)]* The first set stands beside the memory chips *[P]*.

Number 14 (V4 pin 15) selects the text memory and 15 (V4 pin 14, V32 pin 12) the mixing table. That follows from the port 100 values 9D, 1E and 1F. *[I]*

**The other pair, U63/U64, is not a copy.** It has the same layout but steps of 20 for 640 pixels and puts odd and even lines in separate halves, which fits the interlaced TV picture memory. This pair serves the full-size image memory *[D; I]*. The names S and DWALD on sheet 51 are assigned to the two pairs on that basis, not from a trace.

## What a fault would look like

![Simulated faults](simulated-faults.png)

These pictures are **simulated** by running a test picture through a damaged copy of the table. *[I]*

| Fault | Effect on the stored image |
|---|---|
| U55 missing or reads all FF | Nothing is stored. The image stays black or keeps the old picture |
| U55 data bit 0 stuck | Bands about 26 rows high at 1280 x 960. Half are missing, and the rest is shifted sideways |
| U55 data bit 4, 5, 6 or 7 stuck high | Lines go to the wrong memory chip or to none, even at 640 x 480 |
| U55 data bit 4 or 5 stuck low | 640 x 480 is perfect. Large images lose and overwrite blocks of rows |
| An address pin A0–A11 bad | Groups of lines repeat or vanish, but do not shift sideways |
| A mode pin A12–A14 bad | Wrong row length: the picture is skewed or torn, or nothing is stored in modes 2, 5 and 6 |
| One memory chip bad (not this EPROM) | One solid band: about 410 rows at 1280 x 960, 205 rows at 2560 x 1920. At 640 x 480 the whole picture if it is the first chip, otherwise nothing |

The table only affects **rows**. Noise, wrong brightness, focus trouble or vertical stripes come from elsewhere.

**Live picture good, frozen or saved image bad?** That may point at this pair, because the TV picture has its own table. It depends on whether the live picture passes through image memory, which is an open question.

### Checking and replacing the chip

1. With power off, reseat U55. It is in a socket *[P]*.
2. Read it in a programmer as a 27C256 (the fitted part is AMD, 120 ns *[P]*) and compare it with the dump here. The simplest check is the SHA-256.
3. A new 27C256 of 120 ns or faster can be programmed directly from the `.bin`. Do not swap U55 and U81.

## Open questions

| Question | What settles it |
|---|---|
| Do bits 7–5 of port 0218 drive A14–A12? Sheet 51 shows another board, so it is only a hint here | Logic probe on U55 pins 27, 26 and 2 while changing scan mode. Expect low-low-low in Scan2, low-low-high at 1280 x 960 and all high in Scan1 |
| Is this the S pair of sheet 51? | Power off, continuity from U55 and U81 data pins to the inputs of U78–U80 and U85–U87 |
| Do the top 4 bits reach GALs V15, V24 and V30? | Power off, continuity from U55 pins 16–19 towards the counters, and from the counters to pins 5–8 of those GALs |
| Does anything get stored on FFFF lines? At the start of the line nothing: FFFF is chip number 15, and V15, V24 and V30 have no output for it *[D]*. But the counters could carry over from FFFF to 0000 during the line, and then chip 0 would be selected | Scope V15 pins 18 and 19 during the blank lines. They should stay high, apart from refresh |
| Scan1 is 320 pixels wide, but its rows are 640 bytes apart. What is in the other half? V1.32 does not erase the memory before Scan1, so probably remains of the last picture *[F: F397E; I]* | Dump image memory after a Scan1 freeze |
| Does the live picture pass through image memory? On Filipe's newer board there is a [path without it](../U33/README.md#does-the-live-picture-need-u37), at least without averaging | Pull U55 with power off, then see whether the live picture survives |

## How this was checked

- The rules in `np_line_table.py` rebuild all 65,536 bytes of the two chips with no differences.
- The memory chip decoding was worked out by evaluating the GAL equations from [`galdis.py`](../../../Tools/galdis.py) for all 16 inputs.
- The CPU program was read by hand around the addresses quoted, and later [run in an emulator](../../NM-image-processor/FIS-V1.32/listings/emulator-runs.txt) with every scan command.
