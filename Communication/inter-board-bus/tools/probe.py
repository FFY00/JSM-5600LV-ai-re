#!/usr/bin/env python3
"""Send every possible message to a board's real firmware and list which ones it reacts to.

  probe.py BOARD [--par 0001] [--len 2|4|...]     BOARD as in cobus.H8, for example EVAC201

One state of the board is tested (see STATE), so a message that is only accepted in another state still
shows as a reaction, but without its answer. Reaction means: program code ran that did not run before.
Prints:  first-last word   number of new addresses   answers to the first word, without the frame
"""
import argparse, os, re, subprocess, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import cobus

STATE = {   # start-up time in s, C statement before the start, messages that bring the board into a useful state
    'EOS123': (8, '', []), 'EOS134': (8, '', []),
    'HT118': (4, '', ['6000']), 'HT121': (4, '', ['6000']),
    'EVAC201': (100, 'P.t_heat=0', []),
    'LV104': (30, '', ['4404', '6304', '71000000']), 'LV107': (30, '', ['4404', '6304', '71000000']),
    'ACU108': (3, 'dip=0', ['6000']),
}


def probe(name, length, par, jobs):
    addr, src, opt, _, _ = cobus.H8[name]
    boot, setup, before = STATE[name]
    d = tempfile.mkdtemp(prefix='probe_'); src = os.path.join(cobus.B, src)
    subprocess.run(['gcc', '-w', '-O2', '-DBOARD="%s"' % src, '-DADDR=%d' % addr, *opt.split(), *(['-DSETUP=' + setup] if setup else []),
                    '-I', os.path.dirname(src), '-o', d + '/probe', os.path.join(cobus.HERE, 'probe.c'), '-lm'], check=True)
    open(d + '/rom', 'wb').write(cobus.h8rom(name))
    subprocess.run([d + '/probe', d + '/rom', str(boot), str(length), par, str(jobs), *before], env={**os.environ, 'OUTFILE': d + '/out'}, check=True)
    r = {}
    for f in os.listdir(d):
        if f.startswith('out.'):
            for l in open(os.path.join(d, f)):
                w, n, h, *m = l.split(); r[int(w, 16)] = (int(n), h, m)
    return r


def report(r):
    """Lines for the words that differ from what an unknown message does. Words next to each other with the
    same kind of answer are joined, and the answers of the first one are shown."""
    from collections import Counter
    plain = Counter(x[1] for x in r.values()).most_common(1)[0][0]
    out = []
    for hi in range(256):
        row = [r[hi << 8 | lo] for lo in range(256)]
        usual, times = Counter(x[1] for x in row if not x[2]).most_common(1)[0] if any(not x[2] for x in row) else (None, 0)
        def kind(x):
            if x[1] == plain or x[1] == usual and 40 < times < 256 and not x[2]: return None
            return tuple(a[:2] for a in x[2]) or 'no answer'
        lo = 0
        while lo < 256:
            k, e = kind(row[lo]), lo
            while e < 255 and kind(row[e + 1]) == k: e += 1
            if k: out.append((hi, lo, e, max(x[0] for x in row[lo:e + 1]), ' '.join(row[lo][2])))
            lo = e + 1
    return out


if __name__ == '__main__':
    a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    a.add_argument('board'); a.add_argument('--len', type=int, default=2); a.add_argument('--par', default='0001')
    a.add_argument('--jobs', type=int, default=os.cpu_count())
    o = a.parse_args()
    print('# %s, messages of %d bytes%s' % (o.board, o.len, '' if o.len == 2 else ', second word ' + o.par))
    for hi, lo, e, n, m in report(probe(o.board, o.len, o.par, o.jobs)):
        print(('%02X%02X%s %5d  %s' % (hi, lo, '-%02X' % e if e > lo else '   ', n, m)).rstrip())
