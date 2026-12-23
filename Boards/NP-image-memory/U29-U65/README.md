# U29 and U65: read and check the two start-up memories

For Filipe's NP board, PP02183-1. Both chips are XC17S40 memories. At every power-on U29 loads the logic chip U19, and U65 loads U32. **There is no copy yet. Without one, a dead U29 or U65 means a new NP board.**

> **Status:** `check_copy.py` was tested on a real file for a sister chip. `xc17_reader` was compiled and run against a simulated chip, **not yet on a real one**.

## Two ways to get a copy

| | A: read the chip with an Arduino | B: record it at power-on |
|---|---|---|
| Needs | A 5 V Arduino (Uno, Nano, Mega), a multimeter, 8 wires, four 1 kΩ resistors, one 100 nF capacitor | A logic analyser with 5 V inputs |
| Chip | Must come out of its socket | Stays in place |
| Risk | Bent pins, chip put back the wrong way round | A slipped probe on a live board |
| Time | About 20 seconds per read | One power-on |

**B leaves the chip alone, so try it first if you have an analyser.** Pins and settings: [Copying U29, U65 and U67](../../../Research/logic-chips.md#way-2-record-it-while-the-machine-starts).

## Way A, step by step

**Practise first on a cheap spare,** a used 5 V chip of the XC17S family in the 8-pin case. If two reads are the same and not all FF, wiring and sketch work. `check_copy.py` will only say GOOD if the spare came from a board with an XCS40. A new, empty chip reads as all FF and proves nothing.

1. **Load the sketch before you connect the chip:** [xc17_reader.ino](xc17_reader/xc17_reader.ino). An older sketch in the Arduino could drive its pin 2 against the DATA output of the chip. Then unplug the Arduino.
2. Switch the microscope off and pull the mains plug. Touch bare metal of the frame before you touch the board.
3. Photograph the chip in its socket. Mark which is U29 and which is U65. **Take out one at a time.**
4. **Read the marking before you apply 5 V:**

| Marking | Type | |
|---|---|---|
| `17S40`, then `P` and `C` or `I` | 5 V | Go on. This is what the drawing shows *[S: 50, 51]* |
| `17S40L` | **3.3 V, takes at most 4.0 V** | **Stop. 5 V can destroy it** |
| Hidden under a label or not readable | Unknown | Lift the label carefully at one edge. Do not guess |

5. Wire the chip on a breadboard. Notch or dot = pin 1 end.

| Chip pin | Signal | To |
|---|---|---|
| 1 | DATA | Arduino 2, through 1 kΩ |
| 2 | CLK | Arduino 3, through 1 kΩ |
| 3 | OE/RESET | Arduino 4, through 1 kΩ |
| 4 | CE | Arduino 5, through 1 kΩ |
| 5 | GND | GND |
| 6 | CEO | Leave open |
| 7 | VPP | **5 V** |
| 8 | VCC | 5 V, with 100 nF to GND |

6. Plug in the Arduino and **measure between chip pins 8 and 5: 4.75 to 5.25 V.** From USB an Uno can give less. Then use another USB port or a short cable, or feed the Uno through its round socket with 7 to 9 V.
7. Open the serial monitor at 115200 and send `r`. Save everything from `BEGIN` to the `END` line as a text file. Read a second time into another file.
8. Check both: `python3 check_copy.py u29-a.txt u29-b.txt -o u29.bin`
9. Unplug the Arduino, put the chip back the right way round, then do the other one.

- **Use a 5 V board.** The chip drives DATA to nearly 5 V, which can damage a 3.3 V board.
- **Nothing in this circuit can write to the chip.** Writing needs a much higher voltage on pin 7.
- **Only FF comes out?** Send `R`. The reset pin can be set either way in the chip. Here it should be the way that `r` uses, because INIT drives it. *[S: 50, 51; I]*

### If the same frames stay bad: a rescue read at a lower voltage

A fading chip loses its 0 bits first, and a lower supply should make them readable again. *[I, from reports on EPROMs]*

1. First read at the low end of the allowed range, about 4.75 V.
2. If that does not help, put one silicon diode (1N4001) between 5 V and chip pins 7 and 8 together, band towards the chip. That gives about 4.3 V. **This is below the data sheet's range, so use it only for a rescue.** Keep the 1 kΩ resistors in: the Arduino's 5 V is then above the chip's supply, and they limit the current.
3. Read several times and keep every file. Only a copy that `check_copy.py` calls GOOD counts.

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
| BAD, a few frames | Read again. If the same frames stay bad, the chip is probably fading: [rescue read](#if-the-same-frames-stay-bad-a-rescue-read-at-a-lower-voltage) |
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

An XCS40 can send its contents back through its test pins, but **only if the design contains a special block for it.** *[[XAPP017](https://www.cs.york.ac.uk/rts/docs/Xilinx-datasource-2003-q1/appnotes/xapp017.pdf)]* JEOL left these pins unused, with the names TDI, TCK and TMS on the drawing, on both chips. No connector for them was found on the sheets, and the output TDO goes nowhere useful. *[S: 50, 51]* **The net names are the same on both sheets, so U19 and U32 probably share these three lines,** and both chips would hear every command. *[S: 50, 51; I]* Check with an ohmmeter. So this is a last resort: solder to pins 6 (TDI), 7 (TCK), 17 (TMS) and 181 (TDO).
