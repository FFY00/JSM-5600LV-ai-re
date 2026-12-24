# NP board: 38 GALs (image system)

> **Only for terminus' NP board, PP02182-3.** Filipe's NP board (PP02183-1) has [no GALs](../README.md#two-different-np-boards). None of the chip numbers, pins or test points here exist on it. [What does carry over](#what-this-means-for-filipes-board).

The NP board digitises the image, stores it, and produces the live picture. The CPU on the [NM board](../../NM-image-processor/GALs/README.md) controls it.

**There is no schematic of this board.** Pin names are used only where the logic, the CPU program, the data chips or known timing standards identify them. All other pins keep their numbers (`p7`). Marks are explained in the [index](../../GALs.md#how-far-to-trust-each-statement).

Full equations: [equations.txt](equations.txt). Pin names: [pins.json](pins.json). Chips run together: [`groups.py`](groups.py).

| Group | Chips | Confidence in the role |
|---|---|---|
| [CPU port decoders](#cpu-ports) | U74, U75 | High, matches the CPU program |
| [Image memory](#image-memory) | U83, V4, V32, V15, V24, V30, V1, V2, U99, U96 | High for the cycle and the select, medium for the wiring |
| [TV timing](#tv-timing) | V14, V21, V23, V27, V29, V13, U2 | High, together they make a standard TV signal |
| [Scan lines](#scan-lines-v44) | V44 | High, matches four data tables |
| [Scan speed](#scan-speed-v42) | V42 | High for the divider, medium for the pins |
| [Live picture format](#live-picture-format-v35) | V35 | Medium |
| [Other sequencers and gates](#other-chips) | the remaining 16 | Low: logic known, purpose mostly a guess |

## CPU ports

| Port | Direction | Chip, pin | Use |
|---|---|---|---|
| 210 | write | U74-18 | Low 4 bits and bit 7 set by separate routines *[F: F6A2F, F6A50]* |
| 212, 214 | write | U74-13, U74-14 | Registers |
| 216 | write | U74-17 | Scan timing, one value per scan command *[F: F68DA]* |
| 218 | write | U74-19 | Bits 7–5 = image memory mode. The rest are single switches *[F: F6843–F6A16]* |
| 21A | write | U74-12 | Register |
| 21C, 21E | write | U75-14, U75-13 | Registers |
| 220–22F | write, read | U75-17, U75-18 | Display DAC. The program uses 220, 222, 224, 228 and 22A |

U74 and U75 also need two select inputs high (pins 8 and 11), and U75 needs pin 19 low. Their source is not known. A dead U74 gives a live CPU with an image system that ignores every setting.

## Image memory

The board has ten DRAM chips of 512 KB. *[P]* One access takes 8 steps of the 24.192 MHz crystal, **330.7 ns**. *[calculated]* Filipe's newer board has a signal named `330NS` (sheet 56), which fits. The step number is on pins 1–3. *[D; bit order I]*

`python3 groups.py memory` prints the cycle (L = active):

| Signal | Pins | Access | Refresh |
|---|---|---|---|
| Row strobe (RAS) | V1-18, U99-13, V2-17 | steps 2–7 | steps 2–7 |
| Row/column address switch | U99-14 | steps 3–7 | steps 3–7 |
| Column strobe (CAS) | V1-16, V1-17, and through the select chips below | **steps 4–7, one memory chip** | **steps 1–6, all ten chips** |

This is the usual DRAM order: row, switch, column. In a refresh the column strobe comes first, which is the standard "CAS before RAS" refresh. *[D; names I, strong]* **Refresh needs no address, so stored images decay in seconds if it stops.**

### Which chip number is which memory chip

Two groups of three GALs can drive the 20 column strobes, two per memory chip. **Each group can switch its outputs off (pin 11), so they probably share the same 20 lines and take turns.** *[D; I, strong]*

| Chip number | Group A | Group B |
|---|---|---|
| 0 | U83-18, U83-15 | V15-18, V15-19 |
| 1 | U83-19, U83-14 | V15-16, V15-17 |
| 2 | U83-12, U83-13 | V15-14, V15-15 |
| 3 | U83-17, U83-16 | V15-12, V15-13 |
| 4 | V4-12, V4-13 | V24-12, V24-13 |
| 5 | V4-17, V4-16 | V24-14, V24-15 |
| 6 | V4-18, V4-19 | V24-18, V24-19 |
| 7 | V32-17, V32-16 | V24-16, V24-17 |
| 8 | V32-19, V32-18 | V30-14, V30-15 |
| 9 | V32-14, V32-15 | V30-12, V30-13 |
| 10–14 (only 14 is used) | V4-15: text memory | none |
| 15 | V4-14 and V32-12: look-up tables | **none, so nothing is stored** |

| | Group A: U83, V4, V32 | Group B: V15, V24, V30 |
|---|---|---|
| Works for | The processor *[I]* | The scan and the photo read-out *[I]* |
| Chip number from | Port 100, bits 1–4 | [Line table U55](../U55/README.md), top 4 bits |
| Number enters on | pins 4–7 (pin 4 lowest) | pins 5–8 (pin 5 lowest) |
| Byte choice | Yes, pins 1 and 2 | No, always both bytes |
| Refresh | Pin 8 low | Pin 9 low |

**Why these assignments fit** *[D, F; I]*

- The program writes 00–13, 1E, 1F, 80 and 9D to port 100. Bits 1–4 of 00–13 are 0 to 9: the ten memory chips, with bit 0 as the upper half of a chip.
- 1E and 1F give number 15 and select the look-up tables. 9D gives number 14 and selects the text memory. Group A has an output for exactly these two numbers, and group B has not.
- With 80 the number is 0, so bit 7 must block the memory by another way, probably pin 11 or the strobes.
- The line table reads FFFF outside the picture. That is number 15, and group B has no output for it.

V1, U99 and V2 make the strobes and can each switch off three outputs with the same timing. They look like three users of the memory taking turns. V1 can pick one byte (pins 6 and 7), as a processor needs. *[D; I]* U96-19 is low in every refresh step except the last, so it is the best candidate for pin 8 of group A. *[I]*

**To find a bad memory chip:** take the band that is wrong in the stored image, work out its chip number from the [line table](../U55/line-table.csv), and probe both pin pairs in that row. If they pulse, suspect the DRAM.

## TV timing

These chips are fed by binary counters. I found which pin carries which counter bit by requiring that the outputs form unbroken ranges, then compared the ranges with TV timing. [`ranges.py`](ranges.py) prints them again. *[D; bit order I]*

**The 24.192 MHz crystal gives a 525-line, 60 Hz picture:**

| Quantity | Calculation | Result |
|---|---|---|
| Line | 24.192 MHz ÷ 1536 | 15.75 kHz, 63.5 µs |
| Frame | 15.75 kHz ÷ 525 | 30.0 Hz, two interlaced fields at 60.0 Hz |

This fixed timing does not depend on the local mains frequency.

**Along a line** (V29 and V23 count 0–1535 at 24.192 MHz, V14 counts 0–383 at a quarter of that):

| Output | Active counts | Meaning |
|---|---|---|
| V29-16, inverse on V29-15 | 1320–1535 and 0–39 | Horizontal blanking, 10.6 µs. V29-15 opens 4 counts earlier at the start of a line |
| V29-14 | 32–39, then every 256, five times | Starts each block of 256 counts in the visible 1280. Probably reloads the video memory's output register *[I]* |
| V23-15 | 192–255 of each block | Prepares the next block *[I]* |
| V29-18 | low at 1535 | End of line, resets the counter |
| V29-17 | 0–33 and 768–801 | Twice per line, at each half line |
| V14-17 | 340–368 | Horizontal sync, 4.8 µs |
| V14-15, V14-16 | 152–167, 344–359 | Equalising pulses, 2.6 µs, half a line apart |
| V14-13, V14-14 | 120–151, 312–343 | Gaps in the vertical sync, 5.3 µs, half a line apart |
| V23-17 | 1376–1535 | From inside blanking to the end of the line |

The two counters agree: blanking starts at 330 on V14's scale, sync follows at 340, a gap of 1.7 µs. The TV standard asks for about 1.5 µs. This check does not depend on how I ordered the bits, so I trust the result.

**Down a frame** (V21 and V27 count quarter lines, 2100 per frame):

| Output | Active counts | Meaning |
|---|---|---|
| V27-17 | 960–1051 | Vertical blanking, first field, 23 lines |
| V27-16 | 2010–2099 | Vertical blanking, second field, 22.5 lines. Pin 18 can force it on |
| V21-15, V21-16 | 969–1004, 2019–2054 | The 9 lines with equalising and sync pulses |
| V21-13, V21-14 | 981–992, 2031–2042 | Vertical sync, 3 lines |
| V27-14 | low at 1, 2098 and 2099 | Around the restart of the frame |

The two fields are exactly 1050 counts (262.5 lines) apart, and 240 lines per field are visible: 480 in total, as the display needs.

### The five chips together make a standard TV signal

V13 fits as the chip that joins V14 and V21, and U2-15 as the last step. *[I]* I ran all of them together for one whole frame (`python3 groups.py tv`):

| Part of the picture | Result | RS-170 standard |
|---|---|---|
| Normal lines | one 4.79 µs pulse per line | 4.7 µs |
| Before vertical sync | 6 pulses of 2.65 µs | 6 of 2.3 µs |
| Vertical sync | 6 pulses of 26.5 µs | 6 of 27.1 µs |
| After vertical sync | 6 pulses of 2.65 µs | 6 of 2.3 µs |
| Fields | second one shifted by half a line | the same |

This would not come out by chance, so the counter bit order and the job of V13 are now nearly certain. For U2 there is one rival with the same logic, U96-18.

| V13 pin | Meaning |
|---|---|
| 14 | Line sync outside the 9 special lines |
| 16 | Equalising pulses |
| 15 | Gaps inside the vertical sync |
| 18 | Vertical sync |
| 17 | Low if pin 11 or 12 is high. Probably the blanking for the display DAC: pin 11 or 12 from V27-16 and V29-16 *[I]* |

V27-18 is an extra input that forces V27-16 high. It probably receives V27-17, so that V27-16 is the blanking of both fields. *[I]*

**What to measure with a scope:**

| Point | Healthy | If not |
|---|---|---|
| V29 pin 16 | 15.75 kHz, high about 17% of the time | No signal: crystal or line counter |
| V14 pin 17 | 15.75 kHz, 4.8 µs pulses | Picture torn or slanted |
| V21 pin 13 | 30 Hz, 190 µs pulse | Picture rolls |
| U2 pin 15 | Complete sync, normally high *[I]* | Picture without sync, while V14 and V21 are good: V13 or U2 |
| V27 pin 17 | 30 Hz, 1.46 ms pulse | Missing or shifted picture area |

## Scan lines (V44)

**V44 watches the scan line counter and marks fixed lines of each frame.** Its input order was unknown. I tried all 362,880 orders against the start and end lines in the [display line table](../U63/README.md). Only two fit. In one of them pin 12 would be bit 1 of the count and by pure chance 0 in every line that matters, so I use the other. *[D, I]* `python3 groups.py frame` prints it:

| Format | Picture gate | Half frame, pin 17 | Return, pin 16 | Pin 15 | Picture in U63 |
|---|---|---|---|---|---|
| 240 | 0 to 240 | 120 | 248 | 240 | 4–243 |
| 480 | 8 to 488 | 248 | 496 | 496 | 8–487 |
| 960 | 16 to 976 | 496 | 992 | 0 | 20–979 |
| 1920 | 40 to 1960 | 1000 | **1992** | 0 | 40–1959 |

- V44 sees steps of 8 lines, so each mark lasts 8 lines.
- **The gate is exactly 240, 480, 960 and 1920 lines long** (pin 14, and pin 18 for 480 lines).
- **1992 is also the fixed value in terminus' scan generator** for [DIP switch S1](../../CH-scan-generator/GALs/README.md#vertical-position-u34-u35) position 1. I did not use this value in the search, so it is an independent confirmation.
- The format comes from port 216: pin 9 = bit 1, pin 1 = bit 0, pin 11 = bit 3 or 2. *[I, strong]*
- What pins 13, 15 and 17 are used for is not known.

## Scan speed (V42)

V42 resets a divider at one of four counts. With V34 (74HC4040) dividing 3.024 MHz, which is the crystal ÷ 8, the slow scans come out right: *[D; I]*

| Port 216 | Scan | Divided by | Result | Time per line *[M]* | Counts per line |
|---|---|---|---|---|---|
| 51, 52 | 10 s and 20 s | 28 | 108 kHz | 20 ms | 2160 |
| 9A, EB | 80 s, and 160 s with 1920 lines | 112 | 27 kHz | 80 ms | 2160 |
| E2 | 160 s with 960 lines | 224 | 13.5 kHz | 160 ms | 2160 |

- The **ratio** 1 : 4 : 8 follows from the logic if pins 8 to 1 run from the lowest to the highest bit. The opposite direction cannot give it. The 3.024 MHz is inferred.
- Pin 19 must be bit 7 of port 216, inverted. I tried every direct and inverted port bit, and only this one fits all slow scans. For pins 12 and 13 several fit.
- The fourth step (÷ 7) is for faster scans. Whether Scan 1 and 2 use it is not known.
- With 60 Hz mains the line is 16.7 or 66.7 ms, or 1800 counts. The clock does not change, so the line must be ended by the mains signal. *[I]*

## Live picture format (V35)

V35 pins 15 and 16 are the best candidate for the bank select (A13, A12) of the [U63/U64 display line table](../U63/README.md):

| Lines | p4 | p9 | p1 | Pins 15, 16 | Bank needed |
|---|---|---|---|---|---|
| 240 | 1 | – | – | 1 1 | 3 |
| 480 | 0 | 0 | – | 0 0 | 0 |
| 960 | 0 | 1 | 0 | 0 1 | 1 |
| 1920 | 0 | 1 | 1 | 1 0 | 2 |

*[D for the logic, I for the wiring]*

- p9 and p1 are bits 1 and 0 of port 216. V44, the next chip on the board, uses the same two pins for the same two bits, which makes this much more likely than before.
- p4 can simply be **bit 7 of port 218**. It is 1 for every 240-line scan. It is also 1 for command 6, the photo of a frozen picture, but then the live picture is not written. *[F; I]*
- **A finer scan is probably thinned out for the live picture, not averaged.** Pins 14, 17 and 18 pass p5 as follows: *[D for the logic, I for the meaning]*

| Lines | Passed when | One pixel out of | Size of the scan against the 640 × 480 live picture |
|---|---|---|---|
| 240, 480 | always | 1 | the same width |
| 960 | p2 low, p12 and p19 at one value | 2 × 2 | twice as wide and high |
| 1920 | p2 low, p12, p19, p3 and p8 at one value | 4 × 4 | four times as wide and high |

If p2 is an enable and the other pins are the lowest pixel and line bits, the numbers fit exactly. JEOL's MP-65270 manual calls the 2560 × 1920 display "averaged" *[M]*, which does not fit a gate that skips. To see which is true, compare the live and the saved image of a fine pattern in SCAN4.

## Other chips

The logic is certain, the purpose is not. Neighbours are from the photo. *[D, P; purpose I]*

| Chip | Part | What the logic does | Likely purpose |
|---|---|---|---|
| U1 | PA00438 | Four outputs decode p2–p5, p8, p11 while p1 is high. Pins 12 and 19 choose between p1 and p6 or p7, using p9. Pin 14 is always high | Sequencer for display or text memory |
| U2 | PA00441 | Pin 15 as above. Pin 14 = p9 and p11 both low. Pin 19 = p7 unless p8 and p9 are both high | Sync, and gates for its neighbours |
| U22 | PA00457 | Two pairs of active-low strobes, enabled by p1. Pins 17 and 18 = p6 and p7 | Video memory U38: write strobes, one per byte |
| U32 | PA00458 | All outputs recognise **count 59 of 64** (pin 17: 58 and 59) | Video memory: loads its output register just before the next block |
| V62 | PA00471 | Pin 15 = **count 59**, pins 14 and 16 = count 63 | End of a block of 64 |
| V39 | PA00467 | Pin 18 = count 63. Pin 15 = p7, inverted while p8, p9 and p12 are all low | Carry of the 6-bit counter |
| V40, V49, V55 | PA00468A, 469, 470A | State decodes. V40 has separate outputs for p6 low and high. p11 and p12 both low force most outputs | Cycles of the video memory, with two requests on p11 and p12 |
| U29 | PA00442 | AND gates and inverters on p1–p3 | Data path strobes, next to HC574 latches |
| U31 | PA00447 | Pins 14 and 17 = p1 and p7 | Printer buffers or SRAM U41 |
| U84 | PA00437 | Three gated selectors, two buffers | A/D converter and averaging clocks |
| V25 | PA00439 | Two flip-flops clocked by p1. **Pins 16 and 18 = p2 and p3, inverted when p7 is high** | Cursor lines from the comparators V7–V10 next to it (ports 212–21E) |
| V26 | PA00443 | Gates enabled while p1 and p2 are low, with a choice by p6, p8, p12 and p19 | Kind of cursor (port 21A), or clock gating |
| V37 | PA00455 | Pin 14 = inverse of p8, or of p5 if p2 or p9 is high. Two state decodes | TV timing |
| V46 | PA00456 | Recognises single counts, [see below](#v46) | Sequence along a scan line |
| V51 | PA00446 | Six mode inputs choose which of p3–p8 reach five outputs | Picks the right pulses for each scan mode |

Count 59 appears in two chips far apart, with the pins in the same natural order. That confirms the bit order for both. *[D]*

### V46

V46 has the same style as V44 but 12 counter inputs in natural order. If pins 1–9, 12 and 19 are the bits 1 to 1024, it marks these counts: *[D; order I]*

| Pin | Counts |
|---|---|
| 13 | 404 |
| 14 (low) | 1176, 1178, 1721, 2019, and with pin 11 high 2608, 2658 |
| 15 | 384, 404, 519, 599, 896, 936, 1027, 1047 |
| 16 | 406, 557, 858 |
| 17 | 142, 276, 537, 818 |
| 18 | 0, 2, 512, 514 (pins 2 and 12 are ignored) |

Pins 13 and 15 to 18 ignore pin 11, so their marks repeat 2048 counts later.

- **Many marks are 20, 40 or 80 counts apart**, for example 384–404, 537–557, 818–858 and 519–599. That supports the order, because it would be odd by chance. They look like pulses of fixed length for several scan modes.
- 1721 and 2019 lie just before 1800 and 2160, the counts of one line at 60 and 50 Hz. They may open the gate for the mains signal. *[I, weak]*
- Pins 11 and 12 may be mode inputs instead of counter bits. Which mark belongs to which scan is therefore open.

## If a chip fails *[I]*

| Symptom | Look at |
|---|---|
| No live picture and no sync | V29, V14, V21, V13, U2, then the crystal |
| Picture present but rolling or torn | V21, V27, or V14, V29 |
| Vertical stripes or repeats every fifth of the picture width | V29-14, V23-15, U32 |
| Bad horizontal bands in stored images, live picture good | The chip number table above |
| Bands bad in scanned images, but pictures sent from the PC are good | Group B: V15, V24, V30 |
| Pictures sent from the PC bad, scanned photos good on paper | Group A: U83, V4, V32, V1 |
| No text, or wrong colours or contrast in the live picture | V4-15 (text) or V4-14 and V32-12 (tables), if they never go low while the program writes |
| Everything stored decays in seconds | Refresh: V1, U96, and pin 9 of V15, V24, V30 |
| Frame too short, too long or never restarts | V44 |
| One scan speed bad, others good | V42, V46, V51 |
| Slow scans all bad, fast scans good | V42, V34 |
| Live picture torn or squashed only for photo scans | V35 |
| Cursor missing, picture good | V25, V26, V7–V10 |
| Settings from the PC ignored | U74, U75 |
| Noise or a wrong picture only on new images | U84 and the A/D converter |

All 38 chips are in sockets *[P]*. A contact problem is more likely than a failed GAL, so reseat them with the power off before anything else. To replace one, see [Replacing a GAL](../../GALs.md#replacing-a-gal).

## What this means for Filipe's board

PP02183-1 does the same work in three programmable chips. **Nobody has read them, and terminus' files cannot replace them.** Their wiring and the terminus logic show what they must do: *[S: 49–56; the split is I]*

| Filipe's chip | Contents in | Must do | terminus' GALs with that job |
|---|---|---|---|
| **U19**, XCS40 | U29, label 10000B, XC17S40 | Processor memory and port select, waiting for the image system, access to image memory, text memory U69 and tables U46 and U47, picture data from the A/D converter | NM: U10, U14, U17, U18, U22, U25, U26. NP: U83, V4, V32, V1, U75, U84 |
| **U32**, XCS40 | U65, label 10002A, XC17S40 | Ports 210–21E, scan line and speed counters, both line tables, scan signals to CH, TV timing and sync, text and cursor timing, live picture memory U58, image memory during a scan | V42, V44, V46, V51, V35, V14, V21, V23, V27, V29, V13, U2, U1, U74, V15, V24, V30 and others |
| **U67**, XC95144XL | itself, label 10003A | **Only pass signals on, and change their level from 5 V to 3.3 V** | none |

**U19 and U32 share the image memory lines** IMA0–12, IRAS, IWE, IRD and CAS0 H/L. They must take turns, like groups A and B above. *[S: 50, 51; I]*

### U67 could be written again from the drawing

On sheet 55 every input of U67 has a partner with the same name and `OUT`: 13 address lines, IWE, IRD, IRAS and two CAS lines. The 16 data lines DR0–15 have partners `DR0 O` to `DR15 O`. The memory U37 behind it runs on 3.3 V. **So U67 is a level converter, with nothing secret in it.** *[S: 55; I, strong]* The data direction must follow IRD or IWE. Not known: whether it also uses the clock FIS CLK, to delay signals. That clock is wired to pin 38, one of the chip's own clock inputs (GCK3), so it may well.

### Save U29 and U65 while they work

- They are the start-up memories of U19 and U32. **Without a copy, a failure of either one means a new NP board.**
- They were promised to last 20 years and are older than that. Neither they nor the logic chips are made any more.
- **They are 8-pin DIP chips in sockets.** *[P; pin spacing measured in the photo]* If one is soldered after all, do not unsolder it: record it instead, see below. **[Read them with an Arduino](../U29-U65/README.md).** An ordinary programmer such as the TL866II Plus, T48 or T56 cannot.
- **They can also be recorded in the machine,** with a logic analyser on pin rows NP30 (U29) and NP31 (U65). Every power-on sends the whole contents over them. *[S: 50, 51; I]*
- With a copy, an AT17LV010, which is still made, should be able to replace either one. *[I]* **Its reset setting must be changed first:** [how](../../../Research/logic-chips.md#replacing-u29-or-u65-with-a-copy).
- U67 is read through connector NP32 (JTAG), if it is not protected. *[S: 55]*

**A program tells whether a copy is right to the last bit:** [check_copy.py](../U29-U65/README.md#is-the-copy-good). Pins and settings: [Copying U29, U65 and U67](../../../Research/logic-chips.md#copying-u29-u65-and-u67).

**What carries over:** the picture formats, the scan times, the TV standard and the order of the memory signals. The frame counts do not: Filipe's [line tables](../U33/README.md) start at half the line numbers.

- **For bands or a scrambled picture on Filipe's board** go to [U33/U34](../U33/README.md) (stored) and [U35/U36](../U35/README.md) (live).

## Open questions

| Question | What settles it |
|---|---|
| Do groups A and B share the same 20 lines? | Power off, continuity from U83-18 to V15-18 or V15-19, and U83-15 to the other one |
| Do V35 pins 15 and 16 select the U63/U64 bank? | Power off, continuity from V35 pins 16 and 15 to U63 pins 2 and 26, and V35-1 to V44-1, V35-9 to V44-9 |
| Is the order of V44's inputs right? | Continuity from V44 pin 5 to U63 pin 7 (line bit 3) and pin 12 to U63 pin 23 (bit 11) |
| Does U2-15 or U96-18 make the sync? | Continuity from V13 pins 14, 15, 16 and 18 to U2 pins 3, 4, 5 and 9 |
| Which mark of V46 belongs to which scan? | Scope V46 pins 14 to 17 in each scan mode |
| How does the text from U50 reach the display DAC? The fuse maps do not show it | Continuity from the serial output of U50 to a GAL or to the DAC's overlay inputs |
| Which line enables U74 and U75? One of pins 8 and 11 is probably IO_2xx from NM-U25, the other blocks DMA | Continuity from pins 8 and 11 to connector NP1 |
| Is the TV timing right? | Scope the points above |

## How this was checked

- **Logic:** [`galcheck.py`](../../../Tools/README.md) compares every equation with a second model of the chip for all input combinations.
- **Groups:** [`groups.py`](groups.py) runs the dumps together and prints what it assumes.
- **Limits:** a good fit shows that a wiring is possible and likely. Only continuity or a scope proves it. Nothing here has been measured.
