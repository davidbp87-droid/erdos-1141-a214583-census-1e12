#!/bin/sh
# Full reproduction: census to 10^12 + verification. nice -n 10.
set -e
cd "$(dirname "$0")"
gcc -O3 -march=native -o census1141 census1141.c -lm
nice -n 10 python3 products.py 1000000000000 > products1e12.txt
grep '^X=' products1e12.txt
nice -n 10 ./census1141 1000000000000 12524648 census1e12 > census1e12.log
tail -n 1 census1e12.log
nice -n 10 python3 verify.py census1e12_terms.txt census1e12_survivors.txt
