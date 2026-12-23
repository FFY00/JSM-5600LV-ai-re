"""JEOL's PC software without Windows: SEM32.DLL together with SEMMGR32.EXE, the program that polls the microscope.

Sem32 (../../pc-to-hardware/tools/sem32emu.py) runs the library. Here the manager program is loaded next to it, so that the
real program code reads the registers, reacts to them and tells the main window what changed.
Real:     both programs, their window procedure, timers and messages.
Stand-in: Windows itself, and the main window (Jsm5000.exe, Visual Basic): it is only a list of the messages sent to it.
Not run:  the network server (port 22301), OKB.EXE and MS.EXE.
Time is the time of the simulated microscope: `clock` runs it, `now` reads it in seconds.
"""
import os, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'pc-to-hardware', 'tools'))
import pefile
import sem32emu
from sem32emu import *

NARGS.update(SetTimer=4, KillTimer=2, OpenMutexA=3, GetMessageA=4, LoadAcceleratorsA=2, LoadStringA=4, RegisterClassExA=1, LoadCursorA=2,
    LoadIconA=2, UpdateWindow=1, CreateWindowExA=12, LoadImageA=6, Shell_NotifyIconA=2, PostQuitMessage=1, DefWindowProcA=4, DestroyWindow=1,
    HeapSize=3, UnhandledExceptionFilter=1, ExitThread=1, ResumeThread=1, SetEvent=1, ResetEvent=1, SetScrollPos=4, SetScrollRange=5, EndDialog=2,
    DialogBoxParamA=5, GetDC=1, ReleaseDC=2, GetClientRect=2, DrawTextA=5, GetCursorPos=1, LoadMenuA=2, GetSubMenu=2, SetForegroundWindow=1,
    htons=1, htonl=1, ntohs=1, inet_addr=1, socket=3, bind=3, listen=2, accept=3, WSAStartup=2, WSACleanup=0, closesocket=1, WSAAsyncSelect=4,
    WSAGetLastError=0, recv=4, send=4, connect=3, gethostbyname=1, gethostname=2, shutdown=2, setsockopt=5, inet_ntoa=1, select=5,
    TrackPopupMenu=7, DispatchMessageA=1, TranslateMessage=1, TranslateAcceleratorA=3)
MGR, GUI = 0x5000, 0x6000                       # window handles
WNDPROC, TIMER, CREATE = 0x406743, 0x113, 1


class Idle(Exception): pass
class Late(Exception): pass                     # raised by the device when a command is not finished in time


class Pc(Sem32):
    def __init__(s, dll, exe, inidir, device, clock, now, log=None, ini=None):
        s.clock, s.now = clock, now
        s.timers, s.posted, s.gui, s.started, s.text, s.waitfail, s.ntls = {}, [], [], [], [], False, 0
        Sem32.__init__(s, dll, inidir, device, log)
        for f, sec, key, v in ini or (): s.ini.setdefault(f, {})[(sec.lower(), key.lower())] = v
        if exe: s.load(exe)
    def load(s, exe):
        pe = pefile.PE(exe); b = pe.OPTIONAL_HEADER.ImageBase; img = pe.get_memory_mapped_image()
        s.mu.mem_map(b, (len(img) + 0x3000) & ~0xfff); s.mu.mem_write(b, bytes(img))
        for d in pe.DIRECTORY_ENTRY_IMPORT:
            for i in d.imports:
                n = i.name.decode() if i.name else '%s%d' % ('aspi' if b'ASPI' in d.dll.upper() else 'sock', i.ordinal)
                if n in s.exp: a = s.exp[n]
                else: s.names.append(n); a = STUB + 4 * (len(s.names) - 1)
                s.mu.mem_write(i.address, struct.pack('<I', a))
        assert len(s.names) < 1024
        s.call('sem_SetGuiHandle', GUI)
        try: s.call(b + pe.OPTIONAL_HEADER.AddressOfEntryPoint)            # up to the message loop
        except Idle: pass
    # ---- what the main window would do
    def start(s): return s.window(CREATE, 0, 0)
    def window(s, msg, w, l): return s.call(WNDPROC, MGR, msg, w, l)
    def pump(s):
        """Handle what is due: posted messages, then timers. True if something was done."""
        if s.posted: m, w, l = s.posted.pop(0); s.window(m, w, l); return True
        t = s.now()
        for i, (ms, due) in list(s.timers.items()):
            if t >= due: s.timers[i] = (ms, max(due + ms, t)); s.window(TIMER, i, 0); return True
        return False
    # ---- Windows
    def w_GetTickCount(s): s.clock(.0002); return int(s.now() * 1000) + 60000
    def w_Sleep(s, n): s.clock(max(n, 1) / 1000)
    def w_WaitForSingleObject(s, h, ms):
        if s.waitfail and ms != 0xffffffff: s.waitfail = False; return 258                       # the SCSI command did not end in time
        return 0
    def w_TlsAlloc(s): s.ntls += 1; return s.ntls
    def w_SetTimer(s, h, i, ms, f): s.timers[i] = (max(ms, 10) / 1000, s.now() + max(ms, 10) / 1000); return i
    def w_KillTimer(s, h, i): s.timers.pop(i, None); return 1
    def w_CreateWindowExA(s, *a): return MGR
    def w_RegisterClassExA(s, *a): return 1
    def w_GetMessageA(s, *a): raise Idle
    def w_LoadStringA(s, h, i, p, n): s.mu.mem_write(p, b'\0'); return 0
    def w_GetStartupInfoA(s, p): s.mu.mem_write(p, bytes(68))
    def w_GetModuleHandleA(s, p): return 0x400000
    def w_PostMessageA(s, h, m, w, l):
        if h == MGR: s.posted.append((m, w, l))
        elif h: s.gui.append((s.now(), m, w, l))
        return 1
    def w_SendMessageA(s, h, m, w, l):
        if h == MGR: s.posted.append((m, w, l))
        elif h: s.gui.append((s.now(), m, w, l))
        return 0
    def w_socket(s, *a): return 0xffffffff                                     # no network
    def w_CreateProcessA(s, a, b, *r): s.started.append(s.cstr(b) or s.cstr(a)); return 0
    def w_OutputDebugStringA(s, p): s.text.append((s.now(), s.cstr(p).strip()))
    def w_aspi2(s, srb):
        try: return Sem32.w_aspi2(s, srb)
        except Late: s.mu.mem_write(srb + 1, b'\0'); s.waitfail = True; return 0      # still pending when the 5 s are over
