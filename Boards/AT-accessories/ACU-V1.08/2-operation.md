# What the ACU does

Source marks are explained in the [README](README.md#how-far-to-trust-each-statement). Four-digit messages are explained in [4-firmware.md](4-firmware.md#rs485-messages).

## Start-up

```mermaid
flowchart TD
  A[Reset] --> B[Scan and signal switches to internal<br/>U21 = 00]
  B --> C[Join the RS485 bus as address 32]
  C --> D{Message 6000<br/>from EOS?}
  D -- "no, waits forever" --> D
  D -- yes --> E[Read S1 until 100 readings agree]
  E --> F[Set up each enabled option and<br/>announce it: 72FF 73FF 74FF 75FF 76FF]
  F --> G[Read the inputs every 25 ms<br/>and answer messages]
```

*[F: 26A6, 2EE4–3096; E: `boot_all_on`, `bus_dead`]*

- The EOS board sends 6000 as part of its own start-up. If only the ACU restarts later, it may never get it. *[F: EOS 1E2C, 57EC; I: consequence]*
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

The message goes out only when **all** of this is true: the input changed, or was open at start-up. HT READY was reached. The machine is not in LV mode. Otherwise it waits. *[F: 292E–2964]*

| Situation | Result |
|---|---|
| Cold start with the external unit off | Venting works until the first HT READY, then it is blocked |
| Unit switched on again at HT READY | Unblocked within 0.1 s |
| Unit switched on again while in LV mode, or after HT READY was lost | **EVAC stays blocked** until HT READY in HV mode |

*[E: `vent_lock`, `vent_lock_lv`; EVAC side read from code]*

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
| Two devices ask together | The lowest channel wins |
| The winner stops, the other still asks | External scan **ends**. The other must release and ask again *[F: 347A–348E, 34DC–34FE; E: `esitf_two_channels`]* |
| A device already asks at start-up | It gets the beam at once *[E: `esitf_active_at_boot`]* |
| External scan ends | The EXT_SCAN switch stays set. Only a BCX start (7200) or a restart clears it. The scan board has already gone back to its own scan *[F: 1FC6 is the only place that clears it; I: effect]* |

## PCD: probe current detector (S1-2)

7301 moves the Faraday cup in, 7300 moves it out. The ACU sets one line and reads one line back. *[F: 3194, 32FA; E: `pcd`]*

| Sent | Meaning |
|---|---|
| 7304 | Cup is in, as commanded |
| 7302 | Cup is out |
| 7314 | Cup is in, but the ACU did not command it (moved by hand or by the external control) |
| 73EF | Warning: cup is in although it should be out, or "in" was asked while it was already in by external control |

**There is no timeout.** If the cup never arrives, or never leaves, nothing further is sent. *[E: `pcd_stuck`]*

When PCD and DMASW are both enabled, the DMASW line goes low when the cup arrives and high when it leaves. This probably switches the current meter from specimen to cup. *[F: 335E–3376; I: purpose, from the older JSM-5800 circuit on sheet 73]*

## DMASW: specimen current switch (S1-5)

7601 sets the line high, 7600 low. It starts high. No feedback. *[F: 1A54, 2AE0; E: `dmasw`]*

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
- In line mode the Y position drives the **horizontal** output and the vertical output sweeps, so the axes are exchanged. *[F: 380E–3850]*

**Signal, 7203:** 0 = normal video, 1 and 2 = the two ratemeter inputs. **X-ray input, 7202:** 0 = input 1, 1 = input 2. *[F: 1D6C, 3C98]*

**Calibration.** Position is calculated from two reference spots 280 pixels apart in X and 210 in Y: (319, 239) and (599, 29). Line mode has two settings, for LINE10 and LINE80. *[F: 2C00–2D02, 2056–20FE]*

| Setting | Firmware default H, V (gain) | PC file `ADJUST.INI` |
|---|---|---|
| SPOT1 | 2157, 2112 | 2024, 2013 |
| SPOT2 | 3752, 292 | 3624, 270 |
| LINE10 | 2040, 2127 (1793) | 2038, 2044 (1836) |
| LINE80 | 2040, 2127 (1793) | 2035, 2055 (1856) |

The names 10 and 80 are probably seconds per line. *[I]*

### Two firmware bugs in BCX

- **Positions can wrap around.** Results are not limited to the DAC range of 0 to 4095. With the firmware defaults, a spot below about row 467, or a line in rows 0–3 or 477–479, jumps to the opposite side. With the PC values above, spots stay in range. *[F: 3A66, 37BC; E: `bcx_geometry`; calculated]*
- **Negative horizontal steps go the wrong way.** 7220 and 7222 with −5 add 251. The vertical commands 7221 and 7223 are correct. The PC adjustment program lists only absolute commands for BCX, which would hide this. *[F: 1B74–1B7E, 1C16–1C20, compare 227C–2288; E: `bcx_adjust`; PC]*
