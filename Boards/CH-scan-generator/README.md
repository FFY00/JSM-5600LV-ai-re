# CH board: scan generator

The CH board makes the scan waveforms. It has no program, only [three logic chips](GALs/README.md).

**Filipe's board is PP02134-3A and has newer logic chips** than the terminus dumps: PA00422B, PA00497B and PA00498C. They are the ones drawn on the schematic, and nobody has dumped them. Do not replace them with the terminus files.

**DIP switch S1 must be all OFF.** Any switch ON stops the vertical scan and leaves the beam on one line. See [vertical position](GALs/README.md#vertical-position-u34-u35).
