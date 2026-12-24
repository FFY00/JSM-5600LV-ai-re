# The PC software and the PC

What the web knows about JEOL's program for this family, the connection to the PC, and ways to keep it running. Searched on 2026-12-23, and again with [other search engines](README.md#search-engines-and-archives) on 2026-12-24. Quality marks are explained in the [README](README.md).

## The short answer

1. **JEOL's program works on 32-bit Windows 7 with a real microscope.** Shown in 2026 on a JSM-6060, a close relative. It needs an old Adaptec card, an ASPI driver and compatibility mode "Windows XP SP3". [Source 1](#1-a-jsm-6060-back-to-life-on-windows-7)
2. **The FlashPoint capture card can be replaced by a cheap USB video adapter.** The same owner wrote a replacement `FP3D32.DLL`. The code is not published.
3. **A Linux PC can pass JEOL's commands to a real JSM-5600.** Another project did it and published a recording. [Source 2](#2-linux-connected-to-a-real-jsm-5600)
4. **That recording is the first real data from this model that we have.** It agrees with our pages: software 5.26 cannot control a microscope with an old FIS.
5. **No newer JEOL software for the JSM-5600 was found.** 5.26 is the newest version found that names it.
6. **JEOL's program takes the live picture from an S-Video input.** So a cheap adapter with an S-Video input should fit the cable from VIDEO 1. [Details](#which-input-jeol-uses)
7. **Check the battery of the PC's main board, and write down the BIOS settings.** An empty battery stopped a JSM-5600 in October 2026, and it looked like a dead capture card. [Source 8](#8-a-jsm-5600-on-windows-xp-dead-and-repaired-in-october-2026)
8. **A JSM-5610LV froze and HT could not be switched off from the PC.** Only switching the microscope off helped. [Source 5](#5-a-jsm-5610lv-that-freezes-with-ht-on)

## What it means for Filipe's microscope

| Point | Consequence |
|---|---|
| New PC with 32-bit Windows 7 | Realistic. Use a separate disk and keep the old PC until everything works |
| 64-bit Windows | The JSM-6060 owner failed with it. Drivers for the SCSI cards exist, so the obstacle is probably ASPI *[I]*. [iMekugi](#aspi-replacements) may solve it, but only [after a change](communication.md#imekugi-loses-commands). Not tried by anyone we found |
| Live picture | **Any adapter for black and white composite video should do.** The signal is a normal 525-line TV signal at 15.75 kHz by [JEOL's manual and our analysis](../Boards/NP-image-memory/GALs/README.md#tv-timing). Take it from VIDEO 2, the BNC socket. A small monitor there shows the picture without any PC |
| No capture card | The program runs if the FlashPoint drivers are **not** installed. If they are installed without the card, it crashes |
| Old FIS | Does not concern Filipe: V3.14 accepts the commands of 5.26 |

## First-hand reports

### 1. A JSM-6060 back to life on Windows 7

[wiki.recessim.com, JEOL JSM-6060](https://wiki.recessim.com/view/JEOL_JSM-6060), work log from September to October 2026. First-hand, with pictures. A relative: its program window looks the same as that of 5.26.

| Observation | Compared with our pages |
|---|---|
| Works with 32-bit Windows 7 Pro, AHA-2940, ForceASPI. All programs need compatibility mode XP SP3 | New. Answers "does it run on Windows 7", for a relative |
| 64-bit Windows 7 did not work | New |
| Microscope is SCSI ID 0, PC is ID 7. **Restart the PC after switching the microscope on,** so that the card finds it | Fits |
| `Option.exe` on the disc switches on panel and motor stage, and asks for the COM ports. Nothing to set in Windows | Same program on Filipe's disc |
| **Panel and stage need a straight cable, female to female.** A null modem cable does not work | Fits the straight wiring in the [stage drawing](../Boards/EF-motor-stage/STAGE-JV4.01/1-hardware.md) |
| Its version has `MS.EXE` and `MS5.EXE` for the two kinds of motor stage. Only one worked with that stage | 5.26 has only `MS.EXE` |
| A replacement `FP3D32.DLL` in the SEM folder shows a USB camera or video adapter in JEOL's window. Scans and freeze worked | We have a [stand-in without picture](../Software/tools/virtual-sem/README.md) |
| A DLL in the SEM folder records all SCSI traffic and passes it on | Possible in the same way with 5.26, see [our interface](../Software/tools/virtual-sem/interface.md) |
| Taking off the water sensor stops the machine, EVAC and VENT flash, the PC shows a message | Fits |

The page links no program code. Its other pages and pictures were checked too.

### 2. Linux connected to a real JSM-5600

[github.com/CyantusLYX/jsm5600-reverse-eng](https://github.com/CyantusLYX/jsm5600-reverse-eng), January to February 2026, in Chinese. **The same model** and the same software, 5.26. JEOL's program runs in Wine. A replacement `wnaspi32.dll` sends each command over the network to a Python program, and that one to the SCSI card.

First-hand recordings. The explanations were partly written by an AI and are partly wrong. **The repository has no licence, so its code must not be reused.** We only describe it. The Wine changes alone are marked LGPL.

| In the recording | Meaning |
|---|---|
| FIS answers **Ver1.21** | A version we did not know. Terminus has 1.32, Filipe 3.14 |
| `CC 80` and `CC 81` give the same answer, `02 00 00 80` | **Confirms our reading of V1.32:** old FIS versions do not know `CC 81` and repeat the table size. 128 values here, 142 in V1.32, 152 in V3.14 |
| Voltage, HT, vent and evacuate all "succeed" and nothing happens | **As [we predicted](../Communication/pc-to-hardware/README.md) for old FIS versions.** 5.26 sends with `FA`. V1.32 answers "good" and drops it *[tested in the emulator]*, V1.21 probably does the same *[I]*. In the recording of 1 February the bridge may not have passed on the data of `FA` either |
| After switching on, the first command fails with sense key 6, code 29 | The normal "power on" message. The program must see it, or it never asks for the vacuum state. **Only the excerpt in the project's report is a real recording of it.** The later bridge makes this answer up itself, because Linux takes the real one away, by its comments |
| Vacuum state 5 for 109 s, 2 for 96 s, then 3 for more than 125 s | Vented for 109 s, PRE EVAC 96 s, then EVAC, not finished when the recording ends. **PRE EVAC is the only complete pumping time from a real machine so far.** [Details](../Communication/pc-to-hardware/6-real-recording.md) |

#### How it works, compared with our simulator

| Part | Their project | Our [virtual-sem](../Software/tools/virtual-sem/README.md) |
|---|---|---|
| JEOL's program | Wine 11.2 with five changes for 16-bit parts | Normal Wine. 5.26 runs without changes when [copied by hand](../Software/5.26/9-other-computers.md#installing-by-hand), so the changes are not needed for it |
| SCSI | Replacement `wnaspi32.dll`, network port 9999 on the same PC, Python program, Linux SCSI device `/dev/sg` | The same idea, but **ends in a simulator**. The step to a real SCSI device is missing |
| Longest wait for one command | 1.2 s, can be changed | JEOL's program itself allows 5 s |
| Live picture | A separate window reads a USB video adapter and lies over JEOL's program | None |
| Capture card | `fp3d32.dll` that does nothing | The same |
| Answers without a microscope | Few, partly guessed | From the analysed firmware |

#### Is this a practical way to run the microscope without an old PC?

**Promising, but nobody has shown it working completely.**

| Step | State |
|---|---|
| Linux PC reaches FIS through a SCSI card | Shown on a real JSM-5600 |
| JEOL's program starts and reads values | Shown on a real JSM-5600 |
| It controls HT, vacuum and lenses | **Not shown.** Failed there, most likely because of the old FIS. Filipe's V3.14 takes these commands in our [firmware test](../Communication/pc-to-hardware/README.md) |
| Frozen pictures, long transfers | Not shown |
| Live picture by USB adapter | Written, no proof of a real picture. Works on the [JSM-6060](#1-a-jsm-6060-back-to-life-on-windows-7) under Windows |

For Filipe the 32-bit Windows 7 way is better proven today. The Linux way needs no old Windows and records everything. Both need a SCSI card and leave the old PC untouched as a fallback.

**The authors blame the lost "power on" message.** That fault was real, but by our analysis it is not the main one *[I]*. The three messages that are then missing are only questions to EVAC, and EVAC pumps without them. The larger cause is `FA`, see the [comparison with V1.32](../Boards/NM-image-processor/FIS-V1.32/2-operation.md#compared-with-a-real-jsm-5600).

| Way to reach the boards of an old FIS | Result with V1.32 in the emulator |
|---|---|
| Contents of `FA` sent as SCSI commands of their own, as the last published version does | **Nothing reaches the boards** |
| The same message, followed by `00`, sent with `C0` | Works |
| Software 4.04 instead of 5.26 | Does not help, it uses `FA` too |

**For us it answers a question:** a bridge between `wnaspi32.dll` and a Linux SCSI device is fast enough for the start and for minutes of reading values. Pictures are not proven.

### 3. A JSM-5600LV in a garage

[williamivy.com, Garage SEM](https://www.williamivy.com/posts/garage-sem/), undated, unfinished: the page ends before the first power-on. First-hand. **The same model.**

| Observation | Compared with our pages |
|---|---|
| JEOL also used **Matrox Orion** and Euresys Picolo cards besides the FlashPoint | New. A label on this PC names the Matrox. Look at the card in the PC before searching for drivers |
| The owner bought a Picolo with BNC input for RS-170 | RS-170 is a guess in the text, from what the three cards have in common. **It agrees with [our chip analysis](../Boards/NP-image-memory/GALs/README.md#tv-timing)** |
| No Windows could be installed until **bulging capacitors** on the mainboard were replaced | Good advice for any PC of 2000 |
| The software of the JSM-5610LV installs under Windows XP. Not yet tried with the microscope | The same software family as 5.26. **The text gives neither the version nor the address of the FTP site** it came from |
| "The video signal is not standard" (another owner told the author) | **Probably wrong for this model.** JEOL's manual and our chip analysis say normal TV video, and a cheap adapter shows it on the JSM-6060 |
| Two floppies unlock options for added boards | Fits the [floppies](../Software/JSM-5600-floppies/README.md) |
| Read out all chips first, with a self-made adapter for the H8 processors | Same plan as ours |

### 4. University manual, JSM-5600

[Kumamoto University](https://www.msre.kumamoto-u.ac.jp/wp/wp-content/uploads/2021/08/sem_jsm5600.pdf), 2005, in Japanese. First-hand. The PC runs Windows 95. **Already in 2005 no replacement PC could be bought:** the text warns that a dead PC means the end of the microscope. It says to switch the microscope on first, wait about 30 s until a message about the input link disappears from the display, and then start the PC.

### 5. A JSM-5610LV that freezes with HT on

[Paper of 2008](https://clara.nz/docs/hardware/Jeol/JSM-5600LV/External/Daily-Maintenance-and-Familiar-Faults-Clearance-of-JSM-5610LV.pdf), 分析测试技术与仪器 vol. 14 no. 2, pages 125 to 126, in Chinese. First-hand, from a university that runs one. **The closest relative, with the same kind of software.** Read in translation, the HT line checked in the original.

| Fault | Cause and cure in the paper | Compared with our pages |
|---|---|---|
| **Everything stops: focus, magnification, and above all the HT button. HT cannot be switched off** | "Changing the magnification too fast" and similar. Switch the microscope off and on | **The first real report that looks like our [stuck bus](../Communication/inter-board-bus/README.md).** Our tests show that a stuck board can block HT OFF. That it was the same fault is a guess *[I]*. The paper does not say whether the PC or the microscope hung. **Fast magnification changes did not repeat it** in our simulation, without the PC program: HT OFF always worked, but up to 5.8 s late. *[E: [120 test series with Filipe's versions, 48 with terminus'](../Boards/CD-electron-optics/EOS-V1.34/3-troubleshooting.md#can-fast-magnification-changes-hang-the-microscope)]* |
| Z shows 0, and automatic focus, contrast and stigmator do nothing | A/D converter **MP8775AN** dead. Replaced | Fits: [this chip](automatic-functions.md#mp8775-to-tlc5510a) serves both the video and the height sensor |
| Picture trembles, its lines do not meet | Dynamic focus was on by mistake. Switch it off | Look at this before opening anything |
| Picture trembles only above spot size 17 | Filament about to break. Replaced | |

**The same model as Filipe's freezes too.** A [JSM-5600LV in Dalian](owners-and-repairs.md#six-faults-of-a-jsm-5600lv-in-14-years) froze often (paper of 2013, read in full). Switching everything off for 5 to 10 minutes cured it. The authors blame heat, which is their guess. They do not say whether HT was on.

**HT may still be on while the program is frozen,** even if the window looks dead. Do not open the gun or touch the high voltage parts until HT is known to be off.

**What to do if the program freezes with HT on:** do not wait for the HT button. See [ways to switch HT off](../Boards/BJ-high-voltage/HT-V1.21/README.md#how-to-switch-ht-off-and-what-protects-you-if-that-fails).

### 6. A JSM-5910 controlled over the network

[Start-up](https://case.fiu.edu/earth-environment/research/fcaem/_assets/sem-startup-procedures.pdf) and [operating instructions](https://case.fiu.edu/earth-environment/research/fcaem/_assets/sem-general-operating-procedures.pdf) of Florida International University, undated. First-hand. A relative with the same program window.

- JEOL's program is controlled from far away with the free program VNC.
- **The live picture does not come through VNC.** The window stays pink there. A separate small box, an Axis 2400 video server, sends the picture. It takes normal composite TV video, so this is one more sign that **the video output is a normal TV signal.** *[I]*
- Frozen pictures do come through VNC.

⚠ Whoever has the VNC password can switch on HT. Use it only inside your own network. *[I]*

### 7. Seen only as search results

These pages refuse automatic reading. **Open them yourself, they are worth it.**

| Page | What the search result shows |
|---|---|
| [Reddit, "Jeol JSM-5600 Computer Setup"](https://www.reddit.com/r/electronmicroscopy/comments/k0gmuz/jeol_jsm5600_computer_setup/), about 2020, more than 10 comments | **The same model.** Hard disk dead, Windows 7 and JEOL's software installed again, the program does not find the microscope. The answers were not read |
| ResearchGate, "JEOL JSM 6510 SEM startup problem?", 11 April 2023 | Program `SemMain`, message "Not found SEM". **The same words as in [5.26](../Software/5.26/3-messages-and-troubleshooting.md)** |

### 8. A JSM-5600 on Windows XP, dead and repaired in October 2026

[First post](https://x.com/tsuyu2011/status/2112326426942992769), 20 October, and [the solution](https://x.com/tsuyu2011/status/2113449083063201799), 23 October 2026, from a university laboratory in Japan, in Japanese. First-hand, read in full. **The closest case to Filipe's found so far:** a JSM-5600 of 1998, changed to Windows XP and the JSM-5610 software.

**The working PC:** Dell Precision 390, Windows XP. **Capture card Integral 9400-00110 Rev. D,** PCI, © 1999, with a 25-pin socket for the picture and a 15-pin VGA socket for the monitor. The PC also holds an NVIDIA Quadro FX 550 that has no monitor.

| Step | What happened |
|---|---|
| 1 | **The battery on the PC's main board (CR2032) was empty,** and the BIOS lost its settings |
| 2 | The BIOS now sent the picture to the NVIDIA card. The monitor on the Integral card stayed black |
| 3 | "Primary Video" set back to PCI, and the unused NVIDIA card removed |
| 4 | Monitor only 640 × 480, no SEM picture. Device Manager showed the Integral card with an error: first noted as code 10, later as code 12, "not enough resources" |
| 5 | Unused devices switched off in the BIOS: no help |
| 6 | **NVIDIA card put back, still unused: everything worked again** |

The card was never broken. The owner does not know why step 6 helps.

**What to do on your own PC:**

- **Write down or photograph all BIOS settings now,** and replace the battery before it is empty.
- Note which cards are in which slots. Do not remove one because it seems unused.
- A black monitor after a long pause: first check the battery, then "Primary Video", then the monitor socket. Only then suspect the capture card.

It also shows two things that we did not know:

- **This card works under Windows XP with the JSM-5610 software,** on a PC of about 2006. The post does not name the FlashPoint model or the driver.
- The card number to search for is **9400-00110**. Several were offered on eBay in 2025 and 2026. The owner saw more than 100,000 yen. *[search results only]* **Whether Filipe's PC has the same card is not known.** Read its label first.

## What JEOL says about the PC

From the [instruction manual of the JSM-6510](https://clara.nz/docs/hardware/Jeol/JSM-6510LV/JSM-65102E_instruction_manual.pdf). *[JEOL document. A later relative on newer Windows. Good practice for the 5600 too, I]*

| Rule | Reason given |
|---|---|
| After an error message: close Windows, switch the PC off, **reset the operation switch of the microscope,** then start the PC | Fits: FIS and PC must start in this order |
| No screen saver, no standby, no hibernation | The PC may hang or the picture is lost |
| Windows firewall and automatic updates off | The microscope may not work. *[I: the programs talk to each other over the network]* **Then keep the PC off the internet** |
| Do not change screen size, colours or font size, do not log off while the program runs | The program may fail |
| Do not add boards or other programs | The same |

Its list of messages agrees with ours in two points that we knew only from program code:

- "Filament burn-out" means no load current although the heating is at **80 hex** or more. The same limit as in our [HT firmware](../Boards/BJ-high-voltage/HT-V1.21/2-operation.md#filament-monitor).
- "Filament failure" means more than **150 µA**. Look for a whisker on the filament.

## Versions of the software

| Version | Known from | Notes |
|---|---|---|
| **2.05** | The installation CD of another JSM-5600LV owner, [post of December 2007](owners-and-repairs.md) | **Older than 4.04** *[I, from the number]*. Still used by that owner in 2020. It may be the kind that fits an old FIS such as V1.32, because 4.04 and 5.26 do not. **That is only a guess:** nobody has looked at its files |
| 4.04 | Filipe's disk backups | JSM-5600, Windows NT 4 |
| **5.26** | Filipe's disc, and [Internet Archive](https://archive.org/details/jeol-jsm-5610-e-ver-526.tar) since 2022 | JSM-5600, 5600LV, 5610, 5610LV. Not downloaded, so not compared |
| 8.20 | [ResearchGate question](https://www.researchgate.net/post/Jeol_software_for_jsm_6390_scanning_electron_microscope_ver_820_does_not_start_on_windows_XP), seen only in search results | JSM-6390. The program is still called `jsm5000.exe`. A bad hard disk was the cause of the trouble there |
| Unknown | [JEOL's page of January 2002](http://web.archive.org/web/20020110054850/http://www.jeol.co.jp:80/hi-performance/sem/jsm5600.html), in Japanese | **JEOL document:** the JSM-5610 and 5610LV came with Windows 2000 and network support. The page still has the file name `jsm5600.html` |
| Unknown | [JEOL's page of 2003](http://web.archive.org/web/20031227014217/http://www.jeol.co.jp:80/english/products/product/jsm-lv-series/jsm-5510lv/index.htm) | **JEOL document:** JSM-5510LV with Windows 2000, Ethernet, live picture 640 × 480, stored pictures 1280 × 960 |
| Unknown | [Microwiki](https://microwiki.org/wiki/index.php/SEM_I-O) | JEOL sold an upgrade from 5600 to 5610 for about a year. "As far as I know" only software, Windows 95 to XP. Second-hand, and may come from an owner of one of these machines |

A [dealer's list](https://caeonline.com/buy/jeol/jsm-5600lv) names two used JSM-5600LV with "Windows 7". No details, so weak evidence.

**JEOL's own support:** in Japan the PC upgrades for the JSM-6390, JSM-6490 and JCM-5700 [ended in March 2019](https://www.jeol.co.jp/news/detail/20170929.2207.html). JEOL gave two reasons: 64-bit PCs, and control parts that are no longer made. There is no version for Windows 10. The JSM-5600 is older and not mentioned. *(Read in search results, the page itself did not load.)*

**Commercial way out:** [SEMTech Solutions](https://www.semtechsolutions.com/product/win11-jeol-jsm-5600lv-refurbished-sem/) replaces power supplies, SEM and vacuum control boards and PC of a JSM-5600LV by its own system with Windows 11. It does not keep JEOL's electronics.

## Network control

| Source | What it says |
|---|---|
| [Odemis](https://github.com/delmic/odemis/blob/master/install/linux/usr/share/odemis/hwtest/secom2-sim-jeol-excs.odm.yaml), open microscope software by Delmic | An example file controls a JEOL JSM-IT300 over the network with a driver called `EXCSSEM`. Port **22300** stands in a comment |
| [JEOL USA](https://www.jeolusa.com/RESOURCES/Electron-Optics/Documents-Downloads/automated-imaging-solutions-for-sem) | Newer microscopes have an official interface for Python and C#. JEOL gives out the description on request |

**Port and name are the same as in Filipe's CD folder `EXCS_V116`,** where [`EDSI.EXE`](../Software/5.26/11-network-control.md) listens on 22300. So the interface of 2003 seems to have stayed in use for more than ten years *[I]*. The driver itself is not in the public source, so the commands could not be compared.

[NPGS](https://www.jcnabity.com/micr_con.htm), a lithography program, also offers drivers for JEOL by a search result. The page did not load. No text of an EDS maker about its link to a JSM-5600 was found.

## Connecting the PC

### SCSI cards

| Card | Windows 10 and 11, 64-bit |
|---|---|
| AHA-2940 types U, UA, AU, UW | Work with an unsigned driver made by users |
| AHA-2940U2W | Listed both as failing and as working. Needs its own driver |
| **29160** family, the kind in Filipe's PC of 2002 *[I: from its driver name]* | Mostly reported working, also on Windows 11. Two readers failed |
| 29320LPE, for PCI Express | Works with Adaptec's signed Windows 7 driver |
| 20160 | Reported not working |

Source: [savagetaylor.com](https://www.savagetaylor.com/2018/02/11/scsi-on-windows-10-adaptec-aha-2940-adaptec-29xx-ultra-or-aic-7870-adaptec-78xx/), updated in 2026. First-hand for two cards, the rest from readers. All with disks and similar devices, not with a microscope.

### ASPI replacements

| Program | Notes |
|---|---|
| [iMekugi](https://github.com/Tchan0/iMekugi), open source (GPL 3) | **The most promising, but [it loses commands unless it is changed](communication.md#imekugi-loses-commands).** A `wnaspi32.dll` for present Windows. Can also send the commands over the network to a Windows or Linux PC with the SCSI card, and can record them. Last change 2023. Not tried with a microscope |
| [ForceASPI](https://radified.com/aspi/forceaspi.htm) | Installs Adaptec's own driver 4.60. Only for 32-bit Windows. **Works with a JSM-6060** |
| FrogAspi | Old. Its site is gone by several reports |

⚠ **iMekugi's instructions mention no password for the network.** Whoever reaches the port could control the high voltage *[I]*. Use a direct cable.

### Virtual machines

- **VMware Workstation can hand one SCSI device to Windows XP.** This works for [old scanners](https://negmaster.com/blog/howto/how-to-set-up-a-virtual-machine-for-vintage-scsi-scanners/) that need ASPI. The card must work in the host system first.
- VirtualBox dropped PCI pass-through in version 6.1. *(Search result only)*
- No report about a microscope was found. iMekugi or Wine with a replacement DLL need no such trick.

### Without a PC card

[SCSI2Pi](https://www.scsi2pi.net/en/initiator.html): a Raspberry Pi with a SCSI board sends any single command, for example `s2pexec -i 0 -c 12:00:00:00:24:00`, which only asks for the name. **A cheap way to test whether FIS answers,** without JEOL's software. Not tried with a microscope.

## Capture cards

| Source | What it says |
|---|---|
| [VISIONx](https://www.visionxinc.com/downloads/flashpoint_3d_installation.pdf), a dealer of these cards | **FlashPoint 3D driver for Windows 2000 and XP is described:** choose `s3Savage.inf` in the folder `WinNT`. The card then appears as "S3 Savage". The onboard graphics may have to be switched off. The dealer's [download page](https://www.visionxinc.com/machine-vision/fp3dinstall.html) offers version 1.54. Not downloaded |
| [Vision Systems Design](https://www.vision-systems.com/cameras-accessories/article/16736167/frame-grabber-comes-in-dual-formats-the-flashpoint-3d-plus-video-frame-grabber-is-available-in), 1999 | FlashPoint 3D **Plus**: PCI or AGP, takes NTSC, PAL and RS-170 |

1.54 is also the setup version on Filipe's PC in 2002. **The dealer's text fits the older card:** `s3Savage.inf` is the file name of the FlashPoint 3D driver on Filipe's disc, the 3Dx uses `S3SAVMX.INF`. 

**The maker's manual of 2001 settles most of it:** *[maker document]*

| Question | Answer |
|---|---|
| Windows | 95, 98, NT with Service Pack 3, **2000** and ME, for the FlashPoint 3D and the 3Dx. The text is older than XP |
| Driver folder on the maker's disc | `WinNT\3D` for both NT and 2000. **So the NT driver of the 3D was also meant for 2000.** Whether that holds for the older one on Filipe's disc is not tried |
| XP | Only the dealer's text says so |
| Inputs | Composite and S-Video on all models. RS-170 only on Plus and Pro, not on Lite |
| Video standard | NTSC is the default, PAL can be chosen |

### Which input JEOL uses

**S-Video, input 1, NTSC.** `adjust.ini` says `TYPE=1`, `SOURCE=1`, `STANDARD=0` in `[VIDEO]`, on Filipe's machine and on the disc. 5.26 passes the three numbers straight to the card's driver. *[D: 512813 to 512939]* Their meaning is in the [driver's source code](#the-drivers-source-code): type 0 is composite, 1 S-Video, 4 RS-170. Standard 0 is NTSC, 1 PAL.

| What follows | Mark |
|---|---|
| **VIDEO 1 on the microscope is an S-Video socket with the picture on the brightness pair.** The [drawing](../Boards/NP-image-memory/image-circuits.md#connectors) looked like it. The software now says the same | *[S: 48; D; I]* |
| An S-Video cable from VIDEO 1 to a USB adapter should show the live picture without JEOL's card. Set it to NTSC | *[I, not tried]* |
| Inputs count from 0, so this is the **second** S-Video input: pin 17 (Y2) and pin 5 (C2) of the 25-pin socket on a FlashPoint 3D Plus or Pro. The Lite has only one | *[maker's manual; the counting is I]* |
| Another card or input needs other numbers in `[VIDEO]` | *[D]* |
| 5.26 also has a place where it selects **composite, input 1,** with fixed numbers. Probably for the camera in the chamber | *[D: 50B085; purpose I]* |

**No picture, everything else fine?** Check that `[VIDEO]` still has these numbers, then the cable.

### The driver's source code

[scitech-snap-graphics](https://github.com/kendallb/scitech-snap-graphics/tree/master/private/src/ihv/integral), published in July 2020 by the former maker of SciTech's graphics drivers. The folder holds the **complete C source of Integral Technologies' library `FP3D32.DLL`,** for Windows and Linux. 56 files, read, not compiled.

- It names every function, its parameters and all card settings. **All a replacement `FP3D32.DLL` with a real picture needs to know.** 5.26 uses 16 of the functions: start, stop, set input and window, live on and off, copy the picture.
- It knows the FlashPoint 3D (`8A20`) and 3Dx (`8C12`).
- **⚠ Do not reuse the code.** The repository is marked BSD, but the files carry Integral's copyright, and the publisher writes that much of it came under secrecy agreements that have "likely expired". Whether Integral agreed is unknown. We use only facts from it.

Local copy, not published: `downloads/software/flashpoint-src/`.

A computer with its own graphics needs care: the [maker's note](http://web.archive.org/web/20030808200101/http://www.integraltech.com:80/art/downloaded%20from%20current%20site/fp3dx/tech%20notes/3dx%20%20dell%20optiplex.pdf) for a 3Dx in a Dell Optiplex with Windows 2000 needs VGA mode and 18 steps.

**The maker's old site is in the Internet Archive.** Integral Technologies is gone, but its site of 2002 and 2003 was saved with these files. *Only the manual and two notes were read. No program was downloaded or tried.*

| File | Saved |
|---|---|
| FlashPoint 3D user manual, September 2001 | [2003-08-09](http://web.archive.org/web/20030809003823/http://www.integraltech.com:80/art/downloaded%20from%20current%20site/fp3dx/documents/FP3D%20User%20Manual%20(9-01).pdf) |
| `FP3D_Setup_v2.exe`, newer than the 1.54 on the PC | [2003-08-08](http://web.archive.org/web/20030808155307/http://www.integraltech.com:80/art/downloaded%20from%20current%20site/fp3dnew/FP3D_Setup_v2.exe) |
| FlashPoint 3Dx setup 2.0.3 | [2003-02-10](http://web.archive.org/web/20030210010252/http://www.integraltech.com:80/art/downloaded%20from%20current%20site/fp3dx/software/FlashPoint%203Dx%20Setup%20Version%202.0.3.exe) |
| Linux driver for the FlashPoint 3D, 1.0-1 | [2002-12-22](http://web.archive.org/web/20021222145556/http://www.integraltech.com:80/art/downloaded%20from%20current%20site/legacyproducts/flashpoint%203D/software/FlashPoint3D-1.0-1.i386.rpm) |

The programming kit was behind a password there and was left alone.

Local copy of the manual, not published: `downloads/flashpoint-3d-user-manual-2001.pdf`, SHA-256 `e529bd2a1a5d22add8cc0629cfcf2418da66e602f9dda9d051909c0f4330d0ad`.

## Picture files

- **No description by JEOL was found.** Our [file format page](../Software/5.26/8-file-formats.md) is more complete than anything online.
- The text file next to each picture kept its form for decades: a [newer example](https://github.com/delmic/odemis/blob/master/src/odemis/dataio/test/jeol_example_sem.txt) in Odemis has the same `$CM_` and `$$SM_` lines, only many more.
- For the scale, use `$$SM_MICRON_BAR` (length in pixels) and `$$SM_MICRON_MARKER` (what it stands for). The [Bath data set](https://researchdata.bath.ac.uk/686/) explains them in this way, for a JEOL TEM.
- Bio-Formats reads other JEOL formats (`.dat`, `.img`, `.par`), not these. Normal picture programs open them.

## Questions left

| Question | Who could answer |
|---|---|
| Does version 2.05 send board messages with `C0`? | Its `SEM32.DLL` |
| Versions between 5.26 and 8.20, and what changed | Owners of a JSM-6x60 or 6390 |
| Does the replacement `FP3D32.DLL` work with 5.26? | The JSM-6060 owner, or a test |
| Does a USB adapter on VIDEO 1, S-Video input, show the picture? | A test at the microscope. Needs no JEOL software |
| Do 5.26 and iMekugi work together? | A test with the [simulator](../Software/tools/virtual-sem/README.md) |
