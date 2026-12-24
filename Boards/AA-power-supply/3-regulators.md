# AA: transformers, regulators and filters

Boards AC, AD, AE and AF. Sheets 2 and 7 to 10.

> **⚠ The unregulated side of these boards holds charge.** AD regulators B and E have two 3300 µF 80 V capacitors each, at well above 50 V. The HT board rail +43 V on AC has another. Discharge them through a resistor and measure.

## Which rail feeds what

| Missing | Regulator | Fuses | LED | 0 V lug | Goes to |
|---|---|---|---|---|---|
| ±15 V, image shift amplifier | AD A | F1, F2 2 A | LD1, LD2 | TP1, TP2 | CF13 |
| ±48 V, vertical scan | AD B | F3, F4 2 A | LD3, LD4 | TP3, TP10 | CF2 pins 4–1 |
| ±48 V, horizontal scan | AD E | F9, F10 2 A | LD9, LD10 | TP8, TP7 | CF2 pins 8–5 |
| ±6 V, gun alignment Y | AD C | F5, F6 3 A | LD5, LD6 | TP5 | CE3 pins 3–1 |
| ±6 V, gun alignment X | AD F | F11, F12 3 A | LD11, LD12 | TP6 | CE3 pins 6–4 |
| ±15 V, option | AD D | F7, F8 2 A | LD7, LD8 | TP9, TP4 | AD7, free. With a motor stage it feeds [board EF](../../Hardware/options.md#motor-stage-supply) *[S: 76]* |
| ±15 V, lens electronics | AE A | F1, F2 0.8 A | LD1, LD2 | TP4 | CE8 pins 6–4 |
| +24 V, objective lens | AE B | F3 2 A | LD3 | TP3 | CE3 pins 10, 9 |
| +15 V, condenser lenses | AE B | F4 2 A | LD4 | TP2 | CE3 pins 8, 7 |
| ±5 V, lens electronics | AE C | F5, F6 2 A | LD5, LD6 | TP1 | CE8 pins 3–1 |
| +15 V, scan boards | AC | F3 0.5 A | LD1 | TP2 | CH7, CF6 pin 5 |
| +5 V, scan boards | AC | F2 2 A | LD2 | TP1 | CH7, CF6 pin 3 |
| −5 V, scan boards | AC | F1 2 A | LD3 | TP1 | CH7, CF6 pin 1 |
| +20 V, detector | AC | F7 2 A | none | TP4 | DH5 pin 8 |
| −20 V, detector | AC | F6 1 A | none | TP4 | DH5 pin 5 |
| +10 V, detector | AC | F5 2 A | none | TP3 | DH5 pin 4 |
| −10 V, detector | AC | F4 2 A | none | TP3 | DH5 pin 1 |
| +43 V, HT | AC | F12 2 A | none | none, TP6 was removed | BJ7 pin 8, 0 V on pin 7 |
| +20 V, HT | AC | F11 2 A | none | TP5 | BJ7 pin 6 |
| −20 V, HT | AC | F10 0.8 A | none | TP5 | BJ7 pin 3 |
| +35 V, HT | AC | F9 2 A | none | TP5 | BJ7 pin 2 |
| Mains sync | AC | F8 0.8 A | none | | NP2 |
| 6.3 V AC, airlock lamp (option) | AC | F8 0.8 A | none | | AC4 |

**Every "TP" on these boards is a 0 V screw lug, not a voltage.** Each carries an earth wire. Use it for the black probe and measure at the output plug. The +43 V rail has no lug since revision B (1998-03-20): its 0 V is joined to the others only further on, at BJ.

**Use slow fuses with a spring (GDL).** On terminus' board F9 is a plain wire fuse, so it was replaced once. [Details](../../sem-ffy00-parts.md#an-odd-fuse-in-terminus-power-supply).

F8 on AC feeds both the airlock lamp and the mains sync. **A shorted airlock lamp takes the sync away.** *[S: 7, 66]*

**The detector and HT rails have no LED on these boards.** A blown fuse there cannot be seen here. For the four HT rails, look at [the LEDs on BJ](#if-a-bridge-rectifier-fails). The regulators for them sit on the [detector chassis](../DH-video-control/README.md) and on [BJ](../BJ-high-voltage/circuits.md).

**If the picture is squashed or gone in one direction only,** check AD B (vertical) or AD E (horizontal) before suspecting CF.

## Expected voltages

| Rail | Expected | How it follows |
|---|---|---|
| ±15 V of AD A and D | 15.0 V | LM317 with 121 Ω and 1.33 kΩ. *[C]* |
| ±48 V of AD B and E | 49.3 V with revision C (R 11.5 kΩ), 47.4 V before (12.1 kΩ) | 12 V zener, op amp, 35.7 kΩ. *[C]* Revision C is from 2000-06-08 |
| +24 V of AE B | 24.1 V | LM317 with 121 Ω and 2.21 kΩ. *[C]* |
| +15 V of AE B | 15.0 V | LM317 with 121 Ω and 1.33 kΩ. *[C]* |
| ±6, ±5 and the other ±15 V | Nominal, about ±4% | Fixed regulators 78xx and 79xx |
| +43, +35, ±20, ±10 V | About the printed value under load, higher without load | Unregulated |

**AC, AD and AE have no trimmer.** A wrong voltage there is a fault, not a setting. *[S: 7, 8, 9]* The ready-made modules PS1 to PS5 are not drawn inside. The LDA series is [adjustable](1-distribution.md), so a slightly wrong +24, +12 or ±5 V from them can be a moved setting.

## Transformers

Both have the same primary taps: 4 = 105 V, 3 = 100 V, 2 = 95 V, 1 = 0 V, 0 = screen (earth). Both are wired to 100 V.

**T1 (E00084-2), fuse F7**

| Winding | Rating | Goes to |
|---|---|---|
| 30–29 | 5.5 V 0.5 A | AC3, mains sync |
| 28–27, 26–25 | 9.2 V 3 A each | AD6 and AD12 in parallel: regulators C and F |
| 24–23 | 16.2 V 1.6 A | AE4: +15 V condenser |
| 22–21 | 23.3 V 1.6 A | AE4: +24 V objective |
| 20–19, 18–17 | 16.2 V 0.5 A | AE2: ±15 V |
| 16–15, 14–13 | 8.5 V 1.4 A | AE6: ±5 V |
| 12–11, 10–9 | 16.2 V 1.4 A, 0.8 A | AC3: ±20 V detector |
| 8–7, 6–5 | 8.5 V 1.4 A | AC3: ±10 V detector |

**T2 (E00083-2), fuse F8**

| Winding | Rating | Goes to |
|---|---|---|
| 34–33 | 35 V 1.4 A | AC5: +43 V HT |
| 32–31 | 28 V 1.4 A | AC5: +35 V HT |
| 30–29, 28–27 | 16.2 V 0.5 A | AD8: option regulator D |
| 26–25, 24–23 | 16.2 V 1.4 A | AC5: ±20 V HT |
| 22–21, 20–19 | 16.2 V 1.4 A | AD2: regulator A |
| 18–17, 16–15 | 42.2 V 1.4 A | AD10: regulator E |
| 14–13, 12–11 | 42.2 V 1.4 A | AD4: regulator B |
| 10–9 | 16.2 V 0.3 A | AC2: +15 V scan boards |
| 8–7, 6–5 | 8.5 V 1.4 A | AC2: ±5 V scan boards |

**F7 blown:** no lens electronics, no lens current, no gun alignment, no detector, no sync. HT and scan ±48 V stay.
**F8 blown:** no HT supply, no ±48 V, no logic supply on CH and CF, no ±15 V for the image shift and none for a motor stage. *[from the tables above]*

## AC (RGLTR-1), sheet 7

| Rail | Rectifier | Capacitor | Regulator |
|---|---|---|---|
| +20 V, −20 V detector | D13 for +20, D14 for −20, SB204 | C19, C24 6800 µF 35 V | none |
| +10 V, −10 V detector | D15 for +10, D12 for −10, SB204 | C21, C17 6800 µF 35 V | none |
| +43 V HT | D19 RS604 | C31 3300 µF 80 V | on BJ |
| +20 V, −20 V HT | D18 for +20, D17 for −20, SB204 | C28, C30 6800 µF 35 V | on BJ |
| +35 V HT | D16 RS604 | C27 6800 µF 50 V | on BJ |
| +15 V scan boards | D11 SB204 | C13 6800 µF 35 V | U3 7815 |
| +5 V scan boards | D10 SB204 | C12 6800 µF 35 V | U1, 78T05 since revision C (1999-10-13), 7805 before |
| −5 V scan boards | D9 SB204 | C11 6800 µF 35 V | U2 7905 |

Bleeders on the detector and HT rails: 15 kΩ ½ W each. With a good bleeder the +43 V capacitor needs about four minutes to empty. *[C]* A bleeder can be open, so measure. Mains sync: 5.5 V AC through R11 620 Ω into PC1 (PC817), output on AC1 pin 2 with 1.2 kΩ pull-up to the +5 V that NP sends on pin 3.

Output plugs: AC7 → DH5, AC6 → BJ7, AC8 → CH7, AC9 → CF6, AC1 → NP2. AC10 has the same pins as AC8 and AC9 and is free, or feeds an ACU at AT20. Sheet 7 still names an older partner, PK02135 plug CJ6, which is not in the book.

| Plug | Pins |
|---|---|
| AC6 (7 pins) | 7 +43 V, 6 its own 0 V, 5 +20 V, 4 0 V, 3 −20 V, 2 +35 V, 1 0 V |
| AC7 | 8 +20, 7 0 V, 6 0 V, 5 −20, 4 +10, 3 0 V, 2 0 V, 1 −10 |
| AC8, AC9, AC10 | 5 +15, 4 0 V, 3 +5, 2 0 V, 1 −5 |
| AC1 | 3 +5 V in, 2 sync, 1 0 V |

## AD (RGLTR-2), sheet 8

| Regulator | Capacitors | Circuit |
|---|---|---|
| A, D | 6800 µF 35 V each (A: C2, C7. D: C12, C19) | LM317, both rails, so the negative rail is a second floating positive supply. 47 µF 50 V at the adjust pin, 100 µF 25 V out |
| B, E | 3300 µF 80 V each (B: C30, C22. E: C36, C42) | Discrete. Pass transistor D718, driver D381, op amp 358, 12 V zener reference. 47 µF 100 V out |
| C, F | 6800 µF 35 V each (C: C46, C52. F: C57, C63) | 7806 and 7906. 220 µF 10 V out |

| Rail | Pass, driver, limiter | Op amp |
|---|---|---|
| B +48 V, B −48 V (vertical) | TR9, TR4, TR2. TR12, TR5, TR3 | U3. U4 |
| E +48 V, E −48 V (horizontal) | TR1, TR10, TR6. TR7, TR11, TR8 | U9. U10 |
| A, D | | LM317: U1, U2. U7, U8 |
| C, F | | 7806 and 7906: U5, U6. U11, U12 |

**Current limit of B and E:** three 2.2 Ω 1 W resistors in parallel (0.73 Ω), a C1815, and a divider of 620 Ω and 22 kΩ. This folds back: about 2.8 A at full voltage, but only about 0.9 A into a short. *[C, with 0.65 V]* So a shorted load gives a low voltage and a dim or dark LED while the fuse may stay whole. Unplug CF2 and measure again.

Two outputs in series share one 0 V, so a failed half usually leaves the other half working.

## AE (RGLTR-3), sheet 9

| Regulator | Capacitors | Circuit |
|---|---|---|
| A ±15 V | C9, C12 6800 µF 35 V | U1 7815, U2 7915 |
| B +24 V | C4 6800 µF 50 V | U3 LM317 |
| B +15 V | C2 6800 µF 50 V | U4 LM317 |
| C ±5 V | C6, C8 6800 µF 35 V | U5 7805, U6 7905 |

The two rails of B have separate grounds until they reach CE.

## If a bridge rectifier fails

**It happened three times on another JSM-5600LV in 14 years.** Once the rotary pump did not start, twice the gun had no current. The paper names no board and no part. *[[report](../../Research/owners-and-repairs.md#six-faults-of-a-jsm-5600lv-in-14-years)]* Below is what our drawings allow.

### Every bridge on AC, AD and AE

29 bridges, one for each winding, each behind its own fuse. The drawings give the type but no rating. *[S: 7, 8, 9]*

| Board | Bridge | Type |
|---|---|---|
| AC | D9 −5 V, D10 +5 V, D11 +15 V (scan). D12 −10 V, D13 +20 V, D14 −20 V, D15 +10 V (detector). D17 −20 V, D18 +20 V (HT) | SB204 |
| AC | D16 +35 V, D19 +43 V (HT) | RS604 |
| AD | A: D7, D8. B: D19, D20. C: D25, D26. D: D33, D34. E: D45, D46. F: D51, D52. The first is the plus rail | RS604 |
| AE | A: D2 +15 V, D5 −15 V. B: D9 +24 V, D12 +15 V. C: D16 +5 V, D19 −5 V | SB204 |

**Each board counts from D1 again.** D19 exists on AC, AD and AE, so always name the board.

| Type | Rating, from today's data sheets | Source |
|---|---|---|
| RS604 | 400 V, 6 A with a heat sink, only 2.5 A in free air | [Good-Ark](https://pdf.digi-electronics.com/pdf/1071/RS604-datasheet.pdf) |
| SB204 | 2 A, surge 60 A. 400 V by the usual numbering *[I]* | [Diotec](https://www.alldatasheet.com/datasheet-pdf/pdf/144520/DEC/SB204.html), summary page only |

The maker JEOL used is not known, so compare with the print on the part. **Another maker sells a single Schottky diode for 20 to 100 V under the name SB204.** That is not a bridge and does not fit. The highest peak on these boards is about 60 V (42.2 V windings), so voltage is not critical for a substitute. Current, size and pin order are. *[C, I]*

### Gun without current: D16 to D19 on AC

**Confirmed on the drawings, as far as they go.** These four are the only bridges on the regulator boards that feed the HT board. *[S: 7, 17]* That the paper means one of them is inferred.

| Dark on BJ | Bridge on AC | Fuse on AC | Winding |
|---|---|---|---|
| LD1, +39 V | D19 RS604 | F12 2 A | 35 V 1.4 A |
| LD4, +30 V | D16 RS604 | F9 2 A | 28 V 1.4 A |
| LD5, +15 V | D18 SB204 | F11 2 A | 16.2 V 1.4 A |
| LD6, −15 V | D17 SB204 | F10 0.8 A | 16.2 V 1.4 A |

The LEDs sit after the regulators on BJ, so a dead regulator looks the same. [What each one stops, and how to go on](../BJ-high-voltage/HT-V1.21/3-troubleshooting.md#one-supply-led-is-dark).

### Rotary pump does not start: inside PS5, PS1 or PS2

**No bridge on AC, AD or AE can stop the pump.** They hang on T1 and T2, in the other half of the unit. *[S: 1, 2]* The control board has no bridge either, and the two rectifiers drawn in the low vacuum box are single diodes. *[S: 6, 58]* So the bridge was probably at the mains input of a switching supply. *[I]* These are not drawn inside.

The paper gives one more clue: a **green LED was dark.**

| Supply | Fits the clue? *[I]* | Also stops |
|---|---|---|
| **PS5**, +12 V | **Best.** LD1 on the control board shows this supply. Its type, MPG4361, is [green in the maker's list](https://www1.futureelectronics.com/doc/STANLEY/MPG4361F.pdf) (there with a final F) | Everything, not only the pump. The paper does not say so |
| PS2, +5 V | Possible. The green LEDs on the vacuum board go dark | The whole vacuum board |
| PS1, +24 V | Possible. The valve LEDs on the vacuum board stay dark | Valves and pump heater |

The supplies themselves probably have no LED: [Cosel's data sheet](https://www.datasheets.com/cosel/lda100w-3-r/datasheet.pdf) for the later LDA10F and LDA50F lists none, not even as an option. For PS1 (100 W) this was not checked. **So the drawings cannot decide between the three.** Measure in [this order](../../Hardware/power-on-and-interlocks.md#chain-1-pumps-and-valves).

### Testing one

> **⚠ Mains plug out, and measure the large capacitor first.** The switching supplies hold rectified mains, up to about 140 V on a 100 V supply, also after switching off. *[C, I]*

1. Check the fuse in front of the bridge. A shorted bridge usually blows it, an open one does not. *[I]*
2. Diode test between each AC pin and each DC pin: about 0.5 V one way, open the other way. Near 0 V both ways is a short. In the board, the capacitor and the winding can mislead, so take the part out if in doubt. *[I]*
3. If a new fuse blows with a good bridge, test the capacitor behind it. *[I]*

One open diode of the four leaves a weak supply with strong 50 Hz ripple, and the LED can stay lit. *[I]*

## AF, filter board

Sheet 10. Every filter is a BNX002 block. An open one kills everything behind it. FL6, FL7 and FL8 are the exception: they are in parallel, so one open filter only loads the other two more. *[S: 10, 45]*

| Filter | From | To |
|---|---|---|
| FL1 | PS3 +5 V | AF10 (operation panel), AF2 (BJ), AF9 (CD), **and the +5 V of the three reset lines AF4, AF5, AF6** |
| FL2 | PS3 +5 V | AF8 and OT3 pin 3 (NP) |
| FL3 | PS4 −5 V | AF9 (CD), AF8 (NP) |
| FL4 | PS2 +5 V | AF12 (FH) |
| FL5 | PS5 +12 V | AF14 (PS CTRL) |
| FL6, FL7, FL8 | PS1 +24 V | AF16 (FH) |

| Input plug | From | Plus | Minus |
|---|---|---|---|
| AF17 | PS1, +24 V | 8, 7, 6 | 3, 2, 1. Pins 5 and 4 are joined to 6 and 1 |
| AF11 | PS2, +5 V | 4, 3 | 2, 1 |
| AF1 | PS3, +5 V | 4 (to FL1), 3 (to FL2) | 2 (FL1), 1 (FL2) |
| AF7 | PS4, used as −5 V | 4, 3, which become 0 V | 2, 1, which become −5 V |
| AF13 | PS5, +12 V | 4, 3 | 2, 1 |

AF11, AF7 and AF13 are the same 4-pin type (XH4) with different voltages. **Mark them before you unplug them.** AF1 is a larger type (VH4). *[S: 10]*

PS3 feeds FL1 and FL2 through separate pins. One bad plus pin in AF1 therefore takes away only part of the +5 V loads: pin 4 the FL1 row, pin 3 the FL2 row. *[S: 10; I]*

AF15 (pins 3 and 1) only passes the coil of RY1 through to AF16 pins 5 and 4. OT2 to OT5 are sockets for an older cable type ("OLD TYPE" on the sheet).

**The labels at OT4 are swapped on the drawing.** They say the opposite of the wiring next to them. By the wiring, pins 4 and 3 are 0 V and pins 2 and 1 are −5 V. Measure before connecting anything there.

## If you replace capacitors

These have run warm since about 2000 and are the first suspects for ripple. *[I]* All large ones are listed above. The small ones are 47 µF 50 V, 47 µF 100 V, 100 µF 25 V and 220 µF 10 V. The full list for the machine is in [fuses and wear](../../Hardware/fuses-and-wear.md).

Signs: hum bars or a wavy edge at mains frequency, an LED that flickers, a regulator that drops out when the lens or scan current rises. Those bars stand still in the picture when the scan is locked to the mains. *[I]*
