# Low vacuum unit: pumps, valves and power box

The parts of the LV system outside the FP board: the second rotary pump, the valves and the power box W1. Drawing PK02210, sheets 57 and 58. The board itself is on the [hardware page](LV-V1.07/1-hardware.md).

> **⚠ Mains voltage** in the power box, on relays RY1, RY2, RY3, RY5, on pump RP2, on the foreline trap and on valve VV5.

## What is where

| Part | What it does | Driven from |
|---|---|---|
| VV1 | Large valve between the chamber and the top of the main valve V4. Moved by air, with a position switch | VV4 |
| VV4 | Three-way pilot valve for VV1 | FH12 10, 9 |
| VV2 | Lets air into the chamber, through VV6 | FH12 4, 3 |
| VV3 | Between the chamber and RP2, through the trap FT1 | FH12 8, 7, with a large capacitor across it |
| VV5 | Air into RP2 when it stops | Mains, together with RP2 |
| VV6 | Motor needle valve, sets the pressure | FP1 |
| FT1 | Foreline trap with a 60 W heater | FH12 2, 1 through RY3, and timer S2 |
| RP2 | Second rotary pump | Relay RY2 in the box |
| PI2 | Gauge | |
| PI4 | Gauge of the LV chamber pressure | FP3 |
| RT1 | Reservoir tank | |
| SL1 | Solenoid at the oil tank, "10 kV ON/OFF" | FH12 5/6 |

The valve sequence is on the [EVAC pages](../FH-vacuum/README.md).

## Power box W1

```
Mains from the main power unit (TM1) ─ breaker NB1, 15 A ─┬─ RY1 ─ filter NF1 ─ PS1, PS2 (±12 V), PS3 (+5 V) → FP2
                                                           │   coil from A-4
                                                           │        └─ RY3 ─ timer S2 ─ heater of FT1
                                                           └─ RY2 ─┬─ fuse F1, 10 A ─ RP2
                                                               │   └─ VV5
                                                               coil 24 V from FH10, 3 s late through RY4
```

| Checks | Expect | If not |
|---|---|---|
| LV board has no power | RY1 pulled, mains after NF1, ±12 and +5 V on FP2 | Fuse [F4 of the main unit](../AA-power-supply/1-distribution.md) feeds A-4, the coil of RY1. Then NB1 |
| RP2 does not run | RY4 and, 3 s later, RY2 pulled. Then F1 | The 24 V from FH10 3 and 2, then D2, R2 and C2. **RP2 does not need A-4 or RY1** |
| RP2 runs, but its run signal is missing | RY5, coil in the RP2 return, contact to FH17 | Added in revision C (1997-10-16) |
| Air enters RP2 all the time | F1 | With F1 blown, VV5 still works but RP2 stands still |
| VV3 does not open | C1, R1, D1, the coil, and driver U5 on FH | See [below](#vv3-overloads-its-driver) |
| FT1 stays cold | RY1, RY3 and timer S2 must all be on | |

**RP2 can be live while the rest of the LV box is dead, and the other way round.**

| Relay | Coil | Job |
|---|---|---|
| RY1 | HE2, 100 V AC, from A-4 | Switches the three supplies |
| RY2 | HE2, 24 V DC, from RY4 | RP2 and VV5 |
| RY3 | HE2, 24 V DC, from FH12 2 and 1 | Foreline trap heater, in series with timer S2. Fed after RY1 |
| RY4 | H3Y-2 timer, 3 s, from FH10 | Switches RY2 on 3 s after the 24 V arrives. When it drops, it empties C2 through R3, 24 Ω 30 W |
| RY5 | HE2, 100 V AC | Reports that RP2 has power |

| Part | Value | Purpose |
|---|---|---|
| PS1, PS2 | LDA10-12-SN | +12 V, −12 V |
| PS3 | LDA10-05-SN | +5 V |
| C1, R1, D1 | 10,000 µF 50 V, 5 Ω 5 W, PG4004 | Keeps VV3 open for a moment after the 24 V goes *[I]* |
| C2, R2, D2 | 6,800 µF 50 V, 5 Ω 5 W, PG4004 | Keeps RY4 and RY2, so RP2, on for a moment *[I]* |
| S2 | 30 minute timer, HR1 | Limits the heating time of FT1. Set by hand *[I]* |
| PS1 to PS3 ratings | 12 V 0.9 A, 12 V 0.9 A, 5 V 2 A | |
| NF1 | GT22001V, 20 A | Filter and breaker |

**C1 and C2 are the parts most likely to age here.** A leaky C1 takes voltage from VV3 and loads its driver. A leaky C2 can keep RP2 from starting. *[I]*

RY5 shows that RP2 has mains voltage, not that the pump turns.

**The "VV5 monitor" on FH12 15 and 14 does not look at VV5.** It is wired to the coil of RY2. *[S: 46, 57, 58]*

### VV3 overloads its driver

C1 sits directly across the VV3 coil. When VV3 opens, C1 charges through D1, R1 (5 Ω), R37 (2.2 Ω on FH) and output 7 of driver U5 on FH.

| | Value |
|---|---|
| Peak current through U5 | About 3 A *[C]* |
| Time above 1.5 A, the rating of the driver | About 50 ms, at every opening *[C]* |
| With a shorted C1 | About 3 A for as long as VV3 is on *[C]* |

**A leaky or shorted C1 can therefore burn U5, and also a new U5.** It is not known whether this happened on Filipe's machine. *[I]*

Check it with the mains plug out: unplug F∓5, discharge C1, then measure

- C1: capacitance near 10,000 µF, no steady leakage
- R1: 5 Ω. D1: conducts one way only
- the VV3 coil, on the valve side of the plug. Measured at FH12 the capacitor falsifies the reading.

## Cables

| Cable | Between | Pins |
|---|---|---|
| W4 | PI4, 9-pin plug F-37, to FP3 | 1 BK to FP3-5, 6 WE to FP3-4, 2 GN to FP3-2, 7 RD to FP3-1 |
| W2, plug F±9, 24 pins | 1 RD, 2 BN FT1 | FH12 2, 1 |
| | 3 VT −, 4 GY + VV3 | FH12 7, 8 |
| | 5 YW, 6 GN "VV5 monitor" | FH12 14, 15 |
| | 7 BN, 8 RD, 9 OE RP2 run signal | FH17 1, 2, 3 |
| | 16 BN, 17 RD, 18 OE RP2 on | FH10 1, 2, 3 |
| | 19 to 24 supplies | FP2 1 to 6 |
| W12 | FP6 to BJ13 | RS485 |
| W13 | FP4 to BJ14 | Reset |
| W6 | F±15: 2 and 1 used on the valve side. 3, 2, 1 to FH12 13, 12, 11 | VV1 position, two wires since revision E |
| W7 | F±14 | SL1 |
| W9, W14 | Mains and earth, from TM1, and to TM10 | |
| W10 | F±11 | A-4 to the coil of RY1 |
| W11 | F±8, 8 pins | 8, 4 SL1 (FH12 6, 5). 6, 2 and 5, 1 are the two valves VV4 (FH12 10, 9) and VV2 (FH12 4, 3) |
| W16, W17 | F±12, F±13 | VV2, VV4. 2 red, 1 black |

## Revisions

| Revision | Date | Change |
|---|---|---|
| A | 1997-05-14 | RS485 cable W12, earth wire W14, types of PS1 to PS3 |
| B | 1997-08-27 | Reset cable W13, earth stud G31 |
| C | 1997-10-16 | RP2 run signal through RY5 |
| D | 1998-02-06 | A second 10 A fuse F2 drawn loose, "GDL". Its place is not shown |
| E | 1998-09-22 | VV1 position switch now two wires |
