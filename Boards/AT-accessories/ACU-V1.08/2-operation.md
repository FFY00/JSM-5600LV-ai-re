# What the ACU does

Source marks are explained in the [README](README.md#how-far-to-trust-each-statement). For connecting equipment see [5-interfaces.md](5-interfaces.md). Four-digit messages are explained in [4-firmware.md](4-firmware.md#rs485-messages).

## Start-up

```mermaid
flowchart TD
  A[Reset] --> B[Scan and signal switches to internal<br/>U21 = 00]
  B --> C[Join the RS485 bus as address 32]
  C --> D{Message 6000 from EOS?<br/>Sent at each kV change}
  D -- "no, waits forever" --> D
  D -- yes --> E[Read S1 until 100 readings agree]
  E --> F[Set up each enabled option and<br/>announce it: 72FF 73FF 74FF 75FF 76FF]
  F --> G[Read the inputs every 25 ms<br/>and answer messages]
```

*[F: 26A6, 2EE4–3096; E: `boot_all_on`, `bus_dead`]*

- **The ACU starts when the kV is set for the first time, not at power-on.** EOS sends 6000 only when it gets a kV command. The PC program sends one near the end of its start-up. Until then the ACU throws all messages away and watches no input: no vent interlock, no external scan, and HT READY contacts that mean nothing (next point). *[F: EOS V1.34 1DBC, 1E50; E: `real_bus`; [start-up list](../../../Communication/pc-to-hardware/listings/start-up-5.26.txt), line 331]*
- **⚠ Until that first 6000, the HT READY contacts can be closed although HT is not ready.** Latch U24 drives relays RY1 and RY2 directly and has no reset input. The program writes it for the first time after 6000. *[S: 63; F: 2F2E, 30E4, 3142; E: `ht_relays_before_start`]*
  - After power-on their position is a matter of chance. *[I]*
  - If the ACU is reset with the power on, for example by START, they keep their last position. If that was "ready", it stays until the next kV command. *[S: 62, 63; F]*
  - The Faraday cup output and the DMASW line (U20) behave the same way. *[S: 63; F: 2F2E; E]*
- **If the machine is already at HT READY when the PC program starts, the ACU does not learn it.** The PC asks for the vacuum state before it sends the kV, and EVAC reports only changes. Once the kV has been sent, the HT READY contacts are open and stay open, and venting is not blocked, until EVAC reports HT READY again. *[E: `real_bus`]*
- **PC software 4.04 asks for the ACU's version before it sends the kV,** so after a cold start it gets no answer from a healthy board. Version 5.26 asks after it. *[[start-up 4.04](../../../Communication/pc-to-hardware/listings/start-up-4.04.txt), lines 15 and 342; [5.26](../../../Communication/pc-to-hardware/listings/start-up-5.26.txt), lines 331 and 353]*
- If only the ACU restarts later, it stays dead until the next kV change. A second 6000 does nothing to a running ACU. *[E: `real_bus`, `start_message_again`]*
- **The PC software reads the announcements only once,** when its main window starts, about 5 s after the kV. 73FF makes the PCD button and menu active, and with all five sent "Setup Ext Scan" is active too, most likely by 75FF. A later announcement leaves them grey until the software is restarted. No setting in the PC is needed. *[PC: 5.26 run against a [simulated microscope](../../../Software/tools/virtual-sem/README.md); I: 75FF]*
- **If FIS restarts alone, the ACU does not announce its options again.** FIS then probably no longer knows them, and only a restart of both brings them back: power off and on, or START if the [reset cable](../README.md#reset) is fitted. *[E: `real_bus`; I: FIS]*
- S1 is read only during the start. *[E: `switch_changed_while_running`]*
- Setting up takes 7 ms with one option, and about 0.13 s with all five, because the message queue is small. *[E: `before_and_during_start`]*
- **Outputs of options that are switched OFF are never written.** U20 and U24 then keep whatever they had at power-on, so do not connect anything to an option whose switch is OFF. *[F: 309C, 30E4, 2D30; I: random state at power-on]*

## VSITF: vent interlock (S1-3)

Two jobs, both for an external analyser that must be protected from air or high voltage. *[I: purpose]*

**1. Tell the external unit that HT is ready.** On message 6304 from EVAC, relays RY1 and RY2 close. Any other EVAC state opens them. In LV mode they are not closed, even at HT READY. If LV mode is selected while they are closed, they stay closed until EVAC reports its next state. *[F: 3C1A; E: `vent_lock`, `vent_lock_lv`]*

**2. Tell EVAC whether venting is allowed.**

| VENT LOCK inputs | Sent to EVAC | Effect |
|---|---|---|
| Both pulled to 0 V | 7400 | Vent allowed |
| One or both open | 7401 | VENT refused with message 6406. HV/LV switching refused. Airlock operations refused |

*[F: 337A–33AA, 2944–295A; EVAC V2.01 1622–1686, 16FC, 17D2, 1860]*

The message goes out only when **all** of this is true: the input changed, or the ACU has not yet sent its state since its start. HT READY was reached. The machine is not in LV mode. Otherwise it waits. *[F: 292E–2964]*

| Situation | Result |
|---|---|
| Cold start with the external unit off | Venting works until the first HT READY, then it is blocked |
| Unit switched on again at HT READY | Unblocked within 0.1 s |
| Unit switched on again while in LV mode, or after HT READY was lost | **EVAC stays blocked** until HT READY in HV mode |
| EVAC restarts alone while the lock is set | **EVAC is no longer blocked, and the ACU does not send 7401 again,** not even at the next HT READY. Venting is possible although the unit is locked |

*[E: `vent_lock`, `vent_lock_lv`, `evac_restarts_alone`, and with the real EVAC V2.01 `real_bus`]* All 1,296 orders of four events were tested. *[E: `vent_all_orders`]*

## ESITF: external scan (S1-4)

Three connectors, CH1 to CH3, on the ES board. The manual describes the feature on p. 2-34. *[M; S: 74, 75]*

**A device takes the beam by pulling its EXT SCAN ENA line low (TTL).** *[M; F: 347A–34D8; E: `esitf`]*

1. The ACU reports the port state (7520 plus one bit per channel).
2. It selects that channel, sets EXT_SCAN, and asks the EOS board for external scan (5A01).
3. EOS answers 5A04. The ACU reports "external scan on" (7504).
4. When the line goes high it sends 5A00, EOS answers 5A02, and the ACU reports 7502.

The PC can do the same: 7501 on, 7500 off, 7510 to 7512 select the channel.

| Case | What happens |
|---|---|
| PC asks for external scan, but no device pulls its line low | Refused with 75EF *[F: 2A66–2ABE; E: `esitf_from_pc`]* |
| A device lets go for only about 0.1 s | It may get no beam although it asks again. [Pause at least 0.5 s](5-interfaces.md#external-scan) *[E: `real_bus`]* |
| Two devices ask together | The lowest channel wins |
| The winner stops, the other still asks | External scan **ends**. The other must release and ask again *[F: 347A–348E, 34DC–34FE; E: `esitf_two_channels`]* |
| A device already asks at start-up | It gets the beam at once *[E: `esitf_active_at_boot`]* |
| **The scan mode or focus aid is changed at the microscope** (4Bxx, 4A00, 4A01) | **EOS ends external scan without a message.** The ACU, and so the PC, still show it as on. 7501, or letting go and asking again, repairs it *[E: EOS V1.23 and V1.34; `real_bus`]* |
| EOS does not answer 5A01 | The ACU's own switch is already on external. It does not ask again *[E: `esitf_no_answer_from_eos`]* |
| The PC sends 7500 while a device asks | The device loses the beam and does not get it back by itself *[E: `pc_and_device`]* |
| The PC selects another channel (751x) during external scan | The switch follows at once *[E: `pc_and_device`]* |
| External scan ends | The EXT_SCAN switch stays set. Only a BCX start (7200) or a restart clears it. The scan board has already gone back to its own scan *[F: 1FC6 is the only place that clears it; I: effect]* |

## PCD: probe current detector (S1-2)

7301 moves the Faraday cup in, 7300 moves it out. The ACU sets one line and reads one line back. *[F: 3194, 32FA; E: `pcd`]*

| Sent | Meaning |
|---|---|
| 7304 | Cup is in, as commanded. Also sent at once if "in" is asked again, even before the cup has arrived |
| 7302 | Cup is out |
| 7314 | Cup is in, but the ACU did not command it (moved by hand or by the external control) |
| 73EF | Warning: cup is in although it should be out, or "in" was asked while it was already in by external control |

The rules hold for all orders of up to four commands and movements. *[E: `pcd_all_orders`]*

**There is no timeout.** If the cup never arrives, or never leaves, nothing further is sent. *[E: `pcd_stuck`]*

When PCD and DMASW are both enabled, the DMASW line goes low when the cup arrives and high when it leaves. This probably connects the current meter while the cup is in. *[F: 335E–3376; I]* On the older JSM-5800 the choice between cup and holder is made by two other relays, RY1 and RY2, which follow the cup. *[S: 73]*

## DMASW: specimen current switch (S1-5)

7601 sets the line high, 7600 low. It starts high. No feedback. *[F: 1A54, 2AE0; E: `dmasw`]* Low probably leads the holder to the meter, high to ground. [Why](5-interfaces.md#current-meter-switch-at19) *[I]*

## BCX: X-ray and beam position (S1-1)

For an X-ray analyser connected by BNC: X-ray pulses for dot maps, ratemeter signals for line profiles, and control of the beam position and scan area. *[S: 64, 67; I: use]*

**Start and stop.** 7200 with 1 asks EOS for external scan (5A01) and sets the ACU to use its own DACs. 7200 with 0 stops. The answer is 7200 with 4 (on) or 2 (off). *[F: 1FA4, 27D4–2840; E: `bcx_modes`]*

**Beam mode, message 7201:**

| Value | Mode | Horizontal gain | Horizontal offset | Vertical gain | Vertical offset |
|---|---|---|---|---|---|
| 0 | Line | 0 | from Y start | line gain | line offset |
| 1 | Spot | 0 | from X start | 0 | from Y start |
| 2 | Area | 3400 × width / 640 | from X centre | 3800 × height / 480 | from Y centre |

*[F: 1E44, 37BC, 3A66, 3558; E: `bcx_geometry`]*

- The area is given in screen pixels, 640 × 480: 9900 and 9901 are X start and end, 9A00 and 9A01 are Y start and end. *[F: 2394, 23D2]*
- In line mode the Y position drives the **horizontal** output and the vertical output sweeps. This is right: the automatic line scan (5901) makes the CH board exchange the two axes, so the line on the specimen is horizontal, at the chosen Y. *[F: 380E–3850; S: 37, CROSS; E: EOS]*
- BCX and ESITF share the scan switch. The one that asks last gets it, and the other is not told. *[E: `bcx_and_esitf`]*

**Signal, 7203:** 0 = normal video, 1 and 2 = the two ratemeter inputs. **X-ray input, 7202:** 0 = input 1, 1 = input 2. *[F: 1D6C, 3C98]*

**Calibration.** Position is calculated from two reference spots 280 pixels apart in X and 210 in Y: (319, 239) and (599, 29). Line mode has two settings, for LINE10 and LINE80. *[F: 2C00–2D02, 2056–20FE]*

| Setting | Firmware default H, V (gain) | PC software 5.26, as delivered | Filipe's file, 2000 to 2002 |
|---|---|---|---|
| SPOT1 | 2157, 2112 | 2024, 2013 | 2020, 2127 |
| SPOT2 | 3752, 292 | 3624, 270 | 3562, 285 |
| LINE10 | 2040, 2127 (1793) | 2038, 2044 (1836) | 2020, 2105 (1760) |
| LINE80 | 2040, 2127 (1793) | 2035, 2055 (1856) | 1948, 2118 (1779) |

The PC uses LINE10 with scan mode 0C and LINE80 with 0D. EOS then makes the 10 s and the 80 s scan, so the names most likely mean seconds. *[PC: SEM32 100048CC; E: EOS; I: names]*

**Filipe's file has its own values, although the machine has no AT board.** They were already on the original floppy disk, so they are probably factory values and not a sign that a board was once fitted. *[I]*

The PC sends the SPOT and LINE values when it loads them. A bad value cannot stop the program: with two equal points every spot lands on that point. *[E: `bcx_equal_points`]*

### Two firmware bugs in BCX

- **Positions can wrap around.** Results are not limited to the DAC range of 0 to 4095. With the firmware defaults a spot in rows 468 to 479, or a line in rows 0–3 or 477–479, jumps to the opposite side. With Filipe's values a spot in rows 464 to 479 does. With the delivered PC values all spots stay in range. *[F: 3A66, 37BC; E: `bcx_wrap`, `bcx_geometry`]*
- **Negative horizontal steps go the wrong way.** 7220 and 7222 with −5 add 251. The vertical commands 7221 and 7223 are correct. The PC adjustment program lists only absolute commands for BCX, which would hide this. *[F: 1B74–1B7E, 1C16–1C20, compare 227C–2288; E: `bcx_adjust`; PC]*
