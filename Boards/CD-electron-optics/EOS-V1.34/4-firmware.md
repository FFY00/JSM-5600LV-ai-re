# Firmware

H8/338, 48 KB ROM. Code is at 0000–9FFB, tables at 9FFC–A71B, and the rest is empty (FF). RAM starts at F780. All values are hexadecimal unless a unit follows. Names are in [symbols.txt](listings/symbols.txt).

## RS485 bus

9600 baud, 8N1, half duplex. Node 22 is EOS.

| Node | Processor |
|---|---|
| 20 | FIS CPU, bus master |
| 21 | AUTO, the V50 on this same board |
| 22 | EOS |
| 24 | HT |
| 25 | EVAC |
| 31 | LV |
| 32 | ACU |

*[F: address loaded at the start of each board's program; 20 and 21 come from the [FIS notes](../../NM-image-processor/FIS-V1.32/4-firmware.md)]*

| Bytes | Meaning |
|---|---|
| FA | Restart the bus |
| FB, then addresses | Search. A node repeats its own address |
| FD, then addresses | Order. A node remembers the address before its own (F878) and passes the token there |
| FE | Bus runs |
| 22 | The token for EOS |
| F1 *length data checksum* | A message. Length + data + checksum = 0 (mod 256) |
| F9 | Message was bad, send it again |

More: [the bus between the boards](../../../Communication/inter-board-bus/README.md).

- A 00 at the start of a byte group is ignored. The FIS CPU sends F1 00 *length*, and EOS accepts it. *[F: 177E; E: all]*
- Messages have no destination address. Every node sees every message.
- No answer means the message was accepted.
- EOS passes the token on. If ten attempts get no answer, it sends FA. *[F: 134C–1370]*
- Queues are 32 bytes each: receive F855, send F80E. *[F: 1C56]*

*[F: receive 16FC, send 12DE; E: `boot`]*

## Commands with a value

The first byte is the command. For a 2-byte command, the second byte is the value. For a 4-byte command, the last two bytes are.

| Command | Bytes | Sets | Reply |
|---|---|---|---|
| 00 | 2 | kV code | 4704, 6000, then reset messages |
| 04, 05 | 2 | Gun tilt X, gun shift X | 84, 85 |
| 06, 07 | 2 | Gun tilt Y, gun shift Y | 86, 87 |
| 0800, **0801** | 4 | CL1. 0801 adds a signed number, limited to 0–FFF | 95, 88 |
| 0900, 0901 | 4 | Objective coarse, fine | 8900, 8901 |
| 0A, 0B | 4 | Stigmators | 8A, 8B |
| 0C | 2 | Dynamic focus amount | **8C** |
| 0D | 2 | Magnification code | 8D |
| 0E, 0F | 4 | Image shift | 8E, 8F |
| 0E01 | 6 | Both image shifts | 8E, 8F |
| 10 | 4 | Autofocus coil | 90 |
| 11, 12 | 2 | Autofocus coil alignment | 91, 92 |
| 1400 | 10 | Scan rotation, all values | |
| 1401–1404 | 4 | Scan rotation, one value | 94 |
| 15 | 4 | Contrast | 95 |
| 16 | 4 | Brightness | 96 |
| 17, 18 | 4 | Shadow contrast, COMPO brightness | 97, 98 |

**Add 20 for a relative step.** 2D01 is one step up and 2DFF is one down. The commands for the objective, 29, and for the stigmators, 2A and 2B, are 4 bytes long, for example 2900 0001. The stigmators use the last two bytes as the number of steps. **2900 and 2901 use only the last byte**, as a number from -128 to 127, so 2900 0100 does nothing. 2910 and 2911 use both bytes. All others have the number of steps in the second byte, also the image shift, for example 2E01, although 0E and 0F are 4 bytes long *[F: 6AEE, 6ACE; E: tested]*. [Size of a step](2-operation.md#step-sizes). *[F: 41AE–41E8, table 9FFC; E: `kv`, `ol`, `mag`, `cl1`]*

| Command | Bytes | Meaning | Reply |
|---|---|---|---|
| 3D *how, angle* | 4 | Image shift at an angle, 0–359 degrees. 0 lowers the value of 0F, 90 raises the value of 0E. *How*: **20 moves in slow steps, 30 in fast steps,** one every 86 ms, until 3D00 or 4C00 stops it. 80 centres the shift and needs no angle, **but a running move then goes on from the centre.** Without 20 there is no step at all. *[F: 989E; E: tested]* | 8E, 8F for each step, 3DFF about 0.4 s after the stop |
| 3E00 / 3E01 | 2 | kV change with ACC ramp / with objective ramp. Blanked in both cases | 3E80 / 3E81 |

## Commands with a function

All have 2 bytes. *[F: table A03C]*

| Command | Meaning | Reply |
|---|---|---|
| 4002 / 4004 | HT board reports HT off / on. PMT voltage zero / restored, LVSE off / on | None |
| 4700 / 4701 | Unblank / blank | 4702 / 4704. While locked, 4700 gives 4704 |
| 4801 | Reset all lenses, blanked | 4804, then 4802, then 4702 |
| 4811 | Reset the objective, blanked | 4814, then 4812, then 4702 |
| 4900 / 4901 | Wobbler off / on | 4902 after 2 s / 4904 |
| 4A00 / 4A01 | Dynamic focus off / on | 4A02 / 4A04 |
| 4B00–4B05, **4B08, 4B09** | Scan mode | 4B80 + mode |
| 4C | Move the image. Low digit is direction (0, 2, 4 to E), bit 4 fast. **Bit 5 must be set, or the image does not move and the command only stops.** 4C80 centres but does not end a repeat. Only 4C00 stops it | 8E, 8F, 4CFF |
| 4D00 / 4D01 | Autofocus coil sweep stop / start | 4D02 / 4D04 |
| 4F00–4F17 | Signal | 4F80 + signal |
| 5000 / 5001 | Backscatter shadow off / on | 5002 / 5004 |
| 5100–5107 | Backscatter segments and gain | 5180 + value |
| 5700 / 5701 | **Mains 50 / 60 Hz, used from the next scan command** | 5702 / 5704 |
| 5801 | Stigmators back to the table value | 5804 |
| 5901 / 5902 | Automatic scan start / end | None / 4B80 + mode |
| 5A00 / 5A01 | External scan off / on. **4A00, 4A01 and every 4B also switch it off,** without sending 5A02 | 5A02 / 5A04 |
| 5C00 / 5C01 | Set / clear the invert bit | 5C02 / 5C04 |
| 5D00 / 5D01 | Outputs to EOS / to the V50 | 5D02 / 5D04 |
| 6F22 | Version | EF22 010304 011026 |
| **7900 / 7901** | **P4.0 low / high, chamber scope** | 7902 / 7904 |
| 7720, 7722 | Blank and lock | 4704 |
| 7721 | Unlock | None |
| 77D0 / 77D1 | EMP mode off / on, from the next scan command. Also lens board address 14 = 00 / 80 | 77D2 / 77D4 |
| 83–98 | Values from the V50. EOS stores them and does not write them, whoever owns the outputs. 89 and 90 also make it work out and write the magnification, raster, AFC alignment and stigmators, and send 1F00 | None |

One more has 4 bytes: 7204 with 0000 or 0001 chooses the variant of 5901. *[F: 63F4, 42CE, 6228; E]*

## Calibration commands

| Command | Bytes | Sets | Reply |
|---|---|---|---|
| 1E00, 1E01 | 4 | H offset, V offset, per range | 1E80, 1E81 |
| 1E02, 1E03 | 4 | H gain, V gain, per range | 1E82, 1E83 |
| 1E04 | 2 | Objective zero from the present focus. [How the PC uses it](6-formulas-and-voltages.md#the-zero-point-comes-from-the-pc) | 1E84 and the focus, only if accepted. No 1F00 follows, [unlike V1.23](5-changes-from-v1.23.md#what-matters-on-the-bus-or-for-repairs) |
| 1E08, 1E09 | 5 | H position, V position | **1E88, 1E89** |
| 1E0A, 1E0B | 5 | H size, V size | **1E8A, 1E8B** |
| 1F03, 1F04, 1F05 | 8, 4, 2 | Autofocus alignment table | 1F03 01, 1F04 01. 1F05 is answered with 1F03, or not at all if no entry is open |
| 1F06, 1F07, 1F08 | 8, 4, 2 | Stigmator table | 1F06 01, 1F07 01. 1F08 is answered with 1F06, or not at all if no entry is open |
| 1F09 | 4 | Working distance in mm | 8900, 90, 1F0901, then 1F00, 6800, 8A, 8B |

The third byte selects the target. For 1E00 to 1E03 it is the range. For 1E08 to 1E0B, the high digit is the scan mode (0–5) and the low digit is the range. High digit 6 is EMP1 and 7 is EMP2, which have one value for all ranges. Ranges count 0 to 3 for ×1, ×10, ×100, ×1000. *[F: tables A07C, A090; E: `cal`, `calraster`; W: sem_PresetScanMagAdjData]*

## Messages sent without a request

| Message | Meaning |
|---|---|
| 772F | Start-up finished |
| 1F00 | Working distance, 0.1 mm. Not at start-up, and not after a change of the autofocus coil |
| 6800 | Raw value behind the working distance |
| 8A, 8B | Stigmators, sent with the working distance |
| 8D | Magnification raised to the lowest allowed |
| 95 | Contrast changed because CL1 changed |
| 7202 | Signal 05 or 06 selected |

## Firmware faults

These are errors in the original program.

| Fault | Effect | Address |
|---|---|---|
| Leaving an option signal (4F10 or higher) for a signal below 10, LVSE 0C included, sets the video gain to 0. The program reuses the variable that holds the gain. For 07 and 09–0B it also sets the second detector voltage to 0, just after setting it | Flat or dark image until the next contrast command | 52DE–5356; E: `option_gain` |
| Signals 05, 06, 08, 0D–0F write brightness and gain from memory that was never set | Unpredictable image levels. The emulator got 71C for both. The PC can send 05 and 06 (X-ray) and 08 (EMF without a signal switch), but never 0D to 0F. **Signals 08, 0D to 0F and 18 and above also select the video input by chance,** usually input 3 (backscatter COMPO), because that number is never set either. 05 and 06 keep the input. The next valid signal repairs everything | 4F9C, 5390, 4EE0; E: `signal` |
| Scan modes 06, 07 and 0A are accepted, but the program has no values for them and writes leftovers to the scan and video latches | Wrong scan and filter until the next good mode. The emulator got B4 and 10. PC software 5.26 does not send these on a JSM-5600, unless `seminfo.ini` was changed ([why](../../../Communication/pc-to-hardware/2-commands.md#scan-modes-and-signals)) | 748A–74DE; E: `undefined` |
| 5901 does not set the EMP bit of CH address 80, unlike scan mode 2 or 3 | On a CH board that has the EMP line, the level of the horizontal ramp may be off during automatic scan. Its speed is not affected (I) | 624E; E: `scan` |
| **The objective lens stays off.** An ACC ramp that starts while the objective lens ramps (a kV change or 4801 within about 2 s of 4811, or of a kV change after 3E01) takes over the ramp timer. The objective DAC stays at the value it has at that moment, often 0, but EOS keeps the old focus number | No focus, and no message about it. Any focus command, or 4811 again, repairs it. The other order is harmless | 6EF4, 700A; E: `ramp_cut` |
| **EOS can hang for ever 2 s after 4900 (wobbler off), if an image shift is running then.** The timer routine waits for room in the send queue. The wait is inside an interrupt, so nothing can empty the queue any more. A running shift (3D20, 3D30, 4C2x, 4C3x) makes about 23 reports a second, but the bus carries only about 17, so the queue is full after about 1 s *[C, E]*. A silent bus does the same | EOS leaves the bus and the outputs freeze. **FIS then searches for EOS without end, so nothing from the PC reaches any board, HT OFF included.** Tested with six boards on one simulated bus, shift started 0.5 s after 4900: EOS lost in 12 of 32 tries (both versions together), HT OFF never worked after that, and a reset of EOS cured it in about 2 s. Lost in 0 of 96 without the wobbler, with a pause of 3 s, or with the shift ended in time | 9582; E: `wobbler_hang`, [`eos_bus_hang.py`](tools/eos_bus_hang.py) |
| **The same hang with the wobbler on, when a kV change or lens reset ends (2 s after it began).** The timer routine of the ramp switches the wobbler on again and also waits for room, inside an interrupt | With a running image shift EOS hung **every time, 64 of 64 tries,** on the simulated bus with six boards, and HT OFF from the PC never worked after that. With the wobbler off: 0 of 32. Without an image shift: 1 of 192, with 12 commands sent at once just then | 70A8, 6FB4, 94BE, 9526; E: [`eos_bus_hang.py`](tools/eos_bus_hang.py), `reset_wobbling`, `kv_wobbling` |
| **Reports get lost while the image is moving.** The other timer routines do not wait. If the queue is full, they drop the message | With six boards on one simulated bus and a running shift, 4702 (beam on again) was lost in 26 of 48 kV changes and lens resets, and the working distance 1F00 in 7 of 16 focus changes. EOS itself does everything right. A program that waits for 4702 must have a time limit | 2C62, 8F88, 70B0; E: tested |
| **Moving the image during the autofocus coil sweep ends the sweep.** Image shift and sweep share timer B, and a new start replaces the old one | The coil stays at its last sweep value, for example 400 instead of 800, and 4D00 then sends no 4D02. A sweep started during a shift ends the shift in the same way | 09D8, 2584; E: tested |
| **The send queue can break, and EOS then repeats old messages without end.** A timer that sends a report while the main program is putting a reply in the queue, and that reply is not 4 bytes long, overwrites the length of that reply. From then on EOS reads its queue at the wrong place | EOS no longer answers, although it still carries out commands, and it sends wrong or meaningless messages at every turn. Whether it recovers is luck. It depends on where the reading position meets the queue: EOS either answered properly again within 1 to 2 s, or not within 60 s, and a new log-in can help or not. A reset of EOS always clears the queue. **Worst case: the reading position lands on a byte FF or FE.** With FF, EOS adds 2 to the length and gets 1. It sends `F1 00` and nothing more, and all boards lose the log-in. With FE it sends its whole queue as one message of 254 bytes, again and again. In both cases the reading position never moves on. So it stays that way until EOS is reset. HT OFF from the PC did not work in 12 of 12 simulated tries ([`eos_bus_hang.py`](tools/eos_bus_hang.py), `empty_queue`). **Then switch HT off with the [key](3-troubleshooting.md#ht-is-on-and-the-pc-does-not-answer).** Seen once in all random tests of both versions, with FF, during an image shift. **Both bytes can get there by themselves,** for example when one axis of the image shift rests at a value that ends in FE or FF, because every report then carries that byte. With the break forced by hand and a resting value of 07FE, EOS V1.34 got stuck at FE in 12 of 38 cases, and HT OFF failed in all of them *[E: [`eos_queue_break.py`](tools/eos_queue_break.py)]*. **HT OFF can fail in the other forms too.** In 189 breaks forced by hand, EOS recovered in 175. It went on with wrong messages in 11, and HT OFF from the PC failed for 25 s in 2 of them. In 3 it was stuck at FF, and HT OFF failed in all 3 *[E: [bus page](../../../Communication/inter-board-bus/5-troubleshooting.md)]*. So if HT OFF does nothing, use the key. **Dangerous time:** 30 µs for a 2-byte reply (such as 8D40) and 80 µs for the version reply at the focus report, 65 µs for the version reply during a lens ramp. The report comes 0.75 s after a focus change. One such command sent at a random moment in the second after a focus change would break the queue about once in 10,000 to 70,000 times (calculated). Image shift steps can do it too: 3 in 32,000 random commands | 1C56, called from 11DC and the timers with interrupts on; E: `queue_race`, [`eos_queue.py`](tools/eos_queue.py) |
| If the reply has 4 bytes like the report, the queue survives, but one message is mixed or lost | The PC shows an old working distance or shift value until the next report (I) | 1C56 |
| **EOS can go silent if node 20 keeps calling.** If a message starts late, and the turn time-out of EOS (18 ms) ends just before its fifth byte, EOS drops the message and waits for 52 ms of silence. A turn offered every 20 ms restarts that wait each time | The command is lost and EOS stays silent until the bus is quiet or a new log-in starts. The FIS gives up after 3 to 10 tries and logs in again, so in the machine this should be a short gap (I) | 178C, 134C; E: with a bus model that never gives up |
| A timer interrupt between the address and the data of a write sends one byte to address FF | One value is wrong in the hardware, while EOS replies with the right one. The gap is about 0.05 ms, so it is rare, and only happens while the coil sweep, an image shift or a lens ramp runs. In 50,000 random commands during sweeps it happened 101 times, without a sweep never. Sending the value again repairs it | 4390; E: `write_race` |
| **Dynamic focus switches itself off** if 4A01 comes within 2 s of 4900 (wobbler off). The timer that stops the wobbler also clears the outputs of the dynamic focus | EOS still reports it as on. On a tilted specimen the picture is then sharp in one strip only. 4A01 again repairs it | 9582; E: `focus_aids` |
| **The coil sweep forgets the autofocus value.** After 4D00 the coil goes to its middle, 800, and not back to the value set with 10 | The picture is slightly out of focus if the coil was not in the middle. Sending 10 with the stored value repairs it | 2584; E: `focus_aids` |
| 5901 sent twice stores the automatic scan mode as the normal one | 5902 then returns to the automatic scan mode, and not to the mode from before. Select the mode again | 6228; E: `focus_aids` |
| 4004 (HT on) always restores the contrast of signal 00, even when signal 01 (REF) is selected | With REF, the detector voltage is wrong after HT off and on, until the next contrast command | 4DA0; E: tested |
| After 4002 (HT off), a contrast, signal or CL1 command raises the PMT control voltage again | None as long as the HT board holds *PMT_ON off. EOS alone does not keep the PMT off | 39C4, 4EE0; E: tested |
| **A command can be carried out twice.** If another board refuses a message (F9) that EOS already accepted, the sender repeats it, and EOS takes the copy as new | Harmless for a value. A step command (29, 2A, 2B, 2D, 35, 36) moves two steps | 19E4; E: tested |
| A copy that follows with no F9 and no turn in between is skipped, but EOS still reads its bytes. FA in it looks like the start of a log-in | EOS is silent until the next log-in, which the bus starts by itself. Not seen with normal bus traffic, in 3,000 random command series | 1A28, 17A0; E: tested |
| A coil alignment value sent with 11 or 12 without opening its table entry is lost | The next focus, magnification, scan mode or kV command puts the table value back | 23D0; E: tested |
| 3D with an angle above 720 is not refused. 360 to 720 works as angle - 360 | The image shift jumps to leftover numbers, again at every step while it repeats. The same happens if 3D20 or 3D30 comes without an angle and the old bytes form a large number. The PC sends 0 to 359 (I) | 989E, 99C8; E: tested |
| A kV code above 36 is not refused | EOS reads past its tables. The ACC reference gets a wrong value, for example 1000 for code 37 and 1 for 7F. The PC never sends such a code | 1DBC |
| 4900 followed by 4901 within 2 s | The wobbler stops anyway, 1.5 to 2 s later | 93A6, 9582 |
| 4701 before or during a kV change or lens reset | The beam stays blanked and 4702 never comes. A program that waits for 4702 waits for ever. 4700 during the ramp unblanks at once, with the lenses still moving | 2B94, 2C3A |
| 5A with a value other than 00 or 01, and 4A and 5D with 02 or higher, send a word of leftover memory. 5A also writes leftovers to CH address 84 | A false message on the bus, such as 0302 or 0129, and a wrong scan until the next scan command. The PC never sends these | 470E, 4018, 2B36; E: `odd_values` |
| CL1 values above 0FFF are used with their low 12 bits or as 0FFF, but the reply repeats the wrong number | 08008000 gives 0 and 0800FFFF gives 4095 | 3062 |
| **A length byte FF or FE from any board stops the whole bus.** With FF the sender adds 2 and gets 1, so it sends only `F1 00`, and does that again after every log-in. With FE it sends 254 bytes without end | No board gets commands any more, until the sender is reset. A length 0 is harmless: 4 of 4 passed. FE was tested in the queue of EOS itself, and [by the bus tests](../../../Communication/inter-board-bus/5-troubleshooting.md) in all boards | 154E; E: length byte put into the send queue of the HT board by hand, all boards on one wire |
| No limit on waiting for the send queue | EOS stops if the bus stops while it has many replies to send. A kV change is the exception, it gives up after 7 tries | 6CB0, 6D16; E: `nobus` |
| 1E08 sent very early in start-up is dropped, while 1E09 to 1E0B are stored. The limit in the program is one too high | Wrong H position after power-on, if the PC sends it that early | 9792; E: `startup_cal` |
| Objective zero outside the accepted range gives no reply | The PC side cannot tell why calibration failed | 711E; E: `cal` |

## Timers

| Timer | Tick | Used for |
|---|---|---|
| TMR0 | 201.8 µs | Lens ramp 128 ticks (25.8 ms), image shift 426 (86 ms), coil sweep 71 (14.3 ms) |
| TMR1 | 25.1 ms | Working distance report 30 ticks (0.75 s), or 10 after 1F09, unblank 120 (3.01 s) |
| FRT | 100 ms | Wobbler stop |

*[F: 0832, 0B46, 0E52; E: `kv`, `wobbler`]*

## Main variables

| Address | Content |
|---|---|
| F780, F782 | Objective coarse, fine |
| F784 | CL1 |
| F786, F788 | Stigmators, commands 0A and 0B |
| F78A, F78C | Brightness, contrast for signal 00. F790, F792 for signal 01 |
| F794, F7A8 | Shadow contrast, COMPO brightness |
| F7AA | Autofocus coil |
| F7AC, F7AE | Image shift, commands 0E and 0F |
| F7B0 | Magnification code |
| F7B1–F7B4 | Gun shift and tilt |
| F7B5, F7B6 | Autofocus alignment |
| F7C4 | Objective zero |
| F7C6 | Automatic scan variant |
| F7C7, F7C8 | Blanked, blanking locked |
| F7C9 | kV change variant, command 3E |
| F7CC | Mains, 1 = 60 Hz |
| F7CE, F7D2, F7D6, F7DA | EMP1 and EMP2: H position, H size, V position, V size |
| F7DE | EMP mode |
| F7E0, F7E2 | LVSE brightness, contrast |
| F7E4 | Detector on, command 4004 |
| F878, F879 | Next node, own node |
| F87B | State of the bus |
| F88C | kV code |
| F88D, F88E | Video latch, signal |
| F8C0, F890, F920, F8F0 | H size, H position, V size, V position |
| F950 | Stigmator table |
| FA30 | Autofocus alignment table |
| FA42–FA51 | H offset, H gain, V offset, V gain |
| FA58 | Working distance, 0.1 mm |

## Tables

All constant data after the program. They are the same in V1.23, 0C3E lower.

| Address | Entries | Content |
|---|---|---|
| 9FFC | 32 words | Routine for commands 00 to 1F, also 20 to 3F |
| A03C | 32 words | Routine for commands 40 to 5F |
| A07C | 10 words | Routine for 1F00 to 1F09 |
| A090 | 12 words | Routine for 1E00 to 1E0B |
| A0A8 | 19 words | Contrast for each point of the CL1 curve |
| A0CE | 19 words | CL1 values of that curve, falling from 4095 to 0 |
| A0F4, A108 | 20 bytes each | How strongly the user's own contrast change is kept, in percent. For the PMT, and for the second detector |
| A11C | 32 bytes | Magnification steps, 18 to 170 |
| A13C | 55 words | ACC DAC for each kV code |
| A1AA | 55 words | 1000 × √(kV / 30) for each kV code |
| A218, A232 | 13 words, 13 long words | Slope and offset of the 13 lines for the lens strength |
| A266 | 91 words | Sine, 10000 × cos of 0 to 90 degrees in steps of 1 |
| A31C | 512 words | Lens strength for each 0.1 mm of working distance, falling from 23175 to 4522 |

The start values of the RAM are at 0100 to 0164. They are listed with the [variables](7-routines-and-variables.md#variables).

## Unused routines

2730, 2816, 2AFA, 642C, 458A, 12C0, 086E, 0A5E, 0B82, 0CEA and 0F30 are never called. The code from 8ABE to 8C3A is data in the listing. It is a jump table and the short routines behind it, used by 8A8C.

The full list of routines and variables: [7-routines-and-variables.md](7-routines-and-variables.md).

## Repeating the tests

Run from the `Output` folder:

```bash
gcc -O2 -shared -fPIC -o /tmp/eos_board.so Boards/CD-electron-optics/EOS-V1.34/tools/eos_board.c -lm
```

```bash
python3 Boards/CD-electron-optics/EOS-V1.34/tools/eos_sim.py Firmware/FFY00/CD/EOS-CD-U17-V1.34-PS00011.bin /tmp/eos_board.so
```

Add a scenario name to run one, or `cmd "40 04"` to send any command.
