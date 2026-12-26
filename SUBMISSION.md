# Submission — Erdős #1141 (finite partial result)

Exact census of OEIS A214583 to 10^12: the integers n ≤ 10^12 such that
n − k² is prime for every k ≥ 1 with k² < n and gcd(k, n) = 1 are exactly
the 41 known terms, largest 1722; no term in (1722, 10^12]. Method:
residue sieve (odd primes p ≤ 127, representative-prime product condition
verified exactly) plus direct verification of all survivors with witnesses.
The finiteness theorem itself is Alexeev–Putterman–Sawhney–Sellke–Valiant
(arXiv:2604.06609) via Pollack, ineffective; this is an explicit bound, not
a new solution and not prize-eligible. Novelty checked 2026-12-26 against
OEIS A214583/A224075/A224076 (b-file/Links), Zenodo/DataCite, and
erdosproblemaday submissions; an unverified annotation claiming no terms
below 10^10 is declared in the README. Code, logs, survivor witnesses,
independent verifier and second implementation are in the repository.

Signed: David Balsa <davidbp87@gmail.com>
Consent to submit: yes.
AI disclosure: this work was produced with Muse Spark 1.3 (Meta).
David Balsa authorised the work and did not personally check the
mathematics. No peer review.
