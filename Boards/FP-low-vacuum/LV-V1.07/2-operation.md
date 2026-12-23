# How the LV board works

Marks are explained in the [README](README.md#how-far-to-trust-each-statement).

## Start-up

**The needle is driven to its lowest position at every power-on.** It takes about 0.3 s until the motor is connected, wherever the needle was. *[E: `start`]*

1. Motor disconnected, LD1 on. Short wait of 0.33 s. *[F: 1C28–1C74]*
2. A search for the present needle position begins, with a time limit. The limit expires at once. *[F: 1C94–1CD6]*
3. Motor connected, LD1 off, target 0. The position is sent as 7186 0000. *[F: 1D18–1D50]*

### Why the search does not run

The code is written to step the target up from 0 until the motor amplifier balances, one step every 0.07 s, for at most 40,000 timer ticks (66.7 s). But 40,000 is 9C40 hex, and the timer routine compares it as a **signed** number, so it counts as −25,536. The limit is reached on the first tick, 1.67 ms later. *[F: 1CC0, 0826–0830]*

Changing only that number to 7FFF, in the emulator, makes the search work: it finds a needle at 200 in 14 s. *[E: `start_patched`]* So this looks like a mistake by JEOL and not a design choice. *[I]* A bad read of the chip is unlikely to turn some other number into exactly 40,000. *[I]*

**Effect on the machine:** the pressure is not controlled at that moment and VV2 is normally closed, so it should be harmless. Every session starts from needle position 0. *[I]*

- LV mode (4404) received in the first 0.34 s is answered, then forgotten. *[F: 1D60–1D9C; E: `start_message`]*

## Working with EVAC

```mermaid
sequenceDiagram
  participant PC as PC (through EOS)
  participant E as EVAC (FH)
  participant L as LV board (FP)
  Note over L: Power-on: needle driven to 0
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
  Note over E,L: Vent option, only if switched on
  E->>L: 4324 option on
  E->>L: 4304, 4311 VV2 about to open
  L->>E: 4314 needle fully open
  E->>L: 4310 VV2 about to close
  L->>E: 4312 needle back
```

*[F: LV 3954–3C9A, EVAC V2.01 1706–1766, 6C08, 70BC; E: `normal`, with EVAC V2.01. The PC's exact order is I]*

**What each side knows about the other**

| Question | Answer |
|---|---|
| Does EVAC check that this board exists? | **No sign of it.** V2.01 does not. The readable half of V2.07 acts only on 7104 and 7185 from this board, and ignores its answers 4312 and 4314 *[F: EVAC V2.07 8048–8324]* |
| Does this board tell EVAC it is there? | No message is meant for that. EVAC acts only on 7104 and 7185. The bus master does know which boards answer, see [below](#the-bus-itself) |
| What enables LV on EVAC? | DIP switch S2-1, as found in the [EVAC analysis](../../FH-vacuum/EVAC-V2.01/README.md) |
| Can the PC detect this board? | It could. The board answers a version request (6F31) with its version. PC software 5.26 asks at every start, and shows the answer on its version page *[D: SEM32 10029990]*. Software 4.04 asks too |
| Does this board check for EVAC? | No. It stays idle until it hears 4404 |

**Effect of each EVAC message**

| From EVAC | This board |
|---|---|
| 4404 | LV mode on, manual control, searches stop. The needle does not move |
| 4402 | LV mode off, stops pressure reports, tells EVAC that VV2 may open. The needle does not move |
| 6305 VENT, **4304 vent accepted** | Control and reports suspended. 4304 comes first *[E: `vent_accepted`]* |
| 4324 / 4322 | Vent option on / off, see [below](#vent-option) |
| 6303, 6304 | Control resumes. A search that was running continues with the old target *[E: `vent`]* |
| 7104 0004 / 0002 | VV2 is closed / open |

If the gauge input shows air pressure, the board also suspends itself, at the next message it receives of any kind. It stays suspended even if that was only a [short disturbance](3-troubleshooting.md#display-frozen-and-the-buttons-do-nothing). *[F: 3CB2]*

### Vent option

New in this version, and matched by EVAC V2.07. *[F: LV 3D66; EVAC V2.07 40B6–436C, 9058]*

| Message | This board, if the option is on |
|---|---|
| 4311, just before EVAC opens VV2 | Needle fully open (255), answers 4314. Control may not move it |
| 4310, just before EVAC closes VV2 | Needle back to its last target, answers 4312. In automatic at the 1 Pa setting it also asks for VV2 closed |
| 6303, 6304 or 4322 | Hold released |

- **What it is for:** EVAC opens VV4, V2, VV3, VV2 and V1, waits, closes VV3 and VV2 again and only then opens vent valve V6. So air is drawn through the wide open needle for a while before the vent. A purge of the LV line fits this. *[F: EVAC V2.07 40CE–436A; purpose I]*
- **Off after every power-on.** EVAC announces 4324 or 4322 when it is sent 4321 or 4320, and allows it only with S2-1 ON. The PC sends those: 4321 when the box "vent the chamber after setting 270 Pa" in the specimen window is ticked, 4320 when it is cleared. It sends neither at its start, so the box has to be set again after every power-on. *[D: SEM32 1000B3C7, Jsm5000 5685CD, 5685EF; the last part I]* *[F: LV 1D9C; EVAC V2.07 0BA2, 8092–80B6, 9058–90B8]*
- With the option off, 4310 and 4311 are ignored. *[E: `vent_option_off`]*
- **If 4310 gets lost, the needle stays fully open after the next pump-down,** until the first control step or manual move. The board still remembers the old position, and has not reported the change. *[E: `vent_option_cut`]*

### The bus itself

This version changes the bus driver. The same first change is in HT V1.21 and EOS V1.34, the other chips of this set, and not in the older ones. *[F: compared in all dumps]*

| Change | V1.04 | V1.07 |
|---|---|---|
| After its own message was not refused (driver state F0, then FC, pass the turn) | Does not start the transmitter again. It is still running, so this should do no harm | Starts it again *[F: 1532–154C]* |
| Receive queue almost full | Drops bytes and corrects the checksum | Refuses the message with F9 *[F: 169A–16C8, 1780]* |

The first change should make no difference on the bus. F0 and FC are values inside the driver, never bytes on the bus. The [FIS analysis](../../NM-image-processor/FIS-V1.32/4-firmware.md) ran the old and new form in HT V1.18 and V1.21, not in LV. The second change makes it less likely that a message is lost. *[I]* Neither explains a bus that stops when LV goes silent. That comes from the bus master: the FIS CPU on board NM is reported to **stop the whole bus until it is reset** if LV was found once and then stops answering. This comes from the analysis of the terminus FIS firmware, V1.32 (F8046, F83DA), and is not confirmed for other versions.

### Where the two can disagree

Tested against EVAC V2.01, because the V2.07 dump is incomplete.

| Case | Result | Mark |
|---|---|---|
| LV requested while already in LV | EVAC sends 4402. The machine stays in LV, this board stops | E: `repeat_lv` |
| HV requested while already in HV | EVAC sends 4404. This board believes it is in LV | E: `repeat_hv` |
| EVAC is asked for its status (63FF) in the seconds between 4404 and the real change | EVAC answers 4402. This board is still idle at HT READY | E: `poll_midway` |
| This board restarts alone while in LV | It waits for a 4404 that EVAC does not repeat by itself | F: EVAC V2.01 7146, 1722 |
| Status question 63FF while this board has VV2 closed (1 Pa setting, or manual position 0 asked twice). The PC side asks it at every program start | EVAC answers 4404, and this board takes that as "VV2 is open". **VV2 then stays closed:** the needle moves, the pressure stays at the bottom | E: `lv_pair_fuzz.py` 1pa_*, zero_* |

In every case but the last, the next 63FF to EVAC, or switching to HV and back, puts it right. *[F: EVAC V2.01 7164–7174; E: `repeat_lv`]*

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

The LV button on the panel cannot cause the first two, because EVAC always asks for the opposite of the present mode. A PC command can. *[F: EVAC V2.01 1404–1414, 6D7C–6DC0]*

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

1. **First jump.** The needle goes to a learned position for that target if there is one, or to the fixed table. If the pressure is already within 5 Pa it does not move. *[F: 1ED2, 2E6C]*
2. **Steps.** Every 5.3 s, or 10.7 s after some moves, it compares pressure with target and moves the needle by 1 to 6 positions. *[F: 21E0, 259A]*
3. **Close.** Within 4 Pa (10 Pa from 140 Pa up) and steady, it moves one position at a time. *[F: 2426]*
4. **Settled.** Within 2 Pa (5 Pa from 140 Pa up). It sends 7108 0000 and stores the needle position for this target. *[F: 22FC–2332]*
5. **Hold.** It keeps the pressure at which it settled, and corrects if it drifts. After a large disturbance it leaves "settled" and the time limit runs again. *[F: 221A, 2392; E: `disturbed`]*

**Time limit:** 59 steps not counted while settled, 315 s in all, matching the 5 minutes in the manual. It then sends 710A and switches to manual. **The needle stays where the search left it.** *[F: 3AAC, 1A86–1AE8; E: `timeout`; M]*

**Target 1 Pa** is special. The board asks EVAC to close VV2, sets the needle to 0 and does not regulate. *[F: 1F02–1F3C; E: `auto_1pa`]*

**Pressure readings** are an average of 16 samples over 0.32 s, sent as 7107 every 0.84 s when they change. *[F: 2BEE, 2DB6]*

### The display can show the target instead of the reading

**In automatic, once settled, the board reports the target pressure, not the gauge.** It does so until it leaves the settled state, so a small error or drift is hidden. In manual it reports the gauge. *[F: 2C52–2C70, 23EA–240A; E: `shows_target`]*

This also happens when automatic is selected but not started: after a reset it then reports 20 Pa whatever the pressure is. *[F: 1D6E; E: `auto_idle`]*

## Manual control and orifice

| Setting | 800 µm (default at reset) | 400 µm |
|---|---|---|
| Manual limit | Position 140, about 137 Pa, **until learned** | None |
| Position after a lock is released (7103) | 100, about 97 Pa | 220, about 235 Pa |
| Last target of the learning run | 130 Pa | 270 Pa |

*[F: 2B20, 2B70, 35EC–35FE, 3776–3792; E: `manual`, `limit_400`]* These agree with the manual: 1 to 130 Pa and 1 to 270 Pa, and "approx. 100 Pa" and "approx. 250 Pa" after a lock. *[M]*

- **The limit follows learned positions.** Once there are entries for both 130 and 140 Pa, it is the average of those two needle positions. Only a settled run at 140 Pa, a learning run with 400 µm or a table written by the PC provides the second one. *[F: 3106–3120, 3322–333C; E: `manual_limit`]* **With the 2002 table of Filipe's microscope the limit becomes 133.** *[E: `table_2002`]*
- The learned table is shared by both orifices. After learning with 400 µm the 800 µm limit is therefore taken from 400 µm positions. *[F; effect I]*
- The limit applies to manual moves and when the orifice is changed. **Automatic control does not apply it.** *[F: 259A–2A86; E: `learn` ends at position 158]*
- In manual, a second request for position 0 closes VV2. Position 3 or higher opens it again. *[F: 2B84–2BC6]*

## Learning run

Message 7142 01 makes the board settle at 10 Pa, then 20 Pa and so on to the last target. It stores the needle position of each and fills in the values between. It took 10 minutes in the emulator. If the needle keeps reversing direction at one target it reports 710B and goes on. *[F: 34EA, 3724; E: `learn`]*

**The PC keeps this table.** Software 5.26 reads it with 7141 FF when it is closed normally and saves it in `adjust.ini`, section `[LV]`. It writes it back with 7140 at every start, if EVAC reports a low vacuum machine. *[D: SEM32 10013BB7, 10013A50, 1001404B]* So:

- Learned positions come back after a power-off, but only when the PC software starts again.
- After a PC crash or power cut, positions learned since the last normal exit are lost.
- A PC without saved values sends 50 entries of 0. That clears what the board has learned, and it uses the table in the ROM again, as after a reset. *[D; effect I]*

### What the saved table of this microscope shows

The [table of December 2000 to March 2002](../../../sem-ffy00-adjustment-2002.md#low-vacuum) in `adjust.ini`, read with the rules of this program:

- **It was first made with a learning run and the 400 µm orifice.** The entries for 35, 45, 55 … 125 Pa are exactly the rounded-down averages of their neighbours, which only the end of a learning run makes. A run with 800 µm stops at 130 Pa, and this table goes to 270 Pa. *[I]*
- **Needle and gauge were healthy then.** Every stored gauge value lies within the window in which the program accepts a pressure as settled. A sticky needle would have left values outside. *[C, I]*
- **Pressures in real use, February and March 2002:** 10 to 50 Pa mostly, then 70, 85, 100 and 105 Pa. These entries changed, the others did not. *[I]*
- **Pressures between the steps of 5 were used too.** The entries `USER1` to `USER9` are only filled by such targets. By March 2002 they had settled at 33, 36, 48, 48, 31, 23, 35, 45 and 50 Pa, newest first. The target itself is not stored, it can be up to 4 Pa away. *[F: 2FF0–3102; C]*
- **These entries confirm the storage rule on a real machine.** The three of February 2002 are `USER7` to `USER9` in March, unchanged and in the same order, behind six newer ones. That is what [the firmware does](../code-reference.md#first-jump-of-a-search).
- At 10 Pa the needle stood at 9 in 2000 and at 3 in 2002. So a little less inlet was needed later, or a little more air came from elsewhere. *[I]*
