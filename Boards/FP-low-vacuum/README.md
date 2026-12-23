# LV firmware (board FP, chip U9)

The low vacuum board regulates the chamber pressure in LV mode with needle valve VV6. The documentation is separate for each firmware version.

| Version | Date in the firmware | Machine | PC software | Documentation |
|---|---|---|---|---|
| 1.04 | 1999-08-18 | terminus | unknown | [V1.04](LV-V1.04/README.md) |
| 1.07 | 2001-02-09 | FFY00 (Filipe), aToms | 5.26, 5.50 | [V1.07](LV-V1.07/README.md), with [the differences](LV-V1.07/README.md#what-changed-since-v104) |

**The pumps, valves and power box around the board:** [unit wiring](unit-wiring.md).

**For both versions:** [code-reference.md](code-reference.md) explains every routine, variable, timer and bus state. [test-results.txt](test-results.txt) shows what both do with faults and odd input orders, made with [tools](tools/).

Versions on other microscopes are in [compatibility.md](../../compatibility.md). The V1.07 dump is from FFY00. There is none from aToms.

All dumps are in [`Firmware`](../../Firmware). Tools shared by all versions are in [`Tools`](../../Tools/README.md).
