#!/usr/bin/env python3
"""Independent verifier for the #1141 census package.

1. Direct-from-definition census to 2,000,000; compare with terms file.
2. Every survivor row (n, witness_k): witness_k>0 must satisfy
   gcd(k,n)=1, k^2<n, n-k^2 composite; witness_k=0 must satisfy P(n)
   checked directly.  Deterministic Miller-Rabin bases 2,3,5,7,11,13,17
   (valid < 341,550,071,728,321).
3. Negative controls: 1722 passes, 1724 fails, a fake witness is rejected.
"""
import math, sys

def is_prime(n):
    if n < 2: return False
    for p in [2,3,5,7,11,13,17,19,23,29,31,37]:
        if n == p: return True
        if n % p == 0: return False
    d, s = n - 1, 0
    while d % 2 == 0: d //= 2; s += 1
    for a in [2,3,5,7,11,13,17]:
        x = pow(a, d, n)
        if x in (1, n - 1): continue
        for _ in range(s - 1):
            x = x * x % n
            if x == n - 1: break
        else:
            return False
    return True

def P(n):
    if n <= 2: return False
    k = 1
    while k * k < n:
        if math.gcd(k, n) == 1 and not is_prime(n - k * k):
            return False
        k += 1
    return True

def main(terms_path, survivors_path):
    terms = [int(t) for t in open(terms_path).read().split()]
    direct = [n for n in range(1, 2000001) if P(n)]
    assert direct == [t for t in terms if t <= 2000000], (direct, terms)
    print(f"direct census to 2000000 agrees: {len(direct)} terms, largest {direct[-1]}")
    nsurv = 0
    for line in open(survivors_path):
        n, wit = map(int, line.split()); nsurv += 1
        if wit == 0:
            assert P(n) and n in terms, n
        else:
            assert math.gcd(wit, n) == 1 and wit * wit < n
            assert not is_prime(n - wit * wit), (n, wit)
            assert n not in terms
    print(f"survivor witnesses checked: {nsurv}")
    assert P(1722) and not P(1724) and not P(968)
    # fake witness control: k=1 for n=1722 gives prime 1721, must reject
    assert is_prime(1722 - 1)
    print("negative controls PASS (1722 in, 1724/968 out, fake witness rejected)")
    print(f"terms total {len(terms)} largest {terms[-1]}")
    print("VERIFY PASS")

if __name__ == "__main__":
    main(sys.argv[1] if len(sys.argv) > 1 else "census1e12_terms.txt",
         sys.argv[2] if len(sys.argv) > 2 else "census1e12_survivors.txt")
