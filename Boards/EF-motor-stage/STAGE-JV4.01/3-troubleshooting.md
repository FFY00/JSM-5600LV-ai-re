# Troubleshooting the motor stage

Marks are explained in the [README](README.md#how-far-to-trust-each-statement). Nothing here has been tried on a machine.

> **⚠ Before any test:** take the specimen out if you can, and drive Z away from the lens. Watch the stage. **For tests of the link and the switches, take out fuse F2 (24 V for the motors) with the power off.** See [fuses](1-hardware.md#connectors-and-fuses). A stage that hits the lens or a detector can ruin both.

## Stop the stage

1. **Use the stop button of the PC software.** It sends `A`.
2. From a serial terminal: **a capital `A`, then Enter five times, then `A` again.** The first `A` works at once if the program listens. The Enters end a half-finished command. In the emulator this worked in all 1056 cases. *[E: `stop_first`]*
3. **Check that it stands still:** send `a` twice, a second apart. The numbers must be the same.
4. **If it still runs or does not answer, switch the microscope off.** The position is kept, but check it afterwards with an origin search.

Unplugging the serial cable or closing the program does **not** stop a running stage. *[E: `pc_silent`]*

**⚠ These leave a motor running, often without any sign on the PC:**

| Sent | What runs |
|---|---|
| A move during a backlash correction, **also from JEOL's software** | [Z towards the lens](2-operation.md#the-lost-letter), or Y |
| A number out of range with more numbers after it, `GM1000`, `27.25` | [Y](5-serial-protocol.md#a-refused-number) |
| `W` with a bad speed or angle | X, Y or both |
| `R` on a Z stage | Z |
| `n`, `F11`, `F13` on a Z stage | A running Z **ignores its limit switches.** After stopping, send `o` or switch off and on |

## First look

1. **PC settings.** `semmgr.ini`, section `[STAGE]`: `STAGE=ON` and the right `PORT`. After a standard installation it is OFF, and then the PC never talks to the stage.
2. **Close the JEOL software.** Connect a terminal at **19200 baud, 8N1, no flow control**.
3. **Send only a capital `C`.** Filipe's board should answer `2`.
4. **Send `a`.** The answer is X, Y and Z, 23 characters. Send it again. The numbers must stand still.
5. **Send `H` and `c`.** Both should answer `S`. A digit means that a limit switch is active.

These four letters never move anything. **Do not try other letters to see what they do.** Upper and lower case mean different things.

| Answer to `C` | Meaning |
|---|---|
| None | Wrong port, a null modem cable instead of a straight one, cable EF4, no 5 V, program not running, or **waiting for the rest of a command.** Press Enter five times and try again |
| Garbage | Wrong baud rate. After power-on it is always 19200 |
| `2` | XYZ, normal for link Z |
| `1` | EH board not seen: ribbon cable, EH supply |
| `3` with the link on Z | Both Z limit switches read as active at power-on. Look at the switch connector |

## First motor test

For the first time after a long rest or a repair. *[Order inferred from the firmware and drawings, not tried on a machine]* **Do not switch the microscope on before [Stage A of the measurement plan](../../../open-questions.md#stage-a--power-off-mains-unplugged-safe-several-are-prerequisites) is finished and good.** The supply voltages of its Stage B come before this test too.

> **⚠ HT off, chamber at air, specimen and holder out, backscatter detector out, tilt 0. Pull the stage out if its cables allow it, then it cannot hit the lens.** Keep one hand on the power switch and fingers off the moving parts. If anything is unexpected, switch off.

**A. Power off**

1. Turn the X, Y and Z knobs by hand. They should turn evenly. **If one is stiff, do not run its motor.**
2. Put X and Y near the middle, and Z far from the lens, about 35 mm.
3. Take out fuse F2 (24 V for the motors).

**B. Power on, motors dead.** PC software closed, [terminal](#first-look) at 19200 baud, straight cable.

4. Send `C`, `a`, `H` and `c`. Expected: `2`, 23 characters, `S`, `S`.
5. Turn each knob a little and send `a` after each. **Only that axis may change.** This tests the encoders. No change means a dead encoder.
6. [Press each limit switch by hand](#check-the-limit-switches). **Do not go on until all six are right.**

**C. Power off, F2 in, power on**

7. Feel the knobs gently. With current in the motors they should feel notched, [as Deben says of its Sprite](../../../Research/motor-stage.md#deben-sprite-manual-jv301). A free knob means that this motor gets no current *[I]*.
8. Send `P1`, `X20` Enter, and `A` after two seconds. Expected: X rises by 0.02 to 0.4 mm. Then `X-20` in the same way.
9. The same with `Y20` and `Y-20`.
10. Z: **first `Z-5`, away from the lens,** `A` after two seconds. `a` must rise by about 0.06 mm and the stage must really move away. Only then `Z5`.
11. [Test whether the switches also work without the program](#do-the-switches-also-work-without-the-program).
12. Short moves: read `a`, then use `GX` and `GY` with a number 1 mm higher. Measure with a ruler.

**D. JEOL's software, last**

13. Choose [any holder except SHX](2-operation.md#holder-3-shifts-z-by-10-mm). Wait 5 seconds after the start, because of the [lost letter](2-operation.md#the-lost-letter).
14. Do the origin search and watch every axis reach its end. **Turning the knobs with the power off has made the old position wrong,** so trust no limit of the PC before this.

Write down what you see. These would be the first real measurements.

## Do the switches also work without the program?

Not known, and worth testing once. While the program waits for the rest of a command, it does not watch the switches. *[E: `cut_command`]* So a switch that stops the motor then works without the program.

> **⚠ Chamber open, specimen out, X in the middle of its travel, a hand on the power switch.** Keep fingers away from the moving parts.

1. Send `M`. If it answers a magnification, set ×10,000 on the microscope, because `P1` alone is then not slow. Send `P1`, then `X50` Enter. X runs at about 0.02 to 0.05 mm/s. *[E: `range_test`]*
2. Send `Y` alone, without Enter. The program is now waiting.
3. Press the X switch at the end X is running to.
4. **The motor stops:** the switch also acts directly. **It runs on:** only the program protects the stage.
5. Send Enter five times, then `A`. **Here the `A` first would not help, because the program is waiting.** If it still runs, switch the power off.

Repeat for Y with `Y50`, then `X` alone. For Z use `Z-20`, which moves away from the lens, then `X` alone. The steps work in the emulator, but were not tried on a machine.

## Check the limit switches

**They are the only protection inside the controller, so test them first after any repair.** With the stage standing still and far from everything, press one switch at a time by hand, and send `H` (X, Y) or `c` (Z).

| Switch at the end | Answer |
|---|---|
| X largest / smallest | `H`: `1` / `2` |
| Y largest / smallest | `H`: `3` / `4` |
| Z away from the lens / near the lens | `c`: `3` / `4` |

Two at once give `5` to `8` (X and Y together) or `9` (both ends of one axis). *[F: 4A8A, 4B1B, tables A6D6 and A6F6]* `9` on an axis that is not at both ends means a fault in the wiring.

**A switch input stuck at active** blocks only its own direction, and the other direction still works. **An input stuck at free is invisible** until the axis hits its end. So the test by hand is the only way to find it. *[E: `stuck_switch`]*

**The end names are those of the controller.** On the screen, X and Y run the other way.

## By symptom

### The stage does not move, positions are shown

| Check | Points to |
|---|---|
| `H` or `c` gives a digit, and only one direction is dead | That limit switch or its cable |
| `H` or `c` gives a digit, but nothing is near an end | Switch stuck, or cable open |
| `H` or `c` gives `X`, `Y`, `M` or `Z` while the stage should move | The program is driving. **Fuses first:** F2 and F1 if all axes are dead, the four 1.6 A fuses of the motor if one is. Then the 24 V supply, the drive and the DAC |
| Z moves of more than 65 mm | [Creeps, may never arrive](5-serial-protocol.md#moves). Move in two steps |
| Targets below −99 mm in Z, below −999 mm in X or Y, or above 999 mm | Refused without a message. The position is probably wrong. Do an origin search |

### X or Y does not move at first, and works later

Reported twice on related machines, not yet seen on Filipe's: a JSM-5610 whose X and Y sometimes start only after a while, and a [JSM-6360 whose X motor](../../../Research/owners-and-repairs.md#stuck-x-motor-on-a-jsm-6360) often came back after hours with the power on. A new motor failed there too.

**Our firmware gives no reason for it:**

| Idea | Answer |
|---|---|
| A latched limit or stall | **No.** The program remembers neither. After 10 minutes stuck, the axis finished its move by itself as soon as it was free *[E: `stall_free`]* |
| Lost letter | **Unlikely.** It makes a motor run, not stand still |
| A limit switch that stays active | Blocks one direction only. **With both ends active, both are dead,** and `H` shows `9`. It works again as soon as the switch opens *[E: `stall_free`]* |
| Driven too far past the end | The way back stays open for the program *[E]*. The axis may be jammed mechanically *[I]* |

**So look at the hardware** *[I]*: stiff old grease, which the current in the resting motor slowly warms. A weak 24 V supply or an aged capacitor. A bad contact at a plug, fuse or limit switch. None of this is proven.

**Test while it is stuck,** before it recovers. Send `P1`, `X20` Enter, then `H`:

| `H` | Knob, turned gently | Points to |
|---|---|---|
| `1`, `2` or `9` | | Limit switch or its plug |
| `X`, position stands still | Free, no notches | No motor current: F2, the four fuses, 24 V, plug, drive |
| `X`, position stands still | Notched or stiff | Current is there: stiff mechanics, or one winding missing |
| `X`, position stands still | The knob is turning by itself | Encoder |

Then send `A`. **While an axis is stuck the program keeps pushing slowly for ever,** so it can start suddenly. Keep your fingers away and stop it before you go. Measure the 24 V cold, and again after an hour.

**Do not swap the X and Y plugs** as the owner of the JSM-6360 did. The program then moves the wrong axis and watches the wrong switches. To free an axis, switch off and turn its knob by hand, then do an origin search.

### It stops before the target, without a message

A limit switch was in the way. The program treats the move as finished. *[E: `switch_move`]* Send `H` or `c`.

### It creeps very slowly and never arrives

**The encoder of that axis gives no pulses.** The program restarts its slow start-up again and again, at speed value 4 of 255. It never gives up. *[F: 7B21; E: `encoder_dead`]* Send `A`. Then check the encoder, its cable and its HCTL-2000 (X, Y on EF, Z on EH). If the X and Y counters are in sockets, swap them and see if the fault moves.

### Z suddenly runs down after a move command

The [lost letter](2-operation.md#the-lost-letter). **Stop it at once.** It happens when a move is sent during a backlash correction. Wait longer next time.

### X and Y twitch when the PC software starts

Normal with a Z stage and the supplied settings: 0.05 mm, caused by [a command that the controller misreads](2-operation.md#the-lost-letter).

### Positions are wrong

| When | Likely cause |
|---|---|
| After the power was off | Stage was turned by hand, or IC5 did not keep its contents |
| X or Y off by 1.024 mm, or Z by 0.41 mm | The program missed a whole turn of the counter: axis moved too fast, for example by hand or in a broken command |
| By a changing amount | Lost pulses: encoder, cable, or slipping coupling |
| After an origin search | The stage did not reach its switches. The PC does not notice |
| **Z by 10 mm, or Z is −10.000 after starting the PC software with `RBACKLASH=0`** | [Holder 3, "SHX", was chosen](2-operation.md#holder-3-shifts-z-by-10-mm). Choose another holder, then do the origin search **again**, then choose the holder that is fitted. Changing the holder alone does not repair it. **Do not move Z towards the lens before** |

Cure: **origin search**, with the specimen holder out, the tilt at 0 and **any holder except SHX chosen.** Watch that all axes really reach their ends. When the origin is declared, with the axes still at their switches, the **PC screen** shows about x = 23.75, y = 25.75 and Z = 48.75. The **controller** itself (`a`) then answers −0.750, −0.750 and 48.750. It is the same place: x = 23 − X, y = 25 − Y. *[D: 40D110; E: `origin`]* Other values of `Origin` and `Origin_Z` in the settings change these numbers.

### Position is zero in all axes after every power-on

IC5 does not keep its contents. *[I]* It is a U632H64, a memory that saves itself when the supply falls. **Check the capacitor beside it first,** 100 µF, 16 V: [it supplies the energy for saving](../../../Research/motor-stage.md#position-memory-ic5). More than ten years without power can also empty the chip. Until it is replaced, do an origin search after every power-on. Another cause: the keypad input that means key `9` is stuck. Then the direction of R is also reversed. *[E: `keypad`]*

**After fitting a new IC5,** send `T` once and then do an origin search. Without `T` the program may [give nonsense](#answers-are-too-short-or-the-numbers-are-absurd), because it does not check what is in the chip. *[F: 87E7; E: `empty_memory`]*

### Backlash or speed settings are lost

Normal. The program writes its standard values at every power-on. *[F: 64C2 called at 9E0D; E: `power_cycle`]* The PC sends XY backlash again when its stage program starts, so **restart the PC software if the microscope was restarted.**

### Rotation goes on for ever

R has no limit switches. A speed command for R ends only with `A` or `R0`. *[F: 98E6]*

### An axis runs the wrong way, to its limit switch

**Encoder or motor connected the wrong way round.** The position then counts in the opposite direction, so the distance to the target grows and the program drives on until the switch. *[E: `reversed_encoder`]* It happens after a repair, or with a damaged encoder *[I]*.

1. Send `P1`, then `X20` CR, `A` after two seconds. For Z use `Z-5`, away from the lens. Expected: about 0.02 to 0.4 mm in X, less at high magnification, and 0.06 mm in Z. *[E: `range_test`]*
2. `a` must rise for X, Y and for `Z-5`.
3. If it falls: swap the two encoder signals or one motor winding. **Never test this near the lens.**

### Z moves to and fro around the target

The motor sounds busy at the end of a Z move, and `b` changes by a few hundredths of a millimetre for ever. *[E: `hunting`; seen only in the emulator]* Z is then too fast for the program's correction.

1. Send `A`.
2. Send `F7`, `50` CR, `2` CR. This lowers the largest Z speed and the start slope. In the emulator every move then ended. It is lost at power-off.
3. If it helps, note it: it says something about the real Z speed or the clock.

### Everything is very slow

| Check | Points to |
|---|---|
| `M` gives a high magnification | Normal. X and Y slow down with the magnification |
| `M` gives a magnification that is not set on the microscope | Cable EF5 or IC13. One data line stuck changes the value |
| `No mag`, and `P3` makes it fast | Someone sent `P0`, `P1` or `<` |
| `No mag`, `P3` helps only for a moment | A data line at the keypad port is stuck and "presses" `<` all the time *[E: `keypad`; I]* |

### Answers are garbled, but commands work

If IC6 was replaced by a W65C51N: [that type cannot work with this program](../../../Research/motor-stage.md#serial-chip-ic6). *[E: `sprite_driver`]*

### Answers are too short, or the numbers are absurd

`a` gives fewer than 23 characters, only spaces, or positions like −354587. **The contents of IC5 are damaged.** This happens with a new chip, or if IC5 did not save itself. Of 100 random contents in the emulator, 32 gave short answers and 25 wrong numbers. *[E: `empty_memory`]*

1. Send `T`. It sets all positions to 0.
2. Send `a`. Expected: three times `0.000`.
3. Do an origin search. **Until then every limit is wrong.**
4. If it comes back after the next power-off, check the capacitor beside IC5, then replace IC5.

The PC software does not cure it completely: its start commands repair X and Y, not Z. *[E: `empty_memory`]*

### The status is `L`

The port at 0800 reads 4. Meant for the keypad box, which is not fitted. A stuck line at IC11 or the white header can cause it. *[F: 4A8A; cause I]* How the PC software shows it is not known.

### The controller stops answering in the middle of work

| Test | Result | Means |
|---|---|---|
| Five CR, then `C` | Answers | It was waiting for the rest of a command: a lost or changed byte. Check cable and ground |
| The same | Nothing, but the stage finishes its move | Normal during a move: `C` is not answered then. Use `?` |
| The same | Nothing at 19200, but at another rate | `F8` was sent. Restart |
| The same | Nothing at all | 5 V, reset chip IC2, crystals, IC6 |

### The stage moved although nobody asked for it

- Another program, a modem search or a wrong baud rate sent bytes to this port. In about half of 200 trials 100 random bytes moved the stage. *[E: `noise`]* **Close every program that may open the port.**
- **A driver for "Deben" stages** in another program. It is made for the Sprite and [leaves motors running here](../../../Research/motor-stage.md#drivers-for-the-sprite-are-dangerous-here).
- A [refused number](5-serial-protocol.md#a-refused-number) in your own software.
- `F5` at the start of the PC software, see above.

## Fault table

Do the [first look](#first-look) first. Expected values are from the drawings and the program, not from a machine.

| Symptom | Likely cause | Next measurement | Expected | Suspect |
|---|---|---|---|---|
| No answer to `C`, all dead | Supply or processor | EF pads 5V to 0V | 5 V | A11 supply, SU1/SU2 shorted |
| | | IC2 pin 5 (reset) and pin 6 | One low, one high, both steady. **Pulsing = the watchdog resets again and again** *[I: usual pins of the ADM1232]* | IC4, IC5, IC7 |
| No answer, 5 V good | Serial link | TX on EF4 to GND | −5 to −12 V at rest, moves when `C` is sent | Level converter next to EF4, IC6, its crystal. [Not every new 65C51 works as IC6](../../../Research/motor-stage.md#serial-chip-ic6) |
| `C` gives `1` | EH not seen | Ribbon EH2, 5 V on EH | 5 V | Ribbon cable, EH |
| `C` gives `3`, link on Z | Both Z switches active | `c` with the plug EH1 pulled, power off first | Changes | Z switches, their common wire |
| All axes dead, status shows driving | 24 V missing | EF6 pin 2 to pin 1 | 24 V | F2, PS1, F1, and the fuse FS1 on EF itself |
| X and Y dead, Z runs | Drive of EF, or a common signal | ±15 V at EF6 pins 3, 6 | ±15 V | AD7 supply, IC20, IC17 |
| One axis dead | Fuse or motor | Four 1.6 A fuses, power off | Below 1 Ω | Fuse, then motor winding: two equal pairs *[I]* |
| | | DAC output while it runs | Changes with the speed | IC20 (EF), IC1 (EH) |
| | | Output of its AD654 | Pulses, faster with speed | AD654, CD4052 |
| Dead in one direction only | Switch | `H` or `c` | `S` | Switch, cable |
| Dead or slow in one speed range only | Capacitor or range switch | `M` first. **Answer `No mag`:** `X50` with `P1`, `P2`, `P3` in turn. **Answer a number:** `P3`, then `X50` at ×100, ×1000 and ×10,000 | `No mag`: 0.05, 0.22, 1 mm/s. Number: 0.93, 0.14, 0.04 mm/s *[E: `range_test`, calculated speeds]* | CD4052, its capacitors, IC21 |
| Creeps, position stands still | No encoder pulses | Both encoder signals at the HCTL-2000 | Two square waves | Encoder, its 5 V, cable |
| Position jumps to and fro by one step | One encoder signal missing | The same | Two square waves | Encoder, cable |
| Position jumps by 1.02 mm (X, Y) or 0.41 mm (Z) | Missed a turn of the counter | Turn slowly by hand | Steady count | HCTL-2000, its data lines |
| Runs away to a switch | Encoder reversed | [Test above](#an-axis-runs-the-wrong-way-to-its-limit-switch) | Position rises | Wiring |
| Position lost at power-off | IC5 | Note `a`, power off for a minute, `a` again | Same numbers | IC5, its capacitor |

**X and Y share the same circuits twice, and EH repeats them for Z.** Comparing the same point of a good and a bad axis is the quickest test.

## What to measure

| Where | Expected |
|---|---|
| EF, pads 5V and 0V | 5 V |
| EF6 pin 2 against pin 1 | 24 V *[S: 76]* |
| EF6 pins 3 and 6 against pin 4 | +15 V and −15 V *[S: 76]* |
| TX on EF4 against GND | Between −5 and −12 V at rest *[I: RS-232]* |
| Encoder signals at an HCTL-2000 while the axis turns | Two square waves, a quarter period apart |
| Speed DAC output while an axis runs | Not 0, and larger for a larger speed |

Write the results down with the board number. They would be the first real measurements for these pages.
