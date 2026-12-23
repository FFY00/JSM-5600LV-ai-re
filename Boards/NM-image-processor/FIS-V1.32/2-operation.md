# How the FIS CPU works

> **This page is about terminus' NM board (PP02181-4) with V1.32.** Filipe's machine has no NM board. Its FIS CPU is V3.14 on the NP board, see [FIS V3.14](../../NP-image-memory/FIS-V3.14/README.md).

```
PC  <--SCSI-->  FIS CPU (NM)  <--RS485-->  EOS, HT, AUTO, EVAC, LV and options
                    |
                image memory (NP)
```

FIS makes few decisions about the microscope. It passes commands from the PC to the boards, collects what the boards report, and lets the PC read it.

## Start-up

1. Processor, SCSI chip (reads the SCSI address), timers and bus driver are set up. *[F: F23C7, F26E9, F89AB]*
2. The image board is set up. **The program waits here until port 150 bit 7 is 1**, with no time limit. *[F: F1FF8, F6131]*
3. The main loop starts: handle one bus message, serve the PC, check the printer, then the timed jobs. *[F: F2196]*
4. The bus starts in the background.

## Starting the bus

FIS (address 20) asks each board in turn and waits for its answer. All bytes are at 9600 baud, 8N1.

| Step | FIS sends | Answer |
|---|---|---|
| 1 | `FA` (reset) | none |
| 2 | `FB 22` | `22` from EOS |
| 3 | `FB 24` | `24` from HT |
| 4 | `FB 21` | `21` from AUTO |
| 5 | `FB 25` | `25` from EVAC |
| 6 | `FB 21` to `FB 7F`, looking for optional boards | from those present |
| 7 | `FB FD`, `20`, then every address found | each board repeats its own |
| 8 | `FE`, then the first turn is given | |

- **If a board in steps 2 to 5 does not answer, FIS goes back to step 1**, and does so forever. *[F: F1FD3; E: `missing_*`]*
- After that, the right to send passes from the highest address down to 20 and starts again. With five boards one round takes about 28 ms. *[E: `bus_start`]*
- A board switched on later is not noticed until the next search. *[E: `optional_late`]*

**Restart after a fault.** FIS uses two forms, in this order: *[F: F8046; E: `restart_order`]*

1. **Short log-in, up to 9 times:** `FA`, `20`, then each known address, answered by its board, then `FE`. There is no `FB` and no `FD`. This takes about 1 s in total.
2. **Full search**, steps 1 to 8 above, repeated until it succeeds.

A board that was reset in the meantime cannot join a short log-in, because it first waits for `FB` or `FD`. It comes back only with the full search. *[F: F83DA, for boards that run the same bus code]* The very first start after a reset of FIS is always a full search.

| Event | What happens | Scenario |
|---|---|---|
| A board falls silent | New search after about 1 s | `optional_dies` |
| It answers again | Bus runs again about 1.7 s later | `back_again` |
| An optional board stays silent after it was found | No bus until it comes back or FIS is reset. After a reset it runs without that board | `optional_dies` |
| A board loses power in the middle of a message | The same: new search | `dies_talking` |
| One damaged message | All boards refuse it, short restart, then it is sent again | `damaged_frame` |

## Commands from the PC

The PC puts a bus message into SCSI command C0. FIS places it in a queue and sends it when it has its turn. Every board hears every message. The answer to the PC means only "queued", not "done". *[F: F3723, F7F4A]*

If the queue is full, the PC gets status 8 (busy). *[E: `queue_full`]*

## Values from the boards

Boards report new values as bus messages. FIS stores them in a table of 142 registers. Most are marked as new at every report, even with the same value. 27 of them, for example the gun and gun alignment values, are marked only if the value differs from before. *[F: F0000; [list](5-routines.md)]*

The PC works like this:

1. It repeats command 02. Status 0 means nothing new, status 2 means a board reported something.
2. It then reads all registers with command D0. This also removes the marks.

*[E: `polling`]* The first command 02 after a reset always returns status 2 with code 29, "power on". The PC can use that to notice that FIS restarted.

## Who lets the pump-down start

**This matters only if DIP switch S2-3 on the vacuum board FH is ON.** With S2-3 OFF, EVAC does not ask and starts the pump-down itself, whatever the PC does. *[E: EVAC V2.01 in the [virtual microscope](../../../Communication/virtual-microscope/README.md); [switches](../../FH-vacuum/EVAC-V2.01/1-hardware.md)]*

With S2-3 ON, EVAC asks for permission with message `4280` when the EVAC switch is pressed. FIS handles it in one of two ways:

| Does the PC send command 02? | What FIS does |
|---|---|
| No, for 0.5 s | Sends `4201` itself, and the pump-down starts |
| Yes | Sets register FB and leaves the answer to the PC |

*[F: F0BBF, F0C0B; E: `evac_no_pc`, `evac_with_pc`]*

**Only command 02 counts.** A PC that reads the values with D0 alone is treated like no PC: FIS answers `4201` after 0.5 s. *[F: F0C0B; E: the same run with D0 instead of 02]*

**So, with S2-3 ON, the EVAC switch does nothing if a PC program sends 02 but does not answer the request.** With the PC off, or with a program that sends only D0, the switch works. *[I, from the above]*

## The front panel

The PC can switch the front panel off with `77E0`. FIS then checks that the PC is alive. If a period of about 2.5 s passes without command 02, FIS sends `77E1`, which switches the panel on again. *[F: F1FA3, F0C35; E: `pc_stops`, `pc_polls_once`]*

## Images

- **Scan format:** command C2 selects one of 14 modes. FIS writes port 218 (format) and port 216 (timing). Six of the timing values change with the 50/60 Hz setting, which arrives as bus message 57. *[F: F68DA; E: `scan_modes`]* See the [table](4-firmware.md#scan-modes).
- **Freeze:** FIS waits for the end-of-frame interrupt, then marks register D0. *[F: F26A6, F67A1]*
- **Picture transfer:** the PC reads the image memory with command E8 and writes it with EA. *[E: `images`]* How to do this from your own program: [guide](../../NP-image-memory/FIS-V3.14/7-image-path.md) and [differences](4-firmware.md#scsi-commands).
- **Photo text:** kV, magnification, scale bar, number, title and date are drawn into the text memory by FIS from the register values. *[F: F6CB3]* The characters are in [ROM U66](../../NP-image-memory/U66).
- **Photo:** port 160 starts the printer. FIS watches port 150 bit 0 and reports it as register C1. *[F: F3D53, F3D66]*

## Compared with a real JSM-5600

**Another owner recorded the SCSI traffic of a real JSM-5600 with an older FIS, V1.21.** Its answers have the same pattern as V1.32 in the emulator. This is the first check of these pages against real hardware. Source: [github.com/CyantusLYX/jsm5600-reverse-eng](https://github.com/CyantusLYX/jsm5600-reverse-eng), recording of 2026-02-01, and [our summary](../../../Research/software.md#2-linux-connected-to-a-real-jsm-5600).

| Command | V1.21, real | V1.32, emulator | V3.14, emulator |
|---|---|---|---|
| First `02` after power-on | Status 2, key 6, code 29 | the same | the same |
| `12`, first 16 bytes | `03 00 00 00 1F 00 00 00 JEOL` | the same | the same |
| `CC 80`, size of the register table | `02 00 00 80`: 512 bytes, 128 registers | `02 38 00 8E`: 568, 142 | `02 60 00 98`: 608, 152 |
| `CC 81` | The same bytes again | The same bytes again | `00 00 15 E0`: model 5600 |
| A register that no board has reported | `00 00 00 00` | the same | `00`, number, `00 00` |
| A reported register, here the working distance | `00 38 00 C9` | the same form | the same form |
| `DE 00` | `FIS     Ver1.21` | `FIS     Ver1.32` | `FIS     Ver3.14` |
| `DE 01` to `DE 08` | All zero | Zero until the boards were asked | the same |
| `FA` | "Good", without effect | the same | Sends to the boards |

*[Real: the recording and its report. Emulator: E: `fa_on_old_fis`, `newer_commands`]*

- **A register that reads `00 00 00 00` was never reported.** With V1.21 and V1.32 this separates "off" from "not known".
- **The bus between the boards was running there.** Values such as the working distance and the vacuum state arrived.

### Why nothing worked on that machine

Its owner looks for the cause in the lost power-on message. **The larger cause is FA:** software 5.26 sends all board messages with it, and V1.21 answers "good" and drops them, like V1.32. The version requests are lost in the same way, which fits the zeros of `DE`. *[tested for V1.32]* For V1.21 the recording shows it: every `FA` was answered within 5 ms, also those that ask FIS to wait for a board. [Details](../../../Communication/pc-to-hardware/6-real-recording.md#why-nothing-reacted)

Later versions of that project take the data out of FA and send it as if it were a SCSI command. **That cannot work either.** Data such as `03 01 00 02 4B 01` then reads as command 03, "reason for status 2". *[E: `fa_on_old_fis`]*

**What does reach the boards is C0,** with the message and one `00` as data:

| | Command | Data |
|---|---|---|
| 5.26 sends | `FA 00 00 00 00 00 00 00 06 00` | `03 01 00 02` `4B 01` |
| An old FIS needs | `C0 00 00 00 03 00` | `4B 01` `00` |

*[E: `fa_on_old_fis`]* So a program between 5.26 and the SCSI card could translate. Nobody has tried it. C0 has no wait flag, so the translator would have to watch the registers itself. **Vent, pump-down and HT commands would then really be carried out.** Try harmless ones first, such as the scan speed above.

### Real times

| Step | Real, V1.21 | Calculated, V1.32 | Emulator, V1.32 |
|---|---|---|---|
| `E0`, 64 KB to FIS | 70 ms, always | 0.8 ms and the transfer | transfer not modelled |
| `C2 00` with mode 1, which erases the memory | 150 ms | **152 ms** | 283 ms |
| `C2 00` with mode 4 | | 380 ms | 706 ms |
| `D0`, 512 bytes | about 3 ms | 1.9 ms and the transfer | 1.8 ms |
| First command after power-on | | 289 ms | 800 ms |
| One instruction of ordinary code | | 0.83 µs on average | 1 µs |

- **The calculated times count the clocks of every instruction** from NEC's tables, with the wait states and the memory refresh that this program sets, at 9.83 MHz. The one time that can be compared agrees within 2%. *[C: [clocks.py](tools/clocks.py); [sources](../../../Research/fis-and-imaging.md#the-v50-processor)]* They are lower limits.
- **So the emulator is about right for ordinary code, and about half as fast as the real board when it fills memory.**
- **The real SCSI connection carries about 0.9 MB/s to FIS,** or a little more, because the time includes the Linux program. A 1280 × 960 picture should take about 1.3 s to read. *[C; reading was not recorded]* The limit is the processor, which moves [one byte at a time](../../../Research/fis-and-imaging.md#scsi-speed). *[I]*
- More from the same recording: [start-up list and times](../../../Communication/pc-to-hardware/6-real-recording.md).
