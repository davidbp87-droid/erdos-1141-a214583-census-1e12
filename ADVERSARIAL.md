# Adversarial self-audit (#1141)

No independent reviewer was available (depth-limited subagent); this is a
self-audit against the strongest objections, plus independent code paths.

1. **Sieve lemma gap?** If n mod p = r² ≠ 0, representatives s ≡ ±r (mod p)
   prime, s ≤ B, product > 10^12. If all share a factor with n, each s | n
   (s prime), distinct primes, so product | n ≤ 10^12, contradiction.
   Coprime s gives p | n − s², n − s² > p since n > N0 ≥ B² + 127 ≥ s² + p.
   Also s ≥ 2 and s² < n, gcd(s, n) = 1, so k = s is a valid witness.
   Edge cases: s = p impossible (r ≠ 0 mod p); n = N0 boundary handled by
   direct check up to and including N0.
2. **Product condition actually verified?** `products.py` exact integer
   arithmetic for every (p, r), p ≤ 127; worst B = 3539 < sqrt(N0).
3. **Mask bug?** Grouped periodic masks tested by `alt1141.py` (numpy
   stride marking, different algorithm) reproducing survivors to 10^10;
   mask table construction is a rotation of the period bit array, and the
   pilot at 10^9 with the old O(64L) table gave identical terms.
4. **Miller–Rabin bases?** Deterministic set for < 341,550,071,728,321
   cited; X = 10^12 inside range. Survivor witnesses rechecked in Python
   with the same bases but independent implementation; direct census to
   2·10^6 in Python agrees with the 41 terms.
5. **Odd n / k = 0?** k = 0 excluded for n > 1 (gcd(n,0) = n); n = 1 direct.
   Odd n > 3 fails at k = 1 (n − 1 even > 2); n = 3 is a term, direct.
6. **Novelty overstated?** Unverified "no terms < 10^10" annotation
   declared; claim is only the documented census to 10^12, no priority
   proof. Finiteness credited to APSSV26b/Pollack; not a solution claim.
7. **Negative controls:** 1724, 968 rejected; fake witness for 1722
   rejected; omitting a sieve prime would only add survivors (superset),
   each still checked directly — so a mask error that *keeps* extra n is
   harmless; the dangerous direction (dropping a term) is covered by the
   alt implementation and the direct census overlap.
