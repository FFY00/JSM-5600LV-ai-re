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

**Add 20 for a relative step**, except for CL1. 2D01 is one step up and 2DFF is one down. For the objective, 2910 and 2911 give a single step. *[F: 3FE2–401C, table 93BE; E: `kv`, `ol`, `mag`, `relative`]*

| Command | Bytes | Meaning | Reply |
|---|---|---|---|
| 3D | 4 | Image shift at an angle, 0–359 degrees | 8E, 8F for each step, 3DFF when it stops |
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
| 4C | Move the image. Low digit is direction (0, 2, 4 to E), bit 4 fast, bit 5 repeat. 4C80 centres but does not end a repeat. Only 4C00 stops it | 8E, 8F, 4CFF |
| 4D00 / 4D01 | Autofocus coil sweep stop / start | 4D02 / 4D04 |
| 4F00–4F17 | Signal | 4F80 + signal |
| 5000 / 5001 | Backscatter shadow off / on | 5002 / 5004 |
| 5100–5107 | Backscatter segments and gain | 5180 + value |
| 5700 / 5701 | Mains frequency. V1.23 only replies and changes nothing | 5702 / 5704 |
| 5801 | Stigmators back to the table value | 5804 |
| 5901 / 5902 | Automatic scan start / end | |
| 5A00 / 5A01 | External scan off / on | 5A02 / 5A04 |
| 5C00 / 5C01 | Set / clear the invert bit | 5C02 / 5C04 |
| 5D00 / 5D01 | Outputs to EOS / to the V50 | 5D02 / 5D04 |
| 6F22 | Version | EF22 010203 990719 |
| 7720, 7722 | Blank and lock | 4704 |
| 7721 | Unlock | None |
| 77D0 / 77D1 | EMP mode. Writes 00 / 80 to lens board address 14 | 77D2 / 77D4 |
| 83–98 | Values from the V50, stored only while it owns the outputs | None |

One more has 4 bytes: 7204 with 0000 or 0001 chooses the variant of 5901. *[F: 5DD6, 40F2, 5C1C; E]*

## Calibration commands

| Command | Bytes | Sets | Reply |
|---|---|---|---|
| 1E00, 1E01 | 4 | H offset, V offset, per range | 1E80, 1E81 |
| 1E02, 1E03 | 4 | H gain, V gain, per range | 1E82, 1E83 |
| 1E04 | 2 | Objective zero from the present focus | 1E84, only if accepted |
| 1E08, 1E09 | 5 | H position, V position | None |
| 1E0A, 1E0B | 5 | H size, V size | None |
| 1F03–1F05 | | Autofocus alignment table | 1F03–1F05 |
| 1F06–1F08 | | Stigmator table | 1F06–1F08 |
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
| Signals 05, 06, 08, 0C–0F and 17 write brightness and gain from memory that was never set | Unpredictable image levels. The emulator got ADE for both | 4D54, 5064; E: `signal` |
| 4702 and 4704, sent as commands, return an undefined word. So does 4700 while blanking is locked | Harmless, but confusing on a bus trace | 2B76; E: `blank` |
| The relative CL1 command (28xx) can never run. The program turns the command into 0 or 1 first, then compares it with 2800 | CL1 can only be set absolutely | 2FDE–2FF2; E: `relative` |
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

| Address | Content |
|---|---|
| 93BE, 93FE, 943E, 9452 | Command routines |
| 946A, 9490, 94B6, 94CA | Contrast against CL1 |
| 94DE | Magnification steps |
| 94FE | ACC reference per kV code, 55 values |
| 956C | 1000 × √(kV/30), 55 values |
| 9628 | Sine |
| 96DE | Working distance against lens strength |

## Unused routines

2726, 27F8, 2ADC, 5E0E, 43AE, 12A6, 0854, 0A44, 0B68, 0CD0 and 0F16 are never called. The code from 7F46 to 80B4 is data in the listing. It is a jump table and the short routines behind it, used by 7F14.

## Repeating the tests

Run from the `Output` folder:

```bash
gcc -O2 -shared -fPIC -o /tmp/eos_board.so Boards/CD-electron-optics/EOS-V1.23/tools/eos_board.c -lm
```

```bash
python3 Boards/CD-electron-optics/EOS-V1.23/tools/eos_sim.py Firmware/terminus/CD/EOS-CD-U17-V1.23-PS00011.bin /tmp/eos_board.so
```

Add a scenario name to run one, or `cmd "40 04"` to send any command.
