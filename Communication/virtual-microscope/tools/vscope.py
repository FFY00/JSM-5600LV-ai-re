"""A whole JSM-5600LV in software: the JEOL PC programs and all board programs of Filipe's microscope, connected as in reality.

    SEMMGR32.EXE + SEM32.DLL (5.26) --SCSI--> FIS V3.14 --RS485 wire, bit by bit--> AUTO V2.05, EOS V1.34, HT V1.21, EVAC V2.01, LV V1.07

Real:      all eight programs, the bus at bit level, the SCSI commands, the HT READY line, the lens and detector registers that EOS and
           AUTO share, and the settings files of this microscope (System Backup floppy).
Models:    the SCSI chip (from the NEC manual), the main window (its few rules from Jsm5000.exe are in class Scope), picture frames.
Invented:  vacuum plant, gun, sample and detector gain. So pump times, currents and picture quality are NOT evidence.
Missing:   the complete EVAC V2.07 dump. V2.01 stands in for it.
Used by sessions.py. Needs python3 with unicorn and pefile, gcc, and JEOL's files unpacked with Tools/isz_extract.py.
"""
import ctypes as C, glob, importlib.util, math, os, random, struct, sys
sys.dont_write_bytecode = True
HERE = os.path.dirname(os.path.abspath(__file__)); OUT = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
sys.path[:0] = [HERE, os.path.join(OUT, 'Communication/inter-board-bus/tools'), os.path.join(OUT, 'Tools'), os.path.join(OUT, 'Boards/FH-vacuum/EVAC-V2.01-in-FFY00/tools')]
import cobus, busdecode, pc as pcmod
from ffy00_v201 import Sem, FFY, ST


def load(name, path):
    spec = importlib.util.spec_from_file_location(name, os.path.join(OUT, path)); m = importlib.util.module_from_spec(spec)
    sys.path.insert(0, os.path.dirname(spec.origin)); spec.loader.exec_module(m); sys.path.pop(0); return m
fis314 = load('fisemu314', 'Boards/NP-image-memory/FIS-V3.14/tools/fisemu314.py')
board = load('auto_board205', 'Boards/CD-electron-optics/V50-AUTO-V2.05/tools/board.py')
FLOPPY = glob.glob(os.path.join(OUT, '..', 'Software', 'JSM-5600 Floppies', '*System Backup Data'))
# frame time in s for each FIS scan mode: nominal times of the scan speeds, or a guess for the two fast ones [I]
FRAME = {0: .1, 1: .5, 2: 10, 3: 80, 4: 160, 5: 160, 12: 10, 13: 80, 14: 20, 15: .1, 16: .5}


class Fis(fis314.Machine):
    """FIS with the SCSI chip. The PC can select it at any moment, so a command also starts when the chip is made ready later."""
    def spc(s, p, v):
        super().spc(p, v); c = s.sc
        if p == 0x127 and s.armed and c and not c['go']: s.go(c)
    def go(s, c): c['go'] = True; s.armed, s.conn = False, True; s.raise_irq(0x73)
    def begin(s, cdb, data=b''):
        r, s.armed = s.armed, False
        c = super().begin(cdb, data); s.armed = r; c['go'] = False
        if r: s.go(c)
        return c


class Auto(cobus.AutoCore):
    """AUTO with its picture sampling (ports as in V50-AUTO-V2.05/tools/board.py) and the lens registers that it shares with EOS."""
    dac = board.Machine.dac
    def __init__(s):
        keep, cobus.fis.rom = cobus.fis.rom, cobus.auto205
        try: super().__init__()
        finally: cobus.fis.rom = keep
        s.reg = {b: {} for b in range(8)}; s.addr = {}; s.data = 0xFF
        s.pattern = s.mode = s.count = s.t2w = s.signal = s.passes = 0; s.t2, s.z, s.due = 30, 0x60, None
        s.sp = board.Specimen(); s.beam = lambda _: 1.0; s.tabv, s.tabh = board.find('CD-U65'), board.find('CD-U75'); s.sampling = True
        s.clock = lambda: 0.0
    def out2(s, p, n, v):
        if p == 0x06: s.uart.drive(v)
        elif p == 0x08: s.data = v & 255
        elif p == 0x0A:
            if v & 0x38 == 0x10: s.addr[v & 7] = s.data
            elif v & 0x38 == 0x20: s.reg[v & 7][s.addr.get(v & 7, 0)] = s.data
        elif p == 0x00: s.pattern = v & 255
        elif p == 0x04: s.mode = v & 255
        elif p == 0x0C: s.sample()
        elif p == 0xF80C: s.t2 = s.t2 & 0xFF00 | v & 255 if not s.t2w else s.t2 & 0xFF | (v & 255) << 8; s.t2w ^= 1
        elif p == 0xF80E and (v & 255) >> 6 == 2: s.t2w = 0
    def in2(s, p, n): return s.count if p == 0x02 else 0
    def sample(s):
        a, e = s.pattern & 15, s.pattern >> 4; n = (e - a + 1) * 128 if e >= a else 128; s.passes += 1
        if not s.sampling: return
        if s.mode & 2: buf = bytes([s.z] * (2 * n))
        else:
            s.sp.prepare(s); buf = s.sp.line([(s.tabh[a * 128 + i] / 128 - 1, s.tabv[a * 128 + i] / 128 - 1) for i in range(n)], s.mode & 8)
        s.mu.mem_write(0x8000, bytes(buf)); s.count = n; s.due = s.clock() + 4 * n * s.t2 / board.TIMER_HZ


class Scope(Sem):
    """The microscope with its PC. Vacuum plant, HT READY line and LV chamber come from Sem (EVAC-V2.01-in-FFY00/tools)."""
    def __init__(s, sw=None, boards=FFY, hot=True, s2=(1, 7), model='JSM-5600', floppy=True, ini=(), mgr=True, scsi_id=4):
        cobus.MAKE.update(FIS314=lambda: Fis(scsi_id=scsi_id), AUTO205=Auto)
        super().__init__(s2=s2, hot=hot, boards=boards)
        s.id, s.pcon, s.scsi_log, s.said, s.gunbest, s.inwire = scsi_id, True, [], [], (0x98, 0x70, 0x88, 0x78), False
        s.x, s.a = s.w['EOS'], s.w['AUTO']; s.join(); s.frame_due = s.part = 0; s.fmode = None; s.stuck = False; s.maxlag = 0; s.dec = busdecode.Decoder(); s.fed = 0; s.taken = False
        sw = os.environ.get('SEMSW') if sw is None else sw
        s.pc526, s.pcargs = None, (sw, model, ini, mgr, floppy)
        if sw: s.new_pc()
    def new_pc(s):
        """A freshly started PC: only the settings files on its disk are left. Start its programs with pc_start."""
        sw, model, ini, mgr, floppy = s.pcargs; disk = s.pc526 and s.pc526.ini
        extra = [('sem.ini', 'System', 'Type', model)] + list(ini)
        s.pc526 = p = pcmod.Pc(sw + '/lib/_SEM32.DLL', mgr and sw + '/sem/_SEMMGR32.EXE', sw + '/windows', s.device, s.advance, lambda: s.w.now)
        if disk: p.ini.update(disk); return
        if floppy and FLOPPY:                       # the settings of this microscope, as AdjInst.exe would restore them
            q = pcmod.Sem32.__new__(pcmod.Sem32); q.ini = {}
            for f in ('ADJUST.INI', 'AFCALIN.INI', 'GUNBIAS.INI', 'Lbg.ini', 'STIGMA.INI'):
                sec = None
                for l in open(os.path.join(FLOPPY[0], f), 'rb').read().decode('latin1').splitlines():
                    l = l.strip()
                    if l.startswith('['): sec = l[1:l.find(']')].lower()
                    elif '=' in l and sec is not None: k, v = l.split('=', 1); p.ini.setdefault(f.lower(), {})[(sec, k.strip().lower())] = v.strip()
        for f, sec, k, v in extra: p.ini.setdefault(f, {})[(sec.lower(), k.lower())] = v
    # ---- the parts of the boards that touch each other
    def join(s):
        m = s.a.m; m.clock = lambda: s.a.now / 1e6
        s.nev = C.c_int.in_dll(s.x.L, 'nev'); s.x.L.emu_ev.restype = C.POINTER(Ev); s.blank = False
        m.beam = s.beam
    def beam(s, m):
        g = lambda a: m.reg[0].get(a, 0x80); b = s.gunbest; L = s.h.L.get_latch
        if s.h.peek(0xFFC1) & 0x80 or s.blank or not s.g[1]: return 0.0
        t = ((g(0x31) - b[0]) ** 2 + (g(0x35) - b[1]) ** 2) / 1800; q = ((g(0x30) - b[2]) ** 2 + (g(0x34) - b[3]) ** 2) / 3200
        return math.exp(-t - q) / (1 + math.exp(-(L(1) - 0x40) / 4))
    def eos_io(s):
        n = s.nev.value
        if not n: return
        e = s.x.L.emu_ev(); r = s.a.m.reg
        for i in range(n):
            k, a, b = e[i].kind, e[i].a & 0xFFFF, e[i].b
            if k == 1: r[a >> 8 & 7][a & 255] = b
            elif k == 6:
                if a >> 8 == 0x4F: s.a.m.signal = a & 0x7F
                elif a == 0x4702: s.blank = False
                elif a == 0x4704: s.blank = True
        s.nev.value = 0
    def step(s):
        super().step(); s.eos_io()
        if s.stuck: s.g[0] = 1
        m = s.w['FIS'].m; f = m.ports.get(0x218), m.ports.get(0x216)
        if s.w.now >= s.frame_due:                      # end of a picture frame
            m.pend.add(7); s.frame_due = s.w.now + FRAME.get(s.fmode, .1)
        if s.pc526 and s.pcon and not s.inwire: s.poll()
    def sample_at(s, mm, kv, **k):
        """Put an invented sample at a distance. The right focus then comes from AUTO's own lens table (board.py, Scene)."""
        m = s.a.m; m.rom, m.t, m.mag = cobus.auto205(), 0.0, s.regs().get(0x50, 0x18); m.sp = board.Scene(m, kv, mm, **k); return board.expected_ol(m.rom, kv, mm)
    # ---- SCSI
    def scsi(s, cdb, data=b'', wait=5.0):
        """One SCSI command. The wire runs until FIS has answered. Returns (status or None, bytes, bytes taken)."""
        m = s.w['FIS'].m; was, s.inwire = s.inwire, True; t0 = s.w.now
        try:
            while m.sc is not None and s.w.now - t0 < wait: s.step()
            c = m.begin(cdb, data)
            while 'done' not in c and s.w.now - t0 < wait:
                t1 = s.w.now
                s.w.run(.01 - s.part, until=lambda: 'done' in c); s.part = s.part + (s.w.now - t1); s.other()
        finally: s.inwire = was
        m.sc = None
        if s.w['FIS'].on and cdb[0] == 0xC2 and cdb[1] == 0: s.fmode = cdb[4]; s.frame_due = s.w.now + FRAME.get(s.fmode, .1)
        return c.get('status'), c['in'], c['took']
    def advance(s, t):
        """Run the microscope for t seconds, also in steps below the 10 ms of step()."""
        if t >= .01: s.run(t); return
        s.w.run(t); s.part += t; s.other()
    def other(s):
        """The plant and the other links between the boards, every 10 ms."""
        if s.part < .00994: return
        s.part = 0; s.w.run = lambda t: None
        try: s.step()
        finally: del s.w.run
    def device(s, tgt, cdb, data, want):
        if tgt != s.id: return None, b'', b''
        if not s.w['FIS'].on or not s.link: s.run(5); raise pcmod.Late
        t = s.w.now; st, rd, took = s.scsi(list(cdb), data)
        if st is None: s.scsi_log.append((t, s.w.now, cdb, data, None)); raise pcmod.Late
        sense = s.scsi([3, 0, 0, 0, 18, 0])[1] if st == 2 else b''
        s.scsi_log.append((t, s.w.now, cdb, data, (st, sense[12] if len(sense) > 12 else 0)))
        return st, rd, sense
    link = True
    # ---- the PC
    def poll(s):
        s.inwire = True
        try:
            while s.pc526.pump():
                pass
        finally: s.inwire = False
    def dll(s, f, *a):
        """A function of SEM32.DLL, as the main window calls it."""
        s.ev_('PC: %s(%s)' % (f, ', '.join(map(str, a)))); was, s.inwire = s.inwire, True
        try: return s.pc526.call(f, *a)
        finally: s.inwire = was
    def pc_stop(s):
        s.ev_('PC software is closed'); s.inwire = True
        try: s.pc526.window(0x4C8, 2, 0); s.pc526.window(2, 0, 0)   # what the main window sends at a normal exit: sem_End, which saves the user file. Then WM_DESTROY of SEMMGR32.EXE
        finally: s.inwire = False
        s.pcon = False
    def pc_start(s):
        s.ev_('PC software starts'); s.inwire = True
        try: s.pc526.start()
        finally: s.inwire = False
        s.ev_('PC software is ready')
    def busy(s):
        """True while AUTO has the outputs (from 5D04 to 5D02), so while an automatic function runs."""
        o = s.w.tap.out
        for t, b, _ in o[s.fed:]:
            for i in s.dec.feed(t, b if b >= 0 else -b - 1) if b is not None else ():
                if i.kind == 'message' and i.data[2] == 0x5D: s.taken = {4: True, 2: False}.get(i.data[3], s.taken)
        s.fed = len(o); return s.taken
    def save(s, name):
        """The bus as a listening adapter would record it: time and byte, for busdecode.py."""
        with open(name, 'w') as f: f.writelines('%.4f %02X\n' % (t, b if b >= 0 else -b - 1) for t, b, _ in s.w.tap.out if b is not None)
    def regs(s): return s.w['FIS'].m.regs(True)


class Ev(C.Structure): _fields_ = [('t', C.c_double), ('kind', C.c_int), ('a', C.c_int), ('b', C.c_int)]
