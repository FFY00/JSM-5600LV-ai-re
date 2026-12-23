# Signals end to end

One line per stage, with the point to measure. Use it to find where a signal stops: start in the middle, then go to the half that is bad. Marks as in the [README](README.md#marks).

## Image: detector to screen

| Stage | Where | Test point | Good |
|---|---|---|---|
| Electrons reach the scintillator | Collector BH8, 10 kV W403 | none, high voltage | |
| Photomultiplier | DD, control from DH2 | DH TP2 | 0 to 6 V, follows contrast |
| Preamplifier | DH U32 | DH TP14 | Video |
| Gain | DH U24 | DH TP10 | About 0.34 V with the PMT, at any contrast. 0 to 1.35 V with backscatter |
| Output to the image board | DH12 | DH TP13 | Video |
| Input | NP5 | NP TP1 | Same video, inverted and half as large (75 Ω at both ends) |
| Filter | NP U49 | NP TP2 | Same, upright |
| Converter | NP U57 | NP TP3 | About 1.6 V higher |
| Memory and picture output | NP U58, U61 | NP3, NP9 | TV picture at VIDEO 1, VIDEO 2 |
| PC | Frame grabber (VIDEO 1), SCSI (stored images) | | |

Pages: [detector and video](../Boards/DH-video-control/README.md), [image board](../Boards/NP-image-memory/image-circuits.md). NP test points are for Filipe's PP02183-1.

**Shortcut:** a monitor on VIDEO 2 shows whether the microscope or the PC is at fault. *[S: 48]*

**Automatic functions** take their own branch: DH13 (TP16) to CD11 on CD.

## Scan: clock to coil

| Stage | Where | Test point |
|---|---|---|
| Timing from the image board | NP7 to CH8 | |
| Horizontal ramp, vertical counter | CH | TP10 (H), TP9 (V) |
| Source switches | CH U17, U19 | TP6 (H), TP7 (V) |
| Spot switch | CH U2 | TP4 (H), TP3 (V) |
| Scan rotation, if fitted | CJ on CH12 | CJ TP2 (H), TP1 (V) |
| To the drive board | CH3 to CF1 | CF TP5 (H), TP7 (V) |
| Magnification | CF U11 | CF TP6 (H), TP8 (V) |
| Gain and offset | CF U4, U8 | CF TP3 (H), TP4 (V) |
| Power amplifier | PA45 U1, U2 | CF TP1 (H), TP2 (V). **±48 V area** |
| Coil | CF9 | Fuses F1 to F4 |

Pages: [scan generator](../Boards/CH-scan-generator/circuits.md), [scan drive](../Boards/CF-scan-drive/README.md).

**The vertical scan needs the image board.** A dead NP means one horizontal line on the specimen. *[S: 36, 56]*

## Lenses: command to coil

| Stage | Where | Test point |
|---|---|---|
| Command | CD6 to CE9 | LD1 on CE |
| Reference, follows kV | CE | TP16, 0 to 2.5 V |
| Condenser 2 | CE1 | TP1 = 0.486 × TP16 |
| Condenser 1 | CE1 | TP3 |
| Objective | CE2 | TP4 |
| Autofocus coil | CE7 | TP14 |
| Gun alignment | CE4 | TP8 to TP11 |

Page: [lens drive](../Boards/CE-lens-drive/README.md).

## High voltage

| Stage | Where | Test point |
|---|---|---|
| Vacuum good | FH2 to BJ1 | LD2 on FH and BJ |
| kV and filament commands | BJ | [HT test points](../Boards/BJ-high-voltage/HT-V1.21/5-expected-voltages.md) |
| Drive | BJ2 to BH1 | **Not with power on** |
| Tank | BH17, BH14, BH11 | **Not with power on** |

Page: [HT circuits](../Boards/BJ-high-voltage/circuits.md).

## Beam blanking

CD1 (external input) or EOS → line B7 of CD6 → CE9 → gun alignment on CE jumps to a fixed value. Either source alone is enough. About 5 V on CD1, pin 3 plus and pin 2 minus, blanks the beam. The input is isolated and has 330 Ω in series. If the beam stays blanked, unplug CD1 first. *[S: 20, 29; voltage C]*

## Vacuum

| Stage | Where | Test point |
|---|---|---|
| Gauge PI1 | FH1 | FH TP3, higher is better |
| Limits | FH VR1, VR2 | TP1, TP2 |
| Valve command | FH U16 | |
| Valve current | FH, across the 2.2 Ω resistor of that valve. **V3 and VV2 have none** | LED of the valve. For V3 and VV2 it shows the voltage at the driver, not the current *[S: 45, 46]* |
| Valve moved | Position switches of V4 and VV1 only | LEDs V4, VV1 |

Pages: [vacuum hardware](../Boards/FH-vacuum/EVAC-V2.01/1-hardware.md), [low vacuum unit](../Boards/FP-low-vacuum/unit-wiring.md).
