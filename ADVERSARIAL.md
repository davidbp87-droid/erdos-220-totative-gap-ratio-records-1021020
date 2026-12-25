# Adversarial checks — #220

- Second implementation: Python direct gcd enumeration of totatives
  (`verify.py`) vs C marking/reduction solver; s(k) agrees k<=5000,
  records agree with OEIS A322165 initial terms.
- Reduction audit: s(k)=m·F(rad(k))−4 checked directly k<=2000;
  F(2r)=4F(r) spot-checked r=3,15,105,1155,15015 (proof in README:
  translate of totative set, gaps double).
- Headline audit: s(510510)=3771584 and s(1021020)=7543172 recomputed
  by direct gcd enumeration in verify.py; ratio order exact via
  Fraction.
- Negative controls: tampered s(30) rejected; formula omitting the
  +4(m−1) correction (s=m·s(rad)) fails at k=12 (32 vs 36), detected.
- Completeness: solver scans every k<=1021020 (not only candidates),
  so "no intermediate record" is exhaustive, with exact __int128
  cross-multiplication for ratio comparisons (no floating point in
  decisions; decimals printed only).
- Clean-copy: `./run.sh` in a fresh copy regenerates results.txt and
  table.csv identically and verify.py passes.
