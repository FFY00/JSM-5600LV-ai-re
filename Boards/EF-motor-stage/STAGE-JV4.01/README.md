# Motor stage firmware JV4.01

What the motor stage controller does, which limits it keeps, how the PC talks to it and how it fails. Based on its firmware (EF IC4, label JV4.01), Filipe's board photos, the wiring drawings of 1996 and 1998, and JEOL's stage program `MS.EXE` from software 5.26.

> **⚠ This program does not know where the lens or the detectors are.** It stops at limit switches and at nothing else. Every other protection is in the PC program. Read [who keeps which limit](2-operation.md#who-keeps-which-limit) before sending anything by hand.

**The stage does not move, stops early or runs away? Go to [3-troubleshooting.md](3-troubleshooting.md).** Starting the motors for the first time? Follow the [first motor test](3-troubleshooting.md#first-motor-test).

| File | Contents |
|---|---|
| [1-hardware.md](1-hardware.md) | Chips, connectors, limit switch inputs, address map |
| [2-operation.md](2-operation.md) | Moves, limits, origin, what the PC checks |
| [3-troubleshooting.md](3-troubleshooting.md) | Stopping the stage, terminal test, symptoms, measurements |
| [4-firmware.md](4-firmware.md) | Program overview, fit with the PC software, firmware faults, emulator |
| [5-serial-protocol.md](5-serial-protocol.md) | **Every command and answer, for writing your own software.** Rules, timing, examples |
| [6-reference.md](6-reference.md) | Every routine, variable, table, display text and timer. Unused functions |
| [listings/](listings/) | Disassembly, pseudo-C, names, emulator results |
| [tools/](tools/) | Board model, test scenarios, example client, pseudo-C maker |

## Key findings

1. **The only limits in the controller are the limit switches of X, Y and Z.** Rotation has none. It accepts almost any position: ±999 mm in X and Y, −99 to 999 mm in Z. *[F: 7514, 4C53, 4E34; E: `bad_input`]*
2. **Smaller Z is closer to the lens, and a positive Z speed (`Z20`) goes that way.** The sign is the opposite of X and Y. *[F: 9840; E: `jog_signs`; D: 40C900 refuses exactly this direction at the smallest Z]*
3. **A combined move (`gM`) goes 0.5 mm below the Z target and then comes back up.** The PC checks the target, not this detour. A move to the smallest allowed Z therefore passes 0.5 mm below it. *[F: 4E34; E: `moves`; D: 40CB90]*
4. **⚠ Do not start a move while a backlash correction is running.** The controller then drops the first letter of the move. `gZ20.000` becomes `Z20`, and Z runs towards the lens until its limit switch, while the PC believes that it is going to 20 mm. *[F: 7514, 9D55; E: `lost_letter`]* See [the lost letter](2-operation.md#the-lost-letter).
5. **With the supplied settings the PC starts such a correction every time it starts,** on a stage with a Z axis. It moves X and Y by only 0.05 mm, but it opens the same trap for as long as it takes. *[D: 401010; F: 6026; E: `pc_start`]*
6. **A speed command runs until it is stopped or reaches a switch.** If the PC crashes or the cable comes off while the stage is running, it goes on. *[F: 9D55; E: `pc_silent`]*
7. **While the controller waits for the rest of a broken command, it does not watch the limit switches,** and `A` (stop) may not work. *[F: 414E, 419E; E: `cut_command`]* `A`, five times Enter, `A` stopped it in all 1056 cases tried. *[E: `stop_first`]*
8. **The position is remembered when the power is off.** If the stage is turned by hand meanwhile, the position is wrong and so are all limits of the PC. Do an origin search first. *[F: 87E7; E: `power_cycle`]*
9. **The controller never reports a fault.** A move that ends at a switch looks finished. A dead encoder leaves the motor creeping. *[F; E: `switch_move`, `encoder_dead`]*

10. **A number that is refused does not end the command line.** `GM1000`, `27.25` leaves Y running until its switch. Check every number before sending. *[F: 4C53; E: `refused_number`]*
11. **`n` and `F1` can switch off the Z limit switches,** `W` with a bad number runs X and Y, and `R` runs Z on a Z stage. *[E: `type_changed`, `refused_number`, `wrong_axis`]* How to stop: [troubleshooting](3-troubleshooting.md#stop-the-stage).
12. **⚠ An origin search with holder 3, "SHX", chosen leaves Z wrong by 10 mm,** on the side that hits the lens. PC versions 5.26 and 4.04. *[D: 404530, 40D110; simulated with both]* See [holder 3](2-operation.md#holder-3-shifts-z-by-10-mm).
13. **A new or damaged IC5 gives wrong or incomplete positions,** until `T` and an origin search. *[E: `empty_memory`]*
14. **The program has unused parts for software limits, homing, an exchange position and a stage lock.** No command reaches them. *[F: 5E2A, 6092, 8CEF]*

15. **⚠ Drivers for "Deben" stages in other programs are dangerous here.** They are made for the Sprite, and some of their commands leave Y or Z running. *[E: `sprite_driver`]* See [what the web says about this stage](../../../Research/motor-stage.md).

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
| Is the stage XYZ? **Motors are fitted to Filipe's machine** (Filipe, 2026-12-23), and the link on EH says Z. Which axes have a motor was not said | Look at the vertical cylinder on top of the stage door: a thick unit with a cable may be a motor, but [the height sensor has a cable too](../../../Research/motor-stage.md#where-the-drive-units-sit). Follow the cable: to EH1 means motor. The answer `2` to `C` shows only that the EH board is there, not a Z motor |
| What is the processor clock, and how fast is Z really? They decide whether Z can [move to and fro](3-troubleshooting.md#z-moves-to-and-fro-around-the-target) at the end of a move | Time a slow and a fast Z move. Read the crystals |
| What is in the 28-pin chip and the GALs of EH, and what is hidden under EH? | Read the chips, photograph the boards apart |
| What is in IC5 at 11E0? A 7, 8 or 10 there would [change the program](6-reference.md#stage-types-the-program-knows) | Read IC5 |
| Are the [calculated speeds](2-operation.md#expected-speeds) right? | Watch the position while the stage runs far from everything |

## How this was checked

- **Dump:** one read, 64 KB. No stuck data or address line. The start and interrupt addresses are right, and every byte of the program area is accounted for as code or constants. A second read would confirm it.
- **Disassembly:** 11,797 instructions in 179 routines, each named. Every address between 3000 and AF57 is code or a named constant, and the listing gives back the dump byte for byte.
- **Emulation:** [57 scenarios](listings/emulator-results.txt), no unknown instruction. They include every single byte value, every byte during a move, 300 random series of commands, stuck inputs and damaged memory. After all 300 series, five CR and `A` stopped the stage.
- **Both ends of the cable:** the exact bytes of `MS.EXE` were taken from the program itself and fed to the firmware.
- The files in `Debugging/` were not used.
