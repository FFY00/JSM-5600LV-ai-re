# Changes noted on the schematics, sheet by sheet

JEOL marks each change on a drawing with a letter in a box, and lists the letters with their dates beside the title block. This page lists all of them, and compares them with the photos of both microscopes to see which version each board is.

**Marks:** *[S]* read on the sheet, *[P]* seen on a photo, *[C]* calculated, *[I]* inferred. A question mark means hard to read. Everything in the lists below is *[S]* unless marked. Values are "old → new".

## Which version is in which microscope

**Rule of thumb.** Terminus' microscope was finished in about November 1999 and Filipe's between about October 2000 and January 2001 ([how we know](../sem-ffy00-parts.md#what-the-codes-say)). A change dated before November 1999 is probably in both. A change dated in 2000 is probably only in Filipe's. *[I]* The photos agree with this everywhere it could be checked:

| Board | Seen on the photo | Terminus | Filipe |
|---|---|---|---|
| CH | R75, R71, U34, U35, and the op amps U6, U16, U18 | **Before revision E:** 9.09 kΩ, 66.5 kΩ, PA00497A, PA00498A, TL082 *[P]* | **Revision I or J:** 23.2 kΩ, R71 with R102 on top, PA00497B, PA00498C, HA17558 *[P]* |
| CH | R78 | 2.87 kΩ *[P]* | 2.67 kΩ, revision I *[P]* |
| AT | Processor and the op amps U3, U7, U12 | **Revision E:** type CP10 (since E), still TL082 (4558 since F). So the board is of about November 1999 to January 2000 *[P, I]* | No such board seen |
| BJ | R61 | 4.53 kΩ, **revision C** *[P]* | Hidden by a cable. Same board number, later machine, so C is likely *[I]* |
| CF | C9 and C12 empty, R46 15.8 kΩ | No close photo | **Revision D** *[P]* |
| CE | R83, R84, R89, R90 75 kΩ | No close photo | **Revision E** *[P]* |
| DH | U31, R55, C104 empty, U32 AD847, R57 18.2 kΩ | No close photo | **Revision D** *[P]* |

**The number printed on a board does not tell the revision.** Terminus' CH is PP02134-3 and Filipe's PP02134-3A, but BJ, CD, CE, FH and FP have the same number in both machines. Compare parts, not numbers.

**Probably only in Filipe's machine**, by date and not checked on a photo *[I]*:

| Board or cable | Change | Effect |
|---|---|---|
| AD | C 2000-06-08 | ±48 V scan supply is about 49.3 V instead of 47.4 V *[C]*. **Expect the lower value on terminus' machine** |
| BH | L 2000-01-31 | Three capacitors for the high voltage drive |
| AA, DD, NN | 1999-12-27 to 2000-08-11 | Cables for the new NP board. The detector signal comes to NP5 by coaxial cable |
| BE, if fitted | F 2000-06-12 | Quieter backscatter amplifier |

Dates close to terminus' machine, so either is possible there: AC revision C (1999-10-13), BX revision A, HH revision C and LL revision B.

**If you repair from the drawings:** a part on terminus' boards that differs from the sheet may simply be the older value, listed below.

**A newer drawing book exists, but no scan of it was found.** A [JSM-5610LV for sale](../Research/parts-and-drawings.md#photos-in-sale-listings) came with a printed "Circuit Diagrams" book for the JSM-5500, 5510, 5600 and 5610. It may hold later revisions, or sheets missing from ours. *[I]*

**A third JSM-5600LV** appears in a video. It carries the same board numbers and older programs. [List](../Research/owners-and-repairs.md#a-jsm-5600lv-that-never-pumped-down)

## Power supply

| Sheet | Revision | Date | Change |
|---|---|---|---|
| 1, 2 AA | A | 1999-02-03 | Not found |
| | B | 1999-12-27 | Connector A+1, signal of rotary pump 1 |
| | C | 2000-04-25 | Supply of the new NP board: W315 to its TM1 (+5 V) and W105 to its NP8 (±5 V, analogue) |
| | D | 2000-08-11 | Sheet 2: cable goes to CF13, not CF12 |
| 6 AB | A | 1993-01-12 | Not found |
| | B | 1995-04-25? | Not found |
| | C | 1996-10-28 | Relay coil diodes D4 to D6, C3 |
| 7 AC | A | none seen | |
| | B | 1998-03-20 | Ground lug of TP6 removed. [Reason](#the-39-v-supply-on-bj) |
| | C | 1999-10-13 | U1 7805 → 78T05, a stronger type |
| 8 AD | A | 1998-01-30 | R13, R16 5.6 kΩ, regulator B |
| | B | 1998-03-27 | R45, R48, regulator E |
| | C | 2000-06-08 | R25, R27, R57, R59 12.1 → 11.5 kΩ |

Sheets 3 to 5, 9 and 10 have no lettered changes.

## High voltage

| Sheet | Revision | Date | Change |
|---|---|---|---|
| 11, 12 BB | A | 1998-08-13 | R11, V1, R100, a tap of T2 with D301, a BNC socket |
| | B | 1998-09-29 | Not found |
| | C | 1998-10-24 | BNC to RB2 |
| | D | 1998-11-18 | Sheet 12: U1 LM317HV on BJ5, U2 7815 on BJ8 |
| | E | 1998-12-01 | Transistors D718 → C4467, VR1 2 → 5 MΩ, VR2 20 → 25 MΩ |
| | F | 1998-12-15 | R11 750 kΩ |
| | G | 1999-07-26 | V1 Y08U-90 |
| 13, 14 BH | A | 1996-11-14 | C68 to C72 added, R102 crossed out |
| | B | 1997-05-19 | C57, C63, C64 removed, C75 220 µF 50 V, R119 1 kΩ, D34, D35, D40, D41 |
| | C | 1997-07-23 | R111 1.5 MΩ bridged |
| | D | 1998-01-30 | R122 to R125 100 Ω and D42, D43 added, R120 82 Ω |
| | E | 1998-03-27 | Divider at BH9, R31 → 10 kΩ |
| | F | 1998-04-15 | At BH19, sheet 14 |
| | G | 1998-07-15 | Feedback input at BH19. R103 → 1 MΩ and R109 → about 300 kΩ are of G or H |
| | H | 1998-08-18 | C78 3.3 µF, C74 33 pF, D45, D46, C4 4700 pF, R126 47 Ω with D44 at T1 |
| | I | 1998-10-24 | Around R1, R6, R13 |
| | J | 1998-12-01 | Plugs BH14 and BH17 removed, TR4, TR10 → C4467, R121 bridged |
| | K | 1998-12-15 | R100, R101 750 → 470 Ω, R63 330 → 100 Ω, R15 → 10.0 kΩ, R25 → 33 Ω, R120 removed |
| | L | 2000-01-31 | C6, C26 → 4700 pF, C77 0.033 µF 200 V added at TP3 |
| 15 to 17 BJ | A | 1998-01-30 | Sheet 17: input capacitors C62, C63 |
| | B | 1998-03-30 | Processor type HD6473388-CP |
| | C | 1998-11-18 | Sheet 17: U1 317 → 317HV, R61 2.74 → 4.53 kΩ, and a new ground, [see below](#the-39-v-supply-on-bj) |

On BH, the letters D to I stand close together. Which part belongs to which letter is not always certain.

**JEOL's note on BH (translated):** if the voltage at the filament is below the standard, change R100 and R101 to 390 or 430 Ω.

### The +39 V supply on BJ

**It should measure about +39 V to 0 V on boards of any revision.** *[C]* Before revision C, the 0 V side of this supply was joined to the +15 V rail, and R61 (2.74 kΩ) made 24.1 V on top of it: 39.1 V. Since revision C it stands on real 0 V, and R61 (4.53 kΩ) makes all 39.0 V.

**Do not mix the two versions.** 4.53 kΩ on an old board would give about 54 V. 2.74 kΩ on a new one would give only 24 V. *[C]* This is also the likely reason why AC lost its ground lug at TP6 in 1998: on an old BJ board that lug would short +15 V to ground. *[I]*

## Electron optics

| Sheet | Revision | Date | Change |
|---|---|---|---|
| 19 to 23 CD | A | 1997-12-24 | Reset through PC1, logic chip U49 PA00428A |
| | B | 1998-01-30 | Sheet 22: wiring of U64 |
| | C | 1998-03-30 | Processor type -CP |
| 24 to 27 CE (5500) | A | 1999-02-23 | Not found |
| 28 to 31 CE (5600) | A to E | 1996-10-07 to 1999-02-28 | [CE page](../Boards/CE-lens-drive/README.md#revisions) |
| 32 to 34 CF | A to C | 1998-01-30, 1998-03-30, 1998-07-30 | [CF page](../Boards/CF-scan-drive/README.md) |
| | D | 1998, probably October to December | C9, C12 removed, C10, C13 1000 → 470 pF |
| 35 to 38 CH | A to G, J | 1998-01-30 to 2000-09-07 | [CH page](../Boards/CH-scan-generator/circuits.md#revisions). C also changed R8, 1.33 → 1.62 kΩ |
| | H | 2000-06-14 | Sheet 37: R99 1.5 kΩ to U5 |
| | I | 2000-08-11 | R102 1.3 kΩ added, R78 2.87 → 2.67 kΩ, U35 → PA00498C |

Sheet 18 has no lettered changes.

## Detector and video

| Sheet | Revision | Date | Change |
|---|---|---|---|
| 39 DD | A | 1998-02-05 | Video cable from DH13 to CD11: **the signal moved from pin 3 to pin 2,** and its wire is red, not orange. Pin 1 stays the shield. W400 and W401 crossed out, without a letter |
| | B | 2000-04-25 | DH12 goes to NP5 by coaxial cable with a phono plug. Before, a 3-pin NP5 of the old board PK02182 |
| 40 to 42 DH | A | 1998-01-30 | Sheet 41: U31, R55, TP11 removed |
| | B, C | 1998, unreadable | See D |
| | D | 1998-12-24 or 14 | B to D together: C104 22 pF removed, U32 318 → AD847, R57 18.2 kΩ, R46 953 Ω, R45 4.99 kΩ |

R57 is 18.2 kΩ and not 15.2: Filipe's board has the colours for 18.2, and 15.2 is not a standard value. *[P, I]*

## Vacuum

| Sheet | Revision | Date | Change |
|---|---|---|---|
| 43 FF | A | 1997-07-24 | Reset cable to BJ15 |
| | B | 1998-03-30 | F-2 |
| | C | 1998-09-21 | Position switch of V4 with two wires |
| | D | 1999-12-27 | Wiring of A-1 |
| 44 to 46 FH | A | 1998-01-30 | Sheet 46: R59 100 kΩ at the VC1 connector |
| | B | 1998-03-30 | Processor type |
| | C | 2000-04-11 | Names only: SYS-ON is TR17 and the lamp TR18. They were swapped on the drawing before. Not a change of the board *[I]* |
| 57, 58 LV | A to E | 1997-05-14 to 1998-09-22 | [LV wiring page](../Boards/FP-low-vacuum/unit-wiring.md#revisions) |

Sheets 47, 59 and 60 have none.

## Image

| Sheet | Revision | Date | Change |
|---|---|---|---|
| 48 NN | note | 2000-04-25 | Redrawn for the new NP board *[I]* |
| | A | 2000-05-12 | NP9 to socket VIDEO 2 |
| | B | 2000-08-11 | R2 30.1 kΩ |
| 49 NP | note | 2000-05-30 | First version of PK02183 |
| | A | 2000-08-11 | R2 → 30.1 kΩ, part of the reset delay |

R2 on Filipe's NP is too small to read on the photo.

## Operation panel

| Sheet | Revision | Date | Change |
|---|---|---|---|
| 78, 79 HH | A | 1997-12-05 | Connector screws |
| | B | 1999-03-12 | Title now names JSM-5500, 5600 and 5900 |
| | C | 1999-11-17 | Ferrites L1 ESD-SR-15 and L2 ESD-SR-12 on the cable |
| 80 HJ | A, B, C | 1996-11-27, 1997-02-14, 1997-10-14 | Not found |
| | D | 1998-01-21 | "H8/338" crossed out |

## Options

| Sheet | Revision | Date | Change |
|---|---|---|---|
| 62 to 65 AT | A | 1997-10-06 | Sheet 64: R5, R22 470 Ω bridged at U3 |
| | B | 1997-11 | LSP_ON signal, inverter U19 with R100 12.1 kΩ, wiring of U2, U15, U16 |
| | C | 1997-12-12 | R8, R12 9.09 → 4.99 kΩ |
| | D | 1998-01-09 | R11, R26 → about 1.2 kΩ, R10, R27 → 825 Ω? |
| | E | 1999-11 | Processor type CP-10, not CG-10 |
| | F | 2000-01-12 | U1, U3, U7, U12 082 → 4558 |
| 66 AL | A | 1997-11-21 | Not found |
| 67 BX | A | 1999-11-18 | Ferrite L1 on W4 |
| 70, 71 BE | A | 1998-01-05 | Sheet 71: R126 75 → 432, R120 182 → 332, R104, R121 750 Ω → 2.21 kΩ, R107, R109 475 Ω → 1.5 kΩ |
| | B | 1998-02-18 | LM318 at U7 to U9 |
| | C, E | 1998-07-30, 1999-07-22 | Not found |
| | D | 1999-06-09 | D1 to D6 1588 → 953 |
| | F | 2000-06-12 | [Below](#backscatter-amplifier-revision-f) |
| 72, 73 EE | A | 1994-03-14 | Name DMAITF → DMACBL |
| 75 ES | A | 1997-09-24 | Input gain halved: 10 → 4.99 kΩ, R13 4.99 → 2.49 kΩ |
| | B | 1997, unreadable | Not found |
| 81 to 83 LL | A | 1997-12-05 | Ferrite NF2 |
| | B | 1999-10-26 | Not found |
| | C | 2000-07-07 | Video from NP21, not DH14 |
| 84 to 86 LN, first board | A | 1997-10-02 | Not found |
| | B | 1999-03-04 | Shutter signal through two inverters of U57 |
| | C | 2000-09-07 | LN15 goes to AT3 |
| 87 to 89 LN, second board | A to D | 1997-10-02, 1997-10-31, 1998-03-03, 1998-03 | Not found |
| | E | 1998-05-15 | D3, D10 2.7 V, R40, R104 1.5 kΩ |
| | F | 1998-11-06 | R200 35.7 added |
| | G | 1999-03-04 | R201 1.5 kΩ added, R141 → 200 |
| | H | 1999-06-08 | Diodes 1588 → 953 |
| | I | 2000-01-26 | R145 95.3 kΩ, R146 90.9 kΩ, VR27 50 kΩ |
| | J | 2000-07-07 or 09 | For the new board PP02183-1: R53 332 kΩ, R56 56.2 kΩ, R33, R34 removed |
| 90 LP | A | 1997-08-11 | Not found |

Sheets 61, 69, 74, 76, 77 and 91 to 93 have none. Sheet 67 also has three notes without a letter, 1997-09-23, 1997-10-17 and 1998-04-27.

### Backscatter amplifier, revision F

The largest change of 2000. It moves gain from the first stage to the later ones and uses slower, more precise op amps. The likely aim is less noise. *[I]*

| Part | Before | Revision F |
|---|---|---|
| U7 to U12, U25, U28, U29, U31, U32 | AD847 or LM318 | OP27GP |
| R3 to R5, R12 to R14, R21 to R23 | 24.3 kΩ | 6.19 kΩ |
| C3, C11, C19 | 47 pF | 220 pF |
| R33, R44, R55 | 301 Ω | 619 Ω |
| R34, R45, R56 | 2.15 kΩ | 3.09 kΩ |
| R29, R40, R51 | 619 Ω | 3.09 kΩ |
| R30, R41, R52 | | 1 MΩ |

U21 and U22 stay AD847. To tell the version, read the op amps U7 to U12.

## Dates that mislead

- **"Not found"** means that the letter is in the list but no mark for it could be found in the circuit.
- The small plot date below a title block can be two years too early on sheets of 2000. [Details](README.md#schematics).
- A revision date is the day the drawing changed. Boards already built may have been changed by hand, or used up first. *[I]*
