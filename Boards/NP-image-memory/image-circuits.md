# NP board: image circuits (Filipe's board, PP02183-1)

From the video cable to the picture. Drawing PK02183, sheets 51 to 56. The processor part, switch S1 and SCSI are on the [FIS hardware page](FIS-V3.14/1-hardware.md). **This page does not apply to terminus' board.**

## Signal path

```
DH12 ─ NP5 ─ U56 ─┐
                  U55 ─ TP1 ─ noise filter U50, U84, U51, U48 ─ U49 ─ TP2 ─┬─ NP19, NP20, NP21 (video out)
      NP18 ─ U89 ─┘                                                       └─ U54, U90 ─ U55 ─ TP3 ─ ADC U57
                                                          X-ray dots NP4 ─ TR5 ───────────┘
ADC U57 ─ averaging RAM U46, U47 ─┬─ image memory U37 (addressed through U32, U67, tables U33, U34)
                                  └─ live picture memory U58 (tables U35, U36) ─ U59, U60 ─ U61 ─ NP3, NP9
```

*[S: 51–56. The order after the ADC follows the shared data bus ID0–15 and is partly inferred]*

## Find where the picture stops

| Step | Measure | Good | If not |
|---|---|---|---|
| 1 | NP8 pins 3 and 1 to 2 | +5 V and −5 V | [PS3 for +5 V, PS4 for −5 V, and filter AF](../AA-power-supply/3-regulators.md#af-filter-board) |
| 2 | TM1 pin 2 to 1 | +5 V | Same |
| 3 | +3.3 V at C140 | 3.3 V | Regulator U85 (MIC29150). Supplies the image memory U37 and probably U67 |
| 4 | TP1 | The video, inverted, **half as large as at TP13 on DH**, because of 75 Ω at both ends of the cable *[S: 41, 53; C]* | NP5, cable from [DH12](../DH-video-control/README.md), U56, U55 |
| 5 | TP2 | The video, upright | Filter, U49 |
| 6 | TP3 | The same, raised by about 1.6 V *[C]* | U54, U90, U55 |
| 7 | A saved image is good, the live one is not | | U58 to U62, NP3, NP9, [U35, U36](U35/README.md) |
| 8 | The live image is good, a saved one is not | | U37, U67, U32, [U33, U34](U33/README.md) |

### When something is missing

| Missing | Effect |
|---|---|
| NP5, the video cable | R20 holds the input at 0 V. An even picture without detail, but text and scale bar stay *[S: 53, 54; I]* |
| NP8, ±5 V analogue | The same. The digital part has its own +5 V on TM1 *[S: 53]* |
| +3.3 V (U85) | Stored pictures bad. The live picture probably stays good, because it does not pass through the parts on this rail. The sheet shows only U37 on it. The level converter U67 is a 3.3 V type, so it very likely hangs on it too, but its supply pins are not drawn *[S: 54, 55; I]* |
| NP7 | The picture output goes on, but the beam [only draws one horizontal line](../CH-scan-generator/circuits.md#at-power-on-and-when-something-is-missing) *[S: 36, 56; I]* |
| NP2, mains sync | R62 holds the line high. Scans that wait for the mains stop. [More](FIS-V3.14/8-image-logic.md#what-a-failure-looks-like) *[S: 53; I]* |
| The processor program | No picture: it fills the mixing table U46, U47 and the colours of U61 after every power-on *[S: 52, 54; I]* |

AG1 is analogue ground. DG1, DG2 and DG4 are digital ground.

## Noise filter

Two filter stages in series, U84 and U48, with the same corner frequency but different capacitors: 510 pF (180 + 330) and 430 pF (C10, C11) in the first, 1,200 pF (C12) and 180 pF (C13) in the second. Together they make one steep fourth-order filter, so their waveforms are not equal. The processor sets both with FIL0 and FIL1. *[S: 53; C]*

| Setting | Resistors | Corner about *[C]* | Offset trimmer |
|---|---|---|---|
| 0 | 75 Ω | Widest | none |
| 1 | 10 kΩ | 34 kHz | VR1, 10 kΩ |
| 2 | 14 kΩ | 24 kHz | VR2, 5 kΩ |
| 3 | 28 kΩ | 12 kHz | VR3, 2 kΩ |

**VR1 to VR3 only correct a small shift of brightness between the filter settings.** *[I]* If the brightness jumps when the scan speed changes, they are the place to look. Mark their position first.

## Connectors

| Connector | Pins | To |
|---|---|---|
| NP2 | 3 +5 V out, 2 mains sync in, 1 0 V | AC1 |
| NP3, NP9 | 2 video, 1 0 V. Both carry the same picture from two outputs of U61 | NP3 to VIDEO 1, a round four-contact socket, for the PC. NP9 to VIDEO 2, a BNC socket, added in revision A (2000-05-12). At VIDEO 1 the other two contacts only have a 75 Ω resistor, R1. It looks like an S-video socket with the picture on one pair *[S: 48; I]* |
| NP4 | 10 +5 V out, 8 X-ray dots in, 6 X-ray clock out, 1 0 V | ACU AT11 or external analyser |
| NP5 | Video in, 75 Ω | DH12 |
| NP6 | A1–A16 stored image data, A17 V blank, B13 ADC clock, B14 a line named NC16, which the photo recorder calls PHOTO *[S: 56, 85]*, B15 H blank, B16 V scan, B17 H scan, rest 0 V | Photo recorder |
| NP7 | 10 +5 V out, 9 vertical clock, 8 H scan, 7 V scan, 6 H blank, 5 V blank, 4 ADC clock, 3 and 2 0 V, 1 not connected on the board | CH8 |
| NP8 | 3 +5 V, 2 0 V, 1 −5 V, analogue supply | A-14 |
| NP11 | 64 pins: image data and memory addresses out, +5 V on A32 and B32 | Option |
| NP13 | A1 V blank, A2 H blank, A3 V scan, A4 H scan, A5 330 ns clock, A6 picture clock, A7 from NP15 pin 3, B1–B8 0 V | Option |
| NP14 | 3 and 2: vertical and horizontal blanking of the auto scan, 1 0 V | Option |
| NP15 | 3 signal to NP13 pin A7 through R71 100 Ω, 1 0 V | Option |
| Socket at U23, number blurred on sheet 50, probably NP12 *[I]* | The same signals and pins as NP14 | Option |
| NM11 | 2 to 9 magnification code, bits 0 to 7. 1 0 V. Sheet 48 calls this socket NM3, a name that belongs to the STATUS switch *[S: 48, 50]* | Option |
| NP16 | 5 +5 V out, 4 external clock in, 3 and 2 external signals in, 1 0 V, through U24 | Option |
| NP17 | Copy of the NP5 video, before the filter | Option |
| NP18 | Second video in, 75 Ω, chosen by RM_ON | Option |
| NP19, NP20, NP21 | Filtered video, three outputs | Photo recorder (NP21) and others |
| NP30, NP31 | Loading connectors of the logic chips U19 (NP30) and U32 (NP31). Both: 1 +5 V, 2 0 V, 3 CCLK, 4 DONE, 5 PROGRAM, 6 DIN, 7 CPU reset, 8 INIT. **Pins 9 and 10 differ.** NP30: 10 MODE0, 9 to 0 V through R92 1 kΩ. NP31: 10 DOUT, 9 MODE1, which R90 1 kΩ holds at 0 V *[S: 50, 51]* | Service |
| NM12 | Eight data lines through U28, for the [JSM-5900 family](FIS-V3.14/1-hardware.md). Not used on a JSM-5600 | None |
| NP32 | JTAG of U67: 6 TCK, 5 TDI, 4 TDO, 3 TMS, 2 0 V, 1 +5 V | Service |
| TM1 | 2 +5 V, 1 0 V, main supply | A-27 |

**The scan depends on NP7.** Without that cable CH gets no vertical clock, see [scan generator](../CH-scan-generator/circuits.md).

## Logic chips and what happens if they are lost

| Chip | Type | Content | Copy in this repository |
|---|---|---|---|
| U32 | XCS40 | Loaded at each power-on from U65 | none |
| U65 | XC17S40, serial memory | The program of U32 | **No. If it fails the board cannot be repaired without a second board** |
| U29 | XC17S40, serial memory | The program of U19, the logic chip of the processor part | **No.** Without it [the whole FIS is dead](FIS-V3.14/1-hardware.md). [Save both chips while they work](GALs/README.md#save-u29-and-u65-while-they-work) |
| U67 | XC95144XL | Only a level converter between the 5 V logic and the 3.3 V image memory. Keeps its own program | No, but [it could be written again from the drawing](GALs/README.md#u67-could-be-written-again-from-the-drawing) *[I]* |
| U61 | ADV478 | Video output. Colours set by the processor | not needed |

U19, the other XCS40, belongs to the [processor part](FIS-V3.14/1-hardware.md).

## Drawing notes

- C176 to C179, 220 pF, are on the drawing. The [four hand-fitted capacitors](../../sem-ffy00-photos.md#other-boards) on Filipe's board are therefore JEOL's. *[S: 56; P]*
- U61: sheet 54 connects TV_BLK to the pin named SYNC and TV_SYNC to the pin named BLANK. **Only the two names are swapped on the drawing, the wiring is right:** on the [ADV478](../../Research/logic-chips.md#video-and-image-memory-chips) pin 5 is SYNC and pin 7 is BLANK. *[S: 54; data sheet]*
- The socket at U70 uses only the first 2 KB of the font chip. The upper address lines are tied to 0 V. *[S: 55]*
- Parts that age: C17, C18, C19, C140, C154, all 220 µF 10 V.
- C2, 47 µF 25 V, sets the reset time of the processor together with R2. R2 was changed from 10 to 30.1 kΩ on 2000-08-11, which makes the delay three times longer, about 1.4 s for one time constant. *[S: 48, 49; C]* A dried-out C2 shortens it. *[I]*
- C149, 22 µF 25 V, clears the bus and printer latches at power-on. C4 to C7, 4.7 µF 25 V, belong to the RS-232 chip. *[S: 49]*
