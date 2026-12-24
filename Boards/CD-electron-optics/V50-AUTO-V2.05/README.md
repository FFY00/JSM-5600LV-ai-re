# V50-AUTO V2.05 knowledge base (automatic functions, CD board, U22 and U23)

**This is the version in Filipe's microscope.** What the second processor on the EOS I/O board does, how it can fail, and what to measure. It runs automatic focus (AFD), stigmator (ASD), contrast and brightness (ACB) and electron gun alignment. It does this by scanning the beam itself, sampling the picture, and changing lens and video settings until the picture is best.

**Automatic function does nothing, gives a bad result, or the microscope stops responding? Go to [3-troubleshooting.md](3-troubleshooting.md).** The older version is in [V50-AUTO-V1.24](../V50-AUTO-V1.24/README.md), the differences in [5-changes-from-v1.24.md](5-changes-from-v1.24.md).

| File | Contents |
|---|---|
| [1-hardware.md](1-hardware.md) | Pins, memory, ports, video input, the boards it drives, connectors, test points |
| [2-auto-functions.md](2-auto-functions.md) | What each automatic function does, step by step, with ranges and times |
| [3-troubleshooting.md](3-troubleshooting.md) | Symptoms, failure modes, how to tell this board from others |
| [4-firmware.md](4-firmware.md) | RS485 messages, memory map, routines, how to run the tools |
| [5-changes-from-v1.24.md](5-changes-from-v1.24.md) | What is new, what was fixed, what got worse, swapping the chips |
| [6-algorithms.md](6-algorithms.md) | Every search as an algorithm, with all limits and constants, and what it does in difficult cases |
| [listings/](listings/) | Disassembly, pseudo-C, [all routines](listings/routines.tsv) and [variables](listings/variables.tsv) explained, the [expected objective setting](listings/expected-objective.tsv) for every kV and distance, emulator output |
| [tools/](tools/) | Names for the disassembler, board model and test scenarios |

## The dump

One program split over two EPROMs, labelled TR0105-002, version 2.05: [U22](../../../Firmware/FFY00/CD/V50-AUTO-CD-U22-V2.05-TR0105-002.bin) holds the even bytes and [U23](../../../Firmware/FFY00/CD/V50-AUTO-CD-U23-V2.05-TR0105-002.bin) the odd bytes. From Filipe's board, one read each.

- **Complete and usable.** 64 KB each, all address lines good, and the whole program disassembles and runs.
- **Bit D5 is stuck at 1 in the first 37 bytes of U23.** It garbles only a text (`19 aPr 2002`, `JsM-5610`). The code starts after it.
- **It really is 2.05.** The text says `Version  2.03`, 19 APR 2002, but a version request is answered with `EF21 0200 0502 0805`: 2.05, 2002-08-05. The text was not updated. *[F: ECDBA; E: `version`; the split into version and date is I]*

## Key findings

1. **The model name in the PC can switch off gun alignment.** If `sem.ini` says JSM-5610, 5510 or 5500, every gun alignment command adjusts only the filament, and still reports "finished". The 5.26 disc installs JSM-5610. *[F: E9D50; E: `gun_model_5610`; D]* [Details](2-auto-functions.md#the-model-name-in-the-pc-decides)
2. **No automatic function ever reports a failure.** "Finished" is sent in every case: HT off, no answer from EOS, a signal that is not supported, or a picture without detail. *[F: E0A6E, E0AE6, E0B60; E: `ht_off`, `bus_refused`, `signal_05`, `black`]*
3. **The "started" message tells the difference.** If xx02 comes without xx04 before it, the function was skipped. *[F: E09AC; E: `ht_off`, `bus_refused`]*
4. **The program can show its last search.** 6E08, 6E09 and 6E0A return the focus, stigmator and contrast curves. That tells a bad picture from a bad board. *[F: ECD34; E: `curves`]* [How](4-firmware.md#search-curves)
5. **If sampling never finishes, the program hangs for ever.** It waits for the AUTO_OFF signal with no time limit. During a function, EOS then stays switched off its own outputs, so focus, magnification and contrast stop responding too. With this fault at power-up, it hangs right away. *[F: E0762 and its callers, EA48A; E: `no_sampling_end`, `no_sampling_at_start`; EOS side: [EOS](../EOS-V1.34/2-operation.md#handing-the-outputs-to-the-v50)]*
6. **A hung V50 then blocks the RS485 bus.** After about 40 short messages its queue is full, and it refuses every further message, also those for other boards. *[F: F94E0; E: `hung_blocks_bus`]* **In Scan 1 the bus can also stop without a hang,** about once in 10,000 automatic functions, if its reports contain FF or FE, and during the stigmator wobble of the service program. HT OFF from the PC then fails. *[E: `auto_stuck.py`; C]* [Details](4-firmware.md#a-broken-queue-can-stop-the-bus-and-with-it-ht-off-from-the-pc)
7. **The microscope needs this board to start.** FIS V3.14 waits for boards 21, 22, 24 and 25 before it starts the bus. This program is 21, and is asked first. *[F: E00A6, F9BA2; [FIS V3.14](../../NP-image-memory/FIS-V3.14/README.md)]*
8. **Focus and stigmator need a calibration from the PC after every power-up.** Without message 1E06 or 1E13 the video reference is 0 and the focus score is meaningless. PC software 5.26 sends 1E06 at start-up. *[F: EDE44, E2286; E: `no_calibration`]*
9. **The automatic stigmator ignores the present setting.** It starts from a stored value for the kV and working distance, and looks only ±A0 around it. *[F: E791A, EE2BA; E: `asd_own_start`]*
10. **The full gun alignment goes to 30 kV,** unless the PC chose the 5 kV type. *[F: E95E6; E: `gun`, `gun_5kv`]*
11. **The low vacuum detector (LVSE) now works with the automatic functions.** V1.24 did nothing for it. *[F: E7446; E: `lvse`]*
12. **The orange LED LD2 blinks when the V50 sends on its serial line.** Blinking means that the processor, its program and its clock are alive. *[S: sheet 21; F: F916E]*
13. **Settings changed while a function runs are lost.** HT, kV, detector, magnification and vacuum messages are thrown away, and the program goes on with the old values. *[F: E0942; E: `lost_state`]*
14. **The stigmator table in the PC decides what the automatic stigmator can reach.** With the table of the 5.26 disc, 27 of the 56 settings that Filipe's microscope had in 2002 are out of reach. *[E: `stig_2002`; D, C]* [Table](2-auto-functions.md#the-table-of-2002)
15. **The first focus after power-up can stop far too early on a noisy picture.** The second is right. *[E: `first_focus`]*
16. **A height sensor that flickers by one step makes every focus slow.** *[E: `focus_levels`]*
17. **After a stopped gun alignment nothing is restored,** and the filament can stay at the highest value of the search. *[E: `gun_stop`]*
18. **A height sensor that gives a believable but wrong distance makes focus miss.** **A dead one (code 00 or FF) does the same below ×2,000 and from ×70,000 up,** because of a programming fault. In between focus is only slow. *[E: `distances_and_kv`, `dead_sensor`]*
19. **During a function this program also sets the scan drive and scan generator,** from its own copy of the PC tables, not from EOS. *[F, E: `raster`]* [Details](1-hardware.md#the-shared-bus-to-the-other-boards-sheets-20-and-21)

## How far to trust each statement

| Mark | Meaning |
|---|---|
| **F: address** | Proven. Read in the firmware at that address in the processor's memory (E0000 to FFFFF). The headers in the pseudo-C listing show the same address |
| **S: sheet** | Proven. Drawn on that schematic sheet (PDF page = sheet + 3) |
| **G: chip** | Proven. From the logic of that GAL, see [Boards/CD-electron-optics/GALs](../GALs/README.md) |
| **E: scenario** | Tested. The real program did this in an emulator (see [scenarios](listings/emulator-timelines.txt) and [conditions](listings/emulator-conditions.txt)). Its decisions are real. **The sample, optics, detector and gun are invented, and times are estimates** |
| **D** | From the data files and programs of PC software 5.26 |
| **I** | Inferred. Likely, but not proven |

**Nothing here has been measured on a microscope.** The schematics book is from September 2000, so a machine may differ.

## Open questions

| Question | What settles it |
|---|---|
| **Which model does Filipe's PC name?** It decides whether gun alignment works | Open `sem.ini` in the Windows folder, section `[System]`, line `Type` |
| What is a normal video reference? The calibration 1E13 aims at exactly **80**, so a value near 80 is expected *[F: F2970; I]*. In 2002 Filipe's PC stored OFFSET 151 (97h) and GAIN 128 (80h) *[D: [2002 values](../../../sem-ffy00-adjustment-2002.md)]*. That is one machine, not a norm, and the reference it gave was not recorded | Watch for the 1E87 01xx message during start-up, on a healthy machine |
| How long does each function really take? | Time from 5304 to 5302 on the RS485 bus. The emulator gives 6 to 12 s for the first focus and 1.6 to 4 s for later ones. It leaves out the computing, see [how exact these times are](2-auto-functions.md#how-exact-these-times-are) |
| Does the height sensor give [the calculated voltages](2-auto-functions.md#the-height-sensor-is-a-potentiometer)? On Filipe's board CD12 has a cable, so it is probably fitted | CD TP3, or CD12 pin 3. Compare 3Fxx on the bus with the real distance |
| Does `stigma.ini` on Filipe's PC still hold the values of 2002? | Open the file. 2048 everywhere means that it was replaced |
| What are search curves on a healthy machine like? | Send 6E08 0001 after a good focus and keep the answer. Until then, compare with the [simulated curves](4-firmware.md#search-curves) |

**Settled from the programs and drawings, without a measurement:**

- [A brighter picture gives a lower number](1-hardware.md#direction-of-the-video-signal) at the A/D converter.
- [The X and Y names](1-hardware.md#x-and-y-of-the-stigmator-and-gun) of the stigmator and gun match EOS and the drawings.
- [Message 5B04](4-firmware.md#message-5b04) is ignored by every board.
- [The buttons and a missing 5304](2-auto-functions.md#what-the-pc-does): the PC does not notice a skipped function, and waits for the end without a limit.
- PC software 5.26 never sends 7804, so the 12.5 mm offset is not used with it. *[D: `SEM32.DLL` 1000966C]*

## How this was checked

- **Comparison:** all 1,083 routines of V1.24 were matched with the 1,056 of V2.05. 841 are identical apart from addresses. The changed ones were read.
- **Disassembly:** all 44,080 instructions agree with `ndisasm` in length, operation and branch targets.
- **Emulator:** 37 scenarios with 65 checks, all pass. They run the real program with the real scan tables from Filipe's U65 and U75. The 23 scenarios of V1.24 are all included.
- **Difficult conditions:** 54 more tests with 113 checks, all pass: samples, noise, distances, faults, stops, lost messages and the values of 2002.
- **The complete start-up of the PC,** with the values of 2002 and with those of 5.26, was sent to the program. It accepted every message.
- **PC side:** the start-up of `SEM32.DLL` 5.26 was run with four model names.
- **Ports:** every port the program uses matches GAL U53 and sheet 21. Every register it writes on another board was found on that board's sheet.
- **Tables:** the kV codes match the tables in EOS and HT. The magnification codes come from the PC program's `_MAG.DAT`.
- **Backscatter and low vacuum detector:** run with an invented detector. This shows that the functions run and end, not how good they are on the machine.
- **Not checked:** the LaB6 case.
