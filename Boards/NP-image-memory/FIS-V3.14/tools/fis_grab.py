#!/usr/bin/env python3
"""Example: take a picture from FIS V3.14 (Filipe's NP board) without JEOL's software. See ../7-image-path.md.

  fis_grab.py /dev/sg2 picture.pgm [--mode 1] [--average 4] [--read-only]     on Linux, with a SCSI card
  fis_grab.py --emulator picture.pgm ...                                      with the real FIS program in the emulator

--read-only reads what is in the picture memory. The picture is frozen for the reading and runs on afterwards, also if it was frozen before.
Without it the scan mode is set in FIS and EOS, and the picture runs on afterwards. HT, vacuum and lenses are never touched.
NOT TRIED ON A MICROSCOPE. Tested only with the emulator, where there is no scan, so only the commands and the transfer are proven."""
import argparse, ctypes, os, sys, time
sys.dont_write_bytecode = True
SIZE = {0: (640, 240), 1: (640, 480), 2: (640, 480), 3: (1280, 960), 4: (1280, 960)}      # stored size
SECONDS = {0: .064, 1: .128, 2: 10, 3: 80, 4: 160}                                      # one picture at 50 Hz mains


class Linux:
    """SCSI commands through /dev/sg*"""
    class Hdr(ctypes.Structure):
        _fields_ = [('id', ctypes.c_int), ('dir', ctypes.c_int), ('cmd_len', ctypes.c_ubyte), ('mx_sb_len', ctypes.c_ubyte), ('iovec', ctypes.c_ushort), ('dxfer_len', ctypes.c_uint), ('dxferp', ctypes.c_void_p),
                    ('cmdp', ctypes.c_void_p), ('sbp', ctypes.c_void_p), ('timeout', ctypes.c_uint), ('flags', ctypes.c_uint), ('pack_id', ctypes.c_int), ('usr', ctypes.c_void_p), ('status', ctypes.c_ubyte),
                    ('masked', ctypes.c_ubyte), ('msg', ctypes.c_ubyte), ('sb_len_wr', ctypes.c_ubyte), ('host', ctypes.c_ushort), ('driver', ctypes.c_ushort), ('resid', ctypes.c_int), ('duration', ctypes.c_uint), ('info', ctypes.c_uint)]
    def __init__(s, path): s.fd = os.open(path, os.O_RDWR)
    def command(s, cdb, out=b'', read=0):
        import fcntl
        c = ctypes.create_string_buffer(bytes(cdb), len(cdb)); sb = ctypes.create_string_buffer(32); n = read or len(out)
        d = ctypes.create_string_buffer(bytes(out) if out else bytes(max(n, 1)), max(n, 1)); p = lambda b: ctypes.cast(b, ctypes.c_void_p).value
        h = s.Hdr(id=ord('S'), dir=-3 if read else -2 if out else -1, cmd_len=len(cdb), mx_sb_len=32, dxfer_len=n, dxferp=p(d), cmdp=p(c), sbp=p(sb), timeout=10000)
        fcntl.ioctl(s.fd, 0x2285, h)
        if h.host: raise OSError('SCSI adapter error %X' % h.host)
        return h.status, d.raw[:read]
    def wait(s, t): time.sleep(t)
    def picture_end(s): pass


class Emulator:
    """The real program. picture_end plays the signal that the image logic gives at the end of each picture"""
    def __init__(s):
        sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); from scenarios314 import up
        s.m = up()
    def command(s, cdb, out=b'', read=0):
        if cdb[0] == 0xFA:                                      # the simple board model does not report by itself, so EOS is made to do it
            from scenarios314 import fa, finish, node
            c = fa(s.m, list(out[4:]), wait=out[1], send=out[0]); s.m.run(100_000); node(s.m, 0x22).send([out[4], 0x80 | out[5]]); finish(s.m, c); return c.get('status', 8), b''
        r = s.m.scsi(list(cdb), bytes(out), wait=60_000_000); return r[0], bytes(r[1])
    def wait(s, t): s.m.run(int(t * 1e6))
    def picture_end(s):                                         # the "scan": a pattern put into the picture memory, each byte depends on its address
        if s.m.ports[0x218] & 9 == 1:
            for b in range(5): s.m.banks[b] = bytes((i ^ i >> 8 ^ b * 3) & 255 for i in range(65536)) * 4
        s.m.vblank()


class Fis:
    def __init__(s, link): s.link = link
    def do(s, cdb, out=b'', read=0, tries=20):
        cdb = list(cdb) + [0] * ((10 if cdb[0] >= 0xE0 else 6) - len(cdb))
        for _ in range(tries):
            status, data = s.link.command(cdb, out, read)
            if status == 0: return data
            if status == 2:                                     # why? 6/29 = FIS was restarted, 9/80 = new values, 9/81 = queue full, 9/82 = no report
                sense = s.link.command([3, 0, 0, 0, 18, 0], b'', 18)[1]
                if len(sense) > 12 and (sense[2] & 15, sense[12]) == (9, 0x82): raise OSError('no board answered the message')
            s.link.wait(.1)
        raise OSError('command %02X failed, status %s' % (cdb[0], status))
    def c3(s, a, b): s.do([0xC3, 0, 0, 0, 2], bytes((a, b)))
    def board(s, address, message, wait=1): d = bytes((address, wait, 0, len(message))) + bytes(message); s.do([0xFA, 0, 0, 0, 0, 0, 0, 0, len(d)], d)
    def registers(s):
        """{number: value} of the registers that are new since the last call"""
        d = s.do([0xD0, 0, 0, 0, 152], read=608); return {d[i + 1]: d[i + 2] | d[i + 3] << 8 for i in range(0, 608, 4) if d[i]}
    def running(s): s.c3(8, 0); s.c3(6, 1); s.do([0xC2, 1])
    def table(s, average):
        """Mixing table, as 5.26 makes it: new picture × 1/n + stored picture × (1 - 1/n)"""
        k = 1024 // average; t = bytearray()
        for old in range(256):
            for new in range(256):
                v = (new * k + old * (1024 - k)) >> 10
                if new > old and v == old: v += 1
                t += bytes((v, v))
        for half in (0, 1): s.do([0xE0, 0, half, 0, 0, 0, 0, 0, 0], bytes(t[half * 65536:][:65536]))      # length 0 = 65536
    def scan(s, mode, average):
        s.c3(8, 0); s.c3(7, 0); s.running(); s.do([0xC2, 0, 0, 0, mode]); s.board(3, (0x4B, mode)); s.table(average)
        for b in (1, 0, 1): s.c3(7, b)
    def capture(s, mode, frames):
        s.registers(); s.do([0xC1, 0, 0, 0, 6], bytes((1, 0, 0, 0, frames & 255, 0))); s.link.wait(.3 if mode > 1 else 0)       # slow scans: FIS starts to count at its next 250 ms check
        for _ in range(int((SECONDS[mode] * (frames + 2) + 3) / .05)):
            s.link.picture_end(); s.link.wait(.05)
            if 0xD0 in s.registers(): return
        raise OSError('the picture did not end: no scan signal?')
    def read(s, width, height):
        d = b''; n = width * height
        while len(d) < n: k = min(65536, n - len(d)); a = len(d); d += s.do([0xE8, 0, 0, a >> 16, a >> 8 & 255, a & 255, 0, k >> 8 & 255, k & 255], read=k)
        return d


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter); p.add_argument('device', nargs='?'); p.add_argument('file'); p.add_argument('--emulator', action='store_true')
    p.add_argument('--mode', type=int, default=1, choices=SIZE); p.add_argument('--average', type=int, default=1); p.add_argument('--read-only', action='store_true'); A = p.parse_args()
    if not A.emulator and not A.device: p.error('device or --emulator')
    f = Fis(Emulator() if A.emulator else Linux(A.device)); who = f.do([0x12, 0, 0, 0, 36], read=36); version = f.do([0xDE, 0, 0, 0, 24], read=24); print(who[8:32].decode('latin1'), version.decode('latin1').strip('\0 '))
    if b'JEOL' not in who or b'3.14' not in version: sys.exit('This is for FIS V3.14 only')
    w, h = SIZE[A.mode]
    if A.read_only: f.do([0xC2, 1, 0, 0, 1])
    else: f.scan(A.mode, A.average); f.capture(A.mode, A.average if A.mode < 2 else 1)
    d = f.read(w, h); f.running()
    open(A.file, 'wb').write(b'P5\n%d %d\n255\n' % (w, h) + d); print(A.file, w, 'x', h)
