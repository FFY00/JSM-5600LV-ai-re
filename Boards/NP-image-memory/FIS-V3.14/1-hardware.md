# Hardware of the FIS CPU on Filipe's NP board (PP02183-1)

From sheets 48 to 52 (drawings PK02180 and PK02183, May 2000), the board photo and the program V3.14. Marks are explained in the [README](README.md#how-far-to-trust-each-statement). The drawing number fits this board, and the parts named below are where the drawing says, as far as the photo shows them. This page covers the processor part. The image part is on sheets 51 and 53 to 56.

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
| U22, uPD71054 | Timers for the blanking signals of the auto scan. Through U23 to NP14: pin 3 vertical, pin 2 horizontal. The same signals go to a socket on sheet 50 whose number cannot be read. Divider 213 for all three, but the first one is not connected | 50, 56 |
| U28, uPD71055 | Parallel port: switch S1 and connector NM12 | 50 |
| X2, 7.9872 MHz | Clock for SCSI, RS-232C and the processor's timers | 49 |
| U83, PST600 | Power-on reset | 49 |
| PC1 | Optocoupler for the reset inputs | 49 |

**The processor depends on U19.** The program chips are selected by U19 pin 208 (SYS ROM0), and U19 is empty until it has loaded its contents from U29. If U29 or U19 fails, the processor cannot read its program and **the whole FIS is dead, although U1, U20 and U21 are good**. *[S: 50; the effect is I]*

## Connectors

| Connector | Use | Pins |
|---|---|---|
| NM1 | SCSI to the PC | |
| NM2 | RS-232C, output of [debug text](3-troubleshooting.md#debug-text-on-nm2) | 1 GND, 2 TXD, 3 RXD, 4 RTS, 5 CTS, 6 DSR, 7 DTR |
| NM3 | STATUS switch on the rear panel | 1 common, 2 to 5 = values 1, 2, 4, 8 |
| NM5, NM8, NM13 | Reset inputs, joined together. A voltage from pin 3 to pin 2 resets the processor | |
| NM6 | RS485 to EOS (CD3) | 1 guard, 2 = A, 3 = B. Pin 1 is joined only to NM7 pin 1. [Pin 1 is not a ground](../../../Communication/inter-board-bus/1-wiring.md#pin-1) |
| NM7 | RS485 to EVAC (FH6) | the same |
| NM9 | Photo printer | 1 GND, 2 print, 3 busy |
| NM11 | Magnification code | |
| NM12 | Column controller of the JSM-5900 family. Not used on a JSM-5600 *[F: F096C]* | |

*[S: 48, 49, 50, 52]*

- NM6 and NM7 are the same line. R5 and R6 (4.7 kΩ) hold it at rest. *[S: 49]*
- The STATUS switch sets the SCSI address. The program reads it from port 200, only at start-up. *[F: F217D]*

## LEDs

| LED | Colour | Shows |
|---|---|---|
| LD1 | green | FIS receives from the bus |
| LD2 | yellow | FIS sends |

*[S: 49; colours also P]*

**They blink slowly.** Each LED hangs on a counter (U16, U14) that divides by 4096. One full blink takes 4096 falling edges on the line. A character has 1 to 5 of them, so a blink takes about 800 to 4000 characters. That is 1 to 4 seconds on a full bus and longer on a quiet one. *[calculated from S: 49]*

**Watch an LED for at least a minute before you call it dead.** A lit LED that never changes means no traffic, just like a dark one.

## Switch S1

Eight switches next to NM12, read by the processor through U28 (port 302). ON gives 0, OFF gives 1. *[S: 50; F: F079E]*

**Switches 1 to 4 set the machine model.** Switch 1 is the lowest bit. *[F: F003F; E: `machine_types`]*

| Value | 1 | 2 | 3 | 4 | Model | Boards needed on the bus |
|---|---|---|---|---|---|---|
| 0 | ON | ON | ON | ON | 5000 | 21, 22, 24, 25 |
| 1 | OFF | ON | ON | ON | 5500 | 21, 22, 24, 25 |
| **2** | **ON** | **OFF** | **ON** | **ON** | **5600, Filipe's setting** *[P]* | **21, 22, 24, 25** |
| 3 | OFF | OFF | ON | ON | 5900 | only 21, the rest through NM12 |
| 4 | ON | ON | OFF | ON | 5901 | only 21 |
| 5 | OFF | ON | OFF | ON | 5550 | 21, 22, 24, 25 |
| 6 | ON | OFF | OFF | ON | 5650 | 21, 22, 24, 25 |
| 7 | OFF | OFF | OFF | ON | 5950 | only 21 |

- **With 3, 4 or 7 the program would look for hardware that a JSM-5600 does not have.** *[F: F011E]*
- Values 8 to 15 set no model. *[F: F003F]*
- The PC can read the model with command `CC 81`.
- **Switch 8 OFF** turns on [debug text](3-troubleshooting.md#debug-text-on-nm2).
- Switches 5 to 7: no use was found.

**Write the setting down before you replace the board, and copy it.** This is not S2 on the vacuum board FH.

## SCSI fuse and terminator

- The terminator resistors are fixed on the board (RB13 to RB18). They get +5 V through diode D10, **before** the fuse. *[S: 52]*
- **F1 (1 A) feeds only the TERMPWR pin** of the cable. The photo shows it in the glass fuse holder at the top, marked FH1. If it is open, the terminator on this board still works, but a terminator at the other end that needs this supply does not. *[S: 52; the effect is I]*

## Status signals

One input port (U10, "PRN G") collects these: *[S: 49]*

| Bit | Signal |
|---|---|
| 0 | Printer busy |
| 7 | CPUENA, from U19 pin 210 |

The program reads them at port 150. **It waits for bit 7 at start-up without a time limit.** *[F: F5053; E: `np_not_ready`]*

## I/O ports

Selected inside U19. *[F, use from the program; names S: 49, 50, 52]*

| Port | Use |
|---|---|
| 100 | Image memory bank, see [bank number](8-image-logic.md#bank-number-port-100) |
| 122–128 | SCSI chip U8 |
| 140, 142 | RS-232C chip U9 |
| 150 | Status, see above |
| 160 | Printer start pulse |
| 170 | Magnification code (NM11), the same number as register 50. Codes above 87 are sent as 00. *[F: F5B3F, F9C99]* |
| 200 | STATUS switch |
| 202 | RS485 driver on and off |
| 210–21E | Image part. 216 = scan timing, 218 = scan format |
| 300, 304, 306 | NM12, JSM-5900 family |
| 302 | Switch S1 |
| 220, 222, 224, 228, 22A | Video converter U61: colour number, colour, mask, overlay number, overlay colour. Set once at the start *[F]* |
| 310, 312, 314, 316 | Timer U22, counters 0 to 2 and control |
| 320, 330 | Image part. On a JSM-5600 they stay at their start values *[I]* |
| F800–F82F, FFxx | Inside the V50: interrupts, timers, bus serial port, DMA |

**The image ports in detail.** The PC functions that use them show what they do. *[F; use D]*

| Port | Bits | Meaning |
|---|---|---|
| 210 | 7 | Picture source: 1 = X-ray signal (XR1, XR2), 0 = all others *[F: F9BFA]* |
| 210 | 0–3 | Always 0. The other bits are never set |
| 212, 214 | all | Cursor lines on the picture: second and first vertical position, 0 to 239, in steps of 2 lines |
| 21C, 21E | all | The same, second and first horizontal position, 0 to 319, in steps of 2 pixels. [Values above 255 are cut](7-image-path.md#cursor-lines) |
| 21A | all | Kind of cursor. 0 = off, 5 = one point, 6 = a frame between two points *[D: 10005EDF]* |
| 216 | all | Scan timing, see [scan modes](4-firmware.md#scan-modes) |
| 218 | 5–7 | Scan format |
| 218 | 3 | 1 = image memory frozen, or open for the processor |
| 218 | 1 | 1 = keep the displayed picture as it is *[I: set for freeze, X-ray scans and photos of a frozen picture]* |
| 218 | 0 | 0, then 1 = start the scan again |
| 218 | 2, 4 | Never used |
| 320 | 1, 2 | Set only for 240-line scans on a JSM-5900 *[F: F3712]* |

**These ports are decoded in U32.** The address lines A1 to A10 and data lines D0 to D8 go straight to it, together with IOENA from U19. So U32 sees every value in the table. *[S: 51; that it also stores them is I]* All that U19 and U32 must do is on [the logic chip page](8-image-logic.md).

<a id="checks-without-a-dump"></a>

## Checks without the program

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

**If the PC finds it but nothing reacts,** listen to the bus. The [bus troubleshooting](../../../Communication/inter-board-bus/5-troubleshooting.md) uses the same connectors. What the bytes mean is in [Find the board that stops the bus](3-troubleshooting.md#find-the-board-that-stops-the-bus).
