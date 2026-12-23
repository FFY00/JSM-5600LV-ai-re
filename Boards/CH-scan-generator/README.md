# CH board: scan generator

The CH board makes the scan waveforms. It has no program, only [three logic chips](GALs/README.md).

**Scan missing or distorted:** [circuits](circuits.md) has the signal path, test points, trimmers and connectors.

**Filipe's board (PP02134-3A) and terminus' board (PP02134-3) have different versions of these chips.** Both sets are dumped.

| Socket | Filipe | terminus | terminus' chip as a spare for Filipe |
|---|---|---|---|
| U29 | PA00422B | PA00422A | No |
| U34 | PA00497B | PA00497A | Yes |
| U35 | PA00498C | PA00498A | Only as a stopgap |

A new GAL16V8D programmed with Filipe's own dump is better in every case. [Why, and what changed](GALs/README.md#can-the-other-version-serve-as-a-spare).

**DIP switch S1 must be all OFF.** Any switch ON stops the vertical scan and leaves the beam on one line. See [vertical position](GALs/README.md#vertical-position-u34-u35).
