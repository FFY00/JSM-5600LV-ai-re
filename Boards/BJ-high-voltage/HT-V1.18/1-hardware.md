# Hardware

> **⚠ High voltage.** Read [the warning in the README](README.md) first. This page names dangerous points so that you can stay away from them. It is not a list of places to measure.

Source marks are explained in the [README](README.md#how-far-to-trust-each-statement).

## The three parts

| Part | Drawing | Sheets | What it does | Danger |
|---|---|---|---|---|
| **BJ**, HT I/O board | PK02122 | 15–17 | Processor, DACs, load current ADC, bias motor drive | Low voltage, up to 43 V |
| **BH**, HT DRIVE board | PK02121 | 13–14 | Regulators and drivers for the oil tank | **About 550 V** |
| **BB**, oil tank | PK02120 | 11–12 | Transformers, multiplier, bias resistors | **Up to 30 kV** |

The BJ photo shows PP02122-4 with a U21 label reading V1.18. *[P]* The drawing is older, so details may differ.

## Interlock

HT READY is a contact on the EVAC board (FH2) wired to BJ1 pins 3 and 2. *[S: 16, 45]* When it is closed, current flows from +15 V through R97 on BH, LED LD2 and optocoupler PC12 on BJ, the contact, and back to two optocouplers on BH: *[S: 13, 14, 16]*

- **PC1** enables the accelerating voltage regulator.
- **PC2** lights LD1 on BH. Through relay RY3 it lets oscillator U2 run. U2 drives the HT and detector transformers.

With the contact open, the HT and the detector supply cannot run, whatever the firmware does.

**The filament should stop too,** because its transistors TR3 and TR1 are driven from the detector transformer T2 and cannot run by themselves. *[S: 11, 14; I, not measured]* [How](../HT-V1.21/1-hardware.md#what-ht-ready-and-ht-on-switch-off-and-what-they-do-not). Earlier editions said the opposite. After the [filament fault](3-troubleshooting.md#filament-stays-at-maximum-after-ht-off), full power comes at the next HT ON.

## MCU pins (U21, H8/338)

All outputs on P9 are **active low**.

| Pin | Port | Signal | Low means | High means |
|---|---|---|---|---|
| 25 | P9.7 | HT-ON | HT on, RY3 and RY4 pulled in | Off. RY4 discharges the ACC supply through 560 Ω |
| 69 | P2.0 | ACC-ON | Accelerating voltage on, RY6 | Off |
| 27 | P9.5 | DET-ON | Detector 10 kV on, RY8 | Off |
| 32 | P9.0 | PMT-ON | Photomultiplier supply on | Off |
| 28 | P9.4 | BEI/SEI | BEI, RY10 | SEI |
| 29 | P9.3 | Range | High range, 4 to 30 kV, RY5 | Low range, 0.5 to 3 kV |
| 30 | P9.2 | Series/parallel | HT transformer primaries in series, RY1 and RY2 | Parallel |
| 31 | P9.1 | COLL | Low collector voltage, RY9 ([may have no effect](#collector-voltage)) | Normal |
| 26 | P9.6 | not used | | |

*[S: 13, 14, 15; F: 1D08, 1DA2, 1AFC]*

| Pin | Port | Signal |
|---|---|---|
| 5 | P8.0 | HT READY from EVAC. Low = ready |
| 6 | P8.1 | Filament monitor. Low = current flows |
| 63 | P2.5 | Starts a load current conversion (ADC U14) |
| 62, 61 | P2.6, P2.7 | RS485 driver and receiver enable (U27) |
| | P7 | Load current, 8 bits from U14 |
| | P4 | DAC data, inverted |
| | P6.0 to P6.3 | Latch strobes for the four DACs |
| | P5.0, P5.1 | RS485 transmit, receive |

*[S: 15, 16; F: 1A36, 2CC0, 336C]*

## DACs

| Strobe | Latch, DAC | Sets | Test point on BJ |
|---|---|---|---|
| P6.0 | U16, U10 | Accelerating voltage | TP1, 0 to 9.96 V |
| P6.1 | U17, U11 | Filament | TP4, 0 to **−6.63 V**, negative |
| P6.2 | U18, U12 | Bias, coarse motor | TP6. Actual position on TP5 |
| P6.3 | U19, U13 | Bias, fine motor | TP3. Actual position on TP2 |

*[S: 16; voltages are C]* **Every test point for every kV, filament and bias setting, and how TP5 and TP2 relate to TP6 and TP3: [expected voltages](../HT-V1.21/5-expected-voltages.md).** They hold for this version too, except the 2002 values, which are from Filipe's machine. TP7 is the load current. The bias motors follow the DAC with an analogue circuit. **The firmware never checks that they arrived.** *[S: 16; F: 2A76, 2AB0]*

The 1000 MΩ feedback resistor and R13 (332 kΩ) on BH give 30 kV at TP1 = 9.96 V in the high range. This confirms the scale independently. *[S: 11, 14; C]*

Expected TP1: *[F: 1BF2–1C54; C]*

| kV | Range | DAC | TP1 |
|---|---|---|---|
| 30 | high | 255 | 9.96 V |
| 25 | high | 213 | 8.32 V |
| 20 | high | 170 | 6.64 V |
| 15 | high | 128 | 5.00 V |
| 10 | high | 85 | 3.32 V |
| 5 | high | 43 | 1.68 V |
| 3 | low | 255 | 9.96 V |
| 2 | low | 170 | 6.64 V |
| 1 | low | 85 | 3.32 V |
| 0.5 | low | 43 | 1.68 V |

TP1 shows the **requested** voltage. It is there with HT off, and it does not prove that the output is right or that it is off.

## LEDs

| LED | Meaning |
|---|---|
| BJ LD2 | Current in the whole HT READY loop: BH, BJ2, BJ1, contact on FH2 |
| BJ LD3 | More than about 0.4 A flows into the filament transistors (0.6 V over R99, 1.5 Ω, switches TR12 on) *[S: 14; C]*. It should be dark with HT off. **Lit with HT off means the filament is being heated, against the drawing. Please report it** *[I]* |
| BJ LD1, LD4, LD5, LD6, LD7 | +39 V, +30 V, +15 V, −15 V, +5 V present |
| BH LD1 | HT READY reached the drive board |

*[S: 14, 16, 17]* **No LED shows that high voltage is present or absent.**

## Connectors on BJ

| Connector | Use |
|---|---|
| BJ1 | HT READY from EVAC |
| BJ2, BJ4 | To BH: signals, supplies |
| BJ3 | Bias motors and position sensors in the tank. Motors on 8/7 (coarse) and 10/9 (fine) |
| BJ7 | 43, 20, 20 and 35 V in, from RGLTR-1 |
| BJ10 | +5 V in |
| BJ11 | PMT-ON |
| BJ12, BJ13 | RS485. Without an LV board, a plug with a 150 Ω resistor closes the bus at BJ13 *[S: 12]*. The drawing calls that resistor R10 too, but R10 on this board is another part: 10 kΩ in the reset delay *[S: 15]* |
| BJ15 | Reset in, from the EVAC board FH15 *[S: 12; P]*. Pin 3 is + |
| BJ14 | Reset out to the LV board, FP4 *[S: 57; P]*. Wired in parallel with BJ15 |

**Only the key switch in the START position, and switching the power on, can reset this board.** Restarting the PC or FIS, or stopping the RS485 bus, does not. *[S: 1, 6, 10, 12, 15, 44, 57]* The boards have only an optocoupler input on the reset line, so they cannot send a reset. For the FIS board of this machine that comes from [its parts in the photo](../../NM-image-processor/FIS-V1.32/1-hardware.md), because the drawing shows a later FIS board. *[P, I]* The path step by step is on the [V1.21 page](../HT-V1.21/1-hardware.md#what-can-reset-this-board).

*[S: 15–17]* Ground points: G1, G2 and TM1 are analog, G3 and TM2 are the +5 V ground, TM3 is the frame. [They are separate](../HT-V1.21/1-hardware.md#the-three-grounds-of-this-board).

## Dangerous points: do not touch, do not probe

| Where | What |
|---|---|
| Oil tank, HT cable, gun, Wehnelt | Up to **−30 kV**. The filament supply and bias resistors float at this voltage. *[S: 11; polarity is I]* |
| Detector output of the tank | **10 kV** |
| BH9 | About **+550 V** and **−120 V** |
| BH8 | **+300 V** or −39 V, to the detector collector |
| Transistors, relays and transformer connections on BH | Pulsed and rectified voltages well above the supply rails |
| Tank connectors BF1, BF2 and cables to BH17, BH19, BH20, BH7 | Drive and feedback. Unplugged feedback can make a regulator run to its maximum *[I]* |

*[S: 11–14]*

**Switches S1, S2 and S3 on BH (AUTO/MAN).** In MAN they bypass the regulators for the HT, detector and filament supplies and use VR2, VR3 and VR4 instead. *[S: 14]* In that position neither the firmware nor the kV display controls the output. Leave them in AUTO.

The tank also contains the two bias resistors, VR2 (20 MΩ, marked as changed to 25 MΩ) and VR1 (2 MΩ, marked as changed to 5 MΩ), turned by the motors through an insulated drive. *[S: 11]*

## Collector voltage

Relays RY10 (BEI/SEI) and RY9 (COLL) choose what BH8 delivers. *[S: 14]*

| Selection | Relays | Source |
|---|---|---|
| BEI | RY10 on | Negative, about −39 V as labelled, from the −120 V input |
| SEI | both off | Positive, through R104 from the +550 V input |
| SEI, COLL low (8 kV and below) | RY9 on | **As drawn, the same as normal.** Originally a lower tap through R102 |

Revision A of the drawing crosses out R102 and joins the two positive paths. On a board with that change, the "low" setting makes no difference. *[S: 14; that the join belongs to revision A is I]* The BH board itself has not been checked for it.
