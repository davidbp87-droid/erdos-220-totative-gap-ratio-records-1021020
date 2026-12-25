# Erdős #220 — squared totative gaps: exact ratio records to k = 1021020

Finite partial result only. Erdős #220 asks whether, for totatives
1 = a_1 < ... < a_{phi(n)} = n-1 of n,
sum_{k<phi(n)} (a_{k+1}-a_k)^2 << n^2/phi(n). This was proved by
Montgomery–Vaughan (1986); the historical $500 prize is not claimed.
This package computes exact records of the ratio
R(k) = phi(k) s(k) / k^2, where s(k) is the squared-gap sum, extending
OEIS A322165 beyond its located last term 510510, and an exact s(k)
table to k = 200000 extending the located OEIS A322144 b-file
(k <= 10000) twentyfold.

## Result (exact, `results.txt`, `table.csv`)

The record holders of R(k) for k <= 1021020 are exactly the A322165
terms up to 510510, followed by the new term

  k = 1021020, phi(k) = 184320, s(k) = 7543172,
  R(k) = 1.333699455625 (approx.),

exceeding R(510510) = 1.333698748389. No k in (510510, 1021020)
reaches R(510510); in particular 765765 (radical 255255, multiplier 3)
has R = 1.333698276899 < R(510510). The full record list to 1021020
is in `results.txt`; s(k), phi(k) for k <= 200000 in `table.csv`.

Mechanism: for fixed radical r, R(k) increases towards the cyclic
ratio phi(r)F(r)/r^2 as the multiplier m = k/r grows, where F(r) is
the cyclic squared-gap sum. For r = 510510 the cyclic ratio is
1.333700162859, so multiples of 510510 keep setting records until a
radical with larger cyclic ratio (e.g. 9699690 = 2·3·5·7·11·13·17·19,
cyclic ratio 1.357021943714) takes over at its own scale; that range
is beyond this census and no claim is made there.

## Method

`solver.c`: s(k) = m·F(rad(k)) − 4 with m = k/rad(k), since the
totative pattern mod k is m repeats of the pattern mod rad(k) and the
final wrap gap is 2. F(r) is computed directly for odd squarefree
r <= 1021020 by marking multiples of its prime factors; F(2r) = 4F(r)
for odd r because odd totatives x = 2y+1 mod 2r correspond to y in a
translate of the totatives mod r (y avoids −2^{-1} mod p for each
p|r), so gaps exactly double. Records are compared by exact
cross-multiplication in __int128. Run under `nice -n 10`.

## Verification (adversarial)

`verify.py` is independent: direct gcd enumeration of totatives gives
s(k) for all k <= 5000 matching `table.csv`, records matching A322165
initial terms; the reduction s(k) = m·F(rad(k)) − 4 is checked
directly for k <= 2000; F(2r) = 4F(r) spot-checked; s(510510) and
s(1021020) recomputed directly by gcd enumeration; negative controls
(tampered entry, omitting the +4(m−1) correction) are detected. See
`ADVERSARIAL.md`. Clean-copy `./run.sh` regenerates `results.txt` and
`table.csv` and verifies (several minutes under load).

## Novelty check (2026-12-25, dated search, not priority proof)

OEIS checked before computing: A322144 (s(k); b-file k=1..10000) and
A322165 (ratio records; terms to 510510), including Links. No
December-2026 Zenodo/DataCite claim for #220 and no Erdős Problem a
Day submission for #220 were located in the dated search. Strict
"untouched" does not hold: #220 was proved in 1986 and the OEIS
tables are classical. Only the record extension to 1021020 (new term
1021020, with all intermediate k checked) and the s(k) table to
200000 are claimed as this package's finite contribution.
