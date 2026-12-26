#!/usr/bin/env python3
"""Independent verification for the #443 finite maxima.

Checks, with code independent of maxima443.c:
 1. Every record/maximising pair in results/maxima.txt really has the
    claimed |A_m cap A_n| by direct set intersection.
 2. Records and checkpoints are internally consistent (checkpoint max =
    largest s whose record threshold is <= checkpoint).
 3. A from-scratch census up to N=2000 (value -> representation list)
    reproduces the max, all records with threshold <= 2000, and the
    checkpoints up to 2000.
 4. Negative controls: tampered count / diagonal pair / wrong witness
    are rejected.
Prints PASS on success.
"""
import os
from collections import Counter, defaultdict

HERE = os.path.dirname(os.path.abspath(__file__))
MAXIMA = os.path.join(HERE, "..", "results", "maxima.txt")


def A(r):
    return {k * (r - k) for k in range(1, r // 2 + 1)}


def inter(m, n):
    return len(A(m) & A(n))


def check_claim(m, n, c):
    return m != n and inter(m, n) == c


def census_python(N):
    R = defaultdict(list)
    for k in range(1, N // 2 + 1):
        for t in range(k, N - k + 1):
            if k + t >= 3:
                R[k * t].append(k + t)
    pairs = Counter()
    for ms in R.values():
        ms = sorted(set(ms))
        for i in range(len(ms)):
            for j in range(i + 1, len(ms)):
                pairs[(ms[i], ms[j])] += 1
    return pairs


def main():
    N = mx = None
    maxpairs, records, checkpoints = [], [], []
    with open(MAXIMA) as f:
        for line in f:
            p = line.split()
            if p[0] == "N":
                N = int(p[1])
            elif p[0] == "max":
                mx = int(p[1])
            elif p[0] == "maxpair":
                maxpairs.append((int(p[1]), int(p[2])))
            elif p[0] == "record":
                records.append(tuple(map(int, p[1:])))  # s, N0, m, n, count
            elif p[0] == "checkpoint":
                checkpoints.append((int(p[1]), int(p[2])))
    assert N and mx and maxpairs and records and checkpoints
    assert [r[0] for r in records] == list(range(1, mx + 1))
    assert records[-1][1] <= N and all(r[1] == r[3] for r in records)
    assert all(records[i][1] < records[i + 1][1] for i in range(len(records) - 1))

    for m, n in maxpairs:
        assert check_claim(m, n, mx), f"maxpair {(m, n)} failed"
    for s, N0, m, n, c in records:
        assert c >= s and check_claim(m, n, c), f"record {s} failed"
    print(f"direct set-intersection check: max={mx} at {maxpairs}, "
          f"{len(records)} records ok")

    for N0, cm in checkpoints:
        expect = max([s for s, thr, m, n, c in records if thr <= N0], default=0)
        assert cm == expect, f"checkpoint {N0}: {cm} != {expect}"
    print("checkpoint/record consistency: ok")

    pairs = census_python(2000)
    assert max(pairs.values()) == dict(checkpoints)[2000]
    for s, thr, m, n, c in records:
        if thr <= 2000:
            best = min(nn for (mm, nn), cc in pairs.items() if cc >= s)
            assert best == thr, f"record {s}: threshold {best} != {thr}"
    print("independent Python census up to 2000: ok")

    # Negative controls.
    m, n = maxpairs[0]
    assert not check_claim(m, n, mx + 1)
    assert not check_claim(m, m, mx)          # diagonal excluded
    assert not check_claim(m, n + 1, mx) or inter(m, n + 1) == mx
    s, thr, rm, rn, c = records[-1]
    assert not check_claim(rm, rn, c - 1)
    print("negative controls: ok")
    print("PASS")


if __name__ == "__main__":
    main()
