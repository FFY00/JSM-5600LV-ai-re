# Vacuum system: parts, the drivers, and why one won't pump down

What the web adds about the JSM-5600LV's vacuum hardware, the FH driver chips that burned out,
and pumping-down faults. Most general sources are **not** JEOL documents and describe other
machines; each row says so. The [EVAC board pages](../Boards/FH-vacuum/) stay the main reference.

---

## 1. The FH driver chips (TD62308 / TBD62308A) — why they overheat

Filipe replaced burned driver chips on the FH board. The schematic shows Toshiba **TD62308**; his
board photo shows the fitted replacements (U1, U3, U5, in sockets) are **TBD62308APG**, the DMOS
successor, read clearly from the markings ([board photos](../sem-ffy00-photos.md#vacuum-board-fh)).
The data sheet settles a lot about the overheating.

| Item | |
|---|---|
| Link | [TD62308APG/AFG data sheet (Toshiba, via Akizuki)](https://akizukidenshi.com/goodsaffix/TD62308AFG_TD62308APG_ja_datasheet_110223.pdf); [Toshiba product page](https://toshiba.semicon-storage.com/us/semiconductor/product/linear-ics/transistor-arrays/detail.TD62308AFG.html); [TBD62308A application note](https://toshiba.semicon-storage.com/info/docget.jsp?did=37061). Retained git-ignored at `downloads/TD62308APG-AFG-datasheet.pdf` (SHA-256 `6a86819e9e8639b3bfe60210afb6c1045da851b36fcdb2cc294cf3023f94552c`) and `downloads/TBD62308A-application-note.pdf` (`d1d4d55543c6ab5ca67f142761a1bdf405109bdcafedae08df112de4bbde380e`). |
| Who and when | Toshiba data sheet 2011-02-23; application note 2016-11-01. |
| Reliability | **Manufacturer data sheet.** |
| Fits this machine? | Yes — the FH board's driver part. |
| Answers | Why the FH drivers burn out. |

**What the TD62308A is:** a **4-channel, low-active, non-inverting Darlington _sink_ driver**. PNP
input stage, 1.5 A NPN Darlington output stage. APG = DIP-16, AFG = HSOP-16. Two supply pins
(VCC1, VCC2). Built-in output clamp diode. **GND pin is the heat sink.** The data sheet explicitly
says to **"pay attention to thermal conditions."**

| Spec | Value |
|---|---|
| Output voltage VCE(sus) | 50 V min |
| Output current IOUT (abs max) | **1.5 A/ch** |
| **VCE(sat)** (the heat) | **1.8 V max at 1.25 A**; 1.3 V at 0.7 A |
| Allowable dissipation Pd at 85 °C | **1.4 W** (DIP APG) / **0.7 W** (HSOP AFG) |
| Continuous current, 4 ch on, 50 % duty, 85 °C | derated to **700 mA/ch** |
| Over-current / over-voltage protection | **None** |

**Why this explains the burn-out (our reading):**
- At 1.25 A a channel drops 1.8 V and so dissipates **≈ 2.25 W**, well over the 0.7–1.4 W the package
  can shed at 85 °C. A channel held hard on at high current overheats on its own.
- With **no over-current protection**, a **capacitive load's switch-on inrush** (VV3's 10,000 µF C1 in
  the LV power box) is limited only by series resistance and can far exceed the 1.5 A/ch max — a
  classic way to destroy the output transistor. The built-in clamp diode guards against *inductive*
  flyback (valve/relay coils), **not** capacitive inrush. The data sheet confirms only the *mechanism*
  — the part has no defence against a capacitor inrush above its rating — which **fits** the FH
  write-up's lead suspect (VV3 cap inrush on U5) but is **not** evidence that inrush cooked these
  particular chips; that stays a bench suspicion to measure. See [EVAC 1-hardware](../Boards/FH-vacuum/EVAC-V2.01/1-hardware.md#why-the-fh-drivers-overheat-filipes-board).
- The **TBD62308A** is the DMOS version: same 4-ch low-active sink shape and clamp diode, but a
  DMOS FET output with **lower loss, especially at low current**, so it runs cooler as a drop-in. It
  still has ~the same current class and no inrush protection, so the real cure is to **limit the inrush**
  (series resistance / soft start) and stay inside the derated current, not just swap the part.

---

## 2. Pumping down: what makes a system fail to reach vacuum

**Real JSM-5600LV cases now exist** — the manuals thread collected them from the Microscopy mailing
list (1997–2020) in [owners-and-repairs.md](owners-and-repairs.md#vacuum). The most useful:
- A **5600LV stuck in EVAC with no error message**, caused by **dust fibres on the chamber O-ring**
  (Aug 2017) — the classic **stuck-in-EVAC, no-fault** pattern. There PRE EVAC took its usual **~2 min** and
  EVAC normally **~2 min**; it then hung past an hour with no fault, exactly our [never-reaches-READY](../Boards/FH-vacuum/EVAC-V2.01/3-troubleshooting.md#never-reaches-ht-ready) behaviour.
- **Dust on the chamber-door O-ring is the single most common vacuum fault on this machine.** A 2013
  paper on one 5600LV had it **12 times in 14 years**. The cure: **clean the ring with 99.7 % alcohol,
  then apply a thin film of vacuum grease.** Check and clean that ring **before taking anything else
  apart.** *[[owners-and-repairs](owners-and-repairs.md#six-faults-of-a-jsm-5600lv-in-14-years), 2013 JSM-5600LV paper]*
- A **5600LV that would not vent** because a **valve piston moved too slowly** (Mar 2011) — a gentle
  push finished it; old grease on the big column valve is the usual cause.
- A cold-start **"DP TEMPERATURE LOW"** traced to a **bad TH2 thermostat contact** (open looks "hot",
  so the board skips the 15-min warm-up, then faults) — checked against our firmware there.
- A **5800LV with good vacuum but no READY**, fixed when JEOL **adjusted the set points TP1/TP2**
  (Jan 2008) — the values match our board's calculated range (see that page).

The general sources below agree on method.

| Source | Who / reliability | What it says |
|---|---|---|
| [Leybold troubleshooting](https://www.leybold.com/en/knowledge/vacuum-fundamentals/vacuum-maintenance/general-troubleshooting) | Pump maker / general | If the target pressure is never reached, or only after a very long pump-down: a **leak**, a **dirty/damaged pump**, or a **bad gauge**. **Isolate the vessel from the pump and confirm the pump alone reaches base pressure.** |
| [Kurt J. Lesker: slow pump-down](https://www.lesker.com/newweb/technical_info/vacuumtech/pumps_05_pumpdownslow.cfm) | Supplier / general | First-pump-down checks: leaks, foreline-trap regeneration, acceptable **foreline (backing) pressure**, chamber-material outgassing, **aging O-rings** (heat-aged). |
| [JSM-6460LV guide](https://www.longi.net/jeol-jsm-6460lv-scanning-electron-microscope-complete-operation-maintenance-and-troubleshooting-guide/) | Third-party, a JEOL relative | When it can't reach vacuum, the **chamber seal** is the likeliest cause, then **reduced pump performance**. A long pump time alone does not prove a bad pump; check oil, pump temperature, maintenance history. |
| [Cambridge: diffusion pumps & chillers](https://www.cambridge.org/core/services/aop-cambridge-core/content/view/AF335E8DFB815D4D49CCB06016B7A65C/S1551929500056947a.pdf/diffusion-pumps-and-water-chillers.pdf) | Microscopy society / general | DP has a **thermal cutoff**; a trip usually means **restricted cooling water** (corroded coils/tubes). Foreline pressure separates causes: **below** normal → DP suspect; **above** normal → high gas load or leak. |
| [Teardown of an Oxford EDS detector](https://www.21ic.com/article/854170.html) (Chinese, 2020) — via [accessories page](accessories-and-detectors.md#eds-systems) | First-hand teardown / a JSM-5600LV part | The detector came off **a JSM-5600LV**; its window was **broken and leaked air into the chamber**. **If an EDS detector or its flange is fitted, a cracked window / bad port seal is an accessory-port leak to rule out** before blaming the pump. |

**For Filipe's pump-down test:** his own 2022 recording is a [fault-37 shutdown](../Boards/FH-vacuum/EVAC-V2.01/3-troubleshooting.md#case-the-2022-failed-pump-down) at ~10.5 s, **not** a slow hang — so the cases above are the *generic* failures to watch for, not his observed fault. If a pump-down does instead hang **stuck in EVAC with no message** (the Aug 2017 pattern, PRE EVAC normal), isolate the rotary pump and check it reaches its own base
pressure first; if it does, hunt a **chamber/door O-ring leak or outgassing** (a few dust fibres are
enough — clean the ring with 99.7 % alcohol and a thin film of vacuum grease); the **backing-line (foreline) pressure** is the quickest way to tell a tired pump from a
leak. These are open questions in [open-questions.md](../open-questions.md) that only measurement will
settle.

---

## 3. Pumps, gauges, oil (general reference)

| Topic | What the sources say | Source / reliability |
|---|---|---|
| **Stock rough pump** | **ULVAC G-100** series — the JSM-6060 ran a G-100DB, and a JSM-5600LV restorer names the "stock ULVAC G-100" (≈100 L/min, 0.07 Pa). **Two independent sightings** for this family. | [williamivy](https://www.williamivy.com/posts/garage-sem/), [recessim JSM-6060](https://wiki.recessim.com/view/JEOL_JSM-6060) / first-hand, relatives |
| **Cooling water** | The JEOL DP is cooled by a chiller (CW-5200 on both restorations). One restorer quotes the chiller spec as **2 L/min, 20 °C ±5 °C**, coolant **25 % propylene glycol / 75 % distilled water**. A plausible target for this machine's water loop, not a JEOL figure. | [williamivy](https://www.williamivy.com/posts/garage-sem/) / first-hand on a relative |
| Gauges | **Pirani** reads low vacuum (rotary-pump range) by thermal conductivity; **Penning** reads high vacuum (DP range). Matches EVAC's Pirani + the Penning on the column. | [globalsino EM vacuum](https://www.globalsino.com/EM/page4462.html) / general |
| Diffusion-pump oil | A **low-vapour-pressure** fluid is standard for EM diffusion pumps. A JEOL 4-inch pump on a 6060 was refilled with ~100 ml **Santovac 5** (a polyphenyl ether). JEOL's exact spec for the 5600's pump is still unconfirmed — use the pump nameplate. | [owners-and-repairs](owners-and-repairs.md#diffusion-pump-heater), [Cambridge](https://www.cambridge.org/core/services/aop-cambridge-core/content/view/2B002E22433950D22C70925CD359C2E4/S1551929500055942a.pdf/electron_microscopy_vacuum_pump_basics.pdf) / owner report, general |
| **DP heater** | A 5600LV heater is a **100 V, 600 W** plate, ~10.5 cm OD → about **6 A, 16.7 Ω hot** (less when cold; near-open = broken). A **good heater on a JSM-6360 measured 16 Ω** with 100 V at its plug (2024), matching that calc. **JEOL's own parts board lists this DP heater (100 V 600 W, with lead wire) for the JSM-7401F and JSM-6490/5600**, part **781172900** (322027 / MB010057), so the 600 W / 100 V figure — and thus ~6 A, 16.7 Ω — is now confirmed by the maker, for the 5600 by name. Dew can short a cold heater to earth if cooling water runs on after switch-off, so stop the water ~15 min after shutdown. | [owners-and-repairs](owners-and-repairs.md#diffusion-pump-heater), [anytesting (2024, JSM-6360)](https://m.anytesting.com/news/1950050.html), [JEOL Korea parts board](http://www.jeol.co.kr/board_view.php3?bbs_name=WENEEDWEB_BOARD4&number=13) (entry 13; the 100 V/600 W and the part number are on its attached sheet, read by the HT thread) / owner reports, paper, maker |
| DP baffle | A **water-cooled baffle** sits above the DP to stop oil vapour reaching the column. | globalsino / general |
| Rotary-pump oil & mist trap | Keep the level up and change on schedule; rough guide ~yearly service. A hands-on SEM rotary-pump oil change is written up at [RS DesignSpark](https://www.rs-online.com/designspark/sem-adventures-pt-3-oil-change-new-filament-and-testing). JEOL's consumables list for the JSM-6460–6610 names **rotary-pump oil MR-100 (PN 780001389)** and **oil-mist-trap element OMT-100A (PN 781008018)**; that list does not name the 5600, so treat these as the family's parts, not a confirmed 5600 fit. | [RS DesignSpark](https://www.rs-online.com/designspark/sem-adventures-pt-3-oil-change-new-filament-and-testing), [JEOL JSM-6610 consumables (PDF)](https://www.jeol.co.jp/s3/catalog/FS/holder_jsm6610_j_02.pdf) / general, maker (relatives) |
| Chamber / airlock O-rings | A dust fibre or an aged O-ring on the chamber or door seal is a classic "stuck in EVAC" leak (§2). JEOL's parts board lists a **square O-ring for the specimen-exchange chamber, PN 408007923 (TM000354)**, no model named — so a family part, not a confirmed 5600 fit. | [JEOL Korea parts board](http://www.jeol.co.kr/board_view.php3?bbs_name=WENEEDWEB_BOARD4&number=28) / maker |

**A later relative — JEOL's 2005 JSM-6390 brochure** ([jeol-documents](jeol-documents.md#jeols-brochure-of-the-jsm-6390)):
- **DP warm-up:** JEOL says the diffusion pump needs **about 25 min** to heat. EVAC calls the DP ready after **15 min** once the thermostat is hot, so **weak pumping in the first minutes after the 15-min warm-up is not yet a fault** — give it time before chasing a leak. *(inferred)*
- **Valves:** the 6390's vacuum diagram uses the **same valve names and places as ours**, with one extra **VV7 between RP2 and the trap** that our machine does not have.
- **Turbo option:** JEOL offered a turbo-molecular pump in place of the DP on the 6390. That does **not** mean our EVAC board would accept one — it expects the hot-pump thermostat (faults 01/02/03 are DP-temperature), so a turbo retrofit would need firmware changes. *(inferred)*

---

## 4. First-hand: reviving a JSM-6060 (a close relative)

| Item | |
|---|---|
| Link | [wiki.recessim.com/view/JEOL_JSM-6060](https://wiki.recessim.com/view/JEOL_JSM-6060) ([permalink oldid=4382](https://wiki.recessim.com/w/index.php?title=JEOL_JSM-6060&oldid=4382)) |
| Who and when | RECESSIM wiki, work log Sept–Oct 2026, last edited 19 Oct 2026. CC BY-SA 4.0. No author name on the page. |
| Reliability | **First-hand repair log**, but on a **JSM-6060**, not the 5600 — a relative, so treat matches as suggestive. |
| Fits this machine? | Same JEOL generation/family; the EVAC-style control and interlocks look alike, but details may differ. |

What it gives us:
- **Rough pump:** an **ULVAC G-100DB** rotary pump (theirs leaked at the front seal; rebuilt with
  Misumi seals/bearing). A data point for what pump this family uses; Filipe's own pump is unconfirmed.
- **Diffusion pump:** an oil diffusion pump cooled by a water chiller (a **CW-5200** is shown); the
  chiller is the only water-cooled part. No oil type, heater or model given.
- **Cooling-water interlock (the useful bit):** on 2026-09-25 they "tested the diffusion pump interlock
  by disconnecting the coolant temperature sensor" and **"the machine immediately locked with both
  the EVAC and VENT lights flashing together and a message on the SEM computer."**

**Compared with EVAC V2.01's fault codes:** on our board, losing cooling water opens the CW
thermostat contact, which **drops +24V-CTRL directly in hardware** and raises **fault 01 (water) in
under a second** — a class-1 latched fault (HT off, everything stops). The JSM-6060's "immediate
lock + PC message" is the same idea: the water/coolant interlock halts the machine at once. The
"EVAC and VENT flashing together" is the 6060 panel's lock display; the 5600's equivalent is the
latched class-1 water fault, shown on its own LEDs (see
[3-troubleshooting](../Boards/FH-vacuum/EVAC-V2.01/3-troubleshooting.md)). **Takeaway for Filipe:**
if a pump-down attempt makes the machine lock at once with a water complaint, suspect the **CW
thermostat / coolant sensor and its wiring** before the pump.

---

## 5. First-hand: restoring a JSM-5600LV (William Ivy's "garage SEM")

| Item | |
|---|---|
| Link | [williamivy.com/posts/garage-sem](https://www.williamivy.com/posts/garage-sem/) |
| Who and when | William Ivy, personal site. An **unfinished draft** (several TODO sections, initial power-up not written); no date, mentions Hurricane Milton (2024). |
| Reliability | **First-hand, same model (JSM-5600LV)**, but a work-in-progress with placeholder readings. |
| Fits this machine? | Yes — the exact model. |

What it gives us:
- **Pumps:** the **stock rough pump is a ULVAC G-100** (he swapped in a Leybold TRIVAC D 65 BCS for roughing and a ULVAC GLD-136C for the LV loop, but names the G-100 as original). The **diffusion pump is the JEOL built-in**; its water-cooling baffle and tank oil level "looked good"; **no DP oil type named**.
- **Cooling:** a **CW-5200 chiller**, spec **2 L/min, 20 °C ±5 °C**, coolant **25 % propylene glycol / 75 % distilled water**; replaced the gun-top O-ring.
- **Reading the H8 chips (for h8-338):** he dumped "most chips" with a universal programmer, but the **Hitachi H8/300 in the PLCC-84 package needed an adapter** — and he used **Filipe's own open design, [github.com/FFY00/H8-300-eeprom-adapters](https://github.com/FFY00/H8-300-eeprom-adapters)**, having the boards made and soldering one up. See [h8-338.md](h8-338.md#reading-the-chip-in-practice-the-ffy00-adapter).
- **No EVAC V2.07 dump, and no dump published at all.** No firmware version strings, no EVAC mention, no shared-files or contact link on the page. So the "prize" (a second V2.07 dump) is not here.

## 6. A 1990 JSM-5200 / JSM-T-series EVAC ROM, compared

**Source:** the Internet Archive item [jeol-jsm-5200-SEM](https://archive.org/details/jeol-jsm-5200-SEM) (an older JSM-5200, c. 1990). It holds the instruction manual, a ~160 MB schematic set (the schematics thread takes the drawings as a whole), and three EPROM dumps — including the **evacuation-controller ROM**. *Reliability: first-hand dumps + a JEOL manual. Fits: an older relative, not the JSM-5600 — treat every carry-over as inferred.*

Downloaded for study by the schematics thread (kept out of the public repo, in the git-ignored `Research/downloads/jsm-5200/`, which also holds the manual and the schematic PDFs):

| File | What | SHA-256 |
|---|---|---|
| `U12_EVAC_UPD27C256A_DIP28.BIN` | EVAC-controller ROM, 32 KB | `ed668c73624a253627c1a1f9f481b8335974d27c41eae1ea0ef774a169a85e2d` |
| `U47_UNK_UPD27C256A_DIP28.BIN` | unknown board, 32 KB | `c6d81ef6669482cab5e9dec30b236bc12be6bc53764c5acc446f83f6a095230a` |
| `UPD27C512@DIP28@U36_MainCPU.BIN` | main CPU, 64 KB | `cb30ed97a404dfa4cc1c3c1654f5b3ca2afc67c05c3d11d5fec6606dd1f14eb6` |

**What the EVAC ROM is.** U12 is a μPD27C256A (32 KB external EPROM). Its header reads **"JSM-T SERIES  EVACATION SYSTEM  Ver 1.04"** and **"LOCK JSM-5200"**, so one evacuation program served JEOL's compact "JSM-T" line (the JSM-T220/T330 relatives) and the JSM-5200. The CPU is a **Z80**: the reset bytes `31 00 82` / `C3 3B 00` are `LD SP,8200h` then `JP 003Bh` (vectors at the bottom, top of ROM all `FF` — not a 68xx), and the build strings left in the image (`EVAC7.MAC`, `C -WB B:EVAC7`, `/N/E`) are a CP/M **M80/L80** Z80-assembler tool-chain. *[E: strings + reset decode of the dump]*

**How it compares with the JSM-5600 EVAC.** The manual shows the same high-level machine — an **oil diffusion pump + oil rotary pump**, a **Pirani** gauge, and a **VENT → EVAC → HT READY** sequence on the LCD — i.e. the same family idea as the 5600, one generation earlier and simpler. On the schematic the evacuation valves are driven at **+24 V through ULN2003 Darlington arrays** ("2003" next to the `+24V`/`Vv` valve nets). A ULN2003 is the **same class of part** as the 5600's TD62308 / TBD62308A: a low-side Darlington sink with a built-in flyback clamp diode and **no over-current protection**.

**Does it answer the two open questions?**
- **V2.07's missing half — no.** The 5200 EVAC is a Z80 with its own instruction set and memory map; the 5600 EVAC is a 16-bit Hitachi H8/338. The binaries are not interchangeable, so none of the Z80 image can reconstruct the 5600's missing A10 blocks. Only the *concept* (states, valve sequence, Pirani thresholds, DP warm-up) carries over, and even that is an older design. *[I]*
- **The overheated FH drivers — weak, conceptual support only.** That JEOL also drove the 5200's evacuation valves with an unprotected Darlington sink array (ULN2003) shows a cross-generation habit consistent with the 5600 overheating mechanism (§1). But it is a different chip on a different, smaller machine, so it is context, not evidence about the 5600's own chips. *[I]*

## Still to find
- The JSM-5600's exact **diffusion-pump model** (rough pump = ULVAC G-100 family; the **heater is now JEOL-confirmed at 100 V 600 W, PN 781172900**; a 6060 JEOL pump used Santovac 5 — the 5600's own DP fluid is still unconfirmed).
- Filipe's own machine's **TP1/TP2/TP3 and the vacuum reading at each set point**, to compare with the JSM-5800LV's TP1 2.754 / TP2 1.584 ([owners-and-repairs](owners-and-repairs.md#set-points-tp1-and-tp2)).
