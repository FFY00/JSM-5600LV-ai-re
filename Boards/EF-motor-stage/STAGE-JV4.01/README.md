# Motor stage firmware JV4.01

What the motor stage controller does, which limits it keeps, how the PC talks to it and how it fails. Based on its firmware (EF IC4, label JV4.01), Filipe's board photos, the wiring drawings of 1998, and JEOL's stage program `MS.EXE` from software 5.26.

> **⚠ This program does not know where the lens or the detectors are.** It stops at limit switches and at nothing else. Every other protection is in the PC program. Read [who keeps which limit](2-operation.md#who-keeps-which-limit) before sending anything by hand.

**The stage does not move, stops early or runs away? Go to [3-troubleshooting.md](3-troubleshooting.md).**

| File | Contents |
|---|---|
| [1-hardware.md](1-hardware.md) | Chips, connectors, limit switch inputs, address map |
| [2-operation.md](2-operation.md) | Moves, limits, origin, what the PC checks |
| [3-troubleshooting.md](3-troubleshooting.md) | Stopping the stage, terminal test, symptoms, measurements |
| [4-firmware.md](4-firmware.md) | Every command, replies, settings, routines, firmware faults |
| [listings/](listings/) | Disassembly, pseudo-C, names, emulator results |
| [tools/](tools/) | Board model, test scenarios, pseudo-C maker |

## Key findings

1. **The only limits in the controller are the limit switches of X, Y and Z.** Rotation has none. It accepts almost any position: ±999 mm in X and Y, −99 to 999 mm in Z. *[F: 7514, 4C53, 4E34; E: `bad_input`]*
2. **Smaller Z is closer to the lens, and a positive Z speed (`Z20`) goes that way.** The sign is the opposite of X and Y. *[F: 9840; E: `jog_signs`; D: 40C900 refuses exactly this direction at the smallest Z]*
3. **A combined move (`gM`) goes 0.5 mm below the Z target and then comes back up.** The PC checks the target, not this detour. A move to the smallest allowed Z therefore passes 0.5 mm below it. *[F: 4E34; E: `moves`; D: 40CB90]*
4. **⚠ Do not start a move while a backlash correction is running.** The controller then drops the first letter of the move. `gZ20.000` becomes `Z20`, and Z runs towards the lens until its limit switch, while the PC believes that it is going to 20 mm. *[F: 7514, 9D55; E: `lost_letter`]* See [the lost letter](2-operation.md#the-lost-letter).
5. **With the supplied settings the PC starts such a correction every time it starts,** on a stage with a Z axis. It moves X and Y by only 0.05 mm, but it opens the same trap for as long as it takes. *[D: 401010; F: 6026; E: `pc_start`]*
6. **A speed command runs until it is stopped or reaches a switch.** If the PC crashes or the cable comes off while the stage is running, it goes on. *[F: 9D55; E: `pc_silent`]*
7. **While the controller waits for the rest of a broken command, it does not watch the limit switches,** and `A` (stop) may not work. *[F: 414E, 419E; E: `cut_command`]* Five times Enter and then `A` stopped it in all 31 cases tried. *[E: `rescue`]*
8. **The position is remembered when the power is off.** If the stage is turned by hand meanwhile, the position is wrong and so are all limits of the PC. Do an origin search first. *[F: 87E7; E: `power_cycle`]*
9. **The controller never reports a fault.** A move that ends at a switch looks finished. A dead encoder leaves the motor creeping. *[F; E: `switch_move`, `encoder_dead`]*

## How far to trust each statement

| Mark | Meaning |
|---|---|
| **F: address** | Proven. Read in this firmware |
| **D: address** | Proven for software 5.26. Read in `MS.EXE` unless another program is named. **This is the JSM-5610 version** |
| **E: scenario** | Tested. The real firmware did this on a model of the boards, see [tools](4-firmware.md#emulator) |
| **S: sheet** | Drawn on that schematic sheet (PDF page = sheet + 3) |
| **P** | Seen in Filipe's photos |
| **I** | Inferred. Likely, but not proven |
| **C** | Calculated |

**Nothing here has been measured, and nothing has been sent to a real stage.** The speeds are [calculated](2-operation.md#expected-speeds), the clock and the drive circuits are assumed. The drawings show the cables only, not the circuits on the two boards.

## Open questions

| Question | What settles it |
|---|---|
| Do the limit switches also stop the drive directly, without the program? The drawings and photos do not show it, see [limit switches](1-hardware.md#limit-switches) | [Test with a switch pressed by hand](3-troubleshooting.md#do-the-switches-also-work-without-the-program) |
| Is a motor stage really attached to Filipe's machine, and is it XYZ? The link on EH says Z | Send `C`. Expected answer: `2` |
| Does the older main program of the JSM-5600 block moves during a backlash correction? The 5.26 version does not | That program. It is not in the project |
| Are the [calculated speeds](2-operation.md#expected-speeds) right? | Watch the position while the stage runs far from everything |

## How this was checked

- **Dump:** one read, 64 KB. No stuck data or address line. The start and interrupt addresses are right, and every byte of the program area is accounted for as code or constants. A second read would confirm it.
- **Disassembly:** 11,805 instructions. Every program address between 3000 and A666 was reached or decoded cleanly.
- **Emulation:** [21 scenarios](listings/emulator-results.txt), no unknown instruction.
- **Both ends of the cable:** the exact bytes of `MS.EXE` were taken from the program itself and fed to the firmware.
- The files in `Debugging/` were not used.
