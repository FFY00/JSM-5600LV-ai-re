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

**Add 20 for a relative step.** 2D01 is one step up and 2DFF is one down. For the objective, 2910 and 2911 give a single step. For CL1, 28 steps by 1, 8 or 10, larger at higher values. *[F: 41AE–41E8, table 9FFC; E: `kv`, `ol`, `mag`, `cl1`]*

| Command | Bytes | Meaning | Reply |
|---|---|---|---|
| 3D | 4 | Image shift at an angle, 0–359 degrees | 8E, 8F for each step, 3DFF when it stops |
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
| 4C | Move the image. Low digit is direction (0, 2, 4 to E), bit 4 fast, bit 5 repeat. 4C80 centres but does not end a repeat. Only 4C00 stops it | 8E, 8F, 4CFF |
| 4D00 / 4D01 | Autofocus coil sweep stop / start | 4D02 / 4D04 |
| 4F00–4F17 | Signal | 4F80 + signal |
| 5000 / 5001 | Backscatter shadow off / on | 5002 / 5004 |
| 5100–5107 | Backscatter segments and gain | 5180 + value |
| 5700 / 5701 | **Mains 50 / 60 Hz, used from the next scan command** | 5702 / 5704 |
| 5801 | Stigmators back to the table value | 5804 |
| 5901 / 5902 | Automatic scan start / end | None / 4B80 + mode |
| 5A00 / 5A01 | External scan off / on | 5A02 / 5A04 |
| 5C00 / 5C01 | Set / clear the invert bit | 5C02 / 5C04 |
| 5D00 / 5D01 | Outputs to EOS / to the V50 | 5D02 / 5D04 |
| 6F22 | Version | EF22 010304 011026 |
| **7900 / 7901** | **P4.0 low / high, chamber scope** | 7902 / 7904 |
| 7720, 7722 | Blank and lock | 4704 |
| 7721 | Unlock | None |
| 77D0 / 77D1 | EMP mode off / on, from the next scan command. Also lens board address 14 = 00 / 80 | 77D2 / 77D4 |
| 83–98 | Values from the V50, stored only while it owns the outputs | None |

One more has 4 bytes: 7204 with 0000 or 0001 chooses the variant of 5901. *[F: 63F4, 42CE, 6228; E]*

## Calibration commands

| Command | Bytes | Sets | Reply |
|---|---|---|---|
| 1E00, 1E01 | 4 | H offset, V offset, per range | 1E80, 1E81 |
| 1E02, 1E03 | 4 | H gain, V gain, per range | 1E82, 1E83 |
| 1E04 | 2 | Objective zero from the present focus | 1E84, only if accepted |
| 1E08, 1E09 | 5 | H position, V position | **1E88, 1E89** |
| 1E0A, 1E0B | 5 | H size, V size | **1E8A, 1E8B** |
| 1F03, 1F04, 1F05 | 8, 4, 2 | Autofocus alignment table | 1F03–1F05 |
| 1F06, 1F07, 1F08 | 8, 4, 2 | Stigmator table | 1F06–1F08 |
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
| Signals 05, 06, 08, 0D–0F write brightness and gain from memory that was never set | Unpredictable image levels. The emulator got 71C for both. The PC can send 05 and 06 (X-ray) and 08 (EMF without a signal switch), but never 0D to 0F | 4F9C, 5390; E: `signal` |
| Scan modes 06, 07 and 0A are accepted, but the program has no values for them and writes leftovers to the scan and video latches | Wrong scan and filter until the next good mode. The emulator got B4 and 10. PC software 5.26 does not send these on a JSM-5600, unless `seminfo.ini` was changed ([why](../../../Communication/pc-to-hardware/2-commands.md#scan-modes-and-signals)) | 748A–74DE; E: `undefined` |
| 5901 does not set the EMP bit of CH address 80, unlike scan mode 2 or 3 | On a CH board that has the EMP line, the level of the horizontal ramp may be off during automatic scan. Its speed is not affected (I) | 624E; E: `scan` |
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

| Address | Content |
|---|---|
| 9FFC, A03C, A07C, A090 | Command routines |
| A0A8, A0CE, A0F4, A108 | Contrast against CL1 |
| A11C | Magnification steps |
| A13C | ACC reference per kV code, 55 values |
| A1AA | 1000 × √(kV/30), 55 values |
| A266 | Sine |
| A31C | Working distance against lens strength |

## Unused routines

2730, 2816, 2AFA, 642C, 458A, 12C0, 086E, 0A5E, 0B82, 0CEA and 0F30 are never called. The code from 8ABE to 8C3A is data in the listing. It is a jump table and the short routines behind it, used by 8A8C.

## Repeating the tests

Run from the `Output` folder:

```bash
gcc -O2 -shared -fPIC -o /tmp/eos_board.so Boards/CD-electron-optics/EOS-V1.34/tools/eos_board.c -lm
```

```bash
python3 Boards/CD-electron-optics/EOS-V1.34/tools/eos_sim.py Firmware/FFY00/CD/EOS-CD-U17-V1.34-PS00011.bin /tmp/eos_board.so
```

Add a scenario name to run one, or `cmd "40 04"` to send any command.
