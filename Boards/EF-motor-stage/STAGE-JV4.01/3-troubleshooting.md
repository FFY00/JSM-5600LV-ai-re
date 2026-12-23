# Troubleshooting the motor stage

Marks are explained in the [README](README.md#how-far-to-trust-each-statement). Nothing here has been tried on a machine.

> **⚠ Before any test:** take the specimen out if you can, and drive Z away from the lens. Watch the stage. **For tests of the link and the switches, take out fuse F2 (24 V for the motors) with the power off.** See [fuses](1-hardware.md#connectors-and-fuses). A stage that hits the lens or a detector can ruin both.

## Stop the stage

1. **Use the stop button of the PC software.** It sends `A`.
2. From a serial terminal: **press Enter five times, then a capital `A`.** The Enters end any half-finished command. In the emulator this worked in all 31 cases. *[E: `rescue`]*
3. **If it still runs, switch the microscope off.** The position is kept, but check it afterwards with an origin search.

Unplugging the serial cable does **not** stop a running stage. *[E: `pc_silent`]*

## First look

1. **PC settings.** `semmgr.ini`, section `[STAGE]`: `STAGE=ON` and the right `PORT`. After a standard installation it is OFF, and then the PC never talks to the stage.
2. **Close the JEOL software.** Connect a terminal at **19200 baud, 8N1, no flow control**.
3. **Send only a capital `C`.** Filipe's board should answer `2`.
4. **Send `a`.** The answer is X, Y and Z, 23 characters. Send it again. The numbers must stand still.
5. **Send `H` and `c`.** Both should answer `S`. A digit means that a limit switch is active.

These four letters never move anything. **Do not try other letters to see what they do.** Upper and lower case mean different things.

| Answer to `C` | Meaning |
|---|---|
| None | Wrong port, cable EF4, no 5 V, program not running, or **waiting for the rest of a command.** Press Enter five times and try again |
| Garbage | Wrong baud rate. After power-on it is always 19200 |
| `2` | XYZ, normal for link Z |
| `1` | EH board not seen: ribbon cable, EH supply |
| `3` with the link on Z | Both Z limit switches read as active at power-on. Look at the switch connector |

## Do the switches also work without the program?

Not known, and worth testing once. While the program waits for the rest of a command, it does not watch the switches. *[E: `cut_command`]* So a switch that stops the motor then works without the program.

> **⚠ Chamber open, specimen out, X in the middle of its travel, a hand on the power switch.** Keep fingers away from the moving parts.

1. Send `P1` Enter for a slow range, then `X50` Enter. X runs slowly.
2. Send `Y` alone, without Enter. The program is now waiting.
3. Press the X switch at the end X is running to.
4. **The motor stops:** the switch also acts directly. **It runs on:** only the program protects the stage.
5. Send Enter five times, then `A`. If it still runs, switch the power off.

Repeat for Y with `Y50`, then `X` alone. For Z use `Z-20`, which moves away from the lens, then `X` alone. The steps work in the emulator, but were not tried on a machine.

## Check the limit switches

**They are the only protection inside the controller, so test them first after any repair.** With the stage standing still and far from everything, press one switch at a time by hand, and send `H` (X, Y) or `c` (Z).

| Switch at the end | Answer |
|---|---|
| X largest / smallest | `H`: `1` / `2` |
| Y largest / smallest | `H`: `3` / `4` |
| Z away from the lens / near the lens | `c`: `3` / `4` |

Two at once give `5` to `8` (X and Y together) or `9` (both ends of one axis). *[F: 4A8A, 4B1B, tables A6D6 and A6F6]* `9` on an axis that is not at both ends means a fault in the wiring.

**The end names are those of the controller.** On the screen, X and Y run the other way.

## By symptom

### The stage does not move, positions are shown

| Check | Points to |
|---|---|
| `H` or `c` gives a digit, and only one direction is dead | That limit switch or its cable |
| `H` or `c` gives a digit, but nothing is near an end | Switch stuck, or cable open |
| `S` before, `X`, `Y`, `M` or `Z` while it should move | The program is driving. **Fuses first:** F2 and F1 if all axes are dead, the four 1.6 A fuses of the motor if one is. Then the 24 V supply, the drive and the DAC |
| Moves of over 99 mm below or 999 mm above | Refused without a message. The position is probably wrong. Do an origin search |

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

Cure: **origin search**, with the specimen out. Watch that all axes really reach their ends. Afterwards the PC must show about x = 23.75, y = 25.75 at the switches and Z = 48.75.

### Position is zero in all axes after every power-on

IC5 does not keep its contents. *[I]* It is a U632H64, a memory that saves itself when the supply falls. Until it is replaced, do an origin search after every power-on. A new, empty chip is no problem: the program writes its settings itself. *[F: 64C2, 8837, 9CA0]*

### Backlash or speed settings are lost

Normal. The program writes its standard values at every power-on. *[F: 64C2 called at 9E0D; E: `power_cycle`]* The PC sends XY backlash again when its stage program starts, so **restart the PC software if the microscope was restarted.**

### Rotation goes on for ever

R has no limit switches. A speed command for R ends only with `A`. *[F: 98E6]*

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
