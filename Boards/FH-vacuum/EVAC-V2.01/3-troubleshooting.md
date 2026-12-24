# Troubleshooting

Source marks are explained in the [README](README.md#how-far-to-trust-each-statement).

> **Safety.** The pumps and DP heater run from AC 100 V, and connectors A+1 to A+4 and the LV box carry it. **The LV power box stays live even with the main breaker NB1 off**: it is fed from TM1 *ahead* of NB1 (30 A), and the box's own breaker (also called NB1, 15 A) leaves its input terminals live. So turning NB1 off is **not** enough — to work in the box, **pull the mains plug**, then **discharge C1 (10,000 µF) and C2 (6,800 µF)** and confirm 0 V with a meter. The DP stays hot long after power-off. Do not bypass the cooling water thermostat, and do not force V4 open.

## First look

1. **Read the front panel lamps.**

| EVAC lamp | VENT lamp | Meaning |
|---|---|---|
| Blinking | off | Pumping down. If it never stops, see [Never reaches HT READY](#never-reaches-ht-ready) |
| On | off | Warming up the DP, or HT READY. LED LD2 on the FH board tells them apart |
| off | Blinking, then on after 40 s | Venting. If nobody pressed VENT, it is a class 2 fault |
| **Blinking together** | **Blinking together** | **Class 1 fault. Everything is shut down** |

*[F: 18BE, 19FC–1A18, 605E, 6B14, 66A4]*

2. **Read the FH board LEDs** ([list](1-hardware.md#leds-on-the-board)). CW1, RP1, V5, V8 and LD3 should always be on. With LV, RP2 and VV5 too.
3. **Measure TP3, TP2 and TP1** against G1 or G2. Above TP2 means SET-L is passed, above TP1 means SET-H is passed.
4. **Note when it failed.** The time since power-on often identifies the fault:

| Time | Suspect |
|---|---|
| Under 2 s | Cooling water, RP1, V5, V8, gauge |
| 5 s | A valve reads wrong at rest, or S2-1 or S2-7 is set wrong |
| 6 to 10 s | RP2 or VV5. LaB6 gun-unit reply if S2-3 is ON |
| 10.5 s, just after FT1 lights | 37: S2-2, 4 or 5 ON with no airlock valve on FH11. [Case](#case-the-2022-failed-pump-down) |
| About 12 s, hot start | V2, V3 or VV3 coil |
| About 3 min after VV4 or V7 turns on | VV1 or V4 does not open |
| 7 min after roughing starts | SET-L not reached |
| 30 min | DP never got hot |

## By symptom

### Nothing runs, no valve LEDs

+24V-CTRL is missing. Check in this order:

1. FH9: +5 V on pin 10, +24 V on pins 6 to 8.
2. LED CW1. If off, check water flow and TH1 at FH3 pins 6 and 5.
3. LED LD3. If on but no valves are powered, suspect RY3 or its contact.
4. If CW1 is on and LD3 is off, the firmware has not switched the system on. Both lamps blinking means a latched fault, so [find the code](#reading-the-exact-fault-code).

### V5 and V8 are on, but RP1 and the DP are dead

First press the **RP1 motor-protector reset button on the side of the motor housing** (manual, page 3-7); a tripped protector stops the pump with everything else healthy. Then: FH9 pin 5 should be positive with respect to pin 4. If it is, check relay RY1 in the LV-PS, then fuse F3 (RP1) and F2 (DP). A failed R53 (82 Ω) on the FH board also gives this. **On Filipe's board R53 has a [brown spot](../../../sem-ffy00-photos/fh-r53.jpg), so measure it.** RP1 off gives fault 07. A dead heater gives fault 03 after 30 minutes. *[S: 1, 10, 45]*

### Pump-down waits for a long time with V1 open

Normal for 15 minutes after a cold start. After that:

- LED DP1 off: the DP is not hot. Check F2, heater current and TH2. A good DP heater reads **about 16 Ω** (100 V, 600 W → 16.7 Ω calculated; 16 Ω measured on a JSM-6360; JEOL's parts board lists this 600 W/100 V heater for the JSM-6490/5600, PN 781172900); near-open means it is broken. *[owner reports and a 2024 JSM-6360 paper, via [owners-and-repairs](../../../Research/owners-and-repairs.md#diffusion-pump-heater)]*
- TH2 shorted: the pump is hot, but DP1 never lights. Fault 03. **TH2 is a Matsuo [MQT8K60XD](../../../Research/parts-and-drawings.md#thermostat-th2-and-the-bias-motors) thermostat (still made): it opens at 60 ± 4 °C and closes 8–12 K lower.** The circuit carries only ~5 mA (calculated), so a replacement needs a crossbar (gold) contact rated 1–50 mA; a poor or oxidised contact reads intermittently and can *look* like a hot pump (false fault 02) or a cold one. *[parts-and-drawings]* A web forum reports a DP HEATER FAULT that came back two weeks after a **new original heater** was fitted and was cured only by changing the thermostat, so suspect TH2 even when the heater is known good. *[forum 2041198, via [owners-and-repairs](../../../Research/owners-and-repairs.md#diffusion-pump-heater)]*

### PC says "EVACUATION FAILURE"

**Fault 05: SET-L not reached in 7 minutes.** It then vents.

| Check | Points to |
|---|---|
| TP3 rises, but stops below TP2 | Leak (most often **dust on the chamber-door O-ring** — clean with 99.7 % alcohol, then a thin film of vacuum grease), wet sample, weak RP1, bad oil |
| TP3 stays near 0 V | Gauge or cable shorted |
| V2 and V3 LEDs on, no pumping | Valve stuck, V6 leaking, or a V3 coil that failed since the last start (its LED would still light) |
| Vacuum is good, TP3 is fine, but PL2 is off | VR2 misadjusted or comparator U2 |

**Fault 06: vacuum was good, then fell below SET-L.** Look for a sudden leak, a stopped DP or a V6 leak.

### Never reaches HT READY

The EVAC lamp keeps blinking and **no fault ever appears**. *[E: `f_leak_seth`]*

1. **PL1 off, TP3 slowly rising:** keep waiting. Outgassing or a small leak.
2. **PL1 off, TP3 steady below TP1:** leak, poor DP (oil, heater, water), dirty gauge, or VR1 set too high.
3. **PL1 on, LD2 off for more than 15 s:** the firmware is holding back. HT permission from the LaB6 gun unit is missing (only with S2-3 ON, i.e. a LaB6 gun fitted), or the system is locked (LD1).
4. **LD2 on, but no HT:** check FH2 pins 3 and 2. If TP3 is above 3.75 V, the hardware blocks HT.

**If the machine hangs in EVAC like this, clean the chamber-door O-ring first.** Dust or a few fibres on it is the single most common cause of a stuck-in-EVAC, no-fault pump-down on this machine — one 5600LV had it **12 times in 14 years**. Wipe the ring with 99.7 % alcohol and apply a thin film of vacuum grease before taking anything else apart. (Filipe's own 2022 recording is a **different** symptom — a [fault-37 shutdown](#case-the-2022-failed-pump-down) at ~10.5 s, before any pumping valve opens — so this applies only if the machine now shows the blinking-EVAC, no-fault behaviour, not as an explanation of that video.) *[[owners-and-repairs](../../../Research/owners-and-repairs.md#six-faults-of-a-jsm-5600lv-in-14-years), 2013 JSM-5600LV paper]*

#### A drifted SET-H trimmer (VR1) — check before you turn it

A 2007 Chinese paper on a JSM-5610LV ([full text](https://www.docin.com/p-512465088.html); summarised in [owners-and-repairs](../../../Research/owners-and-repairs.md#other-reports-from-the-web)) describes an **EVAC lamp that blinked without end** while **the trimmer VR1's own LED stayed dark**, cured by turning VR1 **slightly clockwise until that LED lit**; a 2008 mailing-list report has a JEOL engineer adjusting TP1 and TP2. On the FH board that fits SET-H exactly: **VR1 sets the SET-H threshold at TP1, and PL1 is the SET-H lamp** (the "VR1 LED" of the paper). The firmware raises **no fault** if SET-H is never reached — it just stays in EVAC with the lamp blinking (65E8–6676; [finding 4](README.md#key-findings)). So a VR1 that has drifted **too high** makes a genuinely good vacuum sit just under the threshold: TP3 settles below TP1, PL1 never lights, and the EVAC lamp blinks for ever. Nudging VR1 to lower TP1 until PL1 lights is the same cure the paper reports. *[F: 65E8–6676, SET-H at 1-hardware §test points; the paper's board is not named, so the match is inferred. V2.07 is expected to behave the same but is not dumped.]*

**Measure first, so a real leak is not hidden and the setting is not lost:**
1. With the machine pumping and the **DP hot**, measure **TP3** (Pirani), **TP1** (SET-H) and **TP2** (SET-L) against G1/G2. Expected static ranges: TP1 2.34–3.40 V, TP2 1.60–2.66 V ([test points](1-hardware.md#test-points-and-gauge)).
2. **If TP3 has risen and then sits just below TP1** (and TP2 is passed, PL2 on), with no sign of a leak, dirty gauge or a weak/cold DP, SET-H is the suspect: VR1 is set too high.
3. **If TP3 never climbs, or stops well below both**, it is a vacuum problem, not VR1 — do not turn the trimmer; chase the [pump-down fault](#pc-says-evacuation-failure) instead.
4. **Before turning VR1, record its position** (count the turns from one end, or mark the wiper) **and write down TP1**, so the original SET-H can be restored. Turn VR1 only enough to bring TP1 just below the good-vacuum TP3, i.e. until PL1 lights; do not set it so low that a poor vacuum would also pass.

**This is not what Filipe's 2022 video shows.** That video is a **hard class-1 shutdown at ~10.5 s (fault 37)** — LD3/FT1/V5/V8 drop together and VS2 draws no current ([case](#case-the-2022-failed-pump-down)) — the opposite of a VR1 drift, which never shuts down and raises no fault. So VR1 is a *separate* thing to check (useful if the current symptom is an endless-blinking EVAC lamp), not the cause of the 2022 event.

### V4 does not open (fault 27) or VV1 does not open (fault 2D)

Fails about 3 minutes after V7 or VV4 switches on.

1. V7 LED (or VV4 LED) off: coil or cable.
2. LED on: check that the manifold vacuum is good. The piston is moved by vacuum.
3. The valve moves, but its V4 or VV1 LED stays off: position switch or cable. **An unplugged switch looks exactly like a valve that will not open.** *[E: `photo_v4_cable_off`]*
4. The valve does not move: pilot valve, pilot tube, piston seal.

### Fault at 5 to 10 s after someone worked on the machine

- S2-1 and S2-6 both ON: 0A, shutdown at about 10 s. S2-2, 4 or 5 ON without an airlock: 37, just after 10 s.
- S2-1 ON without LV hardware connected: 0D, then 0E.
- S2-7 wrong for the switch type: 0C, then 0E.
- V3 coil connector left off: 0B.

### Vacuum is lost but V4 stays open

See key finding 5. If the vent is very sudden while HT is ready, the firmware may not notice. **Press VENT, or switch the machine off, so that V4 closes.** *[E: `f_drop_sudden`]*

In a test sweep, crossing from TP1 to TP2 in 0.4 s or less was always missed, 0.5 to 0.8 s was sometimes missed, and 1.0 s or more was always caught. Whether the real gauge can fall that fast is unknown.

## Reading the exact fault code

The PC shows only a general message for most class 1 faults. The FH board sends the exact code over RS485.

- **Connect** a USB to RS485 adapter, receive only, to FH6 or FH7: pin 2 to A (D+), pin 3 to B (D−). Pin 1 is labelled GUARD (so V2.01 calls it), but on [sheet 44 it is the board's 0 V](../../../Communication/inter-board-bus/1-wiring.md) — use it as the signal-ground reference, not a floating shield. Swap the pair if you see only garbage. [How to listen safely, and a decoder](../../../Communication/inter-board-bus/5-troubleshooting.md#listen-to-the-bus).
- **Settings:** 9600 baud, 8 data bits, no parity, 1 stop bit.
- **Look for** the bytes `F1 02 64 xx cc`. `xx` is the "Sent" value below without its 64. `cc` makes the bytes from `02` to `cc` add up to 0. V4 failing to open is `F1 02 64 A7 F3`. Frames from the bus master (the FIS CPU) have an extra `00` after `F1`, but EVAC's do not.
- **No traffic at all:** the bus itself may have stopped, for example because the LV board stopped answering. See [the bus](4-firmware.md#rs485-bus).
- The code is sent when the fault happens, and only once unless the PC asks. **Start recording before power-on.**

*[S: 44; F: 7DE2, 82A4–8332, 84B2–8886, 74EA. The frame format was checked in the emulator, not on a real bus]*

If two faults happen together, only the last one is sent.

## Case: the 2022 failed pump-down

> **Not confirmed for Filipe's machine.** Filipe's board runs V2.07. The results here come from V2.01, a dump of another microscope. The match below is strong evidence, not proof, and the switch advice waits for V2.07.

Source: `Debugging/JSM-5600LV-failed-evac.mp4`, 14.7 s, file dated 2022-12-11. *[V]* marks what is seen in it.

![LEDs just before the shutdown, and S2 at 3 s](failed-evac-2022-frame.png)

| Seen *[V]* | After LD3 on | V2.01 in the emulator, S2-1, 5, 7 ON |
|---|---|---|
| LD3 on, then RP1, V5 and V8 within 0.1 s. CW1 was already on | 0 s | 0 s |
| RP2 and VV5 on | 3.7 s | LV box timer, about 3 s |
| FT1 on | 10.06 s | 10.04 s |
| VS2 LED stays off | | VS2 driven at 10.14 s |
| LD3, FT1, V5 and V8 off together | 10.46 s | **fault 37 at 10.45 s** |
| RP1, then RP2 and VV5 off | 10.6 to 11.3 s | |

Clicks on the sound track fit the LEDs: the start, RP2, FT1 and the shutdown.

**Most likely cause: fault 37.** S2-5 is ON, so the firmware opens airlock valve VS2 and stops when no current flows. The code itself is not visible, so this is a match by timing, LEDs and switch setting.

| Other cause | Verdict, if V2.07 acts like V2.01 |
|---|---|
| 0A, S2-1 with S2-6 | Ruled out. S2-6 is OFF in the video, and 0A stops at 10.04 s, at the same moment as FT1 lights |
| Water, RP1, RP2, V5, V8, VV5 | Very unlikely. Their LEDs stay on until the shutdown |
| Wrong S2-7, or a valve on at rest | Ruled out. That stops at 5 s |
| V2, V3, VV3, VV4, leaks, DP | Ruled out. Not reached yet |
| 34, VS1 on when it should be off | Unlikely. Its LED is off |

**It does not depend on vacuum.** No pumping valve LED lights before the stop, so the video says nothing about leaks or the DP.

**FH11 had no plug in the video.** From about 4 s, the right end of the connector left of FH12 is in view, with an open housing and no wires. The board photo shows that this position is FH11. So VS1 and VS2 were not connected, which is what fault 37 needs. *[V; P: FH.jpg]* ([picture](../../../sem-ffy00-fh11-2022.png))

**Done on 2026-12-23:** the close-up shows FH11 still empty and only S2-1 and S2-7 ON. Next, do the [checks on the FH board](../../../sem-ffy00-photos.md#vacuum-board-fh), then try a pump-down. What the V2.07 dump says about changing S2 is in [its own page](../EVAC-V2.07/README.md#does-the-switch-advice-hold).

- **No airlock (likely, from the video):** set S2-5 and S2-6 OFF, leave S2-1 and S2-7 ON. Expect VV4 at 11 s, V1 about 9 s after VV1 opens, and pumping to start after 15 minutes of DP warm-up *[E: `video_17_cold`]*.
- **Airlock fitted:** keep S2-5, set S2-6 OFF, and check the VS2 coil and cable at FH11 pins 5 and 4.

## Fault codes

| Class | What the machine does |
|---|---|
| **1** | HT off, +24V-CTRL off. Valves close (except V8, which opens and vents RP1), RP1, RP2 and DP heater stop. Latched |
| **2** | HT off, then vents by itself. Press EVAC to try again |
| **3** | HT off, V4 closes, waits in DP BACK |
| 4 to 6 | Status or airlock option only |

### Pump-down and utilities

| Code | Class | Sent | PC message | Cause | When | Check |
|---|---|---|---|---|---|---|
| 01 | 1 | 6401 | COOLING WATER FAILURE | Water thermostat open (63BE) | at once | Flow, TH1, FH3 6/5 |
| 02 | 3 | 6402 | DP TEMPERATURE LOW | DP was hot, now cold (67BC) | 0.5 to 1 s | F2, heater, TH2 |
| 03 | 3 | 6403 | DP HEATER FAULT | Not hot in 30 min (67A0) | 30 min | F2, heater, TH2 shorted |
| 04 | 3 | 6403 | DP HEATER FAULT | Did not recover (67FC) | 15 min after 02 | as 03 |
| 05 | 2 | 6404 | EVACUATION FAILURE | No SET-L in 7 min (6642) | PRE EVAC | [see above](#pc-says-evacuation-failure) |
| 06 | 2 | 6404 | EVACUATION FAILURE | Vacuum fell below SET-L (6666) | EVAC | Leak, DP |
| 07 | 1 | 6405 | RP STOPPED | RP1 signal lost (6312) | about 1.6 s | **RP1 motor-protector reset button (on the motor)**, then F3, RP1, A+1, LV-PS RY5, FH16 |
| 08 | 1 | 6405 | RP STOPPED | RP2 signal lost, LV only (6364) | about 8 s (after the LV-box timer) | **RP2 motor-protector reset button (on the motor)**, then F1, RP2, LV box RY2, RY4, RY5, FH17 |
| 09 | 1 | 6489 | Vacuum system trouble | Gauge at 4.96 V or more (667E) | at once | Gauge filament open, FH1 unplugged |
| 40 | 2 | 6409 | ILLEGAL OPERATION | No LaB6 gun-unit reply, S2-3 ON | 10 s | Bus, or set S2-3 OFF |
| 41 | 2 | 6409 | ILLEGAL OPERATION | Host sent 77F1 | any | PC side |

### Self-test and valves, all class 1

All of these show "Vacuum system trouble" on the PC.

| Code | Sent | Cause | Check |
|---|---|---|---|
| 0A | 648A | S2-1 and S2-6 both ON | S2 |
| 0B | 648B | V1, V2, V3, V6 or V7 on at rest, or V5 or V8 off | LEDs, **open V3 coil**, shorted driver U1, U3 |
| 0C | 648C | V4 not closed at rest | V4 stuck open, S2-7, FH3 |
| 0D | 648D | FT1, VV2, VV3 or VV4 on at rest, or VV5 off | LEDs, driver U5, S2-1 |
| 0E | 648E | VV1 not closed at rest | VV1 stuck open, S2-7, FH12 |
| 0F | 648F | VS1 or VS2 on at rest | Airlock option |
| 12 / 13 | 6492 / 6493 | V5 / V8 current lost | Coil, FH13 |
| 14 | 6494 | VV5 signal lost | VV5, LV box, FH12 15/14 |

> **Faults 08 and 14 send you into the LV power box.** Before opening it, follow the box-entry steps in the **Safety** note at the top of this page: pull the mains plug (the box stays live with NB1 off), then discharge C1 (10,000 µF) and C2 (6,800 µF) and check with a meter.

**When these fire (V2.01 emulator, cold start):** 01 and 09 under 1 s; 07, 12 and 13 at ~1.6 s; the self-test group 0B–0F at ~5 s; 08 at ~8 s. The pumping faults come later: 05 after 7 min of PRE EVAC, 31 (VV3) at the start of PRE EVAC (~15 min), 27 (V4) ~3 min into EVAC.

| Valve | Will not close | Will not open | Notes |
|---|---|---|---|
| V1 | 20, sent 64A0 | 21, sent 64A1 | |
| V2 | 22, 64A2 | 23, 64A3 | |
| V3 | 24, 64A4 | 25, 64A5 | Open coil gives 0B or 24, never 25 |
| V4 | 26, 64A6 | 27, 64A7 | After about 3 min. On VENT, no air is let in until V4 is confirmed closed |
| V6 | 28, 64A8 | 29, 64A9 | |
| V7 | 2A, 64AA | 2B, 64AB | |
| VV1 | 2C, 64AC | 2D, 64AD | After about 3 min |
| VV2 | 2E, 64AE | 2F, 64AF | **Open coil gives no fault** |
| VV3 | 30, 64B0 | 31, 64B1 | |
| VV4 | 32, 64B2 | 33, 64B3 | |
| VS1 | 34, 64B4 | 35, 64B5 | Airlock option |
| VS2 | 36, 64B6 | 37, 64B7 | Airlock option |

**These codes test coil current, not movement**, except for V4 and VV1. A valve with a good coil that is mechanically stuck raises no fault. It shows up only as poor vacuum. Simple valves fail on the third bad check, in under half a second.

Airlock option codes: 15 and 16 (class 2, sent 6407), 17 (class 4, 6407), 18 (class 4, 6408), 19 (class 5, 6407), 42 (6407 or 6409).

The PC messages are from software 5.26. **The original JSM-5600 software 4.04 uses the same numbers and headings.** *[D 4.04: 54C3B3, 4E8081]* Only the turbo pump messages are missing there.

## Faults the firmware cannot see

| Failure | What happens |
|---|---|
| Vacuum stuck between SET-L and SET-H | Waits forever |
| Very fast vacuum loss | V4 stays open |
| V1, V2, V3, V6 or V7 mechanically stuck | Only poor vacuum, or V4 failing for V7 |
| Open VV2 coil | LV pressure wrong, no fault |
| DP thermostat unplugged | Reads hot. Warm-up is skipped and V4 can open over a cold DP |
| FT1 heater burnt out | Only its relay coil is monitored |
| RP1 running but pumping badly | Fault 05 at best |

## Restarting after a class 1 fault

Fix the cause first. The firmware restarts everything, including the self-test.

- Both lamps must be blinking together for the panel restart to work.
- Hold **EVAC and VENT together for about 3 s**, or press **RESET** (S3 on the FH board). *[F: 10E6, 79FA, 7A6C; E: `f_restart`]*
- If the DP has cooled below its thermostat, the 15 minute wait applies again.
