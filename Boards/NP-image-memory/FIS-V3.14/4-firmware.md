# FIS CPU V3.14 firmware reference

For Filipe's NP board. Addresses are linear (F0000–FFFFF). In the [listing](listings/FIS-CPU-NP-U20-U21-V3.14.asm) search for `linear F26B1`, for example. The program is compiled C.

## SCSI commands

The device calls itself `JEOL    PCSEM           0.00`. Commands have 6 bytes, or 10 if the first is E0 or higher. *[F: F26B1]*

| Command | Meaning | Data |
|---|---|---|
| 00 | Test ready. Always good on a JSM-5600 | none |
| 02 | Anything new? Status 2 = yes. **Marks the PC as present** | none |
| 03 | Reason for status 2, see [error codes](#error-codes) | 18 bytes in |
| 12 | Identity | 36 bytes in |
| C0 | Send a bus message. Length byte = message length + 1 | out |
| **C1** | Capture after a number of frames, see [below](#c1-capture-after-n-frames) | out |
| C2 00 | Scan mode, in byte 4 | none |
| C2 01, 02 | Memory running (byte 4 = 0) or frozen (1), exposure meter | none |
| C2 10 | Mains 50 or 60 Hz, JSM-5900 family | none |
| C3 | Image and photo functions: [scan](7-image-path.md#start-a-scan), [cursor](7-image-path.md#cursor-lines), [text](7-image-path.md#text-and-test-pictures). At most 64 bytes | out |
| C4, C5, C6, C8, CA, CC, CE | Read one register, number in byte 1. Answer: new mark, number, value **high byte first**, unlike D0. [Which command for which register](#registers) | in |
| C5 10 | [Needle table of the low vacuum](#needle-table-of-the-low-vacuum) | 100 bytes in |
| C7 00 | Nine values of a LaB6 gun in one answer: switch S2-3 of EVAC (1 = ON, from register 03), then registers 19, E9, EA, EB, EC, ED, EE, EF. 2 bytes each, high byte first, no marks. Other numbers repeat this answer *[E: `block_reads`]* | 18 bytes in |
| **CB** | E5, E7: read that register. **E6: the event list of D1,** without clearing it, and not register E6 | in |
| CC 80 | Size of the register table: 608 bytes, 152 registers | 4 bytes in |
| **CC 81** | Machine model from S1, for example `15 E0` = 5600, high byte first | 4 bytes in |
| D0 | **All registers**: new mark, number, value (low byte first). Removes the marks | 608 bytes in |
| **D1** | Event list of the JSM-5900 family: E0 to E4, 6 bytes each. Clears the five marks. Empty on a JSM-5600 *[E: `block_reads`]* | 30 bytes in |
| D2 | Test picture. Byte 1: 0 = 640, 1 = 1280, 2 = 2560 wide. [Never more](#program-faults). Leaves the memory frozen, [some pixels are wrong](7-image-path.md#text-and-test-pictures) | none |
| D3 | Fill half of a 256 KB block. Byte 1 = block, byte 2 = value. Leaves the memory frozen | none |
| D4, D5 | **Do nothing in V3.14**, and set no status: the PC gets the status of the command before. V1.32 read tables with them | none |
| CE 83, CE 85 | [Search curve](#search-curve): complete (1) or not (0), and its size in bytes. High byte first | 4 bytes in |
| CE 80, CE 81 | Spot size texts, and "low vacuum picture complete". JSM-5900 family only, zero on a JSM-5600 | in |
| **ED 82** | That low vacuum picture. Length in bytes 7 and 8. Zero on a JSM-5600 | in |
| DC | Read an I/O port. Bytes 2 and 3 = address, high byte first. Byte 1: 0 = one byte, 1 = a word | in |
| DD | Write an I/O port. Address and byte 1 as for DC, byte 4 = number of data bytes (1 or 2), a word **low byte first**. Without data the last value is written again *[E: `port_write`]* | out |
| DE | Version of a board, number in byte 1 | 24 bytes in |
| E0 | Write half of the mixing table, [for averaging](7-image-path.md#averaging-the-mixing-table) | out |
| E8 | Read image memory, [any address and length](7-image-path.md#read-e8-write-ea) | in |
| EA | Write image memory. Leaves it frozen | out |
| EC | Read the line profile of an X-ray line scan, 640 bytes. Length in bytes 7 and 8 | in |
| **ED 84** | Read the [search curve](#search-curve). Length in bytes 7 and 8 | in |
| **FA** | Send a bus message, with or without waiting | out |
| **anything else** | **Ignored, but answered with "good"** | none |

Bold = new since V1.32. *[Checked by running: all. The parts for the JSM-5900 family only as a JSM-5600, where they are empty]*

**DE numbers:** 0 FIS, 1 AUTO, 2 EOS, 3 PANEL, 4 HT, 5 EVAC, 6 PRD, 7 LV, 8 OPTION, 9 LBG.

> **DD can write any port, including the ones that control the processor.** A wrong value can stop FIS.

### Needle table of the low vacuum

The LV board learns the needle position for each pressure. Your own program can save this table at any time, not only when JEOL's software closes:

1. Send `71 41 FF`. The LV board sends its 50 entries, and drops other messages meanwhile.
2. Repeat `C5 11 00 00 04 00` until the last byte is 01. It took 3.1 s with Filipe's LV program.
3. Read `C5 10 00 00 64 00`: 100 bytes, 50 pairs of **gauge code and needle position**. This also sets the byte of step 2 back to 00.

Entries 0 to 24 are 10 to 130 Pa in steps of 5, see the [LV board](../../FP-low-vacuum/LV-V1.07/4-firmware.md). 00 00 = nothing learned. To write one entry back: `71 40 entry gauge needle`. *[E: `block_reads`, and with the real LV V1.07 program in the [simulated microscope](../../../Communication/virtual-microscope/README.md); D: SEM32 10014145, 10014179]*

FIS does not check the entry number of the answer. The LV board never sends more than 49. *[F: F91C3]*

### FA: send to the boards

```
FA 00 00 00 00 00 00 LH LL 00     L = number of data bytes
```

| Data byte | Meaning |
|---|---|
| 0 | 00 = do not send. **Any other value sends it on the bus**, where all boards hear it. The value itself matters only for the JSM-5900 family |
| 1 | Wait flag. 00 = answer at once |
| 2, 3 | Message length, high byte first |
| 4 ... | The message |

*[F: F29C7; E: `fa_send`, `fa_destination`]*

**With the wait flag,** FIS answers when a bus message with the expected first byte arrives, or after 1 s with code 82. Only the first byte counts, not the value or the sender. *[F: F2C01, F86D4; E: `fa_wait`]*

| First byte sent | First byte expected |
|---|---|
| 00–1D | the same + 80. Example: 0D gives 8D |
| 1E, second byte 00–0F | 1E, then second byte + 80 |
| 1E, second byte 10 or more | 1E, then the same second byte |
| 1F | 1F |
| 20–3F | the same + 60. Example: 30 gives 90 |
| 40–5F | the same |
| 63, 64, 65, 69, 71, 73, 79 | the same |
| **any other**, for example 61, 70, 77 | **None. Always ends with code 82** |

### C1: capture after n frames

| Data | Effect | Sent by 5.26 for |
|---|---|---|
| `01 00 00 00 n 00` | Start the scan again, then freeze after n frames | Freeze after averaging. n = the averaging number |
| `00 01 00 04 n m 00 00` | Set two frame counts, n and m | `PreScanFrame` and `AcqFrame` in `semmgr.ini` `[EPSON]` |
| `00 00 00 00` | Start: n frames ahead, then m frames into the picture, then hold it. The printer line pulses one frame before the picture begins | The same |

*[F: FA2A4, F05E9; D: SEM32 1001A8DC, 100323DD, 10032487; E: `capture_frames`, `capture_interrupted`, `record`]*

How to use it and its traps: [taking pictures](7-image-path.md#get-one-finished-picture).

### Search curve

AUTO V2.05 can send the points of its last focus, stigmator or contrast search. FIS collects them, and the PC reads them in one piece. What the numbers mean: [AUTO](../../CD-electron-optics/V50-AUTO-V2.05/4-firmware.md#search-curves).

| Step | Command | Answer |
|---|---|---|
| 1 | Send `6E08 0001` (focus), `6E09 0001` (stigmator) or `6E0A 0001` (contrast) with `FA` | |
| 2 | Repeat `CE 83 00 00 04 00` until the last byte is 1 | `00 00 00 01` |
| 3 | `CE 85 00 00 04 00` | Size in bytes, in the last two bytes |
| 4 | `ED 84 00 00 00 00 00 LH LL 00` | The words, **low byte first** |

- After step 4 the mark is 0 again. *[E: `curve_and_profile`; D: SEM32 at 10002716]*
- Every curve ends with the word 0002. The first word is 0001.
- For messages 6E0B, 6E0F: FIS stores all three words. Of 6E0C, 6E0D, 6E10, 6E11 and 6E12 it stores only the first, of 6E09, 6E0A and 6E0E nothing. The message number itself is not stored.
- **There is room for 3,072 words, without a check.** Longer lists overwrite the size and position. The curves of AUTO are far shorter.

### Line profile

Message `6B aa bb` + 16 samples fills block bb (00 to 27) of the 640 samples. aa = 00 stores them, any other value takes the average of old and new. Block 00 with aa = 00 clears the profile first. *[F: F921C; E: `curve_and_profile`]*

### Error codes

| Key | Code | Meaning |
|---|---|---|
| 0 | 00 | Nothing to report |
| 6 | 29 | FIS was restarted |
| 9 | 80 | New values are waiting |
| 9 | 81 | Queue full, message not sent |
| 9 | 82 | No report from the board within 1 s |
| 2 | 04 | Column controller not ready. JSM-5900 family only |

*[E: `polling`, `queue_full`, `fa_wait`; the last one F]*

## Scan modes

Set by `C2 00`. Port values are for 50 Hz mains, 60 Hz in brackets. *[ports E: `scan_modes`; use D: SEM32 10019B06, 1001A3D2, 1001A26F, 1000C135, 100065A1]*

| Mode | Port 218 | Port 216 | [U33/U34](../U33/README.md) bank | Used by PC software 5.26 for |
|---|---|---|---|---|
| 0 | E1 | 00 | 7 | Scan 1, 320 x 240 |
| 1 | 01 | 0C | 0 | Scan 2, 640 x 480. Also X-ray area scan |
| 2 | 01 | 51 (55) | 0 | Scan 3, 10 s, 640 x 480 |
| 3 | 21 | 9A (9E) | 1 | Scan 4 or photo, 80 s, 1280 x 960 |
| 4 | 21 | E2 (E6) | 1 | Scan 4 or photo, 160 s, 1280 x 960 |
| 5 | 61 | EB (EF) | 3 | Scan 4 or photo, 160 s, 2560 x 1920. Only with [`EIM=ON`](../../../Software/5.26/2-settings.md#options-fitted) |
| **6** | 81 | 9A (9E) | 4 | **Photo of a frozen 640 x 480 picture** |
| 7 | 21 | 9A (9E) | 1 | Photo of a frozen 1280 x 960 picture |
| 8 | 61 | EB (EF) | 3 | Photo of a frozen 2560 x 1920 picture |
| 9 | 01 | 0C | 0 | Show a 640 x 480 picture sent by the PC |
| 10 | 21 | 0A (0E) | 1 | The same, 1280 x 960 |
| 11 | 61 | 0B (0F) | 3 | The same, 2560 x 1920 |
| 12 | 01 | 51 (55) | 0 | X-ray line scan, 10 s |
| 13 | 21 | 9A (9E) | 1 | X-ray line scan, 80 s |
| **14** | 21 | 52 (56) | 1 | **Scan 3 at 20 s, 1280 x 960** |
| **15** | E1 | 30 | 7 | **Scan 1 with the LVSE detector** |
| **16** | 01 | 3C | 0 | **Scan 2 with the LVSE detector** |

- **5.26 does not use modes 14, 15 and 16 on a JSM-5600.** It shows the 20 s choice only for the JSM-6060, 6360 and 6460. It skips 15 and 16 if `sem.ini` says JSM-5500, 5510, 5600 or 5610. *[D: Jsm5000 54538A; SEM32 1001999D, 1002A157]* All three are new since V1.32.
- **In EMP mode** (register 25 on; the emission pattern view for [LaB6 guns](../../../Communication/pc-to-hardware/2-commands.md#scan-modes-and-signals)) mode 0 uses 30 and mode 1 uses 3C, the same as modes 15 and 16. The other modes do not change. *[E]*
- **Modes 6 to 11 work with a picture that is already stored.** FIS erases the image memory before modes 0 to 5 and 14 to 16, but not before these. *[F: F3712]*
- **The 60 Hz value** is used after bus message `5704`, the EOS answer to the PC's mains setting. `5702` returns to 50 Hz. *[F: F8964; D: sem_InitPowerSync]*
- **Low digit of port 216:** its lowest two bits give the lines: 01 = 480, 10 = 960, 11 = 1920. 00 means 240, or 480 if the digit is C. Bit 2 is the 60 Hz mark in all other digits. The high digit goes with the speed. *[from the table; that the hardware decodes it this way is I]*
- Modes above 16 change nothing. *[F: F583D]*

## RS485 bus

9600 baud, 8N1. FIS is address 20 and the master. Full reference: [the bus between the boards](../../../Communication/inter-board-bus/README.md).

| Address | Board | Needed to start |
|---|---|---|
| 21 | AUTO | yes |
| 22 | EOS | yes |
| 23 | PANEL | no |
| 24 | HT | yes |
| 25 | EVAC | yes |
| 30 | PRD | no |
| 31 | LV | no |
| 32 | OPTION | no |
| 33 | LBG | no |

*[Names: E: `board_names`, FIS stores the version sent from each address under this name. Needed: F: F0011]*

**Message:** `F1`, length, data, checksum. Length, data and checksum add up to 0 (lowest 8 bits). Example: `F1 02 42 01 BB`. V3.14 sends no `00` after `F1` but accepts one. *[E: `refused_message`, `short_frame`]*

*[F: FA94E sends, FA488 receives, FA377 takes messages out, FAD3E queues them]*

## Program faults

None of these is needed to run the microscope with JEOL's software. They matter for your own software.

| Fault | Effect | Proof |
|---|---|---|
| C1 and C3 copy up to 255 bytes into a buffer of 64 | 70 bytes hang the SCSI side until a FIS reset. C0 refuses too much data, and FA took 3,000 bytes without harm | E: `too_long` |
| Frame counters are not cleared at the start of a capture | [A capture after a broken one ends at the wrong time](7-image-path.md#get-one-finished-picture) | F05E9; E: `capture_interrupted` |
| Horizontal cursor position loses its high byte | [Right fifth of the picture out of reach](7-image-path.md#cursor-lines) | F5752, F5765; E: `cursor` |
| C2 10, unknown C2 commands, D4 and D5 do not set a status | They report the status of the command before. The setting still works | F3712; E: `status_left_over` |
| D2 with byte 1 above 2 | The picture size is whatever the memory held before. It took 0 to 40 s, and once it had not ended after 20 s. The bus goes on | F52A2; E: `random_commands.py` |
| Test picture D2 skips the last byte before each 256 KB border | 257 to 19,474 wrong pixels | E: `test_pictures` |
| The end of a recording takes about 1.4 s in one piece | The bus stops and starts again | E: `record`, and the [bus with all real programs](../../../Communication/inter-board-bus/README.md) |
| A message 6B with a block number above 39 writes behind the line profile | Block 40 changes the position counter of the [search curve](#search-curve), blocks 45 to 255 the curve itself. AUTO sends only blocks 0 to 39 | F921C; E: `block_too_high` |

**A small trap:** a message whose first byte is `FF`, or `1E FF`, makes the main program wait for the PC. FF is its own mark for "waiting for nothing", so it takes such a message for an awaited answer. *[F: F86D4; E: `code_ff`]*

- Until then no value from the boards is stored, while the bus runs normally.
- The next PC command gets a wrong, empty answer with status "good". The one after it is served normally.
- Then the waiting messages are handled too. In the test 60 of them were kept.
- A running PC program asks all the time, so it would hardly be noticed. No board is known to send such a message.

## Registers

How to read the message column: `63` = first byte of the message. `4402` = first two bytes. "Byte 2" or "bytes 3-4" = where the value is, high byte first. **Where a pair such as `4002 4004` is given, 02 stores 0 (off) and 04 stores 1 (on).** Where a range such as `4B80-8F` is given, the low digit is stored. A message with FF or EF as its second byte stores 1. *[E: `register_values`]* A star marks registers that V1.32 does not have.

*[Messages: E, from the test of all messages, and F. Names: D. Software 5.26 translates some numbers, and this was applied here.]* "Read with" is the SCSI command. Its byte 1 is the register number, or the second number given here. For example, `CE 02 00 00 04 00` reads register C2. *[E: `single_reads`]* All registers can be read with D0. With a number that it does not know, a command repeats its own last answer and says "good". So compare the register number in byte 1 of the answer.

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
| 0E * | VentMode | 4322 4324 | C4 05 |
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
| 1B * | CollectorVoltage | 69, byte 2 ÷ 4: 02 = 0 normal, 04 = 1 low | C6 18 |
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
| 36 | DFC | 4A02 4A04 | C8 |
| 37 | OLWobb | 4902 4904 | C8 |
| 38 | WD | 1F00, bytes 3-4 | C8 |
| 40 | StigX | 8A, bytes 3-4 | C8 |
| 41 | StigY | 8B, bytes 3-4 | C8 |
| 48 | ValveErr | 710B, bytes 3-4 | D0 |
| 49 | LvValveAdjMode | 7142: byte 3 = 02 or 04 | D0 |
| 4A | LvMonMode | 7143: byte 3 = 02 or 04 | D0 |
| 4B | LvTableEnd | 71CF | C5 11 |
| 50 | Mag | 8D, byte 2 | C8 |
| 51 | ScanSpeed | 4B80-8F | C8 |
| 52 | Scan rotation | 94, bytes 9-10 | C8 |
| 53 | Rrd | never | C8 |
| 5E | MagRatio | 68, bytes 3-4 | D0 |
| 60 | FineShiftX | 8E, bytes 3-4 | C8 |
| 61 | FineShiftY | 8F, bytes 3-4 | C8 |
| 62 | AfcAlinX | 91, byte 2 | C8 |
| 63 | AfcAlinY | 92, byte 2 | C8 |
| 64 | FineShiftSpeed | never | C8 |
| 65 | FineShiftMode | 3DFF or 4CFF = 0 (stopped), other 3Dxx or 4Cxx = 1 (moving) | C8 |
| 70 | AfcCurr | 90, bytes 3-4 | C8 |
| 71 | AfcWobb | 4D02 4D04 | C8 |
| 80 | Cont | 95, bytes 3-4 | C8 |
| 81 | Brt | 96, bytes 3-4 | C8 |
| 82 | Ims | 4F, byte 2 | C8 |
| 83 | Polarity | 5002 5004 | C8 |
| 84 | ShadowLevel | 97, bytes 3-4 | C8 |
| 85 | Polarity | 5C02 5C04 | C8 |
| 86 | Suppress | 98, bytes 3-4 | C8 |
| 87 | GainFilter | 51, byte 2 | C8 |
| 8C * | BrtFine | only on the 5900 family | C8 |
| 90 | ACB | 5202 5204 | CA |
| 91 | ASD | 5402 5404 | CA |
| 92 | AFD | 5302 5304 | CA |
| 93 | AGC | 4102 4104 4192 4194 | CA |
| 94 | PHOTO_AUTO | 5E02 5E04 | CA |
| 95 | ACCV_AUTO | 5F02 5F04 | D0 |
| 96 * | AGCTYPE | 6A, byte 2 | CA 9D |
| 97 * | AFS | 41A2 41A4 | CA 9E |
| 98 * | AGA | 41B2 41B4 | CA 9F |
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
| BE * | SCS_mode | 7902 7904 | CE 0C |
| C0 | PRD_PHOTO | 7002 7004 | D0 |
| C1 | VideoPrinter | set by FIS from port 150 bit 0, print running | D0 |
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
| D0 | V_BLK | set by FIS at the end of a frame | D0 |
| D1 | ? | never | D0 |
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
| E5 * | StgMove | only on the 5900 family | CB |
| E6 * | StgBacklash_mode | only on the 5900 family | D0 |
| E7 * | holder | only on the 5900 family | CB |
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
| FB | EvacSwitch_ON | set by FIS, see [PC is silent](2-operation.md#when-the-pc-is-silent) | D0 |
| FC | CRU_TSLD_HS_SHIC_StageTyp | 7880-83 | D0 |

**Changes against V1.32:** register 52 works now. In V1.32 it is always 0. Register 02 is read with C4 instead of CC. Registers 53 and D1 are no longer set by any message.

## Timed jobs

Times are counted in 5 ms ticks. *[F: F905A, F8F5E]*

| After | Job |
|---|---|
| 50 ms | Photo text |
| 250 ms | Single freeze, and the start of a C1 capture in slow scans |
| 500 ms | [Pump-down permission](2-operation.md#when-the-pc-is-silent) |
| 1 s | No report from a board: code 82 |
| 2.5 s | [Is the PC alive?](2-operation.md#when-the-pc-is-silent) |

## Waits without a time limit

| Address | Waits for | If it never comes |
|---|---|---|
| F5053 and other image routines | Port 150 bit 7 | No start, or a hang at the next picture command |
| F25CD to F25F4 | End of a SCSI data transfer | Hangs until a SCSI bus reset |
| F25FC to F260B | SCSI chip ready for the status byte | The same |

The command bytes are collected by the SCSI chip itself, so the wait for them in V1.32 is gone. *[F: F22D7; N]*

## Main routines

| Address | Name | Purpose |
|---|---|---|
| F0175 | main | Start-up and main loop |
| F003F | read_model_switch | S1 |
| F22D7 | scsi_interrupt | Events of the SCSI chip |
| F223D | scsi_serve | Handles one command from the PC |
| F26B1 | scsi_dispatch | Chooses the command routine, 32 commands |
| F29C7 | cdb_FA_bus_send_wait | Command FA |
| F86D4 | bus_message | Handles one bus message, 76 types |
| F583D | set_scan_mode | Ports 216 and 218 |
| F5DB8 | photo_text | Text under the photo |
| FAEA8 | bus_init | Bus start |
| F8F5E | timed_jobs | See above |

**All 496 routines are explained in [5-routines.md](5-routines.md)**, all variables, tables and ports in [6-memory-map.md](6-memory-map.md).

## Tools

They need Python with `unicorn` and `capstone`. Run them from the `tools` folder. They use the [V1.32 emulator](../../NM-image-processor/FIS-V1.32/tools) for the processor and the bus.

```bash
python3 scenarios314.py
```

```bash
python3 scenarios314.py missing_25
```

How to make the listing again is in the [shared tools README](../../../Tools/README.md#disassemble-a-v50-program).

**The pseudo-C is only a reading aid.** In 14 places Ghidra dropped a branch. They are marked `BRANCH LOST`. The listing is correct there.
