# V50-AUTO V1.24 knowledge base (automatic functions, CD board, U22 and U23)

What the second processor on the EOS I/O board does, how it can fail, and what to measure. It runs automatic focus (AFD), stigmator (ASD), contrast and brightness (ACB) and electron gun alignment. It does this by scanning the beam itself, sampling the picture, and changing lens and video settings until the picture is best.

The firmware is one program split over two EPROMs: [U22](../../../Firmware/terminus/CD/V50-AUTO-CD-U22-V1.24-TR0101-002.bin) holds the even bytes and [U23](../../../Firmware/terminus/CD/V50-AUTO-CD-U23-V1.24-TR0101-002.bin) the odd bytes. The dump is from the terminus set. **Filipe's microscope has V2.05, see [V50-AUTO-V2.05](../V50-AUTO-V2.05/README.md).** The program calls itself `JSM-5600 AUTO FUNCTION CPU BOARD`, `16 JUN 1999`, and answers a version request with `EF21 0102 0499 0616`: 1.24, 1999-06-16. *[F: EC656; E: `version`; the split into version and date is I]*

**Automatic function does nothing, gives a bad result, or the microscope stops responding? Go to [3-troubleshooting.md](3-troubleshooting.md).**

| File | Contents |
|---|---|
| [1-hardware.md](1-hardware.md) | Pins, memory, ports, video input, the boards it drives, connectors, test points |
| [2-auto-functions.md](2-auto-functions.md) | What each automatic function does, step by step, with ranges and times |
| [3-troubleshooting.md](3-troubleshooting.md) | Symptoms, failure modes, how to tell this board from others |
| [4-firmware.md](4-firmware.md) | RS485 messages, memory map, routines, how to run the tools |
| [5-algorithms.md](5-algorithms.md) | Every search as an algorithm, with all limits and constants, and what it does in difficult cases |
| [listings/](listings/) | Disassembly, pseudo-C, [all routines](listings/routines.tsv) and [variables](listings/variables.tsv) explained, the [expected objective setting](listings/expected-objective.tsv) for every kV and distance, emulator output |
| [tools/](tools/) | Names for the disassembler, board model and test scenarios |

## Key findings

1. **No automatic function ever reports a failure.** "Finished" is sent in every case: HT off, no answer from EOS, a signal that is not supported, or a picture without detail. *[F: E0BBC, E0C34, E0CAE; E: `ht_off`, `bus_refused`, `signal_05`, `black`]*
2. **The "started" message tells the difference.** If xx02 comes without xx04 before it, the function was skipped. *[F: E0B08; E: `ht_off`, `bus_refused`]*
3. **If sampling never finishes, the program hangs for ever.** It waits for the AUTO_OFF signal with no time limit. During a function, EOS then stays switched off its own outputs, so focus, magnification and contrast stop responding too. With this fault at power-up, it hangs right away, because the main loop samples too. *[F: E0716 and its callers, E9CC8; E: `no_sampling_end`, `no_sampling_at_start`; EOS side: [EOS](../EOS-V1.23/2-operation.md)]*
4. **A hung V50 then blocks the RS485 bus.** It stores every message on the bus. After about 40 short ones its queue is full, and it refuses every further message, also those for other boards. *[F: F99B8; E: `hung_blocks_bus`; that the whole machine then stops responding is I]* **In Scan 1 the bus can also stop without a hang,** about once in 10,000 automatic functions, if its reports contain FF or FE, and during the stigmator wobble of the service program. HT OFF from the PC then fails. *[E: `auto_stuck.py`; C]* [Details](4-firmware.md#a-broken-queue-can-stop-the-bus-and-with-it-ht-off-from-the-pc)
5. **The microscope needs this board to start.** The FIS CPU, the bus master, waits for boards 22, 24, 21 and 25 before it starts the bus. This program is 21. *[F: E00A6, FA0C2; the FIS side comes from the FIS CPU analysis, [scenario `missing_21`](../../NM-image-processor/FIS-V1.32/listings/emulator-runs.txt)]*
6. **Focus and stigmator need a calibration from the PC after every power-up.** Without message 1E06 or 1E13 the video reference is 0 and the focus score is meaningless. *[F: ED6B0, E2A92; E: `no_calibration`]*
7. **The automatic stigmator ignores the present setting.** It starts from a stored value for the kV and working distance, and looks only ±A0 around it. If a large correction is needed, it cannot find it. *[F: E75F6, EDB26; E: `asd_own_start`]*
8. **Full gun alignment asks for 30 kV,** whatever kV was set, and goes back afterwards. EOS passes the request on to HT with 6000. *[F: E91FE, E90FC; E: `gun`; [EOS](../EOS-V1.23/4-firmware.md), [HT](../../BJ-high-voltage/HT-V1.18/2-operation.md)]*
9. **The Z sensor affects automatic focus.** A reading that is unsteady or does not fit the lens forces the slow full search each time. *[F: EA49A, EB3C2]*
10. **The orange LED LD2 blinks when the V50 sends on its serial line.** Blinking means that the processor, its program and its clock are alive. *[S: sheet 21; F: F962A]*
11. **Gun alignment can leave the filament almost at the maximum.** On a black picture it ends at C6 *[E: `gun_no_picture`]*, after a stop at C8. Set it back by hand. *[F: E91FE; E: `gun_stop`]*
12. **Settings changed while a function runs are lost.** HT, kV, detector, magnification and vacuum messages are thrown away, and the program goes on with the old values. *[F: E0A9E; E: `lost_state`]*
13. **The first focus after power-up can stop far too early on a noisy picture.** The second is right. *[E: `focus_distances`, `first_focus`]*
14. **A height sensor that flickers by one step makes every focus slow.** *[E: `focus_levels`]*
15. **A height sensor that gives a believable but wrong distance makes focus miss.** **A dead one (code 00 or FF) does the same below ×2,000 and from ×70,000 up,** because of a programming fault. In between focus is only slow. *[E: `distances_and_kv`, `dead_sensor`]*
16. **During a function this program also sets the scan drive and scan generator,** from its own copy of the PC tables, not from EOS. *[F, E: `raster`]* [Details](1-hardware.md#the-shared-bus-to-the-other-boards-sheets-20-and-21)

## How far to trust each statement

| Mark | Meaning |
|---|---|
| **F: address** | Proven. Read in the firmware at that address in the processor's memory (E0000 to FFFFF). The headers in the pseudo-C listing show the same address |
| **S: sheet** | Proven. Drawn on that schematic sheet (PDF page = sheet + 3) |
| **G: chip** | Proven. From the logic of that GAL, see [Boards/CD-electron-optics/GALs](../GALs/README.md) |
| **E: scenario** | Tested. The real program did this in an emulator (see [scenarios](listings/emulator-timelines.txt) and [conditions](listings/emulator-conditions.txt)). Its decisions are real. **The sample, optics, detector and gun are invented, and times are estimates** |
| **D** | From the data files of the PC program. With an address: read in PC software 5.26 at that address |
| **I** | Inferred. Likely, but not proven |

**Nothing here has been measured on a microscope.** The schematics book is from September 2000, so a machine may differ.

## Open questions

| Question | What settles it |
|---|---|
| What is a normal video reference? The calibration 1E13 aims at exactly **80**, so a value near 80 is expected *[F: F392C; I]*. In 2002 Filipe's PC stored OFFSET 151 (97h) and GAIN 128 (80h) *[D: [2002 values](../../../sem-ffy00-adjustment-2002.md)]*. That is one machine, not a norm, and the reference it gave was not recorded | Watch for the 1E87 01xx message during start-up, on a healthy machine |
| How long does each function really take? | Time from 5304 to 5302 on the RS485 bus. The emulator gives 7 to 12 s for the first focus and 1.6 to 4 s for later ones. It leaves out the computing, see [how exact these times are](2-auto-functions.md#how-exact-these-times-are) |
| Does the height sensor give [the calculated voltages](2-auto-functions.md#the-height-sensor-is-a-potentiometer)? On Filipe's board CD12 has a cable, so it is probably fitted | CD TP3, or CD12 pin 3. Compare 3Fxx on the bus with the real distance |

**Settled from the programs and drawings, without a measurement:**

- [A brighter picture gives a lower number](1-hardware.md#direction-of-the-video-signal) at the A/D converter.
- [The X and Y names](1-hardware.md#x-and-y-of-the-stigmator-and-gun) of the stigmator and gun match EOS and the drawings.
- [Message 5B04](4-firmware.md#message-5b04) is ignored by every board.

## How this was checked

- **Disassembly:** all 43,967 instructions agree with `ndisasm` in length, operation and branch targets.
- **Emulator:** 23 scenarios with 32 checks, all pass. They run the real program with the real scan tables from U65 and U75.
- **Difficult conditions:** 55 more tests with 116 checks, all pass: samples, noise, distances, faults, stops and lost messages.
- **Ports:** every port the program uses matches GAL U53 and sheet 21. Every register it writes on another board was found on that board's sheet.
- **Tables:** the kV codes match the tables in EOS and HT. The magnification codes come from the PC program's `_MAG.DAT`.
- **Not checked:** the LaB6 case.
