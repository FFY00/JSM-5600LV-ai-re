# Connecting another simulator

How the parts of the [simulated microscope](README.md) talk to each other, so that something better can take the place of `virtual_sem.py`, for example the [bus simulator](../../../Communication/inter-board-bus/README.md) with the real board programs.

There are two places to connect:

| | Replace | You write | Language |
|---|---|---|---|
| **A. At the SCSI command** | All of `virtual_sem.py` | A TCP server on port 5600 | Any |
| **B. At the FIS board** | Only the class `Model` | A class with 5 functions | Python |

**A is the simpler choice if your simulator already has a FIS that takes SCSI commands.**

## A. The TCP connection

`wnaspi32.dll` connects to `127.0.0.1:5600` with TCP. Another port: set the environment variable `VSEM_PORT` when starting JEOL's software, and `--port` for `virtual_sem.py`. Each request gets exactly one answer, then the next request follows. All numbers with more than one byte have the **low byte first**.

Request:

| Bytes | Content |
|---|---|
| 1 | `53` ("S") |
| 1 | SCSI address, 0 to 7 |
| 1 | Length of the SCSI command, L |
| 1 | Direction: 0 no data, 1 to the PC, 2 to the microscope |
| 4 | Data length N |
| L | The SCSI command |
| N | The data, only with direction 2 |

Answer:

| Bytes | Content |
|---|---|
| 1 | SCSI status: 0 good, 2 check condition, 8 busy, **FF nothing at this address** |
| 1 | Length of the sense data, S. 18 with status 2, otherwise 0 |
| 4 | Data length M |
| S | Sense data. The DLL passes it on, the PC does not send command 03 for it |
| M | The data for the PC, not more than N |

Rules:

- **Several connections at once.** Every program that loads the DLL opens its own: `SEMMGR32.EXE`, `Jsm5000.exe` and each service tool. They stay open. They all see the same microscope.
- **The search sends command 12 to every address.** Answer FF for all except one. JEOL's software looks for `JEOL` from byte 8 on.
- **The answer may take as long as you need, but nothing else of that program runs meanwhile.** The DLL waits without a limit. JEOL's own limit of 5 s cannot act, because the DLL returns only when the answer is there.
- If the connection breaks, the DLL reports "no device" and connects again at the next command.
- Direction and length come from the PC and are right for all commands seen so far.

### Commands to answer

Meaning and layout: [SCSI commands](../../../Communication/pc-to-hardware/2-commands.md). For the main window to open you need:

| Command | Answer |
|---|---|
| `12` | 36 bytes: `03 00 00 00 1F 00 00 00`, then `JEOL    PCSEM           0.00` |
| `CC 80` | `02 60 00 98` (FIS V3.14, 152 values) |
| `CC 81` | `00 00 15 E0` (JSM-5600) |
| `02` | Status 0. The first time after power-on status 2 with sense key 6, code 29 |
| `FA` | Send the board message in data bytes 4 and up. **With data byte 1 = 1 the answer must wait until the board has reported,** or 1 s, then status 2 with key 9, code 82 |
| `D0` | All values, 4 bytes each: changed, number, low byte, **high byte last**. Clears the change marks. Comes every 10 ms |
| `C4` to `CE` | One value: changed, number, **high byte, low byte**. Does not clear the mark |
| `C7` | 18 bytes, zeros are accepted |
| `DE nn` | 24 bytes of text, for example `HT      Ver1.21 01/02/20`. Empty is accepted |
| `C2`, `C3`, `E0` | Status 0 |
| `E8` | Picture data |

### Time limits

| Limit | What happens |
|---|---|
| **120 s** from the start of `Jsm5000.exe` to the end of about 360 start commands | The main window closes without a message |
| Register 01 (vacuum) must be 4 | Otherwise the HT button does nothing |
| A failed `D0` | "Disconnected !!", all programs close |

About 230 of the start commands wait for a report from EOS, HT, AUTO or LV. **So the whole simulation has to run at about a third of real speed or faster.** The table model needs 25 to 35 s for the start, most of it in the PC programs. FIS V3.14 in the emulator of its folder was too slow on a busy computer.

If your simulator is slower, let it run until all boards are up **before** you open port 5600, and start `Jsm5000.exe` after that.

## B. The class in Python

`Machine` in the [FIS V3.14 emulator](../../../Boards/NP-image-memory/FIS-V3.14/tools/fisemu314.py) and `Model` in `virtual_sem.py` have the same functions. Anything with these works in their place, in the lines after `if A.firmware`:

| | |
|---|---|
| `boot()` | Power-on |
| `run(us)` | Let this many microseconds pass. Called about every 4 ms with up to 20000 |
| `now` | Simulated time in µs |
| `scsi(cdb, data=b'')` | Returns `(status, data, anything)`. Status `None` counts as 8, busy |
| `regs(True)` | All values as `{number: value}`, only for the command `regs` |
| `nodes` | The boards on the bus that `virtual_sem.py` should play. **Leave a board out of this list if your simulator runs its real program.** |

Each node has `addr` (21 AUTO, 22 EOS, 23 PANEL, 24 HT, 25 EVAC, 31 LV, hexadecimal), a list `got` where received messages are added, `send(bytes)`, which returns 0 when it was accepted, and `step()`, called while time passes.

So real and simple boards can be mixed: for example the real EVAC and HT programs with the simple EOS.

## Checking it

1. `python3 virtual_sem.py --log good.log` with JEOL's software gives a log of all commands except `D0`, with status and answers.
2. Do the same with your simulator and compare. The [start-up list](../../../Communication/pc-to-hardware/listings/start-up-5.26.txt) shows what the PC sends.
3. Good first tests: the HT button shows "Ready", HT ON turns it green, `send HT 61FF` brings up "FILAMENT BURNT OUT."
