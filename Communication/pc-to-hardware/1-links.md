# The links

All bytes are hexadecimal. Marks are explained in the [README](README.md#how-far-to-trust-each-statement).

## SCSI

**On the microscope:**

| Item | Filipe, NP board, FIS V3.14 | terminus, NM board, FIS V1.32 |
|---|---|---|
| Connector on the board | NM1. The name stays although the board is NP *[S: 48, 52]* | NM1 *[P]* |
| Socket on the rear | SCSI, 50 pins *[S: 48]* | Not known, no drawing of this machine |
| SCSI chip | U8, uPD72611 *[S: 52; P]* | U2, MB89352A *[P, F]* |
| Address switch | **STATUS** on the rear, connected to NM3, values 1, 2, 4, 8. Read only when FIS starts *[S: 48; F 3.14: F217D]*. **Not S1 on the board,** see [below](#switch-s1-on-the-np-board) | Rear switch on NM3, read only when FIS is reset *[F: F26E9]* |
| Terminator | Fixed on the board, RB13 to RB18 *[S: 52]* | Not drawn |
| Fuse F1, 1 A | Feeds **only** the TERMPWR pin of the cable. The terminator on the board works without it *[S: 52]* | Terminator power *[P, I]* |
| Identity | `JEOL    PCSEM` *[F 3.14: F26B1]* | `JEOL    PCSEM`, type 3 (processor), LUN 0 *[F: F284D]* |

### Switch S1 on the NP board

Filipe's board only. **S1 tells FIS which microscope this is, so leave it as it is.** ON = 0, switch 1 is the lowest bit. *[F 3.14, E 3.14; S: 50]*

| Switches 1 to 4 | Value | Model |
|---|---|---|
| all ON | 0 | 5000 |
| 1 OFF | 1 | 5500 |
| **2 OFF. Filipe's setting** | **2** | **5600** |
| 1, 2 OFF | 3 | 5900 |
| 3 OFF | 4 | 5901 |
| 1, 3 OFF | 5 | 5550 |
| 2, 3 OFF | 6 | 5650 |
| 1, 2, 3 OFF | 7 | 5950 |

The PC gets this model at the start with `CC 81` and behaves accordingly. With 5900, 5901 and 5950 both sides use a different way to the column. **With such a setting a JSM-5600 cannot be controlled.** *[I]*

Switch 8 OFF makes FIS send text messages on the RS-232 connector NM2. *[F 3.14, E 3.14]* It is a good first test of a board that seems dead: [how to connect it](../../Boards/NP-image-memory/FIS-V3.14/3-troubleshooting.md#debug-text-on-nm2).

### On the PC, software 5.26

| Item | Value | Source |
|---|---|---|
| What the PC looks for | Every adapter, address 0 to 7. Takes the first device whose maker name starts with `JEOL` | D: 10022BB9 |
| Search passes | Up to 10, then "Not found SEM" | D: 10022BB9 |
| Driver | `WNASPI32.DLL` (ASPI) | D: 10022B51 |
| Longest wait | 5 s for each command, then it is cancelled | D: 10021AEE |

The SCSI address does not have to be set on the PC. It only has to be free, and not the address of the SCSI card (usually 7). *[D, I]*

Commands have 6 bytes, or 10 if the first byte is E0 or higher. Two programs send them: `SEM32.DLL` (all commands) and `SEMMGR32.EXE` (reads the values).

## Packing a board message

The boards talk in short messages on the RS485 bus, for example `40 01` for HT on. The PC puts such a message into a SCSI command. **There are two ways, and they do not mix.**

### New way, `FA`: PC software 4.04 and 5.26

This is what Filipe's microscope uses. FIS V3.14 takes it. *[F 3.14: F29C7; E 3.14]*

```
FA 00 00 00 00 00 00 LH LL 00      LH LL = length of the data, header included
data:  board  flag  NH NL  message      NH NL = length of the message
```

Example, HT on:

```
FA 00 00 00 00 00 00 00 06 00      data: 02 01 00 02 40 01
```

*[D: 10021AEE; E: `pc_commands.py`]*

| Board byte | Board | Bus address |
|---|---|---|
| 00 | FIS itself | 20 |
| 01 | EVAC | 25 |
| 02 | HT | 24 |
| 03 | EOS | 22 |
| 04 | AUTO | 21 |
| 05 | LV | 31 |
| 06 | PRD, photo | 30 |
| 07 | LBG, LaB6 gun | 33 |
| 08 | OPTION (ACU) | 32 |
| 09 | Stage, JSM-5900 family only | |
| F0, FF | Raw and service messages. FF also for asking the panel version | |

**V3.14 does not send the message to one board only.** Any board byte except 00 puts it on the bus, where every board hears it. With 00 nothing goes to the bus. *[F 3.14: F2A10 to F2A34]* The exact board byte matters only on the JSM-5900 family. *[F 3.14: F2A39]* Still use the right one.

#### The flag

*[F 3.14: F2C01 to F2CB5; E 3.14]*

| Flag | FIS V3.14 |
|---|---|
| 0 | Puts the message in the queue and answers "good" at once |
| **1** | Holds the command until any board sends a report with the expected first byte, then answers "good". The value and the sender are not compared *[F 3.14: F86D4]*. **No report within 1 s: status 2, key 9, code 82** |

The report that FIS waits for:

| First byte sent | Report |
|---|---|
| 00 to 1D | + 80. `0D` waits for `8D` |
| 1E with 00 to 0F | Second byte + 80 |
| 20 to 3F | + 60. `30` waits for `90` |
| 1F, 40 to 5F, 63, 64, 65, 69, 71, 73, 79 | The same byte |
| Any other | **Never recognised, always code 82 after 1 s**, even if the board did it |

- **Use the same flag as JEOL.** It is the number in brackets in the [function list](listings/all-functions-5.26.txt). JEOL never sets flag 1 for a message from the last row. *[E: function list, compared with F 3.14]*
- Code 82 does not prove that nothing happened. The message was sent, only the report is missing. The library then sends it again, up to 8 times. *[D: 10021AEE]* **A relative step could be done more than once.** *[I]*

### Old way, `C0`: FIS V1.32 (terminus)

V3.14 still takes `C0` too. *[E 3.14]* Neither 5.26 nor 4.04 sends it.

```
C0 00 00 00 N 00                   N = length of the message + 1
data:  message  00
```

Example, HT on: `C0 00 00 00 03 00`, data `40 01 00`. There is no board byte. *[F: F3723; E: `replay.py --old`]*

On the bus itself every board hears every message in both cases, and picks what it knows.

`SEMMGR32.EXE` 5.26 still contains a routine that sends `C0`, but nothing uses it. *[D: SEMMGR32 405BC4]*

## Live picture

NP3 on the NP board goes to the round socket VIDEO 1 on the rear, and from there a cable goes to the video card in the PC. VIDEO 2 is a BNC socket. *[S: 48]* **The PC software reads it as S-Video, NTSC.** [Settings, and what that means for another adapter](../../Research/software.md#which-input-jeol-uses) This is the drawing for Filipe's kind of board. There is none for terminus'.

## Operation panel

RS-232, 9600 baud, 8N1, one byte for each event. The port is `[OKB] PORT` in `semmgr.ini`, supplied value COM1. All bytes are in the [OKB protocol](../../Boards/HJ-operation-panel/OKB-V1.02/5-protocol.md).

The panel never talks to the microscope directly. The PC receives a key and sends the matching SCSI command.

## Motor stage

**Only on a microscope with a motor stage.** Filipe's has Deben driver boards for one (EF, EH), documented in [motor stage controller](../../Boards/EF-motor-stage/STAGE-JV4.01/README.md). *[P: [photos](../../sem-ffy00-photos.md)]* The supplied `semmgr.ini` has `[STAGE] STAGE=OFF`. Then `MS.EXE` is not started and the port stays unused. *[D: SEMMGR32 408122]*

| Item | Value |
|---|---|
| Port | `[STAGE] PORT` in `semmgr.ini`, supplied value COM2 |
| Settings | **19200 baud, 8N1** |
| Format | Plain text. Numbers in mm or degrees with 2 or 3 decimals. CR (0D) after each number |
| Checks | None. No checksum, and a move is not confirmed |
| Longest wait | 1 s + 50 ms for each expected byte |

*[E: `stage.py`]* The program asks for the position every 0.3 s. *[D]*

> **⚠ These bytes move the stage at once.** It can hit the objective lens or a detector. `MS.EXE` checks the limits for the holder, height and tilt before it sends. *[D: MS 40CB90, 40C5F0]* **The controller stops only at its limit switches.** *[F JV4.01: 7514, [who keeps which limit](../../Boards/EF-motor-stage/STAGE-JV4.01/2-operation.md#who-keeps-which-limit)]*
>
> **Never send a move while a backlash correction (`L`, `w`) is running.** The controller loses its first letter, and Z can run towards the lens. Send `A` first. *[[the lost letter](../../Boards/EF-motor-stage/STAGE-JV4.01/2-operation.md#the-lost-letter)]*

| Sent | Meaning | Answer |
|---|---|---|
| `C` | Which stage? | 1 byte: `1` XY, `2` XYZ, `3` XYR, `4` XYT, `5` XYZR, `6` XYZT, `7` XYTR, `8` XYZTR |
| `?` | Position, XY stage | 17 bytes, X at 0, Y at 8 |
| `a` | Position, XYZ stage | 23 bytes, X at 0, Y at 8, Z at 16 |
| `h` | Position, XYR stage | 21 bytes, X, Y, R |
| **`A`** | **Stop.** No CR | |
| `GM` x CR y CR | Move X and Y | |
| `GX` x CR, `GY` y CR | Move one axis | |
| `gM` x CR y CR z CR, `gZ` z CR | Move, XYZ stage | |
| `kM` x CR y CR r CR, `kR` r CR | Move, XYR stage | |
| `W` speed CR angle CR | Run in a direction until `A` or a limit switch *[F JV4.01: 9D55]* | |
| `Z` ± n CR, `R` ± n CR | Run Z or R at a speed. **`Z` + goes towards the lens** *[F JV4.01: 9840]* | |
| `P` n CR, `d` n CR, `l` n CR | Speed range for XY, Z, R | |
| `L`, `w` | Backlash correction: moves each axis a little and back. `w` includes Z *[F JV4.01: 5780, 57FD]* | |
| `O` x CR y CR CR, `e` z CR CR, `m` r CR CR | Declare the present position to be x, y / z / r | |
| `F3`, `F4`, `F5` v CR | Backlash value XY, Z, R *[F JV4.01: 5F5C, 5FBA, 6026]* | |

**This is only what JEOL's program sends.** The complete protocol, for your own software, is in the [stage pages](../../Boards/EF-motor-stage/STAGE-JV4.01/5-serial-protocol.md).

**The controller counts differently from the screen:** X = 23 − x, Y = 25 − y, R = 360 − r. Example: a move to x 1.5, y −2.25 is sent as `GM21.500` CR `27.250` CR. *[E: `stage.py`]*

Moves are only written for types 1 to 3. For the other types this version of the program sends no move. *[D, E]*

The JSM-5900 family has no such cable. Its stage commands go over SCSI.

## Network port 22301

`SEMMGR32.EXE` opens TCP port 22301 on all network connections of the PC, for up to 20 programs. *[D: SEMMGR32 40AC39, 40A3B0]*

1. The other program connects and sends a line with its name.
2. It gets `SRV UID` and its number, and `SRV MEMB` lines with the others.
3. After that it gets 12 bytes for every changed value: length, `STAT`, register number, value. High byte first.

Text that a program sends is passed on to the other programs. **It never reaches the microscope,** so the port can be used to watch but not to control. There is no password. *[D: SEMMGR32 40A3B0, 40AB82]* The bytes are listed on the [software pages](../../Software/5.26/5-replacing-it.md#status-over-the-network).
