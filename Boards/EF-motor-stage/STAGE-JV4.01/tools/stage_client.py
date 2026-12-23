#!/usr/bin/env python3
"""Small, careful client for the stage controller JV4.01. Example for your own software.

    stage_client.py PORT                                    show type, position and switches. Moves nothing
    stage_client.py PORT --limits X0 X1 Y0 Y1 Z0 Z1 --move X Y Z

PORT is for example /dev/ttyUSB0 or COM3. Needs pyserial. Controller coordinates in mm: screen x = 23 - X, y = 25 - Y.
THE CONTROLLER DOES NOT KNOW THE LENS. The limits you give are the only protection against a collision.
Tested against the emulator (scenario "client"), NEVER on a real stage. Start with the specimen out, and watch the stage.
Showing the state also stops a stage that is running.
"""
import sys, time


class StageError(Exception): pass


class Stage:
    TOLERANCE = .005, .005, .03 # mm for X, Y, Z. In the emulator with a slow clock Z sometimes ended 0.02 mm off
    HALT = b'A\r\r\r\r\rA'     # A first: quickest if the controller listens. Five CR: end a half command. Then A again
    STALL = 8.                  # s without progress: stuck, switch in the way, or dead encoder

    def __init__(s, port, limits=None, sleep=time.sleep, now=time.monotonic):
        """port: write(bytes), read(n) with a timeout of 2 s, reset_input_buffer()
        limits: ((x min, x max), (y min, y max), (z min, z max)) in controller mm. Without them nothing can be moved"""
        s.port, s.limits, s.sleep, s.now = port, limits, sleep, now
        s.stop()
        if s.ask('C', 1) != '2': s.fail('not an XYZ stage, or the EH board or both Z switches need a look')
        a = s.position(); s.sleep(.5)
        if s.position() != a: s.fail('the stage does not stand still')

    def fail(s, why):
        s.port.write(s.HALT); raise StageError(why)

    def stop(s):
        """Stops the motors and ends any half command"""
        s.port.write(s.HALT); s.sleep(.5)

    def ask(s, letter, length):
        """One question at a time. A short answer means a broken link, or damaged memory contents in the controller"""
        s.port.reset_input_buffer(); s.port.write(letter.encode()); r = s.port.read(length)
        if len(r) != length: s.fail('no complete answer to %s: %r' % (letter, r))
        return r.decode('ascii', 'replace')

    def position(s):
        r = s.ask('a', 23)
        try: return float(r[0:7]), float(r[8:15]), float(r[16:23])
        except ValueError: s.fail('unreadable position %r' % r)

    def switches(s):
        """Status of X/Y and of Z. S = still, letter = moving, digit = switch active"""
        return s.ask('H', 1), s.ask('c', 1)

    def move(s, x, y, z):
        """Z away from the lens first, then X and Y, then Z to its target. Each step is watched"""
        if not s.limits: raise StageError('no limits given')
        now = s.position()
        for name, v, p, (lo, hi), low in zip('XYZ', (x, y, z), now, s.limits, (.5, .5, 0)):     # GM first goes 0.5 mm below
            if not (-99 < lo + low <= v <= hi < 999): raise StageError('%s = %s is outside the limits' % (name, v))
            if not lo - .01 <= p <= hi + .01: raise StageError('%s is outside the limits now. Look at the stage' % name)
        if abs(z - now[2]) > 60: raise StageError('Z moves of more than 60 mm are refused here, because the controller fails above 65. Use two steps')
        if z > now[2]: s._go('gZ%.3f\r' % z, (None, None, z))
        s._go('GM%.3f\r%.3f\r' % (x, y), (x, y, None))
        return s._go('gZ%.3f\r' % z, (x, y, z))

    def _go(s, command, target):
        s.port.write(b'A'); s.sleep(.3)             # never start a move while a backlash loop runs
        s.port.write(command.encode('ascii'))
        begin = seen = s.now(); last, good = None, 0; end = begin + 20 + 6 * max(b - a for a, b in s.limits)
        while True:
            s.sleep(.2); p = s.position(); xy, z = s.ask('?', 17)[16], s.ask('b', 9)[8]
            if any(not lo - .1 <= v <= hi + .1 for v, (lo, hi) in zip(p, s.limits)): s.fail('left the limits at %s' % (p,))
            here = all(t is None or abs(v - t) < d for v, t, d in zip(p, target, s.TOLERANCE))
            still = xy not in 'XYM' and z not in 'ZR'
            good = good + 1 if here and still and s.now() - begin > 2 else 0     # the motors may start only after 1 s
            if good >= 3: return p
            if s.now() > end: s.fail('too slow, or moving to and fro around the target, at %s' % (p,))
            if last is None or any(abs(a - b) > .003 for a, b in zip(p, last)): seen, last = s.now(), p
            if s.now() - seen > s.STALL: s.fail('no progress at %s, status %s %s' % (p, xy, z))


def main(a):
    if len(a) not in (1, 12) or a[0].startswith('-'): raise SystemExit(__doc__)
    import serial
    lim = [float(v) for v in a[2:8]] if len(a) > 1 else None
    s = Stage(serial.Serial(a[0], 19200, timeout=2), lim and tuple(zip(lim[::2], lim[1::2])))
    print('X, Y, Z:', s.position(), ' status XY, Z:', s.switches())
    if lim: s.move(*map(float, a[9:12])); print('arrived:', s.position())


if __name__ == '__main__': main(sys.argv[1:])
