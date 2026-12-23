# CH board: 3 GALs (scan generator)

Two GALs sit between the line counter and the D/A converter for the vertical scan. The third switches the horizontal scan timing.

**There are two versions of these chips. Check which board you have:**

| Chip | Filipe's board, PP02134-3A | terminus' board, PP02134-3 | Job |
|---|---|---|---|
| U29 | PA00422**B** | PA00422**A** | Relay for the two fast scans, a clock pulse, and EMP (B only) |
| U34 | PA00497**B** | PA00497**A** | Lower 6 bits of the vertical position |
| U35 | PA00498**C** | PA00498**A** | Upper 6 bits of the vertical position |

Pin names are read from sheet 36, which shows Filipe's versions. *[S, P]* All are GAL16V8D, unprotected, and all six dumps are good. Marks are explained in the [index](../../GALs.md#how-far-to-trust-each-statement).

Equations: [Filipe](equations-ffy00.txt), [terminus](equations-terminus.txt). Pin names for both: [pins.json](pins.json).

## Can the other version serve as a spare?

| Socket on Filipe's board | terminus' chip | Why |
|---|---|---|
| U34 | **Yes** | Identical with S1 all OFF |
| U35 | **Only as a stopgap** | The scan works, but the beam no longer returns to the top early. The first lines of the picture may be distorted, most likely in the fast scans *[I]* |
| U29 | **No** | It does not drive pin 18, so SCAN12 floats. The horizontal scan would probably be wrong in every normal scan *[I]* |

The dumps of Filipe's own chips are good, so **a new GAL16V8D programmed with the matching `FFY00` file is the better spare**. It behaves the same in every case.

With a mix of versions the S1 test positions are wrong. *[D]*

## Vertical position (U34, U35)

**Counter U40 counts V_CLK pulses from the NP board, not lines.** V-SYNC sets it back to 0. *[S: 36]* Its 12 bits go through U34 and U35 to the 12-bit D/A converter U32 (AD7541). DIP switch S1 can replace the count with a fixed value. I calculated all 16 settings for every count, and [`positions.py`](positions.py) repeats it. *[D]*

| S1 switches ON | Filipe (497B, 498C) | terminus (497A, 498A) | Probably *[I]* |
|---|---|---|---|
| **None (normal)** | The count, but 3904–4095 give 0–63 | The count, always | Scanning |
| 1 only | Always 3995 | Always 1992 | Bottom of the frame |
| 3 only | Always 1948 | Always 996 | Middle of the frame |
| 2, 4, or any two or more | Always 0 | Always 0 | Top of the frame |

**S1 must be all OFF.** It is on both boards. *[P]* With any switch ON the beam stops moving vertically and draws one line, which shows as the same line repeated from top to bottom. Left like that, it can burn a line into a sensitive sample.

**S1-3 is JEOL's adjustment position for the middle of the picture.** JEOL's [scan calibration](../../../Software/5.26/12-scan-calibration.md), step 8, turns S1-3 on and sets the vertical position at TP9. The middle must be at **0 V**. A calculation confirms it: with the values set on [Filipe's machine](../../../sem-ffy00-adjustment-2002.md) up to 2002 and Filipe's count of 1948, TP9 comes out within 0.02 V of 0 V in all scans. *[C: [formula for TP9](../../CD-electron-optics/EOS-V1.34/6-formulas-and-voltages.md#raster-board-ch)]*

| S1 on Filipe's board | TP9, Photo and slow scans | TP9, SLOW1 (half size) |
|---|---|---|
| 1 only, bottom | +2.6 V | +1.3 V |
| **3 only, middle** | **0 V** | **0 V** |
| 2 or 4, top | −2.5 V | −1.25 V |

*[C, with the 2002 values]* That 1 and 2 are the bottom and the top is inferred from the counts. **Set S1 back to all OFF afterwards.**

### What changed

**1. A frame has about 4000 steps on Filipe's machine and about 2000 on terminus'.** *[I, strong]*

The picture must be equally tall in every scan, so every scan needs the same number of steps. Fast scans with few lines get several steps per line:

| Lines in the picture | Lines in all *[M]* | Steps per line, terminus | Steps per line, Filipe |
|---|---|---|---|
| 240 | 250 | 8 | 16 |
| 480 | 500 | 4 | 8 |
| 960 | 1000 | 2 | 4 |
| 1920 | 2000 | 1 | 2 |

*[I: total steps divided by lines]*

- **terminus:** GAL V44 on the NP board marks line 1992 as the end of a 1920-line frame. That is exactly the bottom position of S1. *[D: [V44](../../NP-image-memory/GALs/README.md#scan-lines-v44)]*
- **Filipe:** the middle position 1948 is step 1948 ÷ 2 = line 974 of 2000. The centre of the picture is line 975 (lines 16 to 1935). *[D: [U35 table](../../NP-image-memory/U35/README.md#contents)]*

**2. The beam returns to the top as soon as the picture is finished.** From step 3904, U35 sends 0 for the upper bits. *[D]* With the step numbers above, that is just after the last picture line in **all four** formats:

| Lines | Last picture line on Filipe's board *[D: U35 table]* | Beam returns at line |
|---|---|---|
| 240 | 241 | 244 |
| 480 | 483 | 488 |
| 960 | 967 | 976 |
| 1920 | 1935 | 1952 |

This fourfold match also confirms the 4000 steps. The purpose is time: in Scan 2 the beam gets about 16 lines (4 ms) to settle at the top, instead of 4 lines (1 ms). *[I]*

**CH and NP belong together.** An NP board that sends 2000 steps would give a picture of half the height on a CH board made for 4000. Never exchange only one of them between the two machines. *[I]*

H-SM0 and H-SM1 are wired to U34 and U35, but both versions ignore them.

## Horizontal timing (U29)

| Output | Logic | terminus | Filipe | Effect |
|---|---|---|---|---|
| Pin 19 | H-SM1 and H-SM0 both high | Yes | Yes | TR2 switches relay RY1, which changes the timing capacitors (C88, C89) and resistor R77 |
| Pin 17 | CK2, CK1 and CK0 all high | Yes | Yes | WOB_CLK, one pulse in every 8 counts |
| Pin 18 | EMP low | **Not driven** | Yes | SCAN12. U48 connects R56 to the horizontal reference amplifier U26 |

**When the relay switches:** EOS sets both mode bits for SLOW1 and SLOW2 only, so RY1 should click when you change between those and SLOW3 or photo. *[D, F: [scan modes](../../CD-electron-optics/EOS-V1.34/2-operation.md#scan-modes)]*

**EMP is active when low.** In EMP mode EOS clears bit 7 of CH address 80. SCAN12 then goes high and U48 connects R56, which shifts the whole horizontal ramp up by 4 V without changing its slope. Separately from the GAL, U45 and U48 also stop bypassing R74 (78.7 kΩ, in series with R75, 23.2 kΩ), so the ramp in SLOW1 and SLOW2 becomes slower. The relay does not depend on EMP. *[D, S: 36, F: 741C]* These are the values of the revised drawing. The colours on Filipe's board fit them. The terminus board has other values. *[[photos](../../../sem-ffy00-photos.md#other-boards)]*

Calculated from the resistors on sheet 36, not measured ([more on this circuit](../circuits.md)):

| Point | EMP off (SCAN12 low) | EMP on (SCAN12 high) |
|---|---|---|
| U26 pin 1 | +3 V | +1 V: R56 (15 kΩ) takes away 2 V |
| Shift that U30 adds to the ramp (gain −2, R62 and R61) | −6 V | −2 V |
| Start of the ramp at U30 pin 7, SLOW3 and photo scans | About −2 V | Not used in EMP mode |
| The same, SLOW1 and SLOW2 | −2 V or a little lower, see below | 4 V higher than without EMP |

**In SLOW1 and SLOW2 the start depends on how long H-SYNC is low.** Relay RY1 is pulled, so the capacitor discharges towards 0.34 V instead of 4 V. After about 10 µs the ramp starts lower than −2 V, at worst near −5.7 V. *[S: 36, calculated]*

**The pulse is probably about 10 µs, and hardly longer than 15 µs.** *[I]* No program or GAL gives its length: the program only writes a speed code, and the pulse is made inside [U32](../../NP-image-memory/FIS-V3.14/8-image-logic.md), which nobody has read. But the picture position that was [set on Filipe's machine](../../../sem-ffy00-adjustment-2002.md) up to 2002 gives a clue. The position converter U28 must have centred the picture:

- From the H size and H position of that time, the middle of the ramp in SLOW2 was only about 0.5 V lower than in SLOW3. SLOW3 always starts at −2 V. The ramp should be equally high in both, so SLOW2 started near −2.5 V, which takes 10 to 12 µs.
- With a start near −5.7 V the picture could not have been centred. Even position 0 would not reach it.
- A centred picture is what JEOL asks for: the middle of the waveform at TP10 must be at 0 V ([step 5](../../../Software/5.26/12-scan-calibration.md)).
- Assumed: line times of 0.256 and 20 ms, and the revised resistors. R101 is hard to read on the sheet, but the 0.5 V comes out the same with 5.04, 6.04 or 11.5 kΩ.


**Keep program and chip together.** EOS V1.23 never sets the EMP bit, so with PA00422B the board would always be in EMP mode. *[D, F; I]*

**The 50/60 Hz setting does not reach these chips' logic.** It selects ramp resistors through U44, and only for SLOW3 and photo scans. SLOW1 and SLOW2 use the same resistors at both settings, because U44 inputs X3 and X7 are joined. *[S: 36]*

Pins 1 (50/60HZ) and 7 (CK3) are wired but ignored in both versions. terminus' chip also ignores pin 6 (EMP).

## If a chip fails *[I]*

| Chip | Expected effect |
|---|---|
| U35, one output stuck | Image cut into large horizontal blocks that repeat or swap |
| U34, one output stuck | Fine vertical steps, lines doubled in small groups |
| U34 and U35 good, but no V_CLK from NP | The beam stays at the top. One bright line, like a wrong S1 |
| U34 or U35 missing | Large jumps or no vertical scan. A single bright line |
| U29 pin 19 | RY1 never clicks. SLOW1 and SLOW2 are wrong, SLOW3 and photo are good, or the other way round if it is stuck on |
| U29 pin 18 (Filipe) | Horizontal size or position wrong in every scan, or EMP mode has the wrong picture |
| U29 pin 17 | The function that uses WOB_CLK fails. Normal imaging is not affected |

**A repeated single line or no vertical scan? Check S1 first.** Then check V_CLK and V-SYNC at CH8 pins 9 and 7, and scope U32's output, measured at U31 pin 7: it should be a clean staircase ramp.

## How this was checked

- **The first reads of Filipe's chips were bad.** In all three, the first fuse of every row read 1, which hides every use of pin 2. Before the new reads, I worked out from the logic which terms must contain pin 2. The new reads of U34 and U35 restored exactly those terms.
- **U29 took three reads.** The third matches the first except for that one fault, and has zeros in all unused rows.
- **How to spot this fault:** in a good read of these chips, unused rows are all 0. The checksum does not help, because the reading program calculates it from what it read.

## Open questions

| Question | What settles it |
|---|---|
| Does Filipe's board really count to about 4000? | Scope U40 pin 1 (the highest bit). It should go high halfway through every frame, in all scans |
| Is it 16, 8, 4 and 2 steps per line? | Count the pulses on CH8 pin 9 (V_CLK) between two pulses on pin 8 (H-SYNC) |
| Does TP9 show the calculated voltages at each S1 setting? | Measure TP9 (V-SCAN) with HT off, then set S1 back to all OFF |
| Is H-SYNC about 10 µs long in SLOW1 and SLOW2? | Scope CH8 pin 8 (low time), and U30 pin 1: the ramp should start at about 3.5 to 4 V |
| Does SCAN12 shift the ramp by 4 V as calculated, and what does that do to the picture? | Measure U26 pin 1 (+3 or +1 V), U30 pin 7 and TP10 (H-SCAN) with EMP off and on |
