# Low vacuum unit: pumps, valves and power box

The parts of the LV system outside the FP board: the second rotary pump, the valves and the power box W1. Drawing PK02210, sheets 57 and 58. The board itself is on the [hardware page](LV-V1.07/1-hardware.md).

> **⚠ Mains voltage** in the power box, on relays RY1, RY2, RY3, RY5, on pump RP2, on the foreline trap and on valve VV5.
>
> **The main breaker NB1 of the power unit does not switch this box off.** Its mains cable W9 starts at terminal TM1, which comes before that breaker. Neither the key nor the main breaker makes the box safe, and its own breaker leaves its input terminals live. **Pull the mains plug.** *[S: 1, 58]*

## What is where

| Part | What it does | Driven from |
|---|---|---|
| VV1 | Large valve between the chamber and the top of the main valve V4. **Moved by vacuum, not by compressed air**, with a position switch | VV4 |
| VV4 | Three-way pilot valve for VV1. On: joins VV1 to the vacuum line of RP1. Off: lets air into the drive of VV1. **With a poor vacuum in that line VV1 does not open** *[S: 57; effect I]* | FH12 10, 9 |
| VV2 | Lets air into the chamber, through VV6 | FH12 4, 3 |
| VV3 | Between the chamber and RP2, through the trap FT1 | FH12 8, 7, with a large capacitor across it |
| VV5 | Air into RP2 when it stops. Open without power, closed with power *[M: 2-13]* | Mains, together with RP2 |
| VV6 | Motor needle valve, sets the pressure | FP1 |
| FT1 | Foreline trap with a 60 W heater | FH12 2, 1 through RY3, and timer S2 |
| RP2 | Second rotary pump | Relay RY2 in the box |
| PI2 | Gauge | |
| PI4 | Gauge of the LV chamber pressure, very likely a [Diavac PSG-1](../../Research/low-vacuum.md#the-chamber-gauge-pi4-is-very-likely-a-diavac-psg-1) *[I]* | FP3 |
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
| Air enters RP2 all the time | VV5 has no mains, because it is open without power: RY2 not pulled, its plug (cable W18), or its coil | **Not F1.** VV5 is fed before F1. With F1 blown VV5 still closes, but RP2 stands still *[S: 58; M: 2-13]* |
| VV3 does not open | LV-box C1, R1, D1, the coil, and driver U5 on FH | See [below](#vv3-overloads-its-driver) |
| FT1 stays cold | RY1, RY3 and timer S2 must all be on | |

**RP2 can be live while the rest of the LV box is dead, and the other way round.**

**Rating plate of another JSM-5600LV:** the low vacuum unit takes at most 10 A, 36 A at start, 1.0 kVA at 100 ± 10 V ([photo in a sale listing](../../Research/parts-and-drawings.md#photos-in-sale-listings)). Checked against our drawing:

- If RP2 is a [G-100D](../../Research/low-vacuum.md#pump-g-100d), its **full load** current is 8.6 A at 50 Hz and 7.7 A at 60 Hz. The trap heater adds 0.6 A. The power supplies fit into the rest of the 10 A. *[C]*
- F1 (10 A) and NB1 (15 A) are right for running. **At start both must stand about 36 A for a moment**, so F1 has to be a slow type. Read the type on the old fuse before replacing it. *[I]*

| Relay | Coil | Job |
|---|---|---|
| RY1 | HE2, 100 V AC, from A-4 | Switches the three supplies |
| RY2 | HE2, 24 V DC, from RY4 | RP2 and VV5 |
| RY3 | HE2, 24 V DC, from FH12 2 and 1 | Foreline trap heater, in series with timer S2. Fed after RY1. **The heater runs on mains. Driver U5 on FH carries only this coil** *[S: 46, 57, 58]* |
| RY4 | H3Y-2 timer, 3 s, from FH10 | Switches RY2 on 3 s after the 24 V arrives. When it drops, it empties C2 through R3, 24 Ω 30 W |
| RY5 | HE2, 100 V AC | Reports that RP2 has power |

| Part | Value | Purpose |
|---|---|---|
| PS1, PS2 | LDA10-12-SN | +12 V, −12 V |
| PS3 | LDA10-05-SN | +5 V |
| C1, R1, D1 | 10,000 µF 50 V, 5 Ω 5 W, PG4004 | Keeps VV3 open for a moment after the 24 V goes *[I]* |
| C2, R2, D2 | 6,800 µF 50 V, 5 Ω 5 W, PG4004 | Keeps RY4 and RY2, so RP2, on for a moment *[I]* |
| S2 | 30 minute timer, HR1 | Limits the heating time of FT1. Set by hand *[I]* |
| PS1 to PS3 plugs | In (IN6, IN7, IN8): 1 BK live, 3 WE neutral, 5 GN earth. Out (OT6, OT7, OT8): 4 and 3 plus, 2 and 1 minus. **The three have the same plugs, so mark them** *[S: 58]* | |
| PS1 to PS3 ratings | 12 V 0.9 A, 12 V 0.9 A, 5 V 2 A | |
| NF1 | GT22001V, 20 A | Noise filter, not a breaker. [Data sheet](../../Research/parts-and-drawings.md#mains-filter-gt-22001v) |

**C1 and C2 are the parts most likely to age here.** A leaky C1 takes voltage from VV3 and loads its driver. A leaky C2 can keep RP2 from starting. *[I]*

**C2 reads low at first, and that is normal.** While RY4 counts its 3 seconds, its rest contact (1 to 9) connects R3 across C2. R2 and R3 then divide the 24 V, so C2 stands near 19 V and about 0.8 A flows. After the 3 seconds R3 is switched off and C2 rises to about 23 V. *[S: 58; C, without the coil currents]* If C2 stays near 19 V, RY4 has not switched: check RY4. If C2 is much lower, check the 24 V, D2, R2 and C2. *[I]*

RY5 shows that RP2 has mains voltage, not that the pump turns. Its contact is made for heavy loads, so dirt can stop the small run signal although RP2 has power *[I]*. More on the relay and the pump: [web findings](../../Research/low-vacuum.md#parts-on-fp-and-in-the-lv-power-box).

**The "VV5 monitor" on FH12 15 and 14 does not look at VV5.** It is wired to the coil of RY2. *[S: 46, 57, 58]*

### When something is missing

| Missing | Effect |
|---|---|
| Plug F±9 (cable W2) | RP2, VV3, the FT1 heater and all supplies of the LV board stop together |
| FH10 | RP2 and VV5 only. VV3 and the LV board still work |
| A-4, F4 or RY1 | The LV board and the FT1 heater. RP2 and the valves still work |
| +5 V of the LV board, or its processor in reset | Relay R51 drops and disconnects the needle valve motor. **VV6 stays where it is** |
| FH plug FH12 | VV1 to VV4, FT1 and SL1 stay at rest. RP2 still gets its command through FH10, but the "VV5 monitor" and the VV1 position are lost, so [EVAC reports a fault](../FH-vacuum/EVAC-V2.01/3-troubleshooting.md) |

*[S: 45, 46, 57, 58, 60; I]*

### VV3 overloads its driver

**Three sheets each have a C1, an R1 and a D1.** These pages say LV-box C1, R1 and D1 for sheet 58, V8 capacitor for C1 on sheet 43, and FH C1, R1 and D1 for sheet 45.

LV-box C1 sits directly across the VV3 coil. When VV3 opens, it charges through LV-box D1, R1 (5 Ω), R37 (2.2 Ω on FH) and output 7 of driver U5 on FH.

| | Value |
|---|---|
| Peak current through U5 | About 3 A *[C]* |
| Time above 1.5 A, the rating of the driver | About 50 ms, at every opening *[C]* |
| With a shorted LV-box C1 | About 3 A for as long as VV3 is on *[C]* |

**A leaky or shorted LV-box C1 can therefore burn U5, and also a new U5.** It is not known whether this happened on Filipe's machine. *[I]*

### Measure the coil and the capacitor

**Mains plug out.** Discharge both capacitors through a resistor, and check with a meter that they are empty.

| | VV3, plug F∓5 of the LV box | V8, plugs F±2 and F±6 of the vacuum wiring |
|---|---|---|
| The capacitor sits | On the box side of F∓5 | On its own plug, F±6 |
| Unplugging F5 or F6 removes | **The coil.** The capacitor stays with the driver | **Only the capacitor.** The coil stays connected |
| Coil alone | Valve half F+5, pins 2 (RD) and 1 (BN) | Valve half F-2, pins 2 (RD) and 1 (BK) |
| Capacitor alone | Box half F-5, pin 2 +, pin 1 −. Unplug F±9 as well | Capacitor half F-6, pin 2 +, pin 1 − |
| At the FH plug | FH12 8 and 7 always include the capacitor | FH13 3 (+) and 2 with F±6 unplugged: the coil, with diode D6 across it |

*[S: 43, 57, 58]*

- LV-box C1: near 10,000 µF. V8 capacitor: near 22,000 µF. Neither may leak steadily.
- LV-box R1: 5 Ω. LV-box D1: conducts one way only.
- RY3 coil: unplug FH12, cable side, pins 2 and 1. **About 300 Ω** by the [data sheet of the series](../../Research/parts-and-drawings.md#relay-he2), and surely below about 450 Ω, or the FT1 monitor on FH could not work. *[S: 46; C]* About 10 Ω is a fault.

**Plug names repeat.** F5 on sheet 43 is the thermostat of the diffusion pump, and the LV box has a **mains** plug for VV5 marked F6 or F8 (unclear print, F6 is likelier). The plugs of VV3 and of the V8 capacitor have 2 pins (XLP02, XLR02). The mains plugs have 3 pins (350766, 350767).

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
| W5 | FP1 to the needle valve VV6 | 5 GN, 4 YW, 3 OE: potentiometer. 2 RD, 1 BN: motor |
| W19 | F∓5 | VV3 |
| W20, plug F±10 | 3 BK, 2 GN (earth), 1 WE | **Mains** to RP2, after fuse F1 |
| W20, plug F±18 | 3 BK, 1 WE | **Mains** back from RP2 to the coil of RY5, the run signal |
| W18, plug F±6 or F±8 | 3, 1 | **Mains** to valve VV5, before fuse F1. The print is unclear. F±8 is already cable W11, so F±6 is likelier *[I]* |
| W8, plug probably F±16 | 3 BK, 1 WE | **Mains**: timer S2, in the feed of the FT1 heater. F±10 and F±18 are taken, so F±16 is likelier *[I]*. The [airlock option](../../Hardware/options.md#airlock-als) also has a plug F±16, a 24 V plug with 4 pins. **Do not go by the number alone** *[S: 66]* |
| W15 | TM2 to TM3 on FP | Crossed out on sheet 57 |
| W21 | | The loose fuse F2, 10 A, of revision D |

**The colours inside the power box differ from the colours of cable W2.** VV3 is GY + and VT − in W2, but YW + and OE − inside the box. Follow the pin numbers. *[S: 57, 58]*

## Unused sockets on the FP board

| Socket | Pins |
|---|---|
| FP8, FP12 | 2 +5 V out, 1 0 V |
| FP9 | 5 +5 V out, 3 input B, 2 input A, 1 0 V |
| FP10 | B1 +5 V out, A1 0 V. A6 to B9 outputs OD7 to OD0, A10 to B13 inputs ID7 to ID0, A2 to B3 outputs OA3 to OA0, A4 to B5 outputs IA3 to IA0. In each group the order is A, B, next A, next B |
| FP11, RS-232 | 8 CTS, 7 RTS, 6 DSR, 5 0 V, 4 DTR, 3 TXD, 2 RXD |

*[S: 59, 60]* The firmware [does not use them](LV-V1.07/1-hardware.md#mcu-pins), so FP11 sends nothing.

On FH, sheets 43 and 57 also show an option socket FH8: 4 +24 V out, 3 0 V, 2 +5 V out, 1 0 V. The FH board drawing (sheets 44 to 46) does not have it.

## Revisions

| Revision | Date | Change |
|---|---|---|
| A | 1997-05-14 | RS485 cable W12, earth wire W14, types of PS1 to PS3 |
| B | 1997-08-27 | Reset cable W13, earth stud G31 |
| C | 1997-10-16 | RP2 run signal through RY5 |
| D | 1998-02-06 | A second 10 A fuse F2 drawn loose, "GDL". Its place is not shown |
| E | 1998-09-22 | VV1 position switch now two wires |
