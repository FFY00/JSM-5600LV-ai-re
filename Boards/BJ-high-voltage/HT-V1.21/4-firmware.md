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

## Timers

| Timer | Interrupt | Period | Used for | Started, stopped |
|---|---|---|---|---|
| Timer 0 | 086C | 25.1 ms, 20 of them = 0.50 s | 2E02, four half seconds of a kV change | By 6000. Stops by itself |
| Timer 1 | 0A10 | 10.1 ms × 1, 2, 12 or 50 | 2E2A, one filament step | By 2B6C, one step at a time. **HT OFF does not stop it** |
| Free-running timer | 0BD4 | 5.0 ms | 3414, measuring and supervision | HT ON, HT OFF |

*[F: 1A7E–1AC2, 1BE6, 1DBA, 1E14, 2BD2–2C14]* All three use the same small driver: count, target, repeats (255 = endless) and the routine to call. So with HT off nothing is measured or supervised.

## Routines

Complete: these are all 68 routines of the program. V1.18 has the same ones except 2B0C.

| V1.21 | V1.18 | Purpose |
|---|---|---|
| 01EC | 01EA | Reset |
| 0200, 0260, 026C | 01FE, 025E, 026A | Clear RAM F86C–F910, copy start values 0100–01EB to F780–F86B. V1.18: F86A–F90B, 0100–01E9. 0260 copies, 026C clears |
| 0278, 02D0, 0306 | 0276, 02CE, 0304 | Whole numbers: multiply, divide with sign, divide |
| 0346, 0446, 0560 | 0344, 0444, 055E | Floating point: multiply, divide, add |
| 052E, 053C | 052C, 053A | Floating point: take numbers apart |
| 0648, 06A4, 06C0, 070E | 0646, 06A2, 06BE, 070C | Floating point: to whole number, from whole number (two entries), compare |
| 072A | 0728 | Does nothing. Place for early hardware setup |
| 0730, 08D6, 0A7A | 072E, 08D4, 0A78 | Set up timer 0, timer 1, free-running timer |
| 076C, 0912, 0AD0 | 076A, 0910, 0ACE | Start or stop each timer, only if it is free |
| 07F2, 0998, 0B58 | 07F0, 0996, 0B56 | The same without that check. **Never called** |
| 086C, 0A10, 0BD4 | 086A, 0A0E, 0BD2 | Timer interrupts |
| 0C3E | 0C3C | Free places in the send queue |
| 0C8E, 0CC2 | 0C8C, 0CC0 | Is a message waiting, fetch it |
| 0E04, 1826, 196E | 0E02, 1822, 196A | Send one, two, four words |
| 0E4A | 0E48 | RS485 setup with the address, 24 |
| 0EE8 | 0EE6 | Reads one variable and returns. **Never called** |
| 0F06 | 0F04 | RS485 transmit interrupt |
| 1324 | 1322 | RS485 receive and error interrupt. This and 0F06 also contain the bus master part for address 20, which never runs with address 24 |
| 187E | 187A | Put a message in the send queue. See [lost reports](#reports-that-can-be-lost) |
| 19E4 | 19E0 | Main program and endless loop: message, kV change, filament ramp, HT READY |
| 1A14, 1A3A, 1ADE | 1A10, 1A36, 1ADA | Setup: calls the next two, ports and timers, safe start state |
| 1BBE | 1BAC | kV change |
| 1D1A | 1D08 | Range and transformer relays. In V1.18 the collector too |
| 1D7A | 1DA2 | HT on and off |
| 1E52, 1F3C, 20A8 | 1E90, 1F7A, 20E6 | Bias table: load one entry, store the present bias, fill in between |
| 2A38, 2A72 | 2A76, 2AB0 | Set bias coarse, fine, and report it |
| 2AAC | 2AEA | BEI or SEI |
| 2B0C | none | Collector voltage |
| 2B6C, 2E2A | 2B2A, 2DE8 | Filament ramp, one ramp step |
| 2CAC | 2C6A | Filament current present or absent |
| 2D02 | 2CC0 | Write an output latch. See [collision](#collision-in-the-output-routine) |
| 2D3E, 2DC8 | 2CFC, 2D86 | Load current average of 16, clear it |
| 2E02 | 2DC0 | Half-second counter of the kV change |
| 2EA0 | 2E5E | HT READY check |
| 2EDA | 2E98 | Handle a received message |
| 3230 | 31A8 | Send version |
| 326E | 31E6 | Broken filament detection, and the waiting part of the filament test |
| 33DA, 3348 | 3332, 32C0 | Filament test start, end |
| 3414 | 336C | 5 ms tick |

## Variables

Complete. **V1.18 keeps everything from F86C up 2 bytes lower.** It has no F86A, F86B, F90E to F910.

| RAM | Meaning |
|---|---|
| F780, F7B5 | Bias tables tungsten: coarse, fine. 53 bytes each |
| F7EA–F7F9 | Last 16 load current readings |
| F7FA, F82F | Bias tables LaB6: coarse, fine |
| F865 | Step of the kV change: 0 waiting, 1 voltage set, 2 filament corrected |
| F867 | kV change timer started |
| F868, F869 | Load current average, last value compared |
| F86A, F86B | Load current waiting to be sent, flag. New in V1.21 |
| F86C–F872, F874–F87A, F87C–F882 | Drivers of timer 0, timer 1, free-running timer: target, count, repeats, routine |
| F884–F8A3 | Send queue, 32 bytes |
| F8A4 | RS485: 1 = waiting with the transmitter off |
| F8A5, F8A8 | Send queue: read, write position |
| F8A6, F8A7 | Bytes left, position in the frame being sent. Also used during log-in |
| F8A9 | RS485: byte count, or log-in state |
| F8AA–F8C9 | List of the boards on the bus |
| F8CA, F8F6 | Length of the frame being received (FF = none), bytes still to come |
| F8CB–F8EA | Receive queue, 32 bytes |
| F8EB, F8F2, F8F3 | Receive queue: write position, read position, end of the last good frame |
| F8EE | Next board on the bus |
| F8EC | Board polled last, only as bus master. Nothing uses it |
| F8ED | Checksum |
| F8EF | Own address, 24 |
| F8F0, F8F1 | RS485 wait counter, state |
| F8F4 | Attempts |
| F8F5, F8F7 | Free places for reception, "no room" flag |
| F8F8 | HT on |
| F8F9, F8FA | Bias coarse, fine |
| F8FB | Set to 0 at reset, never used |
| F8FC | Half seconds since 6000 |
| F8FD, F8FE | 5 ms counts: measuring (0 to 3F), supervision (every 50) |
| F8FF | kV code |
| F900, F901 | Filament setting, setting saved during a test |
| F902, F903, F904 | Ramp direction (1 up, FF down, 0 none), present output, target |
| F905, F906, F907 | DET-ON set, LV mode, filament current present |
| F908, F909, F90D | kV change, ramp, ramp timer busy |
| F90A | 1 = LaB6 |
| F90B | Quarter seconds without filament current. During a test also negative, with current |
| F90C | Filament test: 0 none, 1 heating and checking, 2 returning |
| F90E | Test code, 80, 90, A0 or B0. New in V1.21 |
| F90F | Last 4Fxx value. New in V1.21 |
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
| 4F81 to 4FFF | BEI. Values below 80 are ignored |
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

## A correction for the filament fault, on paper

> **⚠ For study only. Not on any chip, and no file with it exists.** The chip is one-time programmable (HD6473388CP10), so a change needs a new chip. The advice stays: [wait 3 seconds](3-troubleshooting.md#filament-stays-at-maximum-after-ht-off).

HT OFF calls the output routine to clear the filament latch. The correction sends this call through 18 new bytes in unused ROM, which first stop the ramp:

| Version | Changed | From | To | New code at |
|---|---|---|---|---|
| V1.21 | 1E02–1E03 | `2D 02` | `35 A0` | 35A0: `6D F5 FD 00 6A 8D F9 02 6A 8D F9 03 6D 75 5A 00 2D 02` |
| V1.18 | 1E40–1E41 | `2C C0` | `34 B0` | 34B0: `6D F5 FD 00 6A 8D F9 00 6A 8D F9 01 6D 75 5A 00 2C C0` |

It saves R5, sets direction (F902) and output (F903) to 0 in this order, restores R5 and goes on to the output routine. A step that comes later then writes 0. The program has no checksum of its own, so nothing else has to change. *[F: 01EC–0200, 19E4]*

| Test, 100 moments each, same result in V1.18 | Original | Corrected |
|---|---|---|
| HT OFF while the filament goes down | 255 in 99 (V1.18: 97) | **0 in all** |
| HT OFF while it goes up | 1 in 95 (V1.18: 98) | **0 in all** |
| Highest output at the next HT ON, setting 200 | 252 | 200 |

The other scenarios gave the same timelines, except those that contain this fault or HT OFF during a ramp. In V1.18 one line of one more scenario moved by 1 ms. *[E: `--patch`]*

**Order matters.** Clearing only F902, or clearing it after F903, leaves a gap in which a step can still set F903 to 255. The correction does not touch the other faults below. A stuck transistor, or a processor that stops with HT on, would still leave the filament on. *[F, S]*

## Other faults in detail

All are in both versions. None has been seen on a microscope.

### Second kV command ignored for half a second

Step F865 goes to 1 when the voltage is written, 1.5 s after 6000. A 6000 that arrives before the end at 2.0 s changes nothing, because the change counts as running. But 00xx has already replaced the kV code. So the bias (1CB4–1CF0) and the filament percentage follow the **new** kV, while voltage and range relays stay at the **old** one, and no 80xx is sent. It stays like this until the next 6000. *[F: 1BD4, 1C6C–1CFE, 2F18; E: `--kvsweep`, `kv_overlap`, `kv_broken_range`]*

### Filament test that never ends

| State | How it gets stuck | Code |
|---|---|---|
| F90C = 1 | The test starts while the output is still 128 or more, but on its way to less. The test then does not heat to 160, and below 128 it only waits | 33EE, 32CC |
| F90C = 2 | HT goes off while the filament returns from 160. HT OFF clears count F90B, and with 0 neither "good" nor "broken" is chosen | 1E26, 337E–3396 |

While F90C is not 0, 01xx is ignored (2F26) and a broken filament is not reported (3280). Only a new 61xx or a reset ends it. HT OFF and ON do not. *[E: `test_lowered`, `test_stuck2`]*

A second 61xx during a test saves 160 as the "old" setting, so the filament stays at 160. *[F: 306C; E: `test_twice`]* With HT off, 61xx makes the board send 81A0 without end until HT ON or HT OFF. *[F: 2C58–2C9A, 3400; E: `test_off`]* The PC sends neither. *[D: SEM32 10002EBC–10002F3F]*

### Collision in the output routine

2D02 puts the value on P4 and then raises the strobe. A filament step (interrupt) between the two leaves the filament value on P4, and the strobe then stores that in the wrong latch. In the test 5 kV became 18 kV, with 5 kV reported. *[F: 2D20–2D2C; E: `--race`]*

It needs a filament ramp during the write, and an interrupt within about 2 µs of every 10 ms. That is about **once in 5000** kV changes made while the filament is moving. *[C]* The bias latches can be hit too. The next kV change corrects it.

**With commands at random moments** the simulation gave, for 48,000 kV changes made while the filament moved: *[E: `--lost`]*

| Wrong value left in | V1.21 | V1.18 |
|---|---|---|
| kV | 11 | 1 |
| Fine bias | 30 | 0 |
| Coarse bias | 1 | 0 |

### Can HT OFF get lost?

**No. The high voltage went off every time, but the detector supply sometimes stays switched on.** 48,000 HT OFF commands at random moments for each line: *[E: `--lost`]*

| Filament at HT OFF | HT-ON, ACC-ON, PMT-ON off, 4002 sent | DET-ON stays on, V1.21 | DET-ON stays on, V1.18 |
|---|---|---|---|
| At rest | Every time | 192 | 172 |
| Moving up | Every time | 154 | 177 |
| Moving down | Every time | 209 | 192 |

That is about 1 in 250. The [filament fault](3-troubleshooting.md#filament-stays-at-maximum-after-ht-off) came in about 98 of 100 tries while the filament moved.

**Why.** The four signals are single processor pins, not values on a shared bus, so no interrupt can send them elsewhere. But HT OFF switches DET-ON off first and stops the 5 ms interrupt last. An interrupt in between sees the detector off and switches it on again. *[F: 1DDE, 1DEC, 1E14, 3524]*

**It is not repaired later.** DET-ON was still on after 2 s in every case. A second HT OFF cleared it every time. The PC gets a normal 4002, shows HT off, and does not know. Its button cannot send a second HT OFF.

**What it means:**

- **There should be no voltage from it.** By the drawings relay RY3 still stops oscillator U2 unless both HT READY and HT-ON are there. DET-ON is normally a second barrier for the detector and [filament supply](1-hardware.md#what-ht-ready-and-ht-on-switch-off-and-what-they-do-not). **In this state only RY3 is left.** *[S: 11, 13, 14; I, not measured]*
- **At the next HT ON the detector starts at once** instead of after about 0.12 s, and the filament supply can start with it. *[E; the filament part is I]* If the filament output was also left at 255, it starts from 255 instead of 244. After 0.5 s there is no difference: 48 or 207 in both cases.
- **The advice stays the same: wait 3 seconds before HT OFF** when the filament has just moved. That prevents the filament fault. It does not prevent this one, which also comes with the filament at rest.
- **Nothing needs to be done.** The next normal HT OFF clears it.

### Deaf for a while after a damaged message

The length byte of a message is believed before the checksum is known. If a disturbance turns 2 into, say, 130, the board waits for that many bytes, up to 255, and **ignores everything in them, also HT OFF and log-in.** There is no time limit. *[F: 1626–168A]* In 200 runs with random and damaged bytes, 6 ended in this state. All worked again once the missing bytes had passed. The outputs never changed. *[E: `--noise`]* On a live bus that is a matter of seconds. *[I]* **Losing HT READY still switches HT off meanwhile,** because that does not use the bus. *[F: 2EA0]*

### Reports that can be lost

- 187E drops a new report if the send queue is full, and also if fewer than 3 bytes are free for **reception**. No caller checks the result, except for the load current. *[F: 18C2, 18D6]*
- Interrupts and the main program write to the same queue without protection, so two reports at the same moment damage each other. *[F: 18DE–194E; E: `--queue`]* Next section.
- **4002, HT off, can be lost too.** While the bus is dead, a moving load current fills the queue. When HT then goes off, 4002 finds no room, and the PC goes on showing HT on. 8 of 8 runs with all boards, 0 of 8 with a steady load current. *[E: `ht_deadbus_all.py`]*
- **61FF is sent only once,** at the 6th check. If it is lost, it does not come again. *[F: 3296–32AE; E: `broken_128`]*

### The next board can miss its turn

After its last byte the board starts one unused byte, and switches its RS485 driver off in the interrupt that follows. *[F: 1202, 121C; in V1.18 121A]* If another interrupt holds that up by about 80 µs, a short pulse gets out and the next board, EOS, gives up its turn. **The bus is back after 0.2 s, and HT does not change.** *[E: [whole microscope](../../../Communication/inter-board-bus/6-normal-recording.md)]* How often this happens on a real machine is unknown. It is no sign of a broken part.

### Garbled messages from two reports at once

Every filament setting 01xx is answered with the long message 77C0 02xx. If the 5 ms interrupt queues a load current report at that moment, the two are mixed. *[F: 2F3E, 34DC; E: `--queue`]* For setting 80, all boards then receive:

| On the bus | Taken as |
|---|---|
| `02 62 C0`, `02 77 C0` or a correct 62xx | In the first case a false load current of 150.0 µA. The PC acts only from C2, so it does not trip *[D: SEMMGR32 406503]* |
| `02 80 02` | A message 8002, which nobody meant: "28 kV now active". With other settings xx02, for example C802, mostly unknown to all |
| `81 80 02 …`, 131 bytes | Old contents of the queue as one long message of about 0.14 s. The checksum is right, but it is longer than any board accepts |

**V1.21 then goes on normally,** in all 336 variants tried. **V1.18 is worse:** in about a third of them it did not find its place in the queue again and kept sending old contents, up to 99 long messages in 19 s, until the test ended. HT OFF worked at once in every one of these cases, in both versions, but [there is a rare exception in V1.18](#can-the-send-queue-get-stuck-for-good). A reset clears the queue. *[E: `--queue`; F: 0E48, 0E4A]* How the other boards take the long message was not tested. The window is about 45 µs, at most once per 0.32 s, so about **1 in 7000** filament settings sent while the load current changes. *[C]* **A single odd kV display or a short bus disturbance while moving the slider can come from this.** *[I]*

### Can the send queue get stuck for good?

**In V1.18 yes, very rarely. In V1.21 no way was found.** It matters because a queue stuck at a length byte FF or FE stops the whole bus, and then **HT OFF from the PC usually does not arrive.**

| Stuck at | What happens | HT OFF from the PC |
|---|---|---|
| **Length byte FF** | The program adds 2 to it and gets 1. It sends an empty message, `F1 00`, at every turn, and the reading position never moves. All boards lose their place and log in again, for ever *[F: 1170–117A; E: `ht_stuck.py`]* | **Does not arrive in most cases.** Still on after 25 s in 5 of 8 tries here, off after 3 to 15 s in the others. The bus thread found [the same in all boards](../../../Communication/inter-board-bus/5-troubleshooting.md#a-stuck-send-queue-blocks-the-bus). **Key switch to START.** Losing HT READY worked within 0.4 ms in all 5 |
| **Length byte FE** | **The board never stops sending.** It counts the bytes it has sent in F8A9, and this counter is back at 0 after 256 bytes, exactly when the checksum is due. The program looks at this counter first, takes 0 as "start of a message", and sends F1 FE and the same 254 bytes again. It never gives up the line, so no other board can speak *[F: 1160–1164, 1186, 11D6–11DC; E: F1 FE comes every 256 bytes]* EOS, AUTO, EVAC, LV and the ACU [do the same](../../../Communication/inter-board-bus/5-troubleshooting.md#a-stuck-send-queue-blocks-the-bus) | **Never arrived,** 0 of 8 tries within 25 s. **Key switch to START.** Losing HT READY worked within 0.4 ms in all 8 |
| 1F, 3F, 5F … DF | The same old message at every turn, because length + 1 is a multiple of the 32 places. The bus goes on | Works, 4 of 4, within 0.2 s |
| Any other wrong place, up to FD | Old messages go out again. The bus goes on | Works, at most about 0.2 s later |

**How FF or FE could get there by itself.** Two rare things must come together: the break described above, and an FF or FE among the last 32 bytes, exactly where the program then looks for a length. FF comes from 61FF (open filament) or from a filament setting of 255, FE from a setting of 254. Only the moment of the break was set by hand:

| The queue breaks during | V1.21 | V1.18 |
|---|---|---|
| Answer to a filament setting, after a 61FF | 0 of 1500 stuck | **167 of 1500**, at FF |
| The same, after a setting of 255 | 0 of 1500 | 6 of 1500, at FF |
| The same, after a setting of 254 | 0 of 1500 | 2 of 1500, at FE |
| The same, no FF or FE sent before | 0 of 3000 | 0 of 3000 |
| Answer to the version request | 0 of 5000 | 8 of 5000, at FF, all after a 61FF |

*[E: [listings/stuck-queue.txt](listings/stuck-queue.txt)]* **V1.21 is safe with filament settings for a simple reason:** it always sends 81xx as well. The program then takes this 81 as a length, reads 131 bytes, and so lands exactly at the end of the queue. *[C]* The break itself is rare too, about 1 in 7000 filament settings, so nobody may ever see this. LaB6 was not tried.

**Where the queue can break.** The lens board EOS has [the same fault](../../CD-electron-optics/EOS-V1.34/4-firmware.md). Here two interrupts send reports: the 5 ms timer (62xx, 61xx, 4101, all 2 bytes) and, **with a LaB6 filament only,** the filament timer (77C0 xxxx, 4 bytes, every 8 counts). *[F: 3414, 2E84]* The queue breaks when the report and the answer being queued have different lengths. *[F: 18DE–194E]*

| The main program is sending | Load current comes in between | LaB6 report comes in between |
|---|---|---|
| Answer to a filament setting, 77C0 02xx | **Breaks,** recovers in V1.21, can last in V1.18 ([above](#garbled-messages-from-two-reports-at-once)) | Same length: one message mixed or lost |
| Answer 81xx to a filament setting | One message mixed or lost | **Breaks and can last** (V1.21. V1.18 does not send it at that time) |
| 4004 for a second HT ON, 82xx for a bias | One message mixed or lost | **Breaks,** over within 60 turns |
| **Version, asked at a start of FIS or the PC** | **Breaks and can last** | **Breaks and can last** in V1.21, over within 60 turns in V1.18 |
| 4002, 6100 after HT OFF | Cannot happen, the 5 ms timer is off then | 4002: one message mixed. 6100: **old messages can go on** |

*[E: `--qrace`: up to 150 moments for each case and version, 1 instruction apart]* So with tungsten, only filament settings and the version request matter.

- **HT OFF was carried out in every case of this table,** on this board alone. Receiving does not use the send queue. It can come later by the length of one false message, up to about 0.2 s. *[E; C]*
- **The PC may not see it.** If 4002 is lost, the PC keeps showing HT on. With FIS V3.14 its library then repeats HT OFF, which is harmless. *[D: 1000FFEA, 10021AEE]* Look at the load current, or press again.
- **What clears it:** often the next commands. After HT OFF the board answered a version request again in all cases except LaB6 with 81xx. A new log-in of the bus did not reliably help. A reset always clears the queue, with [the 30 kV warning](2-operation.md#if-only-this-board-restarts).
- **The moments were set by hand** in the emulator. The dangerous time is below 0.1 ms, so the real fault should be very rare. *[I]*

### Values that are not checked

A kV code above 52 gives a wrong voltage in the low range, and a bias entry with an index above 52 writes to other variables. *[F: 2F18, 1E8E; E: `kv_bad`, `bias_index`]* All 65,536 one-word messages were tried with HT off: only those in the message table had any effect. *[E: `--words`]* The PC library sends neither. It matters only for your own programs.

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

```bash
python3 -B ht_extra.py
```

`ht_extra.py` holds the failures and unusual orders, and works for both versions (`--old` = V1.18). `--kvsweep`, `--race`, `--qrace`, `--fuzz`, `--words`, `--noise`, `--queue`, `--lost`, `--patch` and `--tables` are explained at its top. Its output is in [listings/unusual-orders.txt](listings/unusual-orders.txt).

`ht_deadbus.py` and `ht_deadbus_all.py` test a loss of HT READY and a reset while the bus is dead, the second with all boards. Output: [listings/dead-bus.txt](listings/dead-bus.txt). `ht_stuck.py` breaks the send queue and looks for a stop at FF or FE.

The rest is in [listings/emulator-timelines.txt](listings/emulator-timelines.txt). The load current and the setting where the filament starts to conduct are invented.
