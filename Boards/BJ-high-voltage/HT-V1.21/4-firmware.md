# Firmware reference

For anyone continuing the reverse engineering. Addresses are ROM addresses in [`HT-BJ-U21-V1.21-PS00010.bin`](../../../Firmware/FFY00/BJ/HT-BJ-U21-V1.21-PS00010.bin).

> **⚠** Do not try messages on a live machine. 4001 switches on up to 30 kV, and a wrong bias or filament value can destroy the filament.

## Differences from V1.18

| Change | V1.21 | V1.18 | What it means on the machine |
|---|---|---|---|
| **Collector voltage** | 2AAC, 2B0C | 1D08 | V1.18 selects the low voltage at 8 kV and below with HT on. V1.21 changes it only on 69xx. **Older PC software may leave it wrong at low kV** *[I]* |
| **Filament test codes** | 3040–3070, 33A2–33C6 | 6180 only | The PC can tell three automatic functions apart |
| Load current messages | 34BA–3512 | sent at once | If the send queue is nearly full, the value is kept and sent later. Fewer lost readings |
| Bias store limit | 1FB2: fine ≥ 12 | fine ≥ 16 | Slightly lower bias can be stored at 2.0, 1.5 and 1.0 kV |
| Filament setting reply | 2F44 | after the ramp only | 81xx is now also sent at once, so **81xx no longer proves that the setting was reached** |
| Filament timer flag | 2BFE: set before the timer starts | set after | Closes a small gap in which a step could be lost or doubled *[I]* |
| RS485 | 15D4, 172C, 1756, 180E | | Restart of transmission and error handling. Probably more robust *[I]* |
| **Filament fault** | present | present | [Same behaviour](3-troubleshooting.md#filament-stays-at-maximum-after-ht-off) |
| **LaB6 interpolation fault** | present | present | Same behaviour |

The built-in bias tables and the filament percentages are identical. Variables from F86A up moved by 2 bytes.

## Processor

Hitachi H8/338, H8/300 core, 19.6608 MHz oscillator, 9.8304 MHz internal. ROM is used from 0000 to 3596. No watchdog.

## Routines

| Address | Purpose |
|---|---|
| 01EC | Reset, copies start values 0100–01E9 to RAM |
| 19E4, 19F0 | Main program, main loop |
| 1A3A, 1ADE | Port and timer setup, safe start state |
| 1BBE, 2E02 | kV change, its half-second steps |
| 1D1A | Range and transformer relays |
| 1D7A | HT on and off |
| 1E52, 1F3C, 20A8 | Load a bias table entry, store the bias, interpolate |
| 2A38, 2A72 | Set bias coarse, fine |
| 2AAC, 2B0C | BEI or SEI, collector voltage |
| 2B6C, 2E2A | Filament ramp, one ramp step |
| 2CAC, 326E | Filament monitor, open filament detection |
| 33DA, 3348 | Filament test start, end |
| 2D02 | Write an output latch |
| 2D3E, 2DC8 | Load current average, clear it |
| 2EA0 | HT READY check |
| 2EDA | Handle a received message |
| 3230 | Send version |
| 3414 | 5 ms tick: ADC, load current, monitor, DET-ON |
| 086C, 0A10, 0BD4 | Timer interrupts |
| 0E4A, 1324, 0F06 | RS485 setup, receive, transmit |
| 0E04, 1826, 196E | Send one, two, four words |
| 0278–070D | Arithmetic library |

## Variables

| RAM | Meaning |
|---|---|
| F780, F7B5 | Bias tables tungsten: coarse, fine. 53 bytes each |
| F7FA, F82F | Bias tables LaB6: coarse, fine |
| F868, F869 | Load current average, last value |
| F86A, F86B | Load current waiting to be sent, flag. New in V1.21 |
| F8F8 | HT on |
| F8F9, F8FA | Bias coarse, fine |
| F8FF | kV code |
| F900, F901 | Filament setting, setting saved during a test |
| F902, F903, F904 | Ramp direction (1 up, FF down), present output, target |
| F905, F906, F907 | DET-ON set, LV mode, filament current present |
| F908, F909, F90D | kV change, ramp, ramp timer busy |
| F90A | 1 = LaB6 |
| F90B, F90C, F90E | Monitor count, filament test state, test code |
| F90F | Last 4Fxx value |
| F910 | Low collector voltage chosen. New in V1.21 |

## kV codes

Code 0 to 26 = 30 to 4 kV: kV = 30 − code. Code 27 to 52 = 3.0 to 0.5 kV: kV = (57 − code) / 10. The output is 255 × kV / 30, or 255 × kV / 3 in the low range.

## RS485

9600 baud, 8N1, address **24**. Data frame: `F1`, length, data, checksum. The bus protocol is described in the [V1.18 reference](../HT-V1.18/4-firmware.md#rs485).

### Received

| Message | Meaning |
|---|---|
| 00xx, then 6000 | Set the kV code, then start the change |
| 01xx | Filament setting. Ignored during a filament test |
| 02xx, 03xx | Bias coarse, fine |
| 2200, 2201, 2300, 2301 | Bias coarse down, up. Fine down, up |
| 4000, 4001 | HT off, on |
| 4402, 4404 | From EVAC: now HV, LV |
| 4F80 | SEI, or BEI in LV mode |
| 4F81 | BEI |
| 6180, 6190, 61A0, 61B0 | Filament test |
| 6900, 6901 | Collector voltage normal, low |
| 6F24 | Ask for the version |
| 7702, 7704 | Tungsten, LaB6 |
| 1F01, 1F0A | Load one bias table entry, tungsten or LaB6 (4 words) |
| 1F02, 1F0B | Store the present bias, tungsten or LaB6 |
| 1F82, 1F8B | Take the bias from the table, tungsten or LaB6 |

*[F: 2EDA–3228]*

### Sent

| Message | Meaning |
|---|---|
| 4002, 4004 | HT off, on |
| 4101, 4191, 41A1, 41B1 | Filament good, answer to each test |
| 61FF | Filament open |
| 6100, 6101 | Filament current absent, present. 6100 is also sent at every HT OFF |
| 62xx | Load current |
| 6902, 6904 | Collector voltage normal, low |
| 80xx, 82xx, 83xx | kV code, bias coarse, bias fine now active |
| 81xx | Filament setting received, and again when reached |
| 77C0 00xx, 01xx, 02xx | LaB6 heating progress, LaB6 reached, new setting accepted |
| 1F01, 1F0A | Table entry stored. FFxx in the second word = refused |
| EF24 0102 0101 0220 | Version 1.21, 2001-02-20. The split is *[I]* |

## The filament fault in detail

1. 2B6C starts a ramp. It stores the direction in F902 and starts a one-shot timer for 2E2A.
2. HT OFF (1D7A) writes 0 to F903 (1DFA) and to the latch (1E00). It does not clear F902 or stop the timer.
3. Up to 10 ms later 2E2A runs. With F902 = FF it calculates 0 − 1 = FF (2E44) and writes it to the latch (2E62).
4. 2B6C does nothing while HT is off (2B80–2B88), so the latch keeps FF.

After an upward ramp the result is 1, which is harmless. The one miss in 100 tries came when no step was pending.

A fix would be to check F8F8 at the start of 2E2A, or to clear F902 in 1D7A. **Not tried.**

## What the PC program does

Read in version 5.26 files of a JSM-5610 set. `Jsm5000.exe` is the main program, `SEMMGR32.EXE` handles messages, `_SEM32.DLL` builds commands. *[D]*

| Action | Code |
|---|---|
| HT button: HT on → one 4000, HT off → one 4001. Repeated only without a 40xx report within 1 s, on FIS V3.14 | Jsm5000 46CC00, 46CD17–46CD4D, DLL FFEA, 21AEE |
| Vacuum becomes ready, automatic HT ON ticked: 4001 without a click | Jsm5000 4B5AE5 |
| Program closed with HT on: 4000 | Jsm5000 476425, 476562 |
| Chamber scope switched on: 4000 first | DLL 201F0 |
| Start of the program: kV from `seminfo.ini`, line `ACCV` | DLL 2F569, 1012B |
| Filament slider: 01xx | DLL 10298 |
| Collector: 6900 or 6901 | DLL 12018 |
| Load current above 150 µA: 4000 | SEMMGR32 4064F0, Jsm5000 4B7475 |
| 61FF: message only, no 4000 | SEMMGR32 401BEF, Jsm5000 4B7482 |

I found no wait between a filament change and HT OFF in the HT button code.

## Emulator

Needs `gcc` and Python 3. Run from [tools/](tools/). The board model and the common scenarios are those of [V1.18](../HT-V1.18/tools).

```bash
python3 -B ht_v121.py
```

```bash
python3 -B ht_v121.py --sweep
```

```bash
python3 -B ../../HT-V1.18/tools/ht_sim.py --rom ../../../../Firmware/FFY00/BJ/HT-BJ-U21-V1.21-PS00010.bin
```

All output is in [listings/emulator-timelines.txt](listings/emulator-timelines.txt). The load current and the setting where the filament starts to conduct are invented.
