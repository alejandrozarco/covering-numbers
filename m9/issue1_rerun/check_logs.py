#!/usr/bin/env python3
"""Total the per-record logs of search.cpp and compare with the counts published by Solve Overnight.
Usage: python3 check_logs.py [logdir]"""
import glob, os, re, sys
D = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(os.path.abspath(__file__)), 'logs')
# profile: (side records, completion searches) from https://solveovernight.org/816/paper.pdf
REF = {'0221': (160, 6045), '0311': (127, 3574), '0320': (34, 612), '0410': (29, 494), '0500': (0, 0),
       '1111': (951, 2481939), '1210': (531, 660902), '1300': (277, 86311), '2100': (1715, 112698)}
ROW = re.compile(r'rec (\d+) aligned (\d+) searched (\d+) nodes (\d+) sols (\d+) cpu ([\d.]+) END')
ok = True
print('profile records aligned searched nodes covers')
for p, (nrec, nsearch) in REF.items():
    files, recs, tot = sorted(glob.glob(f'{D}/{p}_*of*.log')), [], [0] * 4
    for f in files:
        for line in open(f):
            m = ROW.fullmatch(line.strip())
            if not m:
                ok = False; print('bad line', f, line); continue
            recs.append(int(m[1]))
            for i in range(4): tot[i] += int(m[i + 2])
    good = bool(files) and sorted(recs) == list(range(nrec)) and tot[1] == nsearch and tot[3] == 0
    ok &= good
    print(p, len(recs), *tot, 'ok' if good else 'MISMATCH')
print('ALL OK' if ok else 'FAILED'); sys.exit(not ok)
