# HT firmware (board BJ, chip U21)

The HT I/O board controls the high voltage supply, the filament and the gun bias. The documentation is separate for each firmware version.

> **⚠ This supply makes up to 30 kV, and the boards around it carry several hundred volts, even after HT OFF.** Read [the full warning](HT-V1.18/README.md) before going near it.

**The supply itself:** [circuits](circuits.md) covers the oil tank, the drive board BH and the supplies on BJ, with checks that are possible with the power off.

| Version | Date in the firmware | Machine | PC software | Documentation |
|---|---|---|---|---|
| 1.18 | 1999-10-26 | terminus | unknown | [V1.18](HT-V1.18/README.md) |
| 1.21 | 2001-02-20 | FFY00 (Filipe) | 5.26 | [V1.21](HT-V1.21/README.md), with [the differences from V1.18](HT-V1.21/4-firmware.md#differences-from-v118) |

Versions on other microscopes are in [compatibility.md](../../compatibility.md).

All dumps are in [`Firmware`](../../Firmware). Tools shared by all versions are in [`Tools`](../../Tools/README.md).
