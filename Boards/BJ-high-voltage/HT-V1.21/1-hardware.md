# Hardware

> **⚠ High voltage.** Read [the warning in the README](README.md) first. Only points on the low voltage BJ board are named as measuring points.

Source marks are explained in the [README](README.md#how-far-to-trust-each-statement). Connectors, expected DAC voltages and a list of dangerous points are in the [V1.18 hardware page](../HT-V1.18/1-hardware.md). They are the same board as drawn.

Filipe's board is **PP02122-4**, the revision printed on sheet 15. The label on U21 reads "PS00010 55/56, HT BJ U21, VER 1.21". *[P: `Board Close-ups (FFY00)/BJ.jpg`; S: 15]*

## The three parts

| Part | Sheets | What it does | Danger |
|---|---|---|---|
| **BJ**, HT I/O board | 15–17 | Processor, DACs, load current ADC, bias motor drive | Low voltage, up to 43 V |
| **BH**, HT DRIVE board | 13–14 | Regulators and drivers for the oil tank | **About 550 V** |
| **BB**, oil tank | 11–12 | Transformers, multiplier, bias resistors | **Up to 30 kV** |

## Processor pins (U21, H8/338)

The P9 outputs and P2.0 are **active low**.

| Pin | Port | Signal | What it drives on BH |
|---|---|---|---|
| 25 | P9.7 | HT-ON | RY3 lets oscillator U2 run, RY4 releases the accelerating voltage regulator |
| 69 | P2.0 | ACC-ON | RY6, accelerating voltage driver |
| 27 | P9.5 | DET-ON | RY8, detector 10 kV driver |
| 32 | P9.0 | PMT-ON | Photomultiplier supply, through BJ11 |
| 28 | P9.4 | BEI/SEI | RY10. Low = BEI |
| 29 | P9.3 | Range | RY5. Low = 4 to 30 kV, high = 0.5 to 3 kV |
| 30 | P9.2 | Series/parallel | RY1 and RY2. Low = series, 0.9 kV and below |
| 31 | P9.1 | Collector | RY9. Low = low collector voltage |

*[S: 13, 15; F: 1D1A, 1D96–1DE2, 2AAC]*

| Pin | Port | Signal |
|---|---|---|
| 5 | P8.0 | HT READY from the EVAC board. Low = ready |
| 6 | P8.1 | Filament monitor. Low = current flows |
| 52–59 | P4 | Data to the four output latches, inverted |
| 33 | P6.0 | Latch strobe: accelerating voltage (TP1) |
| 34 | P6.1 | Latch strobe: filament (TP4) |
| 35 | P6.2 | Latch strobe: bias, coarse motor (TP6, actual position TP5) |
| 36 | P6.3 | Latch strobe: bias, fine motor (TP3, actual position TP2) |
| 43–50 | P7 | Load current from ADC U14 (input on TP7) |
| 63 | P2.5 | Starts a load current conversion |
| 22, 21 | P5.0, P5.1 | RS485 transmit, receive |
| 62, 61 | P2.6, P2.7 | RS485 driver and receiver enable |

*[S: 15–17; F: 1A3A, 2D02, 3414]*

## What can reset this board

**Only the key switch in the START position, and switching the power on.** Restarting the PC or FIS, or stopping the RS485 bus, does not. *[S: 1, 6, 10, 12, 15, 44, 49, 57]*

The reset line is one pair of wires, +5 V and RES. Every board on it has only the input LED of an optocoupler there, so **boards can receive a reset but none of them can send one.**

| Step | Where | Sheet |
|---|---|---|
| 1 | Key switch in START energises relay RY2 on the PS CTRL board | 6 |
| 2 | An RY2 contact connects RES to 0 V, on AB2 | 6 |
| 3 | The filter board passes it to EOS (CD2), FIS (NM8) and, through A-17, **EVAC (FH5)** | 1, 10 |
| 4 | **EVAC passes it on from FH15 to BJ15 on this board.** BJ15 and BJ14 are wired in parallel | 12, 15, 44 |
| 5 | On an LV machine it goes on from BJ14 to the LV board, FP4 | 57 |
| 6 | Here, PC13 discharges C4, and U20 pulls the reset pin of U21 low | 15 |

- **Both cables are in the photos of both machines:** orange, red and brown on BJ15, as on sheet 12, and a grey cable with black, white and brown on BJ14, as W13 on sheet 57. *[P; S: 12, 57]* Sheets 15 and 18 name CD14 on the EOS board as the source for BJ14. That cannot be fitted together with the LV cable, so CD14 is probably empty. *[I]* Earlier editions of this page followed those sheets.
- **An unplugged FH5, FH15 or BJ15 cable means START no longer resets this board or the LV board.** *[S: 12, 44, 57]* With only FH15 or BJ15 unplugged, START still switches HT off, because EVAC is reset and [opens HT READY](../../../Hardware/power-on-and-interlocks.md#switching-ht-off-with-the-key). EOS and FIS have their own cables.
- **Pin 3 is +, pin 2 is the line that START pulls to 0 V,** although sheet 15 prints the signs the other way round. The LED of PC13 lights only this way. *[S: 15, 44]*
- **RESET button S3 on the EVAC board does not reach this board's reset.** It resets EVAC and removes HT READY, so HT goes off that way. *[S: 44; F: 2EBE]*
- **While the reset lasts, the output latches keep their last values.** They have no reset input. At power-on their contents are random, and [the bias motors may move](2-operation.md#the-bias-motors-may-move-for-a-moment-at-power-on). The filament output is set to 0 only when the program starts again, about 0.4 s after the key is released. *[S: 15, 16; F: 1B8E–1B94; C]*

## What HT READY and HT-ON switch off, and what they do not

HT READY is a contact on the EVAC board that comes in on BJ1. *[S: 15]*

| Supply | Stopped by loss of HT READY, in hardware | Stopped by HT-ON going off | Set by |
|---|---|---|---|
| Accelerating voltage | **Yes**, PC1 and RY3 | **Yes** | ACC latch |
| Detector 10 kV | **Yes**, RY3 stops its oscillator | **Yes** | Fixed |
| **Filament** | **Yes, through the detector supply** *[I]* | **Yes, the same way** *[I]* | Filament latch |

*[S: 11, 13, 14]*

**The filament supply cannot run without the detector supply.** Its transistors TR3 and TR1 (BH10) have no oscillator of their own. Their bases are driven, through R100 and R101 and BH11 pins 3 and 8, by two windings of the detector transformer T2 in the tank. There is no starting resistor, and the filament transformer T201 has no feedback winding. *[S: 11, 14]* T2 is driven by TR10 and TR6, clocked by U2. U2 is held still by RY3 without HT READY or HT-ON, and RY8 blocks TR10 without DET-ON. *[S: 13, 14]* **In about 1 of 250 HT OFFs DET-ON stays on, and then only RY3 is left.** [Details](4-firmware.md#can-ht-off-get-lost)

So with HT off the filament should get no power, **even with its latch at 255.** Only the direct voltage in front of the pair stays. With the latch at 255, full power comes as soon as the detector supply runs again, 0.12 s after the next HT ON. That is what the [filament fault](3-troubleshooting.md#filament-stays-at-maximum-after-ht-off) then does. *[I; F: 1D88–1DCC]* **Nobody has measured this,** so keep the precautions there. Parts and pins: [circuits](../circuits.md#the-filament-needs-the-detector-supply).

> **Correction (2026-12-23):** earlier editions said that the filament pair oscillates by itself and stays powered with HT off. The drawings say otherwise.

The filament regulator controls voltage. I found no current limit below the full setting: a latch value of 255 is the same as the highest filament setting a user can choose. *[S: 14; F: 2B8C–2BA8]*

## The three grounds of this board

BJ has three separate grounds. The drawings show no connection between them on the board. *[S: 15–17]*

| Ground | Points on BJ | Used by | Way back | On this machine *[P]* |
|---|---|---|---|---|
| **+5 V ground** | G3, **TM2** | Processor, output latches, RS485 chip | 0 V wire in BJ10 (W103), and **the thick wire W189, label H-TM2, to TM2 in the desk** | BJ10 plugged in. **W189 missing** |
| **Analog ground** | G1, G2, **TM1** | DACs, load current converter, ±15, 30 and 39 V, HT DRIVE board | 0 V wires in BJ7 (W152), and thick wire W312, label H-TM1, to the oil tank (G22) | Fitted at BJ |
| **Frame** | TM3, mounting screws | Cable shields | Short wire W198 to the video board BG | Fitted at BJ |

*[S: 3, 4, 5, 15–17]* Sheet 12 also shows a jumper W203 between TM1 and TM3, and a thin wire W204 from TM2 to the video board, TM3. Neither is in the photos of the two machines. *[P]* So on Filipe's board nothing at all is on TM2.

### What the missing wire does

| Question | Answer |
|---|---|
| Are the readings and settings wrong without it? | **Probably not.** Every signal between the processor side and the analog side goes through optocouplers (PC1 to PC12), and the load current returns through the analog ground. So kV, filament, bias and TP1 to TP7 do not depend on W189. *[S: 13, 16; conclusion I]* |
| Can the board work without it? | Probably yes. The 0 V wire in BJ10 then carries all the +5 V current. *[S: 17; I]* |
| What is worse? | That wire and its contact become the **only** ground of the processor, the latches and the RS485 chip. A discharge in the gun can disturb the processor more easily. A reset switches HT off and [leaves the board at 30 kV](2-operation.md#if-only-this-board-restarts). *[I]* |
| What if the BJ10 ground contact then fails too? | The optocoupler LEDs lose their current. HT-ON goes off, and kV, filament and bias requests fall to 0: **the safe direction.** *[S: 13, 16; F: 2D1E; I]* But current can look for a way through the RS485 lines and damage U27 or the same chip on other boards. *[I]* |
| Does it make the machine dangerous to touch? | **Not this wire by itself.** The column and the tank are grounded through other wires, below. *[S: 3]* |

The two wires missing on the lens board CE are another matter. Its currents are larger. See the lens board pages.

### The ground that protects you

| From | To | Wires |
|---|---|---|
| Oil tank G22, HT DRIVE board | TM10, column | Two of 5.5 mm² |
| Column and its frame | TM10 | W201 and W183, 14 mm² |
| **TM10, column** | **TM9, desk** | **W184 and W185, 14 mm²** |
| TM9, desk | TM2 in the desk's power unit | W186 and W187, 14 mm² |

*[S: 3]* **If W184 and W185 were both missing,** the column and the tank would be grounded only through W312, the copper of this board and the thin wires of BJ7. A discharge of the 30 kV supply could then lift the metal you touch to a dangerous voltage for a moment, and send its current through BJ. *[S: 3, 17; I]*

**Check with the mains plug out,** after refitting. Expect well under 1 Ω each, about the same as with the meter leads touching. *[I]*

| Measure between | Tests |
|---|---|
| BJ TM2 and TM2 in the desk | W189 |
| CE TM2, CE TM3 and TM2 in the desk | W188, W254 |
| Bare metal of the column and TM9 | W201, W184, W185 |
| BJ TM1 and TM10 | W312 and the tank wires |
| Bare metal of the column and the earth pin of the mains plug | The whole path |

One good wire hides a missing one beside it, so **look at both W184 and W185** as well.

## Collector voltage

Relays RY10 and RY9 choose what BH8 delivers to the detector collector: *[S: 13, 14]*

| Selected | Relays | Source |
|---|---|---|
| BEI | RY10 on | Negative, about −39 V as labelled |
| SEI, normal | both off | Positive, about +300 V as labelled, through R104 |
| SEI, low | RY9 on | Originally a lower tap, through R102 |

**On this drawing the low setting seems to do nothing.** Revision A crosses out R102 and joins its output to R104, so both SEI settings get the same voltage. *[S: 14; that the join belongs to revision A is I]* The firmware still has the function, so a later board may differ. **Do not check this by measuring: the circuit carries up to about 550 V.**

## LEDs on BJ

| LED | Meaning |
|---|---|
| LD2, "HT READY" | Current flows in the whole HT READY loop: +15 V on BH, BJ2, BJ1, the contact on FH2, and back |
| LD3, "FIL MONI" | More than about 0.4 A flows into the filament transistors (0.6 V over R99, 1.5 Ω, switches TR12 on) *[S: 14; C]*. It should be dark with HT off. **Lit with HT off means the filament is being heated, and that the drawing was misread. Please report it** *[I]* |
| LD1, LD4, LD5, LD6, LD7 | +39 V, +30 V, +15 V, −15 V, +5 V present |

*[S: 14–17; P]* **No LED shows that high voltage is present or absent.**

## Test points that matter most

All test points at every kV, filament and bias setting: [expected voltages](5-expected-voltages.md).

| Point | Expected |
|---|---|
| TP1 | Requested accelerating voltage. 9.96 V at 30 kV and at 3 kV. Present with HT off |
| TP4 | Filament output. 0 V with HT off, **−6.63 V** at 255. The voltage is negative |
| TP7 | Load current. About 0.4 V at zero, 7.9 V at 150 µA |

*[S: 16, 17; C]*
