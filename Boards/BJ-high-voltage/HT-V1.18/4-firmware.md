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

## Routines

| Address | Purpose |
|---|---|
| 01EA | Reset, RAM setup |
| 19E0, 19EC | Main program, main loop |
| 1A36, 1ADA | Port and timer setup, safe start state |
| 1BAC | kV change |
| 1D08 | Range, transformer and collector relays |
| 1DA2 | HT on and off |
| 1E90, 1F7A, 20E6 | Load a bias table entry, store the bias, interpolate |
| 2A76, 2AB0 | Set bias coarse, fine |
| 2AEA | BEI or SEI |
| 2B2A, 2DE8 | Filament ramp, one ramp step |
| 2C6A, 31E6 | Filament monitor, open filament detection |
| 2CC0 | Write a DAC latch |
| 2CFC | Load current average |
| 2E5E | HT READY check |
| 2E98 | Handle a received message |
| 31A8 | Send version |
| 3332, 32C0 | Filament test start, end |
| 336C | 5 ms tick: ADC, load current, monitor, DET-ON |
| 0E48, 1322, 0F04 | RS485 setup, receive, transmit |
| 0E02, 1822, 196A | Send one, two, four words |
| 0276–070B | Arithmetic library |

## Variables

| RAM | Meaning |
|---|---|
| F780, F7B5 | Bias tables tungsten: coarse, fine. 53 bytes each |
| F7FA, F82F | Bias tables LaB6: coarse, fine |
| F7EA | 16 load current samples |
| F868, F869 | Load current average, last value sent |
| F8F6 | HT on |
| F8F7, F8F8 | Bias coarse, fine |
| F8FA, F8FB, F8FC | 0.5 s count for the kV change, 5 ms counts |
| F8FD | kV code |
| F8FE, F8FF | Filament setting, setting saved during a test |
| F900, F901, F902 | Ramp direction (1 up, FF down), present DAC value, target |
| F903 | DET-ON is set |
| F904 | LV mode |
| F905 | Filament current present |
| F906, F907, F90B | kV change, ramp, ramp timer busy |
| F908 | 1 = LaB6 |
| F909, F90A | Monitor count, filament test state |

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

**Filament DAC left at 255.** Each ramp step is started by a timer and runs up to 10 ms later. HT off sets the DAC and F901 to 0 (1E38, 1E3E), but does not cancel the step or clear the direction F900. The step at 2DE8 then runs once more. With F900 = FF it calculates 0 − 1 = FF and writes that to the DAC (2E04, 2E20), where it stays until the next HT ON, HT OFF message or reset. With F900 = 1 the result is 1, which is harmless. A fix would be to check F8F6 at the start of 2DE8, or to clear F900 in 1DA2.

**LaB6 interpolation.** Routine 20E6 has one half for each filament type. In the LaB6 half, the slope towards the previous stored point is taken as `F7FA[code] − F780[previous]` (28EC) and `F82F[code] − F7B5[previous]` (2920). F780 and F7B5 are the tungsten tables. They should be F7FA and F82F, as in the start value at 296C and 29DE.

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
