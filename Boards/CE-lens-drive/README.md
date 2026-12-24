# CE: lens drive board

Drives the condenser and objective lenses, the stigmators, the autofocus coil and the gun alignment coils. Drawing PK02132, sheets 28 to 31. It has no program: the [EOS processor on CD](../CD-electron-optics/README.md) sends it numbers. The addresses are in [EOS, lenses](../CD-electron-optics/EOS-V1.34/1-hardware.md#lenses-board-ce-group-0-sheets-2831-or-2427).

| Version | Drawing | Fitted to | Difference |
|---|---|---|---|
| PP02132-2 | PK02132, sheets 28–31 | JSM-5600 and 5600LV. Filipe and terminus *[P]* | Has gun alignment |
| PP02132-2, the same board | PK02137, sheets 24–27 | JSM-5500 and 5500LV | Gun alignment parts not fitted |

**The board number does not tell the two apart.** Sheet 24 names board PP02132-2 for the JSM-5500 too. Look for plug CE4 and the 2.2 Ω resistors R20, R30, R40, R50. Filipe's board has them. *[S: 24; P]*

## What is on the board

| Block | Sheet | Parts | Output |
|---|---|---|---|
| Interface from CD, isolated | 28 | PC1–PC6, U43, U40, U33, U34 | |
| Reference and kV scaling | 30 | U2 (AD680), U1, U8, U6 | |
| Condensers CL1, CL2 and objective OL | 30 | U7, U3, U4, U5, and three transistors off the board | CE1, CE2 |
| Autofocus coil (AFC) | 30 | U42, U41, U35 | CE7 |
| Gun shift and tilt | 29 | U15, U21, U9, U16 | CE4 |
| Dynamic focus and wobbler signal | 29, 30 | U42, U41, switch U18, then R52 (wobbler) or U24, U26 (dynamic focus) | Added to OL only |
| Stigmators, 8 coils | 31 | U32, U27–U31, U38, U23, U25, U36, U37 | CE5 |

**The three lens transistors are not on the board.** TR1 (OL), TR2 (CL1) and TR3 (CL2), type K405 (2SK405), sit on a heat sink and connect through CE10. *[S: 18]* A shorted one drives its lens at full current. An open one, or a loose CE10, leaves the lens at zero.

## Check the lens currents

Every lens current passes a sense resistor, and its test point shows it directly. Measure against RG1 (reference ground). All values are calculated from the drawing. *[C]*

| Test point | Lens | Sense resistor | Current | Range at the highest ACC reference (2.5 V) |
|---|---|---|---|---|
| TP1 | CL2 | R1, 3.3 Ω 5 W | TP1 ÷ 3.3 Ω | Follows kV only. TP1 = 0.486 × TP16. At most 1.22 V, 0.37 A |
| TP3 | CL1 | R4, 3.3 Ω 5 W | TP3 ÷ 3.3 Ω | 0.34 V to 1.40 V, 0.10 to 0.42 A. Never zero while TP16 is present |
| TP4 | OL | R5 and R6 in parallel, 1.65 Ω | TP4 ÷ 1.65 Ω | 0 to 1.57 V, 0 to 0.95 A |
| TP14 | Autofocus coil | R116, 24 Ω 1 W | TP14 ÷ 24 Ω | ±3.6 V, ±0.15 A |
| TP11, TP9 | Gun tilt X, Y | R30, R50, 2.2 Ω 3 W | ÷ 2.2 Ω | Both signs |
| TP8, TP10 | Gun shift X, Y | R20, R40, 2.2 Ω 3 W | ÷ 2.2 Ω | Both signs |

**"Tilt" and "shift" in this table are the names of the coils on sheet 29, not of single settings.** Each of the two settings from EOS drives both coils of its axis. The shift setting moves TP11 and TP8 by the same amount. The tilt setting moves TP11 fully and TP8 by 0.635 of that. Y does the same at TP9 and TP10. So a change at TP11 while only the shift is moved is no fault. *[S: 29; C]* [Formulas](../CD-electron-optics/EOS-V1.34/6-formulas-and-voltages.md#gun-alignment-board-ce-pk02132)

| Reference point | Expected |
|---|---|
| TP5 | −2.5 V |
| TP2 | +2.5 V |
| TP16, ACC reference | 0 to +2.5 V, rises with kV |
| TP17, TP15, stigmator X, Y before the split | −2.5 to +2.5 V. 0 V at the middle |
| TP7, TP6, TP13, TP12 | Gun alignment before the power amplifiers |

**If all lenses are wrong together,** measure TP5, TP2 and TP16 first. All lens values are multiplied by TP16.

**TP1 is the quickest health check.** No setting except the kV scaling at TP16 changes it. If TP1 is right, then TP5, TP16, ±5 V and the condenser supply +15 V CL are good, and data reached the kV converter U8. *[S: 28, 30]* It does **not** prove these:

- **TP4 wrong:** the objective has its own +24 V on CE3 pin 10. Measure it first.
- **TP3 and TP4 both wrong:** converter U7 and its own select lines from U33 and U34.
- TP2, the +2.5 V reference. The path to TP1 does not use it.

| Test point value | Lens output | Meaning |
|---|---|---|
| Correct | No effect on the image | Coil shorted, wrong connector, or not the lens |
| Zero, with the op amp output (U3, U4 or U5 pin 1) near +4 V | None | Coil open, supply missing, transistor open, CE10 loose |
| Too high, with the op amp output near −4 V | Lens too strong | Transistor shorted. **Switch off.** |

## Supplies

| Connector pins | Rail | Used by | Capacitor on CE |
|---|---|---|---|
| CE3 10, 9 | +24 V | Objective lens coil | C12 220 µF 50 V |
| CE3 8, 7 | +15 V CL | Condenser coils | C9 220 µF 50 V |
| CE3 6, 5, 4 | +6, 0, −6 V X | Gun alignment X | C24, C25 220 µF 10 V |
| CE3 3, 2, 1 | +6, 0, −6 V Y | Gun alignment Y | C26, C45 220 µF 10 V |
| CE8 6, 5, 4 | +15, 0, −15 V | Autofocus amplifier U35 | C109, C110 100 µF 25 V |
| CE8 3, 2, 1 | +5, 0, −5 V | All op amps and DACs | C111, C112, C92 220 µF 10 V |

They come from [regulators AD and AE](../AA-power-supply/3-regulators.md#which-rail-feeds-what). The interface side has its own +5 V from CD on CE9 B8, with C113 220 µF 10 V.

**The op amps run on ±5 V only.** *[S: 28]* So a DAC or reference problem never shows more than about 4 V.

## Connectors

| Connector | Pins | Goes to |
|---|---|---|
| CE1 | 5 WE + and 4 RD −: CL1. 3 GN + and 2 BK −: CL2. 1 BN shield | Condenser coils. **CL1 is the upper one,** by a [teardown](../../Research/lens-and-scan.md#inside-the-column) of another 5600LV |
| CE2 | 3 BK +, 2 RD −, 1 BN shield | Objective coil, through terminals TB1 and TB2. A service plug OL1 "for lens adj." hangs on the same terminals |
| CE4 | 2, 1 tilt X. 3, 4 shift X. 6, 5 tilt Y. 7, 8 shift Y. 9, 10 shield. Colours 1–8: GY, BE, RD, BN, BK, WE, YW, OE. 10 GN | Alignment coils. By the same teardown, tilt is the upper pair and shift the lower *[I]* |
| CE5 | 16-pin flat cable. One coil per pair | Stigmator coils |
| CE6 | 5 wobbler or dynamic focus in, 4 0 V. 3 autofocus signal out, 2 0 V. 1 shield | CH2 |
| CE7 | 3 BK, 2 RD, 1 GN shield | Autofocus coil |
| CE9 | Data from EOS. B8 +5 V, A8 0 V, **B7 beam blanking**, A7 LED, B6 write, A6 address, B5–A2 data, B1 shield | CD6 |
| CE10 | CL2: 2 drain, 3 gate, 4 source. CL1: 5, 6, 7. OL: 8, 9, 10. 1 shield | TR3, TR2, TR1 |

| CE5 coil | Out | Return | Amplifier | Stigmator |
|---|---|---|---|---|
| 1 | B5 | A5 | U37 | Y, TP15 |
| 2 | B6 | A6 | U36 | X, TP17 |
| 3 | A3 | B3 | U36 | Y, TP15 |
| 4 | A4 | B4 | U37 | X, TP17 |
| 5 | B1 | A1 | U25 | Y, TP15 |
| 6 | B2 | A2 | U23 | X, TP17 |
| 7 | A7 | B7 | U23 | Y, TP15 |
| 8 | A8 | B8 | U25 | X, TP17 |

Each stigmator coil has 47 Ω in series and a 34.8 Ω sense resistor from its return pin to 0 V. The voltage on a return pin ÷ 34.8 Ω is the coil current.

**Compare the four X coils with each other, and the four Y coils with each other, not all eight.** Each return pin should be −0.35 × TP17 for X or −0.35 × TP15 for Y, which is about 10 mA per volt and 25 mA at most. Each alignment trimmer changes a coil by up to about 10%, and two trimmers act on every coil, so single coils can differ by up to about 20%. With TP17 and TP15 both at 2 V, every return pin is near −0.7 V. One at zero while the others of its group work means an open coil or connector, or a dead amplifier (AN17358 "17358"). A whole group wrong points to TP17 or TP15, or U28, U30 and U32 before them. *[S: 31; C]*

LED LD1 (green) is driven by EOS. See [EOS](../CD-electron-optics/EOS-V1.34/1-hardware.md).

### Coil check with a multimeter

Machine off, key OFF, breaker off, mains plug out. Unplug the cable and measure **at the cable**, not at the board. Capacitors sit across the coils on the board.

| Cable | Pins | Expected | Coil |
|---|---|---|---|
| CE2 | 3 and 2 | About 18 Ω | Objective |
| CE1 | 5 and 4 | About 21 Ω | CL1 |
| CE1 | 3 and 2 | About 21 Ω | CL2 |

The values come from [another owner's 5600LV column](../../Research/lens-and-scan.md#coil-resistance), read from four videos, so allow about 10 %. **Warm coils read up to 10 % more:** about 20 and 23 Ω after hours of use. **Compare CL1 and CL2 with each other:** they should be nearly equal *[I]*. No reading means an open coil or cable. A much lower one means a short. Also measure from each coil to its shield pin 1 and to bare metal of the column: there should be no connection *[I]*.

## Adjustments

Only four trimmers, all for the stigmator alignment: VR1–VR4, 10 kΩ. They set how much the image shifts when the stigmators change.

| Trimmer | Axis |
|---|---|
| VR2 | X stigmator, vertical shift |
| VR4 | X stigmator, horizontal shift |
| VR1 | Y stigmator, horizontal shift |
| VR3 | Y stigmator, vertical shift |

**JEOL's note on sheets 27 and 31 (translated):** if the stigmator alignment runs out of range at the maximum end, change R83, R84, R89 and R90 from 75 kΩ to 150 kΩ. If it runs out at the minimum end, suspect the lens axis. Only sheet 27 gives the part (ERO-S2CKF1503, JEOL part number 33915039), says not to change the resistors in the second case, and says that the maximum is the clockwise end of the trimmer and the minimum the counterclockwise end.

These four were 150 kΩ before revision E (1999-02-28).

Everything else is set by numbers from EOS.

## Beam blanking on this board

The signal on CE9 B7 switches U12 and U18. They disconnect the normal gun alignment values and send fixed ones instead, which pushes the beam aside. *[S: 29]* 

While the beam is blanked, the gun alignment test points must show fixed values: TP11 and TP9 about −1.1 V, TP8 and TP10 about +0.7 V. *[C]* If they show this all the time, the blanking line is stuck.

**The JSM-5500 version cannot blank the beam.** The line reaches U12 and U18 there too, but those switch halves are not connected to anything. *[S: 25]*

A stuck blanking line gives a dark image with a good HT, and strange gun alignment readings. The two sources of that line are on [the EOS page](../CD-electron-optics/EOS-V1.34/1-hardware.md#u17-pins).

## At power-on, and when something is missing

| Case | What the board does |
|---|---|
| Power-on | No converter or latch is cleared by the wiring. **Lens, stigmator and gun alignment currents are unknown until EOS writes them,** within the limits in the table above *[S: 28 to 31]* |
| Data cable CE9 unplugged | All currents stay as they were. LD1 is dark, because its +5 V comes through CE9. The beam is **not** blanked, because blanking needs current through PC1 *[S: 28, 29]* |
| EOS stopped | All currents stay as they were, and so does the blanking *[S: 19, 28]* |
| CE6 unplugged | No wobbler and no dynamic focus. R111 holds the input at 0 V *[S: 30]* |
| CE10 loose | All three lenses at zero *[S: 30]* |
| +24 V missing | Objective lens off, condensers good *[S: 28, 30]* |
| +15 V CL missing | Both condensers off, objective good *[S: 28, 30]* |
| +5 or −5 V missing | The reference fails and TP16 with it. No lens works as it should *[S: 28, 30]* |
| ±15 V on CE8 missing | No current in the autofocus coil. Lenses and stigmators do not use it *[S: 28, 30]* |
| ±6 V of one axis missing | No gun shift and tilt in that axis *[S: 28, 29]* |
| HT OFF | Nothing changes in hardware. The lenses keep their current *[S: 28 to 31]* |

The dynamic focus and the wobbler share one path. Bit 0 of latch U22 (WOBB_ON) at **0** sends the signal to the wobbler resistor R52, at 1 to the dynamic focus. *[S: 28, 29]*

## Parts that wear

| Part | Value | Why |
|---|---|---|
| R1, R4, R5, R6 | 3.3 Ω 5 W | Run warm all day. Check solder joints. On Filipe's board they sit on the solder side, so their places on the front look empty *[P]* |
| R20, R30, R40, R50 | 2.2 Ω 3 W | Same |
| C1, C10, C11 | 10 µF 35 V, tantalum | Across the lens coils. Old tantalum capacitors tend to fail as a short *[I]*. **Use 50 V for C11:** it sits on the +24 V objective coil, and JEOL itself changed it to 50 V on the later sheet 26 *[S: 26, 30; P]* |
| Capacitors in the supply table | | |
| TR1–TR3 | 2SK405 | On a heat sink. Obsolete. A replacement needs a similar gate threshold, because the op amps can give only about 4 V *[I]* |
| U9, U16, U35 | TA7272 | Power op amps. Obsolete |

## Revisions

| Revision | Date | Change |
|---|---|---|
| A | 1996-10-07 | No change marked in the circuit. The date is crossed out on sheets 29 to 31 |
| B | 1997-05-20 | Gun shift and tilt mixing (RB6, RB7, RB9, RB10), and a ground on one stigmator channel |
| C | 1997-07-23 | R52 100 → 110 kΩ, wobbler size |
| D | 1998-10-19 | R120, R121, R122 added: about 1 mV of negative offset on OL and CL1, probably so that they reach zero *[C; purpose I]* |
| E | 1999-02-28 | R83, R84, R89, R90 150 → 75 kΩ. Filipe's board has 75 kΩ *[P]* |

Labels on the drawing that are wrong: CE9 comes from "PK02131 CD2". It is CD6 on PK02161. CE6 goes to "PK02133 CN23". It is CH2. TM2 is printed "GRD" on sheet 31, but it is wired to 0 V. TM3 is called GUARD on sheet 18, where the shield of the CE5 cable ends on it, and GND on sheet 28. On the board it is 0 V, not chassis: the chassis point is TM1.
