# Troubleshooting

**The scan drive (±48 V), PMT and EHT supplies carry dangerous voltages.** Everything on board CD named here is low voltage.

## Start here

1. **Does the normal picture work, with manual focus, contrast and magnification?** If not, start with [EOS](../EOS-V1.34/3-troubleshooting.md), HT and EVAC. The V50 has no part in the normal picture.
2. **Look at LD2 (orange) on board CD.** Blinking: the V50 runs and the bus is working. Dark or steady: see [the V50 is dead](#the-v50-is-dead).
3. **Look at TP11 and TP13 on board CD with no function running.** Expect three bursts, repeated about five times per second: 480, 38 and 60 Hz on TP13, 240, 29 and 45 Hz on TP11. No bursts: the program [hangs](#the-v50-hangs), even if LD2 still blinks. *[E: `idle`; C]*
4. **Record the RS485 bus** (CD3 pins 2 and 3, 9600 baud, 8N1) while starting the function, and use the table below.

**Only a beep, and nothing on the bus?** The PC is still [waiting for an earlier function](2-auto-functions.md#what-the-pc-does).

| On the bus after 5301 (focus) | Meaning |
|---|---|
| Nothing | The V50 did not get the message, or it is hung |
| 5D01, 5D00, 5302, but **no 5304** | Skipped. HT off, kV change not finished, line scan active, or no answer from EOS |
| 5D01, 5D04, 5304, and 5302 within a few ms | Signal not supported. Choose SEI |
| 5D01, 5D04, 5304, then nothing for over two minutes | **Hung.** See [the V50 hangs](#the-v50-hangs) |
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

**Cause:** the program waits for AUTO_OFF, which says that sampling is finished. There is no time limit. *[F: E0762; E: `no_sampling_end`]* The main loop also samples the Z sensor and the picture, so with this fault **it hangs at power-up**. It still logs in on the bus, so the bus starts, runs for about 40 messages and then stops working. *[F: E00A6, EA48A; E: `no_sampling_at_start`]*

**To recover:** power-cycle the electronics. Restarting only the PC program does not reset the V50 (I), and EOS waits for 5D00 or a reset. **Restart the JEOL software too,** because it still [waits for the end of the function](2-auto-functions.md#what-the-pc-does) (I).

| Check, board CD | Expect during sampling |
|---|---|
| U14 INTP5 | A pulse at the end of each pass |
| TOUT2 of U14 (2S_CLK) | Sample clock, 4.9152 MHz divided by 28 to 140 hex |
| TP11, TP13 | Three bursts about five times per second, also without a function. **None while it hangs** |
| U31, U38, U49 (GALs), counters U45, U46 | They make the clock and the stop signal |

*[S: sheets 21–23; [GALs](../GALs/README.md)]*

**Why the rest fails too:** the V50 stores every message on the bus, also those for others. In the emulator, it took about 40 short messages and answered F9 (refused) to every one after that. A refused message is repeated at the next turn, without end. *[E: `hung_blocks_bus`; with all other boards on a simulated bus: [bus pages](../../../Communication/inter-board-bus/4-versions.md)]*

## It runs, but the result is bad

**One wrong chip on the scan pattern does not explain a total failure.** In the emulator all functions still worked on a normal sample with U65 or U75 erased or swapped, with half the video level, and with one dead bit in the A/D converter. Only a missing scan or missing video broke them. *[E: `faults`]*

| Symptom | Likely cause | Check |
|---|---|---|
| Focus and stigmator are wrong every time, contrast works | Video reference missing or wrong. It is lost at power-off | Look for 1E06 or 1E13 on the bus after start-up, and the answer 1E87 01xx. See finding 6 in the [README](README.md) |
| Everything is wrong, normal picture good | Video path to the V50, or the scan pattern | CD TP1 and TP2 must show video. TP11 and TP13 must show the pattern. Cables CD11–DH13 and CD13–CH11. [The video must be on pin 2 of CD11](1-hardware.md#connectors-on-cd-that-matter-here) |
| **Z shows 0, or never changes, and focus, contrast and stigmator all leave a bad picture.** The normal picture is good | **A/D converter U58 (MP8775) dead.** One chip reads both the video and the height | TP2 shows video and TP3 follows the height, but 3Fxx stays the same: U58, its clock or its reference. A dead height sensor alone does not spoil contrast. **The program does not refuse and reports "finished"** *[E: `dead_converter`]*. It happened on a JSM-5610LV, and a new chip cured it: [report](../../../Research/automatic-functions.md#owner-reports), [replacement](../../../Research/fis-and-imaging.md#picture-converter-mp8775) |
| Focus runs to one end, or a random value | No detail in the picture: flat sample, wrong place, magnification too low, too noisy | Try a sharp edge or gold on carbon at ×5000. **The program does not report this** *[E: `black`]* |
| **Focus is always slow, but right** | The full search runs every time, because the height reading changes or does not fit the lens. One step (0.32 mm) is enough | Leave the stage alone and watch 3Fxx on the bus. It must stay the same, and be within 5 mm of 1F00 (0.1 mm). CD TP3 must be steady: one step is 1/256 of the A/D range. Suspect the Z sensor, its cable CD12, or wrong 1E05 values *[E: `focus_levels`, `sensor_mismatch`]* |
| Focus fails only at very high magnification | The peak is narrower than one step of the search | Focus at ×2,000 to ×10,000 first. On a very noisy picture even the second focus can miss at ×185,000, but not at ×5,800 (E) *[E: `magnifications`]* |
| Stigmator run ruins a good picture, focus also off | Stigmator is combined with focus (55xx bit 10, `[ASD] AFD=ON`) and the stigmator table was not loaded | Look for 1F06 on the bus after start-up. Switch the combination off *[E: `stig_with_focus`]* |
| Nothing happens before a photo, only 5E04 and 5E02 | Bits 01 and 02 of 55xx are 0 | Settings `[PHOTO] AFD` and `ACB`, and the last 55xx on the bus *[E: `photo_chain`]* |
| **Stigmators jump to an end (FFF or 000) when focus runs, and every focus misses** | After the stigmator table (1F06), 8A00 and 8B00 came before the first lens report 8900, or not at all | **Turn the focus a little first, then move both stigmators, then run focus.** Moving only the stigmators does not help. Or restart the JEOL software. On the bus: 1F06, then 8900, then 8A00 and 8B00 *[E: `stig_follows`]* |
| Focus far off every time, first one after power-up right | Height sensor gives a wrong distance. **If 3Fxx is always 05, its ground wire is open** (CD12 pin 3 at 2 V) | Compare 3Fxx with the real distance. Up to 3 mm of difference does no harm *[E: `distances_and_kv`, `sensor_error`]* |
| The same, but right between ×2,000 and ×70,000 | **Height sensor dead** or disconnected | CD12 pin 3 is 0 V, TP3 about +1.0 V. [All voltages](2-auto-functions.md#the-height-sensor-is-a-potentiometer). Until it is repaired, focus between ×2,000 and ×70,000 *[E: `dead_sensor`]* |
| **First focus after power-up is far off, the second is right** | Noise stopped the first, wide search too early | Normal for this program. Focus twice, or use a slower beam or more contrast *[E: `first_focus`]* |
| Focus also changes contrast and brightness | Contrast is below 4C0 (strong beam), or the average is far from the target | Normal. Use a smaller spot size |
| Stigmator gives a different result each time, or fails at high magnification | Focus slightly off, or the peak is narrower than one step of the search | Focus first, then run the stigmator at about ×1,000, and do the last correction by hand *[E: `stig_magnifications`]* |
| Stigmator makes a good picture slightly worse | It never tries the table value itself, only 20 beside it | Normal for this program. Correct by hand *[E: `stig_grid`]* |
| **Stigmator is far off, always in the same way** | The right setting is more than A0 from the table | The 1F06 messages at start-up, or `stigma.ini` on the PC. [Values of 2002](2-auto-functions.md#the-table-of-2002) *[E: `stig_2002`]* |
| Focus and stigmator never agree | Focus settles on one line focus when the stigmators are wrong | Do focus, stigmator, focus *[E: `focus_before_stigmator`]* |
| Automatic functions are wrong after a change of kV, detector or magnification | The change came while a function was running and was lost | Change that setting once more *[E: `lost_state`]* |
| **The board carries out functions, but its answers on the bus are wrong, repeated or empty** | The send queue broke (only in Scan 1 or during the service functions 1E07 and wobble) | Usually it clears within some seconds. If not, or if it comes back within minutes with View or Scan 2 to 4: suspect the RAM or the RS485 driver *[E: `send_race`, `auto_stuck.py`; I: parts]* |
| **⚠ The whole bus stops during or after an automatic function or a Z move of the stage, in Scan 1 or during the stigmator wobble. Node 21 sends only `F1 00`, or one message without an end** | The send queue is stuck. **HT OFF from the PC does not work** | **Key to START.** Then use View or Scan 2 to 4 for the automatic functions, and keep the stage still during the wobble. [Why](4-firmware.md#a-broken-queue-can-stop-the-bus-and-with-it-ht-off-from-the-pc) *[E: `auto_stuck.py`]* |
| All distances (3Fxx) are wrong after a Z sensor calibration | 1E14 1401 was run with the stage not at 20 mm. It then stores offset 00 without an error | The answer: 1E85 0000 means it failed. Put the stage at 20 mm and repeat *[E: `z_wrong_place`]* |
| **Bias adjustment ends at FF / FF** | The wanted load current was never seen. It is reported like a normal result. **On the way the bias goes down to 00 / 00, the lowest setting.** With a faulty current reading (62xx missing or always 0) the real current can then be very high for a moment (I) | Before 1E10, change the bias by hand and see that 62xx follows. Stop the search with 1E11 if 62xx stays at 0 *[E: `bias_no_current`]* |
| Picture turns brighter, load current too high after a bias adjustment | 1E10 only lowers the bias. It accepts any current above the target | Compare 62xx with wanted µA × 1.28. Set the bias by hand *[E: `bias`]* |
| Stigmator jumps to an extreme value | Perfectly constant video, for example CD11 unplugged. The program then sends an uninitialised value | CD TP2. Set the stigmators by hand afterwards *[F: E763A; E: `asd_no_signal`]* |
| Brightness runs to its end, focus fails and gun alignment goes to a dark corner | The picture is inverted while SEI is selected | 5C00 on the bus. Send 5C01, or select SEI again in the PC. [Why](1-hardware.md#direction-of-the-video-signal) *[E: `inverted`]* |
| **Contrast on COMPO or SHADOW takes about a minute** and looks like a hang | There is no picture: no beam, wrong polarity, or detector or DH faulty. The program corrects the brightness again at each of 108 gain steps. It then reports success, gain F40 | Wait two minutes before you suspect a real hang (56 to 87 s in the emulator, and the real board is probably slower). Then try SEI: if that works, look at the backscatter detector and its cable. V1.24 needs 4 s *[E: `flat_picture`]* |
| Only gun alignment goes to a dark corner | An inverted backscatter picture is selected | Select SEI, then repeat it. [Why](1-hardware.md#direction-of-the-video-signal) |
| Contrast **and** brightness go to maximum (above FD0), ACB takes over 6 s | No video at the converter: the signal is constant | CD TP2 during ACB. Then CD11 pin 2, DH13. Normal: about 2 s *[E: `faults`]* |
| Contrast goes high, brightness does not | Weak signal, or a sample without detail | PMT voltage at DH TP2, detector, beam *[E: `acb_samples`]* |
| Automatic functions wrong, normal picture and TP11, TP13 good | The V50 has other scan values than EOS: a table (1E00 to 1E03, 1E08 to 1E0B, 1F03) or the magnification did not reach it, for example because a function was running | Change the magnification once. If that does not help, restart the PC software, which sends the tables again (I). [Why](1-hardware.md#the-shared-bus-to-the-other-boards-sheets-20-and-21) *[E: `raster`]* |
| Focus and stigmator wrong, contrast right but higher than usual | The beam does not follow the scan pattern | TP11 and TP13, cable CD13–CH11, AUTO bit on CH *[E: `faults`]* |
| **Gun alignment only changes the filament** | The PC sent 3E01, because `sem.ini` names another model | `Type` in `sem.ini`, [details](2-auto-functions.md#the-model-name-in-the-pc-decides). 3E00 or 3E01 on the bus at start-up |
| Gun alignment does not start | Filament open or cold. HT sends 61FF | [HT filament test](../../BJ-high-voltage/HT-V1.21/2-operation.md#filament-test-61xx) |
| Low vacuum detector stays black after ACB | HT off: then ACB does nothing. Otherwise no signal arrives at input AUX of board DH | HT off: 5202 comes without 5204. HT on: cable at DH16, then the detector and its supply. The order of detector and HT ON does not matter *[E: tried by hand; [EOS](../EOS-V1.34/3-troubleshooting.md)]* |
| Works in SEI, does nothing for another detector | Signal not supported | [Table](2-auto-functions.md#which-signals-are-supported) |
| Works in high vacuum, not in low vacuum | Not the vacuum mode itself: 4402 and 4404 change nothing in this program. The picture is weaker or noisier, or another detector is selected | Compare contrast and noise in both modes with the same detector. Then as for a weak or noisy picture *[F: F1B40, F1CCE; E: tried by hand, same steps in both modes]* |
| **Shift ends at exactly 70 or 9F** | The search only covers 70 to 9F, the right value is outside | Set shift by hand. Check the mechanical gun alignment. In 2002 Filipe's shift Y was 70 *[E: `gun_positions`; D]* |
| **Filament very high (C4) after an automatic filament setting** | Gun badly aligned, so the picture was darker at the top of the search than at a lower setting *[E: `false_peak`, with an invented curve]* | Turn the filament down by hand. Align tilt and shift, then repeat |
| Filament or alignment is strange after a stopped alignment | Nothing is restored after 5B01 | Set filament, tilt and shift by hand. **The filament may be at C8** *[E: `gun_stop`]* |
| Gun alignment makes the picture darker or black | No beam or no video while it ran. It still stores the result | Restore the old alignment by hand. Check emission first *[E: `gun_no_beam`]* |
| Gun alignment changes nothing, although 84 to 87 are on the bus | The gun alignment circuit on board CE, or a lens board without it | Look for CE4 and the 2.2 Ω resistors R20, R30, R40, R50. The board number is no proof. Filipe's board has them. Measure as in [EOS](../EOS-V1.34/1-hardware.md#lenses-board-ce-group-0-sheets-2831-or-2427) |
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
| Wait loops drop messages | Any message that arrives during a function is read and thrown away when the bus is handed back, also HT, kV and detector changes *[E: `lost_state`]* | E08D8, E0942 |
| **A message can get lost** | If several boards refuse it at the same moment, their answers collide. This version takes that as "accepted". V1.24 repeated. A lost xx02 would leave the PC waiting (I) | F94E0; E: `refused` |
| **The send queue is not locked against the timer** | Wrong, old or empty messages for some seconds. **In Scan 1 about half of these cases can block the bus for good, and then HT OFF from the PC fails.** Rare: about 1 in 10,000 automatic functions in Scan 1, if the reports contain FF or FE. In the other scans only during the stigmator wobble. [Details](4-firmware.md#interrupts-and-the-send-queue) *[E: `send_race`, `auto_stuck.py`; C]* | F9070 |
| Sending retries for ever when the queue is full | Hang if the bus stops at the wrong moment | E0846 and others; E: `no_bus` |
| A comparison treats −1 as a large number | When the Z sensor gives no distance, the wide search should run, but the normal one runs around the setting for 0 mm. **Focus then misses below ×2,000 and from ×70,000 up** *[E: `dead_sensor`]* | EBB97 |
| Video reference starts at 0 | Bad focus if the PC skips the calibration | E2286 |
| Five falling scores stop the wide search | The first focus on a noisy picture can end far off *[E: `first_focus`]* | E2CBE |
| The stigmator grid leaves out its centre | A perfect setting becomes 20 worse | E791A |
| Third tilt grid scaled by 2 instead of 8 | None, the lines after it repair it | E8924 |
| The stigmator table starts with zeros, not 800 | Stigmators go to an end if focus runs with the stigmator, or before EOS reported them *[E: `stig_with_focus`, `stig_follows`]* | EF5EC, EF646 |
| Stop of the gun alignment restores nothing | Filament can stay at C8 *[E: `gun_stop`]* | E95E6 |
| Own copy of the scan rotation is wrong for a negative step (3400 with −10 at 0° gives 370°), and its four factors only change from 271° to 360° | None. Nothing in the program reads them, and the board never writes the rotation outputs *[F; E: tried by hand]* | F74B2 |
| 1E14 1401 does not check the stage position | Offset 00 is stored *[E: `z_wrong_place`]* | F24F4 |
| An empty read clears 33 words instead of 32 | None. The word after the buffer becomes 0, the start of `sweep_table` or `curve_contrast_1`, and that word is never read before it is written again *[F; E: tried by hand]* | F9A5E |
| 1E14 3001 looks in an empty list | It never corrects anything | F266A |
| 1E10 has no start value for other kV codes | Random start value *[E: `bias`]* | F2F9C |

A "finished" from this board proves only that the program came to its end.
