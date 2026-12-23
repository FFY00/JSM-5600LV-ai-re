# Troubleshooting the FIS CPU V3.14

For Filipe's NP board. **Nothing on this page has been tried on a microscope.** It follows from the firmware, the emulator and the drawings.

> Switch the microscope off before unplugging boards or cables. The NP board has only low voltages. **Stay away from the HT boards and the oil tank**, see the [HT warning](../../BJ-high-voltage/HT-V1.21/README.md).

## Symptoms

| Symptom | Likely cause | Go to |
|---|---|---|
| PC does not find the microscope, bus LEDs never change | FIS is not running | [FIS does not start](#fis-does-not-start) |
| PC does not find it, bus LEDs blink | SCSI address, cable, fuse, or a hung transfer | [SCSI](#scsi) |
| PC finds it, but no value changes and nothing reacts | Bus stopped by a missing board | [Find the board](#find-the-board-that-stops-the-bus) |
| Software 5.26 does not finish starting, without a message | Bus stopped, or a board is silent. A normal start took about 30 s, and with EVAC missing or EOS silent it was not done after 130 s *[E: [start-up run](../../../Communication/pc-to-hardware/listings/start-with-fis-v314.txt)]* | [Find the board](#find-the-board-that-stops-the-bus) |
| SCSI error key 9, code **81** | Queue full: the bus is stopped | [Find the board](#find-the-board-that-stops-the-bus) |
| SCSI error key 9, code **82** | A board did not report the new value within 1 s | [Code 82](#code-82) |
| Commands fail now and then, not always at the same board | Bad contact or noise on the bus | [Bad connection](#a-bad-connection-or-noise-on-the-bus) |
| Everything stopped during use, for example when LV failed | A board died or lost its cable | [Find the board](#find-the-board-that-stops-the-bus) |
| EVAC and VENT buttons do nothing after a PC crash | The panel is still switched off | Restart the software, or the microscope *[I]* |
| Bus works, but the picture is wrong | Image part | [Image](#image) |
| **HT may still be on although the PC shows it off** | FIS alone was reset, for example by a short loss of its supply. HT stays on, but FIS has forgotten it *[E]* | **Switch HT off with the key switch**, then [read this](2-operation.md#after-a-restart-of-fis-alone) |
| Strange behaviour after work on the NP board | S1 changed | [Switch S1](1-hardware.md#switch-s1) |

## Find the board that stops the bus

FIS needs AUTO, EOS, HT and EVAC. If one is missing, it repeats its search forever. *[E: `missing_*`]*

**What you need:** a USB to RS485 adapter and a terminal program that shows hexadecimal. Set 9600 baud, 8 data bits, no parity, 1 stop bit. Connect it to pins 2 (A, D+) and 3 (B, D−) of NM6 or NM7, in parallel with the cable. **Only listen, do not send.** If you see nonsense, swap the two wires. [More and a decoder](../../../Communication/inter-board-bus/5-troubleshooting.md)

**The real bus has extra `00` bytes** between these. They are left out here.

| What repeats | Missing board |
|---|---|
| `FA FB 21` | **AUTO** (CD board, V50 processor) |
| `FA FB 21 21 FB 22` | **EOS** (CD board) |
| `FA FB 21 21 FB 22 22 FB 24` | **HT** (BJ board) |
| `FA FB 21 21 FB 22 22 FB 24 24 FB 25` | **EVAC** (FH board) |
| `... FB 25 25 FB 31`, then `FA` | **LV** (FP board). It was there earlier. Repair it, or reset FIS to run without it |
| `25 24 22 21 20` over and over | None. **The bus is running** |
| `31 25 24 22 21 20` over and over | None, and LV is present |
| Nothing at all | FIS is not sending. See [below](#fis-does-not-start) |

**Rule:** the last address after `FB`, just before the next `FA`, is the board that does not answer.

> **This order is for V3.14 only.** The [V1.32 table](../../NM-image-processor/FIS-V1.32/3-troubleshooting.md#find-the-board-that-stops-the-bus) starts with EOS. With the wrong table you would look at the wrong board.

Then check that board: its supply, its reset, its bus cable, its RS485 driver. A broken cable can hide all boards behind it.

**A quick test without an adapter:** if the bus stopped during use and LV is a suspect, switch the microscope off, unplug LV from the bus and switch on. FIS starts without it. *[E: `optional_dies`]* This works only for optional boards.

**The LEDs cannot replace the adapter.** A bus that searches makes them blink too.

## A bad connection or noise on the bus

**A bad contact makes single commands fail. It hardly ever stores wrong values.** In the test one bit of random bytes was turned over for 60 s, with one message per second in each direction: *[E: `bus_noise`]*

| Damaged bytes | Messages from FIS that arrived | Values that reached FIS in time | Bus silent |
|---|---|---|---|
| 1 of 1000 | 60 of 60 | 60 of 60 | never |
| 1 of 200 | 59 of 60 | 60 of 60 | never |
| 1 of 50 | 55 of 60 | 53 of 60 | 0.8 s |
| 1 of 20 | 45 of 60 | 42 of 60 | 4 s |

- **No wrong value was stored and no wrong command arrived,** because every message has a checksum. Two errors in one message can cancel each other, so it is not impossible *[I]*. The bus always went on by itself.
- So **code 82 now and then, with a different board each time**, points to the cable, a plug or a terminator, not to a board. *[I]*
- The boards were played by FIS' own bus driver. Real boards [lose more](../../../Communication/inter-board-bus/5-troubleshooting.md).
- With the adapter connected, look for `F9`. It means "damaged, send it again". On a good line there should be almost none. *[I]*

## Code 82

The PC asked FIS to wait for a report, and none came within 1 s. Possible reasons:

1. The board refused the command, for example because its conditions were not met.
2. The board did it, but took longer.
3. The board's main program hangs.
4. The message was [lost](2-operation.md#restart-after-a-fault) on the bus.
5. The bus is stopped. The queue then fills up too, and code 81 follows.
6. **The message can never be confirmed.** FIS waits only for certain [message codes](4-firmware.md#fa-send-to-the-boards). For the others, code 82 comes even if the board answered. *[E: `fa_wait`]*

How software 5.26 handles it: [PC to hardware](../../../Communication/pc-to-hardware/3-running.md).

## FIS does not start

Follow the [checks for this board](1-hardware.md#checks-without-the-program). The program adds this:

- **Is it waiting for the image logic?** It stops at start-up until port 150 bit 7 (CPUENA, from U19) is 1. In this state there is no SCSI answer and nothing on the bus. *[F: F5053; E: `np_not_ready`]*
- **Compare U20 and U21** with the [dumps](../../../Firmware/FFY00/NP). A good read is identical.

## SCSI

1. **Address:** the STATUS switch is read only when FIS starts. After a change, switch the microscope off and on. *[F: F217D]* It must differ from the PC's adapter, usually 7.
2. **Fuse F1 (1 A)** supplies the terminator power of the cable. *[S: 52]*
3. **Hung transfer:** if the PC was switched off or crashed during a transfer, FIS waits without a limit. The bus between the boards goes on. *[F: F25F4; E: `abort`]*
   - **Restart the PC first.** A SCSI bus reset frees FIS, and most adapters send one when they start. *[E: `abort`; the adapter is I]*
   - The first command after that can get a wrong answer: status 0 without data, or an old error. The next one is right. *[E: `abort`, `abort_waiting`]*
   - If it does not help, switch the microscope off and on.
4. **Damaged transfers:** the interrupt routine does nothing after a parity or phase error and does not make the chip ready again. *[F: F22D7]* So a bad cable could also end in a silent device. *[I]*
5. The device must answer an inquiry with `JEOL    PCSEM`.

## Debug text on NM2

With **S1 switch 8 OFF** the program sends status text on the RS-232C connector NM2. *[F: F0B8C, F079E; E: `debug_text`]*

| Text | Meaning |
|---|---|
| `Initialize` | The program has started and passed the processor, SCSI and serial set-up |
| `timer6 timeout` | A command with the wait flag ended with code 82 |

The other texts belong to the JSM-5900 family.

**How to try it:** *[not tried]*

1. Power off. Note all S1 positions. Set only switch 8 to OFF. **Do not touch switches 1 to 4.**
2. Connect a USB to RS-232 adapter to NM2: pin 1 GND, pin 2 TXD (output of the board), pin 3 RXD. *[S: 49]* Use an adapter for RS-232 levels, not a TTL one.
3. **Also link pin 4 (RTS) to pin 5 (CTS) on NM2.** The serial chip sends only while CTS is active. *[S: 49; the effect is I]*
4. 9600 baud, 8 data bits, no parity, 1 stop bit. *[calculated: F: F021B, F0295, S: 49]* Lines end with CR only.
5. Set the switch back afterwards.

If `Initialize` appears, the processor, U19, U20, U21 and the memory work. That makes it a good first test of a "dead" board.

## Image

**First find out which half is bad.** None of this needs HT or a specimen:

| Test | Good result | Then these work |
|---|---|---|
| 1. `D2 00`, then read 640 × 480 with `E8` | Each pixel is its column number, lowest 8 bits. [257 wrong pixels from line 409 on are normal](7-image-path.md#text-and-test-pictures) | U19, U67, U37, SCSI |
| 2. Start scan 2 with [fis_grab.py](tools/fis_grab.py), no HT | A picture arrives, evenly dark or noisy | U32, the scan clock, the frame end |
| 3. Move brightness on the PC | The grey level of the next picture follows | Video input, filter, converter U57 |
| 4. Average 1 good, average 8 bad | | U40, U41, U46, U47 |

*[E for 1 and 2 with the real program; the rest I]*

| Symptom | Next measurement | Expected | Suspect |
|---|---|---|---|
| Test 2 ends with "the picture did not end" | U32 pin 120 (DONE) | High | Low: U65 or U32 |
| | U32 pin 130 (EOS VCLK) during scan 2 | Pulses, in step with the scan lines (3.9 kHz or a multiple of it) *[calculated from 0.256 ms per line; the exact ratio is not known]* | None: U32. Present, but the beam draws only one horizontal line: NP7, cable to CH8 |
| Only slow scans never end | U32 pin 12 (AC SYNC) | 50 or 60 Hz | NP2, U25, cable from AC1 |
| Every picture is the old one | Load a new table with E0, or restart the software | The picture follows again | The table is "hold", for example after a recording |
| Even and odd columns differ | Table with a constant value, then read | All pixels equal | Unequal: U46 against U47. Equal: U38 against U39 |
| Text missing, picture good | U69 and U70, [font page](../U70/README.md) | | U69, U70 |

More symptoms for the logic chips are on [their page](8-image-logic.md#what-a-failure-looks-like).

- Live picture scrambled, saved one fine: [U35 and U36](../U35/README.md). Saved picture scrambled: [U33 and U34](../U33/README.md).
- **Do not write to ports with `IO32.EXE` unless you know them.** Command DD can reach any port, including the ones that control the processor.
