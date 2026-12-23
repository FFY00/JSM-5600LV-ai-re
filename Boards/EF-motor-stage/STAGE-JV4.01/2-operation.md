# How the motor stage works

Marks are explained in the [README](README.md#how-far-to-trust-each-statement). Positions are those of the controller unless "screen" is written.

## Who keeps which limit

| Danger | Controller (this firmware) | PC (`MS.EXE` 5.26) |
|---|---|---|
| End of travel X, Y, Z | **Limit switches.** Stops that direction, the other stays free | Table of allowed ranges |
| End of travel R | Nothing | 0 to 360° |
| **Specimen or holder hits the lens or a detector** | **Nothing** | Smallest Z for each holder, and X, Y and tilt ranges that depend on Z |
| Holder larger than the PC was told | Nothing | **Nothing. It trusts the chosen holder** |
| Path of a move | Nothing | **Nothing. Only the end point is checked** |
| Detour of 0.5 mm below the Z target | Makes it | Not considered |
| PC stops responding while the stage runs | Goes on until a switch | |
| Wrong position after moving by hand | Not noticed | Not noticed |
| Motor turns but encoder is dead | Goes on slowly for ever | Not noticed |

*[F: 7514, 9D55; D: 40CB90, 40C900, 404840; E: `bad_input`, `pc_silent`, `encoder_dead`]*

**The PC's check, in detail** *[D]*:

- **Before a move** the target is compared with the table. If it is outside, nothing is sent. *[402E10]*
- **During a move the check is switched off.** *[402E10 sets 41CBD0, 40CB90 and 40C900 then return at once]*
- **While a button or the joystick moves the stage,** the position is checked at every reading, about every 0.3 s. A forbidden direction is stopped with `A`. Whatever the stage travels in 0.3 s comes on top. *[40D010, 40C900]*
- **During an origin search there is no check.** *[41CC1A]*

**Smallest Z that the PC allows,** by holder number. It is the same in both sets of tables that the program has *[D: 404840]*:

| Holder number | Smallest Z |
|---|---|
| 0 | 5 mm |
| 1, 2, 9 | 7 mm |
| 3 | 8 mm |
| 4, 5, 6, 10 | 9 mm |
| 7, 8 | 10 mm |
| 16 | 7.5 or 10 mm, depends on the microscope model |

The program takes a height correction off Z before it compares. The X, Y and tilt ranges change with Z. Which holder has which number is not in these pages.

The old firmware menus for software limits, "auto-centre" and "exchange position" are still in the chip, but **nothing calls them**. *[F: 5E2A, 6092, 8CEF]*

## Directions

| Command | X | Y | Z | R |
|---|---|---|---|---|
| Positive speed | Position rises | Position rises | **Position falls, towards the lens** | Position rises |
| Position on the screen | x = 23 − X | y = 25 − Y | the same | r = 360 − R |

*[F: 96F4, 979A, 9840, 98E6; E: `jog_signs`; D: 402E10]*

## Moves

**All axes run at the same time.** They do not wait for each other, so Z can already be low while X and Y are still on their way. *[E: `path`]* When a tall specimen is loaded, move Z away first.

1. The program reads the position and compares it with the target.
2. It drives fast, slows down near the target, and finishes in a slower range.
3. The motors stop when the position is within a small distance of the target.

There are two kinds *[F: 4C53, 4E34, 5158; E: `moves`]*:

| Kind | Commands | Path |
|---|---|---|
| **With backlash correction** | `GM`, `gM`, `kM`, and `L`, `w`, `v`, `x`, `y`, `z`, `r` | First to the target **minus** the backlash value, then up to the target |
| Direct | `GX`, `GY`, `gZ`, `kR` | Straight to the target |

Backlash values after power-on: X, Y and Z 0.5 mm, R 5°. *[F: 64C2]* The PC changes them:

| When | Sent with the supplied `semmgr.ini` | Result |
|---|---|---|
| `MS.EXE` starts | `F3-0.05` | X and Y now go 0.05 mm **above** the target first |
| "Backlash correction" in the PC software | `F3-0.05`, `F4-0.05` and `w` | From then on Z also goes 0.05 mm above. **Until then Z goes 0.5 mm below** |

*[D: 401010, 4040D0; E: `pc_backlash`]* After every power-on of the controller the values are 0.5 again.

**A switch in the way:** the move ends there without a message. The position stays right. *[E: `switch_move`]*

**Stopping:** `A` stops at once. `G`, `g` or `k` during a `G`, `g` or `k` move stops it and starts the new one. Questions are answered meanwhile. Everything else is lost. *[F: 7514; E: `new_command`]*

## The lost letter

> **⚠ The most dangerous fault found in this program.**

During any movement, the letters `G`, `g`, `k` and `A` stop it. After a normal move, the program then looks at that letter again and carries out the new move. **After a backlash loop** (`L`, `w`, `v`, `x`, `y`, `z`, `r`) **it does not. The letter is gone, and the rest is read as a new command.** *[F: 4BFE has the second look, 5780 and 57FD do not]*

| Sent during a backlash loop | Read as | What happens |
|---|---|---|
| `gZ20.000` | `Z20` | **Z runs at 20 % towards the lens until its limit switch** |
| `GX21.500` | `X21` | X runs until its switch |
| `GM21.500`, `27.250` | `M`, `21`, `7` | Y runs until its switch |
| `gM` with three numbers | `M`, `21`, `7`, `20` | Y runs briefly, then stops |

*[E: `lost_letter`, with the exact bytes of `MS.EXE`]* The PC does not notice, because it does not check positions during a move.

**When can this happen?**

- **During the backlash correction of the PC software.** `MS.EXE` accepts a new move meanwhile. *[D: 402E10 does not look at 41CC1C]* Whether the main program blocks it is not known.
- **Right after the PC software has started,** with an XYZ stage. The PC then sends `F5` and `5`, meant as "rotation backlash 5°". Without a rotation axis the controller ignores `F5` and takes the `5` as `L`. *[F: 6026; E: `pc_start`]*

**How to avoid it:**

1. After starting the PC software and after a backlash correction, wait until the stage is quiet and the numbers stand still.
2. If you write your own program, send `A` before every `G`, `g` or `k`. This gave the right move in the emulator. *[E: `lost_letter`, last line]*
3. `RBACKLASH=0` in `semmgr.ini` avoids the loop at start on a Z stage. *[E: `pc_start`]* Not tried on a machine, and wrong for a rotation stage.

## Speed commands

`X`, `Y`, `Z`, `R` and `W` set a speed in percent. **The stage then runs until `A`, a speed of 0, another command for it, or a switch.** *[F: 994B to 9B2F]*

How fast that is depends on the magnification code, which comes from the image board on EF5 *[S: 76]*: with a valid code, the program slows down as the magnification rises. Without one it uses the range set with `P`. *[F: 91EB, 94DE]* Z and R have their own ranges, `d` and `l`.

## Position and origin

The controller has no reference mark. It counts from the last known position. *[F: 87E7]*

- **Power off and on:** the position is kept. *[E: `power_cycle`]*
- **Stage moved by hand with the power off, lost encoder pulses, or a new IC5:** the position is wrong and nothing shows it.

**Origin search** is done by the PC *[D: 404160, 40D110; E: `origin`]*:

1. The PC sends a target far outside: screen x = 120, y = 80, and Z 50 mm above the present value.
2. The axes run into their limit switches at the far ends. **This works only if the switches work.** Z moves away from the lens.
3. When the position stands still, the PC declares it: X and Y from `[STAGE] Origin` in `semmgr.ini` (−0.75, −0.75), Z from `[STAGE] Origin_Z` in `adjust.ini` (48.75).
4. The stage returns to its earlier position.

- **The PC takes "the position no longer changes" as arrival.** If the stage sticks half way, the origin is set there and every limit is wrong. *[D: 40D110]*
- The backup floppy that may belong to Filipe's machine has the same Origin_Z, 48.75.
- For rotation, nothing moves. The present angle is simply called 0. *[D]*
