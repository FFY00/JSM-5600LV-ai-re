# EOS V1.23 knowledge base (electron optics, CD board, U17)

What the EOS processor controls, how it behaves, how it can fail and what to measure. EOS sets the lenses, stigmators, scan size, image shift, detector voltage and beam blanking. It does what the PC side asks over RS485.

Firmware: [`EOS-CD-U17-V1.23-PS00011.bin`](../../../Firmware/terminus/CD/EOS-CD-U17-V1.23-PS00011.bin), from the terminus set. Which microscopes use which version is listed in [compatibility.md](../../../compatibility.md). The chip label is right: the firmware reports 1.23, dated 1999-07-19. *[P; F: 410E–4124; E: `version`; the split into version and date is I]*

**No image, or the image is wrong? Go to [3-troubleshooting.md](3-troubleshooting.md).**

| File | Contents |
|---|---|
| [1-hardware.md](1-hardware.md) | Pins, the bus to the other boards, every DAC and latch, connectors, test points |
| [2-operation.md](2-operation.md) | Start-up, kV, focus, magnification, scan, detectors, calibration |
| [3-troubleshooting.md](3-troubleshooting.md) | Symptoms, what to check, how to tell EOS from other boards |
| [4-firmware.md](4-firmware.md) | RS485 commands, replies, memory map, routines, tables |
| [5-routines-and-variables.md](5-routines-and-variables.md) | Every routine and variable |
| [Formulas and expected voltages](../EOS-V1.34/6-formulas-and-voltages.md) | **From a command to the voltage at a test point.** Written for V1.34, valid for this version too |
| [listings/](listings/) | Disassembly, pseudo-C, symbol names, emulator timelines |
| [tools/](tools/) | Board model and test scenarios for the emulator |

## Key findings

1. **EOS never reports a fault.** It has no fault codes, reads no A/D input, and ignores the EVAC and FIL-MON inputs wired to it. A dead lens or scan circuit looks normal on the RS485 bus. *[F: no read of P7, P8 or the ADC anywhere in the code; S: sheet 19; E: all]*
2. **EOS cannot start without the RS485 bus.** Its send queue holds 32 bytes. When it is full, start-up waits for ever, before the ACC reference and the magnification are set. *[F: 639A, 1C3A; E: `nobus`]*
3. **Green LED LD1 on the CD board shows this.** It is dark at power-on and lights after about 0.16 s if the bus works. Then it is lit while EOS is idle and goes dark briefly for each command. If it stays dark, EOS is stuck. *[F: 514A, 3F3E, 4152, 670E; S: sheet 20; E: `nobus`, `led`]*
4. **Every kV change blanks the beam for 3.0 s.** During the first 2.1 s all lens currents ramp to zero and back. This is normal, and probably removes magnetic hysteresis from the lenses. *[F: 6726, 69E4; E: `kv`; the purpose is I]*
5. **Calibration is not stored in EOS.** After each power-up, stigmator, scan and alignment tables start at mid-scale, and the PC side must send them again. *[F: 5168]*
6. **The working distance shown is calculated, not measured.** EOS derives it from kV and objective current. The lowest magnification depends on it. *[F: 1E7E, 81D6, 5E58; E: `wd`]*
7. **EOS is RS485 node 22, not the bus master.** Node 20 is the FIS CPU on the NM board. It starts the bus only after nodes 22 (EOS), 24 (HT), 21 (AUTO, the V50 on CD) and 25 (EVAC) have answered, so **one dead node can also stop EOS**. *[F: 3F1E, 1208; E: `boot`; the FIS part comes from the separate analysis of the FIS program, F8046 and F83DA]*
8. **The CD board has a second processor on the same outputs.** Command 5D gives the outputs to the V50 (U14, automatic functions). Until EOS gets them back, it ignores normal commands. *[F: 2B18, 3F42; S: sheets 19, 21; E: `video_v50`]*

9. **After a kV change right after an objective reset, the objective lens can stay off** without any message. Touch the focus once. *[E: `ramp_cut`]*
10. **EOS can hang, and then HT OFF from the PC no longer works,** if the image is being moved with the joystick 2 s after the focus wobbler was switched off (12 of 32 simulated tries), or when the kV is changed or a lens reset with the wobbler on and the image moving (64 of 64). **Wobbler off, wait 3 s, then do the rest.** [What to do](3-troubleshooting.md#the-setting-is-accepted-but-the-hardware-does-something-else). *[E: `wobbler_hang`, [`eos_bus_hang.py`](../EOS-V1.34/tools/eos_bus_hang.py)]*
11. **EOS can, rarely, stop answering while the picture still reacts to commands.** Its send queue breaks if a command arrives within 0.1 ms of an automatic report. [How often, and how to recognise it](4-firmware.md#firmware-faults). *[E: `queue_race`]*

## How far to trust each statement

| Mark | Meaning |
|---|---|
| **F: address** | Proven. Read in the firmware at that ROM address |
| **D: address** | Proven. Read in the PC software 5.26 at that address, program `SEM32.DLL` or `Jsm5000.exe`. The software of a given machine can differ |
| **S: sheet** | Proven. Drawn on that schematic sheet (PDF page = sheet + 3) |
| **E: scenario** | Tested. The real firmware did this in an emulator (see [timelines](listings/emulator-timelines.txt)). Bus traffic, DAC codes and delays are real. Lenses, beam and video are not modelled |
| **P** | Seen in a board photo |
| **I** | Inferred. Likely, but not proven |
| **C** | Calculated from the drawings or the program |

**Nothing here has been measured on a microscope.** The schematics book is from September 2000, so the machine may differ.

## Open questions

| Question | What settles it |
|---|---|
| What does lens board address 14 do? Commands 77D0 and 77D1 write it. The PC uses them for the emission pattern (EMP), a view for aligning a LaB6 gun *[D: SEM32 10011436, 100114F5]*. Neither drawing connects it | Look for a chip or wire on decoder output 14 on board CE |
| Are the [calculated test point voltages](../EOS-V1.34/6-formulas-and-voltages.md) right? | Record CE TP3, TP4 and TP16 at 5, 15 and 30 kV on a healthy machine. This is the most useful baseline |
| Which way do X and Y, and A and B, move the image? | Send one command and watch the screen |
| Does the ramp at each kV change really demagnetise the lenses? | Compare focus after a kV change with and without it (command 3E01 replaces the blanked ACC ramp with an objective ramp) |

## How this was checked

- **Disassembly:** all 13,920 instructions agree with rizin's H8/300 disassembler, including branch targets.
- **Emulator:** 25 scenarios, none hit an unknown instruction, address or strobe. They use the real serial protocol, including log-in and checksums.
- **Pins:** the emulator decodes the actual port signals. Every address the firmware writes was then found on a sheet, except lens address 14 and C8, which only reaches an option connector.
- **Newer tests:** the scenarios `ramp_cut`, `wobbler_hang`, `write_race`, `focus_aids`, `queue_race` and `odd_values` are in the [V1.34 test program](../EOS-V1.34/tools/eos_sim.py). It also runs with this ROM, and so does [`eos_queue.py`](../EOS-V1.34/tools/eos_queue.py), which measures the send queue fault.
- **Formulas:** a copy of the arithmetic was compared with the real program for more than 17,000 random settings, stigmator and coil alignment tables included. One differed by one DAC step, because the program cuts off surplus bits where the copy rounded. That is corrected.
- **Tables:** all 55 kV codes were sent and the final DAC value compared with the table.
- **Not checked:** the older and newer firmware versions. See [V1.34](../EOS-V1.34/) for the version in Filipe's own microscope.
