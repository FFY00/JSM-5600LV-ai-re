# PC to microscope communication

How the JEOL PC software talks to the microscope: the cables, the bytes, every command, the picture transfer and the start-up. Read from both ends, the PC software 5.26 and the board firmware.

**The PC does not connect, or connects and nothing reacts? Go to [4-troubleshooting.md](4-troubleshooting.md).**

> ## ⚠ Before you send anything yourself
>
> The PC can switch on up to 30 kV, set the filament, open the vacuum system and drive the stage. **Most checks for these are in the PC program, not in the link.** A command that you send yourself skips them. Read [the dangerous commands](2-commands.md#dangerous-commands) first. The [safe set](3-running.md#a-safe-first-test) only reads.

| File | Contents |
|---|---|
| [1-links.md](1-links.md) | The cables and ports, settings, how a command is packed |
| [2-commands.md](2-commands.md) | Every command: bytes, effect, how to see that it worked, dangers |
| [3-running.md](3-running.md) | Start-up, reading values, pictures, errors, versions, writing your own program |
| [4-troubleshooting.md](4-troubleshooting.md) | Symptoms and checks |
| [listings/](listings/) | All 356 start-up commands, the commands of every library function, the stage bytes |
| [tools/](tools/) | Run the PC library without a microscope and see what it sends |

## The links

| Link | Carries | Needed? |
|---|---|---|
| **SCSI** to the FIS processor (NM board) | All commands and values, stored pictures | Yes |
| **RS-232, 9600 baud** to the [operation panel](../../Boards/HJ-operation-panel/OKB-V1.02/4-firmware.md#rs-232-protocol) | Keys, knobs, joystick, LEDs | Only for the panel |
| **RS-232, 19200 baud** to the [motor stage](1-links.md#motor-stage) controller | Stage moves and position | Only with a motor stage |
| Video signal to a capture card | Live picture *[I]* | For the live picture |
| Network port 22301 | The PC sends out status values. Not a link to the microscope | No |

```
PC program ──> SEM32.DLL ──> ASPI ──> SCSI ──> FIS (NM) ──> RS485 bus ──> EVAC, HT, EOS, AUTO, LV ...
           ──> OKB.EXE ────> RS-232 ─────────> operation panel
           ──> MS.EXE ─────> RS-232 ─────────> motor stage
```

## Key findings

1. **A "good" answer proves nothing.** It means FIS took the command, not that a board did it. The only proof is a changed value in the [value table](3-running.md#reading-values). *[F: F3723; E: `replay.py`]*
2. **PC software 5.26 starts without any error on FIS V1.32, but controls nothing.** All 413 of its board commands were answered with "good", and none reached the boards. It sends them with SCSI command `FA`, V1.32 knows only `C0`. *[E: `replay.py`]*
3. **The PC software does not check the firmware versions.** It reads them, but starts with any answer. *[D: 10029990; E: `replay.py`]*
4. **A command can get lost without a message.** If FIS answers "busy" (status 8), the library gives up at once. It repeats only after a "check condition" (status 2). *[D: 10021AEE; E: `replay.py --old`]*
5. **A damaged picture transfer is not noticed.** The program does not check the result of the single blocks. *[D: 1000F432]*
6. **Every start sends commands to the column.** Among them filament 0, unblank the beam, kV and lens values. It sends neither HT ON nor a pump or vent command. *[E: [start-up list](listings/start-up-5.26.txt)]*
7. **The limits that keep the motor stage from hitting something are only in `MS.EXE`.** Bytes sent straight to the stage controller bypass them. *[D: MS 40CB90, 40C5F0; that the controller has no limits of its own is not known]*

## How far to trust each statement

| Mark | Meaning |
|---|---|
| **D: address** | Proven. Read in the PC program at that address. `SEM32.DLL` unless another program is named. All version 5.26 |
| **F: address** | Proven. Read in the firmware of FIS V1.32, or of the board that is named |
| **E: tool** | Tested. The real program code did this in an emulator, see [tools](#tools) |
| **I** | Inferred. Likely, but not proven |

**Nothing here has been measured or sent to a microscope.**

**The gap in this work:** no firmware that understands `FA` has been dumped. The PC side of `FA` is proven. What a newer FIS does with it is inferred from the PC side and from V1.32.

## Open questions

| Question | What settles it |
|---|---|
| Does FIS V3.14 take command `FA`? Filipe's machine has V3.14, on [NP U20 and U21](../../sem-ffy00-photos.md#there-is-no-nm-board). It has no NM board | A dump of those two chips |
| What does the second header byte of `FA` do? | A dump of that newer FIS |
| Does a newer FIS answer errors 81 and 82, as 5.26 expects? | The same dump |
| Does EVAC act on the valve command `63 80`? It is not in the table of V2.01 | Read the service part of a complete V2.07 dump. **Do not try it on a running microscope** |
| What does software 5.50 or 1.23 send? | Its `SEM32.DLL` |
| Does the motor stage controller have its own limits? In Filipe's machine it is made by Deben: boards EF PP02146-2 and EH PP02147-1 | A dump of its program chip, or its manual |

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
| `pc_commands.py ... all` | Calls all 694 functions with several values | 30 s |
| `replay.py` | Connects `SEM32.DLL` to the real FIS V1.32 firmware. `--old` rewrites `FA` as `C0` | 10 to 20 s |
| `images.py` | Transfers three test pictures and compares every pixel | 16 s |
| `stage.py /tmp/sem/_MS.EXE /tmp/windows` | Shows the exact bytes to the motor stage | 2 s |
