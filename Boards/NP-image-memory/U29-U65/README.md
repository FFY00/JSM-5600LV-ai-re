# U29 and U65: read and check the two start-up memories

For Filipe's NP board, PP02183-1. Both chips are XC17S40 memories. At every power-on U29 loads the logic chip U19, and U65 loads U32. **There is no copy yet.** Without one, a dead U29 or U65 cannot be replaced. Of [four NP boards for sale](../../../Research/fis-and-imaging.md#spare-np-boards), three carry other versions. The fourth, from a JSM-5600LV, seems to have the same two.

> **Status:** `check_copy.py` was tested on a real file for a sister chip. `xc17_reader` was compiled and run against a simulated chip, **not yet on a real one**.

## Two ways to get a copy

| | A: read the chip with an Arduino | B: record it at power-on |
|---|---|---|
| Needs | A 5 V Arduino (Uno, Nano, Mega), a multimeter, 9 wires, five 1 kΩ resistors, one 100 nF capacitor | A logic analyser with 5 V inputs |
| Chip | Must come out of its socket | Stays in place |
| Risk | Bent pins, chip put back the wrong way round | A slipped probe on a live board |
| Microscope | Unplugged | Must be started |
| Time | About 20 seconds per read | One power-on for both chips |
| Guide | Below | [Record both chips at power-on](recording.md) |

- **A works now.** B has to wait until the microscope may be switched on, after [Stage A of the measurement plan](../../../open-questions.md#stage-a--power-off-mains-unplugged-safe-several-are-prerequisites).
- **Both chips are DIP chips in sockets.** The legs go into round metal contacts in a black frame, and they are 2.54 mm apart, like those of the program chips. *[P, both chips measured; DS030 lists an 8-pin XC17S40 only as DIP]* **Look again before you pull. If one is soldered after all, never unsolder it:** use B.
- **Do not clip an Arduino onto a chip on the board.** It would feed 5 V into the whole board.

## Way A, step by step

**Practise first on a cheap spare,** a used 5 V chip of the XC17S family in the 8-pin case. If two reads are the same and not all FF, wiring and sketch work. `check_copy.py` will only say GOOD if the spare came from a board with an XCS40. A new, empty chip reads as all FF and proves nothing.

1. **Load the sketch before you connect the chip:** [xc17_reader.ino](xc17_reader/xc17_reader.ino). An older sketch in the Arduino could drive its pin 2 against the DATA output of the chip. Then unplug the Arduino.
2. Switch the microscope off and pull the mains plug. Touch bare metal of the frame before you touch the board.
3. Photograph the chip in its socket. Mark which is U29 and which is U65. **Take out one at a time.**
4. **Read the marking before you apply 5 V:**

| Marking | Type | |
|---|---|---|
| `17S40`, then `P` and `C` or `I` | 5 V | Go on |
| `17S40L` | **3.3 V, takes at most 4.0 V** | **Stop. 5 V can destroy it** |
| Hidden under the JEOL label | Do the check below | Leave the label on |

**The 5 V type is very likely.** The drawing says XC17S40, and the logic chips they load are marked XCS40, the 5 V type. *[S: 50, 51; P]* **Check it with the mains plug out and the chip out:** measure ohms from socket contacts 7 and 8 to the terminal of TM1 with the red wire (+5 V). Near 0 Ω means that the chip has always run on 5 V, so it is the 5 V type.

5. Wire the chip on a breadboard. Pin 1 is at the end with the notch or dot. If the label hides it, go by your photo: the notch in the white outline on the board is on the left, so pin 1 is at the bottom left when the board is seen with NP30 and NP31 at the top. *[P; I]*

| Chip pin | Signal | To |
|---|---|---|
| 1 | DATA | Arduino 2, through 1 kΩ |
| 2 | CLK | Arduino 3, through 1 kΩ |
| 3 | OE/RESET | Arduino 4, through 1 kΩ |
| 4 | CE | Arduino 5, through 1 kΩ |
| 5 | GND | GND |
| 6 | CEO | Arduino 6, through 1 kΩ. [Tells whether the read was complete](#pin-6-was-every-bit-read) |
| 7 | VCC | **5 V** |
| 8 | VCC | 5 V, with 100 nF to GND |

6. Plug in the Arduino and **measure between chip pins 8 and 5: 4.75 to 5.25 V.** From USB an Uno can give less. Then use another USB port or a short cable, or feed the Uno through its round socket with 7 to 9 V.
7. Open the serial monitor at 115200 and send `r`. Save everything from `BEGIN` to the `END` line as a text file. Read a second time into another file.
8. Check both: `python3 check_copy.py u29-a.txt u29-b.txt -o u29.bin`
9. Unplug the Arduino, put the chip back the right way round, then do the other one.

- **Use a 5 V board.** The chip drives DATA to nearly 5 V, which can damage a 3.3 V board.
- **Pins 7 and 8 are both supply pins. Never give them more than 5.25 V.** Above 7 V the chip can be destroyed. *[DS030]* Nothing in this circuit can write to it: writing needs 12.0 to 12.5 V on pin 7. *[[Xilinx programming specification](http://ebook.pldworld.com/_Semiconductors/Xilinx/DataSource%20CD-ROM/Rev.3%20%28Q1-2001%29/documents/www.xilinx.com/support/programr/files/17s00.pdf)]*
- **Pin 7 must have 5 V too.** It is the programming pin, and the maker wants it at the supply voltage in normal use. If the two ever get power separately, pin 7 comes first and goes last. *[same]*
- **Only FF comes out?** Send `R`. The reset pin can be set either way in the chip, and the factory setting is the one that `R` uses *[programming specification]*. On this board it should be the way of `r`, because INIT drives the pin and stays high during loading. *[DS030; S: 50, 51; I]* Trying both does no harm. A spare from another board may need `R`.

### Pin 6: was every bit read?

The chip lowers pin 6 when its last bit, number 524,288, has come out. The sketch watches it and prints one line after `END`:

| Message | Meaning |
|---|---|
| `Pin 6: OK, went low exactly at the end` | No clock was lost or added, and the letter `r` or `R` was right |
| `Pin 6: WRONG, low already after clock ...` | Extra clocks reached the chip. Shorter wires, then read again |
| `Pin 6: STAYED HIGH ...` | The other letter is the right one, a clock was lost, or pin 6 is not connected |

**OK does not prove that the bits are right.** For that use `check_copy.py`. *[DS030, programming specification; tested with a simulated chip in seven cases, not on a real one]*

### If the same frames stay bad: a rescue read at a lower voltage

A fading chip loses its 0 bits first, and a lower supply should make them readable again. *[I, from reports on EPROMs]* The maker's own test points the same way: after writing, it reads at a raised 5.4 V on pin 7, to find cells that are too weak. *[programming specification]*

1. First read at the low end of the allowed range, about 4.75 V.
2. If that does not help, put one silicon diode (1N4001) between 5 V and chip pins 7 and 8 together, band towards the chip. That gives about 4.3 V. **This is below the data sheet's range, so use it only for a rescue.** Keep the 1 kΩ resistors in: the Arduino's 5 V is then above the chip's supply, and they limit the current.
3. Read several times and keep every file. Only a copy that `check_copy.py` calls GOOD counts.

Pins, levels and timing: [XC17S00 data sheet DS030](https://www.cs.york.ac.uk/rts/docs/Xilinx-datasource-2003-q1/datasheets/ds030.pdf).

## Is the copy good?

```
python3 check_copy.py u29-a.txt u29-b.txt                 text from the Arduino, or .bin from a programmer
python3 check_copy.py start.bin --raw 0 1                 a recording: channel numbers of clock and data
```

**GOOD means that every one of the 1,076 frames is right.** Each frame carries four check bits, so the program finds even one wrong bit, and nearly always says which one it is. It also finds out by itself if the bits are reversed or inverted.

| Message | Meaning |
|---|---|
| GOOD | Keep the file. Two reads should also be identical |
| **ONE WRONG BIT, number ...** | Read again. The same bit every time: the chip is probably fading, see [rescue read](#if-the-same-frames-stay-bad-a-rescue-read-at-a-lower-voltage). **The message tells what the bit should be,** so the copy can be repaired by hand |
| No single wrong bit explains it | Bits were lost or added there, or several are wrong close together. Shorter wires, or a higher sample rate |
| All bits are the same | Not enabled, or not connected |
| No start mark | Wrong chip, wrong channels, or the recording starts too late |
| **Fixed pattern 0110** | JEOL switched the check bits off, so GOOD proves less: a bit that is always read wrong would not be noticed. **Make a third copy under other conditions,** for example at 4.75 V instead of 5.25 V, or by the other way. All three must be identical |

**What it was tested with:**

- The [public file for an XCS40XL](https://github.com/spicyjpeg/573in1), the 3.3 V sister of U19: all 1,077 frames right. That proves the method on real data.
- 136 copies with one wrong bit each: all found, and 130 named exactly. The other six were the bit that switches the check on, and bits in the last frame.
- Two copies with five wrong bits each: all ten named exactly.
- A lost byte, a made-up XCS40 file through the simulated reader, and made-up recordings of both chips at 1 and 10 MHz: all as expected.

## With a good copy

- Keep copies in two places, with the SHA-256.
- [A replacement chip](../../../Research/logic-chips.md#replacing-u29-or-u65-with-a-copy), the AT17LV010, can be written. Not tried.
- **⚠ A new AT17LV010 has the wrong reset setting for this board.** A copy can verify without a fault and still not start the logic chip. INIT is on pin 3 and is high during loading *[S: 50, 51]*, so the chip must be on when pin 3 is high. For that the maker asks for `FF FF FF FF` at 20000h to 20003h. The old XC17S40 uses the opposite value, `00`, at 10000h to 10003h. *[[Microchip specification](https://ww1.microchip.com/downloads/en/AppNotes/doc0437.pdf), [AMD article 188](https://adaptivesupport.amd.com/s/article/188)]*
- **Test the written chip in the Arduino reader before you fit it.** Data with `r`: right. Data only with `R`: wrong setting. The reader covers the first half of this larger chip, which is all that counts. **Here `Pin 6: STAYED HIGH` is normal,** because the chip holds twice as many bits. *[I, from the data sheets]*
- The logic can be studied. The wiring and most settings of the XCS40 are [described by Project Combine](../../../Research/fis-and-imaging.md#u29-and-u65).

## Reading the logic chips instead

An XCS40 can send its contents back through its test pins, but **only if the design contains a special block for it.** *[[XAPP017](https://www.cs.york.ac.uk/rts/docs/Xilinx-datasource-2003-q1/appnotes/xapp017.pdf)]* JEOL left these pins unused, with the names TDI, TCK and TMS on the drawing, on both chips. No connector for them was found on the sheets, and the output TDO goes nowhere useful. *[S: 50, 51]* **The net names are the same on both sheets, so U19 and U32 probably share these three lines,** and both chips would hear every command. *[S: 50, 51; I]* Check with an ohmmeter. So this is a last resort: solder to pins 6 (TDI), 7 (TCK), 17 (TMS) and 181 (TDO).
