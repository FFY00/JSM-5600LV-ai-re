# Hardware of the FIS CPU on Filipe's NP board (PP02183-1)

From sheets 48 to 52 (drawings PK02180 and PK02183, May 2000) and the board photo. The drawing number fits this board, and the parts named below are where the drawing says, as far as the photo shows them. This page covers the processor part. The image part is on sheets 51 and 53 to 56.

**All part numbers are for this board only.** Terminus' boards use the same numbers for other parts.

## Main parts

| Part | Role | Sheet |
|---|---|---|
| U1, uPD70216HLP | V50 processor, clock X1 19.6608 MHz | 49 |
| U20, U21, 27C512 | Program, even and odd bytes | 50 |
| U63, U64 | Working memory, 256 KB. Lost at power-off, there is no battery | 49 |
| **U19, XCS40** | Programmable logic. Makes the select signals for the program chips, the memory and most ports | 50 |
| U29, "10000B" | Start-up memory of U19 | 50 |
| U8, uPD72611 | SCSI | 52 |
| U17, ADM485 | RS485 bus driver | 49 |
| U9, uPD71051, and U12 | RS-232C port on NM2 | 49 |
| U22, uPD71054 | Three timers for the auto scan signals on NP15 | 50 |
| U28, uPD71055 | Parallel port: switch S1 and connector NM12 | 50 |
| X2, 7.9872 MHz | Clock for SCSI, RS-232C and the processor's timers | 49 |
| U83, PST600 | Power-on reset | 49 |
| PC1 | Optocoupler for the reset inputs | 49 |

**The processor depends on U19.** The program chips are selected by U19 pin 208 (SYS ROM0), and U19 is empty until it has loaded its contents from U29. If U29 or U19 fails, the processor cannot read its program and **the whole FIS is dead, although U1, U20 and U21 are good**. *[S: 50; the effect is I]*

## Connectors

| Connector | Use | Pins |
|---|---|---|
| NM1 | SCSI to the PC | |
| NM2 | RS-232C | 1 GND, 2 TXD, 3 RXD, 4 RTS, 5 CTS, 6 DSR, 7 DTR |
| NM3 | STATUS switch on the rear panel | 1 common, 2 to 5 = values 1, 2, 4, 8 |
| NM5, NM8, NM13 | Reset inputs, joined together. A voltage from pin 3 to pin 2 resets the processor | |
| NM6 | RS485 to EOS (CD3) | 1 guard, 2 = A, 3 = B |
| NM7 | RS485 to EVAC (FH6) | the same |
| NM9 | Photo printer | 1 GND, 2 print, 3 busy |
| NM11 | Magnification code | |
| NM12 | 8 data lines and handshake lines. Use unknown | |

*[S: 48, 49, 50, 52]*

- NM6 and NM7 are the same line. R5 and R6 (4.7 kΩ) hold it at rest. *[S: 49]*
- That the STATUS switch sets the SCSI address on this machine is *[I]*. It does so in V1.32.

## LEDs

| LED | Colour | Shows |
|---|---|---|
| LD1 | green | FIS receives from the bus |
| LD2 | yellow | FIS sends |

*[S: 49; colours also P]*

**They blink slowly.** Each LED hangs on a counter (U16, U14) that divides by 4096. One full blink takes 4096 falling edges on the line. A character has 1 to 5 of them, so a blink takes about 800 to 4000 characters. That is 1 to 4 seconds on a full bus and longer on a quiet one. *[calculated from S: 49]*

**Watch an LED for at least a minute before you call it dead.** A lit LED that never changes means no traffic, just like a dark one.

## Switch S1

Eight switches next to NM12, read by the processor through U28. ON gives 0, OFF gives 1. *[S: 50]*

**In the picture of 2026-12-23, switch 2 is OFF and all others are ON.** *[P]* What each one does is unknown until the program is dumped. **Leave them as they are**, and write the setting down before replacing the board.

This is not S2 on the vacuum board FH.

## SCSI fuse and terminator

- The terminator resistors are fixed on the board (RB13 to RB18). They get +5 V through diode D10, **before** the fuse. *[S: 52]*
- **F1 (1 A) feeds only the TERMPWR pin** of the cable. The photo shows it in the glass fuse holder at the top, marked FH1. If it is open, the terminator on this board still works, but a terminator at the other end that needs this supply does not. *[S: 52; the effect is I]*

## Status signals

One input port (U10, "PRN G") collects these: *[S: 49]*

| Bit | Signal |
|---|---|
| 0 | Printer busy |
| 7 | CPUENA, from U19 pin 210 |

V1.32 reads the same two bits at port 150 on its own board, and waits for bit 7 before it uses the image memory. Whether V3.14 also waits is not known.

## Checks without a dump

> The NP board has only low voltages (+5 V, −5 V and what they feed). Other boards in the same cabinet do not. **Stay away from the HT boards and the oil tank**, see the [HT warning](../../BJ-high-voltage/HT-V1.21/README.md).

**If the PC does not find the microscope and no LED ever changes,** check in this order. All pins are from the drawing. None of this has been tried.

| Step | Where | Good |
|---|---|---|
| 1 | Supply at TM1 | +5 V |
| 2 | Reset, U1 pin 68 | High. Low = held in reset. Switch off, unplug NM5, NM8 and NM13, and try again |
| 3 | U29 pin 4 (DONE) | High shortly after power-on. Low = U19 did not load *[I, usual behaviour of this chip family]* |
| 4 | X1 pin 3 and X2 pin 3 | Clock signals, 19.66 and 7.99 MHz |
| 5 | U20 pin 20 (chip select) | Constant pulses. None = U19 or the processor is stopped |
| 6 | U20 and U21 | Well seated, not swapped |

**If the PC finds it but nothing reacts,** listen to the bus. The [bus troubleshooting](../../../Communication/inter-board-bus/5-troubleshooting.md) uses the same connectors. How V3.14 searches for the boards is not known, so record what you see: a recording of a normal start would answer the first question on [the list](README.md#what-the-dump-will-answer).
