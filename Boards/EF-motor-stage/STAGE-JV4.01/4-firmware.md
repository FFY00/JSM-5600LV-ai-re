# Firmware reference

Addresses are those of the processor, which are the same as in `Output/Firmware/FFY00/EF/JV4.01-EF-IC4.bin`. Marks are explained in the [README](README.md#how-far-to-trust-each-statement).

## Program

| Item | Value |
|---|---|
| Processor | 6809 type |
| Program | 3000–A666 code, A667–AF57 constants and texts, FFF0–FFFF vectors. The rest is empty (FF) |
| Start | 3000, then main loop 9D55 |
| Interrupts | FIRQ (3076): received byte into a buffer of 2048 at 1928. **No check for a full buffer.** IRQ (6B56) does nothing |
| Version | The label says JV4.01. The program itself says "STAGE CONTROL Version 0.0" *[F: 6178]*. Deben's Sprite controllers carry [JV3.01 and JV3.14](../../../Research/motor-stage.md) |
| Language | C, compiled without optimisation. Decimal numbers use 4 bytes: exponent, then 3 bytes of signed fraction |
| Constants | Kept as text, for example "0.00025", and converted at start |

Everything runs in one loop. A command that waits for a number stops that loop, and with it the watch on the limit switches. *[F: 414E]*

## Commands

**All commands, answers, limits and examples are in [5-serial-protocol.md](5-serial-protocol.md).** The routines behind them are in [6-reference.md](6-reference.md#commands).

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
| A refused number leaves the following ones unread | They are [taken as commands](5-serial-protocol.md#a-refused-number) | 4C53, 4E34, 5158 |
| `W` with a bad number runs all the same | X or X and Y run at a speed left from before | 9B2F |
| `F8` without a number uses the last whole number that was read | The [baud rate can change](5-serial-protocol.md#settings), and the connection is lost | 6266 |
| `n` and `F1` accepted on a Z stage | [Z switches no longer stop a running Z motor](5-serial-protocol.md#never-send-these) | 6635, 5C6C |
| `R` accepted on a Z stage, `Z` without Z | Drives the common output | 9A3D, 9AB6 |
| Distance × 500 does not fit in 16 bits | Z moves above about 65.5 mm creep. X and Y are limited to 10 mm for this step and are safe | 7514 |
| Z correction can be larger than the target zone | [Z moves to and fro](3-troubleshooting.md#z-moves-to-and-fro-around-the-target), if Z is fast or the clock slow | 7514 |
| Contents of IC5 not checked at start | [Too short answers, absurd positions](3-troubleshooting.md#answers-are-too-short-or-the-numbers-are-absurd) after a new or damaged chip | 87E7, 9CA0 |
| Three constants in a foreign number format | None | AD2D, AD31, AF50 |

## Routines and variables

All of them are listed in [6-reference.md](6-reference.md).

**Magnification code (0E0C):** the lower 5 bits choose 18 to 170, bits 5 to 7 multiply by 1, 10, 100, 1000 or 10000. Above 87 hex it counts as "No mag". All 136 codes are in the [emulator results](listings/emulator-results.txt). *[F: 94DE; E: `mag_codes`]*

## Listings

| File | Contents |
|---|---|
| [STAGE-EF-IC4-JV4.01.asm](listings/STAGE-EF-IC4-JV4.01.asm) | Full disassembly with constants |
| [STAGE-EF-IC4-JV4.01.pseudo.c](listings/STAGE-EF-IC4-JV4.01.pseudo.c) | Readable version. A reading aid with small flaws. When in doubt, the .asm is right |
| [emulator-results.txt](listings/emulator-results.txt) | Output of all scenarios |
| [pc-stage-limits.txt](listings/pc-stage-limits.txt) | Ranges of Z, tilt, X and Y that JEOL's program allows for each holder |

## Emulator

Needs Python 3 and a C compiler. Run from the `Output` folder. All 56 scenarios take about four minutes. Add names to run only some, for example `long_z hunting`.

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
python3 Tools/m6809dis.py Firmware/FFY00/EF/JV4.01-EF-IC4.bin /tmp/stage.asm --code 3000-A666 --end AF57 --table AEEA-AF4F --data 33A6-33A9 --data 33B9-33C0 --data 3772-377D --dp 10 --names Boards/EF-motor-stage/STAGE-JV4.01/listings/names.txt
```

```bash
python3 Boards/EF-motor-stage/STAGE-JV4.01/tools/stage_pseudo.py Firmware/FFY00/EF/JV4.01-EF-IC4.bin Boards/EF-motor-stage/STAGE-JV4.01/listings/names.txt /tmp/stage.c
```
