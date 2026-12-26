#!/usr/bin/env python3
"""Exact verification of the sieve-lemma product condition for #1141.

For each odd prime p<=127 and each nonzero quadratic residue class r^2 mod p
(representative r in 1..(p-1)/2), find the smallest B such that the product
of all primes s<=B with s = +/-r (mod p) exceeds X.  Exact integer
arithmetic; products are capped at X+1 during accumulation but the final
comparison is exact (cap only stops growth once > X, which is the claim).
"""
import sys

def primes_upto(n):
    sieve = bytearray(b"\x01") * (n + 1)
    sieve[0:2] = b"\x00\x00"
    for i in range(2, int(n ** 0.5) + 1):
        if sieve[i]:
            sieve[i*i::i] = b"\x00" * len(sieve[i*i::i])
    return [i for i in range(n + 1) if sieve[i]]

def main(X):
    P = [p for p in primes_upto(127) if p > 2]
    primes = primes_upto(100000)
    Bmax = 0; worst = None; rows = []
    for p in P:
        for r in range(1, (p - 1) // 2 + 1):
            prod = 1; B = None
            for s in primes:
                if s % p == r or s % p == p - r:
                    prod *= s
                    if prod > X:
                        B = s; break
                    if prod > X:  # unreachable, kept explicit
                        pass
                if s > 100000:
                    break
            assert B is not None, (p, r)
            rows.append((p, r, B))
            if B > Bmax:
                Bmax, worst = B, (p, r)
    print(f"X={X} Bmax={Bmax} worst(p,r)={worst} N0=Bmax^2+127={Bmax*Bmax+127}")
    for p, r, B in rows:
        print(f"p={p} r={r} B={B}")
    return Bmax

if __name__ == "__main__":
    for a in sys.argv[1:]:
        main(int(a))
