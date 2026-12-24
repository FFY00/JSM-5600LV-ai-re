# Firmware versions per microscope

Which firmware each known microscope has, and which PC software version it goes with. **The first four rows are information from Filipe (2026-12-23)**, not something read from the files. The last row was read from labels in a video. A link means there is a dump in this project.

| Microscope | Software version | EOS (CD U17, PS00011) | EVAC (FH U16, PS00009) | HT (BJ U21, PS00010) | LV (FP U9, PS00015) | ACU (AT U44, PS00021) |
|---|---|---|---|---|---|---|
| aToms | 5.50 | V1.34 | V2.07 | V1.21 | V1.07 | not listed |
| FFY00 (Filipe) | 5.26 | [V1.34](Firmware/FFY00/CD/EOS-CD-U17-V1.34-PS00011.bin) | [V2.07](Firmware/FFY00/FH/EVAC-FH-U16-V2.07-PS00009.bin) (bad dump) | [V1.21](Firmware/FFY00/BJ/HT-BJ-U21-V1.21-PS00010.bin) | [V1.07](Firmware/FFY00/FP/LV-FP-U9-V1.07-PS00015.bin) | not listed |
| 55555 | 1.23.0.4 | V1.19 | V1.14 | V1.13 | not listed | not listed |
| terminus | unknown | [V1.23](Firmware/terminus/CD/EOS-CD-U17-V1.23-PS00011.bin) | [V2.01](Firmware/terminus/FH/EVAC-FH-U16-V2.01-PS00009.bin) | [V1.18](Firmware/terminus/BJ/HT-BJ-U21-V1.18-PS00010.bin) | [V1.04](Firmware/terminus/FP/LV-FP-U9-V1.04-PS00015.bin) | [V1.08](Firmware/terminus/AT/ACU-AT-U44-V1.08-PS00021.bin) |
| [Video of 2 December 2026](Research/owners-and-repairs.md#a-jsm-5600lv-that-never-pumped-down) | unknown | V1.2x, last digit unclear, probably 0 | not seen | V1.13 | V1.03 | label not readable |

The two programs on V50 processors, from the chip labels in the photos. The FIS V3.14 dump confirms its label with the text `Ver3.14 01/11/28`:

| Microscope | FIS (TR0101-001) | V50-AUTO (CD U22 and U23) | Image boards |
|---|---|---|---|
| FFY00 (Filipe) | **V3.14**, on NP [U20](Firmware/FFY00/NP/V50-FIS-NP-U20-V3.14-TR0101-001.bin) and [U21](Firmware/FFY00/NP/V50-FIS-NP-U21-V3.14-TR0101-001.bin), 2001-11-28 | **V2.05** (TR0105-002), on CD [U22](Firmware/FFY00/CD/V50-AUTO-CD-U22-V2.05-TR0105-002.bin) and [U23](Firmware/FFY00/CD/V50-AUTO-CD-U23-V2.05-TR0105-002.bin), 2002-08-05. An old text inside says 2.03 | NP PP02183-1 only, **no NM board** |
| terminus | V1.32, on NM U28 and U31 | V1.24 (TR0101-002) | NM PP02181-4 and NP PP02182-3 |
| Video of 2 December 2026 | V1.28, on NM | V1.17 | NM PP02181-4 and NP PP02182-3 |
| aToms, 55555 | not listed | not listed | unknown |

**The two sets of image boards are different hardware. Do not swap their program chips.** *[inferred]*

- **FFY00 ran [software 4.04](Software/4.04/README.md) in 2002.** Its firmware at that time is unknown. All its program chips listed here have dates after the machine was built (about January 2001), and AUTO V2.05 is even newer than the backups, so [chips were changed later](sem-ffy00-adjustment-2002.md#firmware-in-2002). In an emulator 4.04 works with FIS V3.14 and not with V1.32.
- **aToms and FFY00** list the same four versions with different software, so by this list the set works with both 5.26 and 5.50. There is no dump from aToms.
- **55555** is known by version number only. There are no dumps of those versions.
- **The machine in the video** is another JSM-5600LV, with all readable programs older than those of terminus. **Only labels were read, there are no dumps.** Its HT version is the same as that of 55555.
- **A JSM-5600 with FIS V1.21** is known from [a recording](Communication/pc-to-hardware/6-real-recording.md). It ran 5.26, which could not control it. Its other versions are unknown.
- **terminus:** the software version is unknown, confirmed by Filipe on 2026-12-23. The README in `Firmware (terminus)/` says "Compatible with software version 5.50 and 5.26", but that is outdated. In an emulator, neither 5.26 nor 4.04 works with its FIS V1.32.
- **EVAC V2.01 in FFY00:** compatible with limits. In simulation it works with all of FFY00's other board programs, but it lacks the vent option and has never been tried in the machine. See [the study](Boards/FH-vacuum/EVAC-V2.01-in-FFY00/README.md).
- **FFY00 also has** an operation panel chip, [OKB V1.02](Firmware/FFY00/HJ/OKB-HJ-U6-V1.02-PS00014.bin), which is not in the list.
- **FFY00 also has** a motor stage controller, [JV4.01](Firmware/FFY00/EF/JV4.01-EF-IC4.bin), made by Deben. It [works with software 5.26](Boards/EF-motor-stage/STAGE-JV4.01/4-firmware.md#what-msexe-526-uses), with two dangers. Whether other machines have one is unknown.
- "Not listed" means the list does not mention that chip. It does not mean the microscope lacks the board.

## Board versions

The boards changed too, and the printed board number does not always show it. Read from photos and compared with [the changes on the drawings](Documents/drawing-revisions.md).

| Board | terminus | FFY00 (Filipe) |
|---|---|---|
| CH scan generator | Before revision E. Logic chips PA00422A, PA00497A, PA00498A | Revision I or J. PA00422B, PA00497B, PA00498C |
| NP and NM image boards | PP02182-3 and PP02181-4 | PP02183-1 only |
| AT, accessories | Revision E | None seen |
| BJ high voltage control | Revision C | Probably C |
| CE, CF, DH | No close photos | Revisions E, D and D |

**Do not swap CH boards between the two machines, or only their logic chips.** The timing parts and the chips were changed together with the new NP board. *[inferred]*

The dumps, their sources and known problems are in [Firmware/README.md](Firmware/README.md).
