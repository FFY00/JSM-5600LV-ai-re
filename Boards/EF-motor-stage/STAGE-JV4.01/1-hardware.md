# Motor stage hardware

Marks are explained in the [README](README.md#how-far-to-trust-each-statement). The drawings (sheets 76 and 77) show the cables only. Chip types are read from the photos *[P]*, their use from the firmware *[F]*.

```mermaid
flowchart LR
  PC[PC, 5600-RS board] <-->|RS-232, EF4| U[IC6 serial] <--> C[Processor on EF<br/>program IC4]
  C --> D[PM7528 speed DAC] --> V[AD654 voltage to frequency] --> M[X, Y drives]
  M --- E[Encoders] --> H[HCTL-2000 counters] --> C
  S[Limit switches] --> C
  C <-->|ribbon cable| EH[EH board: the same for Z or R]
  G[Image board, connector NM11] -->|magnification code, EF5| C
  P[24 V supply PS1] -->|fuse F2, EF6| M
```

## Chips on EF (X and Y)

**Board PP02146-2.** The lower half is the computer, the middle half the speed control. **The upper third, with the motor drives for X and Y, is hidden under EH.** Two boards of the same number with JV4.01, offered on eBay, [show it](#the-motor-drives-of-ef). They also gave the types marked *[web]* below: another maker may sit on Filipe's board.

| Chip | Type | Use |
|---|---|---|
| Large chip under the sticker | 6809-type processor, 40 pins | Runs the program. The type comes from the code, the marking is hidden |
| IC4 | 64 KB EPROM, 28 pins, label JV4.01 | Program. Only 3000 to AF57 and the vectors are used |
| IC5 | ZMD U632H64, 8 KB | Memory that keeps its contents without power, and without a battery. **Holds the position.** It saves itself at power-off with energy from a capacitor beside it *[web, [data sheet](../../../Research/motor-stage.md#position-memory-ic5)]*. One board for sale has a Simtek STK12C68 here |
| IC6 | CMD G65SC51PI-2 | Serial port. It has its own crystal. **Do not replace it with a W65C51N,** [that does not work](../../../Research/motor-stage.md#serial-chip-ic6) |
| IC12, next to EF4 | MAX202CPE or HIN202CP *[web]*, 16 pins | RS-232 level converter |
| IC2 | ADM1232AN | Reset and watchdog |
| IC3, IC9 | M74HC00B1 and SN74HC367N *[web]* | Logic, and a buffer for six signals *[use I]* |
| IC7 | GAL, label B032 | Address decoder *[I]* |
| IC8 | SN74HC138N *[web]* | Address decoder *[I]* |
| IC10 | SN74HC245N *[web]* | Data bus buffer *[I]* |
| IC11 | SN74HC245N *[web]*, next to the empty white header | Keypad and display port *[I]* |
| IC13 | ST M74HC373B1, next to EF5 | Input for the magnification code *[I]* |
| IC21 | Philips 74HC273N | Holds the bits of 0E0E: directions, range, drive on *[I]* |
| IC22 | ST M74HC373B1 | Between IC21 and the counters. Probably the limit switch input *[I]* |
| Two Agilent HCTL-2000, marked X and Y | Encoder counters, 12 bits | X and Y position |
| IC20 | PM7528FP, two DACs in one chip | X and Y speed |
| IC18 | Dual op-amp, probably an LF353 | Behind the DACs *[I]* |
| IC19 | LM393N, two comparators | Use not known |
| Two AD654JN, with C16 and C17 | Voltage to frequency | Turn the DAC voltage into a motor clock *[I]* |
| CD4052BCN | Analog switch | Speed range: picks one of four capacitors for each AD654. Eight capacitors stand next to it *[P; use I]* |
| IC17 | SN7407N, open collector drivers | Signals to the drives *[I]* |
| LK1 | Link with three pins, empty | Use not known |
| SU1, SU2 | Diodes at the supply inputs | Protection against high voltage *[I]* |

The date codes are from 1998 to 2004. The crystals carry no readable marking, so **the processor clock stays unknown**. The "-2" on IC6 allows [at most 2 MHz](../../../Research/motor-stage.md#serial-chip-ic6) *[I]*.

![Encoder counters, DAC and latches on EF](ef-axis-chips.jpg)

## EH (Z or rotation)

**Board PP02147-1, "Mod 28/1/99", (C) Deben Research 1999.** **A link chooses the axis: 1/2 = Z, 2/3 = R. Filipe's board is set to Z.** *[P]* It repeats the speed control of EF for one axis, and shows part of a motor drive that is hidden on EF.

| Chip | Type | Use |
|---|---|---|
| IC1 | PM7528FP | Speed, and probably the motor current with its second DAC *[I]* |
| IC2, IC3 | LF353N, LM393N | Op-amp and comparator, as IC18 and IC19 on EF |
| IC4 | AD654JN | Voltage to frequency |
| IC6 | CD4052BCN with C2 to C5 | Speed range, four capacitors |
| IC7 | MC74HC273AN | Direction and range bits *[I]* |
| IC8 | HCTL-2000 | Z or R position |
| IC5 | SN7407N | Drivers |
| 28-pin chip, label "B30.." | EPROM, surely **B300** as on EF *[I]* | **Not known to the processor program.** Probably a table of step patterns for the motor *[I]* |
| IC10, IC11 | MC74HC.. (rest hidden) and a chip without readable marking, 16 pins | Probably a latch 74HC273 and a DAC08, as in the drives of EF *[I]*. Not a step counter, as this page said before |
| Two GALs, 20 pins, one of them IC13 | Labels **B3001** and **B300.** (last digit hidden, on EF it is B3002) | Logic, probably the step counter *[I]* |
| IC14 to IC16 | MM74HC4066N, twelve analog switches | Switch the motor current levels *[I]* |
| IC17 to IC19 | LM358N, six op-amps | One or two for each motor winding *[I]* |
| R11, R14, R17, R20, R23 | Five larger resistors at EH3 | Probably measure or limit the motor current *[I]* |
| TZ1 to TZ4, eight diodes at EH1 | | Protect the drive from motor voltage *[I]* |
| VR1 | Trimmer, 200 Ω (marked 201; read upside down as 102 before) | Sets a reference, probably the motor current *[I]*. **Do not turn it** |

**What this suggests:** a stepper motor with four fused wires, driven in small steps from a table in the 28-pin chip. Deben's sister product, the Sprite, uses [exactly such motors](../../../Research/motor-stage.md#motors-encoders-and-limits), with 50,000 small steps for each turn. **Five equal power channels** point to a five-phase motor, see [below](#the-motor-drives-of-ef). Not proven for this stage. **That chip and the GALs have not been read.** A dump of them would answer it, and whether the switches act directly. If you remove EH, photograph both sides, and the hidden part of EF.

![The link on EH, set to Z](eh-link-z.jpg)

## The motor drives of EF

From the photos of [two boards for sale](../../../Research/motor-stage.md#two-ef-boards-for-sale), modification C (1999) and D (2004). *[web]* The part of modification D that can be seen agrees with Filipe's board. **X and Y have the same circuit:**

| Part | X | Y | Use *[I]* |
|---|---|---|---|
| EPROM **B300**, 28 pins | near the board edge | IC25 | Table of step patterns |
| 74HC273 | IC37 | IC26 | Holds the value from the table |
| **DAC08**, 8 bits | IC38 | IC27 | Turns it into a current |
| GALs **B3001**, **B3002**, 20 pins | beside IC37, IC40 | IC28, IC29 | Step counter and choice of winding |
| Trimmer 201, 200 Ω | VR1 | VR2 | Reference for the motor current. **Do not turn** |
| Three 74HC4066 | IC41 to IC43 | IC30 to IC32 | Twelve switches, lead the value to the windings |
| Three LM358N | IC44 to IC46 | IC33 to IC35 | Six op-amps, current control |
| **Five power transistors,** on the back of the board | Q6 to Q10 | Q1 to Q5 | One for each channel. `e` and `b` are printed at the pins |
| Five resistors red, black, gold: 2.0 Ω | R57 to R61 | R35 to R39 | Measure the current of each channel |
| Ten diodes | D12 and up | D2 to D11 | Two for each channel |
| TZ, orange | TZ5 to TZ8 | TZ1 to TZ4 | Protection |
| Test point | TP2 | TP1 | Not known |

- **Five channels fit a five-phase stepper motor.** Such motors make 500 steps for each turn, and 500 × 100 is exactly Deben's 50,000. A two-phase motor would need four channels. But only four wires have a fuse, so this stays open. *[C, I]*
- **The current in a winding can be measured without opening a wire:** with the board running, 1 V across one of the five resistors is 0.5 A. *[C]* All five of a motor should show similar values while it turns slowly. *[I]*
- **A dead channel** shows 0 V on its resistor all the time: look at its transistor, then the wire and fuse. *[I]* The motor then hums, shakes or loses steps.
- FS1 and a 7 µH coil sit between X and Y: a fuse on the board itself, for the 24 V. *[I]* **Check it too, when all motors are dead.** Its value is not readable.
- The capacitor beside IC5 is 100 µF, 16 V.

The program finds out by itself at power-on *[F: 9D55; E: `axes_types`]*:

| Seen at 0E00 | Stage type | Answer to `C` |
|---|---|---|
| Bit 7 is 0, EH missing | XY | `1` |
| Bit 7 is 1 | XYZ | `2` |
| Bit 7 is 1, and bits 4 and 5 both 1 | XY and rotation | `3` |

**Both Z limit switches active at power-on look like a rotation stage.** A common supply or connector fault of the two switches could do this. The Z limits are then ignored. *[F; cause I]*

## Connectors and fuses

| Connector | Goes to |
|---|---|
| **EF1** | X motor, 15 pins |
| **EF2** | Y motor, 15 pins |
| **EH1** | Z motor, 15 pins |
| **EF4** | PC, "5600-RS board", 9-pin connector CN3. Pins 1 to 9 are wired straight through, pin 10 is free. **So use a straight cable, not a null modem cable.** An owner of a JSM-6060 [found the same](../../../Research/motor-stage.md#a-jsm-6060-stage-brought-back-to-life). TX and GND are printed on EF |
| **EF5** | NM11 on the image board: magnification code, D0 to D7 and GND. Ten wires straight through |
| **EF6** | Power, see below |
| EH2 | 26-pin ribbon cable to EF. Printed on EH: 0V, 24V, 5V/0V, ±15, D0 to D7, `CS4/A0`, `CS7/5`, `L+/-`, `CK` |
| EH3 | Wide ribbon cable that goes behind the board. **Not on the drawing.** Probably to the power transistors *[I]* |
| White 10-pin header next to EF4 | Not on the drawing, empty. Probably for a keypad with display, which the program supports *[I]* |
| FAN | Two pins, not checked |

**Switch the power off before you pull or plug a motor connector.** Deben prints this on its own [drive boxes](../../../Research/motor-stage.md#two-ef-boards-for-sale).

*[S: 76, 77; P]* Sheet 77 calls the plug between the two boards "EF4" too. That is a different connector from the PC plug on sheet 76.

| EF6 pin | Supply |
|---|---|
| 1, 2 | 0 V and **+24 V for the motors**, from PS1 through fuse **F2 (5 A)** |
| 3, 4, 5, 6 | +15 V, 0 V, 0 V, −15 V |
| 7, 8 | 0 V, +5 V |

*[S: 76]* The +5 V comes from the plug A11, and the ±15 V from AD7, both shared with other boards. So a missing 5 V or 15 V may have its cause outside the stage.

- **PS1** is a separate 24 V, 6.3 A supply. Its mains side has fuse **F1 (3 A)**.
- **Each motor has four 1.6 A fuses,** on pins 12 to 15 of its cable: X F3 to F6, Y F7 to F10. Z has its own F3 to F6. *[S: 76, 77]* Four fused wires and a step clock suggest stepper motors. *[I]*
- **Pull F2 to test the controller with dead motors.** The program, the serial link and the limit switch inputs should go on working, because they do not use the 24 V. *[I, from S: 76]* Switch off before pulling it.

**Test points on EH:** TP1 and TP2 (0 V) near IC17. *[P]* What TP1 carries is unknown. EF has pads marked 5V and 0V.

## Limit switches

Address 0E00. A 1 means that the switch is active. *[F: 67A2, 7514, 9D55]*

| Bit | Switch at the end where | Blocks | Shown as |
|---|---|---|---|
| 0 | X is largest | X + | `1` |
| 1 | X is smallest | X − | `2` |
| 2 | Y is largest | Y + | `3` |
| 3 | Y is smallest | Y − | `4` |
| 4 | Z is largest, away from the lens | Z up | `3` with `b` or `c` |
| 5 | **Z is smallest, near the lens** | Z down | `4` with `b` or `c` |
| 7 | EH board fitted | | |

These are controller coordinates. On the PC screen X and Y run the other way: x = 23 − X, y = 25 − Y.

**There is no switch input for rotation.** *[F: 98E6]*

**Do the switches also cut the motors directly?** Not answered by the drawings or photos:

- **Not in the cables.** The four motor wires run only through their fuses to the motor plug. No switch is in series with them. *[S: 76, 77]*
- **The Z switches do go to the logic on EF.** The ribbon plug EH2 has contacts marked `L+/-`. *[P; meaning I]*
- **Not visible:** whether a GAL on EH or the drive on EF also uses them. The tracks run under the chips, the cable and the upper board, and those GALs have not been read. Inside the stage nothing is known. Deben's Sprite has its limits [inside the drive units](../../../Research/motor-stage.md#motors-encoders-and-limits), so look there too.

**Until [tested](3-troubleshooting.md#do-the-switches-also-work-without-the-program), assume that only the program stops the motors.**

An unplugged switch reads as free or as active depending on its wiring, which is not known. **Test each switch before trusting it,** see [troubleshooting](3-troubleshooting.md#check-the-limit-switches).

## Position scale

| Axis | One count | Range of the 12-bit counter |
|---|---|---|
| X, Y | 0.00025 mm | 1.02 mm |
| Z | 0.0001 mm | 0.41 mm |
| R | 0.0225° | 92° |

*[F: 64C2, 6EE2]* Deben names the same 0.00025 mm for its Sprite, with an encoder of 2000 counts for each turn. [One turn is then 0.5 mm in X and Y](../../../Research/motor-stage.md#motors-encoders-and-limits). *[C, I]*

The program reads the counters often enough to follow them past the end of their range. **If an axis moves more than about half a range between two readings, the position is off by a whole range:** 1.024 mm in X or Y, 0.41 mm in Z. *[F: 6B60]* At the [calculated](2-operation.md#expected-speeds) 2 mm/s that takes half a second between two readings, so it is not expected.

## Address map

| Address | Use |
|---|---|
| 0200–0203 | Serial port: data, status, command, control |
| 0800, 0A00 | Keypad and display |
| 0E00 | Limit switches and EH detection |
| 0E02/3, 0E04/5, 0E0A/B | Counters X, Y, Z or R, high byte first |
| 0E06, 0E07, 0E08 | Speed X, Y, Z or R, 0 to 255 |
| 0E0C | Magnification code from EF5 |
| 0E0E | Bits 0, 1, 2: direction X, Y, Z/R. Bit 3: extra range bit. Bit 4: drives on. Bits 5 and 6: speed range, 00 is fastest. Bit 7: low clears the counters |
| 0E09, 0E10, 0E18, 0E1E | Further axes, not on these boards |
| 1000–2FFF | IC5 |
| 3000–FFFF | IC4 |

*[F: 67A2, 6CD9, 6C66, 7514, 6752]* The drives are switched on at power-on and stay on. *[F: 6C33]*
