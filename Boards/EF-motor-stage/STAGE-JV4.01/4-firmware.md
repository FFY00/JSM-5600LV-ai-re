# Firmware reference

Addresses are those of the processor, which are the same as in `Output/Firmware/FFY00/EF/JV4.01-EF-IC4.bin`. Marks are explained in the [README](README.md#how-far-to-trust-each-statement).

## Program

| Item | Value |
|---|---|
| Processor | 6809 type |
| Program | 3000–A666 code, A667–AF57 constants and texts, FFF0–FFFF vectors. The rest is empty (FF) |
| Start | 3000, then main loop 9D55 |
| Interrupts | FIRQ (3076): received byte into a buffer of 2048 at 1928. **No check for a full buffer.** IRQ (6B56) does nothing |
| Version | The label says JV4.01. The program itself says "STAGE CONTROL Version 0.0" *[F: 6178]* |
| Language | C, compiled without optimisation. Decimal numbers use 4 bytes: exponent, then 3 bytes of signed fraction |
| Constants | Kept as text, for example "0.00025", and converted at start |

Everything runs in one loop. A command that waits for a number stops that loop, and with it the watch on the limit switches. *[F: 414E]*

## Commands

**19200 baud, 8N1.** Plain text. A number ends with CR (Enter). A comma counts as CR. *[F: 4103]* There is no confirmation, no checksum and no error answer.

### Safe: questions

| Send | Answer |
|---|---|
| `C` | `1` XY, `2` XYZ, `3` XY and R |
| `?` | X, Y, space, XY status. 17 characters |
| `a` | X, Y, Z. 23 characters |
| `h` | X, Y, R. 21 characters |
| `b` / `i` | Z / R and its status. 9 / 7 characters |
| `H` | XY status |
| `c` / `j` | Z / R status |
| `M` | Magnification, or `No mag` |

**Status:** `S` still, `X`, `Y`, `M` (both), `Z` or `R` moving, a digit for [active limit switches](3-troubleshooting.md#check-the-limit-switches), `E` axis not fitted, `L` when address 0800 reads 4 (meaning unknown). The switch digit hides the movement. *[F: 4A8A, 4B1B, 4B86]*

### Stop

| Send | Effect |
|---|---|
| `A` or `9` | Stops all axes. No CR |
| `T` | **Do not use.** Sets all positions to 0 and all settings to standard |

### Move to a position

| Send | Effect |
|---|---|
| `GM` x CR y CR | X and Y, with backlash correction |
| `GX` x CR, `GY` y CR | One axis, direct |
| `gM` x CR y CR z CR | X, Y, Z, with backlash correction |
| `gZ` z CR | Z, direct |
| `kM` x CR y CR r CR, `kR` r CR | The same with rotation. Takes the shorter way round |
| `L` | Backlash loop X and Y |
| `w`, `v` | Backlash loop X, Y, Z / X, Y, R |
| `x`, `y`, `z`, `r` | Backlash loop for one axis |

Accepted: X, Y −999 to 999, Z −99 to 999, R 0 to 999 (use 0 to 360). Outside, or without a number, nothing happens and nothing is reported. *[F: 4C53, 4E34, 5158, limits from 8837; E: `bad_input`]*

- **Any other letter after `g` still moves Z.** `gX3` drives Z to 3. *[F: 4E34; E: `bad_input`]*
- Over about 65 mm distance, Z creeps at speed value 2. A calculation overflows. The normal travel is shorter. *[E; cause I]*

### Run at a speed

| Send | Effect |
|---|---|
| `X`, `Y`, `Z`, `R` with n CR | −100 to 100 percent. **Anything else counts as 0, stop** |
| `W` speed CR angle CR | 0 to 100 percent, 0 to 359°. 0° is +X, 90° is +Y |
| `P` n | Range for X and Y without magnification code: 1 to 3 |
| `d` n / `l` n | Range for Z: 75, 175, 250 / R: 29, 23, 68 for n = 1, 2, 3 |
| `<`, `>` | Range down, up |

### Set a position without moving

| Send | Effect |
|---|---|
| `O` x CR y CR | Stops, then "you are now at x, y" |
| `e` z CR | The same for Z, −99 to 999 |
| `m` r CR | The same for R, 0 to 999 |

**A wrong value here makes every limit of the PC wrong.**

### Settings: `F` and a digit

| Send | Setting | Standard |
|---|---|---|
| `F1` n | Axes: 1 XY, 2 XYZ, 3 XYR | Found at power-on |
| `F2` four numbers | XY speed: largest, ramp up, smallest, ramp down | 200, 10, 5, 200 |
| `F3` v CR | XY backlash in mm. Negative values work | 0.5 |
| `F4` v CR | Z backlash. **Only read if the stage has Z** | 0.5 |
| `F5` v CR | R backlash. **Only read if the stage has R** | 5 |
| `F6` | Shows the version, then waits for any key | |
| `F7` | Z or R speed and ramp | 200 / 68, 10 |
| `F8` v CR | Baud rate | 19200 |
| `F9` | Standard values | |
| `F0` | A switch whose use was not traced | |

All of these are lost at power-off. *[F: 6655, 64C2]* `0` is the same as `F`. `n` and `o` tell the program that it has R or Z, whatever is fitted.

A keypad gives the same commands with digits: 1 to 4 as `X`, `Y`, `Z`, `P`, 5 as `L`, 7 as `G`, 8 as `g`, 9 as `A`, 0 as `F`. *[F: 9D55, A686]* **So a stray digit on the serial line is a command too.**

## What `MS.EXE` 5.26 uses

`A C ? a h`, `GM GX GY gM gZ kM kR`, `Z R W P d l`, `L w`, `O e m`, `F3 F4 F5`. It never uses `H`, `b` and `c`, so **it never sees an active limit switch as such.** For an XY stage the status is part of the `?` answer, and is not treated as a fault. *[D: 4102F0 and its callers, 40D110]*

| Point | PC | Controller | Fits? |
|---|---|---|---|
| Baud rate and format | 19200, 8N1 | The same after power-on | Yes |
| Length of `?`, `a`, `h` | 17, 23, 21 | The same | Yes |
| Stage types | 1 to 8 | Only 1 to 3 | Yes |
| `O`, `e`, `m` | One CR too many | The extra CR is ignored | Yes |
| `F5` on a stage without R | Sent at every start | **Reads the number as a new command** | **No** |
| Move during a backlash loop | Allowed | **Loses the first letter** | **No** |
| Meaning of `L`, `w` | "Backlash correction" | The same | Yes |

## Firmware faults

| Fault | Effect | Address |
|---|---|---|
| First letter lost after an aborted backlash loop | [Runaway axis](2-operation.md#the-lost-letter) | 5780, 57FD, 58C4, 59AD to 5B4E |
| `F4` and `F5` leave their number unread without that axis | The number is taken as commands | 5FBA, 6026 |
| Limit switches not watched while waiting for input | Axis runs on into its end | 414E, 419E |
| No time limit for input | One lost CR makes the controller deaf | 414E |
| No time limit for moves | Dead encoder: drives for ever, slowly | 7514 |
| Wrong letter after `g` or `k` accepted | Moves Z or R | 4E34, 5158 |
| Settings rewritten at power-on | Changes are lost | 9E0D |

## Main routines

| Address | Name in the listing | Use |
|---|---|---|
| 9D55 | `main` | Start, command table, limit switches and speed ramps for speed commands |
| 7514 | `move_axes` | All position moves. Input 1, 2, 3 = only fast, fast and fine, only fine |
| 4BFE | `goto_dispatch` | `G`, `g`, `k`. Repeats when aborted by another of them |
| 4C53, 4E34, 5158 | `cmd_G…`, `cmd_g…`, `cmd_k…` | Read and check the numbers |
| 6B60, 6EE2 | `read_encoders`, `counts_to_position` | Follow the 12-bit counters |
| 3FFE, 414E | `get_key_or_serial`, `wait_key` | Input |
| 96F4, 979A, 9840, 98E6 | `run_x` … `run_r` | Start a speed command |
| 94DE, 91EB | `read_magnification`, `automag_speed` | Speed from magnification |
| 64C2, 87E7, 9CA0 | `defaults`, `restore_position`, `check_offsets` | Power-on |

**Magnification code (0E0C):** the lower 5 bits choose 18 to 170 from the table at AD35, bits 5 to 7 multiply by 1, 10, 100, 1000 or 10000. Above 87 hex it counts as "No mag". *[F: 94DE]*

Main variables: position 125C, 126C, 127C; offsets 183C, 1840, 1844; target 17BC, 17C0, 17C4; stage type 11E2. The rest is in [names.txt](listings/names.txt).

## Listings

| File | Contents |
|---|---|
| [STAGE-EF-IC4-JV4.01.asm](listings/STAGE-EF-IC4-JV4.01.asm) | Full disassembly with constants |
| [STAGE-EF-IC4-JV4.01.pseudo.c](listings/STAGE-EF-IC4-JV4.01.pseudo.c) | Readable version. A reading aid with small flaws. When in doubt, the .asm is right |
| [emulator-results.txt](listings/emulator-results.txt) | Output of all scenarios |

## Emulator

Needs Python 3 and a C compiler. Run from the `Output` folder. All scenarios take about 5 seconds.

```bash
python3 Boards/EF-motor-stage/STAGE-JV4.01/tools/stage_sim.py Firmware/FFY00/EF/JV4.01-EF-IC4.bin
```

Try your own bytes without any risk before sending them to a real stage:

```bash
python3 Boards/EF-motor-stage/STAGE-JV4.01/tools/stage_sim.py Firmware/FFY00/EF/JV4.01-EF-IC4.bin --send 'gM5\r3\r2\r'
```

The program code, the counters, directions and switch inputs are real. The X and Y speeds are [calculated](2-operation.md#expected-speeds). **The clock, the speed of Z and R and the place of the switches are assumed.**

Make the listings again (needs `capstone`):

```bash
python3 Tools/m6809dis.py Firmware/FFY00/EF/JV4.01-EF-IC4.bin /tmp/stage.asm --code 3000-A666 --end AF57 --table AEE8-AF4F --names Boards/EF-motor-stage/STAGE-JV4.01/listings/names.txt
```

```bash
python3 Boards/EF-motor-stage/STAGE-JV4.01/tools/stage_pseudo.py Firmware/FFY00/EF/JV4.01-EF-IC4.bin Boards/EF-motor-stage/STAGE-JV4.01/listings/names.txt /tmp/stage.c
```
