# EVAC firmware (board FH, chip U16)

The EVAC controller runs the pumps, valves and vacuum safety. The documentation is separate for each firmware version.

| Version | Date in the firmware | Machine | PC software | Documentation |
|---|---|---|---|---|
| 2.01 | 1999-05-20 | terminus | unknown | [V2.01](EVAC-V2.01/README.md) |
| 2.07 | 2001-04-10 | FFY00 (Filipe) | 5.26 | [V2.07](EVAC-V2.07/README.md), half documented, waiting for a new read of the chip |

**Can V2.01 replace V2.07 in Filipe's microscope?** With limits, yes, in simulation only. See [the study](EVAC-V2.01-in-FFY00/README.md).

Versions on other microscopes are in [compatibility.md](../../compatibility.md).

**Both V2.07 dumps are incomplete.** In each one, every 1 KB block from 0000 to BFFF is repeated in the next block, so address line A10 was stuck at 0 while the chip was read. Everything at an address with bit 10 set (0400–07FF, 0C00–0FFF and so on) is missing. The chip has to be read again.

The readable half is documented, with the missing parts marked. Until the chip is read again, conclusions about Filipe's machine that come from V2.01 are not confirmed.

All dumps are in [`Firmware`](../../Firmware). Tools shared by all versions are in [`Tools`](../../Tools/README.md).
