# EOS V1.34 knowledge base (electron optics, CD board, U17)

What the EOS processor controls, how it behaves, how it can fail and what to measure. EOS sets the lenses, stigmators, scan size, image shift, detector voltage and beam blanking. It does what the PC asks over RS485.

> **This is the version in Filipe's microscope (FFY00), and in aToms.** The terminus microscope has [V1.23](../EOS-V1.23/README.md). Do not mix code addresses between the two. What changed is in [5-changes-from-v1.23.md](5-changes-from-v1.23.md).

Firmware: [`EOS-CD-U17-V1.34-PS00011.bin`](../../../Firmware/FFY00/CD/EOS-CD-U17-V1.34-PS00011.bin). It reports version 1.34, dated 2001-10-26. *[F: 4300; E: `version`; the split into version and date is I]*

> **⚠ Before the machine is switched on:** [three ground wires are missing](3-troubleshooting.md#before-power-on), two of them at the lens board.

**No image, or the image is wrong? Go to [3-troubleshooting.md](3-troubleshooting.md).**

| File | Contents |
|---|---|
| [1-hardware.md](1-hardware.md) | Pins, the bus to the other boards, every DAC and latch, connectors, test points |
| [2-operation.md](2-operation.md) | Start-up, kV, focus, magnification, scan, detectors, calibration |
| [3-troubleshooting.md](3-troubleshooting.md) | Symptoms, what to check, how to tell EOS from other boards |
| [4-firmware.md](4-firmware.md) | RS485 commands, replies, memory map, routines, tables, firmware faults |
| [5-changes-from-v1.23.md](5-changes-from-v1.23.md) | Differences from V1.23, and what they mean on the machine |
| [6-formulas-and-voltages.md](6-formulas-and-voltages.md) | **From a command to the voltage at a test point,** with tables, and what Filipe's machine should show |
| [7-routines-and-variables.md](7-routines-and-variables.md) | Every routine and variable |
| [listings/](listings/) | Disassembly, pseudo-C, symbol names, emulator timelines |
| [tools/](tools/) | Board model and test scenarios for the emulator |

## Key findings

1. **EOS never reports a fault.** It has no fault codes, reads no A/D input, and ignores the EVAC and FIL-MON inputs wired to it. A dead lens or scan circuit looks normal on the RS485 bus. *[F: no read of P7, P8 or the ADC anywhere in the code; S: sheet 19; E: all]*
2. **EOS cannot finish starting without the RS485 bus.** Its send queue fills up and start-up waits for ever, before the ACC reference is set. *[F: 6D16, 1C56; E: `nobus`]*
3. **Green LED LD1 on the CD board shows this.** It is dark at power-on and lights after about 0.13 s if the bus works. Then it is lit while EOS is idle and goes dark briefly for each command. If it stays dark, EOS is stuck. *[S: sheet 20; E: `nobus`, `led`]*
4. **Every kV change and every lens reset blanks the beam for 3.0 s.** During the first 2.1 s the lens currents ramp to zero and back. This is normal, and probably removes magnetic hysteresis from the lenses. *[F: 6D30, 700A; E: `kv`, `kv_noblank`, `reset`; the purpose is I]*
5. **Calibration is not stored in EOS.** After each power-up, stigmator, scan and alignment tables start at mid-scale, and the PC must send them again. *[F: 5498]*
6. **The working distance is calculated, not measured,** from kV and objective current. V1.34 does not send it at power-on, only after the first change of focus or kV. *[F: 1E88, 8D68, 254C; E: `wd`, `startup_reports`]*
7. **EOS sets the scan for 50 or 60 Hz mains, as told by the PC.** The setting is `[POWERSYNC] FEQ=` in ADJUST.INI. After power-on EOS assumes 50 Hz. *[F: 8D20, 7524; E: `mains`; W: sem_InitPowerSync]*
8. **EOS has a new output, U17 pin 52, probably for the chamber camera.** The drawing shows no wire on it. *[F: 9FB0; S: sheet 19; E: `p40`; W: sem_SetScsMode; the purpose is I]*
9. **EOS supports the low vacuum detector (LVSE),** signals 0C and 17. *[F: 50C6, 5210; E: `newsig`; W: sem_SetIms]*
10. **The detector voltage follows the HT.** EOS sets it to zero when the HT board reports HT off, and restores it at HT on. *[F: 4DA0; E: `video`]*
11. **One dead board can stop EOS.** EOS is node 22. The FIS CPU (node 20) starts the bus only after EOS, HT, AUTO and EVAC have answered. *[F: 40E0; E: `boot`; the rest is from the [FIS notes](../../NM-image-processor/FIS-V1.32/README.md), made from another microscope's FIS version]*
12. **The CD board has a second processor on the same outputs.** Command 5D gives them to the V50 (U14, automatic functions). Until EOS gets them back, it ignores normal commands. *[F: 2B36, 410E; S: sheets 19, 21; E: `video_v50`]*

13. **After a kV change right after an objective reset, the objective lens can stay off** without any message. Touch the focus once. *[E: `ramp_cut`]*
14. **EOS can hang, and then HT OFF from the PC no longer works,** if the image is being moved with the joystick 2 s after the focus wobbler was switched off (12 of 32 simulated tries), or when the kV is changed or a lens reset with the wobbler on and the image moving (64 of 64). **Wobbler off, wait 3 s, then do the rest.** [What to do](3-troubleshooting.md#the-setting-is-accepted-but-the-hardware-does-something-else). *[E: `wobbler_hang`, [`eos_bus_hang.py`](tools/eos_bus_hang.py)]*
15. **EOS can, rarely, stop answering while the picture still reacts to commands.** Its send queue breaks if a command arrives within 0.1 ms of an automatic report. [How often, and how to recognise it](4-firmware.md#firmware-faults). *[E: `queue_race`]*

## How far to trust each statement

| Mark | Meaning |
|---|---|
| **F: address** | Proven. Read in the V1.34 firmware at that ROM address |
| **S: sheet** | Proven. Drawn on that schematic sheet (PDF page = sheet + 3) |
| **E: scenario** | Tested. The real firmware did this in an emulator (see [timelines](listings/emulator-timelines.txt)). Bus traffic, DAC codes and delays are real. Lenses, beam and video are not modelled |
| **W: function** | Read in the PC program, SEM32.DLL of JSM-5610 software V5.26. It shows what the PC sends and what it calls it |
| **P: board** | Seen in a photo of Filipe's board. Only the component side is visible, and the solder side was never photographed |
| **I** | Inferred. Likely, but not proven |
| **C** | Calculated from the drawings or the program |

**Nothing here has been measured on a microscope.** The schematics book is from September 2000, and this firmware is from 2001, so the machine may differ.

## Firmware per microscope

As listed by Filipe on 2026-12-23. More detail in [compatibility.md](../../../compatibility.md).

| Microscope | Software version | EOS (CD U17, PS00011) | EVAC (FH U16, PS00009) | HT (BJ U21, PS00010) | LV (FP U9, PS00015) | ACU (AT U44, PS00021) |
|---|---|---|---|---|---|---|
| **aToms** | compatible with 5.50 | **V1.34** | V2.07 | V1.21 | V1.07 | not listed |
| **FFY00** (Filipe) | compatible with 5.26 | **V1.34** | V2.07 | V1.21 | V1.07 | not listed |
| 55555 | compatible with 1.23.0.4 | V1.19 | V1.14 | V1.13 | not listed | not listed |
| terminus | unknown | V1.23 | V2.01 | V1.18 | V1.04 | V1.08 |

## Open questions

| Question | What settles it |
|---|---|
| What does U17 pin 52 (P4.0) drive? | The photo shows no wire on the component side, so look at the solder side. Or measure the pin while switching the *Specimen Chamber Scope* on the PC. It should go high |
| Does this machine's CH board have the EMP line (U49 bit 7, added in 2000)? **Almost certainly yes**, see [the photo](1-hardware.md#scan-generator-board-ch-group-3-pk02134-sheets-3538) | R97 and the wires are not visible from the front. Look at the solder side around U44, U45 and U48 |
| Is `FEQ` in ADJUST.INI right for the local mains? | Open the file on the microscope PC |
| What does lens board address 14 do? EOS writes it only for EMP, and EMP is only for LaB6 guns | The photo shows nothing added at U34 pin 10 on board CE. Look at the solder side. **Not important with a tungsten filament** |
| Is DH latch bit 6 wired, for the LVSE detector? | The 1997 drawing shows nothing at U9 pin 18, and the photo shows no added wire. Look at the solder side of board DH |
| Is an LVSE detector fitted? Its signal comes in at AUX, and **DH16 (AUX) had no cable** in the photo | Look for a cable marked for DH16, or for the detector on the column |
| Are the [calculated test point voltages](6-formulas-and-voltages.md) right? | Record CE TP3, TP4 and TP16 at 5, 15 and 30 kV on a healthy machine. **This is the most useful baseline** |
| Which way do X and Y, and A and B, move the image? | Send one command and watch the screen |

## How this was checked

- **Dump:** 48 KB of content, SHA-256 of the file starts with `f35023da`. It disassembles with no invalid instruction, so there is no sign of damage.
- **Disassembly:** all 15,131 instructions agree with rizin's H8/300 disassembler, including the 2,140 branch and call targets.
- **Emulator:** 40 scenarios, all checks pass. None hit an unknown instruction, address or strobe. They use the real serial protocol, including log-in and checksums.
- **Bus with the other boards:** EOS V1.34 ran on one simulated wire with FIS V3.14, AUTO V2.05, HT V1.21, EVAC V2.01 and LV V1.07. It came back by itself after every interruption, 18 of 18 runs. *[`rejoin_eos` in the [bus tools](../../../Communication/inter-board-bus/tools/)]*
- **Formulas:** a copy of the arithmetic was compared with the real program for more than 17,000 random settings, stigmator and coil alignment tables included. One differed by one DAC step, because the program cuts off surplus bits where the copy rounded. That is corrected.
- **Tables:** all 55 kV codes were sent and the final DAC value compared with the table.
- **V1.23 notes:** used as a starting point. Addresses were matched routine by routine, and the behaviour was tested again on this dump.
- **PC program:** read, not run. It is the JSM-5610 version of the software. The 5600 version may differ.
