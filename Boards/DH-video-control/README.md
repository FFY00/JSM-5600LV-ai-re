# DH and DD: detectors and video

The path from the electron detector to the image. DD is the detector unit with the photomultiplier, drawing PK02140, sheet 39. DH is the video control board, PK02143, sheets 40 to 42. No program. The addresses are in [EOS, video](../CD-electron-optics/EOS-V1.34/1-hardware.md#video-board-dh-group-2-pk02143-sheets-4042).

> **⚠ High voltage on the detector.** The scintillator carries about 10 kV from the HT tank (cable W403), the photomultiplier socket up to 1,100 V, and the collector grid up to 300 V. Switch HT off, wait, and discharge before touching the detector.

## Signal path

```
Specimen → collector grid (from BH8) → scintillator (HV from the tank) → light guide
 → photomultiplier V1 → DH15 → input switch U34 → U32 (TP14) → noise filter
 → U29 → gain U24 → invert relay RY1 → U28 → four outputs
```

| Output | Test point | To | Gain after U28 |
|---|---|---|---|
| DH12 | TP13 | NP5, the image | −4.0 |
| DH13 | TP16 | CD11 pin 2, automatic functions. [An older cable uses pin 3](../../Hardware/cables.md#signals) | −2.0 |
| DH11 | TP12 | Option, or the ACU at AT13. Sheet 39 says "FIS PK02180 Q2". That label is old: **Q2 on the FIS panel is now a 100 V mains outlet** *[S: 39, 48]* | −2.0 |
| DH14 | TP17 | Photo recorder, older machines | −4.0 |

**U30 is not in the path.** Its output goes to switch U33, and the common pin 13 of that half of U33 is not connected. A dead U30 changes nothing. *[S: 41]*

On Filipe's board DH11, DH14 and DH16 have no cable. *[P]*

All four have their own amplifier and 75 Ω in series. **If the picture is dead but TP16 is alive, the fault is U27, the cable DH12 or the NP board.** If automatic contrast works and the picture does not, the same. *[I]*

## No picture: find where it stops

| Step | Measure | Good | If not |
|---|---|---|---|
| 1 | LEDs LD5 (+15), LD4 (−15), LD3 (+5), LD2 (−5) | All on | The regulators, below, then [AC](../AA-power-supply/3-regulators.md#which-rail-feeds-what) fuses F4–F7 |
| 2 | TP1 | −2.7 V | D11, −15 V |
| 3 | TP2, photomultiplier control, HT on | 0 to 6 V, follows contrast in the PMT mode | *PMT_ON missing at DH20 (from BJ11), then U1, U2 |
| 4 | DH2 pin 1 | +15 V | Supplies the high voltage module PS1 |
| 5 | TP14 with the beam on | A video signal | Photomultiplier, scintillator, collector, or no electrons |
| 6 | TP10, gain | **About 0.34 V with the PMT, at any contrast.** 0 to 1.35 V, following contrast, with the backscatter inputs *[F, C: [EOS](../CD-electron-optics/EOS-V1.34/6-formulas-and-voltages.md#detectors-board-dh)]* | U22, U20, reference D14 |
| 7 | TP9, brightness | −2.5 to +2.5 V | U22, U20 |
| 8 | TP13 | Video, amplified | U24, relay RY1, U28, U27 |

**TP5, TP7, TP15 and TP18 are not signals.** They are joined to the chassis ground (GRD), with TM1, TM4, TM6, TM8 and TM10. *[S: 40]* TP11 is crossed out, because it belonged to the removed U31. *[S: 41; the number is hard to read under the crossing-out]*

For the backscatter option: TP6 0 to −2.7 V gives COMPO brightness of about −1.0 to +3.0 V at DH9 pin 4. TP8 0 to −2.7 V gives shadow contrast of 0 to +1.6 V at DH10 pin 2. *[S: 42; C]*

**TP2 is 0 V whenever the HT board does not allow the photomultiplier.** Latches U6 and U8 are then disabled and pulled up, which means zero. So "no picture with HT off" is normal. *[S: 41]*

A light test without HT is not possible for the same reason, unless DH20 pin 2 is pulled to 0 V. **Do not do that with the chamber open: light destroys a powered photomultiplier.** *[I]*

## How contrast and brightness act

- **Contrast** has two controls: the photomultiplier voltage (TP2) and the gain stage U24, an AD602. It covers −10 to +30 dB. TP10 moves it by 32 dB per volt around 0.65 V. *[C; AD602 data]*
- **Brightness** (TP9) is added in different places. For PMT and AUX it goes into the first amplifier U32, before the gain. For the two backscatter inputs it goes in at U28, after the gain. *[S: 41]* So with the PMT, changing contrast also moves brightness, and with backscatter it does not.
- **Relay RY1 inverts the picture** between U24 and U28. At rest the picture is not inverted. With the PMT and AUX the brightness enters before it, so inverting turns the brightness over too: up becomes darker. With the two backscatter inputs the brightness enters after it and keeps its direction. *[S: 41; C]*

## At power-on, and when something is missing

| Case | What the board does |
|---|---|
| Power-on | Latches U6, U8 (photomultiplier), U9 (input, filter, invert) and U13 (backscatter) have no reset. **Input, filter and polarity are random until EOS writes them.** The converters U22 (contrast, brightness) and U19 (backscatter) have their reset pins tied to +5 V, so they start at a random value too *[S: 41, 42; I]* |
| Data cable DH8 unplugged, or EOS stopped | All settings stay as they were. The picture goes on, but contrast, brightness and signal choice do nothing. LD1 is dark, because its +5 V comes through DH8 *[S: 40]* |
| Cable DH20 unplugged | TP2 stays at 0 V. No secondary electron picture, but backscatter still works *[S: 41]* |
| HT READY lost | **No hardware stops the photomultiplier.** *PMT_ON is an output of the HT processor, so its program must switch it off *[S: 15, 41]* |
| +15 V missing | The high voltage module PS1 has no supply. U32 fails too, so no input works *[S: 40, 41]* |
| One output shorted or unplugged | The other three go on, each has its own amplifier *[S: 41]* |

## Noise filter

| Setting | Capacitor across U32 |
|---|---|
| 0 | none, widest bandwidth |
| 1 | C92 270 pF |
| 2 | C91 1000 pF |
| 3 | C93 1000 pF |

Settings 2 and 3 have the same value on the drawing. U31, which once served setting 0, was removed in revision A. A jumper drawn by hand joins its old output to TP14, so U32 now serves all four settings. *[S: 41]*

**Setting 0 still takes its own way out of U32:**

| Setting | Path from TP14 | If only this one gives no picture |
|---|---|---|
| 0 | Jumper, then switch U25 pins 15 to 14 | The jumper at U31 pin 6, or U25 |
| 1, 2, 3 | Switch U25 pins 2 to 3, turned on through inverter U15 | U25 or U15 |

*[S: 41; faults I]* A board where U31 was taken out without the jumper gives no picture at setting 0.

## Inputs

| Input | Load | Protection |
|---|---|---|
| DH15 PMT | 1.82 kΩ | Diodes to 0 V |
| DH16 AUX | 1.82 kΩ | Diodes to 0 V |
| DH18 backscatter TOPO | 75 Ω, then 1 kΩ | Diodes to ±5 V |
| DH17 backscatter COMPO | 75 Ω, then 1 kΩ | Diodes to ±5 V |

**DH11 to DH18 are RCA sockets that all fit each other.** A swapped plug gives no picture and does no harm. *[I]* Check the labels first.

## Detector unit DD

| Part | Type | Connection |
|---|---|---|
| V1 | Photomultiplier, JEOL part AP000380. **Very probably a Hamamatsu R647**, 13 mm: all its pins match the drawing *[I; [data and replacement](../../Research/accessories-and-detectors.md#photomultiplier)]* | Socket VX1, Hamamatsu E849-18. Signal to DH15 |
| PS1 | HPM-1.1N-NT, 0 to −1,100 V *[polarity I, from the grounded anode]* | From DH2 |
| Scintillator voltage | W403, from the HT tank output DET | See [HT circuits](../BJ-high-voltage/circuits.md) |
| Collector grid | W404, from BH8 | 3 orange signal, 1 brown shield |

DH2 to PS1: 1 WE +15 V (150 mA), 2 BE 0 V and case, 3 RD 0 V, 4 BK control 0–6 V, 5 GN shield. Control 6 V means full output, so about 183 V per volt. *[C]*

The socket has capacitors only on the last three stages. **A weak photomultiplier needs more and more control voltage for the same picture.** Write down TP2 for a normal picture at a fixed kV and probe current. It is the best early warning. *[I]* The scintillator also ages, with the same effect. [Which one to buy](../../Research/accessories-and-detectors.md#scintillator).

## Supplies

The four regulators are screwed to the chassis, not to the board. *[S: 39]*

| Plug | Regulator | Input at DH5 | Output |
|---|---|---|---|
| DH3 | U1 7815 | pin 8, +20 V | +15 V, LD5 |
| DH4 | U2 7915 | pin 5, −20 V | −15 V, LD4 |
| DH6 | U3 7805 | pin 4, +10 V | +5 V, LD3 |
| DH7 | U4 7905 | pin 1, −10 V | −5 V, LD2 |

Wires: 1 brown, 2 red, 3 orange. For the 78xx: 1 input, 2 common, 3 output. **For the 79xx: 1 common, 2 input, 3 output.** Do not swap the plugs.

DH5: 8 +20 V, 7 and 6 0 V, 5 −20 V, 4 +10 V, 3 and 2 0 V, 1 −10 V. Sheets 39 and 40 say that it comes from AC9 at ±18 and ±8 V. These labels are old. It is [AC7](../AA-power-supply/3-regulators.md).

Capacitors: C11–C14 100 µF 25 V at the inputs, C16, C17, C20, C21, C29, C31 220 µF 25 V, C4, C5, C8, C9, C23, C26, C27, C28, C54, C55, C58, C61, C80, C81 220 µF 10 V.

## Connectors

| Connector | Pins | To |
|---|---|---|
| DH1 | Same as DH2, second detector voltage for a cathodoluminescence detector (CLD). TP3 −2.7 V, TP4 control 0 to 6 V | Option |
| DH2 | above | PS1 |
| DH8 | Data from EOS, same layout as [CE9](../CE-lens-drive/README.md#connectors) without blanking. LED LD1 green | CD7 |
| DH9 | 10 GAIN-32, 9 GAIN-B, 8 GAIN-A, 7 0 V, 6 and 5 0 V, 4 COMPO brightness, 3 +5 V, 2 0 V, 1 −5 V | BE14, backscatter |
| DH10 | 8 shadow, 7 to 4 segments D to A, 3 0 V, 2 shadow contrast, 1 0 V | BE13, backscatter |
| DH19 | 3-pin socket. Its signals are **unknown**: sheets 40 to 42 do not show it | CH6, by sheet 39 |
| DH21 | 34 pins: data and address lines from EOS, ±15 V, ±5 V. For an option board | Option |
| DH20 | 3 +5 V, 2 *PMT_ON, 1 shield | BJ11 |

**DH9 pins 3 and 1 are printed "0V" on the drawing but are wired to +5 V and −5 V.** Do not use them as ground.

## Differences and open points

- The drawing has hand changes on U32 (318 → AD847) and on R57 and R46. R57 is 18.2 kΩ, as on Filipe's board *[S: 41; P]*, and R46 953 Ω. The first digits of the handwritten R46 and R45 (4.99 kΩ) are hard to read, but these are the printed values too, and the only standard 1% values that fit *[I]*. C104 is crossed out, and is empty on Filipe's board. [Revisions](../../Documents/drawing-revisions.md#detector-and-video)
- Filipe's board is probably PP02143-4 ([photo page](../../sem-ffy00-photos.md)). The drawing shows no board number that can be compared.
- The backscatter boards are called PK01251 on these sheets. The drawing in the book is [PK02251](../../Hardware/options.md).
