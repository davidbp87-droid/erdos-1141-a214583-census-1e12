# Erdős #1141 — exact census of A214583 to 10^12

> **Correction / citation update (2026-12-26).** The 10^10 bound is already in OEIS and must be cited as such (submission vvmwce). Any wording below presenting the census as beyond the OEIS frontier by that factor, or as new ground relative to the 10^10 bound, is withdrawn. This correction supersedes any contrary novelty, priority, sharpness or wording claim anywhere below in this package. Signed: David Balsa <davidbp87@gmail.com>. Consent to publish: yes. AI disclosure: prepared with Muse Spark 1.3; David Balsa did not personally check this work. No peer review. Finite partial result only — not a complete solution and not prize-eligible.


**Result (finite partial, not a new solution).** The integers n ≤ 10^12 such
that n − k² is prime for every k ≥ 1 with k² < n and gcd(k, n) = 1 are
exactly the 41 known terms of OEIS A214583, the largest being 1722. In
particular there is no term in (1722, 10^12].

The infinitude question itself was already answered negatively in substance
by Alexeev–Putterman–Sawhney–Sellke–Valiant (arXiv:2604.06609, 2026),
deducing finiteness from Pollack (2017); that proof is ineffective (Siegel),
so it gives no explicit bound on the largest term. This package supplies an
explicit computational bound. It does not reprove finiteness and claims no
prize.

## Method

Direct check from the definition for n ≤ N0 = 12,524,648. For n > N0:
n > 3 satisfying the property is even (k = 1). Sieve lemma: let p ≤ 127 be
an odd prime and suppose n mod p is a nonzero quadratic residue r². Let S be
the primes s ≤ B with s ≡ ±r (mod p), B chosen so ∏S > 10^12 (verified by
exact integer arithmetic in `products.py`; worst case B = 3539 at
(p, r) = (103, 37), hence N0 = 3539² + 127). If every s ∈ S shared a factor
with n, each such prime would divide n, so ∏S | n, contradicting
∏S > 10^12 ≥ n. Hence some s ∈ S is coprime to n; n > B² + p gives
s² < n − p, and p | n − s² with n − s² > p, so n − s² is composite and n
fails the property. Therefore every term n > N0 satisfies: n mod p is 0 or
a quadratic nonresidue for all odd primes p ≤ 127.

`census1141.c` sieves even n by these residue conditions (grouped periodic
masks over m = n/2), then checks every survivor directly from the
definition, with deterministic Miller–Rabin bases 2,3,5,7,11,13,17
(valid below 341,550,071,728,321). Survivor witnesses (first failing k)
are in `census1e12_survivors.txt`.

## Verification

- `verify.py`: independent direct census to 2·10^6; checks every survivor
  witness; negative controls (1722 in, 1724 and 968 out, fake witness
  rejected).
- `alt1141.py`: second implementation (numpy stride marking, different
  algorithm) reproducing the survivor list to 10^10.
- `products.py`: exact product condition for every (p, r).
- Clean-copy run: see `run.sh` / `clean_copy.log`.

## Novelty check (2026-12-26, before computing; repeated before publishing)

OEIS A214583 / A224075 / A224076: 41 terms, largest 1722; A224075 b-file is
rows 1..41 only; Links checked. An unverified annotation in a GitHub
formalisation repository claimed no terms below 10^10 (no method given);
the 10^10 bound is already in OEIS (cite it; see correction above) and this census is fully documented. Web searches of
Zenodo/DataCite by problem number and of erdosproblemaday submissions
located no census deposit or submission for #1141 (not a priority proof).
December 2026 claims: finiteness/Lean formalisation as above; no explicit
largest-term bound located.

## Reproduce

```
./run.sh            # full census to 10^12 (nice -n 10), then verify.py
```

Counts, hashes and timings: `census1e12.log`, `SHA256SUMS`.
