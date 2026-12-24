# Firmware

H8/338, 48 KB ROM. Code is at 0000–93BD, tables at 93BE–9AED, and the rest is empty (FF). RAM starts at F780. All values are hexadecimal unless a unit follows. Names are in [symbols.txt](listings/symbols.txt).

## RS485 bus

9600 baud, 8N1, half duplex. Node 22 is EOS.

| Node | Processor |
|---|---|
| 20 | FIS CPU, bus master |
| 21 | AUTO, the V50 on this same CD board |
| 22 | EOS |
| 24 | HT |
| 25 | EVAC |
| 31 | LV |
| 32 | ACU |

*[F: address loaded at the start of each board's program; 20 and 21 come from the [FIS notes](../../NM-image-processor/FIS-V1.32/README.md)]*

| Bytes | Meaning |
|---|---|
| FA | Restart the bus |
| FB, then addresses | Search. A node repeats its own address |
| FD, then addresses | Order. A node remembers the address before its own (F85E) and passes the token there |
| FE | Bus runs |
| 22 | The token for EOS |
| F1 *length data checksum* | A message. Length + data + checksum = 0 (mod 256) |
| F9 | Message was bad, send it again |

More: [the bus between the boards](../../../Communication/inter-board-bus/README.md).

- A 00 at the start of a byte group is ignored. The FIS CPU sends F1 00 *length*, and EOS accepts it. *[F: 1764; E: all]*
- Messages have no destination address. Every node sees every message.
- No answer means the message was accepted.
- EOS passes the token on. If ten attempts get no answer, it sends FA. *[F: 1332–1356]*
- Queues are 32 bytes each: receive F83B, send F7F4. *[F: 1C3A]*

*[F: receive 16E2, send 12C4; E: `boot`]*

## Commands with a value

The first byte is the command. For a 2-byte command, the second byte is the value. For a 4-byte command, the last two bytes are.

| Command | Bytes | Sets | Reply |
|---|---|---|---|
| 00 | 2 | kV code | 6000, then reset messages |
| 04, 05 | 2 | Gun tilt X, gun shift X | 84, 85 |
| 06, 07 | 2 | Gun tilt Y, gun shift Y | 86, 87 |
| 0800 | 4 | CL1. Absolute only: 0801 and 28xx do nothing | 88 |
| 0900, 0901 | 4 | Objective coarse, fine | 8900, 8901 |
| 0A, 0B | 4 | Stigmators | 8A, 8B |
| 0C | 2 | Dynamic focus amount | |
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

**Add 20 for a relative step**, except for CL1. 2D01 is one step up and 2DFF is one down. The commands for the objective, 29, and for the stigmators, 2A and 2B, are 4 bytes long, for example 2900 0001. The stigmators use the last two bytes as the number of steps. **2900 and 2901 use only the last byte**, as a number from -128 to 127, so 2900 0100 does nothing. 2910 and 2911 use both bytes. All others have the number of steps in the second byte, also the image shift, for example 2E01, although 0E and 0F are 4 bytes long *[F: 64D0, 64B0; E: tested]*. [Size of a step](2-operation.md#step-sizes). *[F: 3FE2–401C, table 93BE; E: `kv`, `ol`, `mag`, `relative`]*

| Command | Bytes | Meaning | Reply |
|---|---|---|---|
| 3D *how, angle* | 4 | Image shift at an angle, 0–359 degrees. 0 lowers the value of 0F, 90 raises the value of 0E. *How*: **20 moves in slow steps, 30 in fast steps,** one every 86 ms, until 3D00 or 4C00 stops it. 80 centres the shift and needs no angle, **but a running move then goes on from the centre.** Without 20 there is no step at all. *[F: 8CAC; E: tested]* | 8E, 8F for each step, 3DFF about 0.4 s after the stop |
| 3E00 / 3E01 | 2 | kV change with blanked ACC ramp / with objective ramp | 3E80 / 3E81 |

## Commands with a function

All have 2 bytes. *[F: table 93FE]*

| Command | Meaning | Reply |
|---|---|---|
| 4002 / 4004 | HT off / on, reported by the HT board. PMT voltage goes to zero / is restored | None |
| 4700 / 4701 | Unblank / blank | 4702 / 4704 |
| 4801 | Reset all lenses, blanked | 4804, then 4802, then 4702 |
| 4811 | Reset the objective, not blanked | 4814, then 4812 |
| 4900 / 4901 | Wobbler off / on | 4902 after 2 s / 4904 |
| 4A00 / 4A01 | Dynamic focus off / on | 4A02 / 4A04 |
| 4B00–4B05 | Scan mode. 06 and higher act like 04 | 4B80 + mode |
| 4C | Move the image. Low digit is direction (0, 2, 4 to E), bit 4 fast. **Bit 5 must be set, or the image does not move and the command only stops.** 4C80 centres but does not end a repeat. Only 4C00 stops it | 8E, 8F, 4CFF |
| 4D00 / 4D01 | Autofocus coil sweep stop / start | 4D02 / 4D04 |
| 4F00–4F17 | Signal | 4F80 + signal |
| 5000 / 5001 | Backscatter shadow off / on | 5002 / 5004 |
| 5100–5107 | Backscatter segments and gain | 5180 + value |
| 5700 / 5701 | Mains frequency. V1.23 only replies and changes nothing | 5702 / 5704 |
| 5801 | Stigmators back to the table value | 5804 |
| 5901 / 5902 | Automatic scan start / end | |
| 5A00 / 5A01 | External scan off / on. **4A00, 4A01 and every 4B also switch it off,** without sending 5A02 | 5A02 / 5A04 |
| 5C00 / 5C01 | Set / clear the invert bit | 5C02 / 5C04 |
| 5D00 / 5D01 | Outputs to EOS / to the V50 | 5D02 / 5D04 |
| 6F22 | Version | EF22 010203 990719 |
| 7720, 7722 | Blank and lock | 4704 |
| 7721 | Unlock | None |
| 77D0 / 77D1 | EMP mode. Writes 00 / 80 to lens board address 14 | 77D2 / 77D4 |
| 83–98 | Values from the V50. EOS stores them and does not write them, whoever owns the outputs. 89 and 90 also make it work out and write the magnification, raster, AFC alignment and stigmators, and send 1F00 | None |

One more has 4 bytes: 7204 with 0000 or 0001 chooses the variant of 5901. *[F: 5DD6, 40F2, 5C1C; E]*

## Calibration commands

| Command | Bytes | Sets | Reply |
|---|---|---|---|
| 1E00, 1E01 | 4 | H offset, V offset, per range | 1E80, 1E81 |
| 1E02, 1E03 | 4 | H gain, V gain, per range | 1E82, 1E83 |
| 1E04 | 2 | Objective zero from the present focus. [How the PC uses it](../EOS-V1.34/6-formulas-and-voltages.md#the-zero-point-comes-from-the-pc) | 1E84 and the focus, only if accepted. Then 1F00, 6800, 8A and 8B after 0.75 s |
| 1E08, 1E09 | 5 | H position, V position | None |
| 1E0A, 1E0B | 5 | H size, V size | None |
| 1F03, 1F04, 1F05 | 8, 4, 2 | Autofocus alignment table | 1F03 01, 1F04 01. 1F05 is answered with 1F03, or not at all if no entry is open |
| 1F06, 1F07, 1F08 | 8, 4, 2 | Stigmator table | 1F06 01, 1F07 01. 1F08 is answered with 1F06, or not at all if no entry is open |
| 1F09 | 4 | Working distance in mm | 8A, 8B, 8900, 90, 1F0901 |

For 1E00 to 1E03, byte 3 is the range (0–3) and byte 4 the value. For 1E08 to 1E0B, byte 3 holds the scan mode (high digit, 0–5) and range (low digit, 0–3), and bytes 4 and 5 the value. *[F: tables 943E, 9452; E: `cal`, `cal_lengths`]*

## Messages sent without a request

| Message | Meaning |
|---|---|
| 772F | Start-up finished |
| 1F00 | Working distance, 0.1 mm |
| 6800 | Raw value behind the working distance |
| 8A, 8B | Stigmators changed by the table |
| 8D | Magnification raised to the lowest allowed |
| 95 | Contrast changed because CL1 changed |
| 7202 | Signal 05 or 06 selected |

## Firmware faults

These are errors in the original program.

| Fault | Effect | Address |
|---|---|---|
| Leaving an option signal (4F10 or higher) for a signal below 10 sets the video gain to 0. The program reuses the variable that holds the gain. For 07 and 09–0B it also sets the second detector voltage to 0, just after setting it | Flat or dark image until the next contrast command | 4FB2–502A; E: `option_gain` |
| Signals 05, 06, 08, 0C–0F and 17 write brightness and gain from memory that was never set | Unpredictable image levels. The emulator got ADE for both. **Signals 08, 0C to 0F and 17 and above also select the video input by chance,** usually input 3 (backscatter COMPO), because that number is never set either. 05 and 06 keep the input. The next valid signal repairs everything | 4D54, 5064, 4CA0; E: `signal` |
| 47 with any second byte above 01, such as 4702 and 4704, returns an undefined word. So does 4700 while blanking is locked | Harmless, but confusing on a bus trace | 2B76; E: `blank` |
| A focus step down (2900 or 2910) that would end below zero sets the focus to its **highest** value, 4095, instead of the lowest, 1638. V1.34 does it right | Only with more than 1638 DAC steps down in one command, so not expected in normal use (I) | 6594; E: tested |
| The relative CL1 command (28xx) can never run. The program turns the command into 0 or 1 first, then compares it with 2800 | CL1 can only be set absolutely | 2FDE–2FF2; E: `relative` |
| **The objective lens stays off.** An ACC ramp that starts while the objective lens ramps (a kV change or 4801 within about 2 s of 4811, or of a kV change after 3E01) takes over the ramp timer. The objective DAC stays at the value it has at that moment, often 0, but EOS keeps the old focus number | No focus, and no message about it. Any focus command, or 4811 again, repairs it. The other order is harmless | 68CE, 69E4; E: `ramp_cut` |
| **EOS can hang for ever 2 s after 4900 (wobbler off), if an image shift is running then.** The timer routine waits for room in the send queue. The wait is inside an interrupt, so nothing can empty the queue any more. A running shift (3D20, 3D30, 4C2x, 4C3x) makes about 23 reports a second, but the bus carries only about 17, so the queue is full after about 1 s *[C, E]*. A silent bus does the same | EOS leaves the bus and the outputs freeze. **FIS then searches for EOS without end, so nothing from the PC reaches any board, HT OFF included.** Tested with six boards on one simulated bus, shift started 0.5 s after 4900: EOS lost in 12 of 32 tries (both versions together), HT OFF never worked after that, and a reset of EOS cured it in about 2 s. Lost in 0 of 96 without the wobbler, with a pause of 3 s, or with the shift ended in time | 899C; E: `wobbler_hang`, [`eos_bus_hang.py`](../EOS-V1.34/tools/eos_bus_hang.py) |
| **The same hang with the wobbler on, when a kV change or lens reset ends (2 s after it began).** The timer routine of the ramp switches the wobbler on again and also waits for room, inside an interrupt | With a running image shift EOS hung **every time, 64 of 64 tries,** on the simulated bus with six boards, and HT OFF from the PC never worked after that. With the wobbler off: 0 of 32. Without an image shift: 1 of 192, with 12 commands sent at once just then | as V1.34; E: [`eos_bus_hang.py`](../EOS-V1.34/tools/eos_bus_hang.py), `reset_wobbling`, `kv_wobbling` |
| **Reports get lost while the image is moving.** The other timer routines do not wait. If the queue is full, they drop the message | With six boards on one simulated bus and a running shift, 4702 (beam on again) was lost in 26 of 48 kV changes and lens resets, and the working distance 1F00 in 7 of 16 focus changes. EOS itself does everything right. A program that waits for 4702 must have a time limit | as V1.34; E: tested |
| **Moving the image during the autofocus coil sweep ends the sweep.** Image shift and sweep share timer B, and a new start replaces the old one | The coil stays at its last sweep value, for example 400 instead of 800, and 4D00 then sends no 4D02. A sweep started during a shift ends the shift in the same way | 09BE, 257A; E: tested |
| **The send queue can break, and EOS then repeats old messages without end.** A timer that sends a report while the main program is putting a reply in the queue, and that reply is not 4 bytes long, overwrites the length of that reply. From then on EOS reads its queue at the wrong place | EOS no longer answers, although it still carries out commands, and it sends wrong or meaningless messages at every turn. Whether it recovers is luck. It depends on where the reading position meets the queue: EOS either answered properly again within 1 to 2 s, or not within 60 s, and a new log-in can help or not. A reset of EOS always clears the queue. **Worst case: the reading position lands on a byte FF or FE.** With FF, EOS adds 2 to the length and gets 1. It sends `F1 00` and nothing more, and all boards lose the log-in. With FE it sends its whole queue as one message of 254 bytes, again and again. In both cases the reading position never moves on. So it stays that way until EOS is reset. HT OFF from the PC did not work in 12 of 12 simulated tries ([`eos_bus_hang.py`](../EOS-V1.34/tools/eos_bus_hang.py), `empty_queue`). **Then switch HT off with the [key](3-troubleshooting.md#ht-is-on-and-the-pc-does-not-answer).** Seen once in all random tests of both versions, with FF, during an image shift. **Both bytes can get there by themselves,** for example when one axis of the image shift rests at a value that ends in FE or FF, because every report then carries that byte. With the break forced by hand and a resting value of 07FE, EOS V1.23 got stuck at FE in 22 of 43 cases, and HT OFF failed in all of them *[E: [`eos_queue_break.py`](../EOS-V1.34/tools/eos_queue_break.py)]*. **HT OFF can fail in the other forms too.** In 189 breaks forced by hand, EOS recovered in 175. It went on with wrong messages in 11, and HT OFF from the PC failed for 25 s in 2 of them. In 3 it was stuck at FF, and HT OFF failed in all 3 *[E: [bus page](../../../Communication/inter-board-bus/5-troubleshooting.md)]*. So if HT OFF does nothing, use the key. **Dangerous time:** 15 µs for a 2-byte reply (such as 8D40) and 80 µs for the version reply at the focus report, 55 to 95 µs for all replies during a lens ramp. The report comes 0.75 s after a focus change. One such command sent at a random moment in the second after a focus change would break the queue about once in 10,000 to 70,000 times (calculated). Image shift steps can do it too: 4 in 32,000 random commands | 1C3A, called from 11C2 and the timers with interrupts on; E: `queue_race`, [`eos_queue.py`](../EOS-V1.34/tools/eos_queue.py) |
| If the reply has 4 bytes like the report, the queue survives, but one message is mixed or lost. During a lens ramp the queue breaks here too, because 4812 has 2 bytes | The PC shows an old working distance or shift value until the next report (I) | 1C3A |
| **EOS can go silent if node 20 keeps calling.** If a message starts late, and the turn time-out of EOS (18 ms) ends just before its fifth byte, EOS drops the message and waits for 52 ms of silence. A turn offered every 20 ms restarts that wait each time | The command is lost and EOS stays silent until the bus is quiet or a new log-in starts. The FIS gives up after 3 to 10 tries and logs in again, so in the machine this should be a short gap (I) | serial receive and send interrupts; E: with a bus model that never gives up |
| A timer interrupt between the address and the data of a write sends one byte to address FF | One value is wrong in the hardware, while EOS replies with the right one. The gap is about 0.05 ms, so it is rare, and only happens while the coil sweep, an image shift or a lens ramp runs. In 50,000 random commands during sweeps it happened 101 times, without a sweep never. Sending the value again repairs it | 41B4; E: `write_race` |
| **Dynamic focus switches itself off** if 4A01 comes within 2 s of 4900 (wobbler off). The timer that stops the wobbler also clears the outputs of the dynamic focus | EOS still reports it as on. On a tilted specimen the picture is then sharp in one strip only. 4A01 again repairs it | 899C; E: `focus_aids` |
| **The coil sweep forgets the autofocus value.** After 4D00 the coil goes to its middle, 800, and not back to the value set with 10 | The picture is slightly out of focus if the coil was not in the middle. Sending 10 with the stored value repairs it | 257A; E: `focus_aids` |
| 5901 sent twice stores the automatic scan mode as the normal one | 5902 then returns to the automatic scan mode, and not to the mode from before. Select the mode again | 5C1C; E: `focus_aids` |
| 4004 (HT on) always restores the contrast of signal 00, even when signal 01 (REF) is selected | With REF, the detector voltage is wrong after HT off and on, until the next contrast command | 4BC4; E: tested |
| After 4002 (HT off), a contrast, signal or CL1 command raises the PMT control voltage again | None as long as the HT board holds *PMT_ON off. EOS alone does not keep the PMT off | 38BA, 4CA0; E: tested |
| **A command can be carried out twice.** If another board refuses a message (F9) that EOS already accepted, the sender repeats it, and EOS takes the copy as new | Harmless for a value. A step command (29, 2A, 2B, 2D, 35, 36) moves two steps | 19C4; E: tested |
| A copy that follows with no F9 and no turn in between is skipped, but EOS still reads its bytes. FA in it looks like the start of a log-in | EOS is silent until the next log-in, which the bus starts by itself. Not seen with normal bus traffic, in 3,000 random command series | 1A08, 1786; E: tested |
| A coil alignment value sent with 11 or 12 without opening its table entry is lost | The next focus, magnification, scan mode or kV command puts the table value back | 23C6; E: tested |
| 3D with an angle above 720 is not refused. 360 to 720 works as angle - 360 | The image shift jumps to leftover numbers, again at every step while it repeats. The same happens if 3D20 or 3D30 comes without an angle and the old bytes form a large number. The PC sends 0 to 359 (I) | 8CAC, 8DD6, 931A; E: tested |
| A kV code above 36 is not refused | EOS reads past its tables. The ACC reference gets a wrong value, for example 1000 for code 37 and 1 for 7F. The PC never sends such a code | 1DA0 |
| 4900 followed by 4901 within 2 s | The wobbler stops anyway, 1.5 to 2 s later | 87C0, 899C |
| 4701 before or during a kV change or lens reset | The beam stays blanked and 4702 never comes. A program that waits for 4702 waits for ever. 4700 during the ramp unblanks at once, with the lenses still moving | 2B76, 2BF0 |
| 5A with a value other than 00 or 01, and 4A, 5D and 47 with 02 or higher, send a word of leftover memory. 5A also writes leftovers to CH address 84 | A false message on the bus, such as 0302 or 01FF, and a wrong scan until the next scan command. The PC never sends these | 4532, 3E4C, 2B18; E: `odd_values` |
| CL1 values above 0FFF are used with their low 12 bits or as 0FFF, but the reply repeats the wrong number | 08008000 gives 0 and 0800FFFF gives 4095 | 2FCC |
| **A length byte FF or FE from any board stops the whole bus.** With FF the sender adds 2 and gets 1, so it sends only `F1 00`, and does that again after every log-in. With FE it sends 254 bytes without end | No board gets commands any more, until the sender is reset. A length 0 is harmless: 4 of 4 passed. FE was tested in the queue of EOS itself, and [by the bus tests](../../../Communication/inter-board-bus/5-troubleshooting.md) in all boards | 1534; E: length byte put into the send queue of the HT board by hand, all boards on one wire |
| No limit on waiting for the send queue | EOS stops if the bus stops while it has many replies to send | 66AA, 670C; E: `nobus` |
| Objective zero outside the accepted range gives no reply | The PC side cannot tell why calibration failed | 6AF8; E: `cal` |

## Timers

| Timer | Tick | Used for |
|---|---|---|
| TMR0 | 201.8 µs | Lens ramp 128 ticks (25.8 ms), image shift 426 (86 ms), coil sweep 71 (14.3 ms) |
| TMR1 | 25.1 ms | Working distance 30 ticks (0.75 s), unblank 120 (3.01 s) |
| FRT | 100 ms | Wobbler stop |

*[F: 0818, 0B2C, 0E38; E: `kv`, `wobbler`]*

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
| F85E, F85F | Next node, own node |
| F861 | State of the bus |
| F872 | kV code |
| F873, F874 | Video latch, signal |
| F8A6, F876, F906, F8D6 | H size, H position, V size, V position |
| F936 | Stigmator table |
| FA16 | Autofocus alignment table |
| FA28–FA37 | H offset, H gain, V offset, V gain |
| FA3E | Working distance, 0.1 mm |

## Tables

All constant data after the program. They are the same as in V1.34, which has them 0C3E higher.

| Address | Entries | Content |
|---|---|---|
| 93BE | 32 words | Routine for commands 00 to 1F, also 20 to 3F |
| 93FE | 32 words | Routine for commands 40 to 5F |
| 943E | 10 words | Routine for 1F00 to 1F09 |
| 9452 | 12 words | Routine for 1E00 to 1E0B |
| 946A | 19 words | Contrast for each point of the CL1 curve |
| 9490 | 19 words | CL1 values of that curve, falling from 4095 to 0 |
| 94B6, 94CA | 20 bytes each | How strongly the user's own contrast change is kept, in percent. For the PMT, and for the second detector |
| 94DE | 32 bytes | Magnification steps, 18 to 170 |
| 94FE | 55 words | ACC DAC for each kV code |
| 956C | 55 words | 1000 × √(kV / 30) for each kV code |
| 95DA, 95F4 | 13 words, 13 long words | Slope and offset of the 13 lines for the lens strength |
| 9628 | 91 words | Sine, 10000 × cos of 0 to 90 degrees in steps of 1 |
| 96DE | 512 words | Lens strength for each 0.1 mm of working distance, falling from 23175 to 4522 |

The start values of the RAM are at 0100 to 014B. They are listed with the [variables](5-routines-and-variables.md#variables).

## Unused routines

2726, 27F8, 2ADC, 5E0E, 43AE, 12A6, 0854, 0A44, 0B68, 0CD0 and 0F16 are never called. The code from 7F46 to 80B4 is data in the listing. It is a jump table and the short routines behind it, used by 7F14.

The full list of routines and variables: [5-routines-and-variables.md](5-routines-and-variables.md).

## Repeating the tests

Run from the `Output` folder:

```bash
gcc -O2 -shared -fPIC -o /tmp/eos_board.so Boards/CD-electron-optics/EOS-V1.23/tools/eos_board.c -lm
```

```bash
python3 Boards/CD-electron-optics/EOS-V1.23/tools/eos_sim.py Firmware/terminus/CD/EOS-CD-U17-V1.23-PS00011.bin /tmp/eos_board.so
```

Add a scenario name to run one, or `cmd "40 04"` to send any command.
