# CF: scan drive board

Turns the small scan signals from CH into the current for the scan coils, and sets magnification, scan range and image shift. Drawing PK02133, sheets 32 to 34. No program. The addresses are in [EOS, scan drive](../CD-electron-optics/EOS-V1.34/1-hardware.md#scan-drive-board-cf-group-1-pk02133-sheets-3234).

> **⚠ ±48 V, almost 100 V from rail to rail.** The scan amplifiers' heat sinks, fuses F1 to F4 and the scan connector carry it.

Filipe's board is PP02133-4. The drawing does not give this number, so later changes are possible.

## Signal path

```
CH3 → CF1 ─ buffers U9 ─ magnification DAC U11 ─ gain and offset U4 (H), U8 (V)
      TP5 (H), TP7 (V)       TP6 (H), TP8 (V)          TP3 (H), TP4 (V)
                                                             │
      PA45: U1 (H), U2 (V), off the board ←──────────────────┘
        │
      fuse F2 (H), F3 (V) → CF9 → scan coil → CF9 → 2 × 2.2 Ω → TP1 (H), TP2 (V)
        → fuse F1 (H), F4 (V) → sense resistor → solid state switch PC1–PC6 → 0 V
```

The amplifier compares its input with the voltage on the sense resistor, so that resistor sets the coil current. *[S: 34]*

**Follow the ramp with an oscilloscope along this line.** The first test point where one direction is missing shows the fault. H and V are two identical channels, so compare them point by point.

## Quick fault table

| Seen | Look at |
|---|---|
| No vertical, or no horizontal deflection, in every magnification | Fuses F3, F4 (V) or F1, F2 (H). Then the ±48 V of that axis: [AD B is V, AD E is H](../AA-power-supply/3-regulators.md#which-rail-feeds-what). Then U2 (V) or U1 (H) and their plugs CF7, CF11 |
| Deflection wrong in one magnification range only | The switch or relay of that range, [below](#ranges) |
| Picture jumps in size or position when passing a range limit | Solid state switch, sense resistor or feedback relay of one range |
| Wrong shape at one range, ringing at the left edge | The trimmer and capacitor of that range |
| Both axes wrong | CF1 and CH, ±5 V, +15 V, and the 2.5 V reference U5 (half of it is on TP10) |
| Image shift does nothing or drifts | U24, U21, U22, TP9, TP11, and the ±15 V on CF13 |

## Gain and offset

Each axis has a gain and an offset setting between TP6 (H) or TP8 (V) and TP3 (H) or TP4 (V). *[S: 33; C, for R46 and R58 = 15.8 kΩ]*

| Value | Gain, address 59 (H), 55 (V) | Offset at TP3, TP4, address 58 (H), 54 (V) |
|---|---|---|
| 00 | 1.24 | −81 mV |
| 80 | 1.71 | 0 |
| FF | 2.19 | +80 mV |

**Gain 00 does not stop the scan.** A fixed path through R44 (H) and R54 (V), 12.1 kΩ, always passes the signal, and the converter only adds to it. With 00 the picture field is 72% of the field with 80, so the magnification is 1.4 times too high. On this board only the magnification converter U11 (addresses 40, 41) can turn the scan off by its value.

**The offset does not shrink with the magnification setting,** because it is added after U11. It is scaled only by the range.

**The registers may hold values of the automatic functions.** While such a function runs, the V50 processor writes 40, 41, 50, 54, 55, 58, 59, 74 and 75 before every sampling pass. Its values stay until EOS writes its own again. *[F: [V50-AUTO](../CD-electron-optics/V50-AUTO-V2.05/1-hardware.md#the-shared-bus-to-the-other-boards-sheets-20-and-21)]*

## Ranges

| Range | Selected by | Sense resistor, each axis | Switched by, H / V | Relays | Damping trimmer |
|---|---|---|---|---|---|
| ×1 (lowest magnification) | 1 | 2 × 2.2 Ω 3 W in parallel, 1.1 Ω | PC1 / PC2 | RY4, RY6 | VR1, VR2 |
| ×10 | 2 | 2 × 22 Ω ½ W in parallel, 11 Ω | PC5 / PC6 | RY3, RY5 | VR3, VR4 |
| ×100 | 3 | 150 Ω | PC3 / PC4 | RY2 | VR3, VR4 |
| ×1000 (highest) | 0 | 1.43 kΩ, always in circuit | none | RY1 | VR3, VR4 |

After power-up, before EOS sets it, the range is unknown.

**The coil current does not pass through a relay contact.** The sense resistors are switched by the solid state relays PC1 to PC6 (AQZ202). RY1 to RY6 only change the feedback and the compensation of the amplifiers. *[S: 34]*

| Part | What it does | If it fails *[C, I]* |
|---|---|---|
| PC1 to PC6, stays open | | That axis is far too small in that range. The next lower ranges use other switches and stay good |
| PC1 to PC6, stays closed | | That axis is far too large in every higher range |
| LED of one PC open | The LEDs of H and V are in series: PC1 with PC2, PC5 with PC6, PC3 with PC4 | **Both axes** are far too small in that range |
| RY4 (H), RY6 (V), contact to R27, R34 | Feedback in ×1. Also selects the damping trimmer | One axis about 25% too large in ×1 |
| RY5, both contacts, to R28, R35 | Feedback in ×10 | One axis about 20% too large in ×10 |
| RY1, RY2, RY3 | Compensation capacitors | Ringing or slow edges, not a wrong size |

"Too large" means the beam sweeps too far, so the picture shows too low a magnification in that direction.

The relay contacts carry only signal level, so use does not clean them. *[I]*

VR1–VR4 (20 kΩ, 10 kΩ before revision C) set the damping of the amplifiers. They do not set magnification. Do not turn them without an oscilloscope on TP1 and TP2.

### JEOL's test of the ranges

JEOL's calibration feeds 1.2 V DC into CF1 and measures the coil current with an ammeter in place of F1 (H) or F4 (V). The steps and the safety notes are in [scan calibration](../../Software/5.26/12-scan-calibration.md). With CF1 unplugged the current must be about 0 A.

| Range | JEOL's goal | Calculated, H / V |
|---|---|---|
| ×1 | 250 mA | 262 / 264 mA |
| ×10 | 25.0 mA | 25.1 / 25.0 mA |
| ×100 | 2.50 mA | 2.49 / 2.48 mA |
| ×1000 | 0.25 mA | 0.248 / 0.249 mA |

The calculation uses the resistors on sheets 33 and 34, the gains set on Filipe's machine in 2002, and 552 in the magnification converter. *[C]* JEOL's tool uses 552 too: when Adjust is pressed it sets Photo 2 and ×100, ×1,000, ×10,000 or ×100,000 for the four ranges, and at these EOS puts 552 into the converter. Without the tool, choose the same magnification and Photo 2 in the main window. *[E: virtual-sem, simulation only]* The 5% in ×1 is a [known difference](../CD-electron-optics/EOS-V1.34/6-formulas-and-voltages.md#check-against-2002).

**The current depends on the magnification converter,** so the test is only valid with the setting that the tool makes.

## Fuses

| Fuse | Value | In series with |
|---|---|---|
| F1, F2 | 2 A | Horizontal scan coil, CF9 pins 4 and 5 |
| F3, F4 | 2 A | Vertical scan coil, CF9 pins 2 and 3 |

They protect the coils in the column. Blown fuses can be told apart at TP1 and TP2, [see below](#at-power-on-and-when-something-is-missing). **Never replace them with a larger value.** The amplifiers also limit themselves, with 1 Ω and two 0.27 Ω 3 W resistors.

## At power-on, and when something is missing

| Case | What the board does |
|---|---|
| Power-on | Range latch U20 has no reset, and the converters for magnification and image shift are not cleared by the wiring. **Range, size and shift are unknown until EOS writes them.** *[S: 32, 33]* |
| Data cable CF5 unplugged, or EOS stopped | All settings stay as they were. LD1 is dark, because its +5 V comes through CF5 *[S: 32]* |
| CF1 unplugged | R59 and R60 hold both inputs at 0 V. The beam stands still *[S: 33]* |
| Scan coil open, CF9 unplugged, or F2 or F3 blown | No current in that axis. The amplifier has no feedback and goes to one of its rails, near ±48 V. TP1 or TP2 shows about 0 V *[S: 34; I]* |
| **F1 or F4 blown** | No current either, but **TP1 (F1) or TP2 (F4) can now carry almost 48 V**, through the coil *[S: 34; I]* |
| +15 V on CF6 missing | Only the magnification converter U11 uses it. Both axes fail *[S: 32, 33]* |
| +5 V missing | All range switches open and the small amplifiers fail *[S: 32, 34]* |
| ±15 V on CF13 missing | No image shift, but the scan is good *[S: 32]* |
| HT OFF | Nothing changes. The scan goes on *[S: 32 to 34]* |

## The power amplifiers

U1 and U2 are PA45 on their own heat sinks, next to the board. *[S: 18; P: terminus]* The cable colours are the same on both. Pins 1 and 2 of each plug are both +48 V, pins 9 and 10 both −48 V.

| CF11 (U1, H) or CF7 (U2, V) pin | Colour | PA45 pin |
|---|---|---|
| 2 | RD | 3, +48 V |
| 3 | OE | 2, compensation |
| 4 | YW | 4, + input |
| 5 | GN | 5, − input |
| 6 | BE | 8, output |
| 7 | | 7, compensation |
| 8 | GY | 1, current sense. The coil hangs on this pin |
| 9 | WE | 6, −48 V |

**Pins 1 and 8 of the PA45 have opposite names on the two sheets.** Sheet 18 draws 8 as the output and 1 as the current limit, sheet 34 the reverse. The wires are the same on both. **Sheet 18 is right:** in the [maker's own circuit](../../Research/parts-and-drawings.md#power-amplifier-pa45) pin 8 drives, the limiting resistor goes from 8 to 1, and the coil hangs on pin 1. *[S: 18, 34]*

**Current limit:** about 4.9 A. The resistors R18 (1 Ω), R14 and R15 (0.27 Ω each) are in parallel between pins 8 and 1, together 0.119 Ω. By the [data sheet](../../Research/parts-and-drawings.md#power-amplifier-pa45) the limit is 0.83 V / (0.119 Ω + 0.05 Ω). *[S: 34; C]*

- The limit is far above the 2 A fuses, so a short in the coil circuit blows a fuse before the amplifier limits. **Never bridge F1 to F4.** *[I]*
- The limit does not save the amplifier. At 4.9 A with 48 V across it, it would turn 235 W into heat. It stands 85 W. *[C]*
- Quick check without opening anything else: between pins 6 and 8 of CF11 or CF7 there should be about 0.12 Ω with the power off. *[C]*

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
| CF9 | 5 GN and 4 RD: H coil. 2 YW and 3 BK: V coil. 1 BN shield. 6 WE: about −27 V *[C]* from the −48 V V rail through R2 3.9 kΩ and R1 5.1 kΩ. Marked NC on sheet 34, yet sheet 18 has a wire on it. **Almost certainly the voltage of an electrode at the beam,** as on two older JEOLs with the same −27 V *[I, [comparison](../../Research/lens-and-scan.md#the-white-wire-of-cf9)]* | Scan coils |
| CF13 | 4 +15 V, 3, 2 0 V, 1 −15 V, for the image shift amplifier | AD1 |
| CF12 | Same as CF13, in parallel. Older cable position | |

**CF12 and CF13 differ in connector type.** Sheet 18 shows the older CF12, sheet 2 the change to CF13 (revision D).

Small capacitors: C100 100 µF 25 V, C101, C62, C102, C109 220 µF 10 V, C94, C96 220 µF 25 V.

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
