# ES board: 1 GAL (external scan interface)

The ES board (ESITF option, PP02321-0) lets external equipment such as an EDS system take over the scan. Its GAL holds three inverters and nothing else.

Pin names are read from sheet 75. *[S]* Marks are explained in the [index](../../GALs.md#how-far-to-trust-each-statement).

U11, PA00494. Full equations: [equations.txt](equations.txt).

| Input | From | Output | To |
|---|---|---|---|
| Pin 1 | EXT SCAN ENA, connector ES1 | Pin 17 | ES_SL0 |
| Pin 2 | EXT SCAN ENA, connector ES2 | Pin 16 | ES_SL1 |
| Pin 5 | EXT SCAN ENA, connector ES3 | Pin 15 | ES_SL2 |

The outputs go through U12 and connector ES4 to AT17. The ACU reads them at group CD2, address 80 ([AT board](../../AT-accessories/GALs/README.md)). That is how the microscope knows that an external device wants the scan.

The chip has no priority logic: if two devices ask at once, both bits change. Any choice is made by the ACU program. *[D]* The remaining pins are unused.

## If it fails *[I]*

- **Stuck in one state:** the microscope thinks an external device has, or never has, control. Either the image stays under external scan or the EDS system cannot take over.
- **Test:** compare each input pin with its output. They must always be opposite. A 74HC04 can stand in for a quick test, but its pins differ, so it needs wires.

## Open question

| Question | What settles it |
|---|---|
| Is this option used on Filipe's machine? | Look for cables on ES1 to ES3 |
