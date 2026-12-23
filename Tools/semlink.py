#!/usr/bin/env python3
"""Talk to the microscope over SCSI, without JEOL's software. Reading is the default, sending has to be switched on.

  semlink.py DEVICE info                 who is there: FIS, model, versions of all boards
  semlink.py DEVICE values               all values, with names
  semlink.py DEVICE watch [SECONDS]      every value that changes, with the time. Good for a log
  semlink.py DEVICE send 0D 05 --allow   one message to a board. Only harmless ones, see SAFE
DEVICE: /dev/sg2 (Linux SCSI card, find it with lsscsi -g), or tcp:127.0.0.1:5600 for the virtual microscope
(Communication/virtual-microscope/tools/serve.py). For FIS V3.14 (Filipe). V1.32 (terminus) can only be read.

NOT TRIED ON A REAL MICROSCOPE. Tested with the virtual one, which runs the real programs of the boards.
Close the JEOL software first: two readers take each other's changes away.

In your own program:
    with Sem('/dev/sg2') as s:
        print(s.values()[0x01])                 # vacuum state, 4 = HT READY
        s.allow = True; s.set('magnification', 0x40)
        s.ht_on(kv=5, filament=0x40); ...; s.ht_off()
    ht_on checks the vacuum and the kV, and a guard then switches HT off above 150 uA, when the vacuum is lost and when
    the program ends or fails. It cannot do that if the PC itself crashes or the cable comes out: HT then stays on.
"""
import argparse, ctypes, fcntl, os, socket, struct, sys, threading, time

EVAC, HT, EOS, AUTO, LV = 1, 2, 3, 4, 5
NAMES = {0: 'low vacuum mode', 1: 'vacuum state', 2: 'vacuum fault', 3: 'switches S2', 4: 'LV automatic', 5: 'LV orifice', 7: 'LV pressure', 9: 'LV needle', 0xA: 'LV search', 0xB: 'LV target',
         0xF: 'airlock', 0x10: 'HT', 0x11: 'kV code', 0x12: 'filament', 0x13: 'bias coarse', 0x14: 'bias fine', 0x15: 'load current', 0x16: 'filament current', 0x1B: 'collector voltage', 0x20: 'gun tilt X', 0x21: 'gun tilt Y',
         0x22: 'gun shift X', 0x23: 'gun shift Y', 0x24: 'beam blanked', 0x30: 'condenser', 0x32: 'focus coarse', 0x33: 'focus fine', 0x34: 'lens reset', 0x37: 'wobbler', 0x38: 'working distance', 0x40: 'stigmator X',
         0x41: 'stigmator Y', 0x50: 'magnification', 0x51: 'scan mode', 0x60: 'image shift X', 0x61: 'image shift Y', 0x70: 'fast focus', 0x80: 'contrast', 0x81: 'brightness', 0x82: 'signal',
         0x90: 'auto contrast', 0x91: 'auto stigmator', 0x92: 'auto focus', 0x93: 'gun alignment', 0xD0: 'end of picture'}
VACUUM = ['starting or locked', 'DP BACK', 'PRE EVAC', 'EVAC', 'HT READY', 'VENT', 'airlock contact open']
# what set() knows: name: (board, first bytes, bytes of the value, lowest, highest, register that shows it)
SET = {'magnification': (EOS, '0D', 1, 0, 0x87, 0x50), 'focus coarse': (EOS, '0900', 2, 0, 0xFFF, 0x32), 'focus fine': (EOS, '0901', 2, 0, 0xFFF, 0x33), 'condenser': (EOS, '0800', 2, 0, 0xFFF, 0x30),
       'stigmator X': (EOS, '0A00', 2, 0, 0xFFF, 0x40), 'stigmator Y': (EOS, '0B00', 2, 0, 0xFFF, 0x41), 'image shift X': (EOS, '0E00', 2, 0, 0xFFF, 0x60), 'image shift Y': (EOS, '0F00', 2, 0, 0xFFF, 0x61),
       'contrast': (EOS, '1500', 2, 0, 0xFFF, 0x80), 'brightness': (EOS, '1600', 2, 0, 0xFFF, 0x81), 'beam blanked': (EOS, '47', 1, 0, 1, 0x24)}
SAFE = {v[1]: v for v in SET.values()}                                        # send() takes these and the three questions below
BOARDS = {'AUTO': (1, 4), 'EOS': (2, 3), 'HT': (4, 2), 'EVAC': (5, 1), 'PRD': (6, 6), 'LV': (7, 5), 'OPTION': (8, 8), 'LBG': (9, 7)}      # number for DE, number for FA
ASK = {'63FF': EVAC, '64FF': EVAC, '65FF': EVAC}


class SemError(Exception): pass
class Hdr(ctypes.Structure):                                                  # sg_io_hdr_t of Linux
    _fields_ = [(n, t) for n, t in zip('id dir cmdlen mxsb iovec dxlen dxfer cmd sb timeout flags pack usr status mstat msgst sbwr host driver resid duration info'.split(),
        [ctypes.c_int, ctypes.c_int, ctypes.c_ubyte, ctypes.c_ubyte, ctypes.c_ushort, ctypes.c_uint, ctypes.c_void_p, ctypes.c_void_p, ctypes.c_void_p, ctypes.c_uint, ctypes.c_uint, ctypes.c_int, ctypes.c_void_p] +
        [ctypes.c_ubyte] * 4 + [ctypes.c_ushort] * 2 + [ctypes.c_int, ctypes.c_uint, ctypes.c_uint])]


class Sem:
    def __init__(s, dev):
        s.allow, s.lock, s.guard, s.sock, s.fd, s.v = False, threading.RLock(), None, None, None, {}
        if dev.startswith('tcp:'): h, p = dev[4:].split(':'); s.sock = socket.create_connection((h, int(p)), 10); s.sock.settimeout(60)
        else: s.fd = os.open(dev, os.O_RDWR)
        i = s.cmd(b'\x12\0\0\0\x24\0', n=36)
        if i[8:12] != b'JEOL': s.close(); raise SemError('this device is not a JEOL microscope: %r' % i[8:32])
        s.fis = s.version(0)
        if '3.14' not in s.fis: s.old = True
        else: s.old = False
        s.regs = s.cmd(b'\xcc\x80\0\0\x04\0', n=4)[3] or 152
    def __enter__(s): return s
    def __exit__(s, *a): s.close()
    def close(s):
        g, s.guard = s.guard, None
        try:
            if g: g.join(3); s.ht_off()
        finally:
            if s.sock: s.sock.close()
            if s.fd is not None: os.close(s.fd); s.fd = None
    # ---- SCSI
    def raw(s, cdb, data=b'', n=0):
        """One command. Returns status, sense bytes, answer."""
        with s.lock:
            if s.sock:
                s.sock.sendall(bytes([1, 4, len(cdb), 2 if data else 1 if n else 0]) + (len(data) or n).to_bytes(4, 'little') + cdb + data)
                h = s.need(6); x = s.need(h[1]); return h[0], x, s.need(int.from_bytes(h[2:6], 'little'))
            c, b, x = ctypes.create_string_buffer(cdb, len(cdb)), ctypes.create_string_buffer(data or bytes(max(n, 1)), len(data) or max(n, 1)), ctypes.create_string_buffer(32)
            h = Hdr(id=83, dir=-2 if data else -3 if n else -1, cmdlen=len(cdb), mxsb=32, dxlen=len(data) or n, dxfer=ctypes.addressof(b), cmd=ctypes.addressof(c), sb=ctypes.addressof(x), timeout=5000)
            fcntl.ioctl(s.fd, 0x2285, h)
            if h.host or h.driver & 7 and not h.sbwr: raise SemError('SCSI error: host %X, driver %X' % (h.host, h.driver))
            return h.status & 0x3E, x.raw[:h.sbwr], b.raw[:max(n - max(h.resid, 0), 0)] if n else b''
    def need(s, k):
        b = b''
        while len(b) < k:
            q = s.sock.recv(k - len(b))
            if not q: raise SemError('connection closed')
            b += q
        return b
    def cmd(s, cdb, data=b'', n=0, tries=8):
        for i in range(tries):
            st, x, r = s.raw(cdb, data, n)
            if st == 0: return r
            code = x[12] if len(x) > 12 else 0
            if code == 0x82: raise SemError('no report from the board within 1 s. The message may have been carried out all the same')
            time.sleep(.1 if code == 0x81 or st == 8 else .02)
        raise SemError('refused: status %d, code %02X' % (st, code))
    # ---- reading
    def version(s, n): return s.cmd(bytes([0xDE, n, 0, 0, 24, 0]), n=24).split(b'\0')[0].decode('latin1').strip()
    def values(s):
        """All values. A dict number: value. s.new = the numbers that changed since the last call."""
        r = s.cmd(bytes([0xD0, 0, 0, 0, s.regs, 0]), n=4 * s.regs); s.new = [r[i + 1] for i in range(0, len(r) - 3, 4) if r[i] & 1]
        s.v = {r[i + 1]: r[i + 2] | r[i + 3] << 8 for i in range(0, len(r) - 3, 4)}; return s.v
    def versions(s):
        """Asks every board for its version (message 6F, changes nothing) and reads the answers. Not possible with FIS V1.32: there only what was asked before."""
        if not s.old:
            for n, b in BOARDS.values(): s.message(b, bytes([0x6F, 0x20 + n if n < 6 else {6: 0x30, 7: 0x31, 8: 0x32, 9: 0x33}[n]]), 0, True)
            time.sleep(1)
        return {k: s.version(n) for k, (n, b) in BOARDS.items()}
    # ---- sending
    def message(s, board, m, flag, harmless=False):
        if s.old: raise SemError('FIS %s: this program sends only to V3.14' % s.fis)
        if not s.allow and not harmless: raise SemError('sending is off. Set allow, and know what the message does')
        s.cmd(bytes([0xFA, 0, 0, 0, 0, 0, 0, 0, 4 + len(m), 0]), bytes([board, flag, 0, len(m)]) + m); time.sleep(.06)
    def send(s, m):
        m = bytes(m); h = m.hex().upper()
        if h in ASK: return s.message(ASK[h], m, 0)
        for k, (b, _, n, lo, hi, reg) in SAFE.items():
            if h.startswith(k) and len(m) == len(k) // 2 + n and lo <= int.from_bytes(m[-n:], 'big') <= hi: return s.message(b, m, 1)
        raise SemError('%s is not on the list of harmless messages, or its value is out of range' % h)
    def set(s, name, value): b, k, n, lo, hi, reg = SET[name]; s.send(bytes.fromhex(k) + int(value).to_bytes(n, 'big')); return s.values()[reg]
    # ---- high voltage
    def ht_on(s, kv, filament, limit=150):
        """HT on, with the checks of JEOL's program. filament 0 to 255: start low and raise it slowly with filament()."""
        code = round(30 - kv) if kv >= 4 else round(57 - 10 * kv)
        if not .5 <= kv <= 30 or not 0 <= filament <= 255: raise SemError('kV 0.5 to 30, filament 0 to 255')
        v = s.values()
        if v[1] != 4: raise SemError('vacuum state is "%s", not HT READY' % VACUUM[min(v[1], 6)])
        if v[2]: raise SemError('vacuum fault %02X' % v[2])
        if v[0x10]: raise SemError('HT is on already')
        s.message(HT, bytes([1, 0]), 1); s.message(HT, bytes([0, code]), 0); time.sleep(4)      # HT V1.21 needs 1.5 s, EOS about 3 s
        if s.values()[0x11] != code: raise SemError('the HT board did not take the kV')
        s.limit, s.trip = limit, None
        try: s.message(HT, b'\x40\x01', 1)
        except SemError: raise SemError('the HT board did not switch on. It stays silent when its HT READY line is open, for example in the 6 s after VENT, when the vacuum state still says HT READY')
        s.guard = threading.Thread(target=s.watchdog, daemon=True); s.guard.start(); s.filament(filament)
    def filament(s, n):
        """In steps, so that the current can be watched."""
        now = s.values()[0x12] & 255
        while now != n:
            if s.trip: raise SemError(s.trip)
            now += max(-16, min(16, n - now)); s.message(HT, bytes([1, now]), 0); time.sleep(.3)
    def ht_off(s):
        """Filament down first and 3 s of waiting: HT V1.21 can otherwise leave the filament at its maximum (a known fault). OFF is sent until it shows."""
        s.allow = True
        try: s.message(HT, b'\x01\x00', 0); time.sleep(3)
        finally:
            for i in range(5):
                s.message(HT, b'\x40\x00', 0); time.sleep(.6); v = s.values(); off = not v[0x10] and not v[0x16]
                if off and i: break                     # sent at least twice: one report alone can be wrong
            s.guard = None
            if not off: raise SemError('HT DOES NOT SHOW OFF. Use the key switch of the microscope')
    def watchdog(s):
        me = s.guard
        while s.guard is me:
            try: v = s.values()
            except (SemError, OSError) as e: s.trip = 'connection lost, HT MAY STILL BE ON: %s' % e; print(s.trip, file=sys.stderr); return
            why = 'load current %.0f uA' % (v[0x15] * .78125) if v[0x15] * .78125 > s.limit else 'vacuum is not HT READY' if v[1] != 4 else 'the HT board did it itself (HT READY line), or it restarted' if not v[0x10] else None
            if why:
                s.trip = 'HT is off: ' + why; print(s.trip, file=sys.stderr)
                for i in range(3): s.message(HT, b'\x40\x00', 0)
                return
            time.sleep(.1)


def text(k, v): return '%02X %-18s %5d  %04X%s' % (k, NAMES.get(k, ''), v, v, '  ' + VACUUM[v] if k == 1 and v < 7 else '  %.1f uA' % (v * .78125) if k == 0x15 else '  %g kV' % (30 - v if v < 27 else (57 - v) / 10) if k == 0x11 else '')
def main():
    a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter); a.add_argument('device'); a.add_argument('what', choices=('info', 'values', 'watch', 'send')); a.add_argument('rest', nargs='*'); a.add_argument('--allow', action='store_true'); o = a.parse_args()
    with Sem(o.device) as s:
        s.allow = o.allow
        if o.what == 'info':
            print('FIS:', s.fis, '' if not s.old else '  (read only with this program)'); print('model:', int.from_bytes(s.cmd(b'\xcc\x81\0\0\x04\0', n=4)[2:4], 'big'))
            for n, v in s.versions().items(): print('%s: %s' % (n, v or 'no answer'))
        if o.what == 'values': print(*(text(*x) for x in s.values().items()), sep='\n')
        if o.what == 'send': s.send(bytes.fromhex(''.join(o.rest))); time.sleep(.3); s.values(); print(*(text(k, s.v[k]) for k in s.new), sep='\n')
        if o.what == 'watch':
            t0 = time.time(); old = {}
            while time.time() - t0 < float(o.rest[0] if o.rest else 1e9):
                for k, x in s.values().items():
                    if old.get(k) != x and k != 0xD0: print('%9.2f  %s' % (time.time() - t0, text(k, x)), flush=True)
                old = s.v; time.sleep(.1)


if __name__ == '__main__':
    try: main()
    except (SemError, OSError) as e: sys.exit('semlink: %s' % e)
    except KeyboardInterrupt: pass
