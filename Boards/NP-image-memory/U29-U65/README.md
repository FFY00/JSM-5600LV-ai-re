# U29 and U65: read and check the two start-up memories

For Filipe's NP board, PP02183-1. Both chips are XC17S40 memories. At every power-on U29 loads the logic chip U19, and U65 loads U32. **There is no copy yet. Without one, a dead U29 or U65 means a new NP board.**

> **Status:** `check_copy.py` was tested on a real file for a sister chip. `xc17_reader` was compiled and run against a simulated chip, **not yet on a real one**.

## Two ways to get a copy

| | A: read the chip with an Arduino | B: record it at power-on |
|---|---|---|
| Needs | A 5 V Arduino (Uno, Nano, Mega), 8 wires, one 100 nF capacitor | A logic analyser with 5 V inputs |
| Chip | Must come out of its socket | Stays in place |
| Risk | Bent pins, chip put back the wrong way round | A slipped probe on a live board |
| Time | About 20 seconds per read | One power-on |

**B leaves the chip alone, so try it first if you have an analyser.** Pins and settings: [Copying U29, U65 and U67](../../../Research/logic-chips.md#way-2-record-it-while-the-machine-starts).

## Way A, step by step

1. Switch off and pull the mains plug. Touch bare metal of the frame before you touch the board.
2. Photograph the chip in its socket. Mark which is U29 and which is U65. **Take out one at a time.**
3. With the Arduino unplugged, wire the chip on a breadboard:

| Chip pin | Signal | To |
|---|---|---|
| 1 | DATA | Arduino 2 |
| 2 | CLK | Arduino 3 |
| 3 | OE/RESET | Arduino 4 |
| 4 | CE | Arduino 5 |
| 5 | GND | GND |
| 6 | CEO | Leave open |
| 7 | VPP | **5 V** |
| 8 | VCC | 5 V, with 100 nF to GND |

4. Load [xc17_reader.ino](xc17_reader/xc17_reader.ino). Open the serial monitor at 115200 and send `r`.
5. Save everything from `BEGIN` to the `END` line as a text file. Read a second time into another file.
6. Check both: `python3 check_copy.py u29-a.txt u29-b.txt -o u29.bin`
7. Put the chip back the right way round, then do the other one.

- **Use a 5 V board.** The chip drives DATA to nearly 5 V, which can damage a 3.3 V board.
- **Nothing in this circuit can write to the chip.** Writing needs a much higher voltage on pin 7.
- **Only FF comes out?** Send `R`. The reset pin can be set either way in the chip. Here it should be the way that `r` uses, because INIT drives it. *[S: 50, 51; I]*

Pins, levels and timing: [XC17S00 data sheet DS030](https://www.cs.york.ac.uk/rts/docs/Xilinx-datasource-2003-q1/datasheets/ds030.pdf).

## Is the copy good?

```
python3 check_copy.py u29-a.txt u29-b.txt                 text from the Arduino, or .bin from a programmer
python3 check_copy.py start.csv --csv CCLK DIN            a logic analyser recording, with the names of the two columns
```

**GOOD means that every one of the 1,076 frames is right.** Each frame carries four check bits, so the program finds even one wrong bit, and says about where. It also finds out by itself if the bits are reversed or inverted. *[tests below]*

| Message | Meaning |
|---|---|
| GOOD | Keep the file. Two reads should also be identical |
| BAD, a few frames | Read again. If the same frames stay bad, the chip is fading: read at another supply voltage between 4.75 and 5.25 V |
| BAD, all frames from one point on | A bit was lost or added there. Shorter wires, or a higher sample rate |
| All bits are the same | Not enabled, or not connected |
| No start mark | Wrong chip, wrong columns, or the recording starts too late |
| Fixed pattern 0110 | JEOL switched the check bits off. Then only two identical reads prove the copy |

**What it was tested with:**

- The [public file for an XCS40XL](https://github.com/spicyjpeg/573in1), the 3.3 V sister of U19: all 1,077 frames right. That proves the method on real data.
- 120 copies with one wrong bit each: all 120 found.
- A lost byte, reversed bits, a made-up XCS40 file through the simulated reader, and a made-up analyser recording: all as expected.

## With a good copy

- [A replacement chip](../../../Research/logic-chips.md#replacing-u29-or-u65-with-a-copy) can be written.
- The logic can be studied. The wiring and most settings of the XCS40 are [described by Project Combine](../../../Research/fis-and-imaging.md#u29-and-u65).

## Reading the logic chips instead

An XCS40 can send its contents back through its test pins, but **only if the design contains a special block for it.** *[[XAPP017](https://www.cs.york.ac.uk/rts/docs/Xilinx-datasource-2003-q1/appnotes/xapp017.pdf)]* JEOL left these pins unused, with the names TDI, TCK and TMS on the drawing, on both chips. No connector for them was found on the sheets, and the output TDO goes nowhere useful. *[S: 50, 51]* So this is a last resort: solder to pins 6 (TDI), 7 (TCK), 17 (TMS) and 181 (TDO).
