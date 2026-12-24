# Firmware

All numbers are hexadecimal unless a unit follows. Variables are written as segment:offset, `0040:01A4` is at 005A4 in memory. Code addresses are positions in the processor's memory. The pseudo-C headers show both forms.

The program was written in C with a large memory model and floating point in software. *[I: calls, stack use and library routines look like Microsoft C]*

## Memory map

| Address | Contents |
|---|---|
| 00000–003FF | Interrupt vectors |
| 00400–00E3F | Variables with start values, copied from ROM |
| 00E40 and up | Variables that start at 0 |
| up to 06770 | Stack, smaller than in V1.24 (07C30) |
| 08000–0FFFF | Video samples, written by the sampling circuit |
| E0000–FFFFF | Program |

*[F: FAD50]*

## Start-up and main loop

FFFF0 → FAD50 (stack, variables) → E035A (V50 peripherals) → **E00A6** (main). Main sets up RS485 as board 21 and then repeats:

1. Read one message (EBEBC) and act on it (EBCB8).
2. Sample the Z sensor (EA48A).
3. Measure contrast (EEB66) and brightness (EEBB6).
4. Send the working distance if it changed (EA75E).

During a line scan only F1FA4 and the message reading run. **Automatic functions run inside step 1,** so no other message is handled until they end. Gun alignment, the bias search (1E10) and the wait for 62xx in ACB do read new messages. They look for their own answers and the stop word, and drop the rest.

The stack starts at 0040:6370 and grows down. The C library allows it 3,072 bytes, to 5770. Its own start-up data reaches up to 5B5F, but is not used again. The deepest use seen was 598 bytes, during gun alignment. Each kV change that waits inside another one takes 134 bytes more. *[F: FAD50, FC7D2; E]*

**About 1,500 random messages with random values did not stop the program,** and focus still worked afterwards. *[E: `random_messages` sends 500 of them]*

## RS485

9600 baud, 8N1, board address **21**. A frame is `F1`, length, data, checksum. Words are sent high byte first. The frame is the same as in V1.24, without the `00` byte that V1.24 put after `F1`. It is also the same as in [HT](../../BJ-high-voltage/HT-V1.21/4-firmware.md#rs485) and EVAC. The [bus reference](../../../Communication/inter-board-bus/README.md) covers the turns, errors and all other boards. The queues hold 128 bytes each way. *[F: F9BA2, F9070, F94E0; E: `hung_blocks_bus`]*

### Interrupts and the send queue

Two timing faults were found on other boards ([ACU](../../AT-accessories/ACU-V1.08/4-firmware.md)). Checked here:

**1. The send queue can break: yes.** Timer routines put their own messages in the same queue as the main program (F9070), and nothing locks it. If a report comes while the main program is writing a message, the two are written over each other. This is only possible while reports are on: after 4B80 (scan mode 0, about every 0.7 s), after 1E07 00xx, or during a wobble.

| Message being written | Bad moments | Result |
|---|---|---|
| 2 bytes, such as 5202 | 46 of 123 instructions | 41 break the queue, 5 lose a message |
| 4 bytes, the same length as a report | 76 of 157 | One message is lost or mixed. The queue survives |
| 8 bytes | 136 of 225 | 131 break the queue, 5 lose a message |

- **It is rare.** The dangerous time is roughly 0.04 ms for a 2-byte message, against one report every 0.7 s: about 1 in 17,000 messages. *[C, rough: counted instructions, not measured times]*
- **What follows:** the board sends wrong messages from the old contents of the ring. Then it either finds its place again within some seconds, or **it blocks the bus for good**, see below. A new log-in does not help, because only the start-up routine (F9BA2) clears the queue. *[F; E: `send_race`, `auto_stuck.py`]*

> An earlier edition of this page said that a broken queue never recovers. That was wrong, the test had stopped too early.

#### A broken queue can stop the bus, and with it HT OFF from the PC

**Yes, this program can do it by itself, in Scan 1 and during the stigmator wobble.** Scan 1 is scan mode 0, and only then the marker reports `66cc bb00` run. With View or Scan 2 to 4 no timer report comes, and the queue cannot break. The one exception is the [stigmator wobble](#the-service-functions-1e07-and-wobble), a service function. *[F, E]*

| Length byte the board finds | What it sends | Why |
|---|---|---|
| **FF** | `F1 00` at every turn, for ever | FF + 2 = 1 in 8 bits. The message ends before it began, and the reading position never moves |
| **FE** | One message without an end. The line is never free again | The message has 257 bytes, but the counter of sent bytes has 8 bits. It starts again at 0, and the program sends a new `F1` and a new length |
| 00 to FD | One wrong message, then it reads on | FD makes 256 bytes, which just fits |

*[F: isr_serial_tx; E: put in by hand]*

**The bytes FF and FE come from the reports.** bb is the brightness of the exposure marker: `FF` means one step too low, `FE` two steps. With the picture of the simulation, `6607 FF00` was the normal report after contrast and focus. *[E: `reports`]* Then about every fifth byte in the ring is FF. What a real picture gives is not known.

How a broken queue ends, 2000 tries for each line and value *[E: [`auto_stuck.py`](tools/auto_stuck.py), [all results](listings/stuck-queue.txt)]*:

| The report hits this message | Bus blocked, bb = FF or FE | cc = FF | cc and bb 00 to 08 |
|---|---|---|---|
| 5D01, start of a function | 18 to 20 % | 80 % | under 0.1 % |
| 5204, 5304, 5404 | 47 % | 89 % | 0.1 % |
| 5D00 at the end of 5201 or 5401 | 0 | 0 | 0 |
| 5D00 at the end of 5301 | 54 % | about 30 % | 0.1 % |
| 4B00, 5202, 5302, 5402 at the end | 39 to 57 % | 88 % | 0.1 to 0.2 % |
| EF21, answer to a version request | 90 % | 97 % | under 0.1 % |

- Half of the blocked cases were blocked within 2 s.
- **The chance for one automatic function in Scan 1, with FF or FE in the reports, is about 1 in 7,000 to 11,000.** One version request: about 1 in 6,000. *[C, rough, from the same instruction counts]*
- **JEOL's program 5.26 does not ask for versions in Scan 1.** At its start it sends `4B01` first. *[D: [start-up list](../../../Communication/pc-to-hardware/listings/start-up-5.26.txt), line 50]* Your own software should do the same.
- These numbers come from a copy of the ring in Python. The real program in the emulator ended the same way in 48 of 48 tries, 14 of them with a blocked bus (11 with FF, 3 with FE). Only the moment of the report was set by hand.

**What to do:** use View or Scan 2 to 4 for the automatic functions. If the bus is blocked, HT OFF from the PC does not work: [turn the key to START](../../../Communication/inter-board-bus/5-troubleshooting.md#a-stuck-send-queue-blocks-the-bus).

#### The service functions 1E07 and wobble

**Wobble: yes, with some stigmator settings. 1E07: in practice no.** *[F, E: [`auto_stuck.py --service`](tools/auto_stuck.py), [all results](listings/stuck-queue.txt)]*

| Function | What the timer puts in the queue | Can it bring a bad length byte? |
|---|---|---|
| 1E07 00xx, height sensor and video readings | `1E87 00dd` and `1E87 01zz` together, about every 0.7 s. dd = working distance in mm, zz = video zero | dd: no, it was 00 to 30 for every sensor value tried. zz: only if the video zero itself is FF or FE. About 8F is normal in the simulation. With 80 to 9F, under 0.1 % of the broken queues blocked the bus |
| 1E15, 1E16, stigmator X, Y wobble | `0A00 vvvv` or `0B00 vvvv`, about every 0.1 s, 18 values for one turn | **Yes, if one of the 18 values ends in FF or FE.** That is so for 18 of 256 low bytes of the starting value, about 1 in 14 settings. Example: X = 80B sends 0AFF twice in each turn |

How a broken queue ends, 2000 tries for each line:

| The report hits this message | 1E07, video zero FF or FE | Wobble, a value ends in FF or FE | Wobble, no such value |
|---|---|---|---|
| 3Fxx, while the stage moves in Z | 25 % | 18 % | under 0.1 % |
| 5204, 5304, 5404 | 5 % | 10 to 15 % | under 0.1 % |
| 5202, 5302, 5402 | 23 to 24 % | 12 to 15 % | 0.1 to 0.2 % |
| EF21, answer to a version request | 8 to 9 % | 15 to 18 % | under 0.1 % |

- **The chance is small.** The wobble sends about 7 times as often as the Scan 1 reports, so about 1 in 2,500 of the 2-byte messages breaks the queue. With a bad stigmator setting, about 1 in 10,000 to 20,000 blocks the bus. *[C, rough]*
- **The wobble alone cannot break the queue.** It needs a 2-byte or 8-byte message from the main program at the same moment. The answers to 1E15 and 1E16 have 4 bytes and are harmless. So the risk is only there if the stage moves in Z, an automatic function runs, or a version is requested during the wobble.
- **The distance message 3Fxx counts in Scan 1 too.** The main program sends it at each new mm of working distance. If a Scan 1 report with FF or FE hits it while the stage goes on moving, 55 % of the broken queues block the bus: about 1 in 30,000 of these messages. *[E; C]*
- **A length byte 7F is a third way to stick, but the bus goes on.** 7F + 1 is the size of the ring, so the board sends the same wrong message of 127 bytes at every turn, and none of its answers arrive. Up to 1 % of the broken queues with the wobble, else 0.1 % or less. *[E]*
- The real program in the emulator ended the same way as the copy of the ring in 168 of 168 tries, 34 of them with a blocked bus. The moment of the report was set by hand, and for part of the tries the video zero too.

**What to do:** during the wobble, and in Scan 1, do not move the stage in Z and do not start an automatic function.

#### A full queue

**A full queue does not stop this version.** If a report finds no room, it is dropped. V1.24 waits for room inside the interrupt and hangs. *[F: EDDD8; E: `report_queue_full`]*

**2. A write to the wrong output: no.** That fault needs an interrupt that writes to the same bus as the main program. Here no interrupt routine calls the write routine of the column boards. The wobble only sends messages to EOS. All timer routines give back every register unchanged. *[F: all calls below the interrupt routines; E: `report_queue_full`]*

### Received: commands

| Message | Effect | Answer |
|---|---|---|
| 1Bcb | Contrast and brightness target, [levels −4 to +4](2-auto-functions.md#acb-contrast-and-brightness) | |
| 1C00–1C15, value | Brightness offsets for COMPO and SHADOW, `[BEIW1]` to `[BEIW3]` of `adjust.ini`. [Formula](6-algorithms.md#compo-and-shadow-signals-03-04) | |
| 1Dxx | Correction subtracted from the Z sensor distance, mm | |
| **3Exx** | **Low digit 1: every gun command does the filament only.** [PC software 5.26 sends it for some model names](2-auto-functions.md#the-model-name-in-the-pc-decides) | |
| 4101, **4191** | Full gun alignment | 4104, 4102; 4194, 4192 |
| **41A1** | Filament only | 41A4, 41A2 |
| **41B1** | Gun tilt and shift only | 41B4, 41B2 |
| 4B80 / other 4Bxx | Scan mode 0 active: starts the reports for the exposure marker, about every 0.7 s. Any other mode stops them | 66cc bb00 |
| 5201, 5301, 5401 | Contrast and brightness, focus, stigmator | xx04, xx02 |
| 55xx | Chain options, [see here](2-auto-functions.md#chains) | |
| 5901, 59FF, 5900 | Line scan start, continue, stop | 5904, 6Bxx, 5902 |
| 5E0x | Functions before a photo. Bits 01 and 02 of 55xx choose, [see here](2-auto-functions.md#chains). The number x is not used | 5E04, 5E02 |
| **6A0x** | Gun alignment below 5 kV: 1 = at 5 kV, 0 = at 30 kV | 6A8x |
| **6E08, 6E09, 6E0A**, second word 0001 | The last focus, stigmator, contrast [search curve](#search-curves) | 6E08 to 6E12 |
| 6F00 | Version | EF21 0200 0502 0805 |
| 7204, second word | Line scan: high byte = number of lines, 0 = endless. Low byte = speed 0 or 1 | |
| 7801–7803 | Fixed working distance of 20 mm | |
| **7804** | Z sensor, less 12.5 mm. Not sent by PC software 5.26 | |

### Received: state of the microscope

The program never asks for these. It uses whatever was sent last.

| Message | Meaning | Stored at 0040: |
|---|---|---|
| 1F00 | Working distance calculated by EOS, 0.1 mm | |
| 40xx | HT: 4002 off, 4004 on | 0370 |
| 44xx | Vacuum mode: 4402 high, 4404 low. Stored, but it changes nothing | 0378 |
| 47xx | kV change: 4704 going on, 4702 finished | 037E |
| 4Fxx | Signal | 038E |
| 5Cxx | Polarity | 03A6 |
| 62xx | Load current | 03AE |
| 80xx | kV code: 00–1B = 30–3 kV, 1C–36 = 2.9–0.3 kV | 469C |
| 81xx | Filament setting reached | |
| 8800, 8900, 8901 | Condenser, objective coarse, fine | 01A8, 01A4, 01A6 |
| 8A00, 8B00 | Stigmator X, Y | 01AA, 01AC |
| 8Dxx | Magnification code, 00–87 | 01C8 |
| 9000 | Fast focus coil | 01C6 |
| 9500, 9600 | Contrast, brightness | 01B0, 01AE |

**The requests without the 80 bit (00xx, 0Dxx, 0A00) are only stored.** The program follows the confirmed values from EOS and HT. *[F: tables at 0040:0424 and 0040:0624]*

The magnification code selects the longer scan patterns. Codes below 42 are below ×2000. Pattern 21 (routine EB0F0) has no caller.

| Magnification code | 00 | 18 | 22 | 38 | 42 | 4E | 67 | 72 | 87 |
|---|---|---|---|---|---|---|---|---|---|
| × | 18 | 100 | 200 | 1,000 | 2,000 | 5,000 | 30,000 | 70,000 | 300,000 |

*[D: `_MAG.DAT`, line number = code]*

**Values from the PC are used without any scaling that depends on the version.** V1.24 and V2.05 have the same routines with the same constants, so values stored for one are right for the other: *[F]*

| `adjust.ini` | Message | Scale | Routine here |
|---|---|---|---|
| `[AUTOVIDEO] OFFSET, GAIN` | 1E06 | Written unchanged to the converters at ports 12 and 10 | EDFC0 |
| `[ZSENSOR] OFFSET, GAIN` | 1E05 | Written unchanged to ports 12 and 10. Then distance = 55 − (code − 43) × 0.3235 | EE092 |
| `[ACBADJ]` | 1E0D | A/D counts of the middle level. [Steps for the other levels](6-algorithms.md#targets) | E3EC4 |
| `[EXP]` | 1E0C | Marker steps: 0B counts of average, 2 counts of contrast for each | EF424 |
| `[BEIW1]` to `[BEIW3]` | 1C00–1C15 | [Formula](6-algorithms.md#compo-and-shadow-signals-03-04) | EC23A |
| `stigma.ini` | 1F06 | 000 to FFF, used unchanged as the start value | EE24E |

### Received: calibration and service

| Message | Effect | Answer |
|---|---|---|
| 1E05 00xx, 01xx | Z sensor offset, gain | 1E85, then 1E87 with the distance |
| **1E06 00xx, 01xx** | **Video offset, gain. Measures the reference** | 1E86, then 1E87 01rr, rr = reference |
| 1E07 00xx / 01xx | Start / stop sending 1E87 values every 0.7 s | 1E87 |
| 1E0C bbcc | Zero point of the exposure marker, brightness and contrast, −8 to +8. `[EXP]` of `adjust.ini` | 1E8C |
| 1E0D | Middle values of the contrast and brightness targets, for three groups of signals | 1E8D |
| 1E0F | Measure contrast (cc) and average (aa) now. After a good ACB about 32 and 80 | 1E8F ccaa |
| 1E10 0001 kkuu | [Gun bias search](6-algorithms.md#service-searches): kk = kV code, uu = wanted load current in µA. 1E11 stops it | 1E10 0004, 1F01, 02xx, 03xx, 1F02, 1F01, 1E10 0002 |
| 1E12 xxx1 | ACB, then a narrow objective sweep around the expected setting | The words of 5201, then 5304, 9000, 8900, 8901, 5302 |
| 1E13 xxx1 | Find the video offset: raises it from 64 to C7 until the average is 80 | 1E13 0004, 1E86 twice, 1E87, 1E13 0002 |
| 1E14 1401 | Z sensor calibration. **The stage must be at 20 mm** | 1E14 1404, 1E85 twice, 1E87, 1E14 1402 |
| 1E14 3001 | Meant as a check at 48 mm. [Never changes anything](6-algorithms.md#service-searches) | 1E14 3004, 1E14 3002 |
| 1E15, 1E16 | Stigmator X, Y wobble, 1 on, 0 off | 0004, 0002 |
| 1F01 | Bias table entry | |
| 1F03–1F05 | Focus coil alignment table | |
| 1F06–1F08 | Stigmator start table, [8 × 7](2-auto-functions.md#asd-stigmator). Second word 00kw: kV row, distance column | |
| 1F09 | Second word = distance, 3 to 53 mm. Calculates the objective setting for it, as EOS does, and keeps it for the next focus. At 3 mm and 30 kV that is 1015, above the end of the range, and it is not limited here. The lens itself is set by EOS *[E: `working_distance_1F09`]* | None from this board |

*[F: EC2DC, EDFC0, EE092, EE24E, F2970, F330A; E: `video_zero`]*

### Sent

| Message | Meaning |
|---|---|
| 5D01, 5D00 | Ask for the outputs, give them back |
| xx04, xx02 | Function started, finished: 5204 and 5202 for 5201, and so on. After a kV change 5F04 and 5F02 |
| 8900, 9000 | Objective, fast focus coil |
| 8901 | Objective, fine part. Only at the end of 1E12 *[F; E: tried by hand]* |
| 8800 | Condenser, back to its old value. Only at the end of a gun alignment, before 5D00 *[F; E: tried by hand]* |
| 8A00, 8B00 | Stigmators, as set |
| 0A00, 0B00 | Stigmators, as a request to EOS. After 5401, and during the wobble *[F: E0B60; E: `wobble`, `service_searches`]* |
| 9500, 9600, 9800, 518x | Contrast, brightness, brightness for COMPO, backscatter gain |
| 84xx, 86xx, 85xx, 87xx | Gun tilt X, tilt Y, shift X, shift Y |
| 00xx, 01xx | kV code and filament setting, during gun alignment |
| 5B04 | At the end of gun alignment. [No board uses it](#message-5b04) |
| 6A8x, 6E08–6E12 | Answers, see above |
| 3Fxx | Working distance from the Z sensor, mm |
| 4B0x | Present scan mode, after every function |
| 66cc bb00 | Exposure marker: contrast cc and brightness bb, −8 (F8) to +8. Only in scan mode 0 *[E: `reports`]* |
| 6Bxx | Line scan data: line, block number, 16 samples |

### Search curves

**This is the best tool for a function that "finishes" with a bad result.** After a run, send 6E08, 6E09 or 6E0A with the second word 0001. *[F: ECD34, F3A6C, F3D34, F4074; E: `curves`]*

| Message | Curve |
|---|---|
| 6E08 | Focus |
| 6E09 | Stigmator |
| 6E0A | Contrast and brightness |

| Answer | Contents |
|---|---|
| 6E08, 6E09, 6E0A 0004 | Start |
| 6E10, 6E11, 6E12 xxxx | Which part of the focus, stigmator, contrast curve follows |
| 6E0B aaaa bbbb cccc | First setting, last setting, step |
| 6E0C nnnn | Number of points |
| 6E0D vvvv | One point: score or level. Repeated nnnn times. **Only the low 16 bits are sent,** so a score above 65535 starts again at 0 *[F: F395A]* |
| 6E0F xxxx yyyy zzzz | Setting chosen (second value only for the stigmator), and its score (low 16 bits) |
| 6E08, 6E09, 6E0A 0002 | End |

**Order of the points**

- Stigmator grid: X is the outer loop. Point n (from 0) is X = first + 40 × (n / 6), Y = first + 40 × (n mod 6). *[F: E781C]*
- Wide focus search (6E0B 0666 0FFF 0010): the step is 8 below 800, although 0010 is sent. *[F: E2B3E]*
- Brightness searches by halving: the points are the tries in order. Their settings are not sent.
- If a point is higher than the chosen score, the scores have passed 65535. Add 65536 to all points that are not above the chosen score. *[E]*

**Simulated curves for comparison**

![Six simulated focus curves](search-curves.svg)

These are the first focus searches at 20 kV and 20 mm. The dashed line is the right setting, the circle is what the program chose. **The program is real, the picture and its noise are invented. Compare shapes, not heights.** *[E: [search_curves.py](tools/search_curves.py), all points in [search-curves.tsv](listings/search-curves.tsv)]*

| Simulated case | Highest score ÷ median, objective search | Shape | Result |
|---|---|---|---|
| Good, first focus | 10 | Flat, then a rise over about 20 points to one peak | Right |
| Good, second focus | 3.1 | One peak in the middle of 16 points | Right |
| ACB just before the first focus | 1.05 | Only 20 points, jagged. Five falling points ended it before the peak | **Wrong, still "finished"** |
| Noisy | 1.07 | Jagged, but several high points next to each other | Right |
| Very noisy | 1.03 | Jagged, the highest point stands alone | Wrong |
| Beam not scanned | 1.05 to 1.08 | Jagged, no rise anywhere | Wrong |
| No video | 1.00 | 6 equal points, the first setting is chosen | Wrong |

- **Look for neighbours that rise towards the peak.** The ratio alone does not separate a noisy but right search from a wrong one.
- The coil searches after it are flatter even when all is well: 1.7 to 1.8, then 1.2 to 1.3, then 1.02.
- A good stigmator grid gave 1.3, a noisy one 1.05, no video 36 equal values.
- A good contrast curve rises steadily to the target. All points equal to 1, up to FC0, means no video.

`search_curves.py RECORDING.txt` turns a real recording into the same table. The file needs one message for each line, for example `6E0D 1A2B`.
 V1.24 has no such curves, it answers with an empty list. The curves are only in memory, so ask before the next run and before switching off.

### Message 5B04

**It has no effect.** EOS V1.34 has only an empty routine for 5B (4354), as has V1.23. FIS V3.14 and V1.32 do not have it in their message lists. HT, EVAC, LV and ACU do not react to it either. *[F; E: every 5Bxx message was sent to those programs, see the [probe lists](../../../Communication/inter-board-bus/listings/probe/)]* This program ignores a 5B04 it receives. *[F]*

It is probably the "normal again" partner of 5B01, the PC's stop command, left over from another version (I). The new alignment values travel in 84 to 87, not here. If 5B04 is missing on the bus, look at those instead.

## Main variables

| 0040: | Name in the listing | Meaning |
|---|---|---|
| 0012 | sampling_done_flag | Set by INTP5 |
| 000C | first_afd_done | 0 until the first focus after power-up |
| 004C, 0050 | target_peak_to_peak, target_average | Contrast and brightness targets in use |
| 019E | stop_word | 5B01, stops gun alignment |
| 02F0 | afd_level | Search range for the next focus. 0 = full, 3 = finest |
| 4708 | video_zero | Video reference |
| 470A, 477A | stig_start_X, stig_start_Y | Stigmator start tables, X and Y |
| 5438, 54E2 | tx ring, rx_ring | RS485 queues |
| 5568 | bus_state | State of the RS485 log-in |

## Main routines

| Address | Name | Does |
|---|---|---|
| E0762, E224A | sampling_done, start_sampling | **Waits here have no time limit** |
| E0462 | delay_100us_units | One unit is about 0.095 ms, more with wait states (I) |
| E08D8, E0942 | request_io_bus, release_io_bus | 5D01, 5D00 |
| E09AC | auto_allowed | HT on, no kV change, no line scan |
| E0814 | run_auto_function | Table of functions at 0040:0014 |
| E2286, E2302 | sharpness | Focus and stigmator score |
| EBA7A, EB8E6, EB6E8 | afd_secondary, afd_full_by_mag, afd_fine | Focus |
| E791A, EE2BA | auto_stig_grid, stig_default_for_kV_WD | Stigmator |
| E73C1 | acb_standard | Contrast and brightness |
| E95E6 | auto_gun_full | Gun alignment |
| F8F30 | io_board_write | Every write to the other boards |
| E9D50, E94DA, E99DC | auto_gun_dispatch, auto_filament, auto_gun_align_only | The three gun commands |
| E7446 | acb_LVSE | Contrast for the low vacuum detector |
| ECD34 | cmd_6E | Search curves |
| F94E0, F916E | isr_serial_rx, isr_serial_tx | RS485 protocol |

The program also contains a second copy of the EOS lens and scan code, in two forms. The routines ending in `_shadow` follow the messages and only keep the numbers. **Of those ending in `_hw`, which write to the boards, 9 are used:** they set the [raster](1-hardware.md#the-shared-bus-to-the-other-boards-sheets-20-and-21), the stigmators and the dynamic focus during a function. The others, for example for a new kV or magnification, are dead code. *[F: `status` in [routines.tsv](listings/routines.tsv)]* In total 725 of the 1,056 routines can be reached from the start of the program, an interrupt or a message table. The other 331 are never used.

The table marks each one as `active` (660), `library` (65, the compiler's own, in use), `dead code` (290) or `dead library` (41). Dead means that nothing calls it, or only other dead code. **All routines with "old" or "older" in their name are dead code,** left from earlier versions.

**Every routine and variable is explained in a table:** [routines.tsv](listings/routines.tsv) and [variables.tsv](listings/variables.tsv).

## Running the tools

From the `tools` folder. All generic tools are in [../../../Tools](../../../Tools/README.md).

```bash
python3 -B scenarios.py
```

Give names to run only some scenarios, for example `scenarios.py afd gun`. All together take about 2 minutes. `conditions.py` works the same way and tries difficult samples, faults and an odd order of commands. It takes several minutes. `board.py` is the model of the hardware, sample and gun. `pc_start.py` plays a recorded start of the PC software through the EOS emulator into this one.

To make the disassembly again:

```bash
python3 ../../../../Tools/v50dis.py --bin /tmp/v50.bin ../../../../Firmware/FFY00/CD/V50-AUTO-CD-U22-V2.05-TR0105-002.bin ../../../../Firmware/FFY00/CD/V50-AUTO-CD-U23-V2.05-TR0105-002.bin /tmp/v50.asm
```

```bash
python3 ../../../../Tools/v50boot.py --until E008:0026 /tmp/v50.bin /tmp/v50.ram
```

```bash
python3 ../../../../Tools/v50dis.py --ds 40 --ram /tmp/v50.ram --names names.txt --ports /tmp/v50.bin /tmp/v50.asm
```

```bash
python3 ../../../../Tools/v50dis_check.py /tmp/v50.asm /tmp/v50.bin
```

The pseudo-C was made with Ghidra 12.2 (`x86:LE:16:Real Mode`), with the switch tables corrected by hand. The assembly listing is the reference where they differ.
