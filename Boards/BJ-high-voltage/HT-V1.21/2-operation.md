# Operation

What the firmware does, in order. Source marks are explained in the [README](README.md#how-far-to-trust-each-statement). Times are from [listings/emulator-timelines.txt](listings/emulator-timelines.txt).

> **⚠** The voltages described here are lethal. See [the warning in the README](README.md).

> **⚠ First fit the missing ground wires** and check W184 and W185, with the mains plug out. [What to do](README.md#-do-not-switch-this-machine-on-yet-ground-wires-are-missing)

## At power-on or reset

HT, detector and photomultiplier off, filament 0, SEI, normal collector voltage, high range, kV setting 30 kV, both bias outputs 9A. *[F: 1ADE–1BA0]* The bias tables return to their built-in values, so the PC has to load the stored ones again. *[F: 01EC, 0100–01E9]*

A reset during operation switches HT off. Only the key switch in START, or power, [can reset this board](1-hardware.md#what-can-reset-this-board).

### The bias motors may move for a moment at power-on

The four output latches (kV, filament, two bias) have no reset input, so their contents are random until the program writes them. The kV and filament do nothing then, because HT is off. **The two bias motors need only ±15 V, so they can start toward a random position.** *[S: 16; I, not observed]*

| Time | Bias command | Motors |
|---|---|---|
| Power on, +5 V not there yet | 0, because the optocouplers are dark | Toward 0 *[S: 16; I]* |
| +5 V there, processor still in reset, about 0.4 s | **Random** | Toward any position *[S: 15, 16; C; I]* |
| 0.9 ms after the program starts | 0, for less than 0.1 ms | Too short to matter |
| 1.0 ms after the program starts | **9A (154), both** | To the start position: TP6 and TP3 at 3.99 V |
| PC sends the kV at its start | FF for 2 s, then the table value | To the normal position |

*[F: 1A60, 1AFA, 1BA8, in V1.18 1A5C, 1AF6 and 1B96; E: port timing in both versions]*

**What follows: nothing lasting.** *[I]*

- The final position does not depend on where the motors were. Each motor follows its own position resistor until it matches the command. *[S: 16]*
- A random command is never outside the normal range. Every kV change sends FF, the highest one, on purpose. *[F: 1BF4]*
- HT cannot be on yet, because the vacuum is not ready.
- **A short motor noise at power-on is therefore normal.** A motor that keeps running after a few seconds is not: check TP5 and TP2. If one stays near 0 V, its position wire at BJ3 may be open. *[S: 16; I]*

With the key switch at START the latches keep their old values, so the motors stay until the program starts. Then both go to 9A and stay there until the PC sends a kV, [as below](#if-only-this-board-restarts).

### If only this board restarts

> **⚠ The next HT ON gives 30 kV, whatever the PC shows.**

This can happen after a dip of the +5 V supply, or after the key switch was turned to START, while the PC software kept running.

- The board starts at 30 kV with filament 0 and logs in to the bus. **It sends nothing about the restart or its kV.** At the next HT ON it reports only 4004 and 8100. *[E: `restart`]*
- Only message 00xx changes the kV code. *[F: 2F18 is the only write besides the reset at 1B62]*
- The PC sends the kV when its software starts. *[D: SEM32 1002F569, 1001012B]* No code was found that sends it again later, so **the PC keeps showing the old kV, and even HT on, although HT is off.** *[E: [whole microscope](../../../Communication/virtual-microscope/README.md), `ht_restarts`]*
- **With "Image appears automatically" ticked, the PC then switches HT on by itself, at 30 kV,** after the next vent and pump-down, although it already showed HT on. With the box empty it did not. *[E: 5.26 on the simulated microscope, one run each, [bus thread](../../../Communication/inter-board-bus/5-troubleshooting.md#an-ht-board-that-restarts-does-not-say-so); D: Jsm5000 4B5AE5]*

**What to do: after START or an unexplained loss of HT, close the PC software and start it again before switching HT on.** *[D; not tried]* After START it closes itself, because all boards restart. After a restart of this board alone it stays open.

## HT on (message 4001)

The PC sends it for the HT button, and also **by itself** when the vacuum becomes ready, if that box is ticked. [When the PC switches HT](../../../Communication/pc-to-hardware/3-running.md#when-the-pc-switches-ht)

| Time | Action |
|---|---|
| 0 | HT READY is checked. **If it is missing, nothing happens and no answer is sent** |
| 0 | HT-ON, ACC-ON, PMT-ON. Answer 4004 |
| 0 | Filament starts to ramp up, 1 count per 10 ms |
| 0.12 s | DET-ON |
| Setting × 10 ms | Filament setting reached, 81xx sent |

**The setting is the one the PC sent at its start,** from a file. With a new or restored PC it can be the maximum: [check it before HT ON](../../../Software/5.26/15-first-ht-on.md).

*[F: 1D88–1DCC, 2B6C; E: `on`]* A tungsten filament at setting 200 takes 2.0 s.

## HT off (message 4000, or HT READY lost)

All four outputs go off and the filament latch is set to 0. The board sends 4002 and 6100. After a loss of HT READY it sends 4002 a second time. *[F: 1DD6–1E3E, 2EAE–2EC6; E: `ready_lost`]*

- The PC sends 4000 for the HT button, above 150 µA ([4.04 waits for OK](README.md#what-acts-by-itself)), when its program is closed with HT on, and when the chamber scope is switched on. *[D: Jsm5000 46CC00, 4B7475, 476425; SEM32 100201F0]*
- **One click is one 4000.** With FIS V3.14, the PC library repeats it if no 40xx report comes within 1 s, up to 8 times in about 9 s, and then beeps. *[D: 1000FFEA, 10021AEE; [details](../../../Communication/pc-to-hardware/3-running.md#when-the-pc-switches-ht)]* This board accepts 4000 with HT already off, sets everything to off again and answers 4002 again. *[F: 1DD2–1E3E; E: `off_repeat`]*
- HT READY is read without a filter. A loss of 2 ms was enough. *[E: `ready_lost`]*
- HT does not come back by itself.
- **If the filament was ramping down, its latch ends at 255, not 0.** See [the fault](3-troubleshooting.md#filament-stays-at-maximum-after-ht-off).

## Changing the kV (messages 00xx, then 6000)

| Time after 6000 | Action |
|---|---|
| 0 | Both bias outputs to FF |
| 1.5 s | New accelerating voltage and range. Sends 80xx. The filament is corrected for the new kV |
| 2.0 s | Bias from the table for this kV. Sends 82xx and 83xx |

*[F: 1BBE, 2E02; E: `kv_on`]* HT stays on during the change.

**Wait 3 s between two kV choices.** A second one that arrives 1.5 to 2.0 s after the first is ignored for the voltage, but its bias is used. *[F: 1C6C–1CFE; E: `--kvsweep`]* [Details](4-firmware.md#second-kv-command-ignored-for-half-a-second)

- **On this machine the PC repairs it by itself.** The board reports 80xx only after 1.5 s, but FIS V3.14 waits just 1 s. So the PC library sends **every kV choice twice,** 1.1 s apart. If you choose two kV values quickly, the second lands in the blind half second, no report comes, and the repeat sets it correctly. The wrong combination lasted 2.6 s in the test. *[D: 1001012B, 10021AEE; E: `pc_kv`. The PC and FIS side was imitated from their documents]*
- FIS V1.32 never repeats. There the old voltage stays, with the bias of the new one, until the next kV choice. *[E: `pc_kv_old`]*

## Filament (message 01xx)

The setting (0 to 255) is multiplied by a percentage that depends on the kV: *[F: table 3562, 2B8C–2BA8]*

| kV | % | kV | % |
|---|---|---|---|
| 30–15 | 100 | 6–5 | 94 |
| 14–10 | 98 | 4 | 91 |
| 9–8 | 96 | 3.0–2.1 | 89 |
| 7 | 95 | 2.0–0.5 | 87 |

So **lowering the kV also lowers the filament** for a moment. From 30 to 4 kV at setting 200 it takes about 0.2 s. *[E: `kv_on`; F]*

A tungsten filament moves 1 count per 10 ms in both directions. LaB6 heats much more slowly: 0 to 200 takes about 45 s. *[F: 2BCC–2BF6; E: `lab6`]* LaB6 mode is chosen by message 7704 and is lost at reset.

## Filament monitor

Every 0.25 s with HT on, the board checks for filament current. It sends 6101 when current appears and 6100 when it disappears. **61FF means no current for about 1.5 s while the filament output is 128 or more.** It is sent once. HT stays on. The output is [smaller than the setting](5-expected-voltages.md#by-kv) below 15 kV: at 3 kV it takes a setting of 144. *[F: 2CAC, 3282–32A2; E: `open_fil`]*

With HT off nothing is checked.

## Filament test (61xx)

If the filament is below 128, the board heats it to 160, checks for current, and returns to the old setting. *[F: 33DA, 32BC–3322, 3348; E: `tests`]*

| Request | Good filament | Open filament | PC function that sends it *[D]* |
|---|---|---|---|
| 6180 | 4101 | 61FF | `sem_StartAGC` |
| 6190 | 4191 | 61FF | none found in 5.26 |
| 61A0 | 41A1 | 61FF | `sem_StartAFS` (automatic filament saturation *[I]*) |
| 61B0 | 41B1 | 61FF | `sem_StartAGA` (automatic gun alignment *[I]*) |

New filament settings are ignored during the test. If HT goes off while it heats, the test stays pending and finishes after the next HT ON. *[F: 2F22; E: `test_cut`]* In two other cases [it never finishes](3-troubleshooting.md#filament-setting-is-ignored).

## Collector voltage (message 69xx)

6901 selects the low collector voltage and 6900 the normal one. It works only in SEI and not in LV mode. After a reset it also needs one 4F80 first, because the board does not know the signal yet. *[F: 2B2C, F90F is 0 at reset]* The answer shows the state: 6904 = low, 6902 = normal. *[F: 2B0C–2B58; E: `collector`]*

The kV does not change it, and neither does HT OFF. The manual describes the setting. *[M: 224]*

## Bias

Two motors turn the bias resistors, coarse and fine. The board has a table for tungsten and one for LaB6, with a value for every kV.

- 1F02 (tungsten) or 1F0B (LaB6) stores the present bias for this kV and recalculates the values up to the next stored points. *[F: 1F3C, 20A8]*
- **Storing works only at 30, 25, 20, 15, 10, 5, 3.0, 2.5, 2.0, 1.5 and 1.0 kV.** At 2.0, 1.5 and 1.0 kV it also needs coarse = 0 and fine ≥ 12. Otherwise nothing is stored. *[F: 1FA8–1FC4; E: `store_bad`; M: 107]*
- **LaB6 fault:** values toward the next higher kV point get the wrong slope, because the tungsten table is used by mistake. *[F: 28AE, 28E2; E: `store`]*
- The board never checks that the motors reached their position.

## Load current

Measured every 20 ms, averaged over 16 samples, and sent as 62xx every 0.32 s if it changed by more than 2 counts. *[F: 3414–3512]* The PC multiplies the count by exactly 0.78125 µA, which is 200 µA for 256 counts. *[D: SEMMGR32 404FD9, constant at 4154A0]* The schematic gives 0.76 to 0.80 µA, so the two agree. *[C, from the [V1.18 page](../HT-V1.18/2-operation.md)]* 150 µA is count 192 (C0h). The PC compares whole µA, so it acts from count 194 (C2h, 151.6 µA). *[D: SEMMGR32 406503; E]*

**The board takes no action at any value.** *[E: `overload`]* The PC program does: *[D: SEMMGR32 4064F0–40654F, Jsm5000 4B745C–4B7475]*

1. It checks the value a short time after each report.
2. If it is above 150 µA, automatic gun control is not running, and `OVERCURRENT` in `semmgr.ini` is `ON` (the default), software 5.26 sends HT OFF. [4.04 waits for OK](README.md#what-acts-by-itself).
3. It shows "FILAMENT ABNORMAL." *[D: Jsm5000 5D0AA1, 5D3BD4]*

## When the PC or the bus goes silent

**The board does not react. There is no timeout.** HT is switched off in only two places in the program: the HT OFF message (2FEC) and loss of HT READY (2EBE). Neither depends on how long ago a message arrived. *[F: 1D7A and its callers, main loop 19F0–1A12]*

| Situation, with HT on | After 10 minutes |
|---|---|
| Bus running, no command from the PC | No output changed *[E: `pc_silent`]* |
| Bus stopped completely | No output changed *[E: `bus_silent`]* |
| Bus stopped in the middle of an HT OFF message | No output changed *[E: `bus_cut_frame`]* |
| No command from the PC, load current at the top of the scale | No output changed *[E: `silent_overload`]* |

What stays on: accelerating voltage, filament at its setting, detector 10 kV, photomultiplier, and the collector voltage as selected.

**What still switches HT off:**

- **Loss of HT READY**, at once, in all four cases. The filament goes to 0 too, except in the [filament fault](3-troubleshooting.md#filament-stays-at-maximum-after-ht-off).
- An HT OFF message. After the bus has stopped, it works only once the board has been logged in again. *[E: `silent_then_off`]*
- A reset of this board, or loss of power.

**Restarting the PC or FIS does not switch HT off.** After a restart of FIS alone the PC even [shows HT off while it is on](3-troubleshooting.md#pc-shows-ht-off-but-ht-may-be-on). Neither can reach the reset line of this board. *[S: 15, 49]* [What can reset this board](1-hardware.md#what-can-reset-this-board)

**Turning the key switch to START does.** It resets this board, FIS, EOS and EVAC together, and the LV board if fitted. HT goes off, and the filament output is set to 0 when the program starts again. *[S: 1, 6, 10, 12, 15, 44, 57; F: 1ADE–1BA0]* It also closes the vacuum valves and stops the pumps until EVAC switches them on again. *[S: 44, 45; [EVAC](../../FH-vacuum/EVAC-V2.01/1-hardware.md)]*

**The board has no overcurrent limit of its own.** The firmware only averages the load current and sends it. *[F: 347A–3512 are the only uses of the value]* On the drawings it goes only to the converter and TP7, not to anything that switches HT off. *[S: 13, 15, 16]* What remains in hardware is indirect: the limits of the regulators and the 2 A supply fuses. Neither is made to stop at 150 µA. *[S: 7, 14; I]*
