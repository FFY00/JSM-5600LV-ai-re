#!/usr/bin/env python3
"""Unpack all files of an InstallShield 3 archive (.z) with its folders. Usage: unpack.py FILE.z FOLDER"""
import os, sys
from concurrent.futures import ProcessPoolExecutor
sys.dont_write_bytecode = True
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '../../../Tools'))
from isz_extract import listz, job

if __name__ == '__main__':
    src, dst = sys.argv[1:3]; jobs = []
    for folder, name, size, packed, offset in listz(src)[1]:
        d = os.path.join(dst, *[p for p in folder.replace('\\', '/').split('/') if p not in ('', '.', '..')]); os.makedirs(d, exist_ok=True)
        jobs.append((src, offset, packed, size, os.path.join(d, os.path.basename(name))))
    with ProcessPoolExecutor(4) as ex: bad = [r for r in ex.map(job, jobs) if r[1] is not True]
    for r in bad: print('ERROR', *r)
    print(len(jobs) - len(bad), 'files from', os.path.basename(src)); sys.exit(bool(bad))
