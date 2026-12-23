# FIS CPU knowledge base, firmware V3.14 (Filipe's NP board)

The FIS CPU connects the PC to the microscope and is the master of the bus between the boards. In Filipe's machine it is on the NP board (PP02183-1). There is no NM board. This is based on the dump of chips U20 and U21 (V3.14, 2001-11-28), the board photo and the drawings.

**The PC cannot find the microscope, or it connects but nothing responds? Go to [3-troubleshooting.md](3-troubleshooting.md).**

| File | Contents |
|---|---|
| [1-hardware.md](1-hardware.md) | Processor, chips, connectors, LEDs, switch S1, I/O ports, board checks |
| [2-operation.md](2-operation.md) | Start-up, bus start, commands and values, what happens if the PC is silent, imaging |
| [3-troubleshooting.md](3-troubleshooting.md) | Symptoms, finding the board that stops the bus, SCSI, debug text |
| [4-firmware.md](4-firmware.md) | SCSI commands, error codes, scan modes, register table, routines |
| [listings/](listings/) | Disassembly, pseudo-C, emulator results |
| [tools/](tools/) | Emulator, scenarios and names |

![Program chips U20 and U21](../../../sem-ffy00-photos/np-u20-u21.jpg)

## Key findings

1. **PC software 5.26 fits this firmware.** V3.14 knows all the SCSI commands that 5.26 sends, including `FA` for the boards. *[F: F29C7; E: `fa_send`, `newer_commands`; D]*
2. **One missing board stops all communication,** as in V1.32. AUTO (21), EOS (22), HT (24) and EVAC (25) must all answer. *[F: F0011; E: `missing_*`]* [How to find the board](3-troubleshooting.md#find-the-board-that-stops-the-bus)
3. **An optional board that dies, such as LV (31), also stops the bus.** It runs again about 2 s after the board comes back, or without the board after FIS is reset. *[E: `optional_dies`, `optional_returns`]*
4. **The pump-down starts by itself after 0.5 s, even while 5.26 is running.** FIS leaves the decision to the PC only if the PC polls with command 02. 5.26 does that only while it starts. *[F: F4C5E, F2743; E: `pump_down_poll_type`; D]*
5. **After a PC crash the front panel can stay off.** 5.26 switches it off with `FA`, and this path does not start the timer that switches it on again. *[F: F29C7, F8FFC; E: `pc_silent`]*
6. **FIS does not switch HT off when the PC goes silent.** *[E: `pc_silent`]*
7. **Switch S1 tells the program which microscope this is.** A wrong setting can make it use other hardware. Filipe's setting means JSM-5600. *[F: F003F; E: `machine_types`]* [Table](1-hardware.md#switch-s1)
8. **S1 switch 8 turns on debug text on RS-232C** (connector NM2). *[F: F0B8C; E: `debug_text`]*
9. **An interrupted SCSI transfer still stops the program, but a SCSI bus reset frees it.** V1.32 needs a FIS reset. *[E: `abort`, with a model of the SCSI chip]*

## What changed since V1.32

| Subject | V1.32, terminus' NM board | V3.14, this board |
|---|---|---|
| SCSI chip | Fujitsu MB89352A | NEC uPD72611 |
| Board commands from the PC | `C0` | `C0` and **`FA`**. `FA` can wait until the board has reported the value |
| Queue full | Status 8, busy | Status 2, key 9, code 81 |
| Registers | 142 | 152 |
| Machine model | Fixed | From S1, for JSM-5000 to 5950 |
| Order of the boards on the bus | 22, 24, 21, 25 | 21, 22, 24, 25 |
| Turn not answered | 3 tries | 10 tries |
| `00` after `F1` in bus messages | Sent | Not sent |
| All boards refuse a message at once | Sent again | **Lost** |
| Scan modes | 14 | 17, plus variants in EMP mode |
| Register 52 | Always 0, a program error | Works |
| JSM-5900 family | No | Second connection through NM12 |

> **Do not put V1.32 into this board, or V3.14 into an NM board.** The SCSI chips differ, and each program controls its own chip register by register. The PC would not find the microscope. *[F, S: 52; the result is I]*

## How far to trust each statement

| Mark | Meaning |
|---|---|
| **F: address** | Proven. Read in the firmware at that address (linear, F0000–FFFFF) |
| **S: sheet** | Proven. Drawn on that schematic sheet (PDF page = sheet + 3) |
| **E: scenario** | Tested. The real firmware did this in an emulator. Its decisions are real, the other boards and the SCSI chip are simplified models |
| **P** | Seen in the board photo |
| **D** | Read in the JEOL PC program (version 5.26) |
| **N** | From NEC's [uPD72611 manual](https://bitsavers.mirrorservice.org/components/nec/_dataSheets/uPD72611_SCSI-2_Controller_Preliminary_Users_Manual_Feb91.pdf), preliminary edition, February 1991 |
| **I** | Inferred. Likely, but not proven |

**Nothing here has been measured on a microscope.**

## The dump covers half of each chip

U20 and U21 are M27C512 chips with 64 KB each. The files have 32 KB each, which is the upper half. A programmer set to 27C256 gives exactly this.

- **The program itself is complete.** Every call and jump that was found stays inside the dumped half, F0000–FFFFF. The start address, version text and all tables are there.
- The lower halves (E0000–EFFFF) are probably empty, as in V1.32. *[I]*
- Each chip was read only once. No fault was found: all address and data lines work, and all 19,497 instructions decode without a conflict.

**When the chips are out again, read them as ST M27C512**, twice each. A spare chip burned from these files needs the 32 KB in the upper half and FF in the lower half. *[I]* Check the reads in `Tools`:

```bash
python3 v50join.py first-U20.bin first-U21.bin fis314.bin
```

```bash
python3 v50join.py --again first-U20.bin second-U20.bin
```

Take a picture before you lift the chips. They look the same, and swapped chips do not run. Leave the labels on, because light can erase the chips.

## Open questions

| Question | What settles it |
|---|---|
| Are the lower halves of U20 and U21 empty? | A new read as M27C512 |
| Does the real bus behave like this? | Record NM6 pins 2 and 3 with an RS485 adapter at 9600 baud, 8N1, during power-on |
| Does a SCSI bus reset free the real board too? | Break off a transfer from a test PC, reset the SCSI bus, then ask for the version |
| What does FIS do if the image logic is not ready? | The program waits without a limit. Measure U10 bit 7 (CPUENA) when the board does not start |
| Does the debug text really appear on NM2? | Set S1 switch 8 OFF with the power off, connect a serial adapter, switch on. See [debug text](3-troubleshooting.md#debug-text-on-nm2) |
| Which picture belongs to scan modes 14, 15 and 16? | Watch ports 216 and 218, or try them. See the [line table notes](../U35/README.md) |

## How this was checked

- A second disassembler (ndisasm) decoded 19,495 instructions the same way.
- 338 of V1.32's 502 routines were found again in this program. The rest was read by itself, and nothing was filled in from V1.32.
- The complete firmware runs in an emulator from its first instruction. The other boards on the bus are played by this program's own bus driver.
- All 76 bus messages were sent with all 256 second bytes and four different contents each, to find which value each one changes.
- 38 scenarios were recorded: [results](listings/emulator-runs.txt).
- The bus was also run with the real programs of the other boards, see [the bus between the boards](../../../Communication/inter-board-bus/README.md).

**Limits of the emulator:** times are good to roughly 10%. The other boards answer at once. The SCSI chip model covers only what this program uses and follows the manual, not measurements. The connection of the JSM-5900 family was read, but not run.
