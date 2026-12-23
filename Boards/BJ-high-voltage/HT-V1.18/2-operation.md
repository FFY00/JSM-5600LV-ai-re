# Operation

What the firmware does, in order. Source marks are explained in the [README](README.md#how-far-to-trust-each-statement). Times come from the emulator runs in [listings/emulator-timelines.txt](listings/emulator-timelines.txt).

> **⚠** The voltages described here are lethal. See [the warning in the README](README.md).

## At power-on or reset

HT, ACC, detector and PMT off, filament 0, SEI, kV setting 30 kV, both bias DACs 9A. *[F: 1ADA–1B96]* The board then waits for its turn on the RS485 bus. Before the program's first write, the bias commands are random, so [the bias motors may move for a moment](../HT-V1.21/2-operation.md#the-bias-motors-may-move-for-a-moment-at-power-on). Same in this version. *[S: 16; E; I]*

**A reset during operation switches HT off.** The outputs return to the off state, and the board does not remember that HT was on. *[F: 1AFC–1B1A, 1B2C]* The filament output is set to 0 too, when the program starts again. *[F: 1B7C–1B82]* Only the key switch in START, or power, [resets the board](../HT-V1.21/1-hardware.md#what-can-reset-this-board). **Restarting the PC does not.**

## HT on (message 4001)

| Time | Action |
|---|---|
| 0 | HT READY is checked. **If it is missing, nothing happens and no answer is sent** |
| 0 | HT-ON, ACC-ON, PMT-ON. COLL low if kV ≤ 8. Answer 4004 |
| 0 | Filament starts to ramp up, 1 count per 10 ms |
| 0.12 s | DET-ON |
| Setting × 10 ms | Filament setting reached, 81xx sent |

*[F: 1DA2, 2B2A, 342A; E: `on`]* A tungsten filament at setting 200 takes 2.0 s.

## HT off (message 4000, or HT READY lost)

All outputs go off and the filament DAC goes to 0 at once. The board sends 4002 and 6100. After a loss of HT READY it sends 4002 twice. *[F: 1E10–1E7C, 2E7C–2E84; E: `ready_lost`]*

HT READY is read in the main loop without any filter, so a very short drop is enough. HT does not come back by itself.

The accelerating voltage DAC and the bias are not changed.

**Exception:** if the filament was ramping down at that moment, its DAC ends at 255, not 0, and stays there. See [filament stays at maximum](3-troubleshooting.md#filament-stays-at-maximum-after-ht-off).

## Changing the kV (messages 00xx, then 6000)

00xx only stores the setting. 6000 starts the change, with HT on or off: *[F: 1BAC–1CF4; E: `kv_on`]*

| Time after 6000 | Action |
|---|---|
| 0 | Both bias DACs to FF |
| 1.5 s | New ACC DAC value and relays. Sends 80xx. The filament is scaled for the new kV |
| 2.0 s | Bias from the table for this kV. Sends 82xx and 83xx |

HT stays on all the time. During the first 1.5 s the old voltage is still present.

**Wait 3 s between two kV choices.** If the second arrives 1.5 to 2.0 s after the first, the old voltage stays and only the bias of the new kV is used, until the next kV choice. No 80xx is sent. *[F: 1C5A–1CF0; E: `--kvsweep`, `pc_kv_old`]* With FIS V1.32, as on this machine, nothing repeats the command. [Details](../HT-V1.21/4-firmware.md#second-kv-command-ignored-for-half-a-second)

Relays by kV: *[F: 1D08]*

| kV | Range | Transformer | Collector (HT on) |
|---|---|---|---|
| 9 to 30 | high | parallel | normal |
| 4 to 8 | high | parallel | low |
| 1.0 to 3.0 | low | parallel | low |
| 0.5 to 0.9 | low | series | low |

## Filament (message 01xx)

The setting (0 to 255) is multiplied by a percentage that depends on the kV: *[F: table 346E, 2B4A–2B66]*

| kV | % | kV | % |
|---|---|---|---|
| 30–15 | 100 | 6–5 | 94 |
| 14–10 | 98 | 4 | 91 |
| 9–8 | 96 | 3.0–2.1 | 89 |
| 7 | 95 | 2.0–0.5 | 87 |

Ramp speed: *[F: 2B90–2BB4; E: `lab6`]*

| | Per count | 0 to 200 |
|---|---|---|
| Tungsten, up or down | 10 ms | 2.0 s |
| LaB6 up, 0–63 | 20 ms | |
| LaB6 up, 64–127 | 121 ms | |
| LaB6 up, 128–255 | 505 ms | 45 s in total |
| LaB6 down | 10 ms | |

LaB6 mode is chosen by 7704, tungsten by 7702. The mode returns to tungsten at reset. *[F: 3026, 3016, 1B3C]* So if the PC does not send 7704 after a reset, a LaB6 filament is heated at the fast tungsten rate. *[I]*

## Filament monitor and test

Every 0.25 s with HT on, the board checks for filament current: *[F: 344A–3456, 2C6A, 31E6]*

- 6101 when current appears, 6100 when it disappears.
- **61FF once, if there is no current for 1.5 s while the filament DAC is 128 or more.** HT stays on. Below 128 a broken filament gives only 6100. The DAC value is smaller than the setting below 15 kV: at 3 kV it takes [a setting of 144](../HT-V1.21/3-troubleshooting.md#a-broken-filament-is-not-reported).

**Filament test (6180).** The board heats the filament to 160 if it is below 128, waits for the monitor, returns to the old setting, and answers 4101 (good) or 61FF (open). It took 3.8 s from a setting of 50. *[F: 3332, 31E6, 32C0; E: `test_ok`, `test_open`]* The PC function that sends it is called `sem_StartAGC`, so it is part of automatic gun control. *[D]*

If HT is switched off while the filament heats up, the test stays pending. New filament settings are then ignored, and the test finishes only after the next HT ON. In two other cases [it never finishes](3-troubleshooting.md#filament-setting-is-ignored). *[F: 2EE4; E: `test_cut`]*

## Bias

Two motors turn the bias resistors, coarse and fine. The board holds one table each for tungsten and LaB6, with a coarse and a fine value for every kV. *[F: 1CA2–1CDE]*

- 02xx, 03xx set them directly. 2200/2201 and 2300/2301 step them down or up.
- 1F02 (tungsten) or 1F0B (LaB6) stores the present values for this kV and recalculates the values up to the next stored points on both sides.
- **Storing works only at 30, 25, 20, 15, 10, 5, 3.0, 2.5, 2.0, 1.5 and 1.0 kV.** At 2.0, 1.5 and 1.0 kV it also needs coarse = 0 and fine ≥ 16. Otherwise the answer contains FFxx and nothing is stored. *[F: 1FB0–1FFE; E: `store_bad`]* The manual lists the same kV points. *[M: 3-41]*
- **LaB6 fault:** the values between the stored point and the next higher kV point are calculated with the wrong slope, because the tungsten table is used for one end. After storing 40 at 20 kV, 21 kV became 69 where a straight line gives about 53 (all hex). *[F: 28EC, 2920; E: `store`]*

## Load current

Measured every 20 ms, averaged over 16 samples and sent as 62xx every 0.32 s if it changed by more than 2 counts. *[F: 3396–3420]* The PC program (version 5.26) multiplies the count by exactly 0.78125 µA, which is 200 µA for 256 counts. *[D: SEMMGR32 404FD9, constant at 4154A0]* From the schematic I calculate 0.76 to 0.80 µA, so the two agree. *[C]*

| LC | Count (hex) |
|---|---|
| 40 µA | 33 |
| 85 µA | 6D |
| 150 µA, limit in the manual | C0 |
| about 191 µA, highest value possible | F5 |

The value includes the current through the 1000 MΩ feedback divider, about 1 µA per kV. *[I]* **The firmware takes no action at any load current.** *[E: `overload`]* The PC program does, see [finding 5](README.md#key-findings).
