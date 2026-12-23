# Firmware versions per microscope

Which firmware each known microscope has, and which PC software version it goes with. **This is information from Filipe (2026-12-23)**, not something read from the files. A link means there is a dump in this project.

| Microscope | Software version | EOS (CD U17, PS00011) | EVAC (FH U16, PS00009) | HT (BJ U21, PS00010) | LV (FP U9, PS00015) | ACU (AT U44, PS00021) |
|---|---|---|---|---|---|---|
| aToms | 5.50 | V1.34 | V2.07 | V1.21 | V1.07 | not listed |
| FFY00 (Filipe) | 5.26 | [V1.34](Firmware/CD/EOS-CD-U17-V1.34-PS00011.bin) | [V2.07](Firmware/FH/EVAC-FH-U16-V2.07-PS00009.bin) (bad dump) | [V1.21](Firmware/BJ/HT-BJ-U21-V1.21-PS00010.bin) | [V1.07](Firmware/FP/LV-FP-U9-V1.07-PS00015.bin) | not listed |
| 55555 | 1.23.0.4 | V1.19 | V1.14 | V1.13 | not listed | not listed |
| terminus | unknown | [V1.23](Firmware/CD/EOS-CD-U17-V1.23-PS00011.bin) | [V2.01](Firmware/FH/EVAC-FH-U16-V2.01-PS00009.bin) | [V1.18](Firmware/BJ/HT-BJ-U21-V1.18-PS00010.bin) | [V1.04](Firmware/FP/LV-FP-U9-V1.04-PS00015.bin) | [V1.08](Firmware/AT/ACU-AT-U44-V1.08-PS00021.bin) |

- **aToms and FFY00** list the same four versions with different software, so by this list the set works with both 5.26 and 5.50. There is no dump from aToms.
- **55555** is known by version number only. There are no dumps of those versions.
- **terminus:** the software version is unknown, confirmed by Filipe on 2026-12-23. The README in `Firmware (terminus)/` says "Compatible with software version 5.50 and 5.26", but that is outdated.
- **FFY00 also has** an operation panel chip, [OKB V1.02](Firmware/HJ/OKB-HJ-U6-V1.02-PS00014.bin), which is not in the list.
- "Not listed" means the list does not mention that chip. It does not mean the microscope lacks the board.

The dumps, their sources and known problems are in [Firmware/README.md](Firmware/README.md).
