# How the motor stage works

Marks are explained in the [README](README.md#how-far-to-trust-each-statement). Positions are those of the controller unless "screen" is written.

> **⚠ A motor can keep running although the move looks finished or refused.** It then stops only at its limit switch, or not at all:
>
> - **A refused number:** the rest of the line is [read as new commands](5-serial-protocol.md#a-refused-number). `GM1000`, `27.25` runs Y.
> - **A move sent during a backlash correction:** the first letter is [lost](#the-lost-letter). `gZ20` runs Z towards the lens. **This one can also happen with JEOL's software.**
> - **`W` with a bad number** runs X and Y. **`R` on a Z stage** runs Z.
> - **`n`, `F11` or `F13` on a Z stage:** a running Z ignores its limit switches.
>
> **To stop:** the stop button of the PC software, or `A`, five times Enter, `A` in a terminal. Check that the position stands still. If not, switch the microscope off. Pulling the cable stops nothing.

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
- **The tilt is only a number that somebody typed.** On an XYZ stage nothing measures it, and an origin search sets it to 0. If the real tilt is larger, the PC allows too much. *[D: 402E10, 404810, 404160]*

### Ranges that the PC allows

For a JSM-5600 without tilt, in **controller** coordinates *[D: 404840, 40CB90]*. All tilts and the other models are in [pc-stage-limits.txt](listings/pc-stage-limits.txt).

| Holder number and name | Z | X | Y |
|---|---|---|---|
| 0: 10φ | 5 to 7 | 10 to 80 | 12 to 40 |
| | 7 to 14 | 3 to 80 | 10 to 40 |
| | 14 to 25 | 3 to 80 | 0 to 40 |
| | 25 to 50 | 10 to 80 | 0 to 40 |
| 1: 32φ, 2: 32φ with several stubs, 9, 11 | 7 to 25 | 3 to 80 | 0 to 40 |
| | 25 to 50 | 5 to 80 | 0 to 40 |
| 3: **SHX** | 8 to 14 | 10 to 80 | 10 to 40 |
| | 14 to 40 | 10 to 80 | 0 to 40 |
| 4: 51φ, 5: 76φ, 6: 76φ with several, 10 | 9 to 50 | 0 to 80 | 0 to 40 |
| 7: 102 mm wafer | 10 to 50 | 0 to 80 | 0 to 40 |
| 8: 127 mm wafer | 10 to 50 | 0 to 80 | 10 to 40 |
| 16 | 10 to 50 | 10 to 80 | 0 to 30 |

- The program takes a height correction off Z before it compares.
- Above the largest Z it refuses nothing new.
- **The manual is stricter,** because it also counts the specimen and the backscatter detector: [tilt, X and Y for each working distance](../../../Documents/manuals.md#how-far-the-stage-may-go). Its X and Y are controller coordinates *[I]*. **Follow the manual.**
- **Tilted to 90°, the manual allows only Y 20 to 25** (10 mm specimen) **or 9 to 25** (32 mm specimen). In the stage window that is y 0 to 5 or 0 to 16, so **a negative y is the forbidden side.**
- The names of 0 to 8 are those in JEOL's own list. What 9, 10, 11 and 16 are is not known.

### Holder 3 shifts Z by 10 mm

> **⚠ An origin search with holder 3, "SHX", chosen leaves Z wrong by 10 mm, on the side that hits the lens.** Both PC versions, 5.26 and 4.04, do it. Seen in a simulation of the real PC programs with this firmware, not on a machine.
>
> **Choose any holder except SHX before *Stage Initialize*.** Afterwards choose SHX, if it is fitted, with the stage standing still.

When SHX is chosen on an XYZ stage, the PC takes 10 mm off the Z of the controller, with the command `e`. When another holder is chosen, it adds them again. *[D: 404530, constant 4181D4]* So SHX is probably 10 mm higher than the others *[I]*. This can go wrong:

| What happens | Result |
|---|---|
| **Origin search while SHX is chosen,** 5.26 and 4.04 | The PC sends `e48.756`, but SHX needs 38.75. **Z then shows 10 mm more room than there is.** The PC accepted Z = 8.1, and the stage went 10 mm closer to the lens than with the right origin *[simulated; D: 40D110 does not look at the holder]* |
| **SHX is chosen while the stage moves** | The controller loses the `e`. **Z again shows 10 mm too much** *[E: `byte_in_move`; whether the PC allows it is not known]* |
| **5.26 starts with SHX saved and `RBACKLASH=0`** | It has not read the position yet and sends `e-10.000`. **The controller's Z becomes −10.000,** whatever it was. This error is on the safe side: the stage stays further from the lens than shown. Moves of X and Y alone are refused, because Z looks too small. **The origin search that you then need leads to the first case, unless you choose another holder first** *[D: 401010, 404530; E: `holder3`; simulated]* |
| The same with the supplied `RBACKLASH=5` | Z stays right, by luck. The [stray backlash loop](#the-lost-letter) at start swallows the `e` *[E: `holder3`; simulated]* |
| 4.04 starts with SHX saved | Z stays right, it sends no `e` *[simulated]* |

**To repair a wrong origin:** choose another holder, then do the origin search **again**. Changing the holder alone only adds 10 to the wrong number.

**Keep `RBACKLASH=5` if SHX is saved.** The saved number is `HOLDER` in section `[STAGE]` of `seminfo.ini`.

Before the origin search both versions tell you to remove the specimen holder, and 4.04 also to set the tilt to 0. **Do both.**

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

- **During the backlash correction of the PC software.** `MS.EXE` accepts a new move meanwhile. *[D: 402E10 does not look at 41CC1C]* See the table below.
- **Right after the PC software has started,** with an XYZ stage. The PC then sends `F5` and `5`, meant as "rotation backlash 5°". Without a rotation axis the controller ignores `F5` and takes the `5` as `L`. *[F: 6026; E: `pc_start`]*

**Does the rest of the PC software 5.26 prevent it?** `MS.EXE` reports "correction running" (message E6) to the other programs. *[D: 4040D0]* **The original JSM-5600 software 4.04 does not prevent it either,** see below the table.

| Program | What it does with the report |
|---|---|
| Main program `Jsm5000.exe` | **Ignores it.** Its stage position boxes and image moves stay usable *[D: Jsm5000 4B4CD3, case E6 is the empty default 4CB638]* |
| `SEM32.DLL`, which passes the moves on | No check *[D: SEM32 100258B1, 10025385]* |
| Stage window `941Stage.exe`, where the correction is started | **Hides its own move buttons and shows only Stop until the end** *[D: 941Stage 409B5F, 409E19, 40971A]*. Its map and other controls were not all checked |

Software 4.04, checked in the same places:

| Program | What it does with the report |
|---|---|
| Main program `JSM5000.exe` | **Ignores it.** Its stage handler knows only E0 to E4 *[D 4.04: 53F5F8]* |
| `MS.EXE` | Sends the report, but its own move routine does not look at it *[D 4.04: 406620, 4042C0]* |
| Stage window `941Stage.exe` | The same as in 5.26: hides its move buttons and shows Stop until the end *[D 4.04: 408BBB, 409197]* |

So during a correction, do not touch the stage controls of the main window. **The correction that comes with the program start is not reported at all.** *[D: 401010]*

**How long is the danger?** *[C, E: `speeds`]*

| Correction | About |
|---|---|
| At program start, X and Y by 0.05 mm | 2 s |
| "Backlash correction" with the supplied settings | 3 s |
| The same with 0.5 mm | 4 to 7 s |

**How to avoid it:**

1. After starting the PC software and after a backlash correction, wait until the stage is quiet and the numbers stand still.
2. If you write your own program, send `A` and wait 0.3 s before every `G`, `g` or `k`. This gave the right move in the emulator. *[E: `lost_letter`, last line]*
3. `RBACKLASH=0` in `semmgr.ini` avoids the loop at start on a Z stage. *[E: `pc_start`]* Not tried on a machine, and wrong for a rotation stage. **Not with holder 3 (SHX) saved,** see [above](#holder-3-shifts-z-by-10-mm).

## Speed commands

`X`, `Y`, `Z`, `R` and `W` set a speed in percent. **The stage then runs until `A`, a speed of 0, another command for it, or a switch.** *[F: 994B to 9B2F]* A new speed is taken over without a ramp, also in the opposite direction. *[E: `speed_sequence`]* `W` with a bad angle or speed does **not** stop, it runs. `R` on a Z stage drives Z. See the [protocol](5-serial-protocol.md#speeds).

How fast that is depends on the magnification code, which comes from the image board on EF5 *[S: 76]*: with a valid code, the program slows down as the magnification rises. `P1` and `P2` then mean 50 % and 70 % of that speed. Without a code it uses the range set with `P`. *[F: 91EB, 94DE; E: `ranges`]* `d` and `l` slow or speed up Z and R, but only with a valid code.

### Expected speeds

**Calculated from the program, not measured.** The program turns a speed into a DAC value with one fixed factor for each range: 100, 460, 2100 and 10000. *[F: 91EB, 8A7C]*

| Range | Set with | Speed for one DAC step | At the largest value, 200 |
|---|---|---|---|
| 3, fastest | `P3`, power-on | 0.01 mm/s | **2 mm/s** |
| 2 | `P2` | 0.0022 mm/s | 0.43 mm/s |
| 1 | `P1` | 0.00048 mm/s | 0.095 mm/s |
| 0 | `P0`, `<`, or a high magnification | 0.0001 mm/s | 0.02 mm/s |

X and Y at 100 %, with a magnification code *[F: table at AD15; C]*:

| Magnification | Speed |
|---|---|
| ×100 and less | 2 mm/s |
| ×1000 | 0.28 mm/s |
| ×10,000 | 0.09 mm/s |
| Above ×30,000 | 0.02 mm/s |

**How sure is this?**

- **The ratios between the ranges are firm.** They fit four capacitors in steps of about 4.7, and the photo shows four for each axis. *[F, P]*
- **The unit mm/s is inferred, and Deben's own figures support it.** The program does not name it. But the manual of its sister product, the Sprite, gives [about 2.5 mm/s for speed code 255](../../../Research/motor-stage.md#deben-sprite-manual-jv301). Our factor gives 2.55. *[I]*
- **Z is a guess:** 0.8 mm/s at most, if its motor and encoder are of the same type as those of X and Y. Then `Z20` moves at about 0.16 mm/s, or 1 mm in 6 seconds. *[I]*

Times for whole moves *[C, E: `speeds`]*. The unknown processor clock changes them by less than 15 %:

| Move | About |
|---|---|
| X by 1 mm | 3 s |
| X by 5 mm | 5 s |
| X by 25 mm | 15 s |
| Z by 10 mm | 15 s, as unsure as the Z speed |

**The end of a Z move** depends on how fast Z really is. If Z does more than about 1.5 mm/s, or the clock is only 1 MHz, the emulator shows Z [moving to and fro around the target](3-troubleshooting.md#z-moves-to-and-fro-around-the-target). X and Y never did this. *[E: `hunting`]*

**Z moves of more than 65 mm creep** and may never end. *[E: `long_z`]* The longest Z move the PC asks for is 50 mm, in the origin search. *[D: 404160]*

An axis with a dead encoder creeps at DAC value 4, about 0.04 mm/s in the fastest range. That is 2.4 mm in a minute. *[C]*

**Check it:** with the specimen out, time 5 mm in X with a stopwatch.

## Position and origin

The controller has no reference mark. It counts from the last known position. *[F: 87E7]*

- **Power off and on:** the position is kept. *[E: `power_cycle`]*
- **Power fails during a move:** the position is then wrong by about 0.02 to 0.05 mm, the way the axis ran since the last reading. After the restart the motors are off. *[E: `power_loss`]*
- **Stage moved by hand with the power off, lost encoder pulses, or a new IC5:** the position is wrong and nothing shows it.

**Origin search** is done by the PC *[D: 404160, 40D110; E: `origin`]*:

1. The PC sends a target far outside: screen x = 120, y = 80, and Z 50 mm above the present value.
2. The axes run into their limit switches at the far ends. **This works only if the switches work.** Z moves away from the lens.
3. When the position stands still, the PC declares it: X and Y from `[STAGE] Origin` in `semmgr.ini` (−0.75, −0.75), which are **controller positions**, so the screen then shows x = 23 + 0.75 = **23.75** and y = 25 + 0.75 = **25.75**; Z from `[STAGE] Origin_Z` in `adjust.ini` (48.75).
4. The stage then goes to the **middle, X = 23, Y = 25 and Z = 20** (screen 0, 0), **not back to where it was.** It moves all axes at once, so nothing tall may stand in the way. *[D: 40CD90; E: `origin`]*

- **The PC takes "the position no longer changes" as arrival.** If the stage sticks half way, the origin is set there and every limit is wrong. *[D: 40D110]*
- Filipe's machine had the same Origin_Z, 48.75, on its [backup floppy](../../../sem-ffy00-adjustment-2002.md) and in 2002.
- For rotation, nothing moves. The present angle is simply called 0. *[D]*
