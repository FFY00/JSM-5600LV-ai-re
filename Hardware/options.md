# Options: extra equipment and its boards

What JEOL drew for optional equipment, how it connects, and what to check. Sheets 61 to 93, and the three pages of `Additional schematics.pdf`. Marks as in the [README](README.md#marks).

| Option | Drawing | Sheets | Plugs into | Terminus | Filipe |
|---|---|---|---|---|---|
| [Accessory unit ACU](../Boards/AT-accessories/README.md) | PK02590, PK02591 | 61–65 | CD, CH, DH, FH, AC | Fitted *[P]* | None *[P]* |
| [Airlock ALS](#airlock-als) | PK02230 | 66 | FH11, FH19, AC4 | FH11 empty *[P]* | FH11 empty *[P]* |
| [Beam and X-ray interface BCX](#beam-and-x-ray-interface-bcx) | PK02620 | 67–68 | ACU, CH14, CD11, NP4 | Unknown | CH14 empty *[P]* |
| [Backscatter detector BEI](#backscatter-detector-bei) | PK02250, PK02251 | 69–71 | DH9, DH10, DH17, DH18 | Unknown | DH17 and DH18 have cables *[P]*, and it was [standard on the LV](../Documents/README.md). **Very likely fitted** |
| [Specimen current DMA](#specimen-current-and-faraday-cup) | PK01240 | 72–73 | Older JSM-5800 boards | Unknown | Unknown |
| [External scan ESITF](../Boards/ES-external-scan/README.md) | PK02320, PK02321 | 74–75 | ACU | Fitted *[P]* | None *[P]* |
| [Motor stage](#motor-stage-supply) | PK02610, PK02611 | 76–77 | A-4, A-11, AD7, NM11, PC | Unknown | Boards EF and EH fitted *[P]* |
| [Operation panel](../Boards/HJ-operation-panel/README.md) | PK02155, PK02156 | 78–80 | A-11, PC | | |
| [Photo recorder PRD](#photo-recorder-prd) | PK02175 to PK02178, PK03020 | 81–91 | A-9, NP or NM | Unknown | Unknown |
| [Scan rotation SRT](#scan-rotation-srt) | PK02600, PK02601 | 92–93 | CH12 | Fitted *[P]* | Unknown |
| [Vent interlock VSITF](#vent-interlock-vsitf) | PK02340 | Additional, page 3 | ACU AT16 | See the [ACU page](../Boards/AT-accessories/ACU-V1.08/5-interfaces.md) | None, needs an ACU |

## Airlock ALS

A specimen exchange chamber with its own small valves, a switch on the airlock door valve and a lamp. *[S: 66]*

| FH11 pin | Colour | Goes to |
|---|---|---|
| 9 | RD | Valve switch S1 on VC1. Closed = 0 V, and LED VC1 on FH lights *[S: 46, 66]* |
| 8 | BK | Plug check. Sheet 66 calls it "VC1-NC", but the wire ends at the jack and **does not reach the valve switch** |
| 7 | WE | Valve switch S1, common, 0 V |
| 5, 4 | GN, YW | VS2 + and −, lets air into the airlock. Through plug F±17, pins 4 and 2 |
| 3, 2 | OE, RD | VS1 + and −, pumps the airlock through RP1. Through plug F±16, pins 3 and 1 |

The switch goes through a small jack (PJ-3057). If it is unplugged, FH reads the same as with an open switch. The black wire goes to an input of its own, VC1-CONN, whose name says that it checks the plug. **Unknown** how the jack does that: the drawing shows no contact for it. *[S: 46, 66]*

**Lamp:** 6.3 V AC from AC4 (pins 3 and 1) to FH18, through relay RY6 on FH, out on FH19 pins 3 and 1. It shares fuse F8 on AC with the [mains sync](../Boards/AA-power-supply/3-regulators.md#which-rail-feeds-what). **A short at the lamp also takes the mains sync away.**

The switches S2-2, S2-4 and S2-5 on FH choose the airlock modes. **Without an airlock they must be OFF.** See [S2](../Boards/FH-vacuum/EVAC-V2.01/1-hardware.md#dip-switch-s2).

## Beam and X-ray interface BCX

Cables only, no board. It gives the ACU a view of the video, the scan and the X-ray pulses. *[S: 67, 68]*

| Cable | From | To |
|---|---|---|
| W1 | CH14 | AT14, straight through |
| W2 | CD11 pin 2 | AT12 pin 3 |
| W3 | NP4 | AT11: 8 GY, 6 BE, 5 GN, 4 YW, 3 WE, 2 RD, 1 BN. Its shield has a green wire to TP1 on the NP board |
| W4 | AT9 | Four rear BNC sockets, signal/ground: BX4 8/7 ratemeter 2, BX3 6/5 ratemeter 1, BX2 4/3 X-ray 2, BX1 2/1 X-ray 1. Ferrite ring ESD-SR-25 since revision A |

- **With BCX the original cable from DH13 to CD11 is not used.** The video for the automatic functions then comes through the ACU. If BCX is removed, that cable must go back, or autofocus, autostigmator and autocontrast get no signal. *[S: 68; effect I]*
- **With BCX these functions also depend on the ACU.** Its register U21 chooses between the video and a ratemeter for CD11 (line LSP, switch U10), and it has no reset. Until the ACU has written it, the automatic functions may look at the wrong signal. *[S: 63, 64; effect I]*
- JEOL's note: do not lead these cables over the boards. *[S: 68]*
- The sheet draws NP4 on PK02182, the older image board. Filipe's PK02183 has an NP4 with the same purpose.

## Backscatter detector BEI

A ring detector with four segments under the lens, wired in pairs: two neighbours form half A, the other two half B. A separate rectangular detector gives C. *[S: 69]*

```
A, B, C → preamplifiers BE (PK02251A, B, at the chamber) → BE11 ─ COMPO ─ DH17
                                                         → BE12 ─ TOPO  ─ DH18
```

COMPO is A + B, the material contrast. TOPO is A − B, the relief. C is added to COMPO for the shadow image. *[S: 71]*

| Chamber feedthrough TM1 | Colour | Signal |
|---|---|---|
| 1 | YW | A |
| 2 | RD | B |
| 3 | WE | C |
| 4 | GN | Common |

The signals go to BE1 (A), BE2 (B) and BE3 (C): pin 3 signal, pin 1 common. **All three plugs are the same type,** so mark them: swapping A and B turns the relief of TOPO around. *[S: 69; I]* The two boards join through BE4 and BE15: A7 = A, A6 = B, A5 = C, B3 GAIN-B, A3 GAIN-A, B2 +5 V, A2 −5 V. B1, A1, A4 and B4 to B7 are 0 V. *[S: 70, 71]*

| Test point | Signal |
|---|---|
| TP1, TP2, TP3 | First amplifier of A, B, C |
| TP4, TP5, TP6 | After the ×5 stages of A, B, C |
| TP16, TP12, TP15 | A, B, C after the last gain step |
| TP9 | Shadow contrast control, from BE13 pin 2. **Sets the gain of half A in every mode**, see below |
| TP13 | A after the variable gain (U30) |
| TP14 | The same, inverted. Goes to both outputs |
| TP10 | B, plus C in shadow mode |
| TP7 | COMPO out |
| TP8 | TOPO out |
| TP11 | COMPO brightness |
| AG1, AG2 | 0 V |

| Gain line, BE14 | Effect *[S: 70, 71]* |
|---|---|
| GAIN-A, GAIN-B (pins 8, 9) | **Speed of the first stages, not the gain.** See below |
| GAIN-32 (pin 10) | Last stage: low = ×29.4, high or open = ×0.62. High also weakens the COMPO brightness and connects the TOPO zero trimmers |

**The gain lines A and B change speed and noise, despite their name.** 150 kΩ (R2) is always in the feedback. The switch U4 either puts 6.19 kΩ beside it and adds two ×5 stages, or leaves 150 kΩ alone and skips them. The total is the same within 1%. *[S: 70; C]*

| Setting (B, A) | First stage | After it | Total at TP4 | Limit of the first stage *[C]* |
|---|---|---|---|---|
| 0, 0 | 5.9 kΩ, 22 pF | × 24.9 | 148 mV per µA | About 1.2 MHz |
| 0, 1 | 5.9 kΩ, 44 pF | × 24.9 | 148 mV per µA | About 600 kHz |
| 1, 0 | 5.9 kΩ, 242 pF | × 24.9 | 148 mV per µA | About 110 kHz |
| 1, 1 | 150 kΩ, 22 pF | none | 150 mV per µA | About 48 kHz, least noise |

Values of revision F. Older boards: 21 kΩ × 7.1, the same total. **So if the picture brightness jumps between these settings, a stage or U4 is faulty.** Compare TP1 with TP4: equal at 1, 1, otherwise TP4 is 25 times larger. The real bandwidth is lower, because the detector and the OP27 stages add their own limits. *[I]*

| Trimmer | Sets |
|---|---|
| VR1, VR2, VR3 (10 kΩ) | Zero of the first stages |
| VR4, VR5, VR6 | Zero of the second stages |
| VR9 (500 Ω) | Balance of A against B. TOPO shows a flat specimen without relief when it is right *[I]* |
| VR7, VR8 (10 kΩ) | Zero of TOPO: VR7 at setting 0, 0, VR8 at the other three. **They work only while GAIN-32 is high** *[S: 71]* |

**The shadow contrast changes COMPO and TOPO too.** The voltage at TP9 (0 to about +1.6 V) sets the gain of half A in U30 (AD602), whether shadow is on or not. A and B are equal at about +0.97 V. *[S: 42, 71; C, with the usual AD602 values of 32 dB per volt and 100 Ω input]* So a wrong value there looks like a bad detector half: compare TP9 before turning VR9.

| Missing | Effect *[S: 70, 71; I]* |
|---|---|
| BE13 unplugged | TP9 falls to 0 V, half A almost disappears (about 3%), and shadow stays off. COMPO and TOPO then show nearly only half B |
| BE14 unplugged | The amplifier has no supply. No COMPO and no TOPO |
| BE11 or BE12 | Only COMPO or only TOPO is missing |

**Find a fault:** compare A and B stage by stage. They are identical, so the first pair of test points that differs strongly on a flat specimen shows the place. *[I]*

**Two versions of the amplifier board exist.** Revision F (2000-06-12) has OP27 at U7 to U12, U25, U28, U29, U31 and U32, and less gain in the first stage. Older boards have AD847 or LM318 there. The resistors differ too, so do not swap only the op amps. [Part list](../Documents/drawing-revisions.md#backscatter-amplifier-revision-f)

Supply ±5 V comes from DH9 to BE14: pin 3 +5 V, pin 1 −5 V. Capacitors: C107, C108, C42, C44 220 µF 10 V. The first amplifiers (PA606, OP27) sit at a few hundred ohms from the detector wires. **Touching TM1 without discharging yourself can kill them.** *[I]* **Light on the detector gives a large signal,** so test with the chamber closed or dark. *[I]*

## Specimen current and Faraday cup

Sheets 72 and 73 show the unit 5800-DMACBL for the JSM-5800: relays that connect the holder or a Faraday cup to a current meter (Keithley 485). There are two versions. Without a cup (sheet 72) the relay board is PK01149, and only RY3 leads the holder to the meter. With a cup (sheet 73) it is PK01221: RY1 leads the cup to the meter, RY3 and RY2 in series the holder. On both, RY4 leads the holder to the touch alarm, and RY5 allows only one of RY3 and RY4 at a time. These boards belong to the older machine. **On a JSM-5600 the ACU does this,** through AT18 (cup) and AT19 (meter switch). *[S: 61]* The drawings of those two, PK02222 and PK02631, are not in the book.

What carries over: the meter reads the current that leaves the holder, and the **touch alarm uses the same wire**. Relay RY5 chooses one of the two. **At rest the holder goes to the meter,** and the alarm works only while the line RELAY+ is high. *[S: 72]* The 5600 probably works the same way, because plug AT19 has +24 V, the control line and 0 V on the same pins as EK8. Then **low at AT19 pin 3 means holder to the meter, and high means holder to ground,** since pin 1, the touch line of the 5800, is 0 V on AT19. *[S: 63, 72; I]*

## Motor stage supply

The boards are on the [motor stage pages](../Boards/EF-motor-stage/STAGE-JV4.01/1-hardware.md). The mains side is drawn on sheet 76:

```
A-4 (LV-PS) ─ W106 ─ E+8 / EF8 ─ W105 ─ TM1 ─┬─ W107 ─ A+5, passes the mains on
                                              ├─ W108 ─ earth lug
                                              └─ F1 3 A ─ W109 ─ EF9 / E+9 ─ W110 ─ PS1 (24 V, 6.3 A) ─ F2 5 A ─ W111 ─ EF10 / E-10 ─ EF6 pin 2
```

- Plug pins: 3 BK live, 2 GN earth, 1 WE neutral. At PS1: 1 live, 3 neutral, 5 earth.
- **The plug names on this sheet are A5 and A+5, but the text beside it says "PK02100 A4, LV REMOTE".** By the text, the stage taps the feed of the low vacuum unit and passes it on. By the plug names, it uses the free outlet A-5. **Which is true must be looked up on the machine.** It matters: on A-4 the stage shares the 3 A fuse F4, and a blown F4 stops both the stage and the low vacuum unit. *[S: 76, 1; I]*
- W104 taps the +5 V of the operation panel (A-11) and ±15 V from AD7, regulator D. **So fuses F7 and F8 on AD are not "unused" on a machine with a motor stage.**
- JEOL's note: put W104 inside the shielded zipper tube of the main cables.
- **Motor fuses, 1.6 A each, sit in the cables, not on the boards:** X F3 to F6 in W100, Y F7 to F10 in W101, Z again F3 to F6 in W120. *[S: 76, 77]*

## Photo recorder PRD

A 9-inch photo monitor with a film camera. It photographs a slow scan. *[S: 81]*

> **⚠ About 12 kV on the tube and 600 V on board PRD-2 and connectors LN5 and LN8.** The tube holds its charge after switch-off. Discharge the anode to its outer coating before work.

```
NP6 (stored image, digital) ─ LN14 ─ PRD-1 (DAC U49, own processor U52) ─┐
NP21 (live video) ─ LN12 ────────────────────────────────── PRD-2 ───────┴─ G1 of the tube
scan oscillators U15 on PRD-2 ─ two PK03020 amplifiers ─ yoke VX1
```

| Connector | Pins | To |
|---|---|---|
| LN18, LN21 | Reset, 3 +5 V, 2 reset. Joined | NM8 |
| LN15, LN17 | RS485. Joined | NM6, and on to AT2 |
| LN19 | 3 external photo switch, 2 0 V | |
| LN16 | 3 +5 V logic, 1 0 V | LP9 |
| LN25 | 3 +24 V, 1 0 V | LP6 pins 2, 1 |
| LN6 | 6, 3 +15 V. 5, 2 0 V. 4, 1 −15 V | LP6 pins 8 to 3 |
| LN13 | 4 +5 V analogue, 3 0 V, 1 −5 V analogue | LP2 |
| LN14 | Stored image, same pins as [NP6](../Boards/NP-image-memory/image-circuits.md#connectors) | NP6 |
| LN12 | Live video, 75 Ω | NP21 since revision C (2000-07-07). Before that DH14 |
| LN9 | 4 +24 V, 2 shutter, 1 0 V. 8, 7 contrast. 9, 10, 5 brightness | Photo panel. Camera plug L3: 1 +24 V, 3 shutter, 8 0 V |
| LN11 | 5 horizontal, 3 vertical, 4 and 2 0 V | Option: scan from outside. Free |
| LN20 | 3 video, 75 Ω, 2 0 V | Option: second video, PK03185. Free |
| LN4 | 6 G1, 4 and 3 heater, 1 +120 V | Tube |
| LN8 | 6 G2 +600 V, 3 G4 0 to 600 V | Tube |
| LN5 | 6 +600 V, 3 +120 V, 1 0 V, in | HV module PS1 (HCRT-161) |
| LN10 | 2 +24 V, 1 0 V, out | PS1 |
| LN2 | 1 +, 2 − vertical. 6 +, 4 − horizontal | Yoke |
| LN1, LN3 | 3 in, 8 and 6 out, 10 +15 V, 1 −15 V | Amplifiers QR |

**Power supply, board LP (sheet 90).** Mains from A-9 (fuse F9) through T1.

| Rail | Fuse | Regulator, plug | LED | Used for |
|---|---|---|---|---|
| +24 V | F5 2 A | 7824, LP8 | LD5 | HV module, shutter |
| +15 V | F4 2 A | 7815, LP7 | LD4 | Deflection |
| −15 V | F3 2 A | 7915, LP5 | LD3 | Deflection, tube heater |
| +5 V analogue | F2 2 A | 7805, LP3 | LD2 | Video, tube-on switch, shutter relay |
| −5 V analogue | F1 2 A | 7905, LP1 | LD1 | Video |
| +5 V logic | F6, value unclear on the print (5, 6 or 8 A) | 78T05, LP11 | LD6 | PRD-1 |

The transformer comes in on two plugs. Measure AC between the two pins, plugged in: *[S: 81, 90]*

| Pins | AC on sheet 90 | On sheet 81 | Rail |
|---|---|---|---|
| LP4 10, 9 | 23.3 V | 28 V 0.8 A | +24 V |
| LP4 8, 7 | 16.2 V | 19 V 0.8 A | +15 V |
| LP4 6, 5 | 16.2 V | 19 V 0.8 A | −15 V |
| LP4 4, 3 | 8.5 V | 9 V 0.8 A | +5 V analogue |
| LP4 2, 1 | 8.5 V | 9 V 0.8 A | −5 V analogue |
| LP10 2, 1 | 8.5 V | 9 V 2.4 A | +5 V logic |

The two sheets disagree and the book does not say why. Expect a value near one of the two. *[I]*

The regulators are on the chassis, each on a three-wire plug. **78xx: 1 in, 2 common, 3 out. 79xx: 1 common, 2 in, 3 out.** Swapping LP5 with LP7, or LP1 with LP3, destroys parts.

| Seen | Look at |
|---|---|
| Tube dark, all LEDs on | LD2 on PRD-2 (tube on), PS1, LN10, brightness knob, TP5 (G1 voltage) |
| Tube heater dark | −15 V, R143 33 Ω. The heater runs from −15 V |
| A single line | LN1 or LN3, the PK03020 of that axis, R73 or R17 (4.7 Ω 10 W), TP1 or TP2 |
| No deflection at all, ±15 V present | +12 V from U11 (7812) on PRD-2. Both scan oscillators run from it *[S: 87, 89]* |
| Amplifier QR | OPA541 (U11), current limit resistors R11 and R12 1 Ω, C11 and C14 220 µF 50 V *[S: 91]* |
| Line amplifiers: **swap test** | LN1 and LN3 have the same pins, so the two amplifiers can be exchanged *[I]* |
| Shutter does not open | LD1 on PRD-2, relay RY1 (HD1, 5 V). It connects LN9 pin 2 to 0 V |
| Works with a live image, not with a stored one | NP6 cable, LN14, U49 on PRD-1 |

| Trimmer on PRD-2 | Sets |
|---|---|
| VR20, VR21 | Picture width, horizontal position |
| VR25, VR26 | Picture height, vertical position |
| VR28 | Focus (G4) |
| VR27 | Dark level (cathode voltage, TP5 for G1) *[I]* |
| VR1 to VR16 | Line timing only, one pair for each speed and mains frequency. See below |
| VR17, VR22, VR23, VR24 | Oscillator level and size |

**VR1 to VR16 do not set the picture size.** They set two delays in U31 on PRD-1, one after the other, between the line trigger and the reset of the horizontal scan. Four speeds, two mains frequencies: *[S: 86, 87]*

| Mains | First delay, speed 0, 1, 2, 3 | Second delay, speed 0, 1, 2, 3 |
|---|---|---|
| 50 Hz | VR1, VR5, VR9, VR13 | VR2, VR6, VR10, VR14 |
| 60 Hz | VR3, VR7, VR11, VR15 | VR4, VR8, VR12, VR16 |

The speed number is H-SM1, H-SM0 read as binary. A fault at one speed only points to its pair. The two boards join through the 64-pin plug LN22 (PRD-2) to LN23 (PRD-1), straight through. These trimmers, all control signals and the ±15 V of PRD-1 go through it, so reseat it first when several things fail together. *[S: 86, 87; I]*

S1 to S4 are test switches: S1 and S2 reset the scans, S3 gives a 2 ms line, S4 a 2 s picture. **Leave them OFF.** Test points: TP1 horizontal and TP2 vertical oscillator, TP3 horizontal after correction, TP4 video, TP5 grid G1.

**The recorder must match the image board.** Revision J of PRD-2 (July 2000, the day is hard to read) changes the line times for the new board PP02183-1, the one in Filipe's machine: R33 and R34 out, R53 332 kΩ and R56 56.2 kΩ in. An older recorder on that board would draw a wrong picture width at some speeds *[S: 87; effect I]*. **The number R53 is used twice on PRD-2.** The one of revision J is written in by hand beside U9 on sheet 87. The printed R53, 51 kΩ, belongs to the correction of the horizontal scan at U7 on sheet 88 and stays as it is. *[S: 87, 88]* The plug NP6 also moved to the left edge of the board. *[S: 83]*

**LN18 and LN15 have the same shape.** One is reset, the other the bus. A handwritten note on sheet 84 says to exchange the two cables, "just for length". It means the cables, not the signals *[I]*. Check both ends before plugging in.

It resets itself at power-on with a 10 kΩ resistor (R16 or R18, unclear on the print) and C85 47 µF 25 V.

Large parts that age: six smoothing capacitors 6,800 µF (C22 50 V; C2, C7, C12, C17, C27 35 V), C75, C76, C25 220 µF 50 V. Smaller ones: on LP C15, C20 100 µF 25 V and C5, C10, C30 220 µF 10 V. On PRD-2 C3, C12, C15, C66 220 µF 10 V and eight of 100 µF 25 V. On PRD-1 one of 220 µF 10 V beside LN16 and two of 100 µF 25 V on ±15 V (their numbers are blurred on the print).

**At power-on, and when PRD-1 is dead** *[S: 84, 88; I]*

- The tube stays dark. PRD-1 has to drive CRT-ON (LD2 on PRD-2 lit). Without it the cathode sits near +120 V.
- The line for the shutter floats until the program runs, so the shutter may click.
- The mode registers U44, U45 and U46 have no reset. Speed and mains frequency are random until the program writes them.

**⚠ Nothing on the drawings switches the tube off when the scan stops.** A dead amplifier or a loose LN2 leaves a bright line or spot that can burn the screen. Turn the brightness down or switch off at once. *[S: 88; I]*

**Not read out:** the program in U52, the character ROM U6 and eleven logic chips PA00478 to PA00488 on PRD-1. Without copies a dead one ends the recorder. PRD-1 also has an 8-way switch S1 whose use the drawing does not say. *[S: 84, 85]*

## Scan rotation SRT

Board CJ, PP02601, on the 34-pin plug CH12 of the [scan board](../Boards/CH-scan-generator/circuits.md). Terminus' machine has it. Sheets 92 and 93, repeated in `Additional schematics.pdf`.

It mixes the two scan signals with four numbers from EOS: *[S: 93; C]*

| Output | Formula | Chip | Test point |
|---|---|---|---|
| Vertical | (2a − 1) × V + (2b − 1) × H | U3 | TP1 |
| Horizontal | (2c − 1) × V + (2d − 1) × H | U1 | TP2 |

a to d are the DAC settings from 0 to 1. **0.5 means "nothing of this signal".** With no rotation TP1 follows V only and TP2 follows H only.

**The reset pins of both DACs are tied to +5 V, so after power-on the mixture is random until EOS writes it.** *[S: 93]* A skewed or missing picture just after power-on is therefore no fault of this board by itself.

| CJ1 pin | Signal |
|---|---|
| A3, B3 / A2, B2 / A1, B1 | +5 V / 0 V / −5 V, analogue |
| A4, B4 / A5, B5 | V in / H in |
| A7, B7 / A6, B6 | V out / H out |
| A8, B8, A9, B9 | 0 V. **B9 tells CH that the board is there** |
| B10, A10 | Select and update of the vertical chip |
| B16, A16 | Select and update of the horizontal chip |
| A11 to B14 | Data 0 to 7 |
| A15, B15 | Address |
| A17, B17 | +5 V, 0 V, digital |

**To test without it:** power off, pull the board. CH then passes the signals straight through. If the scan fault goes away, the board or its DACs are at fault. *[S: 38]*

## Vent interlock VSITF

One cable set that lets other equipment block venting and see HT READY. It needs an ACU. *[Additional schematics, page 3]*

| AT16 pin | Colour | Socket | Function |
|---|---|---|---|
| 10, 9, 8 | BK, WE, GY | VS2 pins 3, 2, 1 | HT READY contact, channel 2 |
| 7, 6, 5 | VT, BE, GN | VS1 pins 3, 2, 1 | HT READY contact, channel 1 |
| 4, 3 | YW, OE | VS4 pins 2, 1 | VENT LOCK, channel 2 |
| 2, 1 | RD, BN | VS3 pins 2, 1 | VENT LOCK, channel 1 |

**⚠ Do not trust the HT READY contact before the first kV command after power-on.** The register behind it (U24 on AT) has no reset and drives the relays directly, so the contacts may be closed by chance until the ACU has started. *[S: 63; start of the ACU: [ACU page](../Boards/AT-accessories/ACU-V1.08/2-operation.md); effect I]*

**A VENT LOCK socket with nothing connected needs its shorting plug (V-1, V-2).** An open loop counts as "locked", and VENT is refused. Details on the [ACU page](../Boards/AT-accessories/ACU-V1.08/5-interfaces.md#vent-lock-at16).
