# ACU hardware

Board AT, "ATT CPU B.", PK02591, sheets 62–65. Photos are from the "terminus" set (`Documentation/Board Close-ups (terminus)/AT.jpg`). Wiring: sheet 61, and 67, 68 and 74 for the options. For levels, currents and wiring examples see [5-interfaces.md](5-interfaces.md). Source marks are explained in the [README](README.md#how-far-to-trust-each-statement).

## DIP switch S1

![S1 on the photographed board, 3 and 4 ON](dip-switch-s1.jpg)

ON is up, towards the word "ON". ON connects the input to 0 V, and the firmware treats 0 as ON. It is read only once, at start-up. *[S: 63; F: 2F5E–305E]*

| Switch | Option it enables | Messages | Photo |
|---|---|---|---|
| S1-1 | **BCX**: X-ray and ratemeter signals, scan area control | 72xx, 99xx, 9Axx | off |
| S1-2 | **PCD**: probe current detector (Faraday cup) | 73xx | off |
| **S1-3** | **VSITF**: vent interlock and HT READY contacts | 74xx | **ON** |
| **S1-4** | **ESITF**: external scan, three channels | 75xx | **ON** |
| S1-5 | **DMASW**: specimen current meter switch | 76xx | off |
| S1-6 to S1-8 | Not used by the firmware | | off |

The option names are from sheets 61 and 63. VSITF is the kit 5600-VSITF, PK02340 (MP-Z2456). Its drawing is on page 3 of `Documentation/Additional schematics.pdf`. What the letters stand for is not written there.

## MCU pins

U44 is a Hitachi H8/338 (HD6473388CP, PLCC-84), 19.66 MHz. *[S: 62; F: 2E34]*

| Port | MCU pins | Drives or reads |
|---|---|---|
| P1.0–P1.7 | 78, 77, 76, 75, 74, 73, 72, 71 | AD0–AD7: address and output data |
| P3.0–P3.3 | 79, 80, 81, 82 | Board code ADD0–ADD3 |
| P3.4 | 83 | Address strobe, active low |
| P3.5 | 84 | Write strobe, active low |
| P3.6 | 1 | Read strobe, active low |
| P3.7 | 3 | 0 = internal bus, 1 = external connector AT1 |
| P4.0–P4.7 | 52–59 | Input data |
| P6.0 | 33 | RS485 driver enable, 1 = send |
| P6.1 | 34 | RS485 receiver enable, always 0 = on |
| TXD0, RXD0 | 22, 21 | RS485 data |
| RES | 12 | Reset, from U41 at power-on or from AT4 / AT5 |

Port 2, the A/D inputs and all interrupt inputs are unused. **P9.0–P9.2 and P6.6–P6.7 are set as outputs, although the drawing uses them as interrupt inputs INT0–2 and INT6–7.** This does no harm unless something drives AT1 pin A13 (INT0). *[F: 2E56–2E5E; S: 62]*

## Internal bus

The MCU side and the analog side are isolated by optocouplers. The four GALs decode the bus. *[S: 62, 63; G: U22, U23, U36, U37]*

| P3 code | Address | Chip | Function |
|---|---|---|---|
| 70 | 00 read | U27 | DIP switch S1 |
| 70 | 80 write | U20 | PCD and DMASW outputs |
| 71 | 10–13 write, 18 | U14 | Horizontal DAC, then update |
| 71 | 20–23 write, 28 | U9 | Vertical DAC, then update |
| 71 | 2A write | U21 | Signal and scan selection |
| 72 | 00 write | U24 | HT READY relays, ESITF channel |
| 72 | 80 read | U29 | Option inputs |

The DACs take two bytes. Address bit 0 selects gain (0) or offset (1), and bit 1 selects the high byte.

### Outputs

| Chip | Bit | Signal | 1 means |
|---|---|---|---|
| U20 | 0 | PCD, AT18 pin 2 | cup out. **0 = cup in**, line pulled to 0 V |
| U20 | 1 | DMASW, AT19 pin 3 | line high (+24 V through 10 kΩ), 0 = pulled to 0 V |
| U21 | 0 | XRAY1_2 | X-ray pulse input 2 instead of 1 |
| U21 | 1 | RM1_2 | ratemeter amplifier selection |
| U21 | 2 | LSP | ratemeter instead of video to the EOS board |
| U21 | 3 | EXT_SCAN | external scan instead of internal |
| U21 | 4 | LSP_EN | vertical scan × 2.2 (handwritten change) |
| U24 | 0, 1 | RY1, RY2 | HT READY contacts closed |
| U24 | 2, 3 | ES0, ES1 | ESITF channel: 00 = CH1, ES1 = CH2, ES0 = CH3 |

*[S: 63, 64]*

**U20 and U24 have no reset.** Until the program writes them after the first 6000, they hold a chance value after power-on, or the old value after a reset. [Consequence for HT READY](5-interfaces.md#ht-ready-at16). *[S: 63; F]*

### Inputs (U29)

| Bit | Signal | 0 means |
|---|---|---|
| 0 | PCD sense, AT18 pin 3 | cup is in |
| 2, 3 | RY3, RY4 contacts | VENT LOCK input 1, 2 pulled to 0 V: vent allowed |
| 4, 5, 6 | ES_SL0–2, AT17 pins 2, 3, 4 | CH1, CH2, CH3 asks for external scan |

Bits 1 and 7 are not connected. An input must read the same three times, 25 ms apart, before the firmware acts. *[F: 328E–32A6, 306A; S: 63]*

## Connectors

| Connector | Goes to | Pins | Photo |
|---|---|---|---|
| AT2, AT3 | RS485: EOS board CD4, next board (handwritten: LN15). Driver U43, ADM485: pin 3 = B, pin 2 = A | 3 and 2 data, 1 digital 0 V | AT2 used |
| AT4, AT5 | Reset, from EOS CD14 to AT4. AT5 is joined to it and free. [Reset wiring](../README.md#reset) | 3 +5 V, 2 reset (pulled to 0 V) | AT4 used, AT5 empty |
| AT6 | LV-PS A-10 | 10 +5 V, 9 0 V, 6–8 +24 V, 1–3 0 V, 4–5 pump relay | used |
| AT7 | EVAC board FH9 | same, straight through | **empty** |
| AT8, AT20 | Regulator board AC10, ±5 V | 3 +5 V, 1 −5 V, 2 0 V. The two are in parallel | one used |
| AT9 | BCX input panel | 2 and 4 X-ray 1, 2. 6 and 8 ratemeter 1, 2 | empty |
| AT10 | External scan from ES board | 5 and 4 horizontal, 3 and 2 vertical | used |
| AT11 | FIS board NP4 | 8 X-ray dot, 6 X-ray clock | empty |
| AT12 | EOS CD11, ratemeter or video | 3 signal, 1 0 V | empty |
| **AT13** | Video from video board DH11 | 3 signal, 1 0 V | **empty** |
| AT14 | Internal scan from CH14 | 5 horizontal, 3 vertical | empty |
| AT15 | Scan to CH5 | 5 horizontal, 3 vertical | used |
| **AT16** | VSITF | see below | **used** |
| AT17 | ES board, control | 2–4 requests, 6 and 7 channel, 8 −5 V, 10 +5 V | used |
| AT18 | PCD | 1 0 V, 2 drive, 3 sense, 4 +24 V | hidden |
| AT19 | DMASW | 1, 2 0 V, 3 drive, 4 +24 V | empty |
| AT21 | Video to ES board | 3 signal, 1 0 V | used |
| AT1 | External expansion bus | firmware never uses it | empty |

*[S: 61–65, 67, 74; P: AT.jpg]*

**AT7 is empty in the photo of the terminus board.** So on that machine, at that time, EVAC did not get its power through the ACU as sheet 61 shows, or the machine was partly dismantled. *[P]*

**AT16 (VSITF).** For two external units, CH1 and CH2. *[S: 63, PK02340]*

| Pins | Function |
|---|---|
| 2, with 1 = 0 V | VENT LOCK CH1. Connect to pin 1 to **allow** vent (24 V relay coil RY3) |
| 4, with 3 = 0 V | VENT LOCK CH2. Same, RY4 |
| 5, 6, 7 | HT READY CH1: common, closed at HT READY, open at HT READY |
| 8, 9, 10 | HT READY CH2: same order |

The cable ends in four round connectors, VS1 to VS4. **An unused VENT LOCK channel needs its shorting plug, V-1 or V-2.**

**The board has two halves.** AT6 feeds the MCU and the bus. **The +5 V of AT8 or AT20 feeds S1, all option inputs and outputs, RY1 and RY2 as well as the analog part.** Optocouplers join the two. *[S: 62, 63, 65]* Without the second supply the MCU reads every input and switch as open.

**AT6 power** comes from two supplies: +5 V, 2 A, and +24 V, 4.3 A. *[S: 1]* BNX002 filters follow the connector. *[S: 65]*

## Analog path

**Scan:** internal scan from AT14 passes the DACs, then switch U2, then AT15. External scan from AT10 goes straight to U2.

Output = scan × gain / 4096 + 2.5 V × (offset / 2044 − 1). An offset near 2048 is therefore centred. A full picture is about ±2.23 V horizontally and ±2.54 V vertically at AT15. *[S: 64, calculated from R33–R41 and the area formula]*

**Video:** AT13 is buffered and sent to AT21, and through U10 to AT12.

## Handwritten changes on the drawing

Sheets 62–64 carry later changes by hand. This is what the photo of the terminus board shows. *[S: 62–64; P]*

| Change | On the photographed board? |
|---|---|
| R5 and R22 (470 Ω) removed | **Yes.** Both places are empty |
| R8 and R12 from 9.09 kΩ to 4.99 kΩ | **Yes**, by colour code |
| Ratemeter amplifier U5: 1 kΩ changed to 825 Ω and about 1.24 kΩ | **Yes.** Both values are fitted beside U5, by colour code |
| Scan op-amps changed from TL082 to 4558 (note dated 2000-01-12) | **No.** U3, U7 and U12 are still TL082. U1 is hidden by cables |
| X-ray dot output AT11-8 straight from the flip-flop, 0 and 5 V, instead of about 2.1 and 3.6 V | Not visible |
| **Scan amplifier: R100, R101, R102 at U19, switched by LSP_EN** | **Not visible.** No extra parts or wires on the component side near U19 or the visible part of U2. The solder side is not in the photo |

If the amplifier is missing, LSP_EN does nothing, and BCX line scans are 2.2 times smaller vertically. Normal imaging and external scan are not affected. *[S: 64; I]*

**To settle it without removing the board:** measure from U2 pin 9 to U2 pin 11 with the power off. As first drawn they are connected. With the change they are separate. *[S: 64]*

## Test points and LEDs

| Point | Signal |
|---|---|
| TP8, TP6 | Internal scan in, horizontal and vertical |
| TP1, TP2 | The same after the DACs |
| TP4, TP3 | Scan output to CH5, horizontal and vertical |
| TP5 | Ratemeter or video to AT12 |
| TP7 | +2.5 V reference |
| TP9 | X-ray dot signal |
| AG1, AG2 | Analog 0 V. Also for S1, the option inputs and outputs, and relays RY1 and RY2 |
| DG1, LG1 | Digital 0 V (MCU, bus, LEDs), +24 V return |
| Lugs TM4, TM2, TM1, TM3 | Joined to DG1, AG1 and AG2, LG1, and the shield (mounting holes H1 to H4). All are printed GRD *[S: 65]*. [Lugs of all boards](../../../Hardware/grounding.md#which-lug-is-0-v-and-which-is-the-shield) |

| LED | Meaning |
|---|---|
| LD2 INT | Internal bus access. Lit only 0.2 % of the time when running, so at best a very faint glow. Dark while waiting for message 6000 *[S: 62; G: U36; E]* |
| LD1 EXT | External bus access. Never lights, because the firmware never uses it *[F: all calls of 2410 and 25CC]* |
