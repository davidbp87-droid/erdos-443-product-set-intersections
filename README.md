# Erdős problem #443 — exact finite maxima of |A_m ∩ A_n| for m, n ≤ 12000

Author: David Balsa <davidbp87@gmail.com>
Date: 2026-12-26
Status: finite partial advance (exact finite data for a solved problem).
This is **not** a new solution of Erdős problem #443 and is not
prize-eligible. Not peer reviewed.

## Exact claim

For `r >= 1` let `A_r = { k(r-k) : 1 <= k <= r/2 }` and
`f(m,n) = |A_m ∩ A_n|` for distinct `m, n`. Then:

- **Maximum up to 12000:** `max{ f(m,n) : 1 <= m < n <= 12000 } = 63`,
  attained uniquely at `(m, n) = (11188, 11692)`.
- **Records:** for each `s = 1..63`, `results/maxima.txt` gives the
  least `N0` such that some distinct `m, n <= N0` have `f(m,n) >= s`,
  with a witnessing pair and its exact count. The last records are
  `s=60` at `N0=10576` (pair 10016, 10576), `s=61` at `N0=11184`
  (10656, 11184), `s=62` at `N0=11348` (10828, 11348), and `s=63` at
  `N0=11692` (11188, 11692).
- **Checkpoint maxima:** max over `m < n <= N0` is 6, 8, 13, 19, 27, 34,
  38, 42, 45, 52, 57, 63 for `N0 = 100, 200, 500, 1000, 2000, 3000,
  4000, 5000, 6000, 8000, 10000, 12000` respectively.

Since `f(m,n)` does not depend on the bound, the record thresholds are
exact (not merely "first seen in this run"): any pair with `f(m,n) >= s`
and `max(m,n) < N0` would have appeared in the complete pair table.

## Relation to the problem and prior work (declared honestly)

Erdős problem #443 asks how large `|A_m ∩ A_n|` can be for distinct
`m, n`: can it be arbitrarily large, and is it `(mn)^{o(1)}`? This was
solved independently by Hegyvári (2025) and Cambie (2026, "Solution of
Erdős problem #443", American Mathematical Monthly 133(9), 883; preprint
arXiv:2607.25928): for `m != n` the intersection size is subpolynomial
(`<= m^{O(1/log log m)}`), yet every nonnegative integer occurs as an
intersection size for infinitely many pairs. The contribution here is
only the exact finite maxima/record table above, which we did not find
in that literature.

Novelty check performed 2026-12-26: the Erdős Problem a Day page for
#443 said "NOBODY HAS SENT US AN ATTEMPT YET"; web searches of
Zenodo/DataCite located no December 2026 claim for #443; OEIS searches
located no sequence of these finite maxima or record thresholds. "None
located" is a statement about those searches on that date, not a proof
that no such table exists anywhere.

## Method

A value `v = k*t` with `1 <= k <= t` lies in `A_{k+t}`, and every
element of every `A_r` arises this way. Writing `R(v)` for the set of
`r <= 12000` with `v in A_r`, `f(m,n)` is the number of values `v` with
`m, n` both in `R(v)`. The program `code/maxima443.c` enumerates all
factor pairs `(k,t)`, `k <= t`, `k + t <= 12000`, in blocks of the value
`v = k*t`, groups them by `v` (counting sort within a block),
deduplicates `R(v)`, and increments a triangular pair-count array for
every pair in `R(v)`. Maxima, records and checkpoints are read off the
complete pair table.

Run (single-threaded, `nice -n 10`): about 8 s user time, ~150 MB RAM
(triangular `uint16` pair table).

## Verification

`code/verify443.py` is an independent implementation. It checks every
record and maximising pair by direct set intersection `|A_m ∩ A_n|`,
checks record/checkpoint internal consistency, recomputes the census
from scratch up to `N = 2000` by the value-to-representations method
(reproducing max 27 and all record thresholds up to 2000), and runs
negative controls (tampered count, diagonal pair `m = n`, wrong record
count must be rejected). It prints `PASS`.

Reproduce:

```
cc -O2 -o maxima443 code/maxima443.c
nice -n 10 ./maxima443 12000   # compare with results/maxima.txt
python3 code/verify443.py
```

## Files

- `code/maxima443.c` — primary computation.
- `code/verify443.py` — independent verifier with negative controls.
- `results/maxima.txt` — exact output: maximum, maximising pair,
  records `s = 1..63`, checkpoint maxima.
- `SUBMISSION.md` — submission statement and disclosures.
- `SHA256SUMS` — checksums of the package files.

## Limitations

Finite data only, for distinct parameters `m != n` (the diagonal
`f(m,m) = floor(m/2)` is excluded, as in the problem's intended
reading). No asymptotic claim is made; the growth of the finite maxima
is consistent with, but does not prove, the known subpolynomial bound.
