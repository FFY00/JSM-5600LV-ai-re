# Grounding

All earth and 0 V wires of the machine. Sheet 3, compared with the photos. Marks as in the [README](README.md#marks).

> **⚠ Do not switch HT on with a ground wire missing.** The tank, the column and the desk must be joined. A flashover of 30 kV otherwise finds its own way.

## Overview

```
Mains earth ─ desk TM2 (power unit) ═ W186, W187 ═ desk TM9 ═ W184, W185 ═ column TM10 ─┬─ W201 column
                 │                                                                       ├─ W183 column frame
                 ├─ W189 ─ BJ TM2                                                        └─ 2 wires ─ oil tank G22 ─ W312 ─ BJ TM1
                 ├─ W188 ─ CE TM2,  W254 ─ CE TM3
                 ├─ W179 ─ TM4
                 └─ W317 / W1313 ─ desk TM3 ─┬─ W190 to W194 ─ RGLTR-1 TP1 to TP5
                                             ├─ W196 ─ CF chassis
                                             └─ W200 ─ CH chassis
```

*[S: 3. The link of TM1 in the power unit to TM2 is W182]*

## Wires, one by one

Thickness in mm². Measure each with the mains plug out: well under 1 Ω.

| Wire | From | To | mm² | Carries | Without it |
|---|---|---|---|---|---|
| W184, W185 | TM10 | TM9 | 14 | **Protection of the whole column** | Column only grounded through thin wires. **Do not run the machine** |
| W186, W187 | TM9 | TM2 | 14 | Same path | Same |
| W201 | TM10 | Electron-optical column | 14 | Column | Beam noise, shock danger |
| W183 | TM10 | Column frame | 14 | Frame | Shock danger |
| no number, two | TM10 | Oil tank G22 | 5.5 | Return of the HT | Flashovers go through BJ |
| no number | Oil tank G22 | HT DRIVE board TM1 | 1.25 | 0 V of BH | HT unstable, BH at risk *[I]* |
| W312 | Oil tank G22 | BJ TM1 | 5.5 | Analogue 0 V of BJ | Wrong HT readings *[I]* |
| **W189** | TM2, 4th screw | BJ TM2 | 5.5 | 0 V of the +5 V on BJ | See [three ground wires](../sem-ffy00.md#three-ground-wires-are-missing) |
| **W188** | TM2, 2nd screw | CE TM2 | 5.5 | 0 V at the current-sense resistors and the reference of the lens board *[S: 30, 31]* | Same page |
| **W254** | TM2, 2nd screw | CE TM3 | 5.5 | 0 V of the supplies and the logic of the lens board *[S: 28]*. The shield of the stigmator cable CE5 also ends here *[S: 18]* | Same page |
| W198 | BJ chassis | DH chassis | 1.25 | Shields | Noise in the picture *[I]* |
| W182 | Supply TM1 | TM2 | 5.5 | Mains earth into the star | **Shock danger** |
| W179 | TM2 | TM4 | 5.5 | | |
| W317, also marked W1313 | TM2 | TM3 | 5.5 | 0 V of the regulators | Hum *[I]* |
| W190–W194 | AC TP1–TP5 | TM3 | 5.5 | 0 V of the rails on [AC](../Boards/AA-power-supply/3-regulators.md) | The rail floats |
| W196, W200 | TM3 | CF chassis, CH chassis | 5.5 | Scan boards | Wavy edges *[I]* |
| W317 again, W318 | NP TM2 | NP TM3, chassis | 1.25 | Image board | Noise |
| links | TM1 | TM2 on CE, CF, CH, DH | 1.25 | Joins shield and 0 V on each board | Noise |
| W14 | TM10 | Low vacuum box, earth stud G31 | not given | Second earth of the box, beside the earth wire in its mains cable W9 *[S: 58]* | The box still has the earth in W9 |

**Bold:** missing on Filipe's machine in the photos of 2026-12-23.

**JEOL says to leave the 3rd and 5th screw of TM2 empty.** *[S: 3]*

**TM2 is a star point.** All thick 0 V wires meet there on purpose. Do not join boards to each other with extra wires, and do not move wires to other bars. An extra loop brings mains hum into the picture. *[I]*

## Unclear on the drawings

- The number **W312** is used twice: tank to BJ (sheet 3) and AD1 to CF13 (sheet 2). **W317** too: TM2 to TM3, and TM2 to TM3 on NP. Read the label together with the place.
- Sheet 12 shows other wires at BJ than sheet 3: W203 joins TM3 and TM1, and W204 joins TM2 to TM3 of DH. Sheet 3 is newer and matches terminus' machine, where TM1 and TM2 carry thick wires and TM3 is empty. *[S: 3, 12; P]*
- Sheet 11 has its own numbers for the tank: W250 from BH TM1 to the tank lug G22, and W251 and **W254** from G22 to TM10. So W254 is used twice too: sheet 3 gives it to CE TM3.
- Sheet 39 has two links on DH crossed out by hand: W400, TM1 to TM2, and W401, TM2 to TM3. No revision mark stands beside them. Sheet 3 still shows TM1 joined to TM2.
- FH TM1 and TM2, CD TM1 and TM2, DH TM3 and BJ TM3 have no wire on sheet 3.
- **Links on CD and FH that sheet 3 does not have.** Sheet 18 draws a link from TM1 to TM2 for CD, and sheet 43 two twisted wires from TM1 to TM2 for FH. They would join shield and 0 V on these boards. Neither machine has them: the screw posts that can be seen are empty. Leave it so. *[S: 3, 18, 43; P]*
- **CD TM3 (0 V) on terminus' machine carries two thick green wires that no sheet shows.** They run down past the image board, and their other ends cannot be seen. On Filipe's board TM3 is empty, as on sheet 3. The image boards of the two machines differ, so this need not be a missing wire. *[S: 3, 19; P; reason I]*

## Which lug is 0 V, and which is the shield

For the black lead of the meter use a 0 V lug, not a shield lug. **The numbers do not mean the same on every board: on CH and FK, TM1 is 0 V and TM2 is the shield, the reverse of CE, CF, DH and FH.**

| Board | 0 V | Shield and chassis |
|---|---|---|
| CE | TM2 (reference and sense resistors), TM3 (supplies and logic) | TM1 |
| CF | TM2, TM3 | TM1, TM4, TM5 |
| **CH** | **TM1**, TM3, TM5 | **TM2**, TM4, TM6 |
| DH | TM2, TM3, TM5, TM7, TM9 | TM1, TM4, TM6, TM8, TM10 |
| CD | TM1, TM3, TM11, TM12 digital. TM6, TM7 analogue | TM2 |
| FH | TM2, TM4, TM5 | TM1, TM3, TM6 |
| BJ | TM1 analogue. TM2 for the +5 V side | TM3 |
| BH | TM1 | |
| FP | TM1 analogue. TM2, TM3 digital | |
| NP (Filipe) | TM2 analogue. TM3 digital. TM1 is the +5 V terminal, not a lug | |
| FK, front switches | TM1 | TM2 |
| HJ, operation panel | TM2 | TM1 |
| AT, accessory unit | TM4 digital. TM2 analogue. TM1 of the +24 V side | TM3 |
| ES, external scan | TM2 | TM1 |

*[S: 13, 17, 19, 21, 22, 28, 31, 32, 35, 40, 45, 47, 53, 60, 65, 75, 80]*

- **Some labels are misleading.** Sheet 31 prints "GRD" at CE TM2, but its wiring is 0 V. Sheet 18 calls CH TM1 the guard and TM2 the ground, but sheet 35, the drawing of the board itself, has it the other way. Sheet 39 does the same with DH: it calls TM1 a ground and TM3 the guard, and sheet 40, the board drawing, has the reverse. On AT and ES every lug is printed "GRD", also the 0 V ones. The table follows the wiring. *[S: 18, 31, 35, 39, 40, 65, 75]*
- With the TM1 to TM2 link fitted, both lugs of CE, CF, CH and DH are joined, so either one works. Without the link only the 0 V lug does.

## Test points that are only ground

These carry a TP number but no signal. Do not look for a voltage there, and do not use them as 0 V for another ground. *[S: 10, 19, 40, 45, 60, 80]*

| Board | Points | Joined to |
|---|---|---|
| CD | TP6 to TP10, TP12 | Digital 0 V |
| DH | TP5, TP7, TP15, TP18 | Chassis ground (GRD) |
| AF | TP18, TP19, TP22, TP23 | Chassis ground, with GD1 |
| HJ | TP1 to TP3, TP5 to TP7 | Chassis ground (GRD), with TM1. TP12 is 0 V |
| FH | TP6 to TP9 | Chassis ground (GRD), with TM1, TM3, TM6 |
| FP | TP7 to TP10 | Digital 0 V, with TM2, TM3 |

## Shielding

- Cables to FH9, BJ10, CE3, CE8, BJ7 and DH5 run in a shielded zipper tube, grounded at both ends. JEOL's part: SEIWA E06A100, 30 cm. *[S: 4]*
- Cable shields go to pin 1 ("GUARD") of the small connectors.
- Cables must not cross over the boards. *[S: 4, 5]*
- **Keep the gap between the CE and FH boards free of wires.** JEOL marks it on the drawing. Only the bus cables may pass at its upper right, to FH6 and FH7. *[S: 5]* The likely reason is noise from the valve and relay wires into the lens currents. *[I]*
- Ferrite rings sit on the cables of options: BCX, PRD, vent interlock.
- The operation panel cable has two: L1 outside the panel, L2 inside, fixed to the board. The ground wire goes through L2 together with the cable. *[S: 79]*
