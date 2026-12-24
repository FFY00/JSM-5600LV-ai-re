# Bus fault finding

> - **Only the small bus connectors and LEDs are used here.** The bus boards sit next to high voltage. On the BJ board read the [warning](../../Boards/BJ-high-voltage/HT-V1.18/1-hardware.md#dangerous-points-do-not-touch-do-not-probe) first, and prefer the connectors on FH, CD or FP.
> - **Plug and unplug with the power off.**
> - **Only listen. Never send.**

## Symptoms

| Symptom | Likely cause | Go to |
|---|---|---|
| **HT is on, and HT OFF in the program does nothing** | The bus has stopped, often because one board hangs | **[Get HT off first](#ht-is-on-and-the-pc-cannot-switch-it-off)** |
| Nothing responds to the PC, though the vacuum system may still run | The bus does not start. EVAC keeps pumping without it | [Find the missing board](#find-the-missing-board) |
| Everything stops responding after working for a while | A board dropped out, or AUTO hangs | [What you see](#what-each-failure-looks-like) |
| Everything stops for about 3 s, then works | One board restarted. Check its supply and reset | [What you see](#what-each-failure-looks-like) |
| Only one board does not respond | Its own fault, not the bus. If it were missing, all would stop | The page of [that board](../../Boards) |
| Low vacuum functions missing, the rest works | The LV board was not found at start-up | Switch HT off, check the board, then reset FIS. [Why HT off first](#fis-restarts-while-ht-is-on) |
| ACU functions missing, the rest works | The ACU was not found, or no kV has been set yet: it starts its options only at the first kV change. Any change of the scan mode also ends its external scan, without a message | Set the kV once. Otherwise check the board |
| With an airlock: the HT button of the PC does nothing after the airlock was pumped, **for switching off too** | EVAC V2.01 sends `6310` in place of `6304`, and the button needs state 4. *[F: 7316; E: airlock state set by hand in the emulator; the effect on the button is inferred]* | Ask with `63FF`: EVAC answers `6304` again. The start of the PC program does this. To switch HT off at once: key switch to START |
| **The PC shows "HT off" (HT Ready), but HT is on** | [FIS restarted](#fis-restarts-while-ht-is-on), or HT sent a [wrong message](3-messages.md#wrong-messages-from-the-ht-board) | HT button twice: ON, 3 s, OFF. If it does nothing: key switch to START |
| The PC shows "HT on", but HT is off | [The HT board restarted](#an-ht-board-that-restarts-does-not-say-so) | **Set the kV again before HT ON** |
| A single command had no effect | "Busy" from FIS, a refused value, or a lost message | [PC link](../pc-to-hardware/4-troubleshooting.md), [refusals](2-protocol.md#refusals) |
| Bus is fine, PC still gets nothing | FIS or the PC link | [PC link](../pc-to-hardware/4-troubleshooting.md) |

**Without an adapter:** look at the LEDs on FH (LD4), CD (LD2) and the FIS board (LD1, LD2). They only show that somebody sends. A bus that searches for a missing board flickers too. *[S: 21, 44, 49; I]*

## HT is on and the PC cannot switch it off

**When the bus stops, the PC shows no error.** It goes on showing "HT ON" and the last values, and HT really stays on. The HT button does nothing, and after about 9 s the PC may beep.

1. **Key switch to START for 1 to 2 s.** It switches HT off in hardware and also resets every board except the operation panel, so it cures a hang too. *[S: [the path](../../Hardware/power-on-and-interlocks.md#switching-ht-off-with-the-key)]*
2. **The program then shows "Disconnected!!" and closes itself.** Press OK. If it stays open, close it.
3. **When you start it again, untick "Image appears automatically"** in the windows Sample and Gun, before the vacuum is ready. If it is ticked, HT comes on by itself after the pump-down.
4. **If anything is unclear, or before anyone touches the machine:** key to OFF, main breaker off, mains plug out.

**What works while the bus is stopped** *[E: all six programs, HT on, EOS hung or its queue stuck, `eos_hangs`; not tried on a microscope]*

| Action | HT |
|---|---|
| **Key to START** | **Off** |
| VENT button on the front panel | Off in about 1 s, before a valve opens. **Not advised:** air enters while the filament is still warm, and the bus stays dead |
| HT OFF in the program, once or 5 times | **Stays on** |
| Vent in the program | **Stays on.** EVAC never gets it |
| Closing the program | **Stays on** |
| EVAC button | Stays on |
| Reset of FIS or the LV board alone | **Stays on.** After a FIS reset the program closes with "Disconnected!!", and shows "HT Ready" (off) when started again |
| HT button of the operation panel | There is none, and its keys go through the PC anyway |
| Waiting | Stays on. Nothing recovered in 5 minutes |

## Listen to the bus

**You need** a USB to RS485 adapter, best an isolated one. **Which one, where to connect and what to record: [practical guide](../../Research/communication.md#record-the-bus-a-practical-guide).** In short:

1. **Remove its terminator** (120 Ω, often a jumper) and pull-up resistors, if you can. With 120 Ω the idle voltage falls from about 1.9 V to 0.09 V, and the chips promise a clear signal only from 0.2 V.
2. **If the adapter has a "send enable" pin, tie it to "receive".** If not, never type in the terminal window.
3. **Pull the mains plug.** Connect in parallel with the cable:

   | Adapter | Bus connector |
   |---|---|
   | D+ (often A) | Pin 2 |
   | D− (often B) | Pin 3 |
   | GND | Pin 1 |

   Good places: **FP7** (free socket on the FP board), **AT3** (free, on the AT board), **CD4** when no AT board is fitted. No cable has to be removed there. **At CD4 [check pin 1 first](1-wiring.md#pin-1). Never use the reset plugs FP4 and FP5,** their pin 1 is no ground.
4. Start recording, then switch on.

```bash
python3 busdecode.py --listen /dev/ttyUSB0 --save bus.bin
```

**What does the recording say?** This lists what the machine did and what is not normal:

```bash
python3 buscheck.py bus.bin
```

What to expect in each situation: [normal recordings](6-normal-recording.md).

Run both in [`Tools`](../../Tools). The recorder needs `pyserial` and never sends. A terminal program with a hexadecimal view works too: 9600 baud, 8 data bits, no parity, 1 stop bit. Decode its file later with `busdecode.py --bin FILE`.

**Only nonsense?** Swap A and B. **Nonsense only in the first 6 s** is normal, several boards send `FA` at the same time.

**A healthy start looks like this:**

```
     5.095  log-in wanted (FA), 11 times in 0.55 s
     5.650  search in 1.70 s: 99 questions, last FB 7F. Answered: 22 EOS, 24 HT, 21 AUTO, 25 EVAC, 31 LV, 32 OPTION
     7.364  log-in finished: FIS, EOS, HT, AUTO, EVAC, LV, OPTION
     7.448  turns: 32 31
     7.456  LV    sends 7107 0007  chamber pressure
```

*From the [sample recording](listings/sample-capture.txt), made by the simulation.* The whole start-up list is in [scenarios.txt](listings/scenarios.txt) under `messages_terminus` and `start_filipe`.

**The recorder has been tried only on simulated data.** An adapter adds the load of one more board, at least 12 kΩ. That is harmless.

## Find the missing board

Zeros left out. Look at what repeats. The order depends on the FIS version.

**FIS V3.14, Filipe's machine** *[E: `ffy00_missing`, `ffy00_optional_dies`]*

| Repeats | Every | Missing |
|---|---|---|
| `FA FB 21` | 23 ms | **AUTO** (CD board) |
| `FA FB 21 21 FB 22` | 33 ms | **EOS** (CD board) |
| `FA FB 21 21 FB 22 22 FB 24` | 44 ms | **HT** (BJ board) |
| `FA FB 21 21 FB 22 22 FB 24 24 FB 25` | 54 ms | **EVAC** (FH board) |
| `... FB 25 25 FB 31` | 65 ms | **LV** (FP board), found earlier and now gone |

**FIS V1.32, terminus' machine** *[E: `missing_*`, `optional_dies`]*

| Repeats | Every | Missing |
|---|---|---|
| `FA FB 22` | 23 ms | **EOS** (CD board) |
| `FA FB 22 22 FB 24` | 33 ms | **HT** (BJ board) |
| `FA FB 22 22 FB 24 24 FB 21` | 44 ms | **AUTO** (CD board) |
| `FA FB 22 22 FB 24 24 FB 21 21 FB 25` | 54 ms | **EVAC** (FH board) |
| `... FB 25 25 FB 31` | 65 ms | **LV** (FP board), found earlier and now gone |

**Both versions**

| Repeats | Every | Meaning |
|---|---|---|
| Only `FA`, in two groups, never `FB` | 60 ms | **FIS** is dead, unplugged, or waits for its image memory |
| `25 21 24 22 20` or `25 24 22 21 20`, also with 31 or 32 in front | 27–38 ms | None missing, **the bus runs** |
| Nothing at all | | All boards without supply, line shorted, or adapter wrong |

**Rule: the last address after `FB` does not answer.**

**A broken cable can look like a missing board.** Everything behind the break is gone, and only the first missing board in the search order is shown:

| Shown as missing | Cable to check, besides the board |
|---|---|
| EOS or AUTO | NM6 to CD3 |
| HT | FH7 to BJ12, and NM7 to FH6 |

To tell the two HT cables apart, listen on FH7. If you see `FB` there, NM7 to FH6 is good.

*[I, from the [cable plan](1-wiring.md#cables)]*

Then check that board: supply, reset, processor, and at last its driver chip ADM485.

## Which board needs a reset?

**None, after a bus fault.** Every board comes back by itself, as soon as it answers again. *[E: `rejoin_*`, 90 of 90 runs]*

| What happened | Back after |
|---|---|
| FIS was reset alone | 7.6 s, all boards |
| AUTO, EOS, HT, EVAC or LV was reset alone | 2.6–3.1 s |
| Bus cable of one board out for 0.05 s | 0.2–0.5 s |
| Bus cable out for 0.5 s | 2.3–2.6 s after it is back |
| Bus cable out for 3 s, or no power for 3 s | About 2 s after it is back |

This was run with FIS V3.14, AUTO V2.05, EOS V1.34, HT V1.21, LV V1.07 and EVAC V2.01.

**A board that is still missing after 15 s has its own fault:** supply, cable, driver chip or a program that does not run. Reset that board, not FIS. If its reset does not help, resetting FIS will not help either. **The exception is a hung program.** The board is silent, or it answers but refuses every message, or it sends empty messages. It has no watchdog that restarts it, so it needs a reset. **If HT is on, [get it off first](#ht-is-on-and-the-pc-cannot-switch-it-off).**

**Plugging or unplugging cables with the power on was only simulated.** Do not do it on the microscope.

## What each failure looks like

| Failure | On the bus | Recovers? |
|---|---|---|
| EOS, HT, AUTO or EVAC missing at start | Search repeats for ever | When the board answers |
| Optional board missing at start | Nothing special. It is not in the list | Works without it |
| Optional board dies later | Its address 3 times (V3.14: 10 times), then up to 9 short log-ins `FA 20 22 ...` (V3.14: `FA 20 21 ...`) in 1 s, then the search repeats | When it returns, or after a FIS reset |
| A board restarts | The same, then a full search. 2.7 s for EVAC | By itself |
| FIS restarts | `20` ten times (3 times if AUTO V1.24 says it), then only `FA` for about 5 s, then a normal start | By itself |
| FIS dead or unplugged | Only `FA`, never `FB` | No |
| **EOS program hangs.** The image was being moved (joystick) 2 s after the focus wobbler was switched off, or during a kV change or lens reset with the wobbler on | Looks like a missing EOS: `FA FB 21 21 FB 22` every 33 ms with V3.14, `FA FB 22` every 23 ms with V1.32. LD1 on CD stays lit. **HT OFF from the PC does not work.** Seen in 10 of 20 tries with the wobbler switched off in JEOL's program while the joystick was held *[E: [`eos_hangs`](../virtual-microscope/listings/eos_hangs.txt), [EOS](../../Boards/CD-electron-optics/EOS-V1.34/4-firmware.md#firmware-faults)]* | **No.** [Key to START](#ht-is-on-and-the-pc-cannot-switch-it-off). **To avoid it: wobbler off, wait 3 s, only then move the image** |
| **A board is stuck at a length byte `FF` or `FE`** (very rare, follows from the next rows) | With `FE` that board sends without a pause, `F1 FE` every 256 bytes. With `FF` it sends an empty message, `F1 00`, at every turn. All boards lose their place, log in again after 1 to 3 s, and so on for ever. **HT OFF from the PC does not work.** [Details](#a-stuck-send-queue-blocks-the-bus) | **No.** Key to START |
| AUTO program hangs | One message and `F9`, over and over. Every 15 ms with V1.32, every round with V3.14 | No. Reset the CD board |
| LV program hangs | The same as for AUTO: it blocks all boards. HT OFF from the PC still worked in 37 of 37 tries, up to 7 s late *[E: LV V1.07, run by the LV work; V1.04 not tried]* | No. HT OFF first, key to START if it stays on. Then press S1 on the FP board |
| A report from a timer falls into a reply that is just being stored, in EOS or LV (rare) | EOS: the same old or meaningless messages at every turn of `22`, with no question before them. LV: pieces of old messages at the turn of `31`. *[E: [EOS](../../Boards/CD-electron-optics/EOS-V1.34/4-firmware.md#firmware-faults), [LV](../../Boards/FP-low-vacuum/LV-V1.07/4-firmware.md#a-pressure-report-can-break-the-send-queue)]* | EOS: no. HT off, then reset or restart the microscope. LV: usually by itself after 1 to 3 s. In rare cases it repeats one message for ever, or [stops the bus](#a-stuck-send-queue-blocks-the-bus) |
| The same fault in the HT board (V1.18 and V1.21, dangerous time below 0.1 ms) | HT reports are missing or wrong. **`4002` can be lost, so the PC keeps showing HT on.** HT OFF was carried out in most cases, but not if the board is [stuck at FF or FE](#a-stuck-send-queue-blocks-the-bus), which was found in V1.18 only. *[E: [HT](../../Boards/BJ-high-voltage/HT-V1.21/4-firmware.md#can-the-send-queue-get-stuck-for-good)]* | Usually with the next commands, always by a reset |
| The same fault in EVAC, only during a VENT or a switch of the LV mode | EVAC reports are wrong, the valves carry on. V2.01: the path is confirmed, but it never happened in about 580 000 timer interrupts. V2.07: expected to be the same *[I]*. *[[EVAC](../../Boards/FH-vacuum/EVAC-V2.01/listings/send-queue-race.txt)]* | By a reset |
| The same fault in the ACU, with its 4-byte and 8-byte messages | The ACU still carries out commands, but its own reports no longer arrive. **This includes the vent lock, so EVAC may allow or refuse venting wrongly.** *[E: [ACU](../../Boards/AT-accessories/ACU-V1.08/4-firmware.md)]* | Mostly only by a reset |
| The same fault in AUTO V1.24 and V2.05, only while timed reports are on (`4B80`, `1E07`, stigmator wobble) | AUTO carries out functions, but repeats old, mixed or empty messages, usually for some seconds. It can also [stop the bus](#a-stuck-send-queue-blocks-the-bus). Roughly 1 in 10 000 to 20 000 messages of 2 bytes *(calculated)*. **V1.24 can also hang** if the bus is silent and its queue is full, and then [blocks the bus](README.md#key-findings). *[E: [AUTO](../../Boards/CD-electron-optics/V50-AUTO-V2.05/4-firmware.md#interrupts-and-the-send-queue)]* | Usually by itself within seconds. If not: key to START |
| HT board queues two reports at once (rare) | One wrong message `nn 02`, sometimes one of 131 bytes. [Details](3-messages.md#wrong-messages-from-the-ht-board) | By itself |
| Message damaged for one board | One `F9`, then the message again, at once or a round later | By itself |
| Message damaged for all, sent by FIS V1.32 or AUTO V1.24 | Garbage instead of `F9`, the message again at once | By itself |
| Message damaged for all, sent by FIS V3.14, AUTO V2.05 or an H8 board | Garbage, then the next turn | **The message is lost** |
| Message too long for a board | Nothing | That board ignores it |

*[E: scenarios of the same kind in [scenarios.txt](listings/scenarios.txt)]*

**A driver chip that stays on** holds the line at one level, and nothing gets through. This was not simulated. To find it, unplug boards one after another with the power off, starting at the far ends, and look at the line each time. With a required board unplugged the bus will not run, but clean `FA` and `FB` bytes show that the line is free again. *[I]*

## A stuck send queue blocks the bus

All boards with this bus program keep their messages in a ring: one length byte, then the message. If two routines write at the same time, the ring breaks, and the board reads lengths from the middle of old messages.

**One owner of a JSM-5610LV describes something that looks like it:** all controls stopped and HT could not be switched off. That it was this fault is a guess. *[I]* See the [report](../../Research/software.md#5-a-jsm-5610lv-that-freezes-with-ht-on). Its authors blame fast changes of the magnification. **Fast magnification changes did not repeat it** in our simulation, without the PC program: HT OFF always worked, but up to 5.8 s late. *[E: [120 test series with Filipe's versions, 48 with terminus'](../../Boards/CD-electron-optics/EOS-V1.34/3-troubleshooting.md#can-fast-magnification-changes-hang-the-microscope)]*

| Length byte it finds | What happens |
|---|---|
| 01 to FD | A wrong message of that length, then it reads on. Usually it finds its place again, but **it can also repeat wrong messages without end.** The bus then runs on, slower. HT OFF mostly still works, but not always |
| **FE** | **The bus stops for good, and HT OFF from the PC does not work,** in EOS, AUTO, HT, EVAC, LV and the ACU. The board sends `F1 FE` and the same 254 bytes again and again, without a pause, and never gives up the line. Its byte counter has 8 bits. After 256 bytes it is back at 0, just when the checksum is due, so the program starts the message again. **AUTO V1.24 (terminus) does this at FD too,** because it sends one more byte in each message |
| 00 | An empty message, `F1 00 00`. The bus stumbles for a few seconds at most, then the board reads on |
| **FF** | **An empty message, `F1 00`, for ever.** The program adds 2 to the length, FF becomes 1, and the reading position never moves |

*[F: EOS 153C–1598, HT 1160–11E6, AUTO isr_serial_tx, EVAC 82BA–8340, LV 10D6–1132, ACU 1188–11E4: the same order of checks in all; E: the byte was put in by hand. With FE, each of them in turn sent `F1 FE` every 256 bytes, and no other board sent anything. AUTO V1.24, tried among Filipe's boards: HT OFF failed in 6 of 6 tries with FF, FE and FD, and worked in 4 of 4 with FC and 00: `stuck_queue.py auto124`]*

**This is the same in EOS, AUTO, HT, EVAC, LV and the ACU.** With FF put into the ring of each of them, 12 tries in all, HT OFF from the PC never worked within 20 s, once it did after 23 s. *[E: `stuck_queue.py length`]* In 8 more tries with the HT board it came through after 3 to 15 s in 3, and not within 25 s in 5. Losing HT READY then switched HT off at once. *[E: [HT board](../../Boards/BJ-high-voltage/HT-V1.21/listings/stuck-queue.txt)]* So trying HT OFF does no harm, but do not wait for it.

**Can it happen by itself?** In some boards, very rarely. Details are below the table. *[E, simulation only]*

| Board | Stuck by itself? |
|---|---|
| EOS V1.34, V1.23 | Yes |
| LV V1.07, V1.04 | Yes, at FF, while the pressure is changing or when the motor cut-off reports |
| AUTO V2.05, V1.24 | Yes, in Scan 1, and rarely during the stigmator wobble |
| HT V1.18 | Yes |
| HT V1.21 | Not found in 12,500 breaks |
| EVAC V2.01 | No. It never stores FF or FE |
| EVAC V2.07 | Probably not. Half of the dump is missing *[I]* |
| ACU V1.08 (terminus only) | Yes, at FF, and at FE too with BCX |

**EOS.** The byte FF or FE must be in the ring, for example from EOS `3DFF` (end of an image shift) or `8CFF`. Then the ring must break at the wrong moment. In the simulation the joystick was stopped and moved again, and the ring of EOS was broken then, by hand, 189 times in two runs. It found its place again in 175 cases. It went on with wrong messages in 11, and **HT OFF failed in 2 of these. It was stuck at FF in 3, and HT OFF failed in all 3.** With the image moving without a stop: 128 breaks, never stuck. *[E: `stuck_queue.py break`, [results](../virtual-microscope/listings/stuck_queue.txt)]* The break itself is already rare, [about 3 in 32,000 commands](../../Boards/CD-electron-optics/EOS-V1.34/4-firmware.md#firmware-faults) during an image shift, so nobody may ever see this.

**It is more likely when one axis of the image shift rests at a value ending in FE or FF,** because every shift report then carries that byte. The break was again made by hand. *[E: [`eos_queue_break.py`](../../Boards/CD-electron-optics/EOS-V1.34/tools/eos_queue_break.py), run by the EOS work]*

| Resting value | V1.34 (Filipe) | V1.23 (terminus) | HT OFF when stuck |
|---|---|---|---|
| 07FE | Stuck at FE in 12 of 38 | 22 of 43 | Failed in all 34 |
| 07FF | Stuck at FF in 3 of 38 | 15 of 43 | Failed in all 18 |
| 0810 | Never at FE | Never at FE, at FF twice | Failed in both |

HT OFF also failed in 17 cases that were not stuck at FF or FE: 9 with V1.34 at 07FF, where the reading position stood still on another byte (cause not found), and 8 with wrong messages (5 V1.34, 3 V1.23).

**The HT board was searched in the same way,** with only the moment of the break set by hand. *[E: [`ht_stuck.py`](../../Boards/BJ-high-voltage/HT-V1.21/tools/ht_stuck.py), [results](../../Boards/BJ-high-voltage/HT-V1.21/listings/stuck-queue.txt)]*

| Version | Stuck at FF or FE |
|---|---|
| V1.21 (Filipe) | **0 of 12,500 breaks** |
| V1.18 (terminus), after an earlier `61FF` | 167 of 1500 |
| V1.18, after a filament setting of 255 | 6 of 1500 |
| V1.18, after a filament setting of 254 | 2 of 1500, both at FE |
| V1.18, in the answer to the version request | 8 of 5000 |
| V1.18, filament setting, no FF sent before | 0 of 3000 |

The break itself is estimated at about 1 in 7000 filament settings. A LaB6 filament was not tried. **The ACU can get stuck at FF or FE by itself.** The program was not changed. The command was put in every 10 µs around a real input change, when a device asks for external scan. *[E, run by the ACU work: [ACU](../../Boards/AT-accessories/ACU-V1.08/4-firmware.md#a-broken-queue-can-stop-the-bus-and-with-it-ht-off-from-the-pc), [results](../../Boards/AT-accessories/ACU-V1.08/listings/stuck-queue.txt)]*

| Case | Stuck, of all broken queues |
|---|---|
| Options S1-3 and S1-4 on (terminus' board), version request `6F32` soon after the start | 63 of 661, all FF |
| All five options on, the same | 113 of 822, all FF |
| All five options on, `6F32` after other work | 7 of 654, all FF |
| BCX command `7210` to `7213`, any value | 15 of 462, all FF |
| The same, value ending in FF or FE | 41 of 436: 23 FF, 18 FE |

The FF comes from the option announcements `72FF` to `76FF`, which stay in the ring after every start, and from the 12-bit values in the BCX answers. With five such rings copied in, HT was still on 40 s after HT OFF in 10 of 10 tries. The command and the input change must fall in the same 25 ms step. Even then it is about 1 in 6,000 to 9,000, calculated.

**AUTO can get stuck at FF or FE by itself in Scan 1, and rarely during the stigmator wobble.** *[E, C, run by the AUTO work: [V2.05](../../Boards/CD-electron-optics/V50-AUTO-V2.05/4-firmware.md#a-broken-queue-can-stop-the-bus-and-with-it-ht-off-from-the-pc), [V1.24](../../Boards/CD-electron-optics/V50-AUTO-V1.24/4-firmware.md#a-broken-queue-can-stop-the-bus-and-with-it-ht-off-from-the-pc)]*

- After `4B80` (Scan 1) a timer stores a report `66cc bb00` every 0.7 s. If it hits while the main program stores a message of 2 bytes or the version answer `EF21`, the ring breaks. In View and Scan 2 to 4 no such report runs.
- `bb` is the brightness of the exposure marker. One or two steps too low is FF or FE. What a real picture gives is not known.
- **With bb = FF or FE** 0 to 57 % of the broken queues got stuck after an automatic function, depending on the message that was hit, and about 90 % after a version request. **With cc and bb from 00 to 08** it was 0.2 % or less. The moment of the report was set by hand.
- Calculated, rough: about 1 in 7,000 to 11,000 automatic functions in Scan 1, if the reports contain FF or FE.
- **The height messages `3Fxx`, sent while the stage moves in Z in Scan 1, can be hit too.** With FF or FE in the reports 55 % of these broken queues got stuck. Calculated: about 1 in 30,000 messages.
- **Stigmator wobble, `1E15` and `1E16`, in any scan mode:** it sends a value about every 0.1 s. The risk is there only if one of its 18 values per turn ends in FF or FE (V1.24: also FD). That is so for 18 of 256 low bytes of the starting value (V1.24: 27 of 256). Then 10 to 18 % of the broken queues got stuck (V1.24: 10 to 21 %). It also needs a message of the main program at the same moment. Calculated, rough: about 1 in 10,000 to 20,000 of these messages.
- **`1E07`: in practice not.** With the usual video zero, 80 to 9F, under 0.1 % of the broken queues got stuck.
- **At length 7F AUTO repeats one wrong message for ever,** and its own answers never arrive. The bus goes on, and HT OFF worked within 0.2 s in 4 of 4 tries, two for each version. *[E: `stuck_queue.py length`, `auto124`]*
- **To avoid it, run the automatic functions in View or Scan 2 to 4,** and do not start one, or move the stage in Z, while the wobble runs.

**The LV board can get stuck at FF by itself too, in both versions.** Here the program was not changed at all, only the moment of the command was varied around real pressure reports. The FF mostly comes from its own message `7108 FFFF`, pressure going down. FE never came up. *[E, run by the LV work: [LV](../../Boards/FP-low-vacuum/LV-V1.07/4-firmware.md#a-broken-send-queue-can-stop-the-whole-bus), [results](../../Boards/FP-low-vacuum/test-results.txt)]*

| Version | Reply being stored | Bus stopped, of all broken queues |
|---|---|---|
| V1.07 (Filipe) | Version, `6F31` | 8 of 148 |
| V1.04 (terminus) | Version, `6F31` | 13 of 148 |
| V1.04 | Learning on, `7142 01` | 55 of 62 |

It needs a changing pressure. Calculated: about 1 in 100,000 version questions with V1.07, and 1 in 30,000 starts of learning with V1.04. With such a V1.07 queue HT was still on 40 s after HT OFF in the program, 4 of 4 tries. At the lengths 5B, 5E and 5F LV repeats one message for ever, but HT OFF worked after 0.2 to 4 s. **S1 on FP also ends it, but get HT off with the key first.**

**The motor cut-off report `7109` can do the same.** It must come within about 0.1 ms of the reply. How often that happens cannot be calculated. FE never came up here either. These numbers are from the LV board alone, not from the whole bus. *[E, run by the LV work, same results file]*

| Reply being stored | V1.07: stuck at FF, of all broken queues | V1.04 |
|---|---|---|
| Version, `6F31` | 302 of 6678 | 646 of 6798 |
| Learning on, `7142 01` | 130 of 2878 | **2878 of 2878** |
| Lock released, `7103` | 48 of 2112 | Never broken, 7308 moments |
| Table entry, `7141 ii` | 0 of 4380 | 0 of 4420 |

**EVAC V2.01 cannot store FF or FE by itself.** None of the 219 frames it can send has such a byte. The highest is EF, in the version answer. *[F: [EVAC](../../Boards/FH-vacuum/EVAC-V2.01/listings/frame-ff-scan.txt)]* For V2.07 the same is likely, but the routines that fill its queue are in the missing half of the dump. *[I]*

**Other wrong lengths in EVAC do not always clear by themselves.** Thirteen lengths from 04 to EF were put in by hand, 78 tries: HT OFF worked within 0.6 s in every one. But in 34 of them EVAC still sent wrong messages at the end, 16 to 45 s later. A length one less than a multiple of 16, such as 0F or EF, brings the reading position back to the same place. With EF the bus made only about 4 rounds a second. While this lasts, the vacuum state on the PC may be wrong. *[E: `stuck_queue.py evac`; the contents of the queue were invented]*

## FIS restarts while HT is on

> **⚠ Danger: the PC then shows "HT Ready", which means off, but HT is still on.** *[E: JEOL's program 5.26 in Wine with the real programs of all boards, 2026-12-23; not tried on a microscope]*

Why: FIS starts with every value at 0, and the boards report HT and kV only when they change.

| Step | What the PC shows | HT in fact |
|---|---|---|
| FIS restarts or loses its supply | "Disconnected!!". The main window closes | **On** |
| JEOL's program is started again | HT button blue, "HT Ready" | **On.** The start may also [change the kV](../pc-to-hardware/4-troubleshooting.md#the-pc-crashed-or-lost-the-connection) |
| HT button pressed once | Green, "HT ON" | On |
| **HT button pressed again** | Blue, "HT Ready" | **Off** |

**So switch HT off like this: start the program, press HT, wait 3 s until it shows ON, press HT again.** If the filament is on, lower it to 0 and wait 3 s before the last press, because of a [fault of the HT board](../../Boards/BJ-high-voltage/HT-V1.21/README.md#read-this-first-the-filament-can-stay-at-full-heat-after-ht-off). The button needs the vacuum state from EVAC. The program asks for it at its start (`63FF`), so in the test the button worked. **If the button does nothing, or the program does not start, turn the key switch to START.** This resets the HT board, and HT is off after that. *[S: 6, 15; E: reset of the HT board alone]* The main switch works too.

START resets FIS, EVAC, EOS, AUTO, LV and the ACU too, but not the operation panel. *[S: 6, 12, 78, 80; [details](../../Hardware/power-on-and-interlocks.md#resets)]* So start the program again after it. The HT board is then back at 30 kV until the program sends a kV. **Before you reset or unplug FIS yourself, switch HT off.**

## An HT board that restarts does not say so

> **⚠ Danger:** **After a restart of only the HT board, the PC still shows the old kV and "HT on". In fact HT is off, and the next HT ON gives 30 kV**, whatever the screen says. *[E: `ht_restarts`, with FIS V3.14 and HT V1.21; not tried on a microscope]*

Why: the board starts with kV code 00, which is 30 kV, and sends no report. FIS keeps the old values for the PC and does not send the kV again.

> **HT can also come on by itself, with 30 kV.** With "Image appears automatically" ticked, the PC sent HT ON after the next vent and pump-down, although its own value still said that HT was on. With the box empty it did not. *[E: JEOL's program 5.26 in Wine, 2026-12-23]*

**What you notice:** the picture goes dark, the load current stops changing, and the first press of the HT button seems to do nothing. That press sends HT OFF. The second one switches on with 30 kV.

**What to do:**

1. Press the HT button once, so that the PC shows HT off.
2. **Choose another kV, then the kV you want.** Set the filament again too.
3. Only then switch HT on.
4. Find out why the board restarted: its 5 V supply, its plugs, its reset circuit. A discharge in the gun can do it too. *[I]*

**Restarting everything also clears it:** the PC sends the kV when its software starts.

**A recording shows it** as `24` ten times, then a log-in, with no `4002` before it. [buscheck.py](#listen-to-the-bus) reports it.

## Check the line

Power off for resistance, on for voltage. The voltages are expected values, nobody has measured them. *[I, from S: 12, 15, 49]*

| Measure | Expected |
|---|---|
| Pin 2 to pin 3, power off | About 150 Ω with the terminator plug, several kΩ without |
| Pin 2 or pin 3 to pin 1, power off | No short |
| Pin 2 to pin 3, bus quiet | Pin 2 higher, at least 0.2 V |
| Pin 2 to pin 3, oscilloscope | About ±1.5 to ±5 V when somebody sends |
