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

| Chip | Type | Use |
|---|---|---|
| Large chip under the sticker | 6809-type processor, 40 pins | Runs the program. The type comes from the code, the marking is hidden |
| IC4 | 64 KB EPROM, 28 pins, label JV4.01 | Program. Only 3000 to AF57 and the vectors are used |
| IC5 | ZMD U632H64, 8 KB | Memory that keeps its contents without power, and without a battery. **Holds the position** |
| IC6 | CMD G65SC51 | Serial port |
| IC2 | ADM1232 | Reset and watchdog |
| IC7 | GAL, label B032 | Address decoder *[I]* |
| Two HCTL-2000, marked X and Y | Encoder counters, 12 bits | X and Y position |
| IC20 | PM7528, two DACs | X and Y speed *[I: which DAC chip]* |
| Two AD654 | Voltage to frequency | Turn the DAC voltage into a motor clock *[I]* |
| CD4052 | Analog switch | Speed range: picks one of four capacitors for each AD654. Eight capacitors stand next to it, and four next to the one on EH *[P; use I]* |

![Encoder counters, DAC and latches on EF](ef-axis-chips.jpg)

## EH (Z or rotation)

One more HCTL-2000 (IC8), a PM7528, an AD654, a CD4052 and three GALs. **A link chooses the axis: 1/2 = Z, 2/3 = R. Filipe's board is set to Z.** *[P]*

![The link on EH, set to Z](eh-link-z.jpg)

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
| **EF4** | PC, "5600-RS board", 9-pin connector CN3. TX and GND are printed on EF |
| **EF5** | NM11 on the image board: magnification code, D0 to D7 and GND |
| **EF6** | Power, see below |
| EH2, EH3 | Ribbon cables, EH2 to EF |
| White 10-pin header next to EF4 | Not on the drawing, empty. Probably for a keypad with display, which the program supports *[I]* |
| FAN | Two pins, not checked |

*[S: 76, 77; P]* Sheet 77 calls the plug between the two boards "EF4" too. That is a different connector from the PC plug on sheet 76.

| EF6 pin | Supply |
|---|---|
| 1, 2 | 0 V and **+24 V for the motors**, from PS1 through fuse **F2 (5 A)** |
| 3, 4, 5, 6 | +15 V, 0 V, 0 V, −15 V |
| 7, 8 | 0 V, +5 V |

*[S: 76]*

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
- **Not visible:** whether a GAL on EH or the drive on EF also uses them. The tracks run under the chips, the cable and the upper board, and those GALs have not been read. Inside the stage nothing is known.

**Until [tested](3-troubleshooting.md#do-the-switches-also-work-without-the-program), assume that only the program stops the motors.**

An unplugged switch reads as free or as active depending on its wiring, which is not known. **Test each switch before trusting it,** see [troubleshooting](3-troubleshooting.md#check-the-limit-switches).

## Position scale

| Axis | One count | Range of the 12-bit counter |
|---|---|---|
| X, Y | 0.00025 mm | 1.02 mm |
| Z | 0.0001 mm | 0.41 mm |
| R | 0.0225° | 92° |

*[F: 64C2, 6EE2]* The program reads the counters often enough to follow them past the end of their range. **If an axis moves more than about half a range between two readings, the position is off by a whole range:** 1.024 mm in X or Y, 0.41 mm in Z. *[F: 6B60]* At the [calculated](2-operation.md#expected-speeds) 2 mm/s that takes half a second between two readings, so it is not expected.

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
