# The virtual microscope

A JSM-5600LV in software. JEOL's own PC programs and the real programs of the boards run together, connected as in the microscope. Use it to try a command, a repair idea or your own software **without any risk to the machine**.

```
JEOL's PC software 5.26 --SCSI--> FIS V3.14 --RS485, bit by bit--> AUTO V2.05, EOS V1.34, HT V1.21, EVAC V2.01, LV V1.07
```

These are the versions of Filipe's machine, except EVAC: its V2.07 dump is [only half complete](../../Boards/FH-vacuum/README.md), so V2.01 takes its place.

## What you can trust

| Part | |
|---|---|
| **Real** | All eight programs, the bus, the SCSI commands, the HT READY line, the settings from the 2002 floppy |
| **Models** | The SCSI chip (from its manual), the picture frames |
| **Invented** | Pumps and pressures, gun and filament, sample, detector gain. **Pump times, currents and pictures are no evidence** |
| **Missing** | The complete EVAC V2.07, the ACU, photo unit and LaB6 boards |

**Good for:** which message comes when, what each board does with it, what happens when something fails. **Not good for:** how long, how much, how sharp.

**Nothing has been compared with a real microscope yet.** What a real recording should look like: [normal recordings](../inter-board-bus/6-normal-recording.md).

## What it showed

1. **The PC does not notice most board failures.** If the bus stops, the PC keeps the last values and shows no error. HT stays on.
2. **After a restart of only the HT board the PC shows wrong values, and the next HT ON gives 30 kV.** [What to do](../inter-board-bus/5-troubleshooting.md#an-ht-board-that-restarts-does-not-say-so).
3. **After a restart of FIS with HT on, the PC shows "Disconnected!!" and closes. Started again, it shows HT off, though HT is still on.** HT ON, then HT OFF really switches it off. [What to do](../inter-board-bus/5-troubleshooting.md#fis-restarts-while-ht-is-on).
4. **Vent with HT on is safe** as long as the HT READY contact opens: HT goes off before any valve moves. If the contact sticks, HT stays on during the vent.
5. **Pulling the SCSI cable does not switch HT off.** Use the key switch.
6. **If EOS hangs, nothing from the PC arrives, HT OFF included.** It can happen when the image is moved while the focus wobbler goes off. The PC shows no error. Only the key switch helps. [What to do](../inter-board-bus/5-troubleshooting.md#ht-is-on-and-the-pc-cannot-switch-it-off).
7. **A PC that starts again after a crash sets the kV of its last normal exit, with HT still on.** In the test from 20 to 30 kV.

## Sessions

Each session starts with power-on, except where noted. The text files are time lines, made for reading.

| File in [listings/](listings/) | What happens |
|---|---|
| [start.txt](listings/start.txt), [start.bus](listings/start.bus) | Power on, PC on, pump-down to HT READY. The `.bus` file has every byte, for `busdecode.py` and `buscheck.py` |
| [day.txt](listings/day.txt) | A normal day: kV, HT on, scan speeds, focus, automatic functions, freeze, HT off, vent, pump down |
| [gun.txt](listings/gun.txt) | Filament and gun alignment |
| [lowvac.txt](listings/lowvac.txt) | Low vacuum, several pressures, back to high vacuum |
| [vent_ht_on.txt](listings/vent_ht_on.txt), [ready_stuck.txt](listings/ready_stuck.txt) | Vent with HT on: normal, and with a stuck HT READY contact |
| [ht_restarts.txt](listings/ht_restarts.txt), [eos_restarts.txt](listings/eos_restarts.txt), [auto_restarts.txt](listings/auto_restarts.txt), [fis_restarts.txt](listings/fis_restarts.txt) | One board loses its power for 4 s while HT is on |
| [fis_and_pc.txt](listings/fis_and_pc.txt) | FIS restarts with HT on, then the PC is restarted. It shows HT off. HT ON and then HT OFF really switches it off |
| [pc_crashes.txt](listings/pc_crashes.txt), [pc_closes.txt](listings/pc_closes.txt) | The PC crashes with HT on, or is closed normally, and starts again. Which kV does it set? |
| [long_day.txt](listings/long_day.txt) | Ten minutes of mixed work at random, to count refusals and interruptions |
| [lv_dies.txt](listings/lv_dies.txt), [auto_hangs.txt](listings/auto_hangs.txt) | The LV board stops for ever. AUTO waits for a scan that never ends |
| [eos_hangs.txt](listings/eos_hangs.txt) | Image moved while the wobbler goes off, HT on. EOS hangs. HT OFF, Vent, EVAC and START are tried |
| [water.txt](listings/water.txt), [burnt.txt](listings/burnt.txt), [overcurrent.txt](listings/overcurrent.txt) | Cooling water stops, filament breaks, load current far above 150 µA |
| [scsi_out.txt](listings/scsi_out.txt) | The SCSI cable is pulled out |
| [panel.txt](listings/panel.txt) | Keys and knobs of the [operation panel](../../Boards/HJ-operation-panel/OKB-V1.02/README.md), from the key to the bus |

In the time lines `PC` is a command of the PC, `bus` a message, `BOARD` what a board really does, `PASS` a check that came out as expected. The sessions without a main window call the PC library as the window would do it.

## Run it

You need Linux, Python 3 with `unicorn` and `pefile`, `gcc`, and the board dumps of this repository. **JEOL's PC software is not included.** Unpack your own disc with [`Tools/isz_extract.py`](../../Tools/isz_extract.py).

**All sessions, or some of them:**

```bash
python3 tools/sessions.py --sw FOLDER --out results day vent_ht_on
```

**With JEOL's real windows:** set up Wine as for [virtual-sem](../../Software/tools/virtual-sem/README.md), and start this instead of `virtual_sem.py`:

```bash
python3 tools/serve.py --port 5600
```

Type `show` there to see what the boards did, `off LV` to unplug a board, `press VENT` for the vacuum panel. The start of [serve.py](tools/serve.py) lists all commands. It needs about one minute for the pump-down, and runs slower than real time on a slow computer.

**With your own program:** [`Tools/semlink.py`](../../Tools/semlink.py) can talk to it over the same port, without Wine:

```bash
python3 ../../Tools/semlink.py tcp:127.0.0.1:5600 values
```

| Tool | |
|---|---|
| [vscope.py](tools/vscope.py) | The microscope: boards, bus, plant, gun, sample |
| [pc.py](tools/pc.py) | JEOL's library and `SEMMGR32.EXE`, without Windows |
| [sessions.py](tools/sessions.py) | The sessions above |
| [stuck_queue.py](tools/stuck_queue.py) | Breaks the send queue of a board and tries HT OFF. [Results](listings/stuck_queue.txt) |
| [serve.py](tools/serve.py) | The microscope behind a network port |
| [panel_stage.py](tools/panel_stage.py) | Operation panel and motor stage, joined to the PC programs |
