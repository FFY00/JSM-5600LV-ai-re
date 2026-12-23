# High voltage: circuits of the tank, BH and BJ

What the three parts contain, with part values, connectors and parts that age. Sheets 11 to 17. The processor side, relays and test points are on the [hardware page](HT-V1.21/1-hardware.md).

> **⚠ This unit kills.** Up to 30 kV in and around the tank, about 550 V on BH, and capacitors that stay charged. This page is for finding parts and for resistance checks with **the mains plug out and everything discharged**. Do not measure on BH or the tank with power on. Read [the full warning](HT-V1.18/README.md) first.

## Four supplies in one unit

| Supply | Output | Regulator on BH | Power stage | In the tank |
|---|---|---|---|---|
| Accelerating voltage | 0.5 to 30 kV | U1, TR1, PC1 | TR2 and TR9 pass, TR3 and TR4 on heat sink HS1 | T1, 6-stage multiplier |
| Detector (scintillator) | about 10 kV, fixed | U3, TR7, VR1 | TR8 | T2, doubler |
| Filament | Low voltage, floats at −30 kV | U8, TR11, TR14 | TR5, TR6 | T201, rectifier |
| Collector | +300 V or −39 V | R104, Z3 to Z5, relays RY9, RY10 | From the detector transformer | +550 and −120 V windings |

Oscillator U2 (555 type) drives the first two. It runs only while HT ON and HT READY are both present. VR5 sets its frequency. The filament has its own oscillator and does not depend on it. [Why that matters](HT-V1.21/1-hardware.md#what-ht-ready-and-ht-on-switch-off-and-what-they-do-not).

## Inside the oil tank

**Do not open the tank.** The oil keeps the voltage in. An air bubble or moisture leads to a flashover. *[I]* The values help to understand measurements at the connectors.

| Part | Value | Purpose |
|---|---|---|
| D101–D106, C101–C106 | SHV20, 750 pF 15 kV | HT multiplier |
| R3, R4, C1–C4 | 680 kΩ, 1000 pF 30 kV | Filter |
| R1 + R2 | 2 × 500 MΩ | Feedback divider, 1000 MΩ, to BH19 |
| R11 | 750 kΩ | To the BNC socket for checking the voltage. Added in revision F (1998-12-15) |
| V1 | Y08U-90 | Discharge tube. Added in revision G (1999-07-26) |
| VR1, VR2 | 5 MΩ, 25 MΩ | Gun bias, fine and coarse, turned by motors |
| T201, D201, D202, C201, C202 | RG3K, 4.7 µF and 10 µF 200 V | Filament supply |
| R201, R202 | 82 Ω 5 W | In series with the filament supply |
| R7 | 500 MΩ | Detector feedback, to BH20 |
| D307, D303 | | −120 V and +550 V for the collector |

VR1 was 2 MΩ and VR2 20 MΩ before revision E (1998-12-01). A machine with an older tank has a smaller bias range.

**The −120 V and +550 V stop when HT is off,** because they come from the detector transformer. The capacitors behind them stay charged for a while.

## Checks with the mains plug out

| Between | Expect | Meaning if different |
|---|---|---|
| Each power transistor on BH (TR1, TR3, TR5, TR6, TR7, TR8, TR9 are off the board, on BH10, BH12, BH13, BH15, BH16, BH18), collector to emitter | No short in either direction except a diode | Shorted transistor. The most likely failure in this unit *[I]* |
| BJ7, BJ4 pins to 0 V | No short | Shorted capacitor or regulator |
| BH11 plug, ends of each filament transformer winding | A few Ω or less | Open primary |
| Gun filament, at the gun socket | About 1 Ω or less *[I]* | Broken filament |

Power transistors: 2SC4467 since revision E of the tank drawing, 2SD718 before. Check the type fitted before ordering.

## BH: settings that must not be touched

| Part | Sets |
|---|---|
| S1, S2, S3 | AUTO or MAN for HT, detector, filament. **AUTO.** In MAN the outputs no longer follow the computer |
| VR2, VR3, VR4 | The manual values, used only in MAN |
| VR1 | Detector voltage |
| VR5 | Oscillator frequency |
| VR6, VR7 | Filament sensing, 1 kΩ each |

**JEOL's note on sheet 14:** if the filament terminal voltage is below the standard value, change R100 and R101 from 470 Ω to 390 or 430 Ω.

## BJ: supplies made on the board

| Rail | Input at BJ7 or BJ10 | Regulator, plug | Output | LED | Fuse on [AC](../AA-power-supply/3-regulators.md) |
|---|---|---|---|---|---|
| +39 V, filament | BJ7 8 and 7, +43 V | U1 LM317HV, BJ5 | 39 V *[C]* | LD1 | F12 |
| +15 V | BJ7 6 and 5, +20 V | U2 7815, BJ8 | 15 V | LD5 | See the rail table |
| −15 V | BJ7 3 and 4, −20 V | U3 7915, BJ9 | −15 V | LD6 | See the rail table |
| +30 V, HT and detector power | BJ7 2 and 1, +35 V | U4 LM317, BJ6 | 29.6 V *[C]* | LD4 | See the rail table |
| +5 V, logic | BJ10 2 | Filter only | 5 V | LD7 | PS3 |

**The regulators are on the chassis, each on its own three-wire plug.** Pins: BJ5 and BJ6 3 in, 2 out, 1 adjust. BJ8 1 in, 2 ground, 3 out. **BJ9 2 in, 1 ground, 3 out.** Never swap BJ8 and BJ9.

An open adjust wire on BJ5 or BJ6 sends the full input voltage to the output. *[I]*

## Connectors

| Connector | Pins | To |
|---|---|---|
| BJ1 | 3 OE +, 2 RD −, 1 BN shield: HT READY | FH2 |
| BJ2 | 34 signals to BH1 | BH |
| BJ3 | 10 BK and 9 WE one motor, 8 GY and 7 VT the other. Pots on 6, 5, 4 and 3, 2, 1 | Bias motors |
| BJ4 | 8 +39, 7 0, 6 +15, 5 and 4 0, 3 −15, 2 +30, 1 0 | BH2, straight through |
| BJ7 | 8 +43, 7 0 V, 6 +20, 5 and 4 0 V, 3 −20, 2 +35, 1 0 V | AC6 |
| BJ10 | 3 not used, 2 +5 V, 1 0 V | A-12 |
| BJ11 | 3 +5 V, 2 *PMT ON, 1 shield | DH20 |
| BJ12, BJ13 | 3 and 2 RS485, 1 shield | FH7, and terminator or LV board |
| BJ15, BJ14 | 3 + and 2 reset, 1 shield, in parallel. The printed + and − are the wrong way round | FH15 on BJ15. FP4 on BJ14. [Reset chain](../../Hardware/power-on-and-interlocks.md#resets) |
| BH7, BH19, BH20 | Load current, HT feedback, detector feedback | Tank |
| BH8 | 3 collector grid, 1 0 V | Detector. **Up to 300 V** |
| BH9 | 5 +550 V, 3 −120 V, 1 0 V | Tank |
| BH17, BH14, BH11 | Transformer drive: HT, detector, filament | Tank |

**Which motor is coarse?** Sheet 12 names 10/9 fine with the pot on 6/5/4, and 8/7 coarse with 3/2/1. Sheet 16 agrees on the motors but pairs coarse with pot 6/5/4. The motors are right on both. The pots can only be settled on the machine: watch whether TP5 (coarse) moves with the coarse motor.

## Parts that age

| Part | Value | If it fails |
|---|---|---|
| C60, C61, C63 at the BJ7 inputs | 47 µF and 1 µF 100 V, 220 µF 50 V | Ripple on filament or HT |
| C48 to C51, C53, C55, C56, C58 on BJ | 47 and 220 µF 50 V, 100 µF 25 V | Unstable regulator |
| C16, C18, C28, C29, C50, C51, C75 on BH | 220 µF 50 V | HT ripple, image waves |
| C47 | 220 µF 10 V | Processor restarts |
| Relays RY1 to RY10 on BH (HD1, TQ2) | 12 V | Wrong range, missing HT |
| Bias motors and 10 kΩ pots | TG-01A | Bias stays, noise on TP5 or TP2 |

## Drawing notes

- The board drawing has lines named CHK_V, SEL-A to C, with a multiplexer U9 on BH. BJ leaves them unconnected, so this self-test does not exist in the machine. *[S: 13, 16]*
- Optional sockets: BH3 (±15 and +30 V out), BH5, BH6 (clock out).
- **Grounds on BJ.** The 0 V of the +39 V and +30 V supplies is one line. It meets the 0 V of ±15 V beside TM1, the lug for the thick wire W312 to the oil tank. The 0 V of the +5 V supply is separate and ends at TM2 (W189). *[S: 3, 17]*
- Revision C (1998) cut a line that the drawing had between the 0 V of the +39 V supply and the +15 V rail. *[S: 17]*
- R61, which sets the +39 V, was changed by hand from 2.74 kΩ to 4.53 kΩ on the drawing. An older board may give about 24 V there. *[S: 17, C]*
