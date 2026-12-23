# Hardware

> **⚠ High voltage.** Read [the warning in the README](README.md) first. Only points on the low voltage BJ board are named as measuring points.

Source marks are explained in the [README](README.md#how-far-to-trust-each-statement). Connectors, expected DAC voltages and a list of dangerous points are in the [V1.18 hardware page](../HT-V1.18/1-hardware.md). They are the same board as drawn.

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

## What HT READY and HT-ON switch off, and what they do not

HT READY is a contact on the EVAC board that comes in on BJ1. *[S: 15]*

| Supply | Stopped by loss of HT READY, in hardware | Stopped by HT-ON going off | Set by |
|---|---|---|---|
| Accelerating voltage | **Yes**, PC1 and RY3 | **Yes** | ACC latch |
| Detector 10 kV | **Yes**, RY3 stops its oscillator | **Yes** | Fixed |
| **Filament** | **No** | **No** | **Filament latch only** |

*[S: 13, 14]*

The filament supply takes +39 V through regulator TR14 to its own self-oscillating transistor pair, on BH10 and BH11. Oscillator U2, relay RY3 and optocoupler PC1 are not in that path. The +39 V itself comes from the mains transformer through fuse F12, a rectifier and regulator U1 on BJ, with no switch or relay. *[S: 7, 17]* **So the filament goes out only because the firmware writes 0 to its latch.** This is why the [filament fault](3-troubleshooting.md#filament-stays-at-maximum-after-ht-off) matters. *[S: 14; the conclusion is I]*

The filament regulator controls voltage. I found no current limit below the full setting: a latch value of 255 is the same as the highest filament setting a user can choose. *[S: 14; F: 2B8C–2BA8]*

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
| LD2, "HT READY" | The EVAC contact is closed |
| LD3, "FIL MONI" | Filament current flows. **It works with HT off too**, so lit with HT off means the filament is being heated |
| LD1, LD4, LD5, LD6, LD7 | +39 V, +30 V, +15 V, −15 V, +5 V present |

*[S: 14–17; P]* **No LED shows that high voltage is present or absent.**

## Test points that matter most

| Point | Expected |
|---|---|
| TP1 | Requested accelerating voltage. 9.96 V at 30 kV and at 3 kV. Present with HT off |
| TP4 | Filament setting. 0 V with HT off, about 6.6 V at 255 |
| TP7 | Load current |

*[S: 16, 17; C]*
