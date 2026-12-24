# Firmware reference

For anyone continuing the reverse engineering. Addresses are ROM addresses in `Output/Firmware/terminus/FH/EVAC-FH-U16-V2.01-PS00009.bin`. Listings are in [listings/](listings/).

## Processor

| Item | Value |
|---|---|
| MCU | Hitachi H8/338, H8/300 core, mode 3 ([hardware manual](https://resources.ampheo.com/static/datasheets/renesas-electronics-corporation/hd6473378cq10.pdf)) |
| ROM, RAM, registers | 0000–BFFF, F780–FF7F, FF88–FFFF. Code ends near 89A2 |
| Clock | 19.6608 MHz oscillator, 9.8304 MHz internal |
| Free-running timer | 100 ms tick, handler 074E |
| TMR0, TMR1 | 25.1 ms and 10.1 ms counts, handlers 03E6 and 058A |
| Serial, ADC | 847A receive, 805C transmit, 7A96 ADC |

## Routines

| Address | Purpose |
|---|---|
| 07B8 | Main program |
| 0946, 09EC | Port and RAM setup |
| 0B9E, 5F54 | Self-test, valve check at rest |
| 0D6E | FT1 on before pump-down |
| 0E80 | Reads DIP switches |
| 0F10 | Front panel switches |
| 150A, 15E8, 16A4 | EVAC, VENT, HV or LV request |
| 18BE | Lamps |
| 1AA6, 1D54, 1E34, 1F60 | HV: evacuate, vent, unlock, lock |
| 2108, 2332, 2416, 2536 | LV: evacuate, vent, unlock, lock |
| 200C, 25E2 | LV to HV, HV to LV |
| 26E0–383C, 3AB6–4330 | States 1 to 8, states 9 to 16 |
| 448C, 4708–4D64 | Airlock option |
| 51A0, 5248, 55D4, 567C | V4 closed, V4 open, VV1 closed, VV1 open |
| 5E52, 5E7E, 5EAA, 5EEC | System off, system on, HT off, HT ready |
| 605E | 100 ms counters |
| 621C | Safety monitor, every 0.5 s |
| 63BE, 6312, 6364, 6400, 66A4 | Water, RP1, RP2, vacuum level, DP temperature |
| 6B14, 74EA | Fault handling, fault sending |
| 6C74, 7146, 7D9C | Receive messages, send status, send word |

## Complete routine map

The table above names the main routines. This section accounts for the rest, so that no routine in the 48 KB is left unexplained. Addresses and fault codes are read from the listing (proven); roles are taken from each routine's callers, callees and the variables and ports it touches, and are inferred where they rest on that alone. This map is what the [V2.07 missing half](../EVAC-V2.07/README.md) is reconstructed against.

**Reset and start-up.** 0162/02A4 reset sub-steps; 0172 clears the variable area, calling the fill helpers 01D2 and 01DE; 02AA part of the setup; 0920 the start-up wrapper that calls port setup (0946) and RAM setup (09EC).

**Maths.** 0264 a divide/BCD helper, called by the lamp routine (191C–19E8) to make display digits.

**Request entries** (each decodes one command and calls its handler; reached from the panel/bus dispatch, so with no direct caller): 1136 → EVAC (150A), 11B8 → VENT (15E8), 139A → HV/LV (16A4, reads LV mode F824), 143A → ALS/airlock (reads stage type F846). 123A, 7B52 and the like are **readback samplers**: each selects a P3 chip-select group (CS2, CS3 …) and debounces one input into a counter (F7FD, F845 …).

**Lamp value builders.** 17B6 and 1844 compute the two request-lamp states (EVAC and VENT) from the system-on and counter variables; called from the lamp driver (6E10–6E5C) and the request code.

**Jump-table stubs.** 1F1E–1F48 and 24F4–251E are 6-byte dispatch stubs for the compiled switch in the HV and LV sequence code: each is one case that jumps into a step routine.

**State-step engines.** 32E2 (the largest routine, 632 B), 3B6E, 401C and 4178 are the generic step drivers shared by the state handlers: they read the step (F81B), the go/done flags (F816/F817), the lock (F826) and the DIP (F838), arm the 10 ms timer (048C) with the next callback, and set the timer-busy flag (F83A). 32E2 is the core used by the HV states; 3B6E/401C/4178 are the LV and airlock variants.

**Airlock (ALS) sequence.** 485C evacuate, 4920 vent, 4A12 unlock/off, with sub-steps 4AB0, 4B5C and 4C8E; reached from the airlock-option dispatch (08B2/08C2/08CC). They step through F818/F819/F81C/F81D and arm the 10 ms timer.

**Per-step timeout faults.** When a step's timer runs out, one of these raises the fault (all class 1). This is the table the V2.07 missing half must reproduce:

| Routine | Fault | Routine | Fault | Routine | Fault |
|---|---|---|---|---|---|
| 4E10 | 20 | 5088 | 24 | 5984 | 32 |
| 4EBA | 21 | 5114 | 25 | 5A10 | 33 |
| 4F6A | 22 | 534A | 28 | 5AFE | 34 |
| 4FF6 | 23 | 53D6 | 29 | 5B8C | 35 |
| 5462 | 2A | 54EE | 2B | 5724 | 2E |
| 586C | 30 | 58F8 | **31 (VV3)** | 57C0 | 2F |

Faults 26 and 27 (V4) are set inside the V4 checks at 5216/52BE, and 2C and 2D (VV1) inside the VV1 checks at 564A/56F2, which the main table already names (51A0, 55D4).

**Safety-monitor and self-test checks** (called from the 0.5 s monitor 621C and the self-test 0B9E): 52F0 raises fault 12 (V5 current, debounce F7B4), 557A fault 13 (V8, F7B6), 5A9C fault 14 (F7B8); 5D36 is the stage/airlock evaluator, reading stage type F846 and S2-2 (F838 bit 1) to decide whether the airlock applies.

**HT and the gun unit.** 6ADE is the HT-ready / permission gate (F821, F849), which calls HT-off (5EAA) when permission drops. When S2-3 is ON (a LaB6 gun fitted) that permission is believed to come from the LaB6 gun unit over the bus (inferred); with S2-3 OFF the gate is not used.

**Status and message senders.** 711C sends the periodic status and fault (7146, 74EA); 7762 sends the DIP/switch word; 7724 sends the version record (EF25) via 7FE6; 778E and 77E4 are tick-counter callbacks (F828, F82A).

**Gauge and vacuum.** 7898 averages the Pirani ADC samples into the F780–F7A0 ring and the averaged reading (F82C); 79CC evaluates the DP/vacuum state (F83B).

**Mode and input callbacks.** 7B02 evaluates the stage type and mode (F820/F824/F846/F847); 7AD6 clears a fault-retry flag (F847) from the fault path (6BEA).

**Serial ring buffers.** 7BD6 advances the transmit buffer (F85F/F862); 7C26 advances the receive read index (F8AC/F8AD); 7C5A parses a received frame out of F885; 7E9E enqueues a message to transmit (via 7EF6); 7EF6 manages the transmit queue (F84E/F862). These sit under the receive (847A) and transmit (805C) interrupt handlers described below.

**The transmit queue is not interrupt-safe (same hazard as the EOS board).** 7EF6 (its ring-buffer write is at 7F60) updates the shared queue — buffer F84E, write index F862 — without masking interrupts, and it is reached from two kinds of context: the main loop's status and command senders (through 7D9C), and the per-state software-timer callbacks, which run *in interrupt context* when a timer fires (see [Timers and interrupts](#timers-and-interrupts)). The [emulator test](tools/send_race_test.py) ([result](listings/send-queue-race.txt)) shows those interrupt-context sends happen during a **vent** (TMR0 handler 03E6, callbacks at 15CE and 1678) and during an **LV-mode switch** (1726 and 1760); a plain pump-down, cold or hot, makes none. And every main-loop pass through 7EF6 runs with interrupts enabled (the I bit clear, confirmed for all of the instructions executed there). So if a timer fires while the main loop is partway through 7EF6, the callback re-enters the queue and corrupts the write index — the same fault the EOS board shows, after which the board transmits stale or meaningless frames until a reset. The window is only a few dozen instructions per enqueue, so it is rare: in simulation about 580 000 timer interrupts during the vent and LV-mode runs never landed inside it (`IRQ_in_enq` 0). If it ever does happen, it corrupts only the bus traffic; the vacuum control reads none of this queue, so the valves keep sequencing and the vent or pump-down still finishes — EVAC just reports nonsense on the bus until it is reset. A fix would mask interrupts around the 7EF6 critical section (as the EOS fix does). *[E: [`send_race_test`](tools/send_race_test.py); F: 7EF6, 7D9C, 03E6 callbacks]*

**But EVAC cannot get *stuck* at a length byte `FF`, the way the HT and EOS boards can.** This is the dangerous end of the same fault, and the bus thread asked whether EVAC can reach it by itself. The ring keeps one length byte, then the message (7F60 stores the length `Al` at `F84E[F862]`, then the data bytes; the transmit interrupt 805C reads the length back at 82CC — `mf860 = F84E[mf85f] + 2` — to set how many bytes to send). If a race leaves the read index pointing at a byte `FF`, the board reads a length of 255 and sends `F1 00` for ever: the read index never moves on and the whole bus stops, so HT OFF from the PC can no longer get through. On the HT board that happens only when a real `FF` byte is already sitting in the ring — a filament slider at 255, a load current at 255, or an open-filament report (`61FF`); with no `FF` in the ring, HT always recovered (its `ht_stuck.py`). **EVAC never puts an `FF` byte in the ring.** It sends no free-running analogue value; every frame is a small enumerated code — a vacuum state (`63xx`), a fault number (`64xx`), a mode or accept/refuse word (`4402`/`4404`/`42xx`/`43xx`), an airlock or SET-H code, the DIP word (`65xx`, 7 bits), the VV2 words (`7104 00xx`), or the fixed 8-byte version frame (`F1 08 EF 25 02 00 01 99 05 20 23`, assembled at 7FE6). [`frame_ff_scan.py`](tools/frame_ff_scan.py) ([result](listings/frame-ff-scan.txt)) builds all **219** frames EVAC can send and computes each one's bytes and checksum: **not one byte is `FF`.** The highest data byte is `0xEF` (the version frame's `EF25` header); the highest in the short control frames is `0x84` (VV2 "moved by EVAC") and the highest checksum `0xBA`. The bus thread's whole-system test (b49530a) confirms that the lengths which **fully stop the bus and block HT OFF are `FF` and `FE`**, and EVAC enqueues neither — so **EVAC cannot cause that stall by itself.**

**But a race on EVAC is not always a quick re-sync.** The ring is only 16 bytes (the read index wraps at `0x10`; the send count is `ring[read] + 2`, loaded at 82CC), so any length `≡ 15 (mod 16)` — `0F`, `1F`, … `EF`, `FF` — walks the read index right back to where it started, and the board keeps re-reading the same bad byte. `0xEF` is exactly such a value, and it is a data byte of the version frame (`F1 08 EF 25 02 00 01 99 05 20 23`). In the bus thread's whole-system test, with 13 wrong lengths planted by hand (78 tries), HT OFF worked within 0.6 s every time (the bus never fully stopped), but in 34 tries EVAC was still spraying wrong messages 16–45 s later rather than re-syncing. So the race's worst case on EVAC is a **self-sustaining burst of wrong frames for tens of seconds** — not one short frame, though never the `FF`/`FE` full stall that blocks HT OFF. *[E: [`frame_ff_scan`](tools/frame_ff_scan.py), the method of [`ht_stuck.py`](../../BJ-high-voltage/HT-V1.21/tools/ht_stuck.py), bus-thread whole-system sim b49530a; F: 7F60, 82CC (16-byte ring), 7FE6 (`EF` in the version frame)]*

**V2.07.** The transmit interrupt 805C that drains the ring sits at `0x805C`, where A10 = 0, so it is in the **readable** half of Filipe's dump and is the same drain. The enqueue (7EF6/7F60) and every message sender (7D9C, 7E9E, 7FE6) sit in the `0x7xxx` region where A10 = 1, the **missing** half, so V2.07's enqueue is not byte-verified here. But the frame set is fixed by the bus protocol — V2.07 must speak the same language to the same master — and that language carries no free-running value, so V2.07 is expected to be in the same "no `FF` in the ring" state and equally unable to stall by itself. *[I: A10 map of the V2.07 dump; the frame set is protocol-fixed, the enqueue code itself is not readable in V2.07]*

**A valve, pump or heater write cannot be lost to an interrupt.** The ACU board has a different timing fault — an interrupt moves an external bus-address latch while the main program writes an output, so the output lands at the wrong address. EVAC has nothing like it: its outputs are plain H8 port bits (P1DR FFB2, P2DR FFB3 bits 0-5, P8DR FFBF, P9DR FFC1), not an addressed latch, and every valve/pump/heater write is a **single atomic `bset`/`bclr` instruction** (for example VV3 is `bclr #2,@P2DR` at 2C26), which the processor runs as one uninterruptible read-modify-write — an interrupt cannot occur in the middle of it. No interrupt writes any of those bits: the [output-write test](tools/output_write_test.py) ([result](listings/output-write-race.txt)) counts 0 valve/pump writes in interrupt context across every scenario (while the main program makes 150-370 of them each). The one output-port read-modify-write that *is* shared with an interrupt is `P2DR = (P2DR & 0x3F) | 0x40` — set/clear **bit 6 only**, the RS485 driver enable — done by the main loop (7E46-7E4C) and the transmit interrupt (805C); both keep bits 0-5, so a collision there (never caught in simulation) could at worst drop one driver-enable toggle, a single RS485 frame that the next transmit re-asserts, never a valve. And the control loop re-drives the valve state every pass, so an output is in any case written again on the next cycle. *[E: [`output_write_test`](tools/output_write_test.py); F: 2C26, 7E46, 805C]*

## Timers and interrupts

The firmware keeps time with three hardware timers, each raising one compare-match interrupt that drives one software-timer slot. A slot is four RAM words: a running counter, a limit, a repeat count, and the address of a callback to run when it fires.

| Hardware timer | Tick | Interrupt vector | Handler | Slot (counter, limit, count, callback) | Armed by |
|---|---|---|---|---|---|
| TMR0 (8-bit) | 25.1 ms | CMI0A | 03E6 | F7DE, F7E0, F7E2, F7E4 | `start_timer_25ms` at 02E6 |
| TMR1 (8-bit) | 10.1 ms | CMI1A | 058A | F7E6, F7E8, F7EA, F7EC | `start_timer_10ms` at 048C |
| FRT (16-bit) | 100 ms | OCIA | 074E | F7EE, F7F0, F7F2, F7F4 | 05F4 (config from 09D0) |

Each handler decrements its counter, and on reaching the limit calls the stored callback through a pointer (`*F7E4`, `*F7EC`, `*F7F4`). So a routine starts a timer by loading the callback address into R6 and calling the arm routine; the callback then runs in interrupt context when the time is up. The per-state callbacks (76xx–78xx, e.g. 7812, 7840, 7870, 77B6, 5C1A) reach their slots this way, which is why they have no direct caller in the listing.

The 10 ms timer (TMR1 / 048C) is the main scheduler tick: almost every state routine in 26E0–4330 arms it with its own callback. The 25 ms timer (02E6) and the 100 ms free-running timer carry the slower counters (the 100 ms counters at 605E, and the 0.5 s safety sweep at 621C).

## Routines present but never called in this image

These are reached by nothing in the listing (no call and no stored pointer). They are accounted for, not gaps:

| Address | What it is |
|---|---|
| 036C, 0512, 06D2 | A second set of timer-channel setup routines, one per channel (TMR0, TMR1, FRT). The build configures the channels through 0450/05F4/064A instead, so these variants are unused |
| 7E80 | An empty routine: it only returns |

Everything else in the ROM up to ~89A2 is reached from the reset vector (015E), the interrupt vectors, or a stored timer callback.

6840 and 69C2 (tables 897A–89A1) have no callers and are probably unused.

## Main variables

| RAM | Meaning |
|---|---|
| F81A, F81B, F817 | State, step, state finished |
| F838 | DIP switches, 1 = ON. Bits 0 to 4 = S2-1 to S2-5, bit 6 = S2-7 |
| F83E, F83D | S2-6 and S2-8, 1 = ON |
| F820 | Vacuum: 0 below SET-L, 1 between, 2 above SET-H |
| F821 | HT: 0 no, 1 ready, 2 was ready and fell |
| F81E, F81F | DP temperature state, DP ready |
| F832, F833 | Fault class, fault code |
| F834–F836 | Valve retry class, code, count |
| F804, F806, F808 | 100 ms counts: warm-up, DP recovery, PRE EVAC |
| F822, F823, F824 | System on, vent requested, LV mode |
| F826 | Lock state |
| F82F | Averaged gauge reading |
| F849, F84A | LaB6 gun-unit HT permission and reply (S2-3 ON) |
| F816 | Go: set to 1 to start a request, cleared when taken |
| F83A | Timer busy: 1 while a software timer is armed, 0 when it has fired |

Everything below was read from the code in this round. The serial block is taken straight from the interrupt handlers (proven); the single flags are named from how they are set and tested, and are marked inferred.

### Serial driver (RS485)

The token-bus driver uses two ring buffers and a small state, serviced by the receive handler at 847A and the transmit handler at 805C.

| RAM | Meaning |
|---|---|
| F864[] | Transmit buffer (bytes to send) |
| F85F, F861 | Transmit write index, and its saved start (F85F := F861 to rewind a frame) |
| F860 | Transmit read index into F864 |
| F862 | Transmit tail index; F85F ≤ F862 means nothing to send |
| F863 | Transmit retry/timeout count |
| F85E | Transmit active: 1 while a frame is going out |
| F885[] | Receive buffer; the receive handler stores `RDR0` into F885[F8A5] |
| F8A5 | Receive write index |
| F8AC, F8AD | Receive read index, and the frame-start index |
| F8A7 | Running checksum of the frame being received |
| F8A8 | Receive byte count (limit ~0x5F) |
| F8A9 | Node address of the current frame (0x20 = the master) |
| F8AA | Byte countdown while sending, byte count while receiving |
| F8AB | Current bus control byte: F0 token, FC/FA frame markers, F3 keep-alive |
| F8AE | Keep-alive/frame counter, wraps at 10 |
| F884 | Frame-ready flag, FF = idle |

*[Proven: these are read and written only in the 847A, 805C, 6C74 and 7146 serial routines. The control-byte values match [the bus protocol](../../../Communication/inter-board-bus/README.md).]*

### Counters

| RAM | Meaning |
|---|---|
| F803 | Lamp blink phase, used as `(F803 / 5) & 1` by the lamp routine 18BE |
| F825 | Sub-sequence counter, used as `F825 / 3` |
| F80C, F80E | 16-bit time counters (F80E is compared against 300) |
| F828, F7B0 | A 0–20 index and its saved copy |
| F829, F82A, F82B | Tick counters incremented by the three timer callbacks (77B6, 7812, …) |

### Plant inputs

| RAM | Meaning |
|---|---|
| F840 | Airlock contact: 1 = closed (P3.3 low), read only when an airlock switch is enabled |
| F846 | Stage type, values 0 to 4, set from a bus message in the 6F90–7090 handler |

### Sequencing flags *[inferred from set/test sites]*

Small flags that step the request and transition routines. Named from context, not proven.

| RAM | Where | Likely meaning |
|---|---|---|
| F814, F815 | 150A request handler | request pending / request accepted |
| F818, F819, F81D | 0D–0E pump-down | pump-down sub-steps (F81D counts up) |
| F81C | 1B, 45 transitions | HV/LV phase, values 2 and 3 |
| F827, F839, F841 | 08, 0F panel/edge | one-shot edge flags |
| F7FA | 13 request | transition phase, values 0 to 2 |
| F7F6, F7F7 | 18BE lamps | lamp sub-state |

### Timing constants

| Rule | Value | Address |
|---|---|---|
| Warm-up minimum | 9000 × 0.1 s | 6718 |
| DP not hot | 18000 × 0.1 s | 67AA |
| DP recovery | 9000 × 0.1 s | 674C, 6808 |
| PRE EVAC limit | 4200 × 0.1 s | 6642 |
| V4 and VV1 retries | 360, about 0.5 s apart | 5212, 52BA, 5646, 56EE |
| Gauge open | FE of FF | 667E |

## Why the fast vacuum loss is missed

Fault 06 needs F821 = 2 ("was ready and fell"). That value is set only when a 0.5 s sample sees the vacuum *between* the set points (6564–657E). If it falls straight through, F820 goes from 2 to 0 while F821 stays 1. Then neither the fault test at 6666 nor the state logic reacts.

## RS485 bus

The full reference for all boards is [the bus between the boards](../../../Communication/inter-board-bus/README.md).

9600 baud, 8N1. The bus passes a token using control bytes from F0 up.

| Address | Board | Source |
|---|---|---|
| 20 | **FIS CPU (NM), the bus master** | FIS V1.32 analysis. EVAC's code only shows that 20 is the master (7E44, 8382) |
| 21 | AUTO (CD) | [bus](../../../Communication/inter-board-bus/README.md); FIS V1.32 expects 21 after 24, and the bus search answers `FB 21` from AUTO |
| 22 | EOS (CD) | its version reply is EF22 |
| 24 | HT (BJ) | its version reply is EF24 |
| 25 | EVAC (FH) | 07C0, version reply EF25 |
| 31 | LV (FP) | its version reply is EF31 |
| 32 | OPTION | [bus](../../../Communication/inter-board-bus/README.md); answers in the bus search. EVAC sends it no message |

**Data frame:** `F1`, length, data, checksum. Length to checksum add up to 0. After a good frame EVAC takes the data, after a bad one it answers `F9`.

- **Frames from FIS have an extra `00` between `F1` and the length** *(FIS V1.32 analysis)*. EVAC skips it, because it ignores zero bytes before the length. It is not part of the checksum. *[F: 84FC; E: a version request gets the same answer with and without the `00`]*
- **Frames from EVAC have no `00` there.** For example `F1 02 63 00 9B`. *[F: 82AC–8328; E]*
- An extra `00` comes before each frame, because EVAC uses such bytes for timing. *[E: [simulated bus](../../../Communication/inter-board-bus/2-protocol.md#extra-bytes)]*

**The master needs its boards.** According to the FIS V1.32 analysis, FIS starts the bus only after 22, 24, 21 and 25 have answered, in that order. If an optional board such as LV (31) was found once and then stops answering, the whole bus stops until that board returns or FIS is reset. *[F: FIS F8046, F83DA; E: [`optional_dies`](../../../Communication/inter-board-bus/listings/scenarios.txt)]* EVAC itself keeps pumping without the bus, unless S2-3 is ON.

**A brief bus hiccup is not an EVAC fault.** In the bus thread's simulation, a board that switches its RS485 driver off about 80 µs late can make the next board miss its turn; the token recovers on its own after about 0.2 s (seen 6 times in 1600 s of simulation; the real rate is unknown). So an occasional dropped or late reply on the bus, with everything working again a fraction of a second later, points at this timing margin rather than at the EVAC board. See the [bus timing notes](../../../Communication/inter-board-bus/2-protocol.md). *[E: bus-thread simulation]*

| Received by EVAC | Meaning |
|---|---|
| 40F4 / 40F2 | HT permitted / not (S2-3 ON) |
| 4201, 4301 | EVAC, VENT |
| 4400 / 4401 | HV / LV |
| 4501, 4601 | Airlock commands |
| 42F4, 43F4, 44F4, 45F4, 46F4 | LaB6 gun unit confirms a request (S2-3 ON) |
| 63FF, 64FF, 65FF, 6F25 | Ask for status, fault, DIP switches, version |
| 7400 / 7401 | Allow / inhibit vent |
| 77E0 / 77E1 | Front panel off / on |
| 77F1, 77F2 | Force fault 41 or 42, airlock step |
| 7104, 7185 | From FP: close or open VV2 |

| Sent by EVAC | Meaning |
|---|---|
| 6300 | Starting or locked |
| 6301, 6302, 6303 | DP BACK, PRE EVAC, EVAC |
| 6304, 6305 | HT READY, VENT |
| 64xx | Fault, see [fault codes](3-troubleshooting.md#fault-codes). 6400 = none |
| 6406 | Vent refused |
| 4402 / 4404 | HV / LV. Sent at the start of a change and as the answer to 63FF. **A repeated or blocked request can get the opposite word**, see below |
| 4204, 4304 / 4202, 4302 | EVAC, VENT accepted / refused |
| 6306 | Vacuum good, but the airlock contact is open. Stage type 1 only *[F: 71C6, 7B3A]* |
| 6700–6703 | Airlock status |
| 7104 0004 / 0002 | VV2 closed / open, after a request from FP *[F: 6C30, 6C54]* |
| 7104 0084 / 0082 | VV2 closed / open, moved by EVAC itself *[F: 5764, 5808]*. **FP ignores these two** ([details](../../../Communication/inter-board-bus/4-versions.md#messages)) |
| 7731 / 7730 | SET-H passed / not (S2-3 ON) |

**4402 and 4404 do not always give the real mode:**

| Request | State | Answer | Mode afterwards |
|---|---|---|---|
| LV | HV | 4404 | changes to LV |
| LV | already LV | **4402** | stays LV |
| HV | LV | 4402 | changes to HV |
| HV | already HV | **4404** | stays HV |
| LV / HV | blocked by F83F | 4402 / 4404 | unchanged |

The LV board believes these words, so a repeated request can leave the two boards in different modes. *[F: 16FC–17A2]*

## FP board (LV control)

This is a summary. The board has its own documentation in [Boards/FP-low-vacuum/LV-V1.04](../../FP-low-vacuum/LV-V1.04/README.md), with the listing.

Board PK02213, U9, same processor family, firmware V1.04, sheets 59–60.

- Reads chamber gauge PI4 and drives the VV6 needle valve motor (TA7272 driver, AD7528 DAC, position potentiometer).
- Starts on 4404 and stops on 4402 from EVAC. Also listens to 6303 to 6305.
- At its lowest pressure setting it sends 7104 with parameter 1, and EVAC closes VV2. Parameter 0 opens it.
- EVAC never checks that FP is present. **A dead FP board does not stop pump-down.** It leaves the LV pressure uncontrolled, and can stop the RS485 bus ([see above](#rs485-bus)). *[E: `lvmode` reaches HT READY in LV mode with no FP on the bus; I: effect on pressure]*

## PC messages

Taken from `_Jsm5000.exe` in `Software/JSM-5610LV-software/5610E_Ver526/sem.z`. Message table at 5D5AEE. Codes 80 and above become one general message at 4B6318. Software 4.04 does the same: table at 54C3B3 for codes 1 to 0A, the general message at 4E8081. To extract the program again, use [`isz_extract.py`](../../../Tools/README.md#unpack-an-installshield-archive).

## Running the tools

Run from a scratch folder. Nothing is written next to the firmware.

```bash
gcc -O2 -shared -fPIC -o evac_board.so "Output/Boards/FH-vacuum/EVAC-V2.01/tools/evac_board.c" -lm
```

```bash
python3 -B "Output/Boards/FH-vacuum/EVAC-V2.01/tools/evac_sim.py" "Output/Firmware/terminus/FH/EVAC-FH-U16-V2.01-PS00009.bin" ./evac_board.so photo_cold
```

Without a scenario name it runs all 57 in under a minute. The gauge, pump and piston behaviour is in `evac_board.c`. Put measured values there to make the timing realistic.

| Script | Use |
|---|---|
| `evac_board.c`, `evac_sim.py` | Model of the EVAC board and vacuum system, and the scenarios |
| `vacuum_loss_sweep.py` | Speed of vacuum loss that is missed |

The disassembler, the pseudo-C tool and the emulator core are generic and live in [`Output/Tools`](../../../Tools/README.md). `evac_board.c` includes the core from there by relative path.
