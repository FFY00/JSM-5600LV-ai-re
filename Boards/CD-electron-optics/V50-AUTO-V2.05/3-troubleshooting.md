# Troubleshooting

**The scan drive (±48 V), PMT and EHT supplies carry dangerous voltages.** Everything on board CD named here is low voltage.

## Start here

1. **Does the normal picture work, with manual focus, contrast and magnification?** If not, start with [EOS](../EOS-V1.34/3-troubleshooting.md), HT and EVAC. The V50 has no part in the normal picture.
2. **Look at LD2 (orange) on board CD.** Blinking: the V50 runs and the bus is working. Dark or steady: see [the V50 is dead](#the-v50-is-dead).
3. **Record the RS485 bus** (CD3 pins 2 and 3, 9600 baud, 8N1) while starting the function, and use the table below.

**Only a beep, and nothing on the bus?** The PC is still [waiting for an earlier function](2-auto-functions.md#what-the-pc-does).

| On the bus after 5301 (focus) | Meaning |
|---|---|
| Nothing | The V50 did not get the message, or it is hung |
| 5D01, 5D00, 5302, but **no 5304** | Skipped. HT off, kV change not finished, line scan active, or no answer from EOS |
| 5D01, 5D04, 5304, and 5302 within a few ms | Signal not supported. Choose SEI |
| 5D01, 5D04, 5304, then nothing for over a minute | **Hung.** See [the V50 hangs](#the-v50-hangs) |
| 5304, several seconds, 5302, but a bad picture | It ran. See [bad results](#it-runs-but-the-result-is-bad) |

The same goes for 5201 (contrast), 5401 (stigmator) and 41x1 (gun). For the gun, no 41x1 at all means that the HT board found no filament current. It then sends 61FF. *[E: `ht_off`, `bus_refused`, `signal_05`, `no_sampling_end`]*

## The V50 is dead

The FIS CPU does not start the bus without it, so the PC cannot connect to any part of the microscope. *[[FIS V3.14](../../NP-image-memory/FIS-V3.14/3-troubleshooting.md#find-the-board-that-stops-the-bus)]*

| Check | Expect |
|---|---|
| CD10 pin 4 | +5 V |
| X2 output | 19.6608 MHz |
| U76, reset to U14 | Goes inactive after power-on. Check that CD2 and CD14 are not holding reset |
| U22 and U23 | Seated, and **not swapped**. Swapped chips give nonsense and the program cannot start |
| U3 (RS485) | The FIS CPU sends `FB 21`. The V50 answers `21`. FIS V3.14 asks this board first |

*[S: sheet 21; E: `hung_blocks_bus` shows the log-in]*. After 21 answers, FIS goes on to 22 (EOS), so if `FB 22` follows, this board is good.

## The V50 hangs

**Signs:** the function never ends. EOS controls (focus, magnification, contrast) stop working. After a while the PC loses the other boards too. LD2 may keep blinking, because the serial interrupts still run.

**Cause:** the program waits for AUTO_OFF, which says that sampling is finished. There is no time limit. *[F: E0762; E: `no_sampling_end`]* The main loop also samples the Z sensor, so with this fault **it hangs at power-up**. It still logs in on the bus, so the bus starts, runs for about 40 messages and then stops working. *[F: E00A6, EA48A; E: `no_sampling_at_start`]*

**To recover:** power-cycle the electronics. Restarting only the PC program does not reset the V50 (I), and EOS waits for 5D00 or a reset. **Restart the JEOL software too,** because it still [waits for the end of the function](2-auto-functions.md#what-the-pc-does) (I).

| Check, board CD | Expect during sampling |
|---|---|
| U14 INTP5 | A pulse at the end of each pass |
| TOUT2 of U14 (2S_CLK) | Sample clock, 4.9152 MHz divided by 28 to 140 hex |
| TP11, TP13 | The scan curve, about 60 passes per second or fewer |
| U31, U38, U49 (GALs), counters U45, U46 | They make the clock and the stop signal |

*[S: sheets 21–23; [GALs](../GALs/README.md)]*

**Why the rest fails too:** the V50 stores every message on the bus, also those for others. In the emulator, it took about 40 short messages and answered F9 (refused) to every one after that. A refused message is repeated at the next turn, without end. *[E: `hung_blocks_bus`; with all other boards on a simulated bus: [bus pages](../../../Communication/inter-board-bus/4-versions.md)]*

## It runs, but the result is bad

| Symptom | Likely cause | Check |
|---|---|---|
| Focus and stigmator are wrong every time, contrast works | Video reference missing or wrong. It is lost at power-off | Look for 1E06 or 1E13 on the bus after start-up, and the answer 1E87 01xx. See finding 6 in the [README](README.md) |
| Everything is wrong, normal picture good | Video path to the V50, or the scan pattern | CD TP1 and TP2 must show video. TP11 and TP13 must show the pattern. Cables CD11–DH13 and CD13–CH11 |
| Focus runs to one end, or a random value | No detail in the picture: flat sample, wrong place, magnification too low, too noisy | Try a sharp edge or gold on carbon at ×5000. **The program does not report this** *[E: `black`]* |
| First focus after power-up is good, later ones are slow | Z sensor reading wrong, so it always does the full search | 3Fxx on the bus. CD TP3 |
| Stigmator gets worse than the manual setting | It starts from its table, not your setting, and only moves ±A0 | Set 1F06 table through the PC's calibration, or correct by hand |
| Stigmator jumps to an extreme value | Perfectly constant video, for example CD11 unplugged. The program then sends an uninitialised value | CD TP2. Set the stigmators by hand afterwards *[F: E763A; E: `asd_no_signal`]* |
| Brightness runs to its end, focus fails and gun alignment goes to a dark corner | The picture is inverted while SEI is selected | 5C00 on the bus. Send 5C01, or select SEI again in the PC. [Why](1-hardware.md#direction-of-the-video-signal) *[E: `inverted`]* |
| Only gun alignment goes to a dark corner | An inverted backscatter picture is selected | Select SEI, then repeat it. [Why](1-hardware.md#direction-of-the-video-signal) |
| Contrast goes to maximum | No signal from the detector | PMT voltage at DH TP2, detector, beam |
| **Gun alignment only changes the filament** | The PC sent 3E01, because `sem.ini` names another model | `Type` in `sem.ini`, [details](2-auto-functions.md#the-model-name-in-the-pc-decides). 3E00 or 3E01 on the bus at start-up |
| Gun alignment does not start | Filament open or cold. HT sends 61FF | [HT filament test](../../BJ-high-voltage/HT-V1.21/2-operation.md#filament-test-61xx) |
| Low vacuum detector black after ACB | Relay bit is off until HT reports 4004 | DH address A0 bit 6, BC and BD |
| Works in SEI, does nothing for another detector | Signal not supported | [Table](2-auto-functions.md#which-signals-are-supported) |
| Works in high vacuum, not in low vacuum | A different focus method is used | Compare with 4402 and 4404 on the bus |
| Gun alignment makes the picture darker or black | No beam or no video while it ran. It still stores the result | Restore the old alignment by hand. Check emission first *[E: `gun_no_beam`]* |
| Gun alignment changes nothing, although 84 to 87 are on the bus | The gun alignment circuit on board CE, or the wrong lens board (PK02137 has no such circuit) | Filipe has PP02132-2, which has it. Measure as in [EOS](../EOS-V1.34/1-hardware.md#lenses-board-ce-group-0-sheets-2831-or-2427) |
| Good at one kV only | Table entries per kV | The PC calibration |
| No automatic focus after a kV change, 5F02 without 5F04 | The beam was still blanked, 4702 came more than 2.5 s after 80xx | Time between 80xx and 4702 on the bus *[F: EF6F6; E: `after_kv_blanked`]* |

**Look at the last search.** This version can send the curve of its last focus, stigmator and contrast search. It shows whether the program saw a clear peak. See [search curves](4-firmware.md#search-curves).

**Automatic functions bad, but U65 and U75 suspected?** See the fault table in [CD-U65](../U65/README.md#what-a-fault-would-look-like).

## Before gun alignment

- **The full alignment goes to 30 kV,** unless 6A01 was sent. Do not start it if the sample, vacuum or gun should not see 30 kV. [Which kV it uses](2-auto-functions.md#which-kv-it-uses)
- It sets the filament to C8 and lowers it to 6C. What current that means depends on the HT board. See [HT](../../BJ-high-voltage/HT-V1.21/README.md) for a separate HT fault that can drive the filament to its maximum.
- Write down the old tilt, shift and filament values first. Nothing restores them after a bad run.

## Firmware faults

| Fault | Effect | Where |
|---|---|---|
| No time limit while waiting for the end of sampling | Hang, then a blocked bus | E0762 callers |
| No failure message | The PC says "finished" after a skipped or failed run | E0A6E, E0AE6, E0B60 |
| Score 0 at all 36 stigmator points | Uninitialised values go to the stigmators | E763A |
| Wait loops drop messages | Any message that arrives while waiting for 5D04 or 5D02 is read and thrown away | E08D8, E0942 |
| **A message can get lost** | If several boards refuse it at the same moment, their answers collide. This version takes that as "accepted". V1.24 repeated. A lost xx02 would leave the PC waiting (I) | F94E0; E: `refused` |
| Sending retries for ever when the queue is full | Hang if the bus stops at the wrong moment | E0846 and others; E: `no_bus` |
| A comparison treats −1 as a large number | The widest focus search is never used when the Z sensor is out of range. Harmless | EBB97 |
| Video reference starts at 0 | Bad focus if the PC skips the calibration | E2286 |

A "finished" from this board proves only that the program came to its end.
