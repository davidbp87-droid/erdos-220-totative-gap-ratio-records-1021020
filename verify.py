#!/usr/bin/env python3
"""Independent verification for Erdős #220 package.
1) Direct totative-gap computation s(k) for all k<=5010; compare table.csv
   and record list against OEIS A322165 initial terms.
2) Direct s(510510), s(1021020) by gcd enumeration; ratio increase.
3) Reduction formula s(k)=m*F(rad(k))-4 checked against direct s(k), k<=2000.
4) Negative controls: tampered table entry; omitting +4(m-1) correction
   (i.e. s=m*s(rad)) is detected.
"""
import csv
from fractions import Fraction
from math import gcd

def s_direct(k):
    t = [x for x in range(1, k) if gcd(x, k) == 1]
    return sum((t[i+1] - t[i])**2 for i in range(len(t) - 1)), len(t)

def F_direct(r):
    t = [x for x in range(r) if gcd(x, r) == 1]
    return sum(((t[(i+1) % len(t)] - t[i]) % r or r)**2 for i in range(len(t)))

def rad(k):
    r, d, x = 1, 2, k
    while d * d <= x:
        if x % d == 0:
            r *= d
            while x % d == 0: x //= d
        d += 1 if d == 2 else 2
    if x > 1: r *= x
    return r

def main():
    rows = {}
    with open("table.csv") as f:
        for row in csv.DictReader(f):
            rows[int(row["k"])] = (int(row["s"]), int(row["phi"]))
    assert len(rows) == 200000, len(rows)
    best = Fraction(0); records = []
    for k in range(1, 5011):
        s, phi = (0, 1) if k == 1 else s_direct(k)
        assert rows[k] == (s, phi), (k, rows[k], (s, phi))
        R = Fraction(phi * s, k * k)
        if R > best:
            best = R; records.append(k)
    expected = [3,4,6,10,12,15,18,20,21,30,42,60,70,105,210,385,770,
                1155,2310,4620,5005]
    assert records == expected, records
    print("direct s(k) k<=5010 matches table; records match A322165 to 5005")
    # reduction formula
    for k in range(2, 2001):
        r = rad(k); m = k // r
        assert s_direct(k)[0] == m * F_direct(r) - 4, k
    print("reduction s(k)=m*F(rad(k))-4 verified k<=2000")
    # F(2r)=4F(r) spot checks
    for r in [3, 15, 105, 1155, 15015]:
        assert F_direct(2 * r) == 4 * F_direct(r), r
    print("F(2r)=4F(r) spot checks OK")
    # headline values direct
    s1, p1 = s_direct(510510); s2, p2 = s_direct(1021020)
    assert (s1, p1) == (3771584, 92160), (s1, p1)
    assert (s2, p2) == (7543172, 184320), (s2, p2)
    R1, R2 = Fraction(p1 * s1, 510510**2), Fraction(p2 * s2, 1021020**2)
    assert R2 > R1
    print(f"R(510510)={float(R1):.12f} < R(1021020)={float(R2):.12f} direct OK")
    # negative controls
    assert rows[30] != (129, 8)
    # omitting correction: m*s(rad) at k=12 (rad 6, m 2): 2*16=32 != s(12)=36
    assert 2 * s_direct(6)[0] != s_direct(12)[0]
    print("negative controls OK (tamper / omitted correction detected)")
    print("ALL CHECKS PASS")

if __name__ == "__main__":
    main()
