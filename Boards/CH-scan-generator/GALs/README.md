# CH board: 3 GALs (scan generator)

The CH board makes the scan waveforms. Two GALs sit between the line counter and the D/A converter for the vertical ramp. The third handles scan-speed switching.

Pin names are read from sheet 36. The board is PP02134-3 in both the photo and the sheets. *[S, P]* **The sheets show later chips:** 422B, 497B and 498C. Filipe's board has those later chips. The terminus board has 422A, 497A and 498A, so its logic is simpler than the drawing suggests. Marks are explained in the [index](../../GALs.md#how-far-to-trust-each-statement).

Full equations: [equations.txt](equations.txt). Pin names: [pins.json](pins.json).

| Chip | Part | Job |
|---|---|---|
| U29 | PA00422A | Relay for scan mode 3, and a clock pulse |
| U34 | PA00497A | Lower 6 bits of the vertical position |
| U35 | PA00498A | Upper 6 bits of the vertical position |

## Vertical position (U34, U35)

Counter U40 counts lines. Its 12 bits go through U34 and U35 to the 12-bit D/A converter U32 (AD7541). DIP switch S1 can replace the count with a fixed value. I calculated all 16 settings for every count. *[D]*

| S1 switches ON | Output to the D/A converter |
|---|---|
| **None (normal)** | The line count, unchanged |
| 1 only | Always 1992 |
| 3 only | Always 996 |
| 2, 4, or any two or more | Always 0 |

996 and 1992 are close to the last lines of a 1000 and a 2000 line scan. The switches are therefore probably for adjusting the vertical size: park the beam at the top (0) or bottom of the frame and set the voltage. *[I]*

**In the photo all four switches are OFF, which is right for normal use.** *[P]* **With any switch ON the beam stops moving vertically**, and the image becomes the same line repeated from top to bottom. Leaving it like that on a sensitive sample or on the detector can burn a line.

H-SM0 and H-SM1 are wired to both chips but these versions ignore them.

## Scan speed (U29)

| Output | Logic | Effect |
|---|---|---|
| Pin 19 | H-SM1 and H-SM0 both high | TR2 pulls in relay RY1, which changes the timing capacitors C88, C89 and resistor R77 |
| Pin 17 | CK2, CK1 and CK0 all high | WOB_CLK, one pulse in every 8 counts |

Pins 1 (50/60HZ), 6 (EMP) and 7 (CK3) are wired but ignored. The drawing uses pin 18 for a signal called SCAN12. In 422A that pin has no logic, so SCAN12 is never switched by it. *[D, S]*

## If a chip fails *[I]*

| Chip | Expected effect |
|---|---|
| U35, one output stuck | Image cut into large horizontal blocks that repeat or swap |
| U34, one output stuck | Fine vertical steps, lines doubled in small groups |
| Either one missing | Large jumps or no vertical scan. A single bright line |
| U29 pin 19 | RY1 never clicks. Only the scan speed with both mode bits high is wrong |
| U29 pin 17 | The function that uses WOB_CLK fails. Normal imaging is not affected |

**A repeated single line or no vertical scan? Check S1 first.** Then measure U32's output with a scope: it should be a clean staircase ramp.

## Open questions

| Question | What settles it |
|---|---|
| Is 996/1992 really the bottom edge adjustment? | JEOL service manual, or watch the raster with S1-1 on and the beam blanked |
| Would the later chips (422B, 497B, 498C) work here? | Not known. Do not mix versions: 497 and 498 share the switch logic |
| What does the machine lose without SCAN12? | Follow SCAN12 on sheet 36 and compare with the board's age |
