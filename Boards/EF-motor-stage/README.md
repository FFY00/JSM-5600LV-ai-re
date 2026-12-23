# Motor stage controller (boards EF and EH)

Two boards made by Deben drive the motor stage: EF (PP02146-2) for X and Y, and EH (PP02147-1) for Z or rotation. One program on EF runs both. The PC talks to it over its own RS-232 cable, not through the other boards.

| Version | Chip | Machine | PC software | Documentation |
|---|---|---|---|---|
| **JV4.01** | EF IC4 | FFY00 (Filipe) | 5.26 | [JV4.01](STAGE-JV4.01/README.md) |

This is the only version known. The dump is in [`Firmware/FFY00/EF`](../../Firmware/FFY00/EF/JV4.01-EF-IC4.bin). The schematics show only the cables of these boards (sheets 76 and 77, PDF pages 79 and 80), not the circuits on them.

**Stage in danger of hitting something? Switch the microscope off, or see [stopping the stage](STAGE-JV4.01/3-troubleshooting.md#stop-the-stage).**
