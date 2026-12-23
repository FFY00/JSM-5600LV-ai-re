# FIS CPU firmware reference

> **This page is about terminus' NM board (PP02181-4) with V1.32.** Filipe's machine has no NM board. Its FIS CPU is V3.14 on the NP board, see [FIS V3.14](../../NP-image-memory/FIS-V3.14/README.md).

Addresses are linear (F0000–FFFFF). In the [listing](listings/FIS-CPU-NM-U28-U31-V1.32.asm) search for `linear F2D06`, for example. The program is compiled C.

## SCSI commands

The device calls itself `JEOL    PCSEM           0.00`, type 3 (processor). Commands have 6 bytes, or 10 if the first is E0 or higher. *[F: F284D, F2D06]*

| Command | Meaning | Data |
|---|---|---|
| 00 | Test ready. Always good | none |
| 02 | Anything new? Status 2 = yes | none |
| 03 | Reason for status 2: key 6 code 29 = restarted, key 9 code 80 = new values | 18 bytes in |
| 12 | Identity | 36 bytes in |
| C0 | Send a bus message. Length byte = message length + 1 | out |
| C2 00 | Scan mode, in byte 4 | none |
| C2 01, 02 | Memory running (byte 4 = 0) or frozen (1), exposure meter | none |
| C3 | Image and photo functions, see below | out |
| C4, C5, C6, C8, CA, CC, CE | Read one register, number in byte 1. Answer: new mark, number, value **high byte first**, unlike D0. [Which command for which register](#registers) | in |
| C5 10 | [Needle table of the low vacuum](../../NP-image-memory/FIS-V3.14/4-firmware.md#needle-table-of-the-low-vacuum) | 100 bytes in |
| C7 00 | Nine values of a LaB6 gun in one answer: switch S2-3 of EVAC (1 = ON, from register 03), then registers 19, E9, EA, EB, EC, ED, EE, EF. 2 bytes each, high byte first, no marks. Other numbers repeat this answer *[E: `block_reads`]* | 18 bytes in |
| CC 80 | Size of the register table: 568 bytes, 142 registers | 4 bytes in |
| D0 | **All registers**: changed flag, number, value (low byte first). Removes the flags | 568 bytes in |
| D2 | Test picture. Byte 1: 0 = 640, 1 = 1280, 2 = 2560 wide. [Never more](#more-program-faults). Leaves the memory frozen, some pixels are wrong | none |
| D3 | Fill half of a 256 KB block. Byte 1 = block, byte 2 = value. Leaves the memory frozen | none |
| D4 | Head of LV table 0 to 3 (byte 1): complete, 3 size words, step. Low byte first. Length in byte 4, 10 bytes | in |
| D5 | Values of LV table 0 to 3 (byte 1), low byte first. Byte 4 = number of values, 2 bytes each, 0 = 256. The tables come from the messages 6E 08 to 6E 0C. Which board sends them is not known: AUTO V1.24 sends only a start and an end *[E: `lv_tables`]* | in |
| DC | Read an I/O port. Bytes 2 and 3 = address, high byte first. Byte 1: 0 = one byte, 1 = a word | in |
| DD | Write an I/O port. Address and byte 1 as for DC, byte 4 = number of data bytes (1 or 2), a word **low byte first**. [Never without data](#more-program-faults) *[E: `port_write`]* | out |
| DE | Version of a board, number in byte 1 | 24 bytes in |
| E0 | Write half of the mixing table, for averaging | out |
| E8 | Read image memory | in |
| EA | Write image memory | out |
| EC | Read the line profile, 640 bytes | in |
| **anything else** | **Ignored, but answered with "good"** | none |

**E8 and EA:** byte 3 = upper part of the address (each step is 64 KB), bytes 4 and 5 = lower part, bytes 7 and 8 = length. Length 0 means 64 KB. Any address and length works, also across a 64 KB or 256 KB border. After E8 the memory returns to its state, after EA it stays frozen until `C2 01 00 00 00 00`. *[F: F3213; E: `images`, `image_addresses`]*

**Taking pictures with your own software:** the [V3.14 guide](../../NP-image-memory/FIS-V3.14/7-image-path.md) applies, with these differences *[E: `odd_lengths`, `too_long`, `newer_commands`]*:

- **No C1.** V1.32 ignores it and says "good". Use `C3` `08 01`, wait for register D0, then `C2 01 00 00 01 00`.
- **No FA.** Send the scan speed to EOS with `C0`.
- V1.32 does not erase the memory before Scan 1. The part of a line that Scan 1 does not fill keeps old pixels.
- The memory chips are ten of 512 KB, 5 MB in all, enough for one 2560 × 1920 picture.

**CC 02** gives the exposure meter setting. V1.32 has no model switch, so it treats every microscope alike. *[F: F47B1, F7DA6]*

**DE numbers:** 0 FIS, 1 AUTO, 2 EOS, 3 PANEL, 4 HT, 5 EVAC, 6 PRD, 7 LV, 8 OPTION, 9 LBG. *[F: table at data offset 0F3A]*

> **DD can write any port, including the ones that control the processor.** A wrong value can stop FIS. Reading with DC can also disturb some chips.

**C3 functions** (first data byte): 1 [photo text](../../NP-image-memory/FIS-V3.14/7-image-path.md#the-line-under-the-picture) (the program part is the same as in V3.14), 2 start print, 3 one character, 4 clear text, 5 [cursor lines](../../NP-image-memory/FIS-V3.14/7-image-path.md#cursor-lines) (ports 21A, 21E, 21C, 214 and 212), 6 live picture on, 7 scan on, 8 freeze. *[F: F3AA1]*

## Scan modes

Values written for `C2 00`, 50 Hz setting, and the 60 Hz timing in brackets. *[E: `scan_modes`; use D, from software 5.26, which is newer than this firmware]*

| Mode | Port 218 | Port 216 | [U55/U81](../../NP-image-memory/U55/README.md) bank | Use |
|---|---|---|---|---|
| 0 | E1 | 00 | 7 | Scan 1, 320 x 240 |
| 1 | 01 | 0C | 0 | Scan 2, 640 x 480 |
| 2 | 01 | 51 (55) | 0 | Scan 3, 10 s, 640 x 480 |
| 3 | 21 | 9A (9E) | 1 | Scan 4 or photo, 80 s, 1280 x 960 |
| 4 | 21 | E2 (E6) | 1 | The same, 160 s |
| 5 | 61 | EB (EF) | 3 | The same, 160 s, 2560 x 1920 |
| 6 | 81 | 9A (9E) | 4 | Photo of a frozen 640 x 480 picture |
| 7 | 21 | 9A (9E) | 1 | Photo of a frozen 1280 x 960 picture |
| 8 | 61 | EB (EF) | 3 | Photo of a frozen 2560 x 1920 picture |
| 9, 10, 11 | 01, 21, 61 | 0C, 0A (0E), 0B (0F) | 0, 1, 3 | Show a picture sent by the PC: 640, 1280, 2560 wide |
| 12, 13 | 01, 21 | 51 (55), 9A (9E) | 0, 1 | X-ray line scan |

- **V1.32 ignores modes 14 and above.** The scan stays as it was. *[F: F68DA]*
- **It erases the image memory only before modes 1 to 5.** *[F: F397E]* Modes 6 to 11 need the stored picture. Mode 0 is an exception that V3.14 no longer has.

## RS485 bus

The full reference for all boards is [the bus between the boards](../../../Communication/inter-board-bus/README.md).

9600 baud, 8N1. FIS is address 20 and the master.

| Address | Board | Needed to start |
|---|---|---|
| 20 | FIS | |
| 21 | AUTO | yes |
| 22 | EOS | yes |
| 23 | PANEL | no |
| 24 | HT | yes |
| 25 | EVAC | yes |
| 30 | PRD | no |
| 31 | LV | no |
| 32 | OPTION | no |
| 33 | LBG | no |

*[Names: tested in the [bus emulator](../../../Communication/inter-board-bus/listings/scenarios.txt), `board_names`: FIS stores the version sent from each address under this name. Needed: F: F1FD3]*

| Byte | Meaning |
|---|---|
| F1 | A message follows |
| F9 | Message refused, checksum wrong |
| FA | Reset the bus. Any board can send it |
| FB | Search, followed by an address |
| FD | Address list follows |
| FE | End of the list, bus runs |
| 20–7F | This board may send now |

**Message:** `F1`, length, data, checksum. Length, data and checksum add up to 0 (lowest 8 bits). Example: `F1 02 63 01 9A`.

**FIS and the emulator's other boards add a `00` after `F1`** because they run FIS code. The H8 boards (EVAC and others) send no `00`. FIS accepts both forms. *[E: `short_frame`]*

*[F: F8046 sends, F83DA receives, F8A78 takes messages out, F7F4A queues them]*

**A refused message (`F9`) is sent again.** FIS repeats it at once. HT V1.18 and V1.21 give up the turn and repeat it at their next turn. **If several boards refuse at once,** the `F9` bytes collide. FIS still repeats, the H8 boards (EOS, HT, EVAC, LV, ACU) do not, and [the message is lost](../../../Communication/inter-board-bus/2-protocol.md#refusals). *[E: `damaged_frame`; [h8_refused.py](tools/h8_refused.py) with the real HT programs]*

**`F0` and `FC` never appear on the bus.** They are values of the driver's state variable (`bus_state`): F0 = message sent, waiting for a refusal, FC = give the turn to the next board. In that state the older HT program does not start its transmitter again, but this does no harm, because the transmitter is still running as a clock. *[F: F8046, F83DA; E: `h8_refused.py`]* The programs of the other boards have the same code. It was not run for them.

**Version answers** start with EF and the board's address: EF22 EOS, EF24 HT, EF25 EVAC, EF31 LV. *[F: F1840]*

The commands that the PC program can send are listed in [pc-bus-commands.txt](listings/pc-bus-commands.txt).

## Registers

How to read the message column: `63` = first byte of the message. `4402` = first two bytes. "Byte 2" or "bytes 3-4" = where the value is, high byte first. **Where a pair such as `4002 4004` is given, 02 stores 0 (off) and 04 stores 1 (on).** Where a range such as `4B80-8F` is given, the low digit is stored. A message with FF or EF as its second byte stores 1. *[E: `register_values`]*

*[Messages: E, from the test of all messages, and F. Names: D. They come from version 5.26, which translates some numbers, so a few may not fit this older firmware.]* "Read with" is the SCSI command. Its byte 1 is the register number, or the second number given here. For example, `CE 02 00 00 04 00` reads register C2. *[E: `single_reads`]* All registers can be read with D0. With a number that it does not know, a command repeats its own last answer and says "good". So compare the register number in byte 1 of the answer.

| Reg | Name in SEMMGR | Bus message that sets it | Read with |
|---|---|---|---|
| 00 | EvacMode | 4402 4404. Both also set register 07 to 0 | C4 |
| 01 | EvacSeq | 63, byte 2 | C4 |
| 02 | EvacErr | 64, byte 2 | C4 |
| 03 | EvacAtt | 65, byte 2 | C4 |
| 04 | PressureAdjMode | 7100: byte 4 = 02 or 04 | C5 |
| 05 | Orifice | 7102: byte 4 = 02 or 04 | C5 |
| 06 | ArrivalPressure | 7108, bytes 3-4 | C5 |
| 07 | ManualPressure | 7107, bytes 3-4 | C5 |
| 08 | ValveLockStatus | 7109, byte 4, low digit | C5 |
| 09 | ValvePosition | 7186, byte 4 | C5 |
| 0A | SearchStatus | 7101: byte 4 = 02 or 04 | C5 |
| 0B | AutoPressure | 7185, bytes 3-4 | C5 |
| 0C | SearchError | 710A, always 0 | D0 |
| 0F | AlcSeq | 67, byte 2 | C4 04 |
| 10 | HT | 4002 4004 | C6 |
| 11 | Accv | 80, byte 2 | C6 |
| 12 | Fila | 77C0 02, byte 4; 81, byte 2 | C6 |
| 13 | GunBiasC | 82, byte 2 | C6 |
| 14 | GunBiasF | 83, byte 2 | C6 |
| 15 | LoadCurr | 62, byte 2 | C6 |
| 16 | FilaLamp | 61, byte 2 | C6 |
| 19 | FilaMode | 7702 7704 | D0 |
| 1A | Fila_D_A | 77C0, not followed by 02: byte 4 | C6 17 |
| 20 | GunAlinXT | 84, byte 2 | C8 |
| 21 | GunAlinYT | 86, byte 2 | C8 |
| 22 | GunAlinXS | 85, byte 2 | C8 |
| 23 | GunAlinYS | 87, byte 2 | C8 |
| 24 | BeamBlank | 4702 4704 | C8 |
| 25 | EmpMode | 77D2 77D4 | C8 |
| 30 | CL | 88, bytes 3-4 | C8 |
| 32 | OLC | 8900, bytes 3-4 | C8 |
| 33 | OLF | 8901, bytes 3-4 | C8 |
| 34 | OLCL_RESET | 4802 4804 4812 4814 | C8 |
| 35 | DFCLevel | 8C, byte 2 | C8 |
| 36 | DFC | 4A04 | C8 |
| 37 | OLWobb | 4904 | C8 |
| 38 | WD | 1F00, bytes 3-4 | C8 |
| 40 | StigX | 8A, bytes 3-4 | C8 |
| 41 | StigY | 8B, bytes 3-4 | C8 |
| 48 | ValveErr | 710B, bytes 3-4 | D0 |
| 49 | LvValveAdjMode | 7142: byte 3 = 02 or 04 | D0 |
| 4A | LvMonMode | 7143: byte 3 = 02 or 04 | D0 |
| 4B | LvTableEnd | 71CF | C5 11 |
| 50 | Mag | 8D, byte 2 | C8 |
| 51 | ScanSpeed | 4B80-8F | C8 |
| 52 | Scan rotation | 94, but it always reads 0, see below | C8 |
| 53 | Rrd | 4E04 | C8 |
| 5E | MagRatio | 68, bytes 3-4 | D0 |
| 60 | FineShiftX | 8E, bytes 3-4 | C8 |
| 61 | FineShiftY | 8F, bytes 3-4 | C8 |
| 62 | AfcAlinX | 91, byte 2 | C8 |
| 63 | AfcAlinY | 92, byte 2 | C8 |
| 64 | FineShiftSpeed | never (its routine F5273 is not called) | C8 |
| 65 | FineShiftMode | 3DFF = 0 (stopped), other 3Dxx = 1 (moving) | C8 |
| 70 | AfcCurr | 90, bytes 3-4 | C8 |
| 71 | AfcWobb | 4D04 | C8 |
| 80 | Cont | 95, bytes 3-4 | C8 |
| 81 | Brt | 96, bytes 3-4 | C8 |
| 82 | Ims | 4F, byte 2 | C8 |
| 83 | Polarity | 5004 | C8 |
| 84 | ShadowLevel | 97, bytes 3-4 | C8 |
| 85 | Polarity | 5C04 | C8 |
| 86 | Suppress | 98, bytes 3-4 | C8 |
| 87 | GainFilter | 51, byte 2 | C8 |
| 90 | ACB | 5202 5204 | CA |
| 91 | ASD | 5402 5404 | CA |
| 92 | AFD | 5302 5304 | CA |
| 93 | AGC | 4102 4104 | CA |
| 94 | PHOTO_AUTO | 5E02 5E04 | CA |
| 95 | ACCV_AUTO | 5F02 5F04 | D0 |
| A0 | ? | 1F01, byte 4 | D0 |
| A2 | ? | 1F01, byte 6 | D0 |
| A3 | ? | 1F01, byte 8 | D0 |
| A4 | ? | 1F06, byte 4: low digit × 8 + high digit | D0 |
| A6 | ? | 1F06, bytes 5-6 | D0 |
| A7 | ? | 1F06, bytes 7-8 | D0 |
| A8 | ? | 1F03, byte 4: low digit × 3 + high digit | D0 |
| AA | ? | 1F03, byte 6 | D0 |
| AB | ? | 1F03, byte 8 | D0 |
| AC | ? | 1F0A, byte 4 | D0 |
| AE | ? | 1F0A, byte 6 | D0 |
| AF | ? | 1F0A, byte 8 | D0 |
| B0 | ? | 1E80, bytes 3-4 | D0 |
| B1 | ? | 1E81, bytes 3-4 | D0 |
| B2 | ? | 1E82, bytes 3-4 | D0 |
| B3 | ? | 1E83, bytes 3-4 | D0 |
| B4 | OL_WD | 1E84, bytes 3-4 | D0 |
| B5 | ZsensorOff | 1E85 00, byte 4 | D0 |
| B6 | ZsensorGain | 1E85, not followed by 00: byte 4 | D0 |
| B7 | VideoOff | 1E86 00, byte 4 | D0 |
| B8 | VideoGain | 1E86, not followed by 00: byte 4 | D0 |
| B9 | Zsensor_A_D | 1E87 00, byte 4 | D0 |
| BA | Video_A_D | 1E87, not followed by 00: byte 4 | D0 |
| BB | ? | 1E8E, bytes 3-4 | D0 |
| BC | ? | 1E8F, bytes 3-4 | D0 |
| BD | WdZsensor | 3F, byte 2 | CA 95 |
| C0 | PRD_PHOTO | 7002 7004 | D0 |
| C1 | VideoPrinter | set by the FIS itself from port 150 bit 0, print running | D0 |
| C2 | EsitfStatus | 75FF | CE 02 |
| C3 | EsitfExt | 7502 7504 | CE 03 |
| C4 | EsitfCh | 7590-92 | CE 04 |
| C5 | EsitfPort | 7520-2F | CE 05 |
| C6 | EsitfErr | 75EF | D0 |
| C7 | AGB | 1E10, byte 4 ÷ 4 | CA 96 |
| C8 | OLWD_AdjMode | 1E12, byte 4 ÷ 4 | CA 97 |
| C9 | AD_AdjMode | 1E13, byte 4 ÷ 4 | CA 98 |
| CA | Zsensor_AdjMode | 1E14, byte 4 ÷ 4 | CA 99 |
| CB | StigXWobbMode | 1E15, byte 4 ÷ 4 | CA 9A |
| CC | StigYWobbMode | 1E16, byte 4 ÷ 4 | CA 9B |
| D0 | V_BLK | set by the FIS itself at the end of a frame | D0 |
| D1 | ? | 6E08 0000 = 0, 6E08 0004 = 1 and clears the LV tables | D0 |
| D2 | BcxLsp | 5902 5904 | D0 |
| D3 | BcxStatus | 72FF | CE 0B |
| D4 | BcxMode | 7200, bytes 3-4 ÷ 4 | D0 |
| D5 | BcxPosMode | 7201, byte 4, low digit | D0 |
| D6 | BcxCh | 7202, bytes 3-4 ÷ 4 | D0 |
| D7 | BcxSignal | 7203, byte 4, low digit | D0 |
| D8 | BcxTime | 7204, bytes 3-4 | D0 |
| D9 | BcxLspData_Line | 6B, bytes 2-3 | D0 |
| DA | BcxHorGain | 7290, bytes 3-4 | D0 |
| DB | BcxVertGain | 7291, bytes 3-4 | D0 |
| DC | BcxHorOffset | 7292, bytes 3-4 | D0 |
| DD | BcxVertOffset | 7293, bytes 3-4 | D0 |
| E9 | VT1 | 7710-11 | D0 |
| EA | VT3 | 7720-22 | D0 |
| EB | ChamberPressure | 7730-31 | D0 |
| EC | GunPressure | 7740-41 | D0 |
| ED | SipMode | 7750-51 | D0 |
| EE | SipPowerMode | 7760-61 | D0 |
| EF | UHV_ProtectionMode | 7770-71 | D0 |
| F0 | VsitfStatus | 74FF | CE 00 |
| F1 | VentLockMode | 7402 7404 | CE 01 |
| F2 | PcdMode | 7302 = 0, 7304 = 1, 7314 = 2 | CE 09 |
| F3 | PcdStatus | 73FF | CE 08 |
| F4 | PcdWarning | 73EF | CE 0A |
| F6 | EvacPermission | 42F2 42F4 | D0 |
| F7 | VentPermission | 43F2 43F4 | D0 |
| F8 | LvPermission | 44F2 44F4 | D0 |
| F9 | AlcEvacPermission | 45F2 45F4 | D0 |
| FA | AlcVentPermission | 46F2 46F4 | D0 |
| FB | EvacSwitch_ON | set by the FIS itself, see [start permission](2-operation.md#who-lets-the-pump-down-start) | D0 |
| FC | CRU_TSLD_HS_SHIC_StageTyp | 7880-83 | D0 |

**Register 52 is always 0.** The routine for message 94 reads its value from the wrong place in memory. *[F: F1580]* This looks like a programming mistake. No effect on the microscope is known. V3.14 reads the right place, bytes 9 and 10 of the message, the scan rotation.

## More program faults

| Fault | Effect | Proof |
|---|---|---|
| **C2 00 gives the status of the command before it** | After one refused command, every scan mode command reports an error too, although it works. Any command other than C2 clears it, for example 00. Ignore the status of C2 00 in your own software | F397E; E: `status_left_over` |
| **C0, C3 or DD with length 0** | The SCSI side hangs until FIS is reset: no status, no answer to later commands | E: `odd_lengths`, `port_write` |
| C3 copies up to 255 bytes into a buffer of 64 | With 70 bytes the program runs into nonsense and stops. C0 checks its length | E: `too_long` |
| Horizontal cursor position loses its high byte | Positions from pixel 512 on jump to the left side | F67FE, F6811; E: `cursor` |
| D2 with byte 1 above 2 | The picture size is whatever the memory held before. It took 0 to 4 s here, and up to 40 s with V3.14 | F6383; E: `random_commands.py` |
| Test picture D2 skips the last byte before each 256 KB border | 257, 2,564 or 19,474 wrong pixels | E: `test_pictures` |
| A message 6B with a block number above 39 writes behind the line profile | From block 53 on the tables of the low vacuum change, in blocks 189 and 190 the stored settings of the picture memory and the scan. AUTO sends only blocks 0 to 39 | F302B; E: `block_too_high` |

## Timed jobs

| Every | Job |
|---|---|
| 5 ms | Clock tick *[F: F20D5]* |
| 50 ms | Photo text |
| 250 ms | Single freeze |
| 500 ms | [Pump-down permission](2-operation.md#who-lets-the-pump-down-start) |
| 2.5 s | [Is the PC alive?](2-operation.md#the-front-panel) |

## Waits without a time limit

| Address | Waits for | If it never comes |
|---|---|---|
| F6131 and other image routines | Port 150 bit 7 | No start, or a hang at the next picture command |
| F284D | SCSI command bytes | Program hangs |
| F2977, F29C9 | PC takes the status and message bytes | Program hangs |
| F2B67 | End of a SCSI data transfer | Program hangs |

## Main routines

| Address | Name | Purpose |
|---|---|---|
| F2196 | main | Main loop |
| F2782 | scsi_serve | Handles one command from the PC |
| F2D06 | scsi_dispatch | Chooses the command routine |
| F0000 | bus_message | Handles one bus message, 72 types |
| F68DA | set_scan_mode | Ports 216 and 218 |
| F6CB3 | photo_text | Text under the photo |
| F89AB | bus_init | Bus start |
| F5D36 | mark_something_new | Makes command 02 return status 2 |

**All 502 routines are explained in [5-routines.md](5-routines.md)**, all variables, tables and ports in [6-memory-map.md](6-memory-map.md).

## Tools

All need Python with `unicorn` and `capstone`. Run them from the `tools` folder.

```bash
python3 scenarios.py
```

```bash
python3 scenarios.py missing_25
```

The next one also needs `gcc`:

```bash
python3 h8_refused.py
```

How to make the listing again is in the [shared tools README](../../../Tools/README.md).

**The pseudo-C is only a reading aid.** In 35 places Ghidra dropped a branch. They are marked `BRANCH LOST`. The listing is correct there.
