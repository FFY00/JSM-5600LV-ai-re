# Reconstruction of the missing half

**This is a reconstruction, not a dump. Nothing here was read from Filipe's chip.** Half of V2.07 is unreadable (every 1 KB block with address bit A10 set). This page says what that half most likely contains, inferred from three things:

1. **V2.01**, which is the same program with blocks inserted. Its every routine is explained in the [V2.01 firmware reference](../EVAC-V2.01/4-firmware.md#complete-routine-map).
2. **The alignment** between the readable V2.07 routines and V2.01 (in [compare-v201.txt](listings/compare-v201.txt)): 87 readable V2.07 routines pair with V2.01, which fixes the local address shift on either side of each gap.
3. **The calls and branches from readable V2.07 code into the missing blocks.** 99 such targets land in missing blocks, which proves those blocks hold real routines (not data), and each caller hints at what the routine does.

Use it to plan and to read a new dump quickly, never as the program itself. Where a block is at or past V2.01's code end, it is V2.07-only (the new vent option and the locks) and cannot be reconstructed from V2.01 at all.

**No other JEOL EVAC firmware can fill the gap.** The only other JEOL evacuation ROM found on the web is the older **JSM-5200 / JSM-T-series "EVACATION SYSTEM Ver 1.04"**, and it is a **Z80** program (an external 27C256), not an H8/338 — a different instruction set and memory map, so none of its bytes map onto this one. See [Research vacuum §6](../../../Research/vacuum.md#6-a-1990-jsm-5200--jsm-t-series-evac-rom-compared). A healthy **V2.07 H8/338 chip from another JSM-5600** stays the only real source.

## Where each missing block maps in V2.01

The shift grows through the ROM, so a block that straddles a shift step shows a wider V2.01 range. Treat the mapping as a guide of ±a few routines, not exact.

| V2.07 block (missing) | V2.01 range | Most likely contents (from V2.01) |
|---|---|---|
| 0400–07FF | 0400–07FF | 048C timer10; 07B8 main loop |
| 0C00–0FFF | 0BD6–0F0F | 0D6E FT1 on; 0E80 read DIP |
| 1400–17FF | 13C4–16A3 | 150A EVAC request; 15E8 VENT request |
| 1C00–1FFF | 1B50–1D53 | (small helpers / table data) |
| 2400–27FF | 20D4–2331 | 2108 LV evacuate |
| 2C00–2FFF | 205E–28A3 | 2108 LV evacuate; 2332 LV vent; 2416 LV unlock; 2536 LV lock; 25E2 HV->LV; 26E0 state 1 DP BACK |
| 3400–37FF | 2E0E–320D | (small helpers / table data) |
| 3C00–3FFF | 3600–383B | (small helpers / table data) |
| 4400–47FF | 38C0–3CBF | 3AB6 state 9 |
| 4C00–4FFF | 4024–4177 | (small helpers / table data) |
| 5400–57FF | 4402–4707 | 448C airlock option |
| 5C00–5FFF | 4A66–4C8D | (small helpers / table data) |
| 6400–67FF | 5100–54ED | 5114 timeout->25; 51A0 V4 closed; 5248 V4 open; 52F0 V5 check (12); 534A timeout->28; 53D6 timeout->29 |
| 6C00–6FFF | 58FA–5CA7 | 5984 timeout->32; 5A10 timeout->33; 5A9C check (14); 5AFE timeout->34; 5B8C timeout->35 |
| 7400–77FF | 60F4–63FF | 621C safety monitor; 6312 RP1; 6364 RP2; 63BE water |
| 7C00–7FFF | 68DC–6C73 | 6ADE HT/host gate; 6B14 fault handling |
| 8400–87FF | 71E2–75E1 | 74EA fault send |
| 8C00–8FFF | 799A–7D99 | (small helpers / table data) |
| 9400–97FF | 7E8A–805B | (small helpers / table data) |
| 9C00–9FFF | 868A–8A89 | beyond V2.01 code — likely V2.07-only (new vent option, locks 15/16) |
| A400–A7FF | 8E8A–9289 | beyond V2.01 code — likely V2.07-only (new vent option, locks 15/16) |
| AC00–AFFF | 968A–9A89 | beyond V2.01 code — likely V2.07-only (new vent option, locks 15/16) |
| B400–B7FF | 9E8A–A289 | beyond V2.01 code — likely V2.07-only (new vent option, locks 15/16) |
| BC00–BFFF | A68A–AA89 | beyond V2.01 code — likely V2.07-only (new vent option, locks 15/16) |

## What the gaps most likely do

- **The per-step timeout faults (codes 20–35, including 31 = VV3 will not open)** live in V2.01 at 4E10–5B8C, which maps to the V2.07 blocks around 6400–6FFF. So V2.07 raises these faults from its missing half, by the same scheme as V2.01: each state step arms the 10 ms timer, and if the step does not finish, the matching handler sets the code. The readable V2.07 half already uses the same numbering (0B–0F, 05, 09, 31, 37), which supports this.
- **The fault 0A test (S2-1 with S2-6)** and the **self-test valve-at-rest checks** sit in the 0C00–0FFF / 1400–17FF region in V2.01 (read DIP 0E80, panel 0F10, self-test 0B9E spilling in). They are missing in V2.07, which is why [its README](README.md) marks 0A as unknown.
- **The LV and airlock sequences** (LV evacuate/vent/unlock/lock 2108–2536, airlock 448C–4A12) fall in the 2400–2FFF and 5400–57FF missing blocks. Filipe's machine has LV hardware but no airlock, so the LV part matters and the airlock part does not.
- **The safety monitor and sensor checks** (621C, RP1 6312, RP2 6364, water 63BE, V5/V8 checks) map to 7400–77FF. The water/RP/gauge faults (01, 07, 08, 09) that the readable half still reports are raised from here.
- **Fault handling and the host/HT gate** (6B14, 6ADE) map to 7C00–7FFF.
- **The top five blocks (9C00–BFFF)** are at or past where V2.01's code ends (~89A2). These are V2.07-only: the new vent option (state 17 in HV, 1F in LV; messages 4320/4321), the triggers for locks 15 and 16 (their handlers 2248/2158/2ABE/29CE are already readable — see [2-firmware.md](2-firmware.md#routine-map) — but the code that *sets* the lock is here), and the shifted tail of the serial and table code. V2.01 cannot reconstruct them; only a good dump will.

## Confirmed entry points inside the gaps

Readable V2.07 code calls or branches to 99 addresses that lie in missing blocks, so those routine starts certainly exist. A few that matter:

- **4402 and 4404** — called from the readable receive/handler code (182A/1834 and 8384/838E); these are the VV2-to-LV-board replies that the [V2.07 firmware notes](2-firmware.md) describe.
- **The 048C timer** is called from dozens of sites in the missing state code (3000–53xx), confirming the same timer-driven state engine as V2.01.
- **955C, 9414, 872A** — the version-record, send-with-value and fault-send helpers, called from the readable dispatch, matching V2.01's 7724/7414/74EA.

When a good dump arrives, [the tools](README.md#when-a-good-dump-arrives-step-by-step) will disassemble the whole program and [compare_v201.py](tools/compare_v201.py) will pair it routine-by-routine; this page is the prediction to check it against.
