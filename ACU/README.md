# ACU: optional equipment interface (board AT, chip U44)

One folder per firmware version. Start with the version on your chip label.

| Version | Date in firmware | Dumped from | Documentation |
|---|---|---|---|
| 1.08 | 1998-10-23 | terminus | [V1.08](V1.08/README.md) |

This is the only ACU dump. The board is optional, and the other three machines below have no ACU chip listed.

## Firmware sets and PC software

Supplied by Filipe on 2026-12-23. All chips carry the part number shown in the heading.

| Set | PC software | EOS<br/>CD-U17, PS00011 | EVAC<br/>FH-U16, PS00009 | HT<br/>BJ-U21, PS00010 | LV<br/>FP-U9, PS00015 | ACU<br/>AT-U44, PS00021 |
|---|---|---|---|---|---|---|
| aToms | 5.50 | 1.34 | 2.07 | 1.21 | 1.07 | not listed |
| FFY00 | 5.26 | 1.34 | 2.07 | 1.21 | 1.07 | not listed |
| 55555 | 1.23.0.4 | 1.19 | 1.14 | 1.13 | not listed | not listed |
| **terminus** | unknown | 1.23 | 2.01 | 1.18 | 1.04 | **1.08** |

The analysis of ACU V1.08 uses the terminus versions of EVAC and EOS for the other end of the bus. How it behaves with the newer versions has not been checked.
