# Cables and connectors

The cables between boards and units, with both ends. Cables inside one unit are on the page of that unit. Sheets 1 to 5, 11, 12, 18, 39, 43, 48, 57, 58. Option cables are on the [options page](options.md), ground wires on the [grounding page](grounding.md). Marks as in the [README](README.md#marks).

**How to read a name.** The two letters name the board or unit: CD5 is connector 5 on board CD. `A-13` is a plug and `A+13` the socket that fits it. `F∓5` means both halves of one joint.

**Pin 1 is marked by a slanted corner on the drawing.** On small connectors (XH type) pin 1 is usually the shield or 0 V. Never trust the colour alone: the same colour means different things in different cables.

Wire colours: BK black, WE white, GY grey, VT violet, BE blue, GN green, YW yellow, OE orange, RD red, BN brown.

## Supplies

Mains plugs A-1 to A-9 and low voltage plugs A-10 to A-18, with pins, are on [Distribution](../Boards/AA-power-supply/1-distribution.md#outlet-plugs-mains-side).

| From | Wire | To | Carries | Without it |
|---|---|---|---|---|
| A-10 | W110 | FH9. With an accessory unit through its AT6 and AT7 *[S: 61]* | +24 V, +5 V, pump relay | FH dead |
| A-11 | | Operation panel | +5 V | Panel dead |
| A-12 | W103 | BJ10 | +5 V | HT processor dead |
| A-13 | W104 | CD10 | ±5 V | CD dead |
| A-14 | W105 | NP8 | ±5 V analogue | No picture |
| A-27 | W315 | NP TM1 | +5 V main | NP dead |
| AC1 | W153 | NP2 | Mains sync | Slow scans that wait for the mains never end. The fast ones still work. [More](../Boards/NP-image-memory/FIS-V3.14/8-image-logic.md#what-a-failure-looks-like) *[I]* |
| AC6 | W152 | BJ7 | +43, +35, ±20 V | No HT, no filament |
| AC7 | W151 | DH5 | ±20, ±10 V | No picture |
| AC8 | W149 | CH7 | +15, ±5 V | No scan |
| AC9 | W150 | CF6 | +15, ±5 V | No scan |
| AD9, AD3 | W148 | CF2 | ±48 V twice | No scan |
| AD1 | W312 | CF13 | ±15 V | No image shift |
| AD5, AD11, AE3 | W146 | CE3 | ±6 V twice, +24 V, +15 V | No lenses, no gun alignment |
| AE1, AE5 | W147 | CE8 | ±15, ±5 V | Lens board dead |
| CD6, CD5, CD7, CD9 pin B8 | in the data cable | CE, CF, DH, CH | +5 V for the interface side | That board does not take commands |

Pins are in the connector table of each board page.

## Data between boards

| From | To | Type | Carries |
|---|---|---|---|
| NM6 | CD3 | 3 wires | RS485 |
| NM7 | FH6 | 3 wires | RS485 |
| FH7 | BJ12 | 3 wires | RS485 |
| BJ13 | FP6 (W12), or plug with 150 Ω | 3 wires | RS485 |
| CD6 | CE9 | 16-way flat | Lenses, beam blanking |
| CD5 | CF5 | 16-way flat | Scan drive |
| CD7 | DH8 | 16-way flat | Video |
| CD9 | CH10 | 16-way flat | Scan generator |
| NM1 | SCSI socket Q4 on the FIS panel, to the PC | 50-way | Everything between PC and microscope |
| BJ2 | BH1 | 34-way flat | HT control. The other cables of the HT unit (BJ3, BJ4, BH to the tank) are on the [HT page](../Boards/BJ-high-voltage/circuits.md#connectors) |
| FH4 | FK1. Sheet 45 calls it FJ1 and sheet 57 FH14 | 10 wires | Front panel switches |
| AB1 | Key switch S2 on the switch panel | 6 wires: 6 BK, 5 GN, 4 YW, 3 WE, 2 RD, 1 BN | **Mains, also with the key at OFF** *[S: 6, 43]* |
| NM3 | STATUS switch S1 on the FIS panel | 5 wires: 5 = 8, 4 = 4, 3 = 2, 2 = 1, 1 common | Read by FIS |

More about RS485: [bus wiring](../Communication/inter-board-bus/1-wiring.md).

**The four 16-way cables fit each other.** Only CD6 has beam blanking (B7). Swapping them sends commands to the wrong board. Mark them before unplugging. *[S: 20; I]* **CD has a fifth socket of the same kind, CD8,** for an option. It stays empty. A board plugged in there gets +5 V but no commands meant for it. *[S: 20]* A useful test: two boards have the same kind of socket, so a suspected cable can be exchanged for a good one. *[I]*

| 16-way pin | Signal |
|---|---|
| B8, A8 | +5 V, 0 V from CD |
| B7 | Beam blanking, CD6 only |
| A7 | Board select, lights the LED |
| B6 | Write |
| A6 | Address latch |
| B5, A5, B4, A4, B3, A3, B2, A2 | Data 7 to 0 |
| B1 | Shield |

## Signals

| From | To | Carries |
|---|---|---|
| Photomultiplier socket VX1 | DH15 | Signal of the secondary electron detector *[S: 39]* |
| DH12 | NP5 | Video for the picture |
| DH13 | CD11 | Video for the automatic functions: 2 RD signal, 1 BN shield. **Pin 3 stays empty.** Before revision A of sheet 39 (1998-02-05) the signal wire was orange and on pin 3, which is not connected on CD. With such a cable the automatic functions get no picture *[S: 22, 39; effect I]* |
| NP7 | CH8 | Scan timing, 10 wires |
| CH3 | CF1 | Scan: 5 GN and 4 RD horizontal, 3 WE and 2 BK vertical, 1 BN shield |
| CH2 | CE6 | Wobbler and autofocus: 5 GN, 4 RD, 3 WE, 2 BK, 1 BN |
| CH1 | CF3 | Autofocus: 3 WE, 2 BK, 1 BN |
| CD13 | CH11 | Scan of the automatic functions: 10 BK, 9 WE, 8 GY, 7 VT, 2 RD, 1 BN |
| CH6 | DH19 | **Unknown.** Named on sheet 39 only, and sheet 18 shows CH6 without a cable. Not on the board drawings |
| NP3 | VIDEO 1, Q3 | Picture to the PC |
| NP9 | VIDEO 2, Q5 | Picture to a monitor |
| BJ11 | DH20 | Photomultiplier on: 3 OE +5 V, 2 RD *PMT_ON, 1 BN |
| FH2 | BJ1 | HT READY: 3 OE, 2 RD, 1 BN |
| VR1 Z sensor | CD12 | 5 RD, 3 WE, 2 GN |

## Reset

A-15 to CD2, A-16 to NM8, A-17 to FH5, FH15 to BJ15, BJ14 to FP4. See [resets](power-on-and-interlocks.md#resets).

## Column and detector

| From | To | Pins |
|---|---|---|
| CE1 | Condenser coils | 5 WE, 4 RD: CL1. 3 GN, 2 BK: CL2. 1 BN shield |
| CE2 | Objective coil through TB1 and TB2 | 3 BK, 2 RD, 1 BN shield |
| CE4 | Gun alignment | [CE page](../Boards/CE-lens-drive/README.md#connectors) |
| CE5 | Stigmator | 16-way |
| CE7 | Autofocus coil | 3 BK, 2 RD, 1 GN shield |
| CE10 | Lens transistors TR1 to TR3 | 10 BK, 9 WE, 8 GY: OL. 7 VT, 6 BE, 5 GN: CL1. 4 YW, 3 OE, 2 RD: CL2. 1 BN |
| CF9 | Scan coils, and [an electrode at the beam](../Research/lens-and-scan.md#the-white-wire-of-cf9) on pin 6 *[I]* | 1 BN shield, 2 YW, 3 BK, 4 RD, 5 GN, 6 WE |
| CF4 | Fine shift coils | 1 BN shield, 2 WE, 3 BK, 4 RD, 5 GN |
| CF11, CF7 | Scan amplifiers U1, U2 | [CF page](../Boards/CF-scan-drive/README.md#the-power-amplifiers) |
| DH2 | Photomultiplier supply PS1 | [DH page](../Boards/DH-video-control/README.md#detector-unit-dd) |
| BH8 | Collector grid, W404 | **Up to 300 V** |
| Tank DET | Scintillator, W403 | **About 10 kV** |
| Tank GUN | Electron gun | **Up to 30 kV** |

## Vacuum

| FH | Joint | To | Pins |
|---|---|---|---|
| FH1 | | Gauge PI1 | 3 BK +, 2 WE −, 1 BN shield |
| FH3 10, 9, 8 | F±3 | V4 position switch | BK, WE, GY. Two wires since revision C |
| FH3 6, 5 | F±4 | Water thermostat TH1 | BE, GN |
| FH3 2, 1 | F±5 | DP thermostat TH2 | RD, BN |
| FH13 | F∓1, F±2 | Valves, below | + is the odd pin |
| FH9 | | A-10 | [Distribution](../Boards/AA-power-supply/1-distribution.md#outlet-plugs-low-voltage) |
| FH10, FH12, FH17 | F±9 | [LV box](../Boards/FP-low-vacuum/unit-wiring.md#cables) | |
| FH11, FH18, FH19 | | Airlock, option | [Options](options.md#airlock-als) |
| FH16 | A-18 | RP1 runs | 3 and 2 joined when RP1 has power |

| Valve | FH13 + / − | Colours | Joint pins |
|---|---|---|---|
| V7 | 15 / 14 | GN / YW | F∓1 11 / 5 |
| V6 | 13 / 12 | OE / RD | F∓1 10 / 4 |
| V3 | 11 / 10 | BN / BK | F∓1 9 / 3 |
| V2 | 9 / 8 | WE / GY | F∓1 8 / 2 |
| V1 | 7 / 6 | VT / BE | F∓1 7 / 1 |
| V5 | 5 / 4 | GN / YW | F±2 6 / 5 |
| V8 | 3 / 2 | OE / RD | F±2 2 / 1. The V8 capacitor (C1 on sheet 43), 22,000 µF, hangs on F±6 |

Each valve has a diode 4007 across it, in the cable **on the FH side** of joints F∓1 and F±2. At plug FH13 an ohmmeter sees coil and diode together, so measure both ways and take the higher reading as the coil. With the joint open, its valve half shows the coil alone. For V8 the capacitor is on the FH side too: [how to measure](../Boards/FP-low-vacuum/unit-wiring.md#measure-the-coil-and-the-capacitor). *[S: 43; I]*

## Expected plug check after transport

The cable list `JSM-5600LV-Connections-guide.png` names the cables between desk and column that are opened for transport. Before the first power-on, check these against the photos: the three wires on TM2, both ground bars TM9 and TM10, then A-10, A-12, A-17, AC6, AC7, AE and AD cables, FH6, BJ7, BJ10. See [three ground wires](../sem-ffy00.md#three-ground-wires-are-missing).
