#!/usr/bin/env python3
"""Adversarial second implementation for #1141 (numpy stride marking).

Survivors of the residue sieve (odd primes p<=127, n=2m, n mod p not a
nonzero quadratic residue) for n in (N0, X], computed by direct residue
marking -- a different algorithm from the grouped periodic masks in
census1141.c.  Compare survivor list with the C program's.
"""
import sys
import numpy as np

def primes_upto(n):
    s = bytearray(b"\x01") * (n + 1); s[0:2] = b"\x00\x00"
    for i in range(2, int(n ** 0.5) + 1):
        if s[i]: s[i*i::i] = b"\x00" * len(s[i*i::i])
    return [i for i in range(n + 1) if s[i]]

def main(X=10_000_000_000, N0=12_524_648):
    P = [p for p in primes_upto(127) if p > 2]
    forbidden = {}
    for p in P:
        qr = {(r * r) % p for r in range(1, p)}
        forbidden[p] = [mres for mres in range(p) if (2 * mres) % p in qr]
    m_lo, m_hi = N0 // 2 + 1, X // 2
    SEG = 50_000_000
    survivors = []
    for start in range(m_lo, m_hi + 1, SEG):
        end = min(start + SEG - 1, m_hi)
        arr = np.ones(end - start + 1, dtype=bool)
        for p in P:
            for mres in forbidden[p]:
                first = start + ((mres - start) % p)
                if first <= end:
                    arr[first - start::p] = False
        idx = np.flatnonzero(arr)
        survivors.extend((2 * (start + idx)).tolist())
        print(f"segment m<={end} survivors_so_far={len(survivors)}", flush=True)
    print("survivors:", survivors)
    return survivors

if __name__ == "__main__":
    X = int(sys.argv[1]) if len(sys.argv) > 1 else 10_000_000_000
    main(X)
