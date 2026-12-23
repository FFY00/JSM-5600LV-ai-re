# NP board: image memory and live picture

## Two different NP boards

| | terminus | FFY00 (Filipe) |
|---|---|---|
| Number | PP02182-3 | **PP02183-1** |
| Processor and FIS program | On the NM board, V1.32 | **On this board: U1, program V3.14 in U20 and U21** |
| SCSI, RS485, LD1, LD2, fuse F1 | On the NM board | On this board. Connectors are still called NM1, NM6, NM7 |
| Logic | 38 GALs | Two XCS40 (U19, U32) and one XC95144XL (U67) |
| Data chips | U55, U63, U64, U66, U81 | U33 to U36 (V1.01), font [U70](U70/README.md) (V1.00, same as terminus' U66) |
| Schematic | None | **Sheets 48–56** |

**The FIS CPU part of Filipe's board and its program: [FIS V3.14](FIS-V3.14/README.md).** Also there: [taking pictures with your own software](FIS-V3.14/7-image-path.md) and [what the logic chips must do](FIS-V3.14/8-image-logic.md).

**The section "The terminus board" below is only about that board.** Part numbers do not carry over. For example, U63 and U64 are memory on Filipe's board. Filipe's U20, U21, U33 to U36 and U70 are dumped, with no known problems. Labels: [photo page](../../sem-ffy00-photos.md#programmed-chips).

## Filipe's board: data chips

| Chips | What they hold | Look here when | Documentation |
|---|---|---|---|
| U33, U34 | Where each scan line goes in image memory | The stored image is scrambled or stays empty | [U33](U33/README.md), [U34](U34/README.md) |
| U35, U36 | Where each scan line goes in the live picture | The live picture is scrambled and the saved one is fine | [U35](U35/README.md), [U36](U36/README.md) |

**No picture, or a bad one:** [image circuits](image-circuits.md) follows the video from the input to the screen, with test points, filter and connectors.

## The terminus board

The NP board (FIS B.) digitises the image, stores it and produces the live picture. It has no processor. The [NM board](../NM-image-processor/README.md) controls it.

| Chips | What they hold | Look here when | Documentation |
|---|---|---|---|
| U55, U81 | Where each scan line goes in image memory | The stored image is scrambled | [U55](U55/README.md), [U81](U81/README.md) |
| U63, U64 | Where each scan line goes in the live picture | The live image is scrambled and the stored one is fine | [U63](U63/README.md), [U64](U64/README.md) |
| U66 | The character set | Text or the micron marker is damaged | [U66](U66/README.md) |
| 38 GALs | Memory select, TV timing, ports | Bands in the stored image, or no stable live picture | [GALs](GALs/README.md) |

**The schematic sheets for NP show Filipe's board, not this one.** Never look up a part number from the terminus board on them.
