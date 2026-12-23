# What replacement software would need

A summary for someone who wants to write new software. **To start, use the step by step guide [own software](../../Communication/pc-to-hardware/5-own-software.md)**, with tested programs. This page lists what JEOL's software does, so that nothing is forgotten. The commands themselves are documented separately in the [PC to microscope pages](../../Communication/pc-to-hardware/README.md) and in the [FIS V1.32 pages](../../Boards/NM-image-processor/FIS-V1.32/4-firmware.md), which are for terminus' machine.

## The link

- SCSI through ASPI, one device that calls itself `JEOL`. On a modern system the same commands can be sent with a SCSI pass-through driver. *[I]*
- Everything goes to the FIS processor: on the NP board in Filipe's machine (V3.14, accepts the commands of 5.26), on the NM board in terminus' (V1.32). It forwards messages to the other boards.
- The picture is a separate video signal to a capture card. *[schematic sheet 48]*

## How the software sends

`SEM32.DLL` picks the SCSI command from the message. *[SEM32 10021AEE]*

| Message | SCSI command |
|---|---|
| To a board on the internal bus | FA, 10 bytes. Data = 4 header bytes, then the bus message. Length in bytes 7 and 8 |
| Header starts with 80 | C1, data without the header |
| Scan mode and similar (first byte 00–02, 10) | C2 |
| Image and photo functions (03–0A) | C3, with 2 subtracted from the first byte |
| Write a port of FIS (0D) | DD |

**Errors:** if the answer is "check condition" with key 9 and code 81 (bus buffer full) or 82 (no reply from the board), it waits 100 ms and tries again. With any other code it tries again at once. The limit is 8 tries in total. Any other bad status, such as "busy" (8), ends it at once without another try. Each SCSI command may take 5 s. After that the function fails, and most callers ignore it.

## How it reads

`SEMMGR32.EXE` sends **D0** every 10 ms and gets the whole register table, 4 bytes per register: changed flag, number, value with the low byte first. *[SEMMGR32 40113E, 4057AF]* D1 is used in addition only on the JSM-5900 family. The register names are in the [FIS pages](../../Boards/NM-image-processor/FIS-V1.32/4-firmware.md#registers).

## Status over the network

`SEMMGR32.EXE` accepts up to 20 connections on TCP port 22301. For every change it sends 12 bytes, high byte first: *[SEMMGR32 40A3B0, 40A9F4]*

| Bytes | Contents |
|---|---|
| 0–1 | Length, always 12 |
| 2–5 | `STAT` |
| 6–7 | Register number |
| 8–11 | Value |

**This is the easiest way to log a working microscope without touching the JEOL software.** Tried with the simulated microscope: `HT ON` and 20 kV arrived as register 10 = 1 and register 11 = 20000. It sends only changes, so read the starting values with the network control below. *[E: virtual-sem]* It listens on all network connections of the PC, so keep the PC off the open network or block the port.

## Control over the network

**A JEOL server on the same disc takes about 60 commands, for HT, lenses, detectors, vacuum mode, stage and saving pictures, while the JEOL programs keep running.** It works with 5.26 in the simulation. [How to use it, with a client program](11-network-control.md). **Try this before you write your own software:** the JEOL programs keep doing the safety and start-up work in the next table.

## What the new software must also do

The boards do not do these things by themselves. The JEOL software does. **Order of the start-up:** [the list with about 330 commands](../../Communication/pc-to-hardware/3-running.md#start-up-of-pc-software-526).

| Task | Where it is now |
|---|---|
| Switch HT off above 150 µA load current | `SEMMGR32.EXE` and main window |
| Allow HT ON only when the vacuum is Ready | Main window |
| Switch HT off at exit | Main window |
| Send model, mains frequency, step sizes, backscatter, LV and alignment values at every start | `SEM32.DLL` |
| Look up gun bias, stigmator and focus alignment for the kV and working distance | `SEM32.DLL` with the tables of this microscope |
| Forward panel keys and light its LEDs | `OKB.EXE` |
| Move the motor stage | `MS.EXE` |
| Convert spot number to lens value | `SEM32.DLL`, [table](7-controls-and-commands.md#spot-size) |
| Correct focus and image shift after a kV change | `SEM32.DLL` with `afcalin.ini` and `adjust.ini` |
| Get a picture only after "end of picture" (register D0) | Main window. Not in Scan 1 |

The HT board switches off by itself when EVAC takes HT READY away. **No board notices that the PC is gone.**

## Other useful points

- `SEM32.DLL` can be called by other programs. JEOL's service tools do this. It is the shortest way to add a function next to the JEOL software. *[I]*
- For unknown messages it has raw functions: `RS485Int`, `RS485Long`, `RS485Dlong`, `ReadIOByte`, `WriteIOByte`.
- Saved pictures have a text file next to them with the microscope settings, in lines that start with `$CM_` or `$$SM_`. [Order of the lines](6-eds-reports-album.md#the-text-file-next-to-every-picture).
- The programs are 32-bit, for Windows 98 to XP. ASPI is the main obstacle on newer Windows. *[I]*
