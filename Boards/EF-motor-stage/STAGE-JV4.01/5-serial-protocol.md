# Serial protocol

Everything needed to write your own stage software. Marks are explained in the [README](README.md#how-far-to-trust-each-statement).

> **⚠ Nothing on this page was tried on a real stage.** It was read in the firmware and tested in the [emulator](4-firmware.md#emulator). The controller does not know where the lens and the detectors are. **Your software is the only protection.** Start with the specimen out and fuse F2 (24 V) removed, then with the stage far from everything.

## Quick start

1. **19200 baud, 8 data bits, no parity, 1 stop bit, no handshake.** After every power-on it is this rate again.
2. Wait 1 second after power-on.
3. Send five CR and `A`. This ends half commands and stops all motors.
4. Send `C`. The answer `2` means X, Y and Z.
5. Send `a`. The answer is `X Y Z` in mm, 23 characters.
6. Check your own limits. Send `A`, wait 0.3 s, then for example `gZ30.000` CR.
7. Ask `a` until the position is right.

A tested example: [stage_client.py](tools/stage_client.py).

## Rules that keep the stage safe

| Rule | Why |
|---|---|
| **Check every number before sending** | A refused number does not end the line. [The rest is read as commands](#a-refused-number) |
| **`A` and 0.3 s before every `G`, `g`, `k`** | [The lost letter](2-operation.md#the-lost-letter) |
| **Use `gZ`, not `gM`, close to the lens** | `gM` first goes 0.5 mm below the target |
| **Move Z away first, then X and Y, then Z to the target** | All axes start together, no path is kept |
| **Send whole commands at once** | While the controller waits for the rest, it does not watch the limit switches |
| **Never use `n`, `F1`, `T` or `F9`** | `n` and `F1` can [switch off the Z limit switches](#never-send-these) |
| **Set a time limit for every move** | The controller never reports a fault |
| **On any wrong answer: five CR and `A`** | Works from every state tried |
| **Only one program on the port** | 100 random bytes moved the stage in about half of 200 trials, and in 27 it kept running *[E: `noise`]* |

**Limits to use.** The firmware gives none. JEOL's program 5.26 uses *[D: 404840]*:

| Axis | Controller coordinates | Screen |
|---|---|---|
| Z | Never below 5 to 10 mm, depending on the holder. See [the table](2-operation.md#who-keeps-which-limit) | The same |
| X, Y | Depend on holder and Z. Origin is −0.75, −0.75 | x = 23 − X, y = 25 − Y |

Until the real stage was measured, stay well inside. If the position was not checked with an origin search, no limit is worth anything.

## Format

| Item | Rule |
|---|---|
| Letters | One byte each. Upper and lower case differ |
| End of a number | CR (0D). A comma does the same: `GM5,3,` is `GM5` CR `3` CR |
| End of a command without number | None |
| LF, space, `+`, unknown letters | Ignored, also inside a number. `GX1e1` is 11, not 10 |
| `~` | Deletes the last character |
| Digits | At most 7 characters, the rest is ignored. Use three decimals: `-12.345` |
| `-` | Only as the first character |
| Confirmation, error message, checksum | **None** |

*[F: 4103, 414E, 419E; E: `number_text`]* Without a number, the value 0 is **not** assumed for positions: `GX` CR does nothing. For the speeds `X`, `Y`, `Z`, `R` it means 0, stop.

**Outside a command, only about 50 of the 256 byte values do anything.** Digits do too, because the keypad uses them. *[E: `every_byte`]*

| Digit | Same as | Digit | Same as |
|---|---|---|---|
| `0` | `F` | `5` | `L`, **moves at once** |
| `1`, `2`, `3` | `X`, `Y`, `Z` or `R` | `7`, `8` | `G`, `g` |
| `4` | `P` | `9` | `A` |
| `-` | `O`, **waits for two numbers** | `6`, `.` | Nothing |

## Questions

They never move anything, and are also answered during a move.

| Send | Answer, `_` = space | Length |
|---|---|---|
| `C` | `2` | 1 |
| `?` | `__5.000___3.000_S` | 17 |
| `a` | `__5.000___3.000__20.000` | 23 |
| `h` | `__5.000___3.000___0.0` | 21 |
| `b` | `_20.000_S` | 9 |
| `i` | `__0.0_S` | 7 |
| `H`, `c`, `j` | `S` | 1 |
| `M` | `__1800`, `No_mag` | 6 |

*[E: `every_byte`, `reply_width`]* **`C` is not answered during a move.**

- **No CR at the end.** Count the characters.
- Every length is fixed. X, Y and Z have 7 characters with a space between them, R has 5.
- Large values lose decimals: `-100.50`, `-1234.5`. Digits are cut off, not rounded: −99.9996 is shown as `-99.999`.
- `-0.000` is possible.
- **A shorter answer to `a`** means damaged contents of IC5. See [troubleshooting](3-troubleshooting.md#answers-are-too-short-or-the-numbers-are-absurd).
- An axis that is not fitted answers `E`.

**Status letters** *[F: 4A8A, 4B1B, 4B86]*

| Letter | Meaning |
|---|---|
| `S` | Still |
| `X`, `Y`, `M` | X, Y or both are being driven |
| `Z`, `R` | Z or R is being driven |
| `1`, `2`, `3`, `4` in `H` or `?` | Switch at X largest, X smallest, Y largest, Y smallest |
| `5`, `6`, `7`, `8` | X and Y at once: 1+3, 2+3, 1+4, 2+4 |
| `3`, `4` in `c` or `b` | Switch at Z largest (away from the lens), Z smallest (**near the lens**) |
| `9` | Impossible combination, both ends at once. Wiring fault |
| `E` | Axis not fitted |
| `L` | Input 0800 reads 4. Meaning unknown |

A digit hides the moving letter. During the pause between the fast and the fine part of a move, `S` can appear for a moment. **So compare the position too.**

## Moves

| Send | Path | Numbers accepted |
|---|---|---|
| `GX` x CR, `GY` y CR | Direct | −999 to 999 |
| `GM` x CR y CR | Backlash value below the target first | −999 to 999 |
| `gZ` z CR | Direct | −99 to 999 |
| `gM` x CR y CR z CR | Backlash value below first, also in Z | as above |
| `kR` r CR | Direct, the shorter way round | 0 to 999 |
| `kM` x CR y CR r CR | With backlash | as above |

- **During a move only questions and `A 9 G g k` are heard.** Everything else is lost, including `C`. *[E: `byte_in_move`]*
- `G`, `g` or `k` during such a move stops it and starts the new one. **During a backlash loop the letter is lost.** *[F: 5780]*
- **Z moves of more than 65 mm do not work.** A 16-bit calculation overflows. `gZ66` recovers after a very long creep, `gZ80` was still creeping after 100 s. X and Y are not affected, `GX80` works. *[F: 7514; E: `long_z`]*
- `gX5` moves Z, not X. `kX5` turns R.

### A refused number

**A number out of range or an empty one ends the command. What follows is taken as new commands.** *[F: 4C53, 4E34; E: `refused_number`]*

| Sent | Result |
|---|---|
| `GM1000` CR `27.25` CR | `2` = Y at speed 7.25. **Y runs until its switch** |
| `GM1000` CR `5` CR | `5` = `L`, a backlash loop starts |
| `W50` CR `360` CR | Bad angle. **X runs at 50 %** |
| `W101` CR `45` CR | Bad speed. **X and Y run** at a random speed left in memory |

If the last number is the bad one, moves are safe: nothing happens. `W` is not.

## Speeds

| Send | Effect |
|---|---|
| `X`, `Y`, `Z`, `R` n CR | −100 to 100 %. Runs until stopped. **Positive `Z` goes towards the lens** |
| `W` s CR a CR | 0 to 100 % in the direction 0 to 359° |
| `P1`, `P2`, `P3` | Range for X and Y. `P0` or `P` CR gives the slowest range, larger digits and letters the fastest |
| `<`, `>` | One range slower, faster |
| `d1`, `d2`, `d3` | Z 75, 175, 250 % |
| `l1`, `l2`, `l3` | R 29, 23, 68 % |

What they really do *[F: 91EB, 6DC7; E: `ranges`, `mag_codes`]*:

- **The controller gets the magnification from the image board (EF5).** With a valid code it chooses the X and Y speed itself. `P1` and `P2` then mean 50 % and 70 % of it.
- **`d` and `l` work only with a valid code,** and both change the same value for Z and R. On a Z stage, `l` also slows Z.
- At 100 % the largest value is 200 of 255. See [expected speeds](2-operation.md#expected-speeds).
- **On a Z stage `R20` drives Z towards the lens.** Both letters use the same motor output. *[E: `wrong_axis`]*

**A running axis is stopped by** `A`, `9`, `G`, `g`, `k`, `O`, its speed 0, and its switch. **`e`, `m` and `T` do not stop it.** *[E: `set_details`]*

## Setting the position

| Send | Effect |
|---|---|
| `O` x CR y CR | Stops the stage, then sets X and Y |
| `e` z CR | Sets Z |
| `m` r CR | Sets R. **On a Z stage it sets Z** |

- Accepted: −99 to 999. **Exactly 999 means "leave it as it is".** `O999` CR `5` CR sets only Y.
- A bad number changes nothing. *[F: 5456, 55B0, 5698; E: `set_details`]*

## Settings

`F` and a digit. The normal values return at every power-on.

| Send | Numbers | Notes |
|---|---|---|
| `F2` max, up, min, down | 200, 10, 5, 200 | X and Y. Asks again until the value is small enough, and **is deaf until then.** Maximum 0 or slope 0: moves never end |
| `F3` v | 0.5 | X, Y backlash in mm. **No limit check.** `F31000` and `L` drive X and Y to their ends |
| `F4` v, `F5` v | 0.5, 5 | Z, R. **Only read on a stage with that axis** |
| `F7` max, up | 200, 10 | Z or R |
| `F8` v | 19200 | 50, 75, 110, 134, 150, 300, 600, 1200, 1800, 2400, 3600, 4800, 7200, 9600, 19200. Changes at once. A wrong value changes nothing |
| `F6` | | Waits for any key |
| `F0` | | Changes a variable that nothing uses |

An empty number keeps the old value. *[E: `menus`]*

## Never send these

| Send | Effect |
|---|---|
| **`n`, `F11`, `F13` on a Z stage** | The program believes that the stage has no Z. **A Z motor that is running is no longer stopped by its switches.** In the emulator Z was still pushing into its end after 20 s. `o` or a restart repairs it *[F: 98E6, 9D55; E: `type_changed`]* |
| `T`, `F9` | `T` sets all positions to 0, so every limit is wrong. Both reset the settings. `T` is right only after [a new or damaged IC5](3-troubleshooting.md#answers-are-too-short-or-the-numbers-are-absurd), followed by an origin search |
| `F2` with 0 or negative values | Moves do not end properly |
| `L`, `w`, `v`, `x`, `y`, `z`, `r`, `5` | Start a [backlash loop](2-operation.md#the-lost-letter). Wait until it is finished |

## Timing

The processor clock is not known. The emulator counts cycles *[E: `timing`]*:

| Event | Thousand cycles | At 1 MHz | At 2 MHz |
|---|---|---|---|
| One main loop, one byte is handled in each | 49 to 105 | 49 to 105 ms | 25 to 53 ms |
| First byte of an answer | 31 to 44 | 31 to 44 ms | 16 to 22 ms |
| `A` until the motor stops, from a speed command | 4 to 150, depends on where the loop is | up to 0.15 s | up to 0.08 s |
| `X20` CR until the motor starts | 190 | 0.19 s | 0.1 s |
| `gZ5.000` CR | 500 | 0.5 s | 0.25 s |
| `gM` with three numbers | 930 | 0.9 s | 0.5 s |

- **Wait 2 seconds before believing that a move is finished.** Before it starts, the status is `S` too.
- Ask at most every 0.2 s. JEOL's program asks every 0.3 s. *[D]*
- Up to 2047 bytes can wait. More are lost without a message. *[E: `overflow`]*
- Send nothing else while an `F8` with a wrong value shows its message, about 2 s.
- Z may end up to 0.02 mm off if the clock is slow. *[E: `client`, assumed Z speed]*

## Examples

`>` is sent, `<` is received, `⏎` is CR.

**Start and look**
```
> ⏎⏎⏎⏎⏎A
> C          < 2
> a          <   5.000   3.000  20.000
> H          < S
> c          < S
```

**Move X to 6 and Y to 4 mm, then Z to 25 mm**
```
> A                    wait 0.3 s
> GM6.000⏎4.000⏎       wait 2 s, then ask a and ? until 6.000 4.000 and S
> A
> gZ25.000⏎            wait 2 s, then ask a and b until 25.000 and S
```

**Run X slowly, then stop**
```
> P1
> X10⏎                 ask a every 0.2 s and compare with your limits
> A
```

**Set the origin,** as JEOL's program does. The specimen must be out, and the switches [tested](3-troubleshooting.md#check-the-limit-switches).
```
> A
> gZ70.000⏎            from Z = 20: away from the lens, to the switch. Less than 65 mm away
                       ask c until it says 3
> A
> GX-97.000⏎           from X = 5, to the switch at the smallest X
                       ask H until it says 2
                       position stands still without a digit: stop, fault
> A
> GY-55.000⏎           ask H until it says 8 = X and Y. Still 2 = Y is not there yet
> A
> O-0.750⏎-0.750⏎      only if these are the values of your semmgr.ini
> e48.750⏎             and of your adjust.ini
```
JEOL's program does not ask for the switches. Asking is safer. **X stays on its switch while Y runs, so 2 alone does not mean that Y has arrived.** *[E: `origin_example`]*

**Emergency:** five CR and `A`. No answer to `a` within 2 s: power off.

## The example program

[stage_client.py](tools/stage_client.py) follows the rules above. It refuses to move without limits, watches position and progress, and stops on any wrong answer. In the emulator it finished normal moves, and stopped the stage for a switch in the way, a dead encoder and a reversed encoder. *[E: `client`]* **It has never driven a real stage.**

Show the state. It moves nothing, but it stops a running stage:

```bash
python3 Boards/EF-motor-stage/STAGE-JV4.01/tools/stage_client.py /dev/ttyUSB0
```

A new version of your own can be tried on the emulator the same way: see `client` in [stage_sim.py](tools/stage_sim.py).
