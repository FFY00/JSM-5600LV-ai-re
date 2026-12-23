# JSM-5600 firmware, named by chip label

These are copies of the chip dumps in the project's original firmware folders. The contents are unchanged. There is one folder per source, `FFY00` and `terminus`, and inside it one folder per circuit board.

Which versions belong to which microscope and software version is in [compatibility.md](../compatibility.md).

## Sources

| Source | Original folder | Whose dump | Where the names come from |
|---|---|---|---|
| terminus | `Firmware (terminus)/` (called `Firmware/` before 2026-12-23) | terminus, 76 dumps | Labels in the board photos |
| FFY00 | `Firmware (FFY00)/` | Filipe, from their own microscope | File names given by Filipe, confirmed by the labels in the [photos](../sem-ffy00-photos.md#programmed-chips) except for HJ |

The Source column in the tables below and the `source` column in `index.csv` say which one each dump came from.

## File names

- Program and data chips: `FUNCTION-BOARD-POSITION-VERSION-PART.bin`, for example `EVAC-FH-U16-V2.01-PS00009.bin`
- Logic chips (GALs): `BOARD-POSITION-PART.jed`, for example `CD-U19-PA00424A.jed`. Their labels have no version. The ones on board AT start with `ACU` because their labels do.

For the terminus dumps, the board and position (`FH`, `U16`) match the original file name (`FH-U16.BIN`) and the text printed on the board. `index.csv` has the same mapping as the tables below, plus the SHA-256 checksum of each file. In it, `new_file` is relative to this folder, and `original_file` and `photo` are relative to the project folder.

The `.HEX` files in `Firmware (terminus)/` are not copied, because each one holds exactly the same data as the `.BIN` with the same name.

## Boards

| Board | Name | Circuit board number | Schematic sheets | Where it is |
|---|---|---|---|---|
| [AT](#board-at) | ATT CPU B. (ACU option) | not visible in the photo (MP-66230 sticker below the board) | 62–65 (PDF page 65) | [operation_overview_1](../../Documentation/Board%20Mapping/operation_overview_1_annotated.jpg) |
| [BJ](#board-bj) | HT I/O B. | PP02122-4 | 15–17 (PDF page 18) | [column_overview_1](../../Documentation/Board%20Mapping/column_overview_1_annotated.jpg) |
| [CD](#board-cd) | EOS I/O B. | PP02161-2 | 19–23 (PDF page 22) | [operation_overview_1](../../Documentation/Board%20Mapping/operation_overview_1_annotated.jpg) |
| [CH](#board-ch) | SCAN GEN. B. | PP02134-3 | 35–38 (PDF page 38) | [operation_overview_1](../../Documentation/Board%20Mapping/operation_overview_1_annotated.jpg) |
| [EF](#board-ef) | Motor stage board (Deben), Filipe's machine only | PP02146-2 | 76–77 (PDF page 79) | [Overview EF EH CF](../../Documentation/Board%20Close-ups%20%28FFY00%29/Overview%20EF%20EH%20CF.jpg) |
| [ES](#board-es) | ESITF CTRL B. (ESITF option) | PP02321-0 | 75 (PDF page 78) | [operation_overview_3](../../Documentation/Board%20Mapping/operation_overview_3_annotated.jpg) |
| [FH](#board-fh) | EVAC. CTRL B. | PP02151-6 | 44–46 (PDF page 47) | [column_overview_1](../../Documentation/Board%20Mapping/column_overview_1_annotated.jpg) |
| [FP](#board-fp) | LV CTRL B. | PP02213-3 | 59–60 (PDF page 62) | [column_overview_1](../../Documentation/Board%20Mapping/column_overview_1_annotated.jpg) |
| [HJ](#board-hj) | OP B. (OKB option, operation panel) | not seen; the schematic says PP02156 | 80 (PDF page 83) | no photo |
| [NM](#board-nm) | FIS CPU (from its chip labels) | PP02181-4 | not listed in the contents | [operation_overview_1](../../Documentation/Board%20Mapping/operation_overview_1_annotated.jpg) |
| [NP](#board-np) | FIS B. | PP02182-3 | 49–56 (PDF page 52) | [operation_overview_1](../../Documentation/Board%20Mapping/operation_overview_1_annotated.jpg) |

Names and sheets come from the contents pages of the 1998 schematics PDF in `Documentation/`. The numbers in the table are from terminus, except EF. **Filipe's machine differs:** NP is PP02183-1, the board on sheets 49–56, and there is no NM. See [the photo page](../sem-ffy00-photos.md#boards).

## Things to know

- **EVAC version (terminus):** the label on FH U16 reads VER 2.01 in both the close-up and the overview photo.
- **Split programs:** CD U22/U23 and NM U28/U31 each hold one program split across two chips. Interleave them byte by byte, with U22 or U28 first, before disassembling for the NEC V50 (x86-compatible). Joined this way, NM contains the text `Ver1.32`, which matches its label, and CD contains `JSM-5600`, `AUTO FUNCTION CPU BOARD` and `16 JUN 1999`.
- **H8/338 dumps are larger than the chip:** AT U44, BJ U21, CD U17, FH U16 and FP U9 are 128 KB files, but the H8/338 is believed to have only 48 KB of ROM (check the datasheet). What follows offset 0xC000 is mostly repeated filler, so it is probably not firmware. It has been left in place.
- **Where the terminus versions come from:** the labels in the photos, which Filipe confirmed match the dumps (2026-12-23). The NM program also has its version number in readable text, and the H8/338 programs have a version record (next section).
- **EVAC V2.07 is a bad dump:** in the program area (0x0000–0xBFFF) every 1 KB block with address line A10 high is a copy of the block before it. So 0x0400–0x07FF, 0x0C00–0x0FFF and so on are missing, which is half of the program. The other half looks real: 0x0000–0x03FF matches V2.01 in 1000 of 1024 bytes. The likely cause is A10 not reaching the chip while reading, for example a bad adapter contact. The second read (`-dump2`) is identical in this area, so the two cannot repair each other. They differ only above 0xC000, outside the chip's ROM. The chip needs to be read again.
- **OKB dump repeats:** the first 32 KB of HJ U6 is repeated at 0x8000. The program ends at 0x1201.
- **FIS V3.14 (NP U20 and U21) is complete:** both files are now 64 KB reads. Joined with U20 first they cover E0000–FFFFF. The lower half, E0000–EFFFF, is blank (FF), as in V1.32, and the program is in F0000–FFFFF. The start jump at FFFF0 leads to FB2DC, and the text `Ver3.14 01/11/28` matches the label. The files replaced on 2026-12-23 were 32 KB, the upper halves only, and their contents are identical to the same half of the new reads.
- **The font dump (NP U70) has a doubtful start:** in 0x0000–0x00D7, data line D5 is always 1. In 181 of these bytes terminus U66 has a 0 there, and that is the only difference between the two files. The inverted copy of the same characters at 0x0400 does not show the change either. So this is most likely a bad contact at the start of the read, affecting character codes 00–1A. Read the chip again. Until then, `terminus/NP/FIS-FONT-NP-U66-V1.00-TR0101-003.bin` very likely has the right bytes.
- **V50-AUTO V2.05 (CD U22 and U23) is complete, with a small doubtful start in U23:** both files are 64 KB, and joined with U22 first (E0000–FFFFF) the start jump at FFFF0 leads to FAD50. In the first 37 bytes of U23, data line D5 is always 1, the same fault as in the NP U70 dump. It only garbles the text at the start (`19 aPr 2002`, `AuTo fUnCtIoN` instead of capitals). The program code starts later, at offset 0x78 of the joined file, so it can be used as it is.
- **V50-AUTO V2.05 calls itself 2.03:** the text inside reads `19 APR 2002`, `JSM-5610` and `Version  2.03`, but both labels say 2.05. The last digit is in U22, which reads well there, so it is probably what the chip really holds. The program itself answers a version request with 2.05, 2002-08-05, so only the text is out of date. See [V50-AUTO V2.05](../Boards/CD-electron-optics/V50-AUTO-V2.05/README.md#the-dump).
- **JV4.01 (EF IC4) is 6809-type code:** the start address at FFFE is 3000, and the first instructions there set up the stack at 2FFF. 68 of the 80 routines that are called more than once start right after a return instruction, which a bad read would break. The file covers the whole 64 KB address range. Only 1000–1016 (zeros), 3000–AF57 and the vectors at the end are used. The rest reads FF.
- **Three kinds of dump from Filipe's programmer went wrong at the very start of the read:** NP U70, CD U23 and the early reads of the CH logic chips, each time with a line reading 1. So the cause is probably the programmer's contacts or power at the start, not the chips. The CH chips were read again until the files were good, and only those reads are here. Read each chip twice, and check the first bytes, or the first fuse of each row in a logic chip. A checksum inside a `.jed` file does not show this fault, because the programmer software calculates it after reading.

## Version records inside the programs

The H8/338 programs answer a version request with a fixed record: message code, version, date. All of the records found match the file names. The date is read as year, month, day.

| File | Code | Record | Version | Date | Address |
|---|---|---|---|---|---|
| ACU-AT-U44-V1.08 | EF32 | 0100 0898 1023 | 1.08 | 1998-10-23 | 2908 |
| HT-BJ-U21-V1.18 | EF24 | 0101 0899 1026 | 1.18 | 1999-10-26 | 31B6 |
| EOS-CD-U17-V1.23 | EF22 | 0102 0399 0719 | 1.23 | 1999-07-19 | 410E |
| EVAC-FH-U16-V2.01 | EF25 | 0200 0199 0520 | 2.01 | 1999-05-20 | 7732 |
| LV-FP-U9-V1.04 | EF31 | 0100 0499 0818 | 1.04 | 1999-08-18 | 1D3A |
| EOS-CD-U17-V1.34 | EF22 | 0103 0401 1026 | 1.34 | 2001-10-26 | 42EA |
| HT-BJ-U21-V1.21 | EF24 | 0102 0101 0220 | 1.21 | 2001-02-20 | 323E |
| LV-FP-U9-V1.07 | EF31 | 0100 0701 0209 | 1.07 | 2001-02-09 | 3B84 |
| EVAC-FH-U16-V2.07 (both reads) | EF25 | 0200 0701 0410 | 2.07 | 2001-04-10 | 896A, repeated at 8D6A by the read fault |

## Board AT

ATT CPU B. (ACU option). Labels are visible in [AT.jpg](../../Documentation/Board%20Close-ups%20%28terminus%29/AT.jpg).

| File | Source | Original | Label text | Chip | Note |
|---|---|---|---|---|---|
| [ACU-AT-U44-V1.08-PS00021.bin](terminus/AT/ACU-AT-U44-V1.08-PS00021.bin) | terminus | [AT-U44.BIN](../../Firmware%20%28terminus%29/AT-U44.BIN) | PS00021 5600 / ACU AT U44 / VER 1.08 | H8/338 microcontroller (HD6473388CP10) |  |
| [ACU-AT-U22-PA00490.jed](terminus/AT/ACU-AT-U22-PA00490.jed) | terminus | [AT-U22.JED](../../Firmware%20%28terminus%29/AT-U22.JED) | ACU U22 PA00490 | GAL16V8D logic chip |  |
| [ACU-AT-U23-PA00491.jed](terminus/AT/ACU-AT-U23-PA00491.jed) | terminus | [AT-U23.JED](../../Firmware%20%28terminus%29/AT-U23.JED) | ACU U23 PA00491 | GAL16V8D logic chip |  |
| [ACU-AT-U36-PA00492.jed](terminus/AT/ACU-AT-U36-PA00492.jed) | terminus | [AT-U36.JED](../../Firmware%20%28terminus%29/AT-U36.JED) | ACU U36 PA00492 | GAL16V8D logic chip |  |
| [ACU-AT-U37-PA00493.jed](terminus/AT/ACU-AT-U37-PA00493.jed) | terminus | [AT-U37.JED](../../Firmware%20%28terminus%29/AT-U37.JED) | ACU U37 PA00493 | GAL16V8D logic chip |  |

## Board BJ

HT I/O B. Labels are visible in [BJ.jpg](../../Documentation/Board%20Close-ups%20%28terminus%29/BJ.jpg).

| File | Source | Original | Label text | Chip | Note |
|---|---|---|---|---|---|
| [HT-BJ-U21-V1.18-PS00010.bin](terminus/BJ/HT-BJ-U21-V1.18-PS00010.bin) | terminus | [BJ-U21.BIN](../../Firmware%20%28terminus%29/BJ-U21.BIN) | PS00010 5600 / HT BJ U21 / VER 1.18 | H8/338 microcontroller (HD6473388CP10) |  |
| [HT-BJ-U21-V1.21-PS00010.bin](FFY00/BJ/HT-BJ-U21-V1.21-PS00010.bin) | FFY00 | [HT-BJ-U21-V1.21-PS00010.bin](../../Firmware%20%28FFY00%29/HT-BJ-U21-V1.21-PS00010.bin) | PS00010 55/56 / HT BJ U21 / VER 1.21 | H8/338 microcontroller (HD6473388CP10) | Matches the version record inside the program. Label and chip type confirmed by photo. |

## Board CD

EOS I/O B. Labels are visible in [CD.jpg](../../Documentation/Board%20Close-ups%20%28terminus%29/CD.jpg).

| File | Source | Original | Label text | Chip | Note |
|---|---|---|---|---|---|
| [EOS-CD-U17-V1.23-PS00011.bin](terminus/CD/EOS-CD-U17-V1.23-PS00011.bin) | terminus | [CD-U17.BIN](../../Firmware%20%28terminus%29/CD-U17.BIN) | PS00011 5600 / EOS CD U17 / VER 1.23 | H8/338 microcontroller (HD6473388CP10) |  |
| [EOS-CD-U17-V1.34-PS00011.bin](FFY00/CD/EOS-CD-U17-V1.34-PS00011.bin) | FFY00 | [EOS-CD-U17-V1.34-PS00011.bin](../../Firmware%20%28FFY00%29/EOS-CD-U17-V1.34-PS00011.bin) | PS00011 55/56 / EOS CD U17 / VER 1.34 | H8/338 microcontroller (HD6473388CP10) | Matches the version record inside the program. Label and chip type confirmed by photo. |
| [V50-AUTO-CD-U22-V1.24-TR0101-002.bin](terminus/CD/V50-AUTO-CD-U22-V1.24-TR0101-002.bin) | terminus | [CD-U22.BIN](../../Firmware%20%28terminus%29/CD-U22.BIN) | TR0101-002 5600 / V50-AUTO CD U22 / VER 1.24 | EPROM, 64 KB | Even bytes of the V50 program; pairs with U23. |
| [V50-AUTO-CD-U23-V1.24-TR0101-002.bin](terminus/CD/V50-AUTO-CD-U23-V1.24-TR0101-002.bin) | terminus | [CD-U23.BIN](../../Firmware%20%28terminus%29/CD-U23.BIN) | TR0101-002 5600 / V50-AUTO CD U23 / VER 1.24 | EPROM, 64 KB | Odd bytes of the V50 program; pairs with U22. |
| [8-SCAN-CD-U65-V1.00-TR0101-004.bin](terminus/CD/8-SCAN-CD-U65-V1.00-TR0101-004.bin) | terminus | [CD-U65.BIN](../../Firmware%20%28terminus%29/CD-U65.BIN) | TR0101-004 5600 / 8-SCAN CD U65 / VER 1.00 | EPROM, 32 KB |  |
| [8-SCAN-CD-U75-V1.00-TR0101-004.bin](terminus/CD/8-SCAN-CD-U75-V1.00-TR0101-004.bin) | terminus | [CD-U75.BIN](../../Firmware%20%28terminus%29/CD-U75.BIN) | TR0101-004 5600 / 8-SCAN CD U75 / VER 1.00 | EPROM, 32 KB |  |
| [V50-AUTO-CD-U22-V2.05-TR0105-002.bin](FFY00/CD/V50-AUTO-CD-U22-V2.05-TR0105-002.bin) | FFY00 | [V50-AUTO-CD-U22-V2.05-TR0105-002-55-56.bin](../../Firmware%20%28FFY00%29/V50-AUTO-CD-U22-V2.05-TR0105-002-55-56.bin) | TR0105-002 55/56 / V50-AUTO CD U22 / VER 2.05 | EPROM, 64 KB (M27C512) | Even bytes of the V50 program; pairs with U23. Complete, no sign of a bad read. The text inside says 2.03, see Things to know. Label and chip type confirmed by photo. |
| [V50-AUTO-CD-U23-V2.05-TR0105-002.bin](FFY00/CD/V50-AUTO-CD-U23-V2.05-TR0105-002.bin) | FFY00 | [V50-AUTO-CD-U23-V2.05-TR0105-002-55-56.bin](../../Firmware%20%28FFY00%29/V50-AUTO-CD-U23-V2.05-TR0105-002-55-56.bin) | TR0105-002 55/56 / V50-AUTO CD U23 / VER 2.05 | EPROM, 64 KB (M27C512) | Odd bytes of the V50 program; pairs with U22. Complete, but DOUBTFUL START: data line D5 reads 1 in the first 37 bytes, which hold only text, see Things to know. Label and chip type confirmed by photo. |
| [8-SCAN-CD-U65-V1.00-TR0101-004.bin](FFY00/CD/8-SCAN-CD-U65-V1.00-TR0101-004.bin) | FFY00 | [8-SCAN-CD-U65-V1.00-TR0101-004-5600.bin](../../Firmware%20%28FFY00%29/8-SCAN-CD-U65-V1.00-TR0101-004-5600.bin) | TR0101-004 5600 / 8-SCAN CD U65 / VER 1.00 | EPROM, 32 KB (M27C256B) | Identical to the terminus dump of the same position. Position and chip type confirmed by photo; the label is partly hidden there. |
| [8-SCAN-CD-U75-V1.00-TR0101-004.bin](FFY00/CD/8-SCAN-CD-U75-V1.00-TR0101-004.bin) | FFY00 | [8-SCAN-CD-U75-V1.00-TR0101-004-5600.bin](../../Firmware%20%28FFY00%29/8-SCAN-CD-U75-V1.00-TR0101-004-5600.bin) | TR0101-004 5600 / 8-SCAN CD U75 / VER 1.00 | EPROM, 32 KB (M27C256B) | Identical to the terminus dump of the same position. Position and chip type confirmed by photo; the label is partly hidden there. |
| [CD-U7-PA00423.jed](terminus/CD/CD-U7-PA00423.jed) | terminus | [CD-U7.JED](../../Firmware%20%28terminus%29/CD-U7.JED) | [torn]7 PA00423 | GAL16V8D logic chip | Label is torn: only "7 PA00423" is readable. Position confirmed by the U7 printed on the board. |
| [CD-U19-PA00424A.jed](terminus/CD/CD-U19-PA00424A.jed) | terminus | [CD-U19.JED](../../Firmware%20%28terminus%29/CD-U19.JED) | CD U19 PA00424A | GAL16V8D logic chip |  |
| [CD-U31-PA00425.jed](terminus/CD/CD-U31-PA00425.jed) | terminus | [CD-U31.JED](../../Firmware%20%28terminus%29/CD-U31.JED) | CD U31 PA00425 | GAL16V8D logic chip |  |
| [CD-U34-PA00426.jed](terminus/CD/CD-U34-PA00426.jed) | terminus | [CD-U34.JED](../../Firmware%20%28terminus%29/CD-U34.JED) | CD U34 PA00426 | GAL16V8D logic chip |  |
| [CD-U38-PA00427A.jed](terminus/CD/CD-U38-PA00427A.jed) | terminus | [CD-U38.JED](../../Firmware%20%28terminus%29/CD-U38.JED) | CD U38 PA00427A | GAL16V8D logic chip |  |
| [CD-U49-PA00428A.jed](terminus/CD/CD-U49-PA00428A.jed) | terminus | [CD-U49.JED](../../Firmware%20%28terminus%29/CD-U49.JED) | CD U49 PA00428A | GAL16V8D logic chip |  |
| [CD-U53-PA00429.jed](terminus/CD/CD-U53-PA00429.jed) | terminus | [CD-U53.JED](../../Firmware%20%28terminus%29/CD-U53.JED) | CD U53 PA00429 | GAL16V8D logic chip |  |

## Board CH

SCAN GEN. B. Labels are visible in [CH.jpg](../../Documentation/Board%20Close-ups%20%28terminus%29/CH.jpg) (terminus) and [CH.jpg](../../Documentation/Board%20Close-ups%20%28FFY00%29/CH.jpg) (FFY00, board PP02134-3A).

| File | Source | Original | Label text | Chip | Note |
|---|---|---|---|---|---|
| [CH-U29-PA00422A.jed](terminus/CH/CH-U29-PA00422A.jed) | terminus | [CH-U29.JED](../../Firmware%20%28terminus%29/CH-U29.JED) | CH U29 PA00422A | GAL16V8D logic chip |  |
| [CH-U29-PA00422B.jed](FFY00/CH/CH-U29-PA00422B.jed) | FFY00 | [CH-U29-PA00422B.jed](../../Firmware%20%28FFY00%29/CH-U29-PA00422B.jed) | CH U29 PA00422B | GAL16V8D logic chip | Third read, looks good: unused rows are all zeros, and fuse columns 1–31 are the same as in the first read. Column 0 comes from the third read only. Label and chip type confirmed by photo. |
| [CH-U34-PA00497A.jed](terminus/CH/CH-U34-PA00497A.jed) | terminus | [CH-U34.JED](../../Firmware%20%28terminus%29/CH-U34.JED) | CH U34 PA00497A | GAL16V8D logic chip |  |
| [CH-U34-PA00497B.jed](FFY00/CH/CH-U34-PA00497B.jed) | FFY00 | [CH-U34-PA00497B.jed](../../Firmware%20%28FFY00%29/CH-U34-PA00497B.jed) | CH U34 PA00497B | GAL16V8D logic chip | Second read, looks good: unused rows are all zeros, and fuse columns 1–31 are the same in both reads. Column 0 comes from the second read only. Label and chip type confirmed by photo. |
| [CH-U35-PA00498A.jed](terminus/CH/CH-U35-PA00498A.jed) | terminus | [CH-U35.JED](../../Firmware%20%28terminus%29/CH-U35.JED) | CH U35 PA00498A | GAL16V8D logic chip |  |
| [CH-U35-PA00498C.jed](FFY00/CH/CH-U35-PA00498C.jed) | FFY00 | [CH-U35-PA00498C.jed](../../Firmware%20%28FFY00%29/CH-U35-PA00498C.jed) | CH U35 PA00498C | GAL16V8D logic chip | Second read, looks good: unused rows are all zeros, and fuse columns 1–31 are the same in both reads. Column 0 comes from the second read only. Label and chip type confirmed by photo. |

## Board EF

- Name on schematic: motor stage board, made by Deben. Filipe's machine only, there is no terminus photo or dump
- Circuit board number: PP02146-2, with EH (PP02147-1) mounted on it
- Schematic sheets: 76–77 (PDF page 79)
- Photos: [EF EH](../../Documentation/Board%20Close-ups%20%28FFY00%29/EF%20EH.jpg) (board), [Overview EF EH CF](../../Documentation/Board%20Close-ups%20%28FFY00%29/Overview%20EF%20EH%20CF.jpg) (where it is)

| File | Source | Original | Label text | Chip | Note |
|---|---|---|---|---|---|
| [JV4.01-EF-IC4.bin](FFY00/EF/JV4.01-EF-IC4.bin) | FFY00 | [JV4.01.bin](../../Firmware%20%28FFY00%29/JV4.01.bin) | JV4.01 | EPROM, 64 KB (28 pins, type hidden by the label) | Program for a 6809-type processor, no sign of a bad read, see Things to know. Label and position confirmed by photo. |

## Board ES

ESITF CTRL B. (ESITF option). Labels are visible in [ES.jpg](../../Documentation/Board%20Close-ups%20%28terminus%29/ES.jpg).

| File | Source | Original | Label text | Chip | Note |
|---|---|---|---|---|---|
| [ES-U11-PA00494.jed](terminus/ES/ES-U11-PA00494.jed) | terminus | [ES-U11.JED](../../Firmware%20%28terminus%29/ES-U11.JED) | ES U11 PA00494 | GAL16V8D logic chip |  |

## Board FH

EVAC. CTRL B. Labels are visible in [FH.jpg](../../Documentation/Board%20Close-ups%20%28terminus%29/FH.jpg).

| File | Source | Original | Label text | Chip | Note |
|---|---|---|---|---|---|
| [EVAC-FH-U16-V2.01-PS00009.bin](terminus/FH/EVAC-FH-U16-V2.01-PS00009.bin) | terminus | [FH-U16.BIN](../../Firmware%20%28terminus%29/FH-U16.BIN) | PS00009 5600 / EVAC FH U16 / VER 2.01 | H8/338 microcontroller (HD6473388CP10) |  |
| [EVAC-FH-U16-V2.07-PS00009.bin](FFY00/FH/EVAC-FH-U16-V2.07-PS00009.bin) | FFY00 | [EVAC-FH-U16-V2.07-PS00009.bin](../../Firmware%20%28FFY00%29/EVAC-FH-U16-V2.07-PS00009.bin) | PS00009 55/56 / EVAC FH U16 / VER 2.07 | H8/338 microcontroller (HD6473388CP10) | BAD DUMP: half of the program is missing, see Things to know. Matches the version record inside the program. Label and chip type confirmed by photo. |
| [EVAC-FH-U16-V2.07-PS00009-dump2.bin](FFY00/FH/EVAC-FH-U16-V2.07-PS00009-dump2.bin) | FFY00 | [EVAC-FH-U16-V2.07-PS00009-dump2.bin](../../Firmware%20%28FFY00%29/EVAC-FH-U16-V2.07-PS00009-dump2.bin) | PS00009 55/56 / EVAC FH U16 / VER 2.07 | H8/338 microcontroller (HD6473388CP10) | BAD DUMP: second read of the same chip with the same fault. Label and chip type confirmed by photo. |

## Board FP

LV CTRL B. Labels are visible in [FP.jpg](../../Documentation/Board%20Close-ups%20%28terminus%29/FP.jpg).

| File | Source | Original | Label text | Chip | Note |
|---|---|---|---|---|---|
| [LV-FP-U9-V1.04-PS00015.bin](terminus/FP/LV-FP-U9-V1.04-PS00015.bin) | terminus | [FP-U9.BIN](../../Firmware%20%28terminus%29/FP-U9.BIN) | PS00015 5600 / LV FP U9 / VER 1.04 | H8/338 microcontroller (HD6473388CP10) |  |
| [LV-FP-U9-V1.07-PS00015.bin](FFY00/FP/LV-FP-U9-V1.07-PS00015.bin) | FFY00 | [LV-FP-U9-V1.07-PS00015.bin](../../Firmware%20%28FFY00%29/LV-FP-U9-V1.07-PS00015.bin) | PS00015 55/56 / LV FP U9 / VER 1.07 | H8/338 microcontroller (HD6473388CP10) | Matches the version record inside the program. Label and chip type confirmed by photo. |

## Board HJ

OP B. (OKB option, operation panel). No photo of this board.

| File | Source | Original | Label text | Chip | Note |
|---|---|---|---|---|---|
| [OKB-HJ-U6-V1.02-PS00014.bin](FFY00/HJ/OKB-HJ-U6-V1.02-PS00014.bin) | FFY00 | [OKB-HJ-U6-V1.02-PS00014.bin](../../Firmware%20%28FFY00%29/OKB-HJ-U6-V1.02-PS00014.bin) | no photo | H8/330 microcontroller (HD6473308) per the 1998 schematic, not checked on the board | Version confirmed by the program: it answers "102" and "971202" (1997-12-02). See [OKB V1.02](../Boards/HJ-operation-panel/OKB-V1.02/README.md). |

## Board NM

FIS CPU (from its chip labels). Labels are visible in [NM.jpg](../../Documentation/Board%20Close-ups%20%28terminus%29/NM.jpg).

| File | Source | Original | Label text | Chip | Note |
|---|---|---|---|---|---|
| [FIS-CPU-NM-U28-V1.32-TR0101-001.bin](terminus/NM/FIS-CPU-NM-U28-V1.32-TR0101-001.bin) | terminus | [NM-U28.BIN](../../Firmware%20%28terminus%29/NM-U28.BIN) | TR0101-001 5600 / FIS CPU NM U28 / VER 1.32 | EPROM, 64 KB | Even bytes of the V50 program; pairs with U31. |
| [FIS-CPU-NM-U31-V1.32-TR0101-001.bin](terminus/NM/FIS-CPU-NM-U31-V1.32-TR0101-001.bin) | terminus | [NM-U31.BIN](../../Firmware%20%28terminus%29/NM-U31.BIN) | TR0101-001 5600 / FIS CPU NM U31 / VER 1.32 | EPROM, 64 KB | Odd bytes of the V50 program; pairs with U28. |
| [NM-U10-PA00430.jed](terminus/NM/NM-U10-PA00430.jed) | terminus | [NM-U10.JED](../../Firmware%20%28terminus%29/NM-U10.JED) | NM U10 PA00430 | GAL16V8D logic chip |  |
| [NM-U14-PA00431.jed](terminus/NM/NM-U14-PA00431.jed) | terminus | [NM-U14.JED](../../Firmware%20%28terminus%29/NM-U14.JED) | NM U14 PA00431 | GAL16V8D logic chip |  |
| [NM-U17-PA00432.jed](terminus/NM/NM-U17-PA00432.jed) | terminus | [NM-U17.JED](../../Firmware%20%28terminus%29/NM-U17.JED) | NM U17 PA00432 | GAL16V8D logic chip |  |
| [NM-U18-PA00433.jed](terminus/NM/NM-U18-PA00433.jed) | terminus | [NM-U18.JED](../../Firmware%20%28terminus%29/NM-U18.JED) | NM U18 PA00433 | GAL16V8D logic chip |  |
| [NM-U22-PA00434A.jed](terminus/NM/NM-U22-PA00434A.jed) | terminus | [NM-U22.JED](../../Firmware%20%28terminus%29/NM-U22.JED) | NM U22 PA00434A | GAL16V8D logic chip |  |
| [NM-U25-PA00435.jed](terminus/NM/NM-U25-PA00435.jed) | terminus | [NM-U25.JED](../../Firmware%20%28terminus%29/NM-U25.JED) | NM U25 PA00435 | GAL16V8D logic chip |  |
| [NM-U26-PA00436.jed](terminus/NM/NM-U26-PA00436.jed) | terminus | [NM-U26.JED](../../Firmware%20%28terminus%29/NM-U26.JED) | NM U26 PA00436 | GAL16V8D logic chip |  |

## Board NP

FIS B. Labels are visible in [NP.jpg](../../Documentation/Board%20Close-ups%20%28terminus%29/NP.jpg).

| File | Source | Original | Label text | Chip | Note |
|---|---|---|---|---|---|
| [FIS-B-NP-U55-V1.00-PS00023.bin](terminus/NP/FIS-B-NP-U55-V1.00-PS00023.bin) | terminus | [NP-U55.BIN](../../Firmware%20%28terminus%29/NP-U55.BIN) | PS00023 5600 / FIS B NP U55 / VER 1.00 | EPROM, 32 KB |  |
| [FIS-B-NP-U63-V1.00-PS00024.bin](terminus/NP/FIS-B-NP-U63-V1.00-PS00024.bin) | terminus | [NP-U63.BIN](../../Firmware%20%28terminus%29/NP-U63.BIN) | PS00024 5600 / FIS B NP U63 / VER 1.00 | EPROM, 32 KB |  |
| [FIS-B-NP-U64-V1.00-PS00024.bin](terminus/NP/FIS-B-NP-U64-V1.00-PS00024.bin) | terminus | [NP-U64.BIN](../../Firmware%20%28terminus%29/NP-U64.BIN) | PS00024 5600 / FIS B NP U64 / VER 1.00 | EPROM, 32 KB |  |
| [FIS-FONT-NP-U66-V1.00-TR0101-003.bin](terminus/NP/FIS-FONT-NP-U66-V1.00-TR0101-003.bin) | terminus | [NP-U66.BIN](../../Firmware%20%28terminus%29/NP-U66.BIN) | TR0101-003 5600 / FIS FONT NP U66 / VER 1.00 | EPROM, 32 KB |  |
| [FIS-B-NP-U81-V1.00-PS00023.bin](terminus/NP/FIS-B-NP-U81-V1.00-PS00023.bin) | terminus | [NP-U81.BIN](../../Firmware%20%28terminus%29/NP-U81.BIN) | PS00023 5600 / FIS B NP U81 / VER 1.00 | EPROM, 32 KB |  |
| [V50-FIS-NP-U20-V3.14-TR0101-001.bin](FFY00/NP/V50-FIS-NP-U20-V3.14-TR0101-001.bin) | FFY00 | [V50-FIS-NP-U20-V3.14-TR0101-001-55-56.bin](../../Firmware%20%28FFY00%29/V50-FIS-NP-U20-V3.14-TR0101-001-55-56.bin) | TR0101-001 55/56 / V50-FIS NP U20 / VER 3.14 | EPROM, 64 KB (M27C512) | Complete. Read twice (first 2026-12-23 as 32 KB, then as 64 KB): the upper half is identical in both reads, the lower half is blank (FF). Even bytes of the V50 program; pairs with U21. Label and chip type confirmed by photo. |
| [V50-FIS-NP-U21-V3.14-TR0101-001.bin](FFY00/NP/V50-FIS-NP-U21-V3.14-TR0101-001.bin) | FFY00 | [V50-FIS-NP-U21-V3.14-TR0101-001-55-56.bin](../../Firmware%20%28FFY00%29/V50-FIS-NP-U21-V3.14-TR0101-001-55-56.bin) | TR0101-001 55/56 / V50-FIS NP U21 / VER 3.14 | EPROM, 64 KB (M27C512) | Complete. Read twice (first 2026-12-23 as 32 KB, then as 64 KB): the upper half is identical in both reads, the lower half is blank (FF). Odd bytes of the V50 program; pairs with U20. Label and chip type confirmed by photo. |
| [FIS-B-NP-U33-V1.01-PS00023.bin](FFY00/NP/FIS-B-NP-U33-V1.01-PS00023.bin) | FFY00 | [FIS-B-NP-U33-V1.01-PS00023-5600.bin](../../Firmware%20%28FFY00%29/FIS-B-NP-U33-V1.01-PS00023-5600.bin) | PS00023 5600 / FIS B NP U33 / VER 1.01 | EPROM, 32 KB (M27C256B) | High byte; pairs with U34. The pair forms regular tables, no sign of a bad read. Label and chip type confirmed by photo. |
| [FIS-B-NP-U34-V1.01-PS00023.bin](FFY00/NP/FIS-B-NP-U34-V1.01-PS00023.bin) | FFY00 | [FIS-B-NP-U34-V1.01-PS00023-5600.bin](../../Firmware%20%28FFY00%29/FIS-B-NP-U34-V1.01-PS00023-5600.bin) | PS00023 5600 / FIS B NP U34 / VER 1.01 | EPROM, 32 KB (M27C256B) | Low byte; pairs with U33. The pair forms regular tables, no sign of a bad read. Label and chip type confirmed by photo. |
| [FIS-B-NP-U35-V1.01-PS00024.bin](FFY00/NP/FIS-B-NP-U35-V1.01-PS00024.bin) | FFY00 | [FIS-B-NP-U35-V1.01-PS00024-5600.bin](../../Firmware%20%28FFY00%29/FIS-B-NP-U35-V1.01-PS00024-5600.bin) | PS00024 5600 / FIS B NP U35 / VER 1.01 | EPROM, 32 KB (M27C256B) | High byte; pairs with U36. The pair forms regular tables, no sign of a bad read. Label and chip type confirmed by photo. |
| [FIS-B-NP-U36-V1.01-PS00024.bin](FFY00/NP/FIS-B-NP-U36-V1.01-PS00024.bin) | FFY00 | [FIS-B-NP-U36-V1.01-PS00024-5600.bin](../../Firmware%20%28FFY00%29/FIS-B-NP-U36-V1.01-PS00024-5600.bin) | PS00024 5600 / FIS B NP U36 / VER 1.01 | EPROM, 32 KB (M27C256B) | Low byte; pairs with U35. The pair forms regular tables, no sign of a bad read. Label and chip type confirmed by photo. |
| [FIS-FONT-NP-U70-V1.00-TR0101-003.bin](FFY00/NP/FIS-FONT-NP-U70-V1.00-TR0101-003.bin) | FFY00 | [FIS-FONT-NP-U70-V1.00-TR0101-003-5600.bin](../../Firmware%20%28FFY00%29/FIS-FONT-NP-U70-V1.00-TR0101-003-5600.bin) | TR0101-003 5600 / FIS FONT NP U70 / VER 1.00 | EPROM, 32 KB (M27C256B) | DOUBTFUL START: data line D5 reads 1 in all of the first 0xD8 bytes, see Things to know. The rest is identical to terminus U66, which has the same label. Label and chip type confirmed by photo. |
| [NP-U1-PA00438.jed](terminus/NP/NP-U1-PA00438.jed) | terminus | [NP-U1.JED](../../Firmware%20%28terminus%29/NP-U1.JED) | NP U1 PA00438 | GAL16V8D logic chip |  |
| [NP-U2-PA00441.jed](terminus/NP/NP-U2-PA00441.jed) | terminus | [NP-U2.JED](../../Firmware%20%28terminus%29/NP-U2.JED) | NP U2 PA00441 | GAL16V8D logic chip |  |
| [NP-U22-PA00457.jed](terminus/NP/NP-U22-PA00457.jed) | terminus | [NP-U22.JED](../../Firmware%20%28terminus%29/NP-U22.JED) | NP U22 PA00457 | GAL16V8D logic chip |  |
| [NP-U29-PA00442.jed](terminus/NP/NP-U29-PA00442.jed) | terminus | [NP-U29.JED](../../Firmware%20%28terminus%29/NP-U29.JED) | NP U29 PA00442 | GAL16V8D logic chip |  |
| [NP-U31-PA00447.jed](terminus/NP/NP-U31-PA00447.jed) | terminus | [NP-U31.JED](../../Firmware%20%28terminus%29/NP-U31.JED) | NP U31 PA00447 | GAL16V8D logic chip |  |
| [NP-U32-PA00458.jed](terminus/NP/NP-U32-PA00458.jed) | terminus | [NP-U32.JED](../../Firmware%20%28terminus%29/NP-U32.JED) | NP U32 PA00458 | GAL16V8D logic chip |  |
| [NP-U74-PA00448.jed](terminus/NP/NP-U74-PA00448.jed) | terminus | [NP-U74.JED](../../Firmware%20%28terminus%29/NP-U74.JED) | NP U74 PA00448 | GAL16V8D logic chip |  |
| [NP-U75-PA00449.jed](terminus/NP/NP-U75-PA00449.jed) | terminus | [NP-U75.JED](../../Firmware%20%28terminus%29/NP-U75.JED) | NP U75 PA00449 | GAL16V8D logic chip |  |
| [NP-U83-PA00472.jed](terminus/NP/NP-U83-PA00472.jed) | terminus | [NP-U83.JED](../../Firmware%20%28terminus%29/NP-U83.JED) | NP U83 PA00472 | GAL16V8D logic chip |  |
| [NP-U84-PA00437.jed](terminus/NP/NP-U84-PA00437.jed) | terminus | [NP-U84.JED](../../Firmware%20%28terminus%29/NP-U84.JED) | NP U84 PA00437 | GAL16V8D logic chip |  |
| [NP-U96-PA00450.jed](terminus/NP/NP-U96-PA00450.jed) | terminus | [NP-U96.JED](../../Firmware%20%28terminus%29/NP-U96.JED) | NP U96 PA00450 | GAL16V8D logic chip |  |
| [NP-U99-PA00451.jed](terminus/NP/NP-U99-PA00451.jed) | terminus | [NP-U99.JED](../../Firmware%20%28terminus%29/NP-U99.JED) | NP U99 PA00451 | GAL16V8D logic chip |  |
| [NP-V1-PA00459.jed](terminus/NP/NP-V1-PA00459.jed) | terminus | [NP-V1.JED](../../Firmware%20%28terminus%29/NP-V1.JED) | NP V1 PA00459 | GAL16V8D logic chip |  |
| [NP-V2-PA00460.jed](terminus/NP/NP-V2-PA00460.jed) | terminus | [NP-V2.JED](../../Firmware%20%28terminus%29/NP-V2.JED) | NP V2 PA00460 | GAL16V8D logic chip |  |
| [NP-V4-PA00473.jed](terminus/NP/NP-V4-PA00473.jed) | terminus | [NP-V4.JED](../../Firmware%20%28terminus%29/NP-V4.JED) | NP V4 PA00473 | GAL16V8D logic chip |  |
| [NP-V13-PA00452.jed](terminus/NP/NP-V13-PA00452.jed) | terminus | [NP-V13.JED](../../Firmware%20%28terminus%29/NP-V13.JED) | NP V13 PA00452 | GAL16V8D logic chip |  |
| [NP-V14-PA00461.jed](terminus/NP/NP-V14-PA00461.jed) | terminus | [NP-V14.JED](../../Firmware%20%28terminus%29/NP-V14.JED) | NP V14 PA00461 | GAL16V8D logic chip |  |
| [NP-V15-PA00462.jed](terminus/NP/NP-V15-PA00462.jed) | terminus | [NP-V15.JED](../../Firmware%20%28terminus%29/NP-V15.JED) | NP V15 PA00462 | GAL16V8D logic chip |  |
| [NP-V21-PA00453.jed](terminus/NP/NP-V21-PA00453.jed) | terminus | [NP-V21.JED](../../Firmware%20%28terminus%29/NP-V21.JED) | NP V21 PA00453 | GAL16V8D logic chip |  |
| [NP-V23-PA00463.jed](terminus/NP/NP-V23-PA00463.jed) | terminus | [NP-V23.JED](../../Firmware%20%28terminus%29/NP-V23.JED) | NP V23 PA00463 | GAL16V8D logic chip |  |
| [NP-V24-PA00464.jed](terminus/NP/NP-V24-PA00464.jed) | terminus | [NP-V24.JED](../../Firmware%20%28terminus%29/NP-V24.JED) | NP V24 PA00464 | GAL16V8D logic chip |  |
| [NP-V25-PA00439.jed](terminus/NP/NP-V25-PA00439.jed) | terminus | [NP-V25.JED](../../Firmware%20%28terminus%29/NP-V25.JED) | NP V25 PA00439 | GAL16V8D logic chip |  |
| [NP-V26-PA00443.jed](terminus/NP/NP-V26-PA00443.jed) | terminus | [NP-V26.JED](../../Firmware%20%28terminus%29/NP-V26.JED) | NP V26 PA00443 | GAL16V8D logic chip |  |
| [NP-V27-PA00454.jed](terminus/NP/NP-V27-PA00454.jed) | terminus | [NP-V27.JED](../../Firmware%20%28terminus%29/NP-V27.JED) | NP V27 PA00454 | GAL16V8D logic chip |  |
| [NP-V29-PA00465.jed](terminus/NP/NP-V29-PA00465.jed) | terminus | [NP-V29.JED](../../Firmware%20%28terminus%29/NP-V29.JED) | NP V29 PA00465 | GAL16V8D logic chip |  |
| [NP-V30-PA00466.jed](terminus/NP/NP-V30-PA00466.jed) | terminus | [NP-V30.JED](../../Firmware%20%28terminus%29/NP-V30.JED) | NP V30 PA00466 | GAL16V8D logic chip |  |
| [NP-V32-PA00474.jed](terminus/NP/NP-V32-PA00474.jed) | terminus | [NP-V32.JED](../../Firmware%20%28terminus%29/NP-V32.JED) | NP V32 PA00474 | GAL16V8D logic chip |  |
| [NP-V35-PA00444A.jed](terminus/NP/NP-V35-PA00444A.jed) | terminus | [NP-V35.JED](../../Firmware%20%28terminus%29/NP-V35.JED) | NP V35 PA00444A | GAL16V8D logic chip |  |
| [NP-V37-PA00455.jed](terminus/NP/NP-V37-PA00455.jed) | terminus | [NP-V37.JED](../../Firmware%20%28terminus%29/NP-V37.JED) | NP V37 PA00455 | GAL16V8D logic chip |  |
| [NP-V39-PA00467.jed](terminus/NP/NP-V39-PA00467.jed) | terminus | [NP-V39.JED](../../Firmware%20%28terminus%29/NP-V39.JED) | NP V39 PA00467 | GAL16V8D logic chip |  |
| [NP-V40-PA00468A.jed](terminus/NP/NP-V40-PA00468A.jed) | terminus | [NP-V40.JED](../../Firmware%20%28terminus%29/NP-V40.JED) | NP V40 PA00468A | GAL16V8D logic chip |  |
| [NP-V42-PA00440.jed](terminus/NP/NP-V42-PA00440.jed) | terminus | [NP-V42.JED](../../Firmware%20%28terminus%29/NP-V42.JED) | NP V42 PA00440 | GAL16V8D logic chip |  |
| [NP-V44-PA00445.jed](terminus/NP/NP-V44-PA00445.jed) | terminus | [NP-V44.JED](../../Firmware%20%28terminus%29/NP-V44.JED) | NP V44 PA00445 | GAL16V8D logic chip |  |
| [NP-V46-PA00456.jed](terminus/NP/NP-V46-PA00456.jed) | terminus | [NP-V46.JED](../../Firmware%20%28terminus%29/NP-V46.JED) | NP V46 PA00456 | GAL16V8D logic chip |  |
| [NP-V49-PA00469.jed](terminus/NP/NP-V49-PA00469.jed) | terminus | [NP-V49.JED](../../Firmware%20%28terminus%29/NP-V49.JED) | NP V49 PA00469 | GAL16V8D logic chip |  |
| [NP-V51-PA00446.jed](terminus/NP/NP-V51-PA00446.jed) | terminus | [NP-V51.JED](../../Firmware%20%28terminus%29/NP-V51.JED) | NP V51 PA00446 | GAL16V8D logic chip |  |
| [NP-V55-PA00470A.jed](terminus/NP/NP-V55-PA00470A.jed) | terminus | [NP-V55.JED](../../Firmware%20%28terminus%29/NP-V55.JED) | NP V55 PA00470A | GAL16V8D logic chip |  |
| [NP-V62-PA00471.jed](terminus/NP/NP-V62-PA00471.jed) | terminus | [NP-V62.JED](../../Firmware%20%28terminus%29/NP-V62.JED) | NP V62 PA00471 | GAL16V8D logic chip |  |
