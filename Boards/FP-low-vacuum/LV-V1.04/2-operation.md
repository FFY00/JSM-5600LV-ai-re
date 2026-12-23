# How the LV board works

Marks are explained in the [README](README.md#how-far-to-trust-each-statement).

## Start-up: finding the needle

The board does not move the needle to an end stop. It works out where the needle already is, so the motor will not jump when it is connected.

1. Motor disconnected, LD1 on. *[F: 1EFA]*
2. The position target counts up from 0, one step every 0.137 s, while the board watches the motor amplifier. *[F: 2F06]*
3. When the amplifier output is near zero, the target equals the real position. The search stops.
4. Motor connected, LD1 off. The position is sent as 7186. *[F: 1FD6–202A]*

| Needle | Time to LD1 off |
|---|---|
| Position 40 | 6 s |
| Position 200 | 28 s |
| **No match in the whole sweep** | **35.6 s, then target 0: the needle is driven to its lowest position** |

*[E: `start`, `start_high`, `start_between`, `start_no_match`]*

- A match needs the amplifier within about ±1.5 V. One step changes it by about 3.5 V, so a needle resting almost exactly between two steps matches neither. *[C; E: `start_between`]*
- **Messages received during the search are thrown away.** An LV mode message sent then is lost. *[F: 1FC4–1FD4; E: `start_deaf`]*

## Working with EVAC

```mermaid
sequenceDiagram
  participant PC as PC (through EOS)
  participant E as EVAC (FH)
  participant L as LV board (FP)
  Note over L: Power-on: needle search
  L-->>PC: 7186 needle position
  PC->>E: 4401, or LV button pressed
  E->>L: 4404 LV mode (sent at the start of the change)
  L-->>PC: 7100 0002 manual
  Note over E: pumps down in LV, opens VV2
  E->>L: 6303 EVAC, 6304 HT READY
  PC->>L: 7100 01 automatic, 7105 target, 7101 01 start
  L-->>PC: 7107 pressure, 7108 direction, 7186 position
  L->>E: 7104 0001 close VV2 (1 Pa setting, or manual position 0 twice)
  E->>L: 7104 0004 VV2 closed
  PC->>E: 4400
  E->>L: 4402 HV mode
```

*[F: LV 1A9E–1C12, EVAC 1706–1766, 6C08, 70BC; E: `normal`. The PC's exact order is I]*

**What each side knows about the other**

| Question | Answer |
|---|---|
| Does EVAC check that this board exists? | **No.** It receives and ignores 7186 and 7107 |
| Does this board tell EVAC it is there? | No message is meant for that. EVAC acts only on 7104 and 7185 |
| What enables LV on EVAC? | DIP switch S2-1, as found in the [EVAC analysis](../../FH-vacuum/EVAC-V2.01/README.md) |
| Can the PC detect this board? | It could. The board answers a version request (6F31) with its version. PC software 5.26 asks at every start, and shows the answer on its version page *[D: SEM32 10029990]*. Software 4.04 asks too |
| Does this board check for EVAC? | No. It stays idle until it hears 4404 |

**Effect of each EVAC message**

| From EVAC | This board |
|---|---|
| 4404 | LV mode on, manual control, searches stop. The needle does not move |
| 4402 | LV mode off, stops pressure reports, tells EVAC that VV2 may open. The needle does not move |
| 6305 VENT | Control and reports suspended |
| 6303, 6304 | Control resumes. A search that was running continues with the old target *[E: `vent`]* |
| 7104 0004 / 0002 | VV2 is closed / open |

If the gauge input shows air pressure, the board also suspends itself, at the next message it receives of any kind. It stays suspended even if that was only a [short disturbance](3-troubleshooting.md#display-frozen-and-the-buttons-do-nothing). *[F: 1B3C]*

### Where the two can disagree

| Case | Result | Mark |
|---|---|---|
| LV requested while already in LV | EVAC sends 4402. The machine stays in LV, this board stops | E: `repeat_lv` |
| HV requested while already in HV | EVAC sends 4404. This board believes it is in LV | E: `repeat_hv` |
| EVAC is asked for its status (63FF) in the seconds between 4404 and the real change | EVAC answers 4402. This board is still idle at HT READY | E: `poll_midway` |
| This board restarts alone while in LV | It waits for a 4404 that EVAC does not repeat by itself | F: EVAC 7146, 1722 |
| Status question 63FF while this board has VV2 closed (1 Pa setting, or manual position 0 asked twice). The PC side asks it at every program start | EVAC answers 4404, and this board takes that as "VV2 is open". **VV2 then stays closed:** the needle moves, the pressure stays at the bottom | E: `lv_pair_fuzz.py` 1pa_*, zero_* |

In every case but the last, the next 63FF to EVAC, or switching to HV and back, puts it right. *[F: EVAC 7164–7174; E: `repeat_lv`]*

**Getting VV2 open again.** This always works: choose 1 Pa, then the pressure you want. HV and back works too, but VV2 then opens with the needle where it is, so expect a pressure jump if it is far open.

| Tried after the status question | VV2 was closed for 1 Pa | VV2 was closed by manual position 0 |
|---|---|---|
| Manual steps up | Stays closed | Stays closed |
| Automatic pressure from 10 Pa up | Opens | **Stays closed.** The needle opens to about 205, then the time limit stops it |
| Release (7103) | Opens | Stays closed |
| Vent and pump | Stays closed until the next automatic pressure | Stays closed |
| 1 Pa, then another pressure | Opens | Opens |
| Manual position 0 asked twice, then 3 or more | Opens | Opens |
| HV and back | Opens | Opens |

*[E: `lv_pair_fuzz.py` cases, both versions with EVAC V2.01]*

The LV button on the panel cannot cause the first two, because EVAC always asks for the opposite of the present mode. A PC command can. *[F: EVAC 1404–1414, 6D7C–6DC0]*

### How often the LV valves switch

From the two programs running together. Times are simulated: pumping speed is assumed, the order and the number of openings come from the firmware.

| Event | VV3 opens | VV2 opens | Then |
|---|---|---|---|
| Power-on (pump oil still hot) to HT READY in HV | 1 time, about 45 s | – | VV3 and VV2 off. FT1 and VV4 stay on |
| HV to LV | 2 times, first for about 3 s | 1 time | **VV3 and VV2 stay on as long as LV lasts.** FT1 and VV4 off |
| Regulating at any pressure, or a new target | – | – | Only the needle moves |
| 1 Pa setting and back | – | 1 time | VV3 stays on |
| Vent and pump again in LV | 2 times | 1 time | Both stay on |
| Vent and pump again in HV | 1 time | – | |
| LV to HV | 1 time, about 3 s | – | Both off |

*[E: `lv_pair_fuzz.py` count_*, with EVAC V2.01]* **Switching is rare, so it is not what heats the FH drivers. In LV mode VV3 is on all the time, and a leaky capacitor C1 across it would load driver U5 just as long.** *[I]* The check of C1 is on the [EVAC hardware page](../../FH-vacuum/EVAC-V2.01/1-hardware.md).

## Automatic pressure control

Needs LV mode, automatic (7100 01), a target (7105) and start (7101 01).

1. **First jump.** The needle goes to a learned position for that target if there is one, or to the fixed table. If the pressure is already within 5 Pa it does not move. *[F: 21A4, 3046]*
2. **Steps.** Every 5.3 s, or 10.7 s after some moves, it compares pressure with target and moves the needle by 1 to 6 positions. *[F: 24A6, 282C]*
3. **Close.** Within 4 Pa (10 Pa from 140 Pa up) and steady, it moves one position at a time. *[F: 26B8]*
4. **Settled.** Within 2 Pa (5 Pa from 140 Pa up). It sends 7108 0000 and stores the needle position for this target. *[F: 25C2–25F8]*
5. **Hold.** It keeps the pressure at which it settled, and corrects if it drifts. *[F: 24E0]*

**Time limit:** 59 steps, 315 s, matching the 5 minutes in the manual. It then sends 710A and switches to manual. **The needle stays where the search left it.** *[F: 1C3E, 1D5A–1DBC; E: `timeout`; M]*

**After settling there is no time limit.** The step counter stops while the "settled" flag is set. A large disturbance (such as a new leak) does not clear that flag, because only the fine part of the control does. The board keeps correcting but never sends 710A. *[F: 1E8A, 2554–265C; E: `leak_after_settling`, 60 Pa leak, no 710A in 500 s]*

**Target 1 Pa** is special. The board asks EVAC to close VV2, sets the needle to 0 and does not regulate. *[F: 21D4–2208; E: `auto_1pa`]*

**Pressure readings** are an average of 16 samples over 0.32 s, sent as 7107 every 0.84 s when they change. *[F: 2E6A, 2F90]*

## Manual control and orifice

| Setting | 800 µm (default at reset) | 400 µm |
|---|---|---|
| Manual limit | Position 140, about 137 Pa | None |
| Position after a lock is released (7103) | 100, about 97 Pa | 220, about 235 Pa |
| Last target of the learning run | 130 Pa | 270 Pa |

*[F: 2DB2, 2E00, 3788–379A, 3900–391C; E: `manual`, `limit_400`]* These agree with the manual: 1 to 130 Pa and 1 to 270 Pa, and "approx. 100 Pa" and "approx. 250 Pa" after a lock. *[M]*

- The limit of 140 applies to manual moves and when the orifice is changed. **Automatic control does not apply it.** *[F: 282C–2D18; E: `learn` ends at position 158]*
- In manual, a second request for position 0 closes VV2. Position 3 or higher opens it again. *[F: 2E12–2E48]*

## Learning run

Message 7142 01 makes the board settle at 10 Pa, then 20 Pa and so on to the last target. It stores the needle position of each and fills in the values between. It took 10 minutes in the emulator. If the needle keeps reversing direction at one target it reports 710B and goes on. *[F: 3686, 38AE; E: `learn`]*

**The PC keeps this table.** Software 5.26 reads it with 7141 FF when it is closed normally and saves it in `adjust.ini`, section `[LV]`. It writes it back with 7140 at every start, if EVAC reports a low vacuum machine. *[D: SEM32 10013BB7, 10013A50, 1001404B]* So:

- Learned positions come back after a power-off, but only when the PC software starts again.
- After a PC crash or power cut, positions learned since the last normal exit are lost.
- A PC without saved values sends 50 entries of 0. That clears what the board has learned, and it uses the table in the ROM again, as after a reset. *[D; effect I]*
