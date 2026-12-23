#!/usr/bin/env python3
"""Control the microscope over the network through JEOL's EDSI.EXE (TCP port 22300) on the microscope PC.

  semnet.py HOST status            HT, voltage, working distance, magnification, lenses, stigmator
  semnet.py HOST vacuum            vacuum mode, pressure, orifice
  semnet.py HOST stage             axes and position (motor stage only)
  semnet.py HOST kv 15             voltage in kV            semnet.py HOST mag 1000     magnification
  semnet.py HOST wd 20             working distance in mm   semnet.py HOST scan 2       button Scan 1 to 4
  semnet.py HOST auto focus        focus, stigma or acb. Does not wait
  semnet.py HOST save 'C:\\SEM\\IMAGE\\name.tif' [notext]   wait for one picture, save it on the microscope PC (bmp, tif or jpg)
  semnet.py HOST send FXSR [HEX]   any command, prints the raw reply
  semnet.py HOST ht on|off         HIGH VOLTAGE

save, scan, auto and vacuum need EDSI.EXE 1.0.2.0 with EnableWebs = 1. See 5.26/11-network-control.md.
Tested only with the simulated microscope.
"""
import socket, struct, sys

PORT = 22300


class Sem:
    def __init__(self, host, port=PORT, timeout=200):
        self.s = socket.create_connection((host, port), 5); self.s.settimeout(timeout)

    def _read(self, n):
        b = b''
        while len(b) < n:
            k = self.s.recv(n - len(b))
            if not k: raise ConnectionError('the server closed the connection')
            b += k
        return b

    def command(self, name, data=b''):
        """Send one command. Returns the data of the reply, or raises ValueError if the server says it failed."""
        self.s.sendall(struct.pack('>H4s4sH4x', 16 + len(data), b'BS!a', name.encode(), len(data) if len(data) < 256 else 0) + data)
        head = self._read(16); size, = struct.unpack('>H', head[:2]); state, = struct.unpack('>H', head[10:12])
        reply = self._read(size - 16)
        if state == 0xFFFF: raise ValueError(name + ' was refused')
        return reply

    def status(self):
        a, b = self.command('FXSR'), self.command('EXSR')
        at = lambda f, o, d=b: struct.unpack_from('>' + f, d, o)[0]
        return {'HT': {0: 'off, vacuum not ready', 1: 'off, vacuum ready', 2: 'ON'}.get(at('H', 2, a), '?'), 'kV': at('f', 6), 'working distance, mm': at('f', 14),
                'magnification': at('I', 86), 'condenser lens': at('H', 32), 'objective coarse, fine': (at('H', 44), at('H', 46)), 'stigmator X, Y': (at('h', 54), at('h', 56))}

    def vacuum(self):
        m, man, ori, adj, now = struct.unpack('>5H', self.command('FLVR')[:10])
        return {'mode': 'low vacuum' if m else 'high vacuum', 'needle valve by hand': man, 'orifice number': ori, 'pressure control': 'automatic' if adj else 'by hand', 'pressure reached, Pa': now}

    def stage(self):
        d = self.command('WSTR'); return {'moving': struct.unpack_from('>H', d)[0] == 2, 'X, Y, T, Z, R': struct.unpack_from('>5f', d, 2)}

    def save(self, path, text=True):
        kind = {'bmp': 2, 'tif': 3, 'tiff': 3, 'jpg': 4, 'jpeg': 4}[path.rsplit('.', 1)[-1].lower()]
        name = path.rsplit('.', 1)[0] if kind == 2 else path
        if self.command('IFSR')[:2] != b'\0\0': raise ValueError('an earlier picture is not finished')
        if self.command('PNEL', b'\0\x64\0\0')[:2] == b'\0\x64': self.command('DXRS', b'\0\1')  # with Scan 1 the picture never comes: use Scan 2
        self.command('ISAV', struct.pack('>HH', not text, kind) + name.encode('ascii').ljust(256, b'\0'))


def main(a):
    if len(a) < 2: sys.exit(__doc__)
    s, c, x = Sem(a[0]), a[1], a[2:]
    if c in ('status', 'vacuum', 'stage'):
        for k, v in getattr(s, c)().items(): print(f'{k:26} {v}')
    elif c == 'kv': s.command('FVAS', struct.pack('>f', float(x[0])))
    elif c == 'mag': print('magnification', struct.unpack('>I', s.command('EMGS', struct.pack('>I', int(x[0])))[:4])[0])
    elif c == 'wd': s.command('EOWS', struct.pack('>f', float(x[0])))
    elif c == 'scan': s.command('DXRS', struct.pack('>H', {'1': 0, '2': 1, '3': 2, '4': 3}[x[0]]))
    elif c == 'auto': s.command('EAAS', struct.pack('>H', {'acb': 1, 'stigma': 2, 'focus': 4}[x[0]]))
    elif c == 'ht': s.command('FEBS', struct.pack('>H', {'on': 1, 'off': 0}[x[0]]))
    elif c == 'save': s.save(x[0], 'notext' not in x[1:])
    elif c == 'send': print(s.command(x[0], bytes.fromhex(x[1]) if x[1:] else b'').hex(' '))
    else: sys.exit(__doc__)


if __name__ == '__main__':
    try: main(sys.argv[1:])
    except (ValueError, OSError, KeyError) as e: sys.exit(f'failed: {e}')
