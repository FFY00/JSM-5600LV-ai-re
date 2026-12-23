# Automatic functions: patents, height sensor, converters

What the web says about automatic focus, stigmator, contrast, gun alignment and filament, compared with [the V50-AUTO program](../Boards/CD-electron-optics/V50-AUTO-V2.05/2-auto-functions.md). Searched on 2026-12-23. Nothing here was measured on a microscope.

**In short**

1. **JEOL's own patents describe most of what the program does,** and name its weak points. Practical rules follow from them, see below.
2. **The height sensor is a potentiometer on 2 V.** This came from our drawings, not from the web. [Voltages for each height](../Boards/CD-electron-optics/V50-AUTO-V2.05/2-auto-functions.md#the-height-sensor-is-a-potentiometer).
3. **The A/D converter MP8775 (CD U58) has a likely replacement,** the TLC5510A on an adapter.
4. No source explains the filament rule, the stop after five falling scores, or the gain steps of the backscatter amplifier.

## JEOL's patents

67 patents of JEOL on these subjects were found, and the closest ones read. A patent shows what JEOL knew, **not that this microscope works that way.** The column on the right is our comparison with the program *[I where it gives a reason]*.

| Patent | Filed | What it says | Compared with V1.24 and V2.05 |
|---|---|---|---|
| [US5130540A](https://patents.google.com/patent/US5130540A/en) and [JPH0475242A](https://patents.google.com/patent/JPH0475242A/en) | 1990 | Search with a small, fast coil without iron near the objective, because the objective is slow. Then move the objective by the same amount, set the coil to zero, wait, and repeat until the rest is small. Reasons: the objective has hysteresis, and a coil left with a large current distorts the picture, because it is not exactly on the axis. Lens currents for each distance come from a table | **The same method.** The fast coil is AFC (CE7, CF3). The program returns it to the middle and keeps a table of expected settings for each distance. So **a coil that is not centred after focus is a sign of trouble** |
| [JPH1173903A](https://patents.google.com/patent/JPH1173903A/en) | 1997 | Describes the same coil method as the usual one. Weakness: flat areas in the picture dilute the result | Still the usual method when the JSM-5600 appeared. The program does not choose a part of the picture |
| [JP3202857B2](https://patents.google.com/patent/JP3202857B2/en) | 1993 | Names three beam paths in use for focus: the full raster, circles, and a **figure eight**. The eight needs little current and time, but can miss a detail that lies off its path. Circles hardly change over a round hole in the centre. Proposes a mix of two lines, two ellipses and a circle | [U65 and U75](../Boards/CD-electron-optics/U65/README.md) hold figure eights and a denser 4:3 curve. **The proposed mix is not in them** |
| [US5313062A](https://patents.google.com/patent/US5313062A/en) | 1992 | With astigmatism there are two sharp settings, one for each line direction. The right one is in the middle | **The program does not do this.** It takes the highest score, so with wrong stigmators [it stops at one of the two](../Boards/CD-electron-optics/V50-AUTO-V2.05/6-algorithms.md) |
| [JPS63200444A](https://patents.google.com/patent/JPS63200444A/en) | 1987 | Try combinations of the two stigmator currents. Out of focus, there are two best combinations, on opposite sides of the right one. Scan in two directions and take the middle | The program also tries a grid of combinations, but takes the single best one. **So a stigmator run out of focus can end on one of the two wrong points** |
| [JPH04328234A](https://patents.google.com/patent/JPH04328234A/en) | 1991 | Usual contrast and brightness: from the highest and lowest signal and their middle. Weakness: a bit of dust or a very bright spot spoils it. Proposes histograms | The program uses the usual way: swing and average, no histogram |
| [JPS567338A](https://patents.google.com/patent/JPS567338A/en) | 1979 | Align the axis by a search for the highest beam current | Same aim. The program walks through a fixed grid instead |
| [US4199681A](https://patents.google.com/patent/US4199681A/en) | 1977 | First version with an extra coil. The 1990 patent names its limits | Ancestor |

### Rules for the user

- **Focus, stigmator, focus.** Each function assumes that the other is about right.
- **Choose a place with detail in many directions near the centre.** Avoid one straight edge, a round hole exactly in the centre, or a flat area with one small detail.
- **Move dust and very bright spots out of the picture before contrast (ACB).**
- **Focus at a magnification where the detail fills the picture.**

*[I, from the patents and from our tests of the program]*

## Papers

| Source | What it says | For us |
|---|---|---|
| [Erasmus and Smith, 1982](https://onlinelibrary.wiley.com/doi/abs/10.1111/j.1365-2818.1982.tb00412.x) | Automatic focus and stigmator with a computer and a picture memory, for noisy pictures | Abstract only. Needs a stored picture, which this program does not have |
| [Ong, Phang and Thong, part III, 1998](https://onlinelibrary.wiley.com/doi/10.1002/sca.1998.4950200501) | A method for any sample, made more robust against noise | Abstract only. An idea for our own software on captured pictures |

## Guides from laboratories

| Source | What it says | Compared |
|---|---|---|
| [Kumamoto University, JSM-5600, August 2005](https://www.msre.kumamoto-u.ac.jp/wp/wp-content/uploads/2021/08/sem_jsm5600.pdf), Japanese | On their machine auto focus also runs contrast, and auto stigmator runs focus, stigmator and contrast. Specimen level with the holder: in focus at about 20 mm. **Exactly this model** | Fits the [chain bits of 55xx](../Boards/CD-electron-optics/V50-AUTO-V2.05/2-auto-functions.md). They are OFF by default, so that laboratory had switched them on *[I]* |
| [NBI Copenhagen, JSM-7800F](https://wiki.nbi.ku.dk/cleanroom/JEOL_7800F) | ACB can fail if the picture is black, white or far out of focus. Set it roughly by hand first | Another model, same advice as our tests. Read in search results only |
| [Olin College, JSM-6060LV](http://faculty.olin.edu/~jstolk/matsci/Operating%20Instructions/SEM%20operating%20instructions.pdf) | Order: focus, contrast, stigmator | A relative |

## Owner reports

- 1997 to 2020 of the Microscopy mailing list has **one** message about automatic functions of a JEOL: in 2013 the owner of a T330A found focus and stigmator unreliable on gold on carbon with low contrast. No answer is in the archive we have. *[First-hand, another model]*
- A JSM-6400 whose gun alignment kept failing was helped for a time by reseating its boards: [our parts page](parts-and-drawings.md).
- Nothing was found for the 5000 and 6000 series. [What was searched](not-found.md).

## Height sensor

The drawing calls it VR1, EWS-L7. **No source knows EWS-L7,** and no owner or manual describes a fault of it.

The scale of 55 mm fits a common kind of part. [Midori's LP-50F](https://www.midori.co.jp/products/potentiometer/linear_sensor/green_pot/lp-50f), a Japanese linear potentiometer, has 55 mm of mechanical and 50 mm of electrical travel, with 1 to 10 kΩ. **This is only an example of what exists. That JEOL used it is not known.** Read in search results only.

**For a replacement:** three wires, linear, travel to match the old one, 1 to 10 kΩ. The input takes 1 MΩ, so the value hardly matters *[C]*. Measure the old part and its mounting first, then [adjust the offset](../Boards/CD-electron-optics/V50-AUTO-V2.05/2-auto-functions.md#the-height-sensor-is-a-potentiometer).

## Converters on the CD board

| Part | Job | Replacement |
|---|---|---|
| **MP8775**, U58 | A/D converter for video and height | **TLC5510A on an adapter, not tested.** See below |
| TLC7528, U59 and U74 | Offset and gain, scan pattern | [Still made by Texas Instruments](https://www.ti.com/product/TLC7528), see [logic chips](logic-chips.md) |

There is no separate sampling chip. The converter samples by itself.

### MP8775 to TLC5510A

The pins of the MP8775 on sheet 22 have **the same order** as those of the [TLC5510A](https://www.ti.com/lit/ds/symlink/tlc5510.pdf) and [ADC1175](https://www.ti.com/lit/ds/symlink/adc1175.pdf). Four are missing: output enable, two supply pins and one ground. *[S: sheet 22; data sheets]*

| Signal | MP8775, 20 pins | TLC5510A, 24 pins |
|---|---|---|
| Output enable | – | 1, to ground |
| Digital ground | 1, 20 | 2, 24 |
| D0 to D7 | 2 to 9 | 3 to 10 |
| +5 V digital | 10, 12 | 11, 13 |
| Clock | 11 | 12 |
| +5 V analogue | 15 | 14, 15, 18 |
| Upper reference, its helper | 14, 13 | 17, 16 |
| Input | 16 | 19 |
| Analogue ground | 17 | 20, 21 |
| Lower reference, its helper | 19, 18 | 23, 22 |

- **Take the version with the A.** It accepts 2 to 4 V as upper reference. The board gives 2.5 V for video and 3.0 V for the height sensor *[C]*. The plain TLC5510 is made for its internal 2 V range.
- **The ADC1175 is second choice.** It allows 2.8 V between the references, less than the 3.0 V used for the height.
- **Not checked:** the case of the MP8775 on the board, and how many clocks late its result comes. The TLC5510A needs 2.5 clocks. The data sheet of the MP8775 was not found.
- Do not order "MP8775" by number alone. [Another maker's voltage regulator](parts-and-drawings.md) has the same one.

## Backscatter detector and video levels

- JEOL's [glossary](https://www.jeol.com/words/emterms/20121023.083357.php) explains the sum of the segments (COMPO), the difference (TOPO) and the shadow picture. This agrees with our pages.
- [JP3154827B2](https://patents.google.com/patent/JP3154827B2/ja), JEOL, 1992: a silicon detector with several segments and an extra one at a low angle, whose signal is added for a picture with depth. It fits the shadow element of our detector. Read in search results only.
- **No source gives the relay gains, the bandwidth or a normal video level.** Our [calculated values](../Boards/CD-electron-optics/V50-AUTO-V2.05/1-hardware.md) remain the best ones.

## Files

In `Research/downloads/automatic-functions/`, not in the repository. About 125 patent pages from Google Patents are in `patents/`, named by number.

| File | Source | SHA-256 |
|---|---|---|
| `datasheets/tlc5510.pdf` | Texas Instruments, link above | `342cbda59fa98fd6518b2f598953abf55b2691dd5d040a5a9aea1a0b7ffab9b6` |
| `datasheets/adc1175.pdf` | Texas Instruments, link above | `484bed242a8252f91a130b7b0a1d133d366fcc1c64e2a0f2179a06253d77b8bc` |
| `datasheets/tlc7528.pdf` | [Texas Instruments](https://www.ti.com/lit/ds/symlink/tlc7528.pdf) | `a63eafac7c33fe9519a87a6e0aa8dce6adb3aaa4b97d54e606d9d3e8a555a830` |
| `manuals/g1.pdf` | Kumamoto University, link above | `b47139a88734caa7b84247bf768cd1a54ed13a4fc6db74b18fd21ce65cf1b263` |
| `manuals/g2.pdf` | Olin College, link above | `2e61b8efd33d0f886eba4ab7e7c8b1f6ef071597fba20e454a4aeac24e850034` |
