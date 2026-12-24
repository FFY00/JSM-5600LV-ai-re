# Communication: the board bus and the SCSI link

What the web says about the bus between the boards and about recording it. Searched on 2026-12-23, and again on 2026-12-24 with other search engines. Rules as in the [README](README.md). Our own pages: [inter-board bus](../Communication/inter-board-bus/README.md), [PC to hardware](../Communication/pc-to-hardware/README.md).

**Nobody seems to have published anything about JEOL's board bus.** Seven languages, patents and repair forums gave nothing, and a second round with a dozen other engines and archives neither. So the way forward is a recording on the machine, and most of this page is a guide for that.

**Results that change something here:**

| Finding | Effect |
|---|---|
| **⚠ iMekugi, the free ASPI driver, loses commands with JEOL's software** | It leaves out the SCSI status. [Fix it before use](#imekugi-loses-commands) |
| A bus this slow needs no terminator | [Confirms our guess](#the-driver-chip-and-the-line) for a machine with an LV board |
| An adapter with a fixed 120 Ω resistor leaves too little idle voltage | [Remove it](#1-the-adapter) |
| A logic analyser directly on the bus is unreliable | It needs 2.0 V, pin 2 rests near 1.9 V. [Use a receiver chip](#with-a-logic-analyser) |
| `A` and `B` mean opposite things on different adapters | Go by [D+ and D−](#1-the-adapter) |

**Marks:** *[T]* tested here with simulated data, *[C]* calculated, *[I]* inferred. Everything else has its source beside it.

## Record the bus: a practical guide

**Why:** one recording of a start would give the real timing, the real reports of every board and the missing half of EVAC V2.07 as seen from outside. It would settle most of the [open questions](../open-questions.md) about the bus. **Nothing below has been tried on the real machine.**

**Safety.** The bus itself carries only a few volts, but its sockets are inside the cabinet, near mains and high voltage parts.

- Connect and disconnect only with the **mains plug pulled**, not just the main switch off.
- Fix the wires, lead them out and close the cabinet before you switch on.
- Start with HT off. The start-up alone answers most questions.

### 1. The adapter

**Buy an isolated USB to RS485 adapter whose 120 Ω resistor can be switched off.**

| Adapter | Isolated | 120 Ω resistor | Source |
|---|---|---|---|
| **Waveshare USB TO RS485/422** | Yes | Jumper inside. **Its page contradicts itself on the default, so open it and look** | [maker's page](https://www.waveshare.com/wiki/USB_TO_RS485/422) |
| Waveshare USB TO RS485 (D) | Yes, with isolated supply | Switch. RJ45 socket | [maker's page](https://docs.waveshare.com/USB_TO_RS485_D) |
| FTDI cable USB-RS485-WE | No | Not connected, unless you join brown and green to the line | [data sheet](https://cdn.shopify.com/s/files/1/0434/1376/6295/files/DS_USB-RS485_CABLES.pdf) |
| Waveshare USB TO RS485 (small) | No | Fixed, marked "121", must be unsoldered | [maker's page](https://www.waveshare.com/wiki/USB_TO_RS485) |

All four use an FTDI chip and switch their own sender off when idle. These are examples, not a test.

**Why no resistor?** At rest only the bias resistors hold the bus. The driver chip promises a clear "1" from 200 mV. *[ADM485 data sheet]*

| On the line | Pin 2 minus pin 3 at rest *[C]* |
|---|---|
| Nothing extra | about 1.9 V |
| JEOL's terminator plug, 150 Ω | about 110 mV |
| An adapter's 120 Ω | about 90 mV |
| Both | about 50 mV |

Calculated with the bias of BJ and NP and six receivers of 12 kΩ, all boards powered. **JEOL's own plug already goes below the promised 200 mV,** and the machines worked. So the chips are better than promised, but do not take more of the margin.

**Why isolated?** The PC's ground is its mains earth. A second ground path can carry current and disturb the bus. Isolation avoids that. *[[TI SLLA272](https://www.ti.com/lit/an/slla272d/slla272d.pdf), section 11; [Analog Devices AN-727](https://www.analog.com/en/resources/app-notes/an-727.html)]* Without isolation, run a laptop on its battery with nothing else plugged in. *[I]*

### 2. The connection

| Bus socket | Signal | Adapter |
|---|---|---|
| Pin 1 | Ground, [not on every board](../Communication/inter-board-bus/1-wiring.md#pin-1) | GND |
| Pin 2, higher at rest | driver chip A | **D+** |
| Pin 3, lower at rest | driver chip B | **D−** |

**Do not trust the letters A and B.** This edition of the FTDI data sheet calls Data+ (orange) "B" and Data− (yellow) "A", the reverse of the ADM485. The wrong way round shows nonsense and does no harm. Swap the wires.

**Where:** FP7 on the low vacuum board is free and the best place, its pin 1 is 0 V. Otherwise AT3, also 0 V.

**CD4 only as a last choice,** without an AT board. Its pin 1 is the shield, which reaches 0 V only through the other bus cables. With everything off, check for a few ohms at most between CD4 pin 1 and lug TM1 of the CD board. If not, take the ground from TM1.

**⚠ Never use the reset plugs FP4 and FP5 beside FP7, not even for the ground.** They have the same 3 pins, but their pin 1 is not connected to the board's 0 V. Read the name printed at the plug, on the board it is "EP4" and "EP5".

**Keep the bus cables plugged in and join in parallel.** Short wires are good practice, but at this speed not critical: TI allows 11 m for a branch at 200 kbit/s with a slow driver, and the bus is 20 times slower. *[SLLA272, table 6-1]* The ADM485 is a fast driver, so stay below 2 m. *[I]*

**First check,** adapter connected, machine still off: pin 2 to pin 3 must still show the [resistance from before](../Communication/inter-board-bus/5-troubleshooting.md).

### 3. Recording

```bash
python3 Output/Tools/busdecode.py --listen /dev/ttyUSB0 --save start.bus
```

Start it, **then** switch the microscope on. It never sends, and it now also keeps the adapter's RTS and DTR lines off. *[T, with a simulated serial port]*

**For better times** on Linux, before recording:

```bash
echo 1 | sudo tee /sys/bus/usb-serial/devices/ttyUSB0/latency_timer
```

FTDI chips collect bytes for up to 16 ms before they pass them on. *[[FTDI AN232B-04](https://mikrocontroller.net/attachment/287526/AN232B-04_DataLatencyFlow.pdf)]* The content is right without this, only the times blur.

**What to record,** in this order:

| Recording | Settles |
|---|---|
| Power-on, PC off, 5 min | Log-in, real turn times, missing boards, all first reports |
| Power-on, then JEOL's software started | Start-up list, queue full or not |
| EVAC button to READY, then VENT | EVAC V2.07, real vacuum times |
| Idle, 10 min | Lost turns and errors in normal use |
| Later, with everything else checked: HT on and off | HT reports |

**Then:** `python3 Output/Tools/buscheck.py start.bus`. Compare with the [normal recordings](../Communication/inter-board-bus/6-normal-recording.md). Keep the raw file.

### With a logic analyser

**Only needed for exact times,** for example how long a board needs to answer. The cheap 8-channel "24 MHz" types work with sigrok.

**Not directly on the bus.** They need at least 2.0 V for a "1" and stand 5.25 V. *[[SparkFun](https://www.sparkfun.com/products/18627), [sigrok](https://sigrok.org/wiki/MCU123_Saleae_Logic_clone)]* Pin 2 rests at about 1.9 V *[C]*. sigrok also [recommends a converter](https://sigrok.org/wiki/Protocol_decoder:Modbus). And **not on pin 1 of a board's ADM485:** the boards switch their receiver off while they send, so that board's own messages would be missing.

**Use one more receiver:** a MAX485 or ADM485 module with

- A to bus pin 2, B to pin 3, ground to pin 1
- **DE and RE both to ground,** so it can never send
- its 120 Ω and bias resistors removed
- its output RO to channel D0. Supply it with 5 V from the analyser's PC

This is not isolated. Use a laptop on battery.

```bash
sigrok-cli -d fx2lafw -c samplerate=200k -C D0 --time 300s -o start.sr
sigrok-cli -i start.sr -P uart:rx=D0:baudrate=9600:format=hex -A uart=rx-data --protocol-decoder-samplenum |
  awk -v r=200000 '{split($1,a,"-"); printf "%.5f %s\n", a[1]/r, $3}' > start.bus
```

The result works with our two tools. *[T: sigrok-cli 0.7.2 on a simulated start, all 4341 bytes right at 50 kHz, 100 kHz, 200 kHz and 1 MHz. The recording command itself needs the device and was not tried]* **200 kHz is enough:** 20 samples for each bit, times to 5 µs.

## The driver chip and the line

**ADM485,** Analog Devices. [Data sheet, copy at SparkFun](https://cdn.sparkfun.com/assets/e/3/0/5/8/ADM485.pdf). Maker's document, the same part as on our boards.

| Item | Value | Meaning here |
|---|---|---|
| Input resistance | at least 12 kΩ | One listener more is a small load |
| Clear "1" / "0" | above +200 mV / below −200 mV | See the table above |
| Allowed voltage on the bus pins | −9 to +14 V, works from −7 to +12 V | Mains-fed test gear can exceed this |
| Open input | reads "1" | A board with an unplugged cable sees silence, not nonsense |
| Without power | does not load the line | A dead board supply does not stop the bus. **A shorted chip does** *[I]* |
| Highest speed | 5 Mbit/s | 500 times what JEOL uses |

**No terminator is needed at 9600 baud.** TI gives 200 kbit/s as the limit for short lines without one. *[[TI SLLA070](https://www.ti.com/lit/an/slla070d/slla070d.pdf), section 4.1]* So the missing resistor with an LV board fitted is no fault.

## Recording on the PC side

| Way | What you get | Limits |
|---|---|---|
| **[DebugView](https://learn.microsoft.com/en-us/sysinternals/downloads/debugview)** (Microsoft) | The error texts that `SEM32.DLL` writes, such as `RS485 buffer full`. [List](../Communication/pc-to-hardware/4-troubleshooting.md) | No commands. The present version needs Windows 10, an [old one](https://www.digiater.nl/openvms/decus/vmslt98b/nt/dbgview.txt) covers 9x and NT. **Changes nothing, so start here** |
| **[wnaspi32-snoop](https://sourceforge.net/projects/wnaspi32-snoop/)** 0.1.1, 2005, source code only | Every command with data and status, in `C:\wnaspi32.log`. Goes between the program and Adaptec's driver | Its author warns that logged answers may be wrong and that it is not for devices the system depends on. It adds waits. **HT off, and only for a test** |
| **[iMekugi](https://github.com/Tchan0/iMekugi)** | Commands and answers, three levels | **Not without the fix below** |
| **[PiSCSI scsimon](https://github.com/PiSCSI/piscsi/wiki/SCSI-Bus-Capture)** | The SCSI bus itself, last 1,000,000 changes | A Raspberry Pi with the PiSCSI board on the SCSI cable. Versions 1.5 and 1.6 need a change that makes them receive only. Not tried with a slow device like this |

For most questions a bus recording and a look at the PC's clock are enough. *[I]*

### iMekugi loses commands

**Not usable with this microscope as published.** *[Source code of 2023-09-07; T]*

ASPI must return the SCSI status in the field `SRB_TargStat`. iMekugi only copies that field and never fills it in. It reports every status other than "good" just as "error". JEOL's library looks at exactly this field:

| FIS says | JEOL's library with a correct driver | With iMekugi |
|---|---|---|
| Queue full (status 2, code 81) | Waits 100 ms, repeats. Command arrives | **One try, command lost.** No message on the screen |
| Restarted (status 2, code 29) | Asks for the vacuum state again | Not noticed. The three questions are missing |

*[T: the real `SEM32.DLL` 5.26, emulated, with a stand-in driver that behaves like iMekugi. A command was refused three times: success at the 4th try, against failure at the 1st. At start 353 commands instead of 356. iMekugi itself was not run]*

**The fix is small:** hand `psptd->ScsiStatus` from `scsiSend` in `spti.c` back to `executeSCSICommandCore` in `srb2scsi.c` and store it in `SRB_TargStat`, also when the command failed. The sense data already arrive. On the Linux side the same with `io_hdr.status` in `sgi.c`. *[I, not built]*

**The same applies to any other replacement driver.** Test it first with the [simulated microscope](../Software/tools/virtual-sem/README.md).

## Other people's protocol notes

| Source | What it has |
|---|---|
| CyantusLYX, driver for a JSM-5600 | The only published SCSI recording. [Compared with ours](../Communication/pc-to-hardware/6-real-recording.md) |
| RECESSIM and other projects | [software.md](software.md) |
| [JEOL USA on automation](https://www.jeolusa.com/RESOURCES/Electron-Optics/Documents-Downloads/automated-imaging-solutions-for-sem) | Python and C# control, for present models only |
| [Researchers' forum](https://www.researchgate.net/post/API_for_JEOL_SEM_control) | No public interface for older models |
| [LEO 430 archive](https://github.com/ELPoupa/leo430-sem-archive) | Another maker. Useful as an example of method |
| [jeol_buddy](https://github.com/hackerfriendly/jeol_buddy), 2024, first-hand | **Older JEOL machines, not ours.** A JSM-6320F has an RS-232 socket on its MPU board, 2400 baud, 8N1. It takes short text commands such as `ACC`, `MG`, `CC`, `OC`, `OF`, `WD` and answers `!0` for "done" or `!3` to `!6` for errors. With a command list |
| [Semterface](https://github.com/SEMterface/semterface) and its [simulator](https://github.com/SEMterface/jeol-sem-sim), 2015 to 2017 | The same text commands on a JXA-6400 probe, used from a web page |
| [Program folder of a JSM-6500F](https://archive.org/details/jeol-6500f), public since June 2026 | **Not our design.** See below |

**Do not try these text commands on a JSM-5600.** JEOL's 5.26 has its own [network control](../Software/5.26/11-network-control.md) with another message format. *[F]* The front panel's RS-232 line is [something else again](../Boards/HJ-operation-panel/OKB-V1.02/README.md).

**Two relatives can be ruled out as a source for our bus:**

| Machine | What controls it | Seen in |
|---|---|---|
| JSM-6500F | A separate computer in the microscope, OS-9 on a 68060. The PC loads its programs over the network at the start | Start-up scripts and program files of the folder above, read, not run |
| JSM-5200, about 1990 | Z80 boards with 27C256 and 27C512 chips. The text in its vacuum chip says "JSM-T SERIES EVACUATION SYSTEM Ver 1.04" | [Chip contents and drawings](https://archive.org/details/jeol-jsm-5200-SEM). The drawings are described in [parts and drawings](parts-and-drawings.md#jeols-circuit-diagrams-of-the-jsm-5200) |

So the likely relatives remain the JSM-5000 to 5900 and 6060 to 6510 series. *[I]*

## Reports of lost contact from other users

| Source | Machine | What it says | Meaning here |
|---|---|---|---|
| [Kumamoto University, instructions of 2005](https://www.msre.kumamoto-u.ac.jp/wp-content/uploads/2021/08/sem_jsm5600.pdf) | JSM-5600 | **Clicking the mouse rapidly is strictly forbidden.** Let one task finish before you start the next. No reason is given | It fits a [full command queue](../Communication/pc-to-hardware/4-troubleshooting.md) or a [bus that stops](../Communication/inter-board-bus/5-troubleshooting.md#a-stuck-send-queue-blocks-the-bus), but also a slow PC. *[I]* **A good habit in any case, above all with HT on** |
| Paper of 2008, [details on the software page](software.md#5-a-jsm-5610lv-that-freezes-with-ht-on) | JSM-5610LV | Focus and magnification stop reacting and HT cannot be switched off. The authors blame fast changes of the magnification. Cure: microscope off and on | **The only report of this kind.** It looks like a stopped bus, but the paper names no cause inside the machine. *[I]* **Fast magnification changes did not repeat it** in our simulation, without the PC program: HT OFF always worked, but up to 5.8 s late. *[E: [120 test series with Filipe's versions, 48 with terminus'](../Boards/CD-electron-optics/EOS-V1.34/3-troubleshooting.md#can-fast-magnification-changes-hang-the-microscope)]* |

**Token passing on RS485 was not unusual.** The Paul Scherrer Institute describes [such a bus](https://elog.psi.ch/mscb/protocol/) for its own instruments. It has nothing to do with JEOL's.

## Downloaded files

In `Research/downloads/communication/`, not published.

| File | Source | SHA-256 |
|---|---|---|
| adm485-sf.pdf | SparkFun, link above | 2017c85e1f926a9489911cd1f72261249e7582ae13f49b37a4282678997e0f9d |
| adm485-uk.pdf | [another copy](https://www.rcscomponents.kiev.ua/datasheets/adm485arz.pdf), used for the limits | f266228db0f945de2100d227d73128f0476990e114ac5cf5c782ebfdf2373b53 |
| slla272.pdf | TI, link above | b613117a93a95ff14444710f7d21aa67f70a3e77f6ddd8d4fcda8666477417db |
| slla070.pdf | TI, link above | e5289622e8df0ea6a7a38a38c537ae024a732edb20967b81c1c442bfa652465d |
| ftdi.pdf | FTDI cable, link above | e129ef69daa24cad16eccbb9b264b2449b1173c4ab226886cde8392e317f9303 |
| 6500f/JEOL_6500F.zip | JSM-6500F folder, link above, partly unpacked, not run | dec493eb93cb7f727a7cb5fa3994cab0de08854d9aea1b173783b3a52cddde64 |
| jsm5200/U12_EVAC_UPD27C256A_DIP28.BIN | JSM-5200, link above | ed668c73624a253627c1a1f9f481b8335974d27c41eae1ea0ef774a169a85e2d |
| snoop.zip | wnaspi32-snoop 0.1.1, read, not run | dcc7e23b27e36b4b8f06f75642c93b5e28e499a03cd0cb9379be074b45b5369e |
