# Troubleshooting the FIS CPU

> **This page is about terminus' NM board (PP02181-4) with V1.32.** Filipe's machine has no NM board. Its FIS CPU is V3.14 on the NP board, see [FIS V3.14](../../NP-image-memory/FIS-V3.14/README.md).

**Nothing on this page has been tried on a microscope.** It follows from the firmware and the emulator.

> Switch the microscope off before unplugging boards or cables. The checks on this page need only the low-voltage NM board and its cables. **Stay away from the HT boards and the oil tank**, see the [HT warning](../../BJ-high-voltage/HT-V1.18/README.md).

## Symptoms

| Symptom | Likely cause | Check |
|---|---|---|
| PC does not find the SCSI device, bus LEDs dark | FIS not running: supply, reset held, NP not ready | [FIS does not start](#fis-does-not-start) |
| PC does not find the device, bus LEDs blink | SCSI address, cable, terminator, or a hung program | [SCSI](#scsi) |
| PC finds the device, but no value changes and nothing reacts | Bus stopped by a missing board | [Find the board](#find-the-board-that-stops-the-bus) |
| PC reports "busy" after some commands | Same: the queue is full | [Find the board](#find-the-board-that-stops-the-bus) |
| Values are displayed correctly, but every command is ignored | PC software does not match the firmware | [Software](#pc-software-that-does-not-match) |
| All boards stop talking during use | A board died or lost power | [Find the board](#find-the-board-that-stops-the-bus) |
| It works again only after a reset | An optional board dropped out, or an interrupted SCSI transfer | [Find the board](#find-the-board-that-stops-the-bus), [SCSI](#scsi) |
| EVAC switch does nothing while the PC is on | The PC switched the front panel off. Or DIP switch S2-3 on FH is ON, and the PC program sends command 02 but does not answer [the request](2-operation.md#who-lets-the-pump-down-start) | Close the PC program or switch the PC off, wait a second and press again *[I]* |
| Bus works, but no picture | NP board or its cable | [Image](#image) |

## Find the board that stops the bus

FIS needs EOS, HT, AUTO and EVAC. If one is missing, it repeats its search forever. *[E: `missing_*`]*

**What you need:** a USB to RS485 adapter and a terminal program that shows hexadecimal. Set 9600 baud, 8 data bits, no parity, 1 stop bit. Connect it to pins 2 and 3 of NM6 or NM7, in parallel with the cable. **Only listen, do not send.** Pin 2 is A (D+), pin 3 is B (D−). If you see nonsense, swap the two wires. More on this and a decoder: [bus fault finding](../../../Communication/inter-board-bus/5-troubleshooting.md).

**The real bus has extra `00` bytes** between these, for example `FA 00 FB 22 00`. They are left out here. *[E: [simulated bus](../../../Communication/inter-board-bus/2-protocol.md#extra-bytes)]*

| What repeats | Missing board |
|---|---|
| `FA FB 22` | **EOS** (CD board) |
| `FA FB 22 22 FB 24` | **HT** (BJ board) |
| `FA FB 22 22 FB 24 24 FB 21` | **AUTO** (CD board, V50 processor) |
| `FA FB 22 22 FB 24 24 FB 21 21 FB 25` | **EVAC** (FH board) |
| `... FB 25 25 FB 31`, then `FA` | **LV** (FP board). It worked earlier and then stopped. The bus runs again when it returns. To run without it, reset FIS |
| `25 21 24 22 20` over and over | None. **The bus is running** |
| `31 25 21 24 22 20` over and over | None, and LV is present |
| Nothing at all | FIS is not sending. See [below](#fis-does-not-start) |

Right after a board drops out, you first see up to 9 short log-ins for about a second: `FA 20 22 22 24 24 ...`. They also stop at the missing board.

**Rule:** the last address after `FB`, just before the next `FA`, is the board that does not answer.

Then check that board: its supply, its own reset, its bus cable. A broken cable can hide all boards behind it. If the named board is healthy, suspect its RS485 driver.

**A search that succeeds, but messages answered with `F9` again and again:** a board refuses everything. The AUTO processor does this when its main program hangs, because its bus driver still answers. See the [AUTO notes](../../CD-electron-optics/V50-AUTO-V1.24/README.md).

**Without an adapter:** compare the two bus LEDs. Both should change now and then, perhaps only every few seconds. A bus that searches for a board makes them blink too, so the LEDs cannot replace the adapter. *[I]*

**Other boards look faulty too when the bus is dead.** EOS cannot finish its start-up without the bus. See the [EOS notes](../../CD-electron-optics/EOS-V1.23/README.md). Repair the bus first.

## FIS does not start

1. **Supply:** check 5 V at a logic chip on NM.
2. **Reset:** NM5, NM8 and NM13 are reset inputs. Unplug them one at a time, with the power off, to see if one holds the board in reset. *[S: 48, I]*
3. **NP board:** the program waits for port 150 bit 7. A dead NP board or a loose cable between NM and NP stops everything. *[F: F6131; E: `np_not_ready`. The link to NP is I]*
   - Clip a logic probe on pin 17 of U22. Steady pulses that never end mean the program is waiting there.
4. **ROMs:** U28 and U31 must not be swapped. Compare them with the [dumps](../../../Firmware).

## A bad connection or noise on the bus

**A bad contact makes single commands fail. It hardly ever stores wrong values.** One bit of random bytes was turned over for 60 s, with one message per second in each direction: *[E: `bus_noise`]*

| Damaged bytes | Messages from FIS that arrived | Values that reached FIS in time | Bus silent |
|---|---|---|---|
| 1 of 1000 | 60 of 60 | 58 of 60 | never |
| 1 of 200 | 60 of 60 | 55 of 60 | 0.6 s |
| 1 of 50 | 57 of 60 | 55 of 60 | 1.4 s |
| 1 of 20 | 53 of 60 | 54 of 60 | 2.7 s |

No wrong value was stored, and the bus always went on by itself. The boards were played by FIS' own bus driver, so real boards may [lose more](../../../Communication/inter-board-bus/5-troubleshooting.md).

## SCSI

1. **Address:** the rear switch is read only at reset. After changing it, reset FIS. *[F: F26E9]* It must differ from the PC's adapter, usually 7.
2. **Fuse F1 (1 A):** it supplies the terminator power. If it is open, transfers may be unreliable. Whether it also feeds the terminator on this board is unknown. *[P, I]*
3. **Hung program:** if the PC was switched off or crashed during a transfer, FIS can wait forever. In the emulator a SCSI bus reset did not free it, only a FIS reset did. *[E: `abort`]*
   - Sign: the bus LEDs still blink, but the PC gets no answer.
4. The device must answer an inquiry with `JEOL    PCSEM`.

## PC software that does not match

FIS V1.32 receives bus commands with SCSI command **C0**. PC software 5.26 sends them with **FA**, and also uses C1. D1 is sent only for the JSM-5900 family. *[D]* V1.32 does not know these three. It takes no data and answers "good", so **the PC software sees no error**. *[F: F2D06; E: `newer_commands`]*

Expected result: values appear, but no command works.

**This matters when replacing an NM board or changing the PC software.** The list in [compatibility.md](../../../compatibility.md) gives the software of the terminus machine as unknown. Another note in the original folder says 5.50 and 5.26 are compatible. For 5.26 that does not fit V1.32, unless that machine used other software. **The original JSM-5600 software 4.04 does not fit either.** It also sends FA, and none of its start messages reached the boards in an [emulator](../../../Communication/pc-to-hardware/listings/start-4.04-with-fis.txt). So V1.32 probably belongs to software older than 4.04, which sends C0. *[I]* 5.50 has not been checked.

Filipe's machine uses 5.26 with **FIS V3.14**, which fits: 5.26 needs a newer FIS than V1.32. V3.14 accepts `FA`, see [its commands](../../NP-image-memory/FIS-V3.14/4-firmware.md#fa-send-to-the-boards).

## Image

- Port tests are possible with the PC service program `IO32.EXE`. It reads and writes I/O ports through commands DC and DD. **Do not write to ports you do not know.**
- `D2 00` draws a test picture without using the detector or the scan. If it is displayed correctly, image memory and display work, and the fault is in the scan or the signal. *[F: F6383; that it separates the two is I]* Read it back with E8 and compare: each pixel is its column number, lowest 8 bits. [257 wrong pixels from line 409 on are normal](../../NP-image-memory/FIS-V3.14/7-image-path.md#text-and-test-pictures).
- If the program hangs at picture commands, check port 150 bit 7 as above.
- More: [NP GAL notes](../../NP-image-memory/GALs/README.md), [NM GAL notes](../GALs/README.md#if-a-chip-fails).
