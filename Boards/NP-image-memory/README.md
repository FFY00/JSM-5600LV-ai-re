# NP board: image memory and live picture

The NP board (FIS B.) digitises the image, stores it and produces the live picture. It has no processor. The [NM board](../NM-image-processor/README.md) controls it.

| Chips | What they hold | Look here when | Documentation |
|---|---|---|---|
| U55, U81 | Where each scan line goes in image memory | The stored image is scrambled | [U55](U55/README.md), [U81](U81/README.md) |
| U63, U64 | Where each scan line goes in the live picture | The live image is scrambled and the stored one is fine | [U63](U63/README.md), [U64](U64/README.md) |
| U66 | The character set | Text or the micron marker is damaged | [U66](U66/README.md) |
| 38 GALs | Memory select, TV timing, ports | Bands in the stored image, or no stable live picture | [GALs](GALs/README.md) |

**The schematic sheets for NP show a later board.** Never look up a part number from this board on them.
