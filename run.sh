#!/bin/sh
set -e
cd "$(dirname "$0")"
gcc -O2 -o solver solver.c
nice -n 10 ./solver 1021020 table.csv 200000 > results.txt
cat results.txt
python3 verify.py
