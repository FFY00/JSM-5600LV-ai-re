# Troubleshooting the PC link

> Everything here is on the PC, the NM board and the low-voltage cables. **Do not open the HT boards or the gun for a link problem.** Switch the microscope off before you unplug a SCSI cable or a board.

Marks are explained in the [README](README.md#how-far-to-trust-each-statement).

## Which part is broken?

| What you see | Means | Go to |
|---|---|---|
| "ASPI for windows failed init" | The PC has no working SCSI driver. The microscope was not even asked | [ASPI](#aspi) |
| "Not found SEM" | No device on the SCSI bus calls itself JEOL | [Not found](#not-found-sem) |
| Start takes long, then works | One or more boards do not report a version, 1.6 s each | [Versions](#check-the-versions) |
| Program opens, **values are right, no button works** | Commands do not reach the boards | [No reaction](#values-show-but-nothing-reacts) |
| Program opens, **values are empty or never change** | The board bus stands still | [No values](#no-values) |
| Some commands work, some do not | One board, or lost commands | [Some commands](#only-some-commands-work) |
| "Disconnected !!" | One read of the values failed or took over 5 s | [Disconnected](#disconnected) |
| Live picture is fine, stored picture has a wrong stripe or block | A 64 KB block was lost in the transfer. The program does not notice | SCSI cable, terminator |
| Panel dead, PC works | A different cable | [OKB](../../Boards/HJ-operation-panel/OKB-V1.02/3-troubleshooting.md) |
| Motor stage dead, the rest works | A different cable | [Stage](#motor-stage) |

**The start list of the SCSI card is the best first check.** It appears when the PC is switched on, before Windows. `JEOL PCSEM` must be in it. If it is, the cable, address and FIS processor are fine and the problem is in Windows.

## ASPI

1. Does Windows show the SCSI card without a warning?
2. Install `ASPI32.EXE` from the `SCSI` folder of the JEOL disc.
3. Restart.

## "Not found SEM"

In this order:

1. **Is the microscope on, and was it on before the PC?**
2. **Look at LD1 and LD2 on the NM board,** or on the NP board if there is no NM. Dark: FIS does not run, see [FIS does not start](../../Boards/NM-image-processor/FIS-V1.32/3-troubleshooting.md#fis-does-not-start). Blinking: go on.
3. **Address:** the switch on the rear panel must not be the number of the SCSI card (usually 7) or of another device. FIS reads it only at reset, so switch the microscope off and on after a change. *[F: F26E9]*
4. **Cable and terminator:** both ends of the SCSI chain need one. Fuse F1 (1 A) on the NM board, or on NP if there is no NM, feeds the terminator.
5. **FIS hangs:** if the PC crashed during a transfer, FIS V1.32 can wait forever while its LEDs still blink. Switch the microscope off and on. *[E: `abort`, [FIS](../../Boards/NM-image-processor/FIS-V1.32/3-troubleshooting.md#scsi)]*

## Values show, but nothing reacts

| Check | Result | Cause |
|---|---|---|
| FIS version, on the version page of the software or the labels on NM U28 and U31. **On a machine without an NM board, such as Filipe's, NP U20 and U21** | V1.32 or older with software 5.26 | **They do not fit.** The program starts without an error and every command is lost. *[E: `replay.py`]* |
| | Newer | Go on |
| Do values change when you use the front panel of the microscope? | No | The bus stands still, see [No values](#no-values) |
| Is the beam blanked, or external scan, photo or an automatic function on? | Yes | Many functions are blocked then |

**This can happen after replacing the NM board or the PC software.** Compare with [compatibility.md](../../compatibility.md).

## No values

The bus starts only if EOS, HT, AUTO and EVAC all answer. One dead or unplugged board stops everything, and the PC still sees a healthy SCSI device. How to find it: [find the board that stops the bus](../../Boards/NM-image-processor/FIS-V1.32/3-troubleshooting.md#find-the-board-that-stops-the-bus).

## Only some commands work

1. **All commands of one board fail:** look at that board. Its version is missing too. Which command belongs to which board is in the [command tables](2-commands.md#board-messages).
2. **It changes from start to start:** commands may get lost because the queue in FIS is full. After a start with wrong magnification, focus or bias, close the program and start it again. *[I]*
3. **An automatic function ends without effect:** AUTO does not report failure. See [V50-AUTO](../../Boards/CD-electron-optics/V50-AUTO-V1.24/README.md).

## Disconnected

**HT is not switched off by this message.** Look at the HT lamp on the microscope. If HT is on and the software cannot be started again, use the controls on the microscope or switch it off by its normal procedure.

Then: SCSI cable and plugs, terminator, supply of the NM board. If it happens when a pump or valve switches, suspect supply or grounding. *[I]*

## Check the versions

The version page of the software shows what each board answered. An empty line means that the board did not answer at the start. PRD, LBG and OPTION are optional, and LV is missing on a microscope without low vacuum. EOS, HT, AUTO and EVAC must be there.

## See what the PC software does

`SEM32.DLL` writes messages about every SCSI error to the Windows debug output. JEOL's `dbmon.exe`, or any debug output viewer, shows them. *[D: 10021AEE, 10022BB9]*

| Text | Meaning |
|---|---|
| `Found Sem` / `Not found Sem` | Result of the search |
| `485COM Busy`, `RS485 buffer full` | FIS has too many messages waiting. Repeated |
| `RS485 no reply` | FIS says the board does not answer. Repeated |
| `Retry Error` | Given up after 8 tries. **This command was lost** |
| `NG` | Given up at once. **This command was lost** |
| `SS_ABORTED`, `SS_ABORT_FAIL` | No answer within 5 s |
| `SCSI PowerON or Reset` | FIS was restarted |

## Motor stage

1. `[STAGE] STAGE=ON` in `semmgr.ini`, and the right `PORT`. After a standard installation it is OFF.
2. Test with a serial terminal at **19200 baud, 8N1**, with the JEOL software closed. Send only a capital `C`. One digit from 1 to 8 must come back.
3. `?` (XY stage), `a` (XYZ) or `h` (XYR) gives the position.

**Send nothing else.** Most other letters move the stage without any limit check. See [motor stage](1-links.md#motor-stage).
