# EVAC system knowledge base, firmware V2.01 (JSM-5600 / 5600LV)

How the vacuum system is controlled, how it pumps down, how it fails and what to measure. Based on the EVAC firmware (FH board, U16, V2.01), the LV firmware (FP board, U9, V1.04) and the [schematics book](../../../Documents/README.md#schematics) of September 2000.

> **Not confirmed for Filipe's machine.** Filipe's board runs V2.07. The results here come from V2.01, a dump of another microscope. Finding 7, the switch advice and the 2022 case need checking against V2.07.

This is the **terminus** set: the firmware dumps and the board photos in the project come from that microscope. The version labels on the chips in the board photos are right. Both dumps report the same numbers over RS485: EVAC 2.01 of 1999-05-20 and LV 1.04 of 1999-08-18. *[F: EVAC 7732–7744, LV 1D3A–1D4C; the split into version and date is I]*

**The machine will not start or pump down? Go straight to [3-troubleshooting.md](3-troubleshooting.md).**

| File | Contents |
|---|---|
| [1-hardware.md](1-hardware.md) | Valve and sensor pins, connectors, LEDs, test points, DIP switches, power chain |
| [2-pump-down.md](2-pump-down.md) | The pump-down sequence with and without LV, vent, LV mode, comparison with the JEOL diagram |
| [3-troubleshooting.md](3-troubleshooting.md) | Symptoms, fault codes, failure modes, how to restart |
| [4-firmware.md](4-firmware.md) | Memory map, routines, RS485 messages, FP board |
| [listings/](listings/) | Disassembly, pseudo-C and emulator timelines for EVAC. The LV listing is in [Boards/FP-low-vacuum/LV-V1.04](../../FP-low-vacuum/LV-V1.04/listings/) |
| [tools/](tools/) | EVAC board model and scenarios for the emulator. The generic tools are in [../../../Tools/](../../../Tools/README.md) |

## Key findings

1. **LV is not detected automatically. DIP switch S2-1 on the FH board enables it.** With S2-1 ON the firmware uses the LV valves and faults if they are missing. With S2-1 OFF it pumps down as a non-LV machine, even if the LV hardware is fitted. *[F: 0E80, 0A9E, 5FD4; E: `lvboard_*`]*
2. **The FP board does not drive any of the valves V1 to V8 or VV1 to VV5.** They are all wired to the FH board. FP only regulates LV pressure with the motorised needle valve VV6. *[S: sheets 44–46, 57–60]*
3. **A cold start always takes at least 15 minutes**, even if the diffusion pump (DP) thermostat closes in earlier. The common JEOL diagram does not show this. *[F: 6718; E]*
4. **If the vacuum never reaches SET-H, no fault is ever raised.** The machine stays in EVAC with the EVAC lamp blinking. *[F: 65E8–6676; E: `f_leak_seth`]*
5. **A very fast vacuum loss can be missed.** If the gauge falls through both set points in under about 0.5 s while HT is ready, the firmware leaves V4 open to the hot DP and raises no fault. The comparators still remove HT READY in hardware. *[F: 64D0, 65E8, 6656; E: `f_drop_sudden`]*
6. **Most hardware faults look the same on the PC** ("Vacuum system trouble"). The exact code can be read from the RS485 bus. See [reading the exact fault code](3-troubleshooting.md#reading-the-exact-fault-code).
7. **Filipe's failed pump-down (video, 2022) looks like fault 37, caused by S2-5 being ON. Not confirmed for V2.07.** V2.01 opens airlock valve VS2 and sees no current, at the same time as the shutdown in the video. Since then S2-6 has also been turned ON, which gives fault 0A in V2.01. See [the case](3-troubleshooting.md#case-the-2022-failed-pump-down). *[V; E: `video_157_cold`]*

## How far to trust each statement

| Mark | Meaning |
|---|---|
| **F: address** | Proven. Read in the firmware at that ROM address |
| **S: sheet** | Proven. Drawn on that schematic sheet (PDF page = sheet + 3) |
| **E: scenario** | Tested. The real firmware did this in an emulator. Its decisions and delays are real, but pump speeds, warm-up and piston times are invented |
| **P** | Seen in a board photo |
| **V** | Seen or heard in Filipe's 2022 video |
| **M** | JEOL manual |
| **I** | Inferred. Likely, but not proven |

Nothing here has been measured on the microscope yet, apart from the LED timing in that one video. The video shows a machine with V2.07, not V2.01. The schematics book is from September 2000, so a machine may differ.

## Open questions

| Question | What settles it |
|---|---|
| Does V2.07 use the S2 switches and fault 37 the same way? | A good dump of Filipe's U16. Both existing dumps miss half of the program ([details](../README.md)) |
| Does Filipe's machine pump down with only S2-1 and S2-7 ON? | Set S2 with the power off, then watch the LEDs. VV4 should light at 11 s |
| Is an airlock fitted to Filipe's machine? Probably not: FH11 had no plug in the 2022 video | Check with the power off that FH11 is still empty. If a cable goes to valves VS1 and VS2, S2-5 may be right and the fault is in VS2 or its wiring |
| What do SET-H and SET-L mean in Pa on this machine? The diagram says 0.013 Pa and 26 Pa | Record TP1 and TP2, then TP3 against a reference gauge |
| What are normal TP3 voltages? | Record TP3 when vented, at PRE EVAC and at HT READY while the machine is healthy. This is the most useful baseline to have |
| At what temperature does the DP thermostat switch? The diagram says 60 °C | Thermocouple on the DP while watching the DP1 LED |
| Are the V4 and VV1 switches two-wire? | Check whether FH3 pin 10 and FH12 pin 13 are populated |
| Can the real gauge fall fast enough for finding 5? | Log TP3 during a normal vent. Do not test it with HT on |
| The "10K OFF" solenoid (SL1) takes the 10 kV off the detector in LV mode; it almost certainly does **not** cap the accelerating voltage, which is a separate supply *(inferred, sheet 11)* | Confirm: listen for or measure SL1 (FH12 pins 6 and 5) when switching to LV |

## How this was checked

- **Tool limit:** REA has no support for the H8/300 processor, and neither does the installed Ghidra. I wrote a disassembler and an emulator instead ([../../../Tools/](../../../Tools/README.md)).
- **Disassembly:** every instruction in both programs (12,865 and 5,480) was compared with rizin's H8/300 disassembler. Operation names, registers and branch targets all agree.
- **Pins:** the port-to-valve map agrees between the schematic, the firmware and the valve table in the manual (p. 2-13).
- **Behaviour:** 57 emulator scenarios cover normal runs and faults. None hit an unknown instruction.
- **Video:** `Debugging/JSM-5600LV-failed-evac.mp4` was used because Filipe pointed to it.
