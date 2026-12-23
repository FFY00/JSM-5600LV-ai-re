# FIS CPU firmware (board NM, chips U28 and U31)

The FIS CPU connects the PC to the microscope. It answers the PC over SCSI, is the master of the RS485 bus between the boards, and controls the image memory on board NP. The documentation is separate for each firmware version.

| Version | Date in the firmware | Machine | PC software | Documentation |
|---|---|---|---|---|
| 1.32 | 1999-07-19 | terminus | unknown, [probably older than 5.26](FIS-V1.32/3-troubleshooting.md#pc-software-that-does-not-match) | [V1.32](FIS-V1.32/README.md) |

No other version has been dumped. **The version in Filipe's machine (FFY00) is not known.**

The two chips hold one program: U28 has the even bytes, U31 the odd bytes. Both dumps are in [`Firmware`](../../Firmware). Tools shared by all versions are in [`Tools`](../../Tools/README.md). Versions on other microscopes are in [compatibility.md](../../compatibility.md).

The board also has [7 logic chips](GALs/README.md), and it controls the image system on the [NP board](../NP-image-memory/README.md).
