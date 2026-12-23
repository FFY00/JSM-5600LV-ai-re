# CF: scan drive board

Turns the small scan signals from CH into the current for the scan coils, and sets magnification, scan range and image shift. Drawing PK02133, sheets 32 to 34. No program. The addresses are in [EOS, scan drive](../CD-electron-optics/EOS-V1.34/1-hardware.md#scan-drive-board-cf-group-1-pk02133-sheets-3234).

> **⚠ ±48 V, almost 100 V from rail to rail.** The scan amplifiers' heat sinks, fuses F1 to F4 and the scan connector carry it.

Filipe's board is PP02133-4. The drawing does not give this number, so later changes are possible.

## Signal path

```
CH3 → CF1 ─ buffers U9 ─ magnification DAC U11 ─ gain and offset U4 (H), U8 (V)
      TP5 (H), TP7 (V)       TP6 (H), TP8 (V)          TP3 (H), TP4 (V)
                                                             │
   scan coils ← CF9 ← fuses ← range relays RY1–RY6 ← PA45: U1 (H), U2 (V), off the board
                              TP1 (H), TP2 (V)
```

**Follow the ramp with an oscilloscope along this line.** The first test point where one direction is missing shows the fault. H and V are two identical channels, so compare them point by point.

## Quick fault table

| Seen | Look at |
|---|---|
| No vertical, or no horizontal deflection, in every magnification | Fuses F3, F4 (V) or F1, F2 (H). Then the ±48 V of that axis: [AD B is V, AD E is H](../AA-power-supply/3-regulators.md#which-rail-feeds-what). Then U2 (V) or U1 (H) and their plugs CF7, CF11 |
| Deflection missing or wrong in one magnification range only | The relay of that range, below |
| Picture jumps in size or position when passing a range limit | Relay contact, or the sense resistor of one range |
| Wrong shape at one range, ringing at the left edge | The trimmer and capacitor of that range |
| Both axes wrong | CF1 and CH, ±5 V, +15 V, reference TP and U5 |
| Image shift does nothing or drifts | U24, U21, U22, TP9, TP11, and the ±15 V on CF13 |

## Ranges

| Range | Selected by | Relay | Sense resistor, each axis | Damping trimmer |
|---|---|---|---|---|
| ×1 (lowest magnification) | 1 | RY4 and RY6 | 2 × 2.2 Ω 3 W, read through PC1 or PC2 | VR1, VR2 |
| ×10 | 2 | RY3 and RY5 | 2 × 22 Ω ½ W, through PC5 or PC6 | VR3, VR4 |
| ×100 | 3 | RY2 | 150 Ω, through PC3 or PC4 | VR3, VR4 |
| ×1000 (highest) | 0 | RY1 | 1.43 kΩ, always in circuit | VR3, VR4 |

After power-up, before EOS sets it, the range is unknown.

**The high magnification ranges use tiny currents.** Dirt or oxide on a relay contact shows there first. *[I]* The relays carry only signal level, so contact cleaning by use does not happen. *[I]*

VR1–VR4 (20 kΩ, 10 kΩ before revision C) set the damping of the amplifiers. They do not set magnification. Do not turn them without an oscilloscope on TP1 and TP2.

## Fuses

| Fuse | Value | In series with |
|---|---|---|
| F1, F2 | 2 A | Horizontal scan coil, CF9 pins 4 and 5 |
| F3, F4 | 2 A | Vertical scan coil, CF9 pins 2 and 3 |

They protect the coils in the column. **Never replace them with a larger value.** The amplifiers also limit themselves, with 1 Ω and two 0.27 Ω 3 W resistors.

## The power amplifiers

U1 and U2 are PA45 on their own heat sinks, next to the board. *[S: 18; P: terminus]* The cable colours are the same on both. Pins 1 and 2 of each plug are both +48 V, pins 9 and 10 both −48 V.

| CF11 (U1, H) or CF7 (U2, V) pin | Colour | PA45 pin |
|---|---|---|
| 2 | RD | 3, +48 V |
| 3 | OE | 2, compensation |
| 4 | YW | 4, + input |
| 5 | GN | 5, − input |
| 6 | BE | 8, see below |
| 7 | | 7, compensation |
| 8 | GY | 1, see below. The coil hangs on this pin |
| 9 | WE | 6, −48 V |

**Pins 1 and 8 of the PA45 have opposite names on the two sheets.** Sheet 18 draws 8 as the output and 1 as the current limit, sheet 34 the reverse. The wires are the same on both. The limiting resistors sit between them, and the coil is on the side of pin 1, which fits sheet 18. *[S: 18, 34; I]* Check the PA45 data sheet before measuring at the amplifier itself.

**Swap test:** CF7 and CF11 have the same pins. With the power off, swapping the two plugs moves a dead amplifier to the other axis. *[I. Both channels use the same values on sheet 34]*

## Supplies and connectors

| Connector | Pins | From |
|---|---|---|
| CF1 | 5 GN horizontal, 4 RD 0 V, 3 WE vertical, 2 BK 0 V, 1 BN shield | CH3 |
| CF2 | 8 +48 V H, 7, 6 0 V, 5 −48 V H, 4 +48 V V, 3, 2 0 V, 1 −48 V V. C19–C22 47 µF 100 V | AD9, AD3 |
| CF3 | 3 WE autofocus signal, 2 BK 0 V, 1 BN shield | CH1 |
| CF4 | 5 GN, 4 RD: image shift H. 3 BK, 2 WE: image shift V. 1 BN shield | Fine shift coils |
| CF5 | Data from EOS, same layout as [CE9](../CE-lens-drive/README.md#connectors) without blanking | CD5 |
| CF6 | 5 +15 V, 4 0 V, 3 +5 V, 2 0 V, 1 −5 V | AC9 |
| CF7, CF11 | see above | U2, U1 |
| CF9 | 5 GN and 4 RD: H coil. 2 YW and 3 BK: V coil. 1 BN shield. 6 WE: about −27 V *[C]* from the −48 V V rail through R2 3.9 kΩ and R1 5.1 kΩ. Marked NC on sheet 34, yet sheet 18 has a wire on it | Scan coils |
| CF13 | 4 +15 V, 3, 2 0 V, 1 −15 V, for the image shift amplifier | AD1 |
| CF12 | Same as CF13, in parallel. Older cable position | |

**CF12 and CF13 differ in connector type.** Sheet 18 shows the older CF12, sheet 2 the change to CF13 (revision D).

Small capacitors: C100 100 µF 25 V, C101, C82, C102, C109 220 µF 10 V, C94, C96 220 µF 25 V.

## Image shift

U24 makes the two shift voltages, U21 drives them. TP9 ÷ 806 Ω is the horizontal current (R65) and TP11 ÷ 806 Ω the vertical (R66), as long as the coil resistance is small. *[C]* The autofocus coil signal from CF3 is mixed in through U16, so that focusing does not move the image.

Reference points: TP10 1.25 V. TP12 is the autofocus signal from CF3 after its buffer.

LED LD1 (red) is driven by EOS through CF5 A7. *[S: 32]*

## Revisions

| Revision | Date | Change |
|---|---|---|
| A | 1998-01-30 | |
| B | 1998-03-30 | |
| C | 1998-07-30 | VR1–VR4 10 → 20 kΩ, scan gain R46 (H) and R58 (V) 18.2 → 15.8 kΩ |
| D | 1998, probably October to December | Compensation capacitors: C9 and C12 removed, ×10 and ×100 joined, C10 and C13 1000 → 470 pF. Filipe's board has it: C9 and C12 are empty and R46 is 15.8 kΩ *[P]* |
