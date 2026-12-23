# CH: scan generator circuits

How the board makes the scan signals, with test points, trimmers and connectors. Drawing PK02134, sheets 35 to 38. The logic chips are on [their own page](GALs/README.md), the addresses on the [EOS page](../CD-electron-optics/EOS-V1.34/1-hardware.md#scan-generator-board-ch-group-3-pk02134-sheets-3538).

## Signal path

```
Horizontal: ramp generator (TR1, U43, U30) → size and position U28 → TP10 ─┐
Vertical:   line counter U40, U35, U34 → DAC U32 → size and position U24 → TP9 ─┤
                                                                               ▼
  source switches U17, U19, U2 (live scan / automatic / spot / cross / external)
        → orthogonality VR1, VR2 → kV correction U14 → scan rotation (CH12) → S2 → CH3 → CF1
```

**The horizontal scan is an analogue ramp on this board. The vertical scan is counted from clock pulses that come from the image board (NP7 to CH8).** So:

| Seen | Likely place |
|---|---|
| One horizontal line, no vertical scan | CH8 cable, NP board, or S1 not all OFF. Then U40, U35, U34, U32 |
| One vertical line, no horizontal scan | Ramp: TR1, U44, U30, relay RY1. TP10 |
| Horizontal wrong at one scan speed only | The timing resistors for that speed, below |
| Both missing, TP9 and TP10 good | TP6 and TP7: source switches U17 and U19. TP4 and TP3: spot switch U2. Then S2, or CH3 to CF1 |
| Fine with normal scan, wrong with automatic functions | CD board, through CH11 |

## Test points

| Point | Signal |
|---|---|
| TP10 | Horizontal scan after size and position |
| TP9 | Vertical scan after size and position |
| TP6, TP7 | Horizontal and vertical after the source switches, as sent to CH4. Vertical is reduced to 0.69 of TP9 *[C]* |
| TP4, TP3 | The same, after the spot switch. At rest both are 0 V in spot mode |
| TP5 | Wobbler or dynamic focus signal to CE (CH2 pin 5) |
| TP2 | Autofocus signal from CE (CH2 pin 3), passed on to CF |
| TP1 | Wobbler and dynamic focus together, before the output switch U5. If TP1 has a signal and TP5 has none, the output is switched off (EXOUT-ON) *[S: 37]* |

References: U20 gives +2.5 V, U21 makes +3.0 V and −3.0 V from it. They were ±3.75 V before revision C, so an older board shows that. *[S: 36]*

## Source switches

Three electronic switches in series, set by EOS. *[S: 37]*

| Switch | Lines | Horizontal | Vertical |
|---|---|---|---|
| U17 | none | Normal scan | Normal scan |
| | LSP | Vertical ramp | 0 V. The beam draws one line, slowly |
| | AUTO | From CD (CH11 pin 10) | From CD (CH11 pin 8) |
| U19 | none | From U17 | From U17 |
| | CROSS | Vertical of U17 | Horizontal of U17 |
| | EX-SCAN | CH5 pin 5 | CH5 pin 3 |
| | EX-SCAN and CROSS | CH5 pin 3 | CH5 pin 5 |
| U2 | H-SPOT, V-SPOT | 0 V | 0 V |

CROSS here is a signal from EOS. It is not the switch S2, which also has a CROSS position.

**Picture size and position act only on the normal scan.** U28 and U24 sit before U17, so the scan of the automatic functions from CH11 does not pass through them. The kV correction U14 comes after the switches and acts on every scan. *[S: 36 to 38]*

**Size 000 stops the normal scan of that axis.** Unlike the gain on [board CF](../CF-scan-drive/README.md#gain-and-offset), there is no fixed path around U28 and U24. *[S: 36]*

**The registers may hold values of the automatic functions.** While such a function runs, the V50 processor writes 80, 84, 88, 8C, 8D, 90, 91, 94 and 95. Its values stay until EOS writes its own again. *[F: [V50-AUTO](../CD-electron-optics/V50-AUTO-V2.05/1-hardware.md#the-shared-bus-to-the-other-boards-sheets-20-and-21)]*

## Trimmers and switches

| Part | Sets |
|---|---|
| VR3, 2 kΩ | Horizontal ramp current, so the width at every scan speed |
| VR2, 5 kΩ | How much vertical goes into the horizontal channel |
| VR1, 5 kΩ | How much horizontal goes into the vertical channel. VR1 and VR2 make the axes square to each other |
| S2, NOR or CROSS | Swaps the two outputs. **Leave it in NOR.** In CROSS the vertical signal goes to the horizontal output and the reverse *[S: 38]* |
| S1, four switches | Test switches. **All OFF.** See [vertical position](GALs/README.md#vertical-position-u34-u35) |

## JEOL's calibration points

From [JEOL's scan calibration](../../Software/5.26/12-scan-calibration.md), for the scan Photo 2:

| Point | Condition | Goal | Set with |
|---|---|---|---|
| TP10 | Normal scan | Middle of the waveform at 0 V | Horizontal position |
| TP9 | S1-3 ON, which holds the vertical scan at the middle of the frame | **0 V** | Vertical position |

With the values set on Filipe's machine in 2002, TP9 comes to 0.00 to 0.02 V in SLOW1 to SLOW3, PHOTO1 and PHOTO2. *[C, from sheet 36 and [S1](GALs/README.md#vertical-position-u34-u35)]* JEOL's text reads `3.0Vに調整`. This is step 3, "adjust to 0 V", not 3.0 V: the lines before it are numbered 1 and 2 in the same way. *[I, strong]*

JEOL uses S2 in CROSS to compare the size of the two axes. Afterwards set S2 back to NOR and all of S1 OFF.

## Timing resistors of the horizontal ramp

Multiplexer U44 picks one path for each scan speed. All values come after the hand corrections on sheet 36.

| Name on the sheet | [EOS scan mode](../CD-electron-optics/EOS-V1.34/2-operation.md#scan-modes) | Mains | Resistors |
|---|---|---|---|
| SL1 | SLOW1 and SLOW2 | both | R75 23.2 kΩ (first 9.09, then 21.5). R74, about 78.7 kΩ, is added in EMP mode |
| SL2 | SLOW3 | 50 Hz | R71 84.5 kΩ (was 66.5) + R102 1.3 kΩ |
| SL2 | SLOW3 | 60 Hz | R94 66.5 kΩ |
| PH1 | PHOTO1 and PHOTO3 | 50 Hz | R73 464 kΩ + R90 36.5 kΩ + R91 100 kΩ |
| PH1 | PHOTO1 and PHOTO3 | 60 Hz | R95 392 kΩ + R96 7.68 kΩ |
| PH2 | PHOTO2 | 50 Hz | R72 464 kΩ + R92 15.4 kΩ (hard to read) + R93 121 kΩ |
| PH2 | PHOTO2 | 60 Hz | R72 464 kΩ + R92 15.4 kΩ + R98 1 kΩ |

**SL2 on the sheet is not SLOW2.** The rest of this page uses the names of EOS and the PC. The match follows from bits 2 and 3 of address 80, see the [EOS page](../CD-electron-optics/EOS-V1.34/1-hardware.md#scan-generator-board-ch-group-3-pk02134-sheets-3538).

Relay RY1 (TQ2) changes the ramp capacitor. C95, 0.01 µF, is always in circuit. At rest the relay adds C88 and C89, 0.1 µF each, so the total is 0.21 µF, and its second contact bridges R77 (47.5 kΩ). When it pulls, only C95 is left and R77 is in circuit. *[S: 36]* A bad contact 8–9 therefore makes the ramp about 20 times too fast at the speeds that need the large capacitors. *[C]*

### How the ramp works

*[S: 36; voltages C]*

1. TR1 charges the ramp capacitor with a constant current, set by the timing resistor. The voltage rises in a straight line from about 4 V.
2. H-SYNC low resets timer U43. It discharges the capacitor through R76, 1.47 kΩ. R78 to +12 V holds the voltage just above 4 V while the capacitors C88 and C89 are in use.
3. H-SYNC high cuts R78 off and lets the timer go. The timer goes on discharging until 4 V, then the next line starts.
   - **SLOW3 and photo scans** (relay at rest) therefore always start at 4 V.
   - **SLOW1 and SLOW2** (relay pulled) hold much lower, near 0.3 V, because R77 is then in series with R78. They start at 4 V only if H-SYNC is low for less than about 10 µs. A longer pulse gives a lower start. The length of the pulse is not on the drawings. The picture position set on Filipe's machine up to 2002 points to about 10 to 12 µs, so a start near 3.5 V, half a volt lower than in SLOW3 *[I; [how it was estimated](GALs/README.md#horizontal-timing-u29)]*. To settle it, measure CH8 pin 8 and U30 pin 1.
4. If no H-SYNC comes, the timer ends the ramp by itself at about 8 V and starts again. **So the horizontal ramp also runs without H-SYNC**, but not in step with the picture.

U30 then takes 6 V away, so U30 pin 7 starts near −2 V for a ramp that starts at 4 V. In EMP mode SCAN12 closes U48, the reference at U26 pin 1 falls from +3 to +1 V, and U30 takes away only 2 V.

## At power-on, and when something is missing

| Case | What the board does |
|---|---|
| Power-on | Latches U41, U46 and U49 have no reset. **Scan source, spot and speed are random until EOS writes them.** So are picture size and position (U28, U24) and the kV correction (U14), whose reset pins are tied to +5 V *[S: 35, 36, 38; I]* |
| Data cable CH10 unplugged, or EOS stopped | All settings stay as they were, and the scan goes on. LD1 is dark, because its +5 V comes through CH10 *[S: 35]* |
| CH8 unplugged | The ramp runs by itself and the line counter U40 stops where it is: **one bright horizontal line on the sample.** The sync inputs of U40 and U43 go to "no sync" *[S: 36; I]* |
| CH8 connected, but H-SYNC stuck low | The ramp is held at its start: no horizontal scan *[S: 36]* |
| CH11 unplugged | Normal scan is good. In automatic functions R38 and R40 hold both axes at 0 V, so the beam stands still *[S: 37]* |
| +15 V missing | U30, TR1 and the +12 V fail: no horizontal scan. The vertical scan needs only ±5 V *[S: 35, 36]* |
| HT OFF | Nothing changes. No signal from the HT board comes here *[S: 35 to 38]* |

## Connectors

| Connector | Pins | To |
|---|---|---|
| CH1 | 3 autofocus signal, 2 0 V, 1 shield | CF3 |
| CH2 | 5 wobbler or dynamic focus, 4 0 V, 3 autofocus signal in, 2 0 V, 1 shield | CE6 |
| CH3 | 5 horizontal, 4 0 V, 3 vertical, 2 0 V, 1 shield | CF1 |
| CH4 | 5 horizontal, 4 0 V, 3 vertical, 2 0 V, 1 shield. An output | Photo recorder, option |
| CH5 | 5 horizontal, 4 0 V, 3 vertical, 2 0 V, 1 shield. 1 kΩ load, limited to ±5 V | External scan in |
| CH6 | 3-pin socket, on sheet 18 without a cable. Its signals are **unknown**: the board drawing does not show it | DH19, by sheet 39 |
| CH7 | 5 +15 V, 4 0 V, 3 +5 V, 2 0 V, 1 −5 V | AC8 |
| CH8 | 10 +5 V in, 9 vertical clock, 8 H-SYNC, 7 V-SYNC, 6 H-BLK, 5 V-BLK, 4 clock, 3 and 2 0 V, 1 shield. Isolated by PC1–PC3. The clock on pin 4 is not used on this board. H-BLK only goes on to CH9 | NP7 |
| CH9 | Buffered copies of the timing signals: 8 H-SYNC, 7 V-SYNC, 6 H-BLK, 5 V-BLK. 10 +5 V, 3 and 2 0 V, 1 shield. 9 empty, 4 always high | Option |
| CH10 | Data from EOS, same layout as [CE9](../CE-lens-drive/README.md#connectors) without blanking. LED LD1 red | CD9 |
| CH11 | 10 horizontal, 9 0 V, 8 vertical, 7 0 V, 2 blanking, 1 0 V | CD13 |
| CH12 | 34 pins, for the scan rotation board | CJ1, option |
| CH13 | 5 vertical, 3 horizontal | Option |
| CH14 | 5 horizontal, 3 vertical | Beam current unit, option |

**CH12 decides whether scan rotation is used.** Pin B9 is pulled to 0 V by the rotation board. Without the board, R34 pulls it up and the signal goes straight through. No jumper is needed. *[S: 38]* Terminus has the [rotation board](../../Hardware/options.md#scan-rotation-srt).

On Filipe's board CH5 and CH14 are empty. *[P]*

## Supplies

+15, +5 and −5 V on CH7. U39 (7812) makes +12 V. The CH8 side is isolated and gets +5 V from the image board. Capacitors: C82, C93, C94 100 µF 25 V. C69, C70, C85, C119, C121 220 µF 10 V.

There is no −15 V. *[S: 35]*

**For measurements use TM1, TM3 or TM5 as 0 V.** TM2, TM4 and TM6 are the shield, the other way round from most boards. *[S: 35]* [All lugs](../../Hardware/grounding.md#which-lug-is-0-v-and-which-is-the-shield)

## Revisions

| Revision | Date | Change that can be read |
|---|---|---|
| A | 1998-01-30 | R48 10 → 4.99 kΩ: twice the range of the vertical position *[S: 36; C]* |
| B | 1998-03-30 | |
| C | 1998-10-16 | References ±3.75 → ±3.0 V, R8 1.33 → 1.62 kΩ |
| D | 1999-01-23 | R101 moved from +3.0 V to −3.0 V, so the fixed offset of the horizontal position changes sign *[S: 36]* |
| E | 2000-04-07 | Op amps U6, U16, U18, U25 082 → 4558. D8, D9 changed |
| F | 2000-04-25 | R51 2.49 → 4.22 kΩ and R68 to 10 kΩ, old value hard to read: a smaller vertical scan. The mark also stands above the timing resistors, so the split into 50 and 60 Hz paths probably came with it *[S: 36; I]* |
| G | 2000-05-12 | EMP function added |
| H | 2000-06-14 | R99 1.5 kΩ to U5, sheet 37 |
| I | 2000-08-11 | R102 added in series with R71, R78 2.87 → 2.67 kΩ, U35 PA00498C |
| J | 2000-09-07 | R101 11.5 → 6.04 kΩ. The first digit looks like a 5, but 5.04 kΩ is not a standard 1% value and 6.04 kΩ is *[I]* |

Filipe's board carries two stacked resistors at R71, and R75 23.2 kΩ and R78 2.67 kΩ, so it has at least revision I. Terminus' board has R75 9.09 kΩ and R78 2.87 kΩ, from before revision E. *[P; S: 36]* [All changes and photos](../../Documents/drawing-revisions.md)
