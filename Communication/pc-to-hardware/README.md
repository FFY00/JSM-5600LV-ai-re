# PC to microscope communication

How the JEOL PC software talks to the microscope: the cables, the bytes, every command, the picture transfer and the start-up. Read from both ends, the PC software 5.26 and the board firmware. What the older 4.04 does differently is in [its own section](3-running.md#pc-software-404).

**The PC does not connect, or connects and nothing reacts? Go to [4-troubleshooting.md](4-troubleshooting.md).**

> ## ⚠ Before you send anything yourself
>
> The PC can switch on up to 30 kV, set the filament, open the vacuum system and drive the stage. **Most checks for these are in the PC program, not in the link.** A command that you send yourself skips them. Read [the dangerous commands](2-commands.md#dangerous-commands) first. The [safe set](3-running.md#a-safe-first-test) only reads.

## Which microscope

The PC talks to the FIS processor. It is on a different board in each of the two microscopes:

| | Filipe (FFY00) | terminus |
|---|---|---|
| FIS board | **NP PP02183-1. There is no NM board** | NM PP02181-4 |
| FIS version | **V3.14**, 2001-11-28 | V1.32, 1999-07-19 |
| PC software | 5.26 | unknown |
| What these pages can say | PC side and FIS commands: proven. Cables and parts: from the drawings | FIS side: proven. PC side: unknown |

**The two FIS programs differ,** so each statement about FIS names its version. V3.14 was dumped on 2026-12-23 and has [its own pages](../../Boards/NP-image-memory/FIS-V3.14/README.md). More: [FIS V3.14](../../Boards/NP-image-memory/FIS-V3.14/README.md).

| File | Contents |
|---|---|
| [1-links.md](1-links.md) | The cables and ports, settings, how a command is packed |
| [2-commands.md](2-commands.md) | Every command: bytes, effect, how to see that it worked, dangers |
| [3-running.md](3-running.md) | Start-up, reading values, pictures, errors, versions, writing your own program |
| [4-troubleshooting.md](4-troubleshooting.md) | Symptoms and checks |
| [5-own-software.md](5-own-software.md) | **Listening and controlling with your own software, from the safest way to the most powerful** |
| [6-real-recording.md](6-real-recording.md) | What a published recording from a real JSM-5600 confirms, with real times |
| [listings/](listings/) | All start-up commands of 5.26 and 4.04, the commands of every library function, the stage bytes |
| [tools/](tools/) | Run the PC library without a microscope and see what it sends |

## The links

| Link | Carries | Needed? |
|---|---|---|
| **SCSI** to the FIS processor (NP board in Filipe's microscope, NM in terminus') | All commands and values, stored pictures | Yes |
| **RS-232, 9600 baud** to the [operation panel](../../Boards/HJ-operation-panel/OKB-V1.02/5-protocol.md) | Keys, knobs, joystick, LEDs | Only for the panel |
| **RS-232, 19200 baud** to the [motor stage](1-links.md#motor-stage) controller | Stage moves and position | Only with a motor stage |
| Video cable from VIDEO 1 on the rear to the video card of the PC | Live picture *[S: 48]* | For the live picture |
| Network port 22301 | The PC sends out status values. Not a link to the microscope | No |

```
PC program ──> SEM32.DLL ──> ASPI ──> SCSI ──> FIS ──> RS485 bus ──> EVAC, HT, EOS, AUTO, LV ...
           ──> OKB.EXE ────> RS-232 ─────────> operation panel
           ──> MS.EXE ─────> RS-232 ─────────> motor stage
```

## Key findings

1. **A "good" answer proves nothing.** On V1.32 it means only that FIS took the command. *[F: F3723; E: `replay.py`]* On V3.14 it means that some board sent a report with the right first byte, and only for commands with [flag 1](1-links.md#the-flag). The value in the report is not compared. *[F 3.14: F29C7, F86D4]* The best proof is a changed value in the [value table](3-running.md#reading-values).
2. **PC software 5.26 starts without any error on FIS V1.32, but controls nothing.** All 413 of its board commands were answered with "good", and none reached the boards. It sends them with SCSI command `FA`, V1.32 knows only `C0`. *[E: `replay.py`]* A real JSM-5600 with FIS V1.21 [behaves the same](6-real-recording.md#why-nothing-reacted). *[M]* **With Filipe's V3.14 the same start works.** 474 messages reached the bus and none was given up. *[E: [`replay314.py`](listings/start-with-fis-v314.txt)]*
3. **The PC software does not check the firmware versions.** It reads them, but starts with any answer. *[D: 10029990; E: `replay.py`]*
4. **A command can get lost without a message.** If FIS answers "busy" (status 8), the library gives up at once. V1.32 answers this way. V3.14 uses status 2 with code 81, which the library repeats, so Filipe's machine is much safer here. *[E 3.14]* The library repeats only after a "check condition" (status 2). *[D: 10021AEE; E: `replay.py --old`]*
5. **A damaged picture transfer is not noticed.** The program does not check the result of the single blocks. *[D: 1000F432]*
6. **Every start sends commands to the column.** Among them filament 0, unblank the beam, kV and lens values. It sends neither HT ON nor a pump or vent command. *[E: [start-up list](listings/start-up-5.26.txt)]*
7. **If the PC crashes while HT is on, HT stays on, and restarting the PC does not switch it off.** It even sets the kV of the last normal exit with HT on. **If FIS alone restarts, the PC shows HT off although it is on.** *[E: whole system, `pc_crashes`, `fis_restarts`]* Neither FIS nor the HT board switches it off, and neither the PC nor FIS can [reset the HT board](../../Boards/BJ-high-voltage/HT-V1.21/1-hardware.md#what-can-reset-this-board). *[E 3.14; S: 6, 15, 49; [HT V1.21](../../Boards/BJ-high-voltage/HT-V1.21/2-operation.md#when-the-pc-or-the-bus-goes-silent)]* See [if the PC goes silent](3-running.md#if-the-pc-goes-silent).
8. **The limits that keep the motor stage from hitting something are only in `MS.EXE`.** The controller itself stops at its limit switches only, so bytes sent straight to it bypass the rest. *[D: MS 40CB90, 40C5F0; F: [JV4.01](../../Boards/EF-motor-stage/STAGE-JV4.01/2-operation.md#who-keeps-which-limit)]* `MS.EXE` checks the end of a move, not the way there.
9. **A stage move sent during a backlash correction can run Z towards the lens.** Neither `MS.EXE` nor the main program prevents it. *[D: MS 402E10, Jsm5000 4B4CD3; [the lost letter](../../Boards/EF-motor-stage/STAGE-JV4.01/2-operation.md#the-lost-letter)]*
10. **The PC can switch HT on by itself after a pump-down,** if that box is ticked in the specimen or filament window. [Details](3-running.md#when-the-pc-switches-ht)
11. **If an automatic function never reports its end, the PC waits without a limit.** Until then it refuses all automatic functions and every scan speed change, with only a beep. [Details](3-running.md#automatic-functions)

## How far to trust each statement

| Mark | Meaning |
|---|---|
| **D: address** | Proven. Read in the PC program at that address. `SEM32.DLL` unless another program is named. Version 5.26, unless 4.04 is named |
| **F: address** | Proven for that version only. Read in the firmware of FIS V1.32 (terminus), or of the board that is named |
| **F 3.14**, **E 3.14** | The same for V3.14, Filipe's FIS. Most were found in the [FIS V3.14 work](../../Boards/NP-image-memory/FIS-V3.14/README.md) and are taken over from there. Address F29C7 was also read for these pages |
| **S: sheet** | Drawn on that schematic sheet (PDF page = sheet + 3). Sheets 48 to 56 show the kind of NP board that Filipe has |
| **E: tool** | Tested. The real program code did this in an emulator, see [tools](#tools) |
| **M** | Measured by someone else on another JSM-5600 with an older FIS, see [the recording](6-real-recording.md) |
| **P** | Seen in a board photo |
| **C** | Calculated |
| **I** | Inferred. Likely, but not proven |

**Nothing here has been measured on, or sent to, either of our two microscopes.** One [recording from a third one](6-real-recording.md) confirms the start-up list and the format of the values.

**Whole sessions with all real board programs** were run later on the [virtual microscope](../virtual-microscope/README.md). **The gap that remains:** the SCSI bus, the pumps, the gun and the picture are models.

## Open questions

| Question | What settles it |
|---|---|
| Does EVAC act on the valve command `63 80`? It is not in the table of V2.01 | Read the service part of a complete V2.07 dump. **Do not try it on a running microscope** |
| What does software 5.50 or 1.23 send? Which version belongs to FIS V1.32, which needs `C0`, and to V1.21? 4.04 and 5.26 do not. An older [version 2.05](../../Research/software.md#versions-of-the-software) exists and is a candidate *[I]* | Their `SEM32.DLL` |

## Tools

Python 3 with `unicorn` and `pefile`. They run JEOL's own program code in an emulator, so nothing is sent anywhere. The JEOL files are not included. Unpack them from the installation disc:

```bash
mkdir -p /tmp/lib /tmp/windows /tmp/sem
```
```bash
for z in lib windows sem; do python3 ../../Tools/isz_extract.py "../../../Software/JSM-5610LV-software/5610E_Ver526/$z.z" /tmp/$z; done
```

Show what one function sends, here HT on:

```bash
python3 tools/pc_commands.py /tmp/lib/_SEM32.DLL /tmp/windows sem_SetHT 1
```

| Tool | What it does | Time |
|---|---|---|
| `pc_commands.py ... start` | Lists the start-up commands | 2 s |
| `pc_commands.py`, `replay.py`, `replay314.py` with 4.04 | They also run its `SEM32.DLL`, without changes | |
| `pc_commands.py ... all` | Calls all 694 functions with several values | 30 s |
| `replay.py` | Connects `SEM32.DLL` to the real FIS V1.32 firmware (terminus). `--old` rewrites `FA` as `C0` | 10 to 20 s |
| `replay314.py` | The same with Filipe's FIS V3.14 and simple stand-ins for the boards. Also with a stopped bus or a silent board. [Results](listings/start-with-fis-v314.txt) | 30 to 90 s each |
| `images.py` | Transfers three test pictures and compares every pixel | 16 s |
| `stage.py /tmp/sem/_MS.EXE /tmp/windows` | Shows the exact bytes to the motor stage | 2 s |
