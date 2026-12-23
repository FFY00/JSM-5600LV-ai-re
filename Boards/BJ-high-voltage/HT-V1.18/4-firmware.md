# Firmware reference

For anyone continuing the reverse engineering. Addresses are ROM addresses in `Output/Firmware/terminus/BJ/HT-BJ-U21-V1.18-PS00010.bin`. Listings are in [listings/](listings/).

> **⚠** Do not try messages on a live machine. 4001 switches on up to 30 kV, and a wrong bias or filament value can destroy the filament.

## Processor

| Item | Value |
|---|---|
| MCU | Hitachi H8/338, H8/300 core |
| Clock | 19.6608 MHz oscillator, 9.8304 MHz internal |
| ROM used | 0000–34A3. Code ends at 346D |
| RAM start values | ROM 0100–01E9 copied to F780–F869 |
| Interrupts | 5 ms tick 336C through 0BD2, timer 0 (25.1 ms) 086A, timer 1 (10.1 ms) 0A0E, serial 1322 and 0F04 |
| Watchdog | None |

## Timers

| Timer | Interrupt | Period | Used for | Started, stopped |
|---|---|---|---|---|
| Timer 0 | 086A | 25.1 ms, 20 of them = 0.50 s | 2DC0, four half seconds of a kV change | By 6000. Stops by itself |
| Timer 1 | 0A0E | 10.1 ms × 1, 2, 12 or 50 | 2DE8, one filament step | By 2B2A, one step at a time. **HT OFF does not stop it** |
| Free-running timer | 0BD2 | 5.0 ms | 336C, measuring and supervision | HT ON, HT OFF |

*[F: 1A7A–1ABE, 1BD4, 1DF4, 1E52, 2BCC]* All three use the same small driver: count, target, repeats (255 = endless) and the routine to call. So with HT off nothing is measured or supervised.

## Routines

Complete: all 67 routines. The V1.21 addresses are in [the same table there](../HT-V1.21/4-firmware.md#routines).

| Address | Purpose |
|---|---|
| 01EA | Reset |
| 01FE, 025E, 026A | Clear RAM F86A–F90B, copy start values 0100–01E9 to F780–F869. 025E copies, 026A clears |
| 0276, 02CE, 0304 | Whole numbers: multiply, divide with sign, divide |
| 0344, 0444, 055E | Floating point: multiply, divide, add |
| 052C, 053A | Floating point: take numbers apart |
| 0646, 06A2, 06BE, 070C | Floating point: to whole number, from whole number (two entries), compare |
| 0728 | Does nothing. Place for early hardware setup |
| 072E, 08D4, 0A78 | Set up timer 0, timer 1, free-running timer |
| 076A, 0910, 0ACE | Start or stop each timer, only if it is free |
| 07F0, 0996, 0B56 | The same without that check. **Never called** |
| 086A, 0A0E, 0BD2 | Timer interrupts |
| 0C3C | Free places in the send queue |
| 0C8C, 0CC0 | Is a message waiting, fetch it |
| 0E02, 1822, 196A | Send one, two, four words |
| 0E48 | RS485 setup with the address, 24 |
| 0EE6 | Reads one variable and returns. **Never called** |
| 0F04 | RS485 transmit interrupt |
| 1322 | RS485 receive and error interrupt. This and 0F04 also contain the bus master part for address 20, which never runs with address 24 |
| 187A | Put a message in the send queue. See [lost reports](../HT-V1.21/4-firmware.md#reports-that-can-be-lost) |
| 19E0 | Main program and endless loop: message, kV change, filament ramp, HT READY |
| 1A10, 1A36, 1ADA | Setup: calls the next two, ports and timers, safe start state |
| 1BAC | kV change |
| 1D08 | Range and transformer relays. Collector relay too |
| 1DA2 | HT on and off |
| 1E90, 1F7A, 20E6 | Bias table: load one entry, store the present bias, fill in between |
| 2A76, 2AB0 | Set bias coarse, fine, and report it |
| 2AEA | BEI or SEI |
| 2B2A, 2DE8 | Filament ramp, one ramp step |
| 2C6A | Filament current present or absent |
| 2CC0 | Write an output latch. See [collision](../HT-V1.21/4-firmware.md#collision-in-the-output-routine) |
| 2CFC, 2D86 | Load current average of 16, clear it |
| 2DC0 | Half-second counter of the kV change |
| 2E5E | HT READY check |
| 2E98 | Handle a received message |
| 31A8 | Send version |
| 31E6 | Broken filament detection, and the waiting part of the filament test |
| 3332, 32C0 | Filament test start, end |
| 336C | 5 ms tick |

## Variables

Complete.

| RAM | Meaning |
|---|---|
| F780, F7B5 | Bias tables tungsten: coarse, fine. 53 bytes each |
| F7EA–F7F9 | Last 16 load current readings |
| F7FA, F82F | Bias tables LaB6: coarse, fine |
| F865 | Step of the kV change: 0 waiting, 1 voltage set, 2 filament corrected |
| F867 | kV change timer started |
| F868, F869 | Load current average, last value compared |
| F86A–F870, F872–F878, F87A–F880 | Drivers of timer 0, timer 1, free-running timer: target, count, repeats, routine |
| F882–F8A1 | Send queue, 32 bytes |
| F8A2 | RS485: 1 = waiting with the transmitter off |
| F8A3, F8A6 | Send queue: read, write position |
| F8A4, F8A5 | Bytes left, position in the frame being sent. Also used during log-in |
| F8A7 | RS485: byte count, or log-in state |
| F8A8–F8C7 | List of the boards on the bus |
| F8C8, F8F4 | Length of the frame being received (FF = none), bytes still to come |
| F8C9–F8E8 | Receive queue, 32 bytes |
| F8E9, F8F0, F8F1 | Receive queue: write position, read position, end of the last good frame |
| F8EC | Next board on the bus |
| F8EA | Board polled last, only as bus master. Nothing uses it |
| F8EB | Checksum |
| F8ED | Own address, 24 |
| F8EE, F8EF | RS485 wait counter, state |
| F8F2 | Attempts |
| F8F3, F8F5 | Free places for reception, "no room" flag |
| F8F6 | HT on |
| F8F7, F8F8 | Bias coarse, fine |
| F8F9 | Set to 0 at reset, never used |
| F8FA | Half seconds since 6000 |
| F8FB, F8FC | 5 ms counts: measuring (0 to 3F), supervision (every 50) |
| F8FD | kV code |
| F8FE, F8FF | Filament setting, setting saved during a test |
| F900, F901, F902 | Ramp direction (1 up, FF down, 0 none), present output, target |
| F903, F904, F905 | DET-ON set, LV mode, filament current present |
| F906, F907, F90B | kV change, ramp, ramp timer busy |
| F908 | 1 = LaB6 |
| F909 | Quarter seconds without filament current. During a test also negative, with current |
| F90A | Filament test: 0 none, 1 heating and checking, 2 returning |

## kV codes

Code 0 to 26 = 30 to 4 kV in steps of 1: kV = 30 − code. Code 27 to 52 = 3.0 to 0.5 kV in steps of 0.1: kV = (57 − code) / 10. The DAC value is 255 × kV / 30, or 255 × kV / 3 in the low range, rounded. *[F: 1BF2–1C54]* The table in the PC program (`_SEM32.DLL`) is the same. *[D]*

## RS485

9600 baud, 8N1. HT is address **24**. *[F: 19E8]* Data frame: `F1`, length, data, checksum. Length to checksum add up to 0. Frames carry no destination, so every board hears every frame.

HT may send when it receives its own address byte. It sends one frame, waits about 13 ms, then passes the turn on by sending the address of the next board. A receiver that finds a bad checksum, or has no room, sends `F9` and the frame is repeated at HT's next turn. If several boards refuse at once, their answers collide and [the frame is lost](../../../Communication/inter-board-bus/2-protocol.md#refusals). *[F: 12CC, 15C0, 171E–173E; E]* After its turn, HT needs about 3 ms before it listens again.

Log-in, as used in the emulator: `FA FB 24 FD 20 24 FE`, with HT answering its own address. *[E]*

### Received

| Message | Meaning |
|---|---|
| 00xx | Set kV code. Applied by 6000 |
| 01xx | Filament setting. Ignored during a filament test |
| 02xx, 03xx | Bias coarse, fine |
| 2200, 2201, 2300, 2301 | Bias coarse down, up. Fine down, up |
| 4000, 4001 | HT off, on |
| 4402, 4404 | From EVAC: now HV, LV |
| 4F80 | SEI, or BEI in LV mode |
| 4F81 to 4FFF | BEI. Values below 80 are ignored |
| 6000 | Start the kV change |
| 6180 | Filament test |
| 6F24 | Ask for the version |
| 7702, 7704 | Tungsten, LaB6 |
| 1F01, 1F0A | Load one bias table entry, tungsten or LaB6 (4 words) |
| 1F02, 1F0B | Store the present bias, tungsten or LaB6 |
| 1F82, 1F8B | Take the bias from the table, tungsten or LaB6 |

*[F: 2E98–318C]*

### Sent

| Message | Meaning |
|---|---|
| 4002, 4004 | HT off, on |
| 4101, 61FF | Filament good (test only), filament open |
| 6100, 6101 | Filament current absent, present |
| 62xx | Load current |
| 80xx, 82xx, 83xx | kV code, bias coarse, bias fine now active |
| 81xx | Filament setting reached |
| 77C0 00xx, 01xx, 02xx | LaB6 heating progress, LaB6 reached, new setting accepted |
| 1F01, 1F0A | Table entry stored, with sums. FFxx in the second word = refused |
| EF24 0101 0899 1026 | Version: 1.1.8, 1999-10-26. The split is *[I]* |

## Default bias tables

Hex, coarse/fine. Values between are filled in the same way. *[F: 0100–01E9]*

| kV | Tungsten | LaB6 |
|---|---|---|
| 30 | 9A/9A | CB/A8 |
| 25 | 83/83 | 9F/80 |
| 20 | 6C/6C | 90/76 |
| 15 | 55/55 | 80/30 |
| 10 | 3C/3C | 55/82 |
| 5 | 25/25 | 30/68 |
| 3 | 18/18 | 1C/3F |
| 2.5 | 15/15 | 18/80 |
| 2 | 00/BF | 00/96 |
| 1.5 | 00/8C | 00/86 |
| 1 | 00/59 | 00/5E |
| 0.5 | 00/30 | 00/2F |

## The two faults in detail

**Filament DAC left at 255.** Each ramp step is started by a timer and runs up to 10 ms later. HT off sets the DAC and F901 to 0 (1E38, 1E3E), but does not cancel the step or clear the direction F900. The step at 2DE8 then runs once more. With F900 = FF it calculates 0 − 1 = FF and writes that to the DAC (2E04, 2E20), where it stays until the next HT ON, HT OFF message or reset. With F900 = 1 the result is 1, which is harmless. A correction, tested in the emulator only, is [described for both versions](../HT-V1.21/4-firmware.md#a-correction-for-the-filament-fault-on-paper).

**LaB6 interpolation.** Routine 20E6 has one half for each filament type. In the LaB6 half, the slope towards the previous stored point is taken as `F7FA[code] − F780[previous]` (28EC) and `F82F[code] − F7B5[previous]` (2920). F780 and F7B5 are the tungsten tables. They should be F7FA and F82F, as in the start value at 296C and 29DE.

**More faults, found later in both versions:** a second kV command ignored for half a second, a filament test that never ends, a rare collision that sets a wrong voltage, and reports that can be lost or mixed. **The mixing is worse here than in V1.21:** the board can then fill the bus with old messages until it is reset. **HT OFF still worked in every case.** In about 1 of 250 it [leaves the detector supply switched on](../HT-V1.21/4-firmware.md#can-ht-off-get-lost). [All cases, tested for both versions](../HT-V1.21/4-firmware.md#can-the-send-queue-get-stuck-for-good). They are explained with [V1.21](../HT-V1.21/4-firmware.md#other-faults-in-detail). The same tests gave the same results here: [listings/unusual-orders.txt](listings/unusual-orders.txt).

## V1.21 compared with this version

From a comparison of the two programs and a run of the same scenarios on V1.21 (addresses are V1.21). The full study is in [V1.21](../HT-V1.21/README.md).

| Change | Address |
|---|---|
| **Both faults above are still present** | LaB6: 28AE, 28E2 |
| The low collector voltage no longer follows the kV. It has its own message, 69xx: 6901 on (answer 6904), other values off (answer 6902). It acts only with SEI selected and not in LV mode | 2AAC, 2B0C |
| The filament test accepts 6180, 6190, 61A0 and 61B0, with different answers. The PC functions are `sem_StartAGC` (80), `sem_StartAFS` (A0) and `sem_StartAGA` (B0) *[D]* | 3040, 33A2 |
| Bias storing needs fine ≥ 12, not 16 | 1FB2 |
| 81xx is also sent when a new filament setting arrives | 2F44 |
| Changed conditions for sending the load current | 34BA |
| Small changes in the RS485 code | 15D4, 172C, 1756, 180E |

Variables from F86A up are 2 bytes higher. The bias and percentage tables are identical.

## Emulator

Run in [tools/](tools/). It needs `gcc` and Python 3.

```bash
python3 -B ht_sim.py
```

One scenario:

```bash
python3 -B ht_sim.py off_in_ramp
```

`--rom FILE` runs another HT version. The load current and the setting where the filament starts to conduct are invented (`ht_board.c`).

The listing was made with [the shared tools](../../../Tools/README.md). `listings/names.txt` holds the routine names for `h8pseudo.py`.
