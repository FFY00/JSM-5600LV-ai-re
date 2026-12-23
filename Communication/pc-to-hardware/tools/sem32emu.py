#!/usr/bin/env python3
"""Run JEOL's SEM32.DLL (PC software 5.26) without Windows and without a microscope.

The DLL is loaded into Unicorn. The Windows calls it needs are small Python stand-ins, and
the SCSI layer (WNASPI32) is replaced by a Python object, so every SCSI command the real
program code builds can be recorded and answered. Nothing leaves this process.

Used by the other tools in this folder. A device is a function (target, cdb, data, bytes wanted) that returns
(SCSI status, bytes read, sense bytes), or a status of None if nothing has that address.
"""
import struct, os
import pefile
from unicorn import *
from unicorn.x86_const import *

STUB, STACK, HEAP, STOP = 0x70000000, 0x60000000, 0x20000000, 0x7f000000
NARGS = dict(_llseek=3,_lwrite=3,_lcreat=2,_lopen=2,ReleaseMutex=1,WaitForSingleObject=2,CloseHandle=1,CreateMutexA=3,
 lstrcpyA=2,lstrlenA=1,CreateEventA=4,CreateProcessA=10,CreateThread=6,GlobalUnlock=1,FlushFileBuffers=1,LCMapStringW=6,
 LCMapStringA=6,Sleep=1,GetTickCount=0,OpenFile=3,_lread=3,_lclose=1,GlobalFree=1,GlobalAlloc=2,GlobalLock=1,LoadLibraryA=1,
 GetOEMCP=0,WritePrivateProfileStringA=4,OutputDebugStringA=1,GetPrivateProfileStringA=6,GetACP=0,GetCPInfo=2,
 InterlockedIncrement=1,InterlockedDecrement=1,GetStringTypeW=4,GetStringTypeA=5,GetLastError=0,WriteFile=5,HeapFree=3,
 HeapAlloc=3,GetFileType=1,CreateFileA=7,ReadFile=5,GetLocalTime=1,CreateDirectoryA=2,GetCommandLineA=0,GetVersion=0,
 LeaveCriticalSection=1,EnterCriticalSection=1,InitializeCriticalSection=1,SetStdHandle=2,SetHandleCount=1,GetStdHandle=1,
 GetStartupInfoA=1,DeleteCriticalSection=1,SetFilePointer=4,GetModuleHandleA=1,GetModuleFileNameA=3,GetEnvironmentVariableA=3,
 GetVersionExA=1,HeapDestroy=1,HeapCreate=3,VirtualFree=3,VirtualAlloc=4,HeapReAlloc=4,ExitProcess=1,RtlUnwind=4,
 SetEndOfFile=1,TerminateProcess=2,GetCurrentProcess=0,GetProcAddress=2,RaiseException=4,GetCurrentThreadId=0,TlsSetValue=2,
 TlsAlloc=0,TlsFree=1,SetLastError=1,TlsGetValue=1,FreeEnvironmentStringsA=1,FreeEnvironmentStringsW=1,WideCharToMultiByte=8,
 GetEnvironmentStrings=0,GetEnvironmentStringsW=0,MultiByteToWideChar=6,MoveWindow=6,SendMessageA=4,ScreenToClient=2,
 ShowWindow=2,PostMessageA=4,WaitForInputIdle=2,MessageBoxA=4,MessageBeep=1,GetDlgItem=2,SetWindowTextA=2,GetParent=1,
 GetWindowRect=2,SelectObject=2,BitBlt=9,GetStockObject=1,PatBlt=6,StretchBlt=11,DeleteDC=1,StretchDIBits=13,
 CreateCompatibleDC=1,GetSaveFileNameA=1,RegQueryValueExA=6,RegCloseKey=1,RegOpenKeyExA=5,SHBrowseForFolderA=1,SHGetMalloc=1,
 SHGetPathFromIDListA=2)


class Stop(Exception): pass


class Sem32:
    def __init__(s, dll, inidir, device, log=None):
        s.dev, s.log = device, log if log is not None else []
        s.ini = {}
        for f in os.listdir(inidir):
            if f.lower().endswith('.ini'):
                sec = None; d = s.ini.setdefault(f.lower().lstrip('_'), {})     # the archive puts _ before some names
                for l in open(os.path.join(inidir, f), 'rb').read().decode('latin1').splitlines():
                    l = l.strip()
                    if l.startswith('['): sec = l[1:l.find(']')].lower()
                    elif '=' in l and sec is not None: k, v = l.split('=', 1); d[(sec, k.strip().lower())] = v.strip()
        s.tick, s.heap, s.size, s.tls, s.boxes, s.debug, s.inimiss = 1000, HEAP, {}, {}, [], [], set()
        s.mu = mu = Uc(UC_ARCH_X86, UC_MODE_32)
        mu.mem_map(0, 0x10000)                      # stands in for the thread block (fs:0), and absorbs null pointers
        mu.mem_write(0, b'\xff' * 4)
        pe = s.pe = pefile.PE(dll); s.base = pe.OPTIONAL_HEADER.ImageBase
        img = pe.get_memory_mapped_image()
        mu.mem_map(s.base, (len(img) + 0x3000) & ~0xfff); mu.mem_write(s.base, bytes(img))
        mu.mem_map(STACK, 0x200000); mu.mem_map(HEAP, 0x4000000); mu.mem_map(STUB, 0x1000); mu.mem_map(STOP, 0x1000)
        mu.mem_write(STUB, b'\xf4' * 0x1000)
        s.names = []
        for d in pe.DIRECTORY_ENTRY_IMPORT:
            for i in d.imports:
                n = i.name.decode() if i.name else 'aspi%d' % i.ordinal
                mu.mem_write(i.address, struct.pack('<I', STUB + 4 * len(s.names))); s.names.append(n)
        mu.hook_add(UC_HOOK_CODE, s.stub, None, STUB, STUB + 0xfff)
        s.exp = {e.name.decode(): s.base + e.address for e in pe.DIRECTORY_ENTRY_EXPORT.symbols if e.name}
        r = s.call(s.base + pe.OPTIONAL_HEADER.AddressOfEntryPoint, s.base, 1, 0)
        assert r == 1, 'DllMain failed'
    # memory helpers
    def u32(s, a): return struct.unpack('<I', s.mu.mem_read(a, 4))[0]
    def cstr(s, a):
        r = b''
        while a and (c := bytes(s.mu.mem_read(a, 1))) != b'\0': r += c; a += 1
        return r.decode('latin1')
    def alloc(s, n, data=b''):
        a = s.heap; s.heap += (n + 31) & ~15
        s.size[a] = n; s.mu.mem_write(a, data.ljust(n, b'\0')); return a
    def call(s, f, *args, limit=200_000_000):
        if isinstance(f, str): f = s.exp[f]
        sp = STACK + 0x180000
        s.mu.mem_write(sp, struct.pack('<%dI' % (len(args) + 1), STOP, *[a & 0xffffffff for a in args]))
        s.mu.reg_write(UC_X86_REG_ESP, sp); s.err = None
        s.mu.emu_start(f, STOP, count=limit)
        if s.err: raise s.err
        if s.mu.reg_read(UC_X86_REG_EIP) != STOP: raise Stop('limit at %x' % s.mu.reg_read(UC_X86_REG_EIP))
        return s.mu.reg_read(UC_X86_REG_EAX)
    # Windows
    def stub(s, mu, addr, size, u):
        n = s.names[(addr - STUB) // 4]; sp = mu.reg_read(UC_X86_REG_ESP)
        cdecl = n.startswith('aspi'); k = {'aspi1': 0, 'aspi2': 1}.get(n) if cdecl else NARGS[n]
        a = struct.unpack('<%dI' % (k + 1), mu.mem_read(sp, 4 * k + 4))
        r = getattr(s, 'w_' + n, None)
        try: v = r(*a[1:]) if r else 0
        except Exception as e: s.err = e; mu.emu_stop(); return
        mu.reg_write(UC_X86_REG_EAX, (v or 0) & 0xffffffff)
        mu.reg_write(UC_X86_REG_ESP, sp + 4 + (0 if cdecl else 4 * k)); mu.reg_write(UC_X86_REG_EIP, a[0])
    def w_GetTickCount(s): s.tick += 7; return s.tick
    def w_Sleep(s, n): s.tick += n
    def w_HeapCreate(s, *a): return 0x111
    def w_HeapAlloc(s, h, f, n): return s.alloc(n)
    def w_HeapReAlloc(s, h, f, p, n): return s.alloc(max(n, 1), bytes(s.mu.mem_read(p, min(n, s.size.get(p, 0)))))
    def w_HeapFree(s, *a): return 1
    def w_VirtualAlloc(s, p, n, *a): s.heap = (s.heap + 0xffff) & ~0xffff; return p or s.alloc(n)
    def w_VirtualFree(s, *a): return 1
    def w_GlobalAlloc(s, f, n): return s.alloc(n)
    def w_GlobalLock(s, p): return p
    def w_GlobalUnlock(s, p): return 1
    def w_TlsAlloc(s): return 1
    def w_TlsSetValue(s, i, v): s.tls[i] = v; return 1
    def w_TlsGetValue(s, i): return s.tls.get(i, 0)
    def w_GetCurrentThreadId(s): return 77
    def w_GetVersion(s): return 0x0A280105 & 0xffffffff
    def w_GetVersionExA(s, p): s.mu.mem_write(p + 4, struct.pack('<4I', 5, 1, 2600, 2)); return 1
    def w_GetCommandLineA(s): return s.alloc(8, b'sem')
    def w_GetEnvironmentStrings(s): return s.alloc(8)
    def w_GetEnvironmentStringsW(s): return s.alloc(8)
    def w_GetModuleFileNameA(s, h, p, n): s.mu.mem_write(p, b'C:\\SEM\\s.exe\0'); return 12
    def w_GetACP(s): return 1252
    def w_GetOEMCP(s): return 437
    def w_CreateEventA(s, *a): return 0x222
    def w_CreateMutexA(s, *a): return 0x223
    def w_CreateThread(s, *a): return 0x224
    def w_CloseHandle(s, *a): return 1
    def w_ReleaseMutex(s, *a): return 1
    def w_WriteFile(s, h, p, n, w, o): return 1
    def w_CreateFileA(s, *a): return 0xffffffff
    def w_OpenFile(s, *a): return 0xffffffff
    def w__lopen(s, *a): return 0xffffffff
    def w__lcreat(s, *a): return 0xffffffff
    def w_InterlockedIncrement(s, p): v = s.u32(p) + 1; s.mu.mem_write(p, struct.pack('<I', v)); return v
    def w_InterlockedDecrement(s, p): v = s.u32(p) - 1; s.mu.mem_write(p, struct.pack('<I', v & 0xffffffff)); return v
    def w_ExitProcess(s, c): raise Stop('ExitProcess')
    def w_lstrlenA(s, p): return len(s.cstr(p))
    def w_lstrcpyA(s, d, p): s.mu.mem_write(d, s.cstr(p).encode('latin1') + b'\0'); return d
    def w_GetLocalTime(s, p): s.mu.mem_write(p, struct.pack('<8H', 2005, 1, 3, 19, 12, 0, 0, 0))
    def w_MessageBoxA(s, h, t, c, f): s.boxes.append((s.cstr(c), s.cstr(t))); return 1
    def w_OutputDebugStringA(s, p): s.debug.append(s.cstr(p))
    def w_GetPrivateProfileStringA(s, sec, key, dflt, buf, n, file):
        f = s.cstr(file).lower().replace('\\', '/').split('/')[-1]; k = (s.cstr(sec).lower(), s.cstr(key).lower())
        v = s.ini.get(f, {}).get(k)
        if v is None: v = s.cstr(dflt); s.inimiss.add((f,) + k + (v,))
        b = v.encode('latin1')[:max(n - 1, 0)]; s.mu.mem_write(buf, b + b'\0'); return len(b)
    def w_WritePrivateProfileStringA(s, sec, key, val, file):
        f = s.cstr(file).lower().replace('\\', '/').split('/')[-1]; k = (s.cstr(sec).lower(), s.cstr(key).lower())
        if val: s.ini.setdefault(f, {})[k] = s.cstr(val)
        else: s.ini.get(f, {}).pop(k, None)
        return 1
    # ASPI
    def w_aspi1(s): return 0x0101                   # SS_COMP, one adapter
    def w_aspi2(s, srb):
        h = bytes(s.mu.mem_read(srb, 0x50)); cmd = h[0]
        if cmd != 2: s.log.append(('ASPI', cmd)); s.mu.mem_write(srb + 1, b'\1'); return 1
        flags, tgt, lun = h[3], h[8], h[9]; blen, buf = struct.unpack_from('<II', h, 12); cl = h[21]
        cdb = h[0x30:0x30 + cl]; out = not flags & 8
        # 5.26 always sets SRB_EVENT_NOTIFY (40) plus 08 = data in or 10 = data out
        data = bytes(s.mu.mem_read(buf, blen)) if out and blen else b''
        st, rd, sense = s.dev(tgt, cdb, data, 0 if out else blen)
        s.log.append((tgt, cdb, data, blen, st))
        if st is None: s.mu.mem_write(srb + 1, b'\x04'); s.mu.mem_write(srb + 22, b'\x11'); return 4
        if not out and rd: s.mu.mem_write(buf, rd[:blen])
        s.mu.mem_write(srb + 1, b'\x01' if st == 0 else b'\x04'); s.mu.mem_write(srb + 23, bytes([st]))
        if sense: s.mu.mem_write(srb + 0x40, sense[:14])
        return 1 if st == 0 else 4


class FakeFis:
    """Answers like a FIS CPU that knows the 5.26 commands: any register, versions, status."""
    def __init__(s, model=5600, ident=3): s.model, s.ident, s.regs, s.first, s.regio = model, ident, {}, True, {}
    def __call__(s, tgt, cdb, data, n):
        if tgt != s.ident: return None, b'', b''
        c = cdb[0]
        if c == 2:
            if s.first: s.first = False; return 2, b'', bytes([0x70, 0, 6, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0x29, 0])
            return 0, b'', b''
        if c == 0x12: return 0, b'\x03\0\0\0\x1f\0\0\0JEOL    PCSEM           0.00', b''
        if c == 0xCC and cdb[1] == 0x81: return 0, struct.pack('>HH', 0, s.model), b''
        if c == 0xCC and cdb[1] == 0x80: return 0, struct.pack('>HH', 568, 142), b''
        if c == 0xDE: return 0, b'TEST    Ver9.99 99/09/09', b''
        if 0xC4 <= c <= 0xCE: return 0, s.regio.get((c, cdb[1]), b'\0\0\0\0').ljust(n, b'\0'), b''
        return 0, bytes(n), b''
