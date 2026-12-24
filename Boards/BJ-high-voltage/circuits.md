# High voltage: circuits of the tank, BH and BJ

What the three parts contain, with part values, connectors and parts that age. Sheets 11 to 17. The processor side, relays and test points are on the [hardware page](HT-V1.21/1-hardware.md).

> **⚠ This unit kills.** Up to 30 kV in and around the tank, about 550 V on BH, and capacitors that stay charged. This page is for finding parts and for resistance checks with **the mains plug out and everything discharged**. Do not measure on BH or the tank with power on. Read [the full warning](HT-V1.18/README.md) first.

## Four supplies in one unit

| Supply | Output | Regulator on BH | Driver on BH | Power transistors on the chassis | In the tank |
|---|---|---|---|---|---|
| Accelerating voltage | 0.5 to 30 kV | U1, TR1, PC1 | TR2 for the pass stage. TR3, TR4 (heat sink HS1) and T1 for the switch | TR9 pass, on BH18. TR8 switch, on BH16 | T1, multiplier of six diodes (three doubler stages) |
| Detector (scintillator) | about 10 kV, fixed | U3, TR7, VR1 | TR8 for the pass stage. TR9, TR10 (heat sink HS2) and T2 for the switch | TR7 pass, on BH15. TR6 switch, on BH13 | T2, doubler |
| Filament | Low voltage, floats at −30 kV | U8, TR11 | TR14 | TR5 pass, on BH12. TR1 and TR3 switching pair, on BH10. Their bases are driven by T2 of the detector supply | T201, rectifier |
| Collector | +300 V or −39 V | R104, R107, Z3 to Z5 | Relays RY9, RY10 and three AQV214 solid state switches | None | +550 and −120 V windings of T2 |

*[S: 11, 14]*

> **The same numbers are used twice.** TR1 to TR9 exist on the chassis (sheet 11) and again on the BH board (sheet 14), and they are different transistors. T1 and T2 exist on BH and again in the tank. Always name the plug or the place: "TR8 on BH16" is the HT switch, "TR8 on the board" is a small driver for the detector.

Oscillator U2 (555 type) drives the first two. It runs only while HT ON and HT READY are both present. VR5 sets its frequency. The filament depends on it too, through the detector supply:

### The filament needs the detector supply

**The filament supply has no oscillator of its own.** Its transformer T201 has only the winding for the two collectors. The bases of TR1 and TR3 get their signal from two windings of the **detector** transformer T2 in the tank. There is no starting resistor. *[S: 11, 14]*

```
U2 (runs with HT READY and HT ON, relay RY3) ─ TR9, TR10 (RY8, detector on) ─ TR6 on BH13 ─ T2 in the tank
 ─ T2 windings 3 and 4 ─ BF4 pins 4, 3, 2 ─ BH11 pins 3, 7, 8 ─ R100, R101 ─ BH10 ─ bases of TR3, TR1 ─ T201 ─ filament
```

What follows from this: *[I; nobody has measured it]*

- **Without HT READY, with HT off, or with the detector supply off, the filament should get no power,** even if its command (TP4) is at maximum. Only the DC voltage in front of the pair (TP6 on BH) stays.
- **Detector voltage and filament dead together** point to U2, RY8, TR10, TR6 or T2, not to two faults. A dead detector supply alone can look like a broken filament.
- LD3 on BJ shows the current into this pair, so it should be dark with HT off. Lit with HT off would prove this section wrong. Please report it.
- **LD3 dark is weaker proof than LD3 lit.** It lights only above about 0.4 A into the pair. It also stays dark with a broken filament, a fault in the monitor, or a break in the ±15 V that comes back on BJ2. It counts only if the same LD3 was seen lit in normal use, with the same filament. *[S: 14, 16; C]*

**The trace, pin by pin.** Everything in this table is readable on the sheets. That the pair really stands still without this drive is the conclusion, and it is inferred.

| Question | What the sheets show |
|---|---|
| What drives the bases? | Tank T2 winding 3A–3B and 4A–4B, with 3B and 4A joined. 3A: tank wire 16, BF4 pin 4, BH11 pin 3, R100, R113, BH10 pins 8 and 9, base of TR3. 4B: wire 14, BF4 pin 2, BH11 pin 8, R101, R116, BH10 pins 2 and 3, base of TR1. The joined middle: wire 15, BF4 pin 3, BH11 pin 7, 0 V *[S: 11, 14]* |
| Is there a feedback winding on T201? | No. The side toward BH has three ends (wires 19, 18, 17) and a shield. They go to BH11 pins 1, 5 and 10: the two collectors and the supply TP6 *[S: 11, 14]* |
| Does anything else reach the bases? | Only parts to 0 V: R114 with VR6, R115 with VR7, D34, D35, C65, C66. No resistor to a supply *[S: 14]* |
| What holds the reset of U2, pin 4? | R45, 3.3 kΩ to 0 V, and contact 5 of relay RY3. At rest RY3 connects it to 0 V (contact 1). Pulled, it connects it to PC2 pin 4 (contact 10), and PC2 gives +15 V through R18 only while the HT READY loop has current. It is not tied high *[S: 14]* |
| What pulls RY3? | HT ON, BH1 pin A2, through PC5 and U10. RY4 pulls with it *[S: 13]* |
| What lets the clock reach T2? | RY8, pulled by detector ON, BH1 pin A3. At rest it holds the base of TR10 at 0 V *[S: 13, 14]* |
| What does the filament command do alone? | It sets the DC voltage at TP6 and nothing else. The filament needs the command, +39 V, +30 V, HT READY, HT ON and detector ON together *[S: 13, 14; I]* |
| What do TR6 on the board and RY7 do? | Nothing for the filament. BH1 pin B5 drives them, and it is not connected on BJ. RY7 only sends the clock to BH5 and BH6. **TR6 on the chassis (BH13) is another transistor:** the detector switch in the chain above *[S: 13, 14, 16]* |
| What do LD2 on BH and LD3 on BJ show? | The current through R99, 1.5 Ω. TR12 turns on at about 0.6 V, so about 0.4 A, and lights LD2 and, through PC7, LD3. They do not show the voltage at TP6 *[S: 14, 16; C]* |

> **⚠ Keep treating the filament as hot after HT OFF until LD3 has been checked on a machine, first lit in normal use and then dark after HT OFF.** Follow the [HT page](HT-V1.21/3-troubleshooting.md#filament-stays-at-maximum-after-ht-off) and wait 3 seconds after lowering the filament. If the command is at maximum, the filament gets full power as soon as the detector supply runs again.

## At power-on, and when something is missing

*[S: 11 to 17. I for the effects; nothing here has been tried. **Do not try it.**]*

| Case | What the hardware does |
|---|---|
| Power-on | The command latches U16 to U19 on BJ have no reset, so the kV, filament and bias commands are random until the program writes them. HT READY is still missing at that time, so there is no HT and no filament. **The two bias motors do not need HT READY.** They can turn toward a random position for a moment, until the program sends [its start value](HT-V1.21/2-operation.md) *[S: 16; I]* |
| HT processor held in reset | HT ON, detector ON and *PMT_ON are plain outputs of U21 through U15. No resistor sets them to "off". **During the reset their state is not defined.** With the key at START this does no harm, because EVAC is in reset too and takes HT READY away |
| Flat cable BJ2 to BH1 unplugged, or +5 V missing on BJ | All optocouplers on BH are dark and all relays at rest: HT, detector and drive off. The safe direction |
| +15 V missing | The relays on BH drop and the HT READY loop has no current. Off |
| **−15 V alone missing** | **Not a safe state.** The relays and HT READY need only +15 V, so they stay on, while the commands and regulators lose their negative supply. What comes out is unknown. LD6 on BJ is dark |
| +30 V missing | No HT and no detector voltage, so no filament either |
| +39 V missing | No filament. HT and detector work |
| **HT feedback BH19 or detector feedback BH20 unplugged, or BF102 at the tank, which carries both** | **The regulator sees no output and drives to its maximum.** Never run the unit with a tank cable unplugged |
| Wiper wire of a bias pot open (BJ3 pin 5 or 2) | R38 or R47 pulls the position reading to 0 V. The motor has nothing to stop it and keeps turning toward one end. TP5 or TP2 stays near 0 V. **Unknown** whether the motor has an end stop or a slipping clutch *[S: 12, 16; I]* |
| BJ3 unplugged | Both bias motors stand still. The bias stays where it was *[S: 16]* |
| BH11 unplugged | No filament. HT and detector work |

## Inside the oil tank

**Do not open the tank.** The oil keeps the voltage in. An air bubble or moisture leads to a flashover. *[I]* The values help to understand measurements at the connectors.

| Part | Value | Purpose |
|---|---|---|
| D101–D106, C101–C106 | SHV20, 750 pF 15 kV | HT multiplier |
| R3, R4, C1–C4 | 680 kΩ, 1000 pF 30 kV | Filter |
| R1 + R2 | 2 × 500 MΩ | Feedback divider, 1000 MΩ, to BH19 |
| C5, C6, R11 | 2 × 1000 pF 30 kV, 750 kΩ | From the high voltage through C6 and C5 to the BNC socket, with R11 to ground. [More below](#the-bnc-socket-on-the-tank). R11 and the socket were added in revision A (1998-08-13). The first value of R11 was probably 1.96 MΩ, 750 kΩ came with revision F (1998-12-15) |
| V1 | Y08U-90 | Discharge tube from the foot of the feedback divider to ground. Protects the feedback input *[I]*. Added in revision A with another type, changed in revision G (1999-07-26) |
| VR1, VR2 | 5 MΩ, 25 MΩ | Gun bias, fine and coarse, turned by motors |
| T201, D201, D202, C201, L201, C202 | RG3K, 4.7 µF 200 V, SN12-50, 10 µF 100 V | Filament supply: rectifier and filter |
| R201, R202 | 82 Ω 5 W each | **Across the filament,** one after the other, 164 Ω together. Their middle is the electrical centre of the filament. The bias chain VR2, VR1, R5 and the feedback divider R2, R1 both start there |
| R7 | 500 MΩ | Detector feedback, to BH20 |
| R6, R8 | 100 MΩ, 680 kΩ | R6 is in series with the detector output. A changeover contact puts the output on R6, or on R8 to ground. The drawing does not say what moves this contact. Very probably [solenoid SL1](../../Hardware/power-on-and-interlocks.md), "10 kV ON/OFF" *[S: 11, 57; I]* |
| R5, C7 | 200 kΩ, 2200 pF 8 kV | Smallest gun bias resistance, and smoothing across it |
| D307, D303 | | −120 V and +550 V for the collector |
| R100 | 1.96 MΩ ½ W | In series with the +550 V. 1.5 MΩ before revision A (1998-08-13) |

### The BNC socket on the tank

**It shows only ripple and fast changes of the high voltage, never its value.** Two capacitors in series (500 pF together) stand between the high voltage and the socket, so no steady voltage gets through. Slow changes below about 400 Hz are weakened too. *[S: 11; C]* Its likely use is to look at HT ripple or small flashovers with an oscilloscope. The drawing does not say so. *[I]*

> **⚠ A reading of 0 V at this socket does not mean that the high voltage is off.** Do not touch the centre contact. When the HT switches or flashes over, a high pulse can appear there, and R11 is the only part that holds it near ground.

VR1 was 2 MΩ and VR2 20 MΩ before revision E (1998-12-01). A machine with an older tank has a smaller bias range.

**The −120 V and +550 V stop when HT is off,** because they come from the detector transformer. The capacitors behind them stay charged for a while.

## Checks with the mains plug out

| Between | Expect | Meaning if different |
|---|---|---|
| Each power transistor of BH (on the chassis: TR1 and TR3 on BH10, TR5 on BH12, TR6 on BH13, TR7 on BH15, TR8 on BH16, TR9 on BH18), collector to emitter | No short in either direction except a diode | Shorted transistor. The most likely failure in this unit *[I]* |
| Supply pins to 0 V, plugs pulled, measured on the board: BJ7 8, 6, 3, 2 to TM1, and BJ4 8, 6, 3, 2 to TM1. The other pins of both plugs are 0 V themselves | No short | Shorted capacitor or regulator |
| BH11 plug, ends of each filament transformer winding | A few Ω or less | Open primary |
| Gun filament, its two contacts, with the filament assembly taken out of the gun | About 1 Ω or less *[I]* | Broken filament |
| The same two contacts on the tank side, without the filament | About 164 Ω *[S: 11; C]* | R201 or R202 open, or a break in the gun cable |

Power transistors: 2SC4467 since revision E of the tank drawing, 2SD718 before. Check the type fitted before ordering.

**A broken filament does not read as open while it is connected to the tank.** R201 and R202 stay across it, so the meter shows about 164 Ω. *[S: 11; C]*

**The kV value belongs to the filament, not to the Wehnelt.** The feedback is taken from the middle of R201 and R202. The Wehnelt is more negative by the bias voltage, which the current through R5, VR1 and VR2 makes. *[S: 11; I]*

## BH: settings that must not be touched

| Part | Sets |
|---|---|
| S1, S2, S3 | AUTO or MAN for HT, detector, filament. **AUTO.** In MAN the outputs no longer follow the computer |
| VR2, VR3, VR4 | The manual values, used only in MAN |
| VR1 | Detector voltage |
| VR5 | Oscillator frequency |
| VR6, VR7 | Base drive of the filament transistors TR3 and TR1, one each, 1 kΩ *[S: 14; purpose I]* |

**JEOL's note on sheet 14:** if the filament terminal voltage is below the standard value, change R100 and R101 from 470 Ω to 390 or 430 Ω. They carry the base drive from T2.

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
| BJ2 | 34-way flat cable, [pins below](#the-flat-cable-bj2-to-bh1) | BH1 |
| BJ3 | 10 BK and 9 WE one motor, 8 GY and 7 VT the other. Pots on 6, 5, 4 and 3, 2, 1 | Bias motors |
| BJ4 | 8 +39, 7 0, 6 +15, 5 and 4 0, 3 −15, 2 +30, 1 0 | BH2, straight through |
| BJ7 | 8 +43, 7 0 V, 6 +20, 5 and 4 0 V, 3 −20, 2 +35, 1 0 V. **Pin 5 has no wire in the cable,** because AC6 has only 7 pins. With the plug pulled, measure +20 V between 6 and 4 *[S: 2, 7, 17]* | AC6 |
| BJ10 | 3 not used, 2 +5 V, 1 0 V | A-12 |
| BJ11 | 3 +5 V, 2 *PMT ON, 1 shield | DH20 |
| BJ12, BJ13 | 3 and 2 RS485, 1 shield | FH7, and terminator or LV board |
| BJ15, BJ14 | 3 + and 2 reset, 1 shield, in parallel. The printed + and − are the wrong way round | FH15 on BJ15. FP4 on BJ14. [Reset chain](../../Hardware/power-on-and-interlocks.md#resets) |
| BH7, BH19, BH20 | Load current, HT feedback, detector feedback | Tank |
| BH8 | 3 collector grid, 1 0 V | Detector. **Up to 300 V** |
| BH9 | 5 +550 V, 3 −120 V, 1 0 V | Tank |
| BH17, BH14, BH11 | Transformer drive: HT, detector, filament | Tank |

### The flat cable BJ2 to BH1

**Half of BJ lives from BH.** The ±15 V for TP1, TP4, TP7 and LD3 does not come straight from the regulators on BJ. It goes out on BJ4, through BH, and comes back on BJ2. LD5 and LD6 on BJ sit before that loop, so they stay lit when it is broken. *[S: 14, 16, 17]*

| BJ2 and BH1 pin | Signal |
|---|---|
| A1, B1 | +5 V to BH, for the optocouplers |
| A2, B2, A3 | HT on, accelerating voltage on, detector on. All low = on |
| B3 | Low = BEI, high = SEI |
| A4 | Low = high range |
| B4 | Low = series |
| A5 | Collector, low = low voltage |
| B5 | Not connected on BJ, so relay RY7 on BH never works. It only sends the clock to the optional sockets BH5 and BH6 |
| A6 to B9 | Not used |
| A10, B10 | HT READY loop, below |
| A11, B11 | Filament current present. B11 is 0 V |
| B12, A12 | kV command (TP1), and its 0 V |
| B13, A13 | Filament command (TP4), and its 0 V |
| A14 | Load current, from BH |
| B14 | Not connected on BJ |
| A15, B15 | +15 V from BH |
| A16, B16 | 0 V |
| A17, B17 | −15 V from BH |

*[S: 13, 16]* The two sheets give A13 and B13 opposite signs, but the wires are the same.

**HT READY is one single loop through three boards:** *[S: 14, 16, 45]*

```
+15 V on BH ─ R97 1 kΩ ─ BH1 A10 ─ BJ2 A10 ─ LD2 and PC12 on BJ ─ BJ1 pin 3
 ─ FH2 pin 3 ─ RY1 and PC1 on FH ─ FH2 pin 2 ─ BJ1 pin 2 ─ BJ2 B10 ─ BH1 B10
 ─ PC1, PC2 and LD1 on BH ─ 0 V
```

So LD2 on BJ and LD1 on BH light together, and any open point darkens both. On FH, LD2 shows only relay RY1. PC1 is in series with LED PL1 (SET-H), so PL1 dark means that the gauge signal keeps the loop open. **When LD2 and PL1 on FH are both lit but LD2 on BJ is dark, the cable BJ1 to FH2 is only one suspect.** BJ4, BJ2, the +15 V on BH and the optocouplers on all three boards are the others. A look at TP1 with a kV set separates them: TP1 at 0 V too means that the ±15 V does not come back from BH. *[C; I]*

### Cables from BH to the tank

The tank has four sockets, BF1 to BF4. The cable plugs are marked BF101 to BF104. *[S: 11]*

| BH plug | Tank plug | Wires, BH pin to tank pin |
|---|---|---|
| BH17, HT drive | BF101 | 5 GN, 4 YW, 2 RD, 1 BN, each to the same number |
| BH7, load current | BF102 | 3 to 10, shield 1 to 9 |
| BH19, HT feedback | BF102 | 5 GY to 8, 4 VT to 7, 2 BE to 6, 1 GN to 5 |
| BH20, detector feedback | BF102 | 3 to 2, shield 1 to 1 |
| BH14, detector drive | BF104 | 3 to 10, shield 1 to 9 |
| BH11, filament drive | BF104 | 1 RD to 8, 5 BE to 7, 10 BK to 6 |
| BH11, filament drive | BF104 | 3 BK to 4, 7 BE to 3, 8 RD to 2. Shields on tank pins 5 and 1 |
| BH9, collector supplies | BF103 | 5 GN +550 V, 3 OE −120 V, 1 BN 0 V, each to the same number |

**BH17 and BH14 probably have no plug on BH.** Revision J (1998-12-01) crosses both sockets out on sheet 14, and sheet 11 draws them with round contacts instead of plug contacts. So the wires are most likely soldered to the board, and these two cables come off only at the tank, at BF101 and BF104. BF104 also carries the filament drive. An older board can still have the sockets. In terminus' photo other cables cover the place. *[S: 11, 14; soldering I]*

**BF102 and BF104 are both 10-pin plugs of the same type, and BF101 and BF103 both 5-pin.** Label them before unplugging. *[S: 11]*

With the mains plug out and everything discharged, at the tank sockets: BF2 pin 10 to 9 about 100 kΩ (R401), pin 2 to 1 about 1 MΩ (R402), pin 8 to 7 and pin 6 to 5 joined. *[C]*

The HT feedback has two wires in parallel, joined at both ends (BH19 pins 5 and 4, tank pins 8 and 7). Its 0 V also has two. One broken wire does not open the feedback. *[S: 11, 14]*

**Which motor is coarse?** Sheet 16 gives the coarse circuit motor 8/7 with pot 6/5/4, and the fine circuit motor 10/9 with pot 3/2/1. Sheet 12 has the motors and pots the other way together: motor 10/9 (M1) turns pot 6/5/4, and motor 8/7 (M2) turns pot 3/2/1. It does not say which is coarse. Both cannot be true, because each circuit must read the pot that its own motor turns. **Unknown** which sheet has the mistake. On the machine, TP5 must move when a new coarse value is set, and TP2 with a new fine value. *[S: 12, 16; I]*

## Parts that age

| Part | Value | If it fails |
|---|---|---|
| C60, C61, C55, C56 at the BJ7 inputs | C60 47 µF 100 V, the others 220 µF 50 V | Ripple on filament or HT |
| C48, C49, C50, C51, C53, C58 on BJ | C48 and C49 47 µF 50 V, C50 and C51 220 µF 50 V, C53 and C58 100 µF 25 V | Unstable regulator |
| C44, C45, C20, C23, C8 on BJ | 100 µF 25 V | Unsteady commands, readings or bias motors. C44 and C45 are on the ±15 V of the bias circuits, C20 and C23 on the ±15 V that comes back from BH, C8 behind U8 (+5 V for the load current reading) *[S: 16; effect I]* |
| C4 on BJ | 47 µF 25 V | [Reset at power-on](../../Hardware/power-on-and-interlocks.md#resets) too short |
| C9, C10, C28, C29 (+30 V), C8, C15, C16 (HT), C34, C35 (detector) on BH | 220 µF 50 V | HT or detector ripple, image waves |
| C50, C51, C58, C59, C75 (filament) on BH | 220 µF 50 V | Unsteady filament current |
| Eight on the filtered ±15 V of BH, and C22 at oscillator U2 | 10 µF 35 V | Noise on HT, detector or filament *[S: 13, 14; effect I]* |
| C47 | 220 µF 10 V | Processor restarts |
| Relays RY1 to RY10 on BH (HD1, RY5 is DB1) | 12 V | Wrong range, missing HT |
| Bias motors and 10 kΩ pots | TG-01A | Bias stays, noise on TP5 or TP2 |

## Drawing notes

- The board drawing has lines named CHK_V, SEL-A to C, with a multiplexer U9 on BH. BJ leaves them unconnected, so this self-test does not exist in the machine. *[S: 13, 16]*
- Optional sockets: BH3 (±15 and +30 V out), BH5, BH6 (clock out).
- **Grounds on BJ.** The 0 V of the +39 V and +30 V supplies is one line. It meets the 0 V of ±15 V beside TM1, the lug for the thick wire W312 to the oil tank. The 0 V of the +5 V supply is separate and ends at TM2 (W189). *[S: 3, 17]*
- **The +39 V supply should measure about +39 V to 0 V on every revision.** Before revision C (1998) it stood on the +15 V rail and R61 (2.74 kΩ) added 24.1 V. Revision C cut that line, put the supply on 0 V, and raised R61 to 4.53 kΩ, which makes all 39.0 V. *[S: 17, C]* Do not mix the two: the wrong R61 gives about 54 V or 24 V. [Details](../../Documents/drawing-revisions.md#the-39-v-supply-on-bj).
