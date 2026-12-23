# How the FIS CPU V3.14 works

For Filipe's NP board. Marks are explained in the [README](README.md#how-far-to-trust-each-statement).

```
PC  <--SCSI-->  FIS CPU  <--RS485-->  EOS, HT, AUTO, EVAC, LV and options
                   |
               image memory (same board)
```

FIS makes few decisions about the microscope. It passes commands from the PC to the boards, collects what they report, and lets the PC read it.

## Start-up

All in the routine at F0175:

1. Processor and SCSI chip. The STATUS switch is read here, and only here, as the SCSI address. *[F: F217D]*
2. Switch S1 sets the [machine model](1-hardware.md#switch-s1). *[F: F003F]*
3. The image part. **The program waits here until port 150 bit 7 is 1**, with no time limit. *[F: F5053; E: `np_not_ready`]*
4. The list of required boards, then the bus.
5. The main loop: one bus message, then the PC, then the timed jobs.

From switching on to a running bus takes about 7.5 s in the emulator. *[E: `bus_start`]*

## Starting the bus

FIS (address 20) asks each board in turn. All bytes are at 9600 baud, 8N1.

| Step | FIS sends | Answer |
|---|---|---|
| 1 | `FA` (reset) | none |
| 2 | `FB 21` | `21` from AUTO |
| 3 | `FB 22` | `22` from EOS |
| 4 | `FB 24` | `24` from HT |
| 5 | `FB 25` | `25` from EVAC |
| 6 | `FB 21` to `FB 7F`, looking for optional boards | from those present |
| 7 | `FB FD`, `20`, then every address found | each board repeats its own |
| 8 | `FE`, then the first turn is given | |

- **If a board in steps 2 to 5 does not answer, FIS goes back to step 1**, forever. *[F: F0011; E: `missing_*`]*
- Then the right to send passes from the highest address down to 20 and starts again. One round with five boards takes about 28 ms. *[E: `bus_start`]*
- With S1 set to a model of the JSM-5900 family, only AUTO is required. *[E: `machine_types`]*

### Restart after a fault

*[F: FA94E; E: `restart_order`, timing from the same run]*

1. FIS gives the silent board its turn 10 times, every 17 ms.
2. **Short log-in, 10 times,** about 0.9 s in total: `FA`, `20`, then each known address, then `FE`.
3. **Full search**, steps 1 to 8 above, until it succeeds.

| Event | What happens | Scenario |
|---|---|---|
| A board falls silent | Full search after about 1 s | `optional_dies` |
| It answers again | Bus runs again about 1.9 s later | `back_again`, `cable_out` |
| An optional board stays silent after it was found | No bus until it returns, or until FIS is reset | `optional_dies`, `optional_returns` |
| A contact opens for 0.3 s | Short stop, then it goes on by itself | `cable_out` |
| One board refuses a message (`F9`) | FIS repeats it at its next turn. The other boards get it twice | `refused_message` |
| **All boards refuse at the same time** | **The message is lost.** FIS sees only a damaged byte and goes on | `refused_message` |

## Commands from the PC

| | `C0` | `FA` |
|---|---|---|
| Used by software 5.26 | no | **yes** *[D]* |
| "Good" means | The message is in the queue | The same, or that a board reported the value, if the wait flag is set |
| Queue full | Status 2, key 9, code 81 | the same |
| Panel off (`77E0`) starts the PC timer | yes | **no** |

*[F: F3487, F29C7; E: `queue_full`, `pc_silent`]*

**The wait flag.** Byte 1 of the `FA` data can ask FIS to hold the answer until a board reports the value. If no report comes within 1 s, the PC gets status 2, key 9, **code 82**. *[E: `fa_wait`]* The [exact rule](4-firmware.md#fa-send-to-the-boards) and the [PC side](../../../Communication/pc-to-hardware/1-links.md#the-flag) are described elsewhere.

About 42 short messages fit into the queue. The PC still gets answers to other commands when it is full. *[E: `queue_full`]*

## Values from the boards

Boards report new values as bus messages. FIS keeps them in 152 [registers](4-firmware.md#registers), each with a mark for "new".

- `D0` reads all registers and removes the marks. Software 5.26 does this all the time. *[D]*
- `02` only asks whether something is new. Status 2 means yes. The first answer after a FIS reset is key 6, code 29 ("restarted"). *[E: `polling`]*

### After a restart of FIS alone

**Do not trust the displayed values after FIS alone was reset, especially HT.** FIS keeps nothing without power, so every register starts at 0, "off". The boards report a value when it changes, not because FIS came back. In a simulation of the whole microscope HT was still **on** 40 s after FIS returned, while FIS told the PC **off**. *[E: [fis_restarts](../../../Communication/virtual-microscope/listings/fis_restarts.txt)]*

- Switch HT off with the key switch, then restart the whole microscope.
- The same happens for a short loss of the NP board's supply or a pulse on its reset inputs NM5, NM8 and NM13. *[I]*

## When the PC is silent

FIS counts the PC as present **only if it sends command `02`**. `D0` does not count. *[F: F2743, F4C5E, F4C88; E: `pump_down_poll_type`, `panel_poll_type`]*

| Situation | PC polls with 02 | PC polls with D0 only, or is off |
|---|---|---|
| EVAC asks to start the pump-down (`4280`). **Only with DIP switch S2-3 on FH ON, and Filipe's is OFF** | FIS sets register FB. The PC must answer `4201` | **FIS answers `4201` itself after 0.5 s** |
| Front panel was switched off with `C0` | Stays off | FIS switches it on (`77E1`) 2.5 to 5 s after the last 02 |
| Front panel was switched off with `FA` | Stays off | **Stays off** |
| HT is on | Stays on | **Stays on.** FIS sends nothing |

**For Filipe's machine with software 5.26:**

- **The EVAC button works whether or not the software runs, and FIS has no part in it.** With S2-3 OFF, EVAC does not ask. One second after the button it starts by itself. *[E]*
- With S2-3 ON, EVAC sent `4280` and FIS answered `4201` 0.5 s later, also with 5.26 running, because 5.26 sends only `D0`. *[E]*
- With the panel switched off (`77E0`) the button did nothing. *[E]*

*[These three: tried in the [virtual microscope](../../../Communication/virtual-microscope/README.md) with JEOL's PC programs, V3.14 and EVAC V2.01. Filipe's EVAC is V2.07, whose dump is incomplete.]*

- If the PC crashes after it switched the front panel off, the EVAC and VENT buttons stay without effect until something sends `77E1`. Restarting the software or the microscope should do that. *[I]*
- **Switch HT off by hand after a PC crash.**

## Images

- **Scan format:** command C2 selects one of 17 modes. FIS writes port 218 (format) and port 216 (timing). Timing differs for 50 and 60 Hz, which arrives as bus message 57. *[F: F583D; E: `scan_modes`]* [Table](4-firmware.md#scan-modes)
- **EMP mode** (register 25, message `77D4`) changes the timing of modes 0 and 1. *[E: `scan_modes`]*
- **Photo of a frozen picture:** the PC selects mode 6, 7 or 8. FIS leaves the image memory frozen, and the stored picture is read out to the photo recorder. A frozen Scan 1 picture cannot be photographed this way. *[D: SEM32 10018D9D, 1001A3D2; F: F3712]*
- **Freeze:** FIS waits for the end-of-frame interrupt, then marks register D0. *[F: F05E9]*
- **Photo:** port 160 starts the printer, port 150 bit 0 shows that it is busy. The new command C1 captures after a set number of frames. *[F: FA2A4]* All details are in [taking pictures](7-image-path.md).
- **Picture transfer:** E8 reads the image memory, EA writes it. *[E: `images`]*
- **Photo text** (kV, magnification, scale bar, number, title) is drawn by FIS with the font in [U70](../U70/README.md). *[F: F5DB8]*

The line tables that turn the scan format into memory addresses are in [U33/U34](../U33/README.md) and [U35/U36](../U35/README.md). The program does not control the inputs MD0 to MD2 of those tables directly. They come from the logic chip U32. *[S: 51]* See [the logic chips](8-image-logic.md).

## The JSM-5900 family

With S1 set to 5900, 5901 or 5950 the program talks to a different column controller through the parallel connector NM12 (ports 300, 304, 306). About 40 routines are only for this. *[F: F1B9A, F096C]* **They are not used on a JSM-5600.** They are listed in [5-routines.md](5-routines.md).
