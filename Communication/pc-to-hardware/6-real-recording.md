# A recording from a real JSM-5600

**The only real data about this link so far.** Someone else connected software 5.26 to their JSM-5600 through Linux and published the recordings: [github.com/CyantusLYX/jsm5600-reverse-eng](https://github.com/CyantusLYX/jsm5600-reverse-eng), February 2026. [About the source](../../Research/software.md#2-linux-connected-to-a-real-jsm-5600).

**It is not Filipe's microscope.** Its FIS has program **V1.21**, older than both versions that we know. The boards behind it are unknown. Marked **M** on these pages.

## What it settles

| Our statement | In the recording |
|---|---|
| The [start-up list](listings/start-up-5.26.txt), made in an emulator | **Confirmed.** 349 of its 356 commands appear, in the same order. The other 7: three searches of other addresses, one different setting, and the three questions to EVAC, [see below](#why-nothing-reacted) |
| After power-on the first `02` fails with sense key 6, code 29 | Confirmed |
| FIS before V3.14 answers `CC 81` with the size of the table | Confirmed. V1.21 has 128 values (`80`), V1.32 142, V3.14 152 |
| Single reads: change mark, register, value with the **high** byte first. They leave the change mark alone | Confirmed. The mark stayed 1 through 15 reads, until the first `D0` |
| `D0`: change mark, register, value with the **low** byte first. Reading clears the mark | Confirmed. Each new vacuum state carried the mark exactly once |
| A missing version is asked 16 times | Confirmed. About 3.8 s for each board here, because this link is slower |
| **5.26 starts without an error on an old FIS and controls nothing** | **Confirmed,** next section |

## Why nothing reacted

HT, vent, evacuate and kV were all answered "good", and nothing happened.

**The cause is the old FIS.** 5.26 packs every board message in `FA`, which V1.32 does not know. V1.21 behaves the same: *[M]*

- 396 `FA` commands were answered in 5 ms or less, also those with [flag 1](1-links.md#the-flag). A FIS that knows `FA` has to wait for the report of the board first.
- The focus value was the same before and after the start, although the start sets the focus.
- No board except FIS gave a version, although the vacuum state changed later. So the bus was running, and the questions never reached it.

That V1.21 needs `C0` like V1.32 is likely, but not shown. *[I]*

**The authors blame something else:** their replacement driver did not pass on the sense data of the first `02`, so the program did not ask EVAC for its state (`63 FF`, `65 FF`, `64 FF`). That fault was real, but it cannot stop the pumps:

- The three messages are only questions. EVAC pumps without them. *[F, E: EVAC V2.01]*
- They are packed in `FA` too, so this FIS would have lost them anyway.

**Their later version unpacks `FA` and sends the content as a SCSI command of its own.** That does not work either. Both FIS versions that we have answer "good" and put nothing on the bus. *[E: V1.32, E 3.14]*

## Times

| What | Real *[M]* | Remark |
|---|---|---|
| Short command, inside FIS and the SCSI bus | 1 to 2 ms | |
| `D0` with 128 values | 3 ms, rarely up to 70 ms | |
| 64 KB brightness table | 71 ms, about 0.9 MB/s | A stored picture should take a similar time for each block *[I]* |
| **`C2 00`, scan mode** | **150 ms** | FIS answers only then |
| From one command to the next | 84 ms | Caused by their network connection, not by the microscope *[I]* |
| Complete start | 60 s, of which 31 s are the versions of missing boards | |
| Vacuum state 2, PRE EVAC, until state 3, EVAC | **96 s** | Our simulation needs 14 s. The fault limit in EVAC V2.01 is 7 min |
| State 3, EVAC | More than 125 s | HT READY was not reached before the recording ended |

State 5, VENT, lasted 109 s before that. This is how long the column stood vented, not a pumping time. No PC command was sent in these minutes, so the changes came from the front panel or from EVAC itself.

## What stays unclear

- **The end.** The last 28 `D0` commands failed within 1.2 s, then the recording stops. The reason is not given. JEOL's program should stop asking after the first failure. *[D: SEMMGR32 406B59]*
- **State 0 at the start.** EVAC reports it while it starts or is locked. The recording does not show which.
- **Message contents.** The recordings show only the length of each `FA`, not the bytes.
- **Everything behind FIS:** bus traffic, real F9 rates, HT.
