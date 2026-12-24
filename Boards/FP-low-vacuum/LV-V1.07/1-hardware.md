# LV board hardware

Board FP, "LV CTRL B.", PK02213, schematic sheets 59–60. Wiring: sheets 57–58. Marks are explained in the [README](README.md#how-far-to-trust-each-statement).

> **⚠ The LV power box stays live with the main breaker off.** Its mains cable W9 starts at terminal TM1 of the power unit, before the main breaker NB1 (30 A). The key does not switch it off either. The box has its own breaker, also called NB1 (15 A), but that leaves its input terminals live. **Pull the mains plug before opening the box**, then discharge C1 (10,000 µF) and C2 (6,800 µF) through a resistor and check with a meter. *[S: 1, 58]*

The circuit is the same for V1.04 and V1.07. The firmware sets up and uses every pin in the same way in both, and both ROMs hold the same pressure and position tables. *[F: 1DE4, 3E44, 4044, compared byte by byte]* The picture below is Filipe's own board, PP02213-3, the same version as the terminus one.

## Block diagram

```mermaid
flowchart LR
  G[Gauge PI4] -->|FP3| A[Amplifier<br/>TP4, TP3] -->|AN0| M[MCU U9]
  M -->|P4, P6| D[DAC U1] --> S[Servo amplifier U15]
  S -->|MOTOR, AN4| M
  S --> R[Relay R51] -->|FP1| V[VV6 motor]
  V -->|position pot, FP1| T[Scaling<br/>TP6, TP5, TP2]
  T --> S
  T -->|VALVE, AN1| M
  T --> L[Limit comparators U20<br/>flip-flop U16, LD1]
  L --> R
  L -->|LIMIT, IRQ0| M
  M <-->|RS485, FP6| B[EVAC, HT and EOS boards]
```

**The position loop is analog.** The firmware only writes a target. U15 drives the motor until the potentiometer agrees. *[S: 60; F: 2112]*

## MCU pins

U9 is a Hitachi H8/338 (HD6473388CP10). *[S: 59, 60; F: 1DE4]*

| Signal | Port | Pin | Direction | Use |
|---|---|---|---|---|
| PIRANI | AN0 | 43 | in | Chamber pressure |
| VALVE | AN1 | 44 | in | Needle position, same signal as TP2 |
| VENT | AN3 | 46 | in | Low when the gauge is above 4.125 V (chamber near air) |
| MOTOR | AN4 | 47 | in | Motor amplifier output, 2.5 V = no drive. Meant for the start-up search, which does not work in this version |
| REF_V | AVcc | 42 | in | 5.0 V A/D reference from U12 and U13 |
| D0–D7 | P4.0–P4.7 | 52–59 | out | DAC data |
| A0 | P6.0 | 33 | out | DAC channel: 0 = A (position), 1 = B (offset, always 80 hex) |
| A1, UPD | P6.1, P6.2 | 34, 35 | out | Not connected to anything on sheet 60 |
| CS, WE | P6.3, P6.4 | 36, 37 | out | DAC write, active low |
| CLR | P6.5 | 38 | out | Low disconnects the motor |
| PRESET | P6.6 | 39 | out | Low connects the motor |
| LIMIT | P9.2 / IRQ0, and P6.7 | 30, 40 | in | High = motor connected. A fall interrupts the MCU |
| TXD0, RXD0 | P5.0, P5.1 | 22, 21 | out, in | RS485 through U6 |
| RE, DE | P9.4, P9.5 | 28, 27 | out | RS485 direction |
| RESET | RES | 12 | in | From FP4 or switch S1 |

**Fitted but never used by this firmware:** P1, P2 and P3 with connector FP10, serial port 1 with FP11 (AUX), and the two inputs on FP9. *[F: no instruction in the listing uses their data registers, and only IRQ0 is enabled at 1D5C]*

## Connectors

| Connector | Pins | Goes to |
|---|---|---|
| **FP1** VV6 | 1 motor −, 2 motor +, 3 pot 0 V, 4 pot wiper, 5 pot +10 V | Motor and 10 kΩ potentiometer on VV6 |
| **FP2** power | 1 = 0 V, 2 = +5 V, 3 = −12 V, 4 = 0 V, 5 = +12 V, 6 not used on the board | LV power box, supplies PS1 to PS3 |
| **FP3** gauge | 1 = 0 V, 2 signal, 4 = 0 V, 5 = +12 V out | F-37, gauge PI4 |
| **FP4** reset | 3 and 2 signal. **1 is only passed on to FP5, it is not this board's 0 V** | HT board BJ14 |
| **FP6** RS485 | 3 and 2 data pair, **1 = GND, the board's digital 0 V** | HT board BJ13, then BJ12 to FH7 |
| FP5, FP7 | Second reset and RS485 sockets, same pins as FP4 and FP6. **A recorder's ground goes to FP7 pin 1,** never to FP4 or FP5 | Empty |
| FP8 to FP12 | Options | Empty |

*[S: 57–60, 15; P: FP.jpg shows cables only on FP1, FP2, FP3, FP4 and FP6]*

- **The RS485 and reset cables pass through the HT board.** A loose BJ12 or BJ13 cuts this board off from EVAC. *[S: 15, 57]*
- The sockets for reset are printed "EP4" and "EP5" on sheet 60 and on the board, and "FP4" and "FP5" on sheet 57. They are the same parts.
- In the power box, relay RY1 switches the three supplies and the feed of the trap heater. Its coil comes from A-4 on the LV-PS. **The rest of the box, with RY2 and RP2, does not depend on RY1 and is live as soon as the mains plug is in and the breaker of the box is on.** *[S: 1, 58]*

## Test points, trimmers and LED

![Lower edge of the board](test-points.jpg)

Left to right: test points TP6, AG1, TP1, TP2, TP3, TP4, TP5, then trimmers VR5, VR1, VR2, VR3, VR4. LD1 is further left on the same edge. *[P]* Measure against **AG1** (analog ground).

| Point | Signal | Expected |
|---|---|---|
| **TP3** | Gauge after zero offset. **Rises with pressure** | 0.44 V at 30 Pa, 1.00 V at 100 Pa *[C, F: 3E44]* |
| TP4 | Gauge signal as received | **0 V = no gauge signal, about 0.9 to 1.1 V = good vacuum, 4.4 to 5.4 V = air**, if PI4 is the [Diavac PSG-1](../../../Research/low-vacuum.md#the-chamber-gauge-pi4-is-very-likely-a-diavac-psg-1) we expect. 1.5 to 1.9 V = about 7 Pa. TP3 plus 1.5 to 1.9 V. Above 4.125 V the board says "vented" *[C, I]* |
| **TP2** | Needle position | About 0.25 V at position 0, 4.66 V at 255 *[C]* |
| TP1 | Upper position limit, set by VR2 | 3.5 to 5.4 V possible *[C]* |
| TP6 | Position potentiometer, buffered | 0.47 to 0.55 V at position 0, 4.0 to 9.4 V at 255. It depends on VR1 and VR5 *[C]* |
| TP5 | Position after VR1 and VR5 | 0 V at position 0, −8.82 V at 255: −0.0346 V × position *[S: 60, C]* |

| Trimmer | Sets |
|---|---|
| VR1 / VR5 | Offset / gain of the position signal |
| VR2 | Upper position limit |
| VR3 / VR4 | Load on the gauge signal / zero offset of the gauge |

**Record TP1 to TP6 before turning any trimmer.** The photo also shows how they stood on 23 December 2026. The firmware has no other calibration than its fixed tables, so the trimmers decide whether its pressures are right.

**The needle's potentiometer** is a ten-turn 22HP10. TP6 near 0.5 V at position 0 is about half a turn from its end. **The +10 V reference** needs at least 12 V and hangs on the +12 V rail, so check +12 V before trusting any reading here. *[C, [data sheets](../../../Research/low-vacuum.md#parts-on-fp-and-in-the-lv-power-box)]*

> On this board the gauge voltage rises with pressure. TP3 on the FH board works the other way round: there, higher means better vacuum.

**LD1 (red) on = motor disconnected.** At power-on it should go off after about 0.3 s. *[S: 60; E: `start`]*

**Seen on Filipe's board:** no burnt parts, R34 looks intact, U9 sits in its socket with the label "LV FP U9 VER 1.07". There are brownish stains around TM1 to TM3. Cables go to FP1, FP2, FP3, FP4 and FP6, as on the terminus board. *[P]*

## Motor cut-off

| Part | What it does |
|---|---|
| Comparators U20 | Trip when TP2 goes above TP1 or below 0.148 V |
| Flip-flop U16, relay R51 | Hold the motor disconnected, light LD1 |
| Firmware, IRQ0 (1E6C) | Reads the position. If it is in range (codes 11 to EF hex), reconnects at once. If not, leaves the motor off and reports 7109 0001 |

**The cut-off acts only at the moment the limit is crossed**, because C31 passes only the edge. If the motor is reconnected while the position signal is still bad, nothing stops it again. *[S: 60; I: from the circuit; E: `limit_standing`, which uses this reading of the circuit]*

The lower margin is small: position 0 gives 0.25 V and the trip level is 0.148 V. *[C]*

**At rest at position 0 the reading is about 0D hex, which the firmware counts as out of range.** If the cut-off trips there, the motor stays off and 7109 0001 is sent. This version drives the needle to 0 at every power-on, so it is in that spot often. *[C; F: 1E80; E: `glitch_at_0`]*

## Pressure and position tables in the ROM

| Pressure, Pa | TP3, V | AN0 pin, V | First-guess needle position | TP2 there, V |
|---|---|---|---|---|
| 7 (minimum) | 0.03 or less | 0.1 or less | 0–1 | 0.25 |
| 10 | 0.09 | 0.27 | 5 | 0.34 |
| 20 | 0.29 | 0.88 | 18 | 0.56 |
| 30 | 0.44 | 1.31 | 31 | 0.79 |
| 50 | 0.65 | 1.95 | 53 | 1.17 |
| 70 | 0.81 | 2.44 | 73 | 1.51 |
| 100 | 1.00 | 3.01 | 103 | 2.03 |
| 130 | 1.17 | 3.50 | 135 | 2.58 |
| 200 | 1.41 | 4.24 | 187 | 3.48 |
| 270 (maximum) | 1.63 | 4.88 | 254 | 4.64 |

*[F: tables 3E44 (gauge) and 4044 (needle); C: voltages. AN0 is 3 × TP3]*
