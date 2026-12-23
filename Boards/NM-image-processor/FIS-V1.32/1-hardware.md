# Hardware of the FIS CPU board (NM, PP02181-4)

> **This page is about terminus' NM board (PP02181-4) with V1.32.** Filipe's machine has no NM board. Its FIS CPU is V3.14 on the NP board, see [FIS V3.14](../../NP-image-memory/FIS-V3.14/README.md).

There is no schematic of this board. This page combines the firmware, the board photo, the GALs and the cable drawings.

## Main parts

| Part | Role | Source |
|---|---|---|
| NEC V50 (uPD70216HLP-16) | Processor, x86-compatible, with built-in timers, serial port, DMA and interrupt controller | P, F |
| U28, U31 | Program ROMs. U28 = even bytes, U31 = odd bytes. The lower half of both is empty (FF) and not used | F |
| U34 (TMS45160) | 512 KB working memory | P |
| U2 (MB89352A) | SCSI controller for the PC | P, F |
| U24 (ADM485) | RS485 driver for the bus between boards | P |
| U12 (D71051), MAX238 | RS-232C port. **Not used by this firmware** | P, F |
| PC1 | Optocoupler for the reset inputs | P |
| PST600 | Power-on reset | P |
| F1, 1 A | Fuse for the SCSI terminator power | P |
| U22, U23, U26 | GALs that select ports and memory | [GAL notes](../GALs/README.md) |

## LEDs

| LED | Text on the board | Meaning |
|---|---|---|
| LD2, yellow | RS485 TX MONI | FIS is sending on the bus |
| LD1, green | RS485 RX MONI | Something is received from the bus |

*[P. The meaning is I, from the names.]* On the newer NP board the LEDs hang on dividers and need seconds for one blink. This board may do the same, so watch for a minute. *[I]* Both only show that the bus driver runs. They can keep blinking while the main program is stuck. *[E: `abort`]*

## Connectors

| Connector | Use | Pins |
|---|---|---|
| NM1 | SCSI to the PC | |
| NM2 | RS-232C, unused | 1 GND, 2 TXD, 3 RXD, 4 RTS, 5 CTS, 6 DSR, 7 DTR |
| NM3 | SCSI address switch on the rear panel | |
| NM5, NM8, NM13 | Reset inputs | through PC1 |
| NM6 | RS485 to EOS (CD3) | 2 and 3 data pair, 1 guard, joined only to NM7 pin 1. [Pin 1 is not a ground](../../../Communication/inter-board-bus/1-wiring.md#pin-1) |
| NM7 | RS485 to EVAC (FH6) | The same |
| NM9 | Photo printer | 1 GND, 2 PRN ON, 3 PRINT BUSY |
| NM11 | Magnification code output (port 170) | |

*[S: 48 for the cables, P for the connector names. The pin functions come from the newer NP board, so check before relying on them: I]*

**SCSI address:** the switch is read only once, at reset. Changing it has no effect until FIS is reset. *[F: F26E9]*

## Interrupts

| Vector | Source | Routine |
|---|---|---|
| F8 | Timer 0, every 5 ms | F25DB |
| F9 | Bus byte sent | F8046 |
| FD | SCSI chip | F266D |
| FE | Bus byte received | F83DA |
| FF | End of picture frame, from the image system | F26A6 |

## I/O ports

| Port | Use |
|---|---|
| 100 | Selects what appears at 80000–BFFFF. 00–13 = image memory, 1E and 1F = mixing table for averaging, 80 = none, 9D = text memory. [How the GALs decode it](../../NP-image-memory/GALs/README.md#which-chip-number-is-which-memory-chip) |
| 120–13E | SCSI controller |
| 140, 142 | RS-232C, unused |
| 150 | Read. Bit 7 = image memory ready, bit 0 = printing |
| 160 | 1 = start the photo printer, 0 = finished |
| 170 | Magnification code, the same number as register 50 (00 to 87). *[F: F6B42]* |
| 200 | SCSI address switch, inverted |
| 202 | RS485 driver control |
| 210–21E | Image system registers on board NP |
| 218 | Bits 7–5 scan format, bits 0–3 single switches |
| 216 | Scan timing |
| 220, 222, 224, 228, 22A | Display DAC: colour number, colour, mask, overlay number, overlay colour. Set once at the start |

*[F]* The meaning of the NP bits is in the [NP line table notes](../../NP-image-memory/U55/README.md) and the [NP GAL notes](../../NP-image-memory/GALs/README.md).

Processor-internal ports: interrupts F800, timers F808, serial F810, DMA F820. *[F: F23C7]*

## Memory

| Address | Contents |
|---|---|
| 00000–7FFFF | Working memory. Data segment 0040 |
| 80000–BFFFF | Window into image, table or text memory, selected by port 100 |
| F0000–FFFFF | Program |

There is no battery-backed memory. Everything FIS knows about the microscope is lost at reset and has to be sent again by the boards. *[F, from the memory map]*
