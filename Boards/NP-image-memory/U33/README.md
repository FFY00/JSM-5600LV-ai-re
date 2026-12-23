# NP U33 (Filipe's board): image memory line table, high byte

`FIS-B-NP-U33-V1.01-PS00023.bin`, 32 KB EPROM (M27C256B) on Filipe's NP board **PP02183-1**. SHA-256 `887ed3d9…eea201efa`.

**U33 is a lookup table, not a program. Together with [U34](../U34/README.md) it says where in image memory each scan line is stored.** U33 holds the high byte and U34 the low byte of one 16-bit number per line. This page covers the pair.

**Only for Filipe's board.** On terminus' board PP02182-3 the same job is done by [U55 and U81](../U55/README.md), with different contents.

![U34 and U33 on the board](chips.jpg)

| File | Contents |
|---|---|
| [line-table.csv](line-table.csv) | Every used table entry, decoded |
| [line_table.py](line_table.py) | Checks a dump against the rule, writes the CSV and the plots |

## Key findings

1. **Both dumps are complete and good.** One short rule rebuilds all 65,536 bytes with no difference. *[D]*
2. **The chips are really 32 KB,** so nothing was missed when reading them. *[P: M27C256B; S: 51, 27C256]*
3. **There is one table for each of five scan formats:** 0, 1, 3, 4 and 7. The other three are empty (FF). The FIS program V3.14 uses exactly these five numbers. *[D; F]*
4. **Format 4 is for photographing a frozen 640 x 480 picture.** Each stored row is read out twice, to fill the 960 lines of the photo. *[D: PC; F; the reading is I]*
5. **The table is made for one 8 MB memory chip, U37.** One table step is 128 bytes, and 65,536 steps are exactly 8 MB. *[S: 55; P; the step size is I]*
6. **A bad U33 or U34 scrambles or empties the stored image, and probably gives no error message.** *[I]*

## How far to trust each statement

| Mark | Meaning |
|---|---|
| **D** | Proven. Read from the two dumps |
| **F: address** | Proven. Read in Filipe's FIS program V3.14 (U20, U21), upper 64 KB, CPU address |
| **D: PC** | Proven. Read in the PC software 5.26, `SEM32.DLL` |
| **S: sheet** | Drawn on that schematic sheet (PDF page = sheet + 3). The drawing is for this board, PK02183 |
| **P** | Seen in the photo of Filipe's board |
| **M** | JEOL manual, scan speed table |
| **I** | Inferred. Likely, but not proven |

Nothing here has been measured on the microscope.

## Contents

![Table values for the five modes](table.png)

| Mode (A14–A12) | Scan line of the first image row | Image rows | Step | Row length | Image values | Table ends at line |
|---|---|---|---|---|---|---|
| 7 | 2 | 240 | 5 | 640 | 0–1195 | 481 |
| 0 | 4 | 480 | 5 | 640 | 0–2395 | 963 |
| 4 | 8 | 480, two lines each | 5 | 640 | 0–2395 | 1927 |
| 1 | 8 | 960 | 10 | 1280 | 0–9590 | 1927 |
| 3 | 16 | 1920 | 20 | 2560 | 0–38380 | 3855 |
| 2, 5, 6 | – | – | – | – | all FFFF | – |

```
row   = (scan line - first line) / lines per row, rounded down, never below 0
value = (row x step), lowest 16 bits
byte address in image memory = value x 128
```

*[D for lines, steps and values. Row length and byte address are I.]*

- **Lines before the image all point to row 0.** The first real line then overwrites it. *[D; the overwriting is I]*
- **The table runs on for twice the image height.** A normal scan has only a few lines more than the image (500, 1000 or 2000 in all *[M]*), so most of this part should never be used. The few extra lines would land just below the image. *[D; I]*
- **In mode 3 the count passes 65,535 at line 3293 and starts again near 0.** That is far beyond the end of a 2,000-line scan. *[D; I]*
- **Entries after the table read FFFF.** The highest one needs a scan twice as tall as any known. *[D; I]*

### Why one step is 128 bytes

| Evidence | Match |
|---|---|
| Steps of 5, 10 and 20 x 128 | 640, 1280 and 2560, the image widths |
| 65,536 steps x 128 bytes | 8 MB, exactly the size of U37, a 4M x 16 memory chip *[S: 55, drawn as 5164165; P, fitted 5165165F]* |
| The program's test pictures | 640 x 480, 1280 x 960 and 2560 x 1920, written row after row without gaps *[F: F52A2–F545A]* |

### Compared with terminus' chips (U55, U81, V1.00)

| | Filipe, U33 and U34, V1.01 | terminus, U55 and U81, V1.00 |
|---|---|---|
| Modes filled, step, row length, rows | the same | the same |
| First image line in modes 7, 0, 4, 1, 3 | **2, 4, 8, 8, 16** | 4, 8, 20, 20, 40 |
| Lines before the image | row 0 | FFFF |
| Lines after the image | continue below it | FFFF |
| Image memory | one 8 MB chip | ten 512 KB chips |

*[D; memory chips S, P]*

FFFF probably means "store nowhere" on terminus' board, because no memory chip has that number. Here FFFF is a real place, the last 128 bytes of U37. That would explain why the new table avoids it. *[I]*

**Do not fit V1.00 chips here.** The first image line would be wrong, so the picture would lose 2 to 24 lines at the top. *[I]*

## How it is wired

| Pins | Signal | Goes to |
|---|---|---|
| A0–A11 | V0–V11, scan line number | U32 pins 165, 167–176, 183 |
| A12, A13, A14 (pins 2, 26, 27) | PH MOD0, PH MOD1, PH MOD2, scan mode | U32 pins 215, 214, 213 |
| U33 D0–D7 | S8–S15 | U32 pins 192–194, 197–200, 202 |
| U34 D0–D7 | S0–S7 | U32 pins 184–191 |
| Pins 20 and 22 | Ground, so the chips are always on | |

*[S: 51]*

**Everything goes through U32,** a Xilinx XCS40. It gives the line number and the mode, reads back the table value, and makes the memory address IMA0–IMA12. That address passes through U67 to U37. *[S: 51, 55]* Everything else U32 must do is on [the logic chip page](../FIS-V3.14/8-image-logic.md). U32 probably counts the pixels along the row itself, starting from the table value. *[I]*

**When they are read:** always. The output follows the inputs, so there is a new value for each scan line. U32 probably takes it once per line. *[S: 51; I]*

**The processor cannot read these chips.** Their data lines go only to U32. Unless U32 passes the data on, the program cannot notice a fault. *[S: 51; I]*

### Who sets the mode

The program writes the format into **bits 7–5 of port 0218**. *[F: F583D–F5A2B, jump table F585E]* U32 is wired to the processor bus and drives PH MOD0–2. *[S: 51]* That it passes these three bits on unchanged is *[I]*, but hardly in doubt:

- The program only ever writes 0, 1, 3, 4 and 7, the five filled tables. If two bits were swapped, 1, 3 or 4 would hit an empty table or the wrong image size.
- The PC program uses each number for just the picture size that its table holds. *[D: PC]* For example, it sends the command for format 4 only when the frozen picture is 640 x 480.

| Format | Scan commands | Picture |
|---|---|---|
| 7 | 0, 15 | Scan 1, 320 x 240 |
| 0 | 1, 2, 9, 12, 16 | 640 x 480 |
| 1 | 3, 4, 7, 10, 13, 14 | 1280 x 960 |
| 3 | 5, 8, 11 | 2560 x 1920 |
| 4 | 6 | Photo of a frozen 640 x 480 picture |

*[F, D: PC]* Every command with its port values and use is in the [FIS V3.14 list](../FIS-V3.14/4-firmware.md#scan-modes).

**Command 6 does not write to the memory.** The PC sends it only while the picture is frozen, and nothing releases the freeze first. *[D: PC, 10018D9D, 1001A3D2]* FIS does not erase the memory either, as it does before a normal scan. *[F: F3712]* So the two lines of a row are neither averaged nor replaced. Both read the same stored row. *[I]*

### Does the live picture need U37?

**There is a direct path without it.** The tables U46 and U47 put the new picture value on the lines ID0–ID15. The display memory U58 hangs on these lines, while U37 sits behind U19. *[S: 50, 52, 54, 55]* With averaging 1 the value depends only on the new signal. *[D: PC, 1000F312]* So the live picture should survive a bad U37, U33 or U34. *[I]*

With averaging above 1 the old value is mixed in. Whether it comes from U37 or from U58 is not visible on the drawing.

## What a fault would look like

![Simulated faults](simulated-faults.png)

These pictures are **simulated** with a damaged copy of the table. *[I]*

| Fault | Effect on the stored image |
|---|---|
| U33 missing or reads all FF | No new image. Black, or the old picture stays |
| U33 D0 (S8) stuck | Bands of about 26 rows at 1280 x 960. Half are missing, the rest is shifted sideways |
| U33 D4 to D7 stuck low | **640 x 480 stays perfect.** Large images lose blocks of rows. With D6 or D7 only 2560 x 1920 is affected |
| U33 D4 to D7 stuck high | Nothing arrives at 640 x 480. With D6 or D7 nothing at 1280 x 960 either |
| An address pin A0–A11 bad | Groups of lines repeat or vanish, without a sideways shift |
| A mode pin A12–A14 bad | Wrong row length: skewed or torn picture. In modes 2, 5 and 6 no picture |
| U37 bad (not these chips) | Wrong dots or stripes in all image sizes, because it is the only image memory chip |
| U32 bad or not started | Stored **and** live image fail together |

Faults in U34 are on [its page](../U34/README.md#what-a-fault-would-look-like). The table moves whole lines only. Noise, brightness, focus and vertical stripes come from elsewhere.

**Live image good and stored image scrambled** points to U33 or U34. The live image has its own table in U35 and U36. *[I]*

### Checking and replacing

1. Power off. Note the direction of the notch, then reseat the chip. It is in a socket. *[P]*
2. Read it as **M27C256B** and check both files:

```bash
python3 line_table.py check U33.bin U34.bin
```

It lists every wrong entry with mode and line.

3. If it is bad, program a new M27C256B of 120 ns or faster with the `.bin`. The fitted chips are the 120 ns type *[P]*. Do not swap U33 and U34.

## Open questions

| Question | What settles it |
|---|---|
| Does U32 pass bits 7–5 of port 0218 on to A14–A12 unchanged? The wires from U32 to A0–A14 are settled *[S: 51]*, only the inside of U32 is not | Logic probe on U33 pins 27, 26, 2 while changing the scan. Expected: 1 1 1 in Scan1, 0 0 0 in Scan2, 0 0 1 at 1280 x 960 |
| Are the lines before and after the image really written? | Scope the write signal of U37 (pin 13) during those lines |
| Does averaging take the old value from U37 or from U58? | Set averaging above 1 with U33 and U34 removed (power off to pull them), and see whether the live picture still averages |
| Why does the table run to twice the height? | Unknown. It may only be a safety margin |

## How this was checked

- `line_table.py check` compares both dumps with the rule. A stuck address or data line, or a half-empty read, would show up as differences.
- Only one read of each chip exists. The exact match makes a second one unnecessary.
- The scan routine and the test picture routine of V3.14 were read by hand, and later [run in an emulator](../FIS-V3.14/listings/emulator-runs.txt) with every scan command.
- The memory size of U37 is from [copies of its data sheet](https://dtsheet.com/model/1920862).
