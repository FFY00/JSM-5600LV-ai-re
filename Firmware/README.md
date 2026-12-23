# JSM-5600 firmware, named by chip label

These are copies of the 76 chip dumps in the project's original `Firmware/` folder, renamed from the labels in the board photos. The contents are unchanged. There is one folder per circuit board.

## File names

- Program and data chips: `FUNCTION-BOARD-POSITION-VERSION-PART.bin`, for example `EVAC-FH-U16-V2.01-PS00009.bin`
- Logic chips (GALs): `BOARD-POSITION-PART.jed`, for example `CD-U19-PA00424A.jed`. Their labels have no version. The ones on board AT start with `ACU` because their labels do.

The board and position (`FH`, `U16`) match the original file name (`FH-U16.BIN`) and the text printed on the board. `index.csv` has the same mapping as the tables below, plus the SHA-256 checksum of each file. In it, `new_file` is relative to this folder, and `original_file` and `photo` are relative to the project folder.

The `.HEX` files in the original `Firmware/` folder are not copied, because each one holds exactly the same data as the `.BIN` with the same name.

## Boards

| Board | Name | Circuit board number | Schematic sheets | Where it is |
|---|---|---|---|---|
| [AT](#board-at) | ATT CPU B. (ACU option) | not visible in the photo (MP-66230 sticker below the board) | 62–65 (PDF page 65) | [operation_overview_1](../../Documentation/Board%20Mapping/operation_overview_1_annotated.jpg) |
| [BJ](#board-bj) | HT I/O B. | PP02122-4 | 15–17 (PDF page 18) | [column_overview_1](../../Documentation/Board%20Mapping/column_overview_1_annotated.jpg) |
| [CD](#board-cd) | EOS I/O B. | PP02161-2 | 19–23 (PDF page 22) | [operation_overview_1](../../Documentation/Board%20Mapping/operation_overview_1_annotated.jpg) |
| [CH](#board-ch) | SCAN GEN. B. | PP02134-3 | 35–38 (PDF page 38) | [operation_overview_1](../../Documentation/Board%20Mapping/operation_overview_1_annotated.jpg) |
| [ES](#board-es) | ESITF CTRL B. (ESITF option) | PP02321-0 | 75 (PDF page 78) | [operation_overview_3](../../Documentation/Board%20Mapping/operation_overview_3_annotated.jpg) |
| [FH](#board-fh) | EVAC. CTRL B. | PP02151-6 | 44–46 (PDF page 47) | [column_overview_1](../../Documentation/Board%20Mapping/column_overview_1_annotated.jpg) |
| [FP](#board-fp) | LV CTRL B. | PP02213-3 | 59–60 (PDF page 62) | [column_overview_1](../../Documentation/Board%20Mapping/column_overview_1_annotated.jpg) |
| [NM](#board-nm) | FIS CPU (from its chip labels) | PP02181-4 | not listed in the contents | [operation_overview_1](../../Documentation/Board%20Mapping/operation_overview_1_annotated.jpg) |
| [NP](#board-np) | FIS B. | PP02182-3 | 49–56 (PDF page 52) | [operation_overview_1](../../Documentation/Board%20Mapping/operation_overview_1_annotated.jpg) |

Names and sheets come from the contents pages of the 1998 schematics PDF in `Documentation/`. That PDF lists NP as drawing 02183, while the board in the photo is PP02182-3, so its schematic may be for a different revision.

## Things to know

- **EVAC version:** the label on FH U16 reads VER 2.01 in both the close-up and the overview photo.
- **Split programs:** CD U22/U23 and NM U28/U31 each hold one program split across two chips. Interleave them byte by byte, with U22 or U28 first, before disassembling for the NEC V50 (x86-compatible). Joined this way, NM contains the text `Ver1.32`, which matches its label, and CD contains `JSM-5600`, `AUTO FUNCTION CPU BOARD` and `16 JUN 1999`.
- **H8/338 dumps are larger than the chip:** AT U44, BJ U21, CD U17, FH U16 and FP U9 are 128 KB files, but the H8/338 is believed to have only 48 KB of ROM (check the datasheet). What follows offset 0xC000 is mostly repeated filler, so it is probably not firmware. It has been left in place.
- **Where the versions come from:** the labels in the photos, which Filipe confirmed match the dumps (2026-12-23). Only the NM program also has its version number in readable text.

## Board AT

ATT CPU B. (ACU option). Labels are visible in [AT.jpg](../../Documentation/Board%20Close-ups/AT.jpg).

| File | Original | Label text | Chip | Note |
|---|---|---|---|---|
| [ACU-AT-U44-V1.08-PS00021.bin](AT/ACU-AT-U44-V1.08-PS00021.bin) | [AT-U44.BIN](../../Firmware/AT-U44.BIN) | PS00021 5600 / ACU AT U44 / VER 1.08 | H8/338 microcontroller (HD6473388CP10) |  |
| [ACU-AT-U22-PA00490.jed](AT/ACU-AT-U22-PA00490.jed) | [AT-U22.JED](../../Firmware/AT-U22.JED) | ACU U22 PA00490 | GAL16V8D logic chip |  |
| [ACU-AT-U23-PA00491.jed](AT/ACU-AT-U23-PA00491.jed) | [AT-U23.JED](../../Firmware/AT-U23.JED) | ACU U23 PA00491 | GAL16V8D logic chip |  |
| [ACU-AT-U36-PA00492.jed](AT/ACU-AT-U36-PA00492.jed) | [AT-U36.JED](../../Firmware/AT-U36.JED) | ACU U36 PA00492 | GAL16V8D logic chip |  |
| [ACU-AT-U37-PA00493.jed](AT/ACU-AT-U37-PA00493.jed) | [AT-U37.JED](../../Firmware/AT-U37.JED) | ACU U37 PA00493 | GAL16V8D logic chip |  |

## Board BJ

HT I/O B. Labels are visible in [BJ.jpg](../../Documentation/Board%20Close-ups/BJ.jpg).

| File | Original | Label text | Chip | Note |
|---|---|---|---|---|
| [HT-BJ-U21-V1.18-PS00010.bin](BJ/HT-BJ-U21-V1.18-PS00010.bin) | [BJ-U21.BIN](../../Firmware/BJ-U21.BIN) | PS00010 5600 / HT BJ U21 / VER 1.18 | H8/338 microcontroller (HD6473388CP10) |  |

## Board CD

EOS I/O B. Labels are visible in [CD.jpg](../../Documentation/Board%20Close-ups/CD.jpg).

| File | Original | Label text | Chip | Note |
|---|---|---|---|---|
| [EOS-CD-U17-V1.23-PS00011.bin](CD/EOS-CD-U17-V1.23-PS00011.bin) | [CD-U17.BIN](../../Firmware/CD-U17.BIN) | PS00011 5600 / EOS CD U17 / VER 1.23 | H8/338 microcontroller (HD6473388CP10) |  |
| [V50-AUTO-CD-U22-V1.24-TR0101-002.bin](CD/V50-AUTO-CD-U22-V1.24-TR0101-002.bin) | [CD-U22.BIN](../../Firmware/CD-U22.BIN) | TR0101-002 5600 / V50-AUTO CD U22 / VER 1.24 | EPROM, 64 KB | Even bytes of the V50 program; pairs with U23. |
| [V50-AUTO-CD-U23-V1.24-TR0101-002.bin](CD/V50-AUTO-CD-U23-V1.24-TR0101-002.bin) | [CD-U23.BIN](../../Firmware/CD-U23.BIN) | TR0101-002 5600 / V50-AUTO CD U23 / VER 1.24 | EPROM, 64 KB | Odd bytes of the V50 program; pairs with U22. |
| [8-SCAN-CD-U65-V1.00-TR0101-004.bin](CD/8-SCAN-CD-U65-V1.00-TR0101-004.bin) | [CD-U65.BIN](../../Firmware/CD-U65.BIN) | TR0101-004 5600 / 8-SCAN CD U65 / VER 1.00 | EPROM, 32 KB |  |
| [8-SCAN-CD-U75-V1.00-TR0101-004.bin](CD/8-SCAN-CD-U75-V1.00-TR0101-004.bin) | [CD-U75.BIN](../../Firmware/CD-U75.BIN) | TR0101-004 5600 / 8-SCAN CD U75 / VER 1.00 | EPROM, 32 KB |  |
| [CD-U7-PA00423.jed](CD/CD-U7-PA00423.jed) | [CD-U7.JED](../../Firmware/CD-U7.JED) | [torn]7 PA00423 | GAL16V8D logic chip | Label is torn: only "7 PA00423" is readable. Position confirmed by the U7 printed on the board. |
| [CD-U19-PA00424A.jed](CD/CD-U19-PA00424A.jed) | [CD-U19.JED](../../Firmware/CD-U19.JED) | CD U19 PA00424A | GAL16V8D logic chip |  |
| [CD-U31-PA00425.jed](CD/CD-U31-PA00425.jed) | [CD-U31.JED](../../Firmware/CD-U31.JED) | CD U31 PA00425 | GAL16V8D logic chip |  |
| [CD-U34-PA00426.jed](CD/CD-U34-PA00426.jed) | [CD-U34.JED](../../Firmware/CD-U34.JED) | CD U34 PA00426 | GAL16V8D logic chip |  |
| [CD-U38-PA00427A.jed](CD/CD-U38-PA00427A.jed) | [CD-U38.JED](../../Firmware/CD-U38.JED) | CD U38 PA00427A | GAL16V8D logic chip |  |
| [CD-U49-PA00428A.jed](CD/CD-U49-PA00428A.jed) | [CD-U49.JED](../../Firmware/CD-U49.JED) | CD U49 PA00428A | GAL16V8D logic chip |  |
| [CD-U53-PA00429.jed](CD/CD-U53-PA00429.jed) | [CD-U53.JED](../../Firmware/CD-U53.JED) | CD U53 PA00429 | GAL16V8D logic chip |  |

## Board CH

SCAN GEN. B. Labels are visible in [CH.jpg](../../Documentation/Board%20Close-ups/CH.jpg).

| File | Original | Label text | Chip | Note |
|---|---|---|---|---|
| [CH-U29-PA00422A.jed](CH/CH-U29-PA00422A.jed) | [CH-U29.JED](../../Firmware/CH-U29.JED) | CH U29 PA00422A | GAL16V8D logic chip |  |
| [CH-U34-PA00497A.jed](CH/CH-U34-PA00497A.jed) | [CH-U34.JED](../../Firmware/CH-U34.JED) | CH U34 PA00497A | GAL16V8D logic chip |  |
| [CH-U35-PA00498A.jed](CH/CH-U35-PA00498A.jed) | [CH-U35.JED](../../Firmware/CH-U35.JED) | CH U35 PA00498A | GAL16V8D logic chip |  |

## Board ES

ESITF CTRL B. (ESITF option). Labels are visible in [ES.jpg](../../Documentation/Board%20Close-ups/ES.jpg).

| File | Original | Label text | Chip | Note |
|---|---|---|---|---|
| [ES-U11-PA00494.jed](ES/ES-U11-PA00494.jed) | [ES-U11.JED](../../Firmware/ES-U11.JED) | ES U11 PA00494 | GAL16V8D logic chip |  |

## Board FH

EVAC. CTRL B. Labels are visible in [FH.jpg](../../Documentation/Board%20Close-ups/FH.jpg).

| File | Original | Label text | Chip | Note |
|---|---|---|---|---|
| [EVAC-FH-U16-V2.01-PS00009.bin](FH/EVAC-FH-U16-V2.01-PS00009.bin) | [FH-U16.BIN](../../Firmware/FH-U16.BIN) | PS00009 5600 / EVAC FH U16 / VER 2.01 | H8/338 microcontroller (HD6473388CP10) |  |

## Board FP

LV CTRL B. Labels are visible in [FP.jpg](../../Documentation/Board%20Close-ups/FP.jpg).

| File | Original | Label text | Chip | Note |
|---|---|---|---|---|
| [LV-FP-U9-V1.04-PS00015.bin](FP/LV-FP-U9-V1.04-PS00015.bin) | [FP-U9.BIN](../../Firmware/FP-U9.BIN) | PS00015 5600 / LV FP U9 / VER 1.04 | H8/338 microcontroller (HD6473388CP10) |  |

## Board NM

FIS CPU (from its chip labels). Labels are visible in [NM.jpg](../../Documentation/Board%20Close-ups/NM.jpg).

| File | Original | Label text | Chip | Note |
|---|---|---|---|---|
| [FIS-CPU-NM-U28-V1.32-TR0101-001.bin](NM/FIS-CPU-NM-U28-V1.32-TR0101-001.bin) | [NM-U28.BIN](../../Firmware/NM-U28.BIN) | TR0101-001 5600 / FIS CPU NM U28 / VER 1.32 | EPROM, 64 KB | Even bytes of the V50 program; pairs with U31. |
| [FIS-CPU-NM-U31-V1.32-TR0101-001.bin](NM/FIS-CPU-NM-U31-V1.32-TR0101-001.bin) | [NM-U31.BIN](../../Firmware/NM-U31.BIN) | TR0101-001 5600 / FIS CPU NM U31 / VER 1.32 | EPROM, 64 KB | Odd bytes of the V50 program; pairs with U28. |
| [NM-U10-PA00430.jed](NM/NM-U10-PA00430.jed) | [NM-U10.JED](../../Firmware/NM-U10.JED) | NM U10 PA00430 | GAL16V8D logic chip |  |
| [NM-U14-PA00431.jed](NM/NM-U14-PA00431.jed) | [NM-U14.JED](../../Firmware/NM-U14.JED) | NM U14 PA00431 | GAL16V8D logic chip |  |
| [NM-U17-PA00432.jed](NM/NM-U17-PA00432.jed) | [NM-U17.JED](../../Firmware/NM-U17.JED) | NM U17 PA00432 | GAL16V8D logic chip |  |
| [NM-U18-PA00433.jed](NM/NM-U18-PA00433.jed) | [NM-U18.JED](../../Firmware/NM-U18.JED) | NM U18 PA00433 | GAL16V8D logic chip |  |
| [NM-U22-PA00434A.jed](NM/NM-U22-PA00434A.jed) | [NM-U22.JED](../../Firmware/NM-U22.JED) | NM U22 PA00434A | GAL16V8D logic chip |  |
| [NM-U25-PA00435.jed](NM/NM-U25-PA00435.jed) | [NM-U25.JED](../../Firmware/NM-U25.JED) | NM U25 PA00435 | GAL16V8D logic chip |  |
| [NM-U26-PA00436.jed](NM/NM-U26-PA00436.jed) | [NM-U26.JED](../../Firmware/NM-U26.JED) | NM U26 PA00436 | GAL16V8D logic chip |  |

## Board NP

FIS B. Labels are visible in [NP.jpg](../../Documentation/Board%20Close-ups/NP.jpg).

| File | Original | Label text | Chip | Note |
|---|---|---|---|---|
| [FIS-B-NP-U55-V1.00-PS00023.bin](NP/FIS-B-NP-U55-V1.00-PS00023.bin) | [NP-U55.BIN](../../Firmware/NP-U55.BIN) | PS00023 5600 / FIS B NP U55 / VER 1.00 | EPROM, 32 KB |  |
| [FIS-B-NP-U63-V1.00-PS00024.bin](NP/FIS-B-NP-U63-V1.00-PS00024.bin) | [NP-U63.BIN](../../Firmware/NP-U63.BIN) | PS00024 5600 / FIS B NP U63 / VER 1.00 | EPROM, 32 KB |  |
| [FIS-B-NP-U64-V1.00-PS00024.bin](NP/FIS-B-NP-U64-V1.00-PS00024.bin) | [NP-U64.BIN](../../Firmware/NP-U64.BIN) | PS00024 5600 / FIS B NP U64 / VER 1.00 | EPROM, 32 KB |  |
| [FIS-FONT-NP-U66-V1.00-TR0101-003.bin](NP/FIS-FONT-NP-U66-V1.00-TR0101-003.bin) | [NP-U66.BIN](../../Firmware/NP-U66.BIN) | TR0101-003 5600 / FIS FONT NP U66 / VER 1.00 | EPROM, 32 KB |  |
| [FIS-B-NP-U81-V1.00-PS00023.bin](NP/FIS-B-NP-U81-V1.00-PS00023.bin) | [NP-U81.BIN](../../Firmware/NP-U81.BIN) | PS00023 5600 / FIS B NP U81 / VER 1.00 | EPROM, 32 KB |  |
| [NP-U1-PA00438.jed](NP/NP-U1-PA00438.jed) | [NP-U1.JED](../../Firmware/NP-U1.JED) | NP U1 PA00438 | GAL16V8D logic chip |  |
| [NP-U2-PA00441.jed](NP/NP-U2-PA00441.jed) | [NP-U2.JED](../../Firmware/NP-U2.JED) | NP U2 PA00441 | GAL16V8D logic chip |  |
| [NP-U22-PA00457.jed](NP/NP-U22-PA00457.jed) | [NP-U22.JED](../../Firmware/NP-U22.JED) | NP U22 PA00457 | GAL16V8D logic chip |  |
| [NP-U29-PA00442.jed](NP/NP-U29-PA00442.jed) | [NP-U29.JED](../../Firmware/NP-U29.JED) | NP U29 PA00442 | GAL16V8D logic chip |  |
| [NP-U31-PA00447.jed](NP/NP-U31-PA00447.jed) | [NP-U31.JED](../../Firmware/NP-U31.JED) | NP U31 PA00447 | GAL16V8D logic chip |  |
| [NP-U32-PA00458.jed](NP/NP-U32-PA00458.jed) | [NP-U32.JED](../../Firmware/NP-U32.JED) | NP U32 PA00458 | GAL16V8D logic chip |  |
| [NP-U74-PA00448.jed](NP/NP-U74-PA00448.jed) | [NP-U74.JED](../../Firmware/NP-U74.JED) | NP U74 PA00448 | GAL16V8D logic chip |  |
| [NP-U75-PA00449.jed](NP/NP-U75-PA00449.jed) | [NP-U75.JED](../../Firmware/NP-U75.JED) | NP U75 PA00449 | GAL16V8D logic chip |  |
| [NP-U83-PA00472.jed](NP/NP-U83-PA00472.jed) | [NP-U83.JED](../../Firmware/NP-U83.JED) | NP U83 PA00472 | GAL16V8D logic chip |  |
| [NP-U84-PA00437.jed](NP/NP-U84-PA00437.jed) | [NP-U84.JED](../../Firmware/NP-U84.JED) | NP U84 PA00437 | GAL16V8D logic chip |  |
| [NP-U96-PA00450.jed](NP/NP-U96-PA00450.jed) | [NP-U96.JED](../../Firmware/NP-U96.JED) | NP U96 PA00450 | GAL16V8D logic chip |  |
| [NP-U99-PA00451.jed](NP/NP-U99-PA00451.jed) | [NP-U99.JED](../../Firmware/NP-U99.JED) | NP U99 PA00451 | GAL16V8D logic chip |  |
| [NP-V1-PA00459.jed](NP/NP-V1-PA00459.jed) | [NP-V1.JED](../../Firmware/NP-V1.JED) | NP V1 PA00459 | GAL16V8D logic chip |  |
| [NP-V2-PA00460.jed](NP/NP-V2-PA00460.jed) | [NP-V2.JED](../../Firmware/NP-V2.JED) | NP V2 PA00460 | GAL16V8D logic chip |  |
| [NP-V4-PA00473.jed](NP/NP-V4-PA00473.jed) | [NP-V4.JED](../../Firmware/NP-V4.JED) | NP V4 PA00473 | GAL16V8D logic chip |  |
| [NP-V13-PA00452.jed](NP/NP-V13-PA00452.jed) | [NP-V13.JED](../../Firmware/NP-V13.JED) | NP V13 PA00452 | GAL16V8D logic chip |  |
| [NP-V14-PA00461.jed](NP/NP-V14-PA00461.jed) | [NP-V14.JED](../../Firmware/NP-V14.JED) | NP V14 PA00461 | GAL16V8D logic chip |  |
| [NP-V15-PA00462.jed](NP/NP-V15-PA00462.jed) | [NP-V15.JED](../../Firmware/NP-V15.JED) | NP V15 PA00462 | GAL16V8D logic chip |  |
| [NP-V21-PA00453.jed](NP/NP-V21-PA00453.jed) | [NP-V21.JED](../../Firmware/NP-V21.JED) | NP V21 PA00453 | GAL16V8D logic chip |  |
| [NP-V23-PA00463.jed](NP/NP-V23-PA00463.jed) | [NP-V23.JED](../../Firmware/NP-V23.JED) | NP V23 PA00463 | GAL16V8D logic chip |  |
| [NP-V24-PA00464.jed](NP/NP-V24-PA00464.jed) | [NP-V24.JED](../../Firmware/NP-V24.JED) | NP V24 PA00464 | GAL16V8D logic chip |  |
| [NP-V25-PA00439.jed](NP/NP-V25-PA00439.jed) | [NP-V25.JED](../../Firmware/NP-V25.JED) | NP V25 PA00439 | GAL16V8D logic chip |  |
| [NP-V26-PA00443.jed](NP/NP-V26-PA00443.jed) | [NP-V26.JED](../../Firmware/NP-V26.JED) | NP V26 PA00443 | GAL16V8D logic chip |  |
| [NP-V27-PA00454.jed](NP/NP-V27-PA00454.jed) | [NP-V27.JED](../../Firmware/NP-V27.JED) | NP V27 PA00454 | GAL16V8D logic chip |  |
| [NP-V29-PA00465.jed](NP/NP-V29-PA00465.jed) | [NP-V29.JED](../../Firmware/NP-V29.JED) | NP V29 PA00465 | GAL16V8D logic chip |  |
| [NP-V30-PA00466.jed](NP/NP-V30-PA00466.jed) | [NP-V30.JED](../../Firmware/NP-V30.JED) | NP V30 PA00466 | GAL16V8D logic chip |  |
| [NP-V32-PA00474.jed](NP/NP-V32-PA00474.jed) | [NP-V32.JED](../../Firmware/NP-V32.JED) | NP V32 PA00474 | GAL16V8D logic chip |  |
| [NP-V35-PA00444A.jed](NP/NP-V35-PA00444A.jed) | [NP-V35.JED](../../Firmware/NP-V35.JED) | NP V35 PA00444A | GAL16V8D logic chip |  |
| [NP-V37-PA00455.jed](NP/NP-V37-PA00455.jed) | [NP-V37.JED](../../Firmware/NP-V37.JED) | NP V37 PA00455 | GAL16V8D logic chip |  |
| [NP-V39-PA00467.jed](NP/NP-V39-PA00467.jed) | [NP-V39.JED](../../Firmware/NP-V39.JED) | NP V39 PA00467 | GAL16V8D logic chip |  |
| [NP-V40-PA00468A.jed](NP/NP-V40-PA00468A.jed) | [NP-V40.JED](../../Firmware/NP-V40.JED) | NP V40 PA00468A | GAL16V8D logic chip |  |
| [NP-V42-PA00440.jed](NP/NP-V42-PA00440.jed) | [NP-V42.JED](../../Firmware/NP-V42.JED) | NP V42 PA00440 | GAL16V8D logic chip |  |
| [NP-V44-PA00445.jed](NP/NP-V44-PA00445.jed) | [NP-V44.JED](../../Firmware/NP-V44.JED) | NP V44 PA00445 | GAL16V8D logic chip |  |
| [NP-V46-PA00456.jed](NP/NP-V46-PA00456.jed) | [NP-V46.JED](../../Firmware/NP-V46.JED) | NP V46 PA00456 | GAL16V8D logic chip |  |
| [NP-V49-PA00469.jed](NP/NP-V49-PA00469.jed) | [NP-V49.JED](../../Firmware/NP-V49.JED) | NP V49 PA00469 | GAL16V8D logic chip |  |
| [NP-V51-PA00446.jed](NP/NP-V51-PA00446.jed) | [NP-V51.JED](../../Firmware/NP-V51.JED) | NP V51 PA00446 | GAL16V8D logic chip |  |
| [NP-V55-PA00470A.jed](NP/NP-V55-PA00470A.jed) | [NP-V55.JED](../../Firmware/NP-V55.JED) | NP V55 PA00470A | GAL16V8D logic chip |  |
| [NP-V62-PA00471.jed](NP/NP-V62-PA00471.jed) | [NP-V62.JED](../../Firmware/NP-V62.JED) | NP V62 PA00471 | GAL16V8D logic chip |  |
