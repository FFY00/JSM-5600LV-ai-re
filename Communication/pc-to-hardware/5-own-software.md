# Listening and controlling with your own software

**Start at the top of this list and go down only when you need more.** Each step can do more, and break more.

| Step | What you can do | Can it harm the machine? | JEOL software |
|---|---|---|---|
| 1. [Virtual microscope](#1-try-it-on-the-virtual-microscope) | Everything | No | Not needed |
| 2. [Listen on the bus](#2-listen-on-the-bus) | See every message of all boards | No, if the adapter cannot send | Any, also none |
| 3. [Status port 22301](#3-read-values-from-the-running-pc-software) | See every changed value | No | Running |
| 4. [EDSI, port 22300](#4-control-through-jeols-program) | Control through JEOL's own program | **Yes** | Running |
| 5. [Own SCSI program](#5-replace-the-pc-software) | Everything | **Yes, the most** | Must be closed |

**We have not tried any step on a real microscope.** Steps 3 to 5 were tried with the simulated one. Someone else has run [JEOL's program through a bridge](6-real-recording.md) on a real one.

> ## ⚠ Before steps 4 and 5
>
> - **HT is up to 30 kV.** Work only with all covers on, the gun closed and the cable fitted.
> - **If your program, the PC or the cable fails, HT stays on.** No board notices it. Stay at the microscope and know the key switch.
> - **First tests: HT off, filament 0, column pumped.** Magnification and focus are good first commands.
> - **Never send on the RS485 bus itself.** A wrong byte can stop all boards.

## 1. Try it on the virtual microscope

It runs the real programs of the boards. Start it as described in [its guide](../virtual-microscope/README.md#run-it), then use `tcp:127.0.0.1:5600` in place of `/dev/sg2`.

**It finds wrong commands and wrong order. It cannot find** timing problems of a real SCSI card, or anything about real currents and pressures.

## 2. Listen on the bus

The safest look into the machine, and the best record for fault finding. [How to connect](../inter-board-bus/5-troubleshooting.md#listen-to-the-bus), [what is normal](../inter-board-bus/6-normal-recording.md).

- **Pictures are not on this bus,** only commands and values.
- **You see what the boards report, not what the PC shows.** After a restart of a board the two can differ.
- **The operation panel and the motor stage have their own cables.** See [panel](../../Boards/HJ-operation-panel/OKB-V1.02/5-protocol.md) and [stage](../../Boards/EF-motor-stage/STAGE-JV4.01/5-serial-protocol.md).

## 3. Read values from the running PC software

`SEMMGR32.EXE` sends every changed value to anyone who connects to TCP port 22301 of the microscope PC. It passes no command to the microscope. [Format](1-links.md#network-port-22301).

## 4. Control through JEOL's program

`EDSI.EXE` on Filipe's own CD takes commands over the network while the JEOL software runs. [How to switch it on, commands, and the client `semnet.py`](../../Software/5.26/11-network-control.md).

**This is the best way for automation,** because the JEOL program keeps its protections: the 150 µA switch-off, HT off at exit, and the settings of the machine. *[I]*

- **There is no password.** Use a direct cable or a separate network.
- **It cannot see** what the JEOL program does not see, for example a [restarted HT board](../inter-board-bus/5-troubleshooting.md#an-ht-board-that-restarts-does-not-say-so).

## 5. Replace the PC software

[`Tools/semlink.py`](../../Tools/semlink.py) talks to FIS over SCSI. **Only for FIS V3.14, Filipe's version.** V1.32 can only be read with it. It needs Linux, a SCSI card and Python 3. **Close the JEOL software first:** two readers take each other's changes away.

**Reading.** These are safe:

```bash
python3 semlink.py /dev/sg2 info
```
```bash
python3 semlink.py /dev/sg2 values
```
```bash
python3 semlink.py /dev/sg2 watch 60
```

**Sending** has to be allowed each time. This sets the magnification code to 05:

```bash
python3 semlink.py /dev/sg2 send 0D 05 --allow
```

**It refuses everything that is not on its short list:** magnification, focus, condenser, stigmator, image shift, contrast, brightness, beam blank, and questions to EVAC. HT, filament, kV, vacuum and tables are not on it.

**In your own program:**

```python
from semlink import Sem
with Sem('/dev/sg2') as s:
    print(s.values()[0x01])          # vacuum state, 4 = HT READY
    s.allow = True
    s.set('magnification', 0x40)
```

`s.ht_on(kv, filament)` and `s.ht_off()` exist too. What they guard against, each one tested on the virtual microscope:

| Situation | What happens |
|---|---|
| Vacuum not HT READY, or a vacuum fault | HT ON is refused |
| The HT board did not take the kV | HT ON is refused. So a [restarted HT board](../inter-board-bus/5-troubleshooting.md#an-ht-board-that-restarts-does-not-say-so) cannot switch on with 30 kV |
| Load current above 150 µA, or the limit you give | HT OFF |
| HT READY is lost, for example VENT is pressed | The HT board switches off, the program reports it |
| Your program stops with an error | Filament down, 3 s of waiting, HT OFF |
| **The PC crashes, or the SCSI cable comes out** | **Nothing. HT stays on.** Key switch |

The 3 s are needed because of a [firmware fault](../../Boards/BJ-high-voltage/HT-V1.21/README.md#read-this-first-the-filament-can-stay-at-full-heat-after-ht-off).

**Send the stigmator table and the stigmators in this order.** In any other order AUTO moves both stigmators to their ends, and every automatic focus misses. *[E: both AUTO versions, [details](../../Boards/CD-electron-optics/V50-AUTO-V2.05/2-auto-functions.md#focus-also-moves-the-stigmators)]*

1. The table, all `1F06` messages.
2. The focus (`08 00`) or the kV. Wait for the report `8900` or `80nn`.
3. The stigmators, `0A 00` and `0B 00`. Wait for `8A00` and `8B00`.

The start of 5.26 and 4.04 keeps this order. **After a restart of AUTO alone it may be wrong** *[I]*: turn the focus a little, then move both stigmators.

**What is missing for a full replacement:** the tables of this machine, which the JEOL software sends at every start. Without them bias, focus and stigmator are wrong. [The complete list of what a replacement needs](../../Software/5.26/5-replacing-it.md), [rules for your own program](3-running.md#writing-your-own-program).

### A bridge between JEOL's program and FIS

A replacement for `wnaspi32.dll` can pass the commands on, for example to a Linux PC with the SCSI card. This has [worked on a real JSM-5600](6-real-recording.md), as far as its old FIS allowed. *[M]* **It must hand on the SCSI status,** else commands get lost. [The free driver iMekugi does not](../../Research/communication.md#imekugi-loses-commands).

- **Pass on the SCSI status and all 18 bytes of sense data.** The library needs them for three things: `70 .. 06 .. 29` after power-on, and key 9 with code 81 (queue full) or 82 (no report), where it repeats the command. *[D: 10021475, 10021AEE]* Without them, commands get lost on Filipe's V3.14 without a message.
- **Linux may take the power-on message itself** before the bridge starts. By the authors' report it did. Then the program does not ask EVAC for its state. **That does not stop the pumps,** the three messages are only questions.
- **Allow at least 5 s for each command,** as the library does. With flag 1, FIS V3.14 may hold a command for 1 s.
- **Do not unpack `FA`.** For an old FIS, repack it: `C0 00 00 00 N 00`, with the message and a `00` as data. [Format](1-links.md#old-way-c0-fis-v132-terminus). Tested only with V1.32 in the emulator. *[E: `replay.py --old`]*
- **If the bridge fails, HT stays on.**

## A first session on the real machine

Everything with HT off. Stop at the first surprise.

1. Record the bus from power-on, with the JEOL software running. Compare with [a normal recording](../inter-board-bus/6-normal-recording.md) by `buscheck.py`.
2. Close the JEOL software. Keep the recorder running.
3. `semlink.py info`. **FIS must say `Ver3.14`,** and all board versions must appear.
4. `semlink.py values`. Compare vacuum state and kV with what the JEOL software showed.
5. `semlink.py watch 60`. Change nothing. Only a few values should move.
6. Send one magnification with `send 0D 05 --allow`. The recorder must show `0D05` and the answer `8Dnn`.
7. Save the recording. It is the first real proof for many statements on these pages.
