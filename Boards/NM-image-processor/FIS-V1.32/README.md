# FIS CPU knowledge base, firmware V1.32 (terminus' NM board)

How the PC, the other boards and the image memory are connected. Based on the firmware of board NM (chips U28 and U31, V1.32, 1999-07-19), its board photo and the wiring drawings.

**The PC cannot find the microscope, or it connects but nothing responds? Go to [3-troubleshooting.md](3-troubleshooting.md).**

| File | Contents |
|---|---|
| [1-hardware.md](1-hardware.md) | Processor, chips, connectors, LEDs, I/O ports, memory |
| [2-operation.md](2-operation.md) | Start-up, bus start, how commands and values travel, imaging |
| [3-troubleshooting.md](3-troubleshooting.md) | Symptoms, finding the board that stops the bus, checks |
| [4-firmware.md](4-firmware.md) | SCSI commands, bus protocol, register table, routines |
| [5-routines.md](5-routines.md) | **All 502 routines**: what each does and who calls it |
| [6-memory-map.md](6-memory-map.md) | Memory, all variables, tables and ports |
| [listings/](listings/) | Disassembly, pseudo-C, emulator results, commands used by the PC program |
| [tools/](tools/) | Emulator, scenarios and names |

## Which machine this is

This dump is from the **terminus** machine. The hardware described here is terminus' NM board, PP02181-4.

**Filipe's machine (FFY00) has no NM board.** It runs V3.14 on a newer NP board with another SCSI chip. [FIS V3.14](../../NP-image-memory/FIS-V3.14/README.md) describes it and lists the differences. All versions: [compatibility.md](../../../compatibility.md).

## Key findings

1. **One missing board stops all communication.** The bus starts only after EOS (22), HT (24), AUTO (21) and EVAC (25) have all answered. If one of them is dead or unplugged, no board can exchange messages with any other or with the PC. *[F: F1FD3, F83DA; E: `missing_*`]*
2. **The bus traffic names the missing board.** FIS keeps repeating its search, and the last address before it starts over is the board that does not answer. [How to read it](3-troubleshooting.md#find-the-board-that-stops-the-bus) *[E: `missing_*`]*
3. **An optional board that dies after start-up also stops the bus**, until it comes back or FIS is reset. For example LV (31). If it is absent from the start, it does no harm. *[E: `optional_dies`]*
4. **The PC still sees a healthy SCSI device when the bus is dead.** Commands are accepted and wait in a queue. After about 40 the PC gets "busy". *[E: `queue_full`]*
5. **This firmware does not understand PC software 5.26.** That version sends bus commands with SCSI command FA. V1.32 does not know it, does nothing and answers "good". So 5.26 could read values, but not control the microscope. The older 4.04 has the same problem. *[F: F2D06; D; E: `newer_commands`]* [Details](3-troubleshooting.md#pc-software-that-does-not-match)
6. **If the PC stops asking for news, FIS steps in.** It gives EVAC the permission to pump down, if [EVAC asks](2-operation.md#who-lets-the-pump-down-start), and it switches the front panel back on after about 2.5 s. *[E: `evac_no_pc`, `pc_stops`]*
7. **A dead image board looks like a dead FIS.** At start-up the program waits without a time limit for a ready signal from port 150. Without it there is no SCSI and no bus. *[F: F6131; E: `np_not_ready`]* That the signal comes from board NP is *[I]*.
8. **An interrupted SCSI transfer can hang the program.** The LEDs keep blinking because the bus runs on interrupts, but nothing is processed until FIS is reset. *[F: F284D, F2977, F2B67; E: `abort`, with a simple model of the SCSI chip]*

## How far to trust each statement

| Mark | Meaning |
|---|---|
| **F: address** | Proven. Read in the firmware at that address (linear, F0000–FFFFF) |
| **S: sheet** | Proven. Drawn on that schematic sheet (PDF page = sheet + 3) |
| **E: scenario** | Tested. The real firmware did this in an emulator. Its decisions are real, the other boards and the SCSI chip are simplified models |
| **P** | Seen in the board photo |
| **D** | Read in the JEOL PC program (SEM32.DLL and SEMMGR of version 5.26) |
| **I** | Inferred. Likely, but not proven |

**Nothing here has been measured on a microscope by us.** Recordings from another JSM-5600 with an older FIS [agree with these pages](2-operation.md#compared-with-a-real-jsm-5600). There is also **no schematic of this board**. Sheets 49–56 show the newer NP board, the one in Filipe's machine. Only the connector names and the cables on sheet 48 were used from the drawings.

## Open questions

| Question | What settles it |
|---|---|
| Which PC software belongs to V1.32? **Not 5.26 and not [4.04](../../../Software/4.04/README.md)** (2000): with both, no message reaches the boards *[tested in an [emulator](../../../Communication/pc-to-hardware/listings/start-4.04-with-fis.txt)]*. Probably an older one *[I]*. [Version 2.05](../../../Research/software.md#versions-of-the-software) exists, its files are not known | Look in its SEM32.DLL for commands C0 (used by V1.32) or FA (not known to V1.32) |
| Does the bus really start in this order, and stop without a board? | Record NM6 pins 2 and 3 with an RS485 adapter at 9600 baud, 8N1, during power-on |
| Do a stopped bus and a running bus look different on LD1 and LD2? | Watch both LEDs in normal operation, then record what they do when the bus is down |
| What drives port 150 bit 7? | On the newer NP board this bit is the signal CPUENA from the image logic *[S: 49]*. For this board, trace pin 17 of U22 and the data bus buffer next to it. See the [GAL notes](../GALs/README.md) |
| Does the real SCSI chip also leave the program hanging after an abort? | Send a bus reset during a transfer from a test PC, then ask for the version |
| What does the RS-232C connector NM2 do? | The program never uses it. Trace the USART (U12). The newer NP board has the same connector |

## How this was checked

- The disassembly covers 16,319 instructions in 502 routines. A second disassembler (ndisasm) decoded every one of them the same way.
- The complete firmware runs in an emulator from its first instruction. The other boards on the bus are played by this same program's bus driver, set to other addresses.
- All 72 bus commands were sent with all 256 second bytes and four different contents each, to find which value each one changes.
- 12,000 random PC commands and 700 random bus messages did not stop it. Commands already known to do so were left out. *[[random_commands.py](../../NP-image-memory/FIS-V3.14/tools/random_commands.py)]*
- In 42 scenarios the answers, delays and bus traffic were recorded. [Results](listings/emulator-runs.txt)

**Limits of the emulator:** times that a timer sets are right, such as timeouts. Times that depend on the speed of the processor are only estimates, because every instruction counts as 1 µs. Filling memory, the one case that could be compared, [took about half as long on a real machine](2-operation.md#real-times). The other boards answer at once, unlike the real ones. The SCSI chip model covers only what this program uses. The image memory is plain RAM.
