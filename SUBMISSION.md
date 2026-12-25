# Submission — Erdős Problem #220 (finite exact ratio records)

- Submitter: David Balsa <davidbp87@gmail.com>
- Date: 2026-12-26
- Publish consent: yes
- AI disclosure: prepared with Muse Spark 1.3. David Balsa did not
  personally check this work. It has not been peer reviewed.

## Claim

Finite partial result only — not a solution of #220 (proved by
Montgomery–Vaughan 1986) and no prize claim (historical $500 not
claimed).

Exact records of R(k)=phi(k)s(k)/k^2 for k<=1021020, extending OEIS
A322165 beyond 510510: new record term k=1021020 with
R=1.333699455625, no intermediate k reaching R(510510); plus exact
s(k) table to k=200000 extending A322144's located b-file (k<=10000).

## How to check

    ./run.sh          # regenerate results.txt/table.csv + verifier
    python3 verify.py # direct totatives k<=5000, controls

Novelty check 2026-12-25: OEIS A322144/A322165 b-files and Links
checked before computing; no Dec-2026 Zenodo/DataCite claim and no
Erdős Problem a Day submission for #220 located. Strict "untouched"
does not hold; finite record extension only.
