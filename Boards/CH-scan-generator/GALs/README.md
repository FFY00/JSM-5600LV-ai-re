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
| U35 | **Yes, for imaging** | Identical with S1 all OFF, up to line count 3903. Above that the beam does not return to the top early |
| U29 | **No** | It does not drive pin 18, so SCAN12 floats. The horizontal scan would probably be wrong in every normal scan *[I]* |

The dumps of Filipe's own chips are good, so **a new GAL16V8D programmed with the matching `FFY00` file is the better spare**. It behaves the same in every case.

U34 and U35 of different versions can be mixed for imaging, but the S1 test positions are then wrong. *[D]*

## Vertical position (U34, U35)

Counter U40 counts scan lines. Its 12 bits go through U34 and U35 to the 12-bit D/A converter U32 (AD7541). DIP switch S1 can replace the count with a fixed value. I calculated all 16 settings for every count, and [`positions.py`](positions.py) repeats it. *[D]*

| S1 switches ON | Filipe (497B, 498C) | terminus (497A, 498A) | Probably *[I]* |
|---|---|---|---|
| **None (normal)** | The count, but 3904–4095 give 0–63 | The count, always | Scanning |
| 1 only | Always 3995 | Always 1992 | Bottom of the frame |
| 3 only | Always 1948 | Always 996 | Middle of the frame |
| 2, 4, or any two or more | Always 0 | Always 0 | Top of the frame |

**S1 must be all OFF.** It is on both boards. *[P]* With any switch ON the beam stops moving vertically and draws one line, which shows as the same line repeated from top to bottom. Left like that, it can burn a line into a sensitive sample.

The switches look like adjustment positions: park the beam at the top, middle or bottom and set the vertical size and position. *[I]*

### What changed

1. **The frame is about twice as many counts tall.** The bottom position moved from 1992 to 3995, and the middle from 996 to 1948. This suggests that Filipe's board counts to about 4000 per frame, and the older one to about 2000. The sheet fits: revision F raised R51 (from about 2.4 kΩ to 4.22 kΩ) and R68 (from 6.25 kΩ to 10 kΩ). Both reduce the vertical gain, as a taller count needs. *[D for the values, S: 36; the reason is I]*
2. **The beam returns to the top early.** From count 3904, U35 sends 0 for the upper bits. If a frame has 4000 counts, that is the last 96, after the image is finished. This gives the beam more time to settle before the next frame. *[D; I]*

H-SM0 and H-SM1 are wired to U34 and U35, but both versions ignore them.

## Horizontal timing (U29)

| Output | Logic | terminus | Filipe | Effect |
|---|---|---|---|---|
| Pin 19 | H-SM1 and H-SM0 both high | Yes | Yes | TR2 switches relay RY1, which changes the timing capacitors (C88, C89) and resistor R77 |
| Pin 17 | CK2, CK1 and CK0 all high | Yes | Yes | WOB_CLK, one pulse in every 8 counts |
| Pin 18 | EMP low | **Not driven** | Yes | SCAN12. U48 connects R56 to the horizontal reference amplifier U26 |

**When the relay switches:** EOS sets both mode bits for SLOW1 and SLOW2 only, so RY1 should click when you change between those and SLOW3 or photo. *[D, F: [scan modes](../../CD-electron-optics/EOS-V1.34/2-operation.md#scan-modes)]*

**EMP is active when low.** In EMP mode EOS clears bit 7 of CH address 80. SCAN12 then goes high and adds current through R56, which changes the level of the horizontal ramp. Without the GAL, U45 and U48 also stop bypassing R74 (78.7 kΩ, in series with R75, 23.2 kΩ), so the ramp in SLOW1 and SLOW2 becomes slower. The relay does not depend on EMP. *[D, S: 36, F: 741C]* These are the values of the revised drawing. The colours on Filipe's board fit them. The terminus board has other values. *[[photos](../../../sem-ffy00-photos.md#other-boards)]*

**Keep program and chip together.** EOS V1.23 never sets the EMP bit, so with PA00422B the board would always be in EMP mode. *[D, F; I]*

**The 50/60 Hz setting does not reach these chips' logic.** It selects ramp resistors through U44, and only for SLOW3 and photo scans. SLOW1 and SLOW2 use the same resistors at both settings, because U44 inputs X3 and X7 are joined. *[S: 36]*

Pins 1 (50/60HZ) and 7 (CK3) are wired but ignored in both versions. terminus' chip also ignores pin 6 (EMP).

## If a chip fails *[I]*

| Chip | Expected effect |
|---|---|
| U35, one output stuck | Image cut into large horizontal blocks that repeat or swap |
| U34, one output stuck | Fine vertical steps, lines doubled in small groups |
| U34 or U35 missing | Large jumps or no vertical scan. A single bright line |
| U29 pin 19 | RY1 never clicks. SLOW1 and SLOW2 are wrong, SLOW3 and photo are good, or the other way round if it is stuck on |
| U29 pin 18 (Filipe) | Horizontal size or position wrong in every scan, or EMP mode has the wrong picture |
| U29 pin 17 | The function that uses WOB_CLK fails. Normal imaging is not affected |

**A repeated single line or no vertical scan? Check S1 first.** Then scope U32's output, measured at U31 pin 7: it should be a clean staircase ramp.

## How this was checked

- **The first reads of Filipe's chips were bad.** In all three, the first fuse of every row read 1, which hides every use of pin 2. Before the new reads, I worked out from the logic which terms must contain pin 2. The new reads of U34 and U35 restored exactly those terms.
- **U29 took three reads.** The third matches the first except for that one fault, and has zeros in all unused rows.
- **How to spot this fault:** in a good read of these chips, unused rows are all 0. The checksum does not help, because the reading program calculates it from what it read.

## Open questions

| Question | What settles it |
|---|---|
| Does Filipe's board really count to about 4000? | Scope U40 pin 1 (the highest bit) in SLOW3. It should go high halfway through the frame |
| Are the S1 positions top, middle and bottom? | Measure TP9 (V-SCAN) with S1 at each setting and the beam off |
| What does SCAN12 do to the picture? | Measure U48 pin 6 and TP10 (H-SCAN) with EMP off and on |
