# Operation panel hardware

Board HJ, "OP B.", PK02156, schematic sheet 80. It sits in the operation panel HH (PK02155), sheets 78–79. Marks are explained in the [README](README.md#how-far-to-trust-each-statement).

```mermaid
flowchart LR
  K[17 keys<br/>diode matrix] -->|P4, P8| M[MCU U6]
  E[4 knobs] -->|U5, U8| M
  J[Joystick VR1<br/>HJ2] -->|AN0, AN1| M
  M -->|P1, P2, P3<br/>U1 to U4| L[LEDs]
  M <-->|TXD, RXD| R[RS-232 U9<br/>HJ1] <--> P[PC COM port]
```

## MCU

U6 is a Hitachi H8/330 (HD6473308) with program memory inside. *[S: 80]* The pin numbers are those of the 84-pin package. [Buying a new one](../../../Research/operation-panel.md#buying-and-programming-a-new-one). The sheet shows an H8/338 crossed out in revision D (1998-01-21). The program fits the H8/330: its RAM starts at FD80 and the A/D interrupt uses vector 30. *[F: 003C, 119A]*

- **Clock:** X1, 19.6608 MHz. The MCU runs at half of that, 9.8304 MHz. *[S: 80]*
- **Reset:** R4 (10 kΩ) and a 47 µF 25 V capacitor (C16 or C18, the number is blurred on the sheet) through U7 to pin 12. The panel starts roughly half a second after its supply comes on. *[C]* Shorting HJ3 pins 1 and 3 (TP11, TP12) resets it. *[S: 80]*
- **No watchdog is used.** A hung program stays hung until reset or power-off. *[F: 0AD2]*

## Pins

### LEDs

A low pin lights the LED, through buffers U1–U4. *[S: 80; F: 0F12; E: `leds`]* All of them light for about 0.2 ms at reset, too short to see. *[E: `errors`]*

| LED | Port | Pin | | LED | Port | Pin |
|---|---|---|---|---|---|---|
| XY | P3.0 | 79 | | PHOTO | P1.6 | 72 |
| TZ | P3.1 | 80 | | STIG | P1.7 | 71 |
| R | P3.2 | 81 | | Green pair LD2, LD4 (CONT, BRT) | P2.0 | 69 |
| FINE SHIFT | P3.3 | 82 | | Yellow pair LD1, LD3 (X, Y) | P2.1 | 68 |
| VIEW | P1.0 | 78 | | INST MAG | P2.2 | 67 |
| SCAN1 | P1.1 | 77 | | COARSE | P2.3 | 66 |
| SCAN2 | P1.2 | 76 | | ACB | P2.4 | 65 |
| SCAN3 | P1.3 | 75 | | AUTO STIG | P2.5 | 63 |
| SCAN4 | P1.4 | 74 | | AUTO FOCUS | P2.6 | 62 |
| FREEZE | P1.5 | 73 | | not used | P2.7 | 61 |

The LEDs run from +5VA through 47 Ω (RB1, RB8, RB13). Each buffer output also has 2.2 kΩ to 0 V (RB3–RB6), so a faint glow when off may be normal. *[S: 80; glow is I]*

### Key matrix

The MCU pulls one column low at a time and reads six rows. A pressed key reads low. Rows have 10 kΩ pull-ups (RB2), and each key has its own diode. *[S: 80; F: 0BC2]*

| Row | Port, pin | Column A: P8.0, pin 5 | Column B: P8.1, pin 6 | Column C: P8.2, pin 7 |
|---|---|---|---|---|
| R1 | P4.0, 52 | VIEW (S14, D12) `04` | INST MAG (S16, D13) `0C` | XY (S20, D16) `00` |
| R2 | P4.1, 53 | SCAN1 (S13, D11) `05` | COARSE (S9, D8) `0D` | TZ (S19, D15) `01` |
| R3 | P4.2, 54 | SCAN2 (S12, D10) `06` | STIG (S2, D1) `0B` | R (S18, D14) `02` |
| R4 | P4.3, 55 | SCAN3 (S11, D9) `07` | ACB (S3, D3) `0E` | FINE SHIFT (S21, D17) `03` |
| R5 | P4.4, 56 | SCAN4 (S7, D7) `08` | AUTO STIG (S4, D4) `0F` | PHOTO (S1, D2) `0A` |
| R6 | P4.5, 57 | FREEZE (S6, D6) `09` | AUTO FOCUS (S5, D5) `10` | none |

Each scan pulls a column low for only about 2 µs, once every 26.7 ms. With a key held in that column it lasts about 10 µs, because the firmware reads the rows twice and drops the column if the readings differ. *[F: 0BC2; E]* A meter cannot see these pulses. Use an oscilloscope.

The number in code style is the byte sent to the PC, in hex. *[F: 0D20–0DC8; E: `keys`]* S6, S16 and S18 are hard to read on the scan. Check them on the board before ordering or removing parts.

### Knobs

Each knob is an encoder with two outputs, A and B. The drawing calls it RE20F. Both have a 10 kΩ pull-up (RB9, RB11), a 1 kΩ and 0.1 µF filter, and an inverter (U5, U8). A falling edge of A at the MCU (rising at the encoder) causes an interrupt, which then reads B for the direction. *[S: 80; F: 0B1C, 0B62, 0B92, 0C98, 0CC8]*

| Knob | Part | A | B | B high | B low |
|---|---|---|---|---|---|
| Contrast, stigmator X | S15 | P6.6 / IRQ6, pin 39 | P6.0, pin 33 | `20` | `21` |
| Brightness, stigmator Y | S8 | P6.7 / IRQ7, pin 40 | P6.1, pin 34 | `22` | `23` |
| Magnification | S17 | P9.0 / IRQ2, pin 32 | P6.2, pin 35 | `24` | `25` |
| Focus | S10 | P9.1 / IRQ1, pin 31 | P6.3, pin 36 | `26` | `27` |

- They are probably optical encoders of the Copal RES20 family: its four-pin plug has the same pin order. **Today's RE20F does not fit this circuit,** because its outputs can only pull up. *[S: 80; [data sheets](../../../Research/operation-panel.md#knob-encoders); I]*
- The filter delays a rising edge more than a falling one. This could swap the directions above roughly 1000 steps per second with a RES20D, or roughly 300 if the encoder has no pull-up resistor of its own. The family is rated for 500 at most. *[C, I]*

### Joystick

VR1 on HJ2, 10 kΩ. The type is RKJXB12D-A or RKJXB120-A, the drawing does not show which. *[S: 78]* It belongs to Alps' old RKJXB family. No [data sheet](../../../Research/operation-panel.md#joystick) was found.

| HJ2 pin | Signal | MCU |
|---|---|---|
| 5 | +5 V | |
| 4 | Wiper, yellow wire | AN1, pin 44 |
| 3 | Not connected on the board | |
| 2 | Wiper, red wire | AN0, pin 43 |
| 1 | 0 V | |

By how the PC uses the codes, AN0 is left/right and AN1 is front/back. *[D]* The sheet has four labels for five pins, and the one nearest pin 2 is IMAGE-Y, which does not fit. [Open question 1](3-troubleshooting.md#open-questions) settles it.

### Serial port

U9 is a MAX238. *[S: 80]*

| Signal | MCU | Direction in the circuit | What the firmware does |
|---|---|---|---|
| TXD | P5.0, pin 22 | to PC | Sends |
| RXD | P5.1, pin 21 | from PC | Receives |
| DTR | P3.4, pin 83 | to PC | Held high, which is inactive on the cable |
| RTS | P3.7, pin 3 | to PC | Held high, inactive |
| DSR | P3.5, pin 84 | **from U9** | **Driven low** |
| CTS | P3.6, pin 1 | **from U9** | **Driven low** |

**DSR and CTS have two drivers.** All of port 3 is set as output. *[F: 0AE2; E: `power`]* U9 outputs a high there when the PC line is inactive or unplugged. `OKB.EXE` 5.26 switches those lines off, so with it this is probably the normal state. *[D: 404270; I]* Version 4.04 leaves them at the Windows default, probably on. The two chips then agree. *[D: 404180 in 4.04; I]* The firmware never reads them, so it works anyway. A failed U6 or U9 could be a result, but there is no evidence of one. *[I]*

## Expected voltages

All against 0 V (HJ1 pins 1–3). Calculated or typical for the part, not measured. *[C, I]*

| Point | Expected |
|---|---|
| HJ1 pins 13–15 | 4.75 to 5.25 V |
| U6 pin 12 (reset) | Near 5 V, low only for the first half second |
| X1 pin 8 | 19.66 MHz square wave |
| U9 pin 11 / pin 15 | About +7 to +10 V / −7 to −10 V |
| HJ1 pin 6 (TXD), panel idle | −5 to −10 V. Pulses positive for 1 ms for each byte |
| HJ1 pin 5 (RXD), PC connected, idle | −3 to −12 V. Near 0 V means no PC or a broken wire |
| U6 pins 22 and 21 (TXD, RXD), idle | Near 5 V |
| U6 port pin of an LED | On: below 0.5 V. Off: above 4 V |
| Buffer output of an LED | On: below 0.5 V. Off: about 1 to 2 V, because of the 2.2 kΩ |
| Across the 47 Ω of a lit key | About 0.5 to 1 V |
| U6 row pins 52–57 | Near 5 V. Pulses down to about 0.7 V while a key in that row is held |
| Encoder outputs A and B, turned slowly | Change between below 0.5 V and above 4 V |
| HJ2 pins 2 and 4, joystick at rest | 2.0 to 3.0 V, best 2.5 V |
| HJ2 pins 2 and 4, at the ends | Below 1.0 V and above 4.0 V, otherwise the fast speed is never reached |

## Cable and supply

*[S: 78–80, 1, 10]*

| HJ1 | Signal | Goes to |
|---|---|---|
| 1–3 | 0 V | Q 10–12, then A-11 pins 1–3 |
| 4 | Signal 0 V | PC socket Q+7 pin 5 |
| 5 | RXD | Q+7 pin 3 |
| 6 | TXD | Q+7 pin 2 |
| 7 | DTR | Q+7 pin 6 |
| 8 | DSR | Q+7 pin 4 |
| 9 | CTS | Q+7 pins 7 and 1 |
| 10 | RTS | Q+7 pin 8 |
| 11, 12 | empty | |
| 13–15 | +5 V | Q 13–15, then A-11 pins 5–7 |

The panel plugs into Q-8 (15 pins). Socket Q+7 (9 pins) goes to the PC with a **straight** cable, not a null modem cable. *[S: 78; [confirmed on a JSM-6060](../../../Research/operation-panel.md#a-panel-brought-back-to-life-jsm-6060)]*

The +5 V comes from PS3 through filter board AF10, output "OPTION OKB". PS3 also feeds BJ, CD and other boards, and no separate fuse is visible on these sheets. **A short in the panel or its cable could therefore pull down the rest of the microscope.** *[S: 1, 10; I]* D18 on HJ clamps reversed polarity.
