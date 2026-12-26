/* Exact census of A214583 (Erdos #1141) up to X.
 *
 * P(n): n-k^2 prime for every k>=1 with k^2<n and gcd(k,n)=1.
 * (k=0 only matters for n=1, where 1-0=1 is not prime.)
 *
 * Method.  n<=N0 checked directly from the definition.
 * For n>N0: n>3 with P(n) is even (k=1).  Write n=2m.
 * Sieve lemma: let p be an odd prime <=61 and suppose n mod p is a nonzero
 * quadratic residue r^2.  Let S be the primes s<=B with s = +/-r (mod p),
 * where B is chosen so prod(S) > X (verified in the package by exact
 * integer arithmetic, see products.py).  If every s in S shared a factor
 * with n then every s would divide n, so prod(S) | n, contradicting
 * prod(S) > X >= n.  Hence some s in S is coprime to n; for n > B^2+p we
 * have s^2 < n-p, and p | n-s^2 with n-s^2 > p, so n-s^2 is composite and
 * P(n) fails.  Therefore P(n), n>N0:=Bmax^2+127, implies n mod p is 0 or a
 * quadratic nonresidue for every odd prime p<=127.
 * The sieve keeps even n satisfying those residue conditions (grouped
 * periodic masks over m=n/2); every survivor is then checked directly
 * from the definition, with deterministic Miller-Rabin for < 341,550,071,728,321
 * (bases 2,3,5,7,11,13,17), which covers X<=10^13.
 *
 * Usage: census1141 X N0 out_prefix
 * Writes out_prefix_terms.txt, out_prefix_survivors.txt (n witness_k),
 * and prints block survivor counts + totals to stdout.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>

typedef unsigned long long u64;
typedef __uint128_t u128;

static u64 mulmod(u64 a, u64 b, u64 mod) { return (u64)((u128)a * b % mod); }
static u64 powmod(u64 a, u64 d, u64 mod) {
    u64 r = 1;
    while (d) { if (d & 1) r = mulmod(r, a, mod); a = mulmod(a, a, mod); d >>= 1; }
    return r;
}
static int is_prime(u64 n) {
    if (n < 2) return 0;
    static const u64 small[] = {2,3,5,7,11,13,17,19,23,29,31,37};
    for (int i = 0; i < 12; i++) {
        if (n == small[i]) return 1;
        if (n % small[i] == 0) return 0;
    }
    u64 d = n - 1; int s = 0;
    while ((d & 1) == 0) { d >>= 1; s++; }
    static const u64 bases[] = {2,3,5,7,11,13,17}; /* deterministic < 341550071728321 */
    for (int i = 0; i < 7; i++) {
        u64 a = bases[i] % n;
        if (a == 0) continue;
        u64 x = powmod(a, d, n);
        if (x == 1 || x == n - 1) continue;
        int comp = 1;
        for (int r = 1; r < s; r++) {
            x = mulmod(x, x, n);
            if (x == n - 1) { comp = 0; break; }
        }
        if (comp) return 0;
    }
    return 1;
}
static u64 ugcd(u64 a, u64 b) { while (b) { u64 t = a % b; a = b; b = t; } return a; }

/* Return 1 if P(n); else 0 and *wit = first failing k (0 if none, n<=2). */
static int check_P(u64 n, u64 *wit) {
    if (n <= 2) { *wit = (n == 2) ? 1 : 0; return 0; }
    for (u64 k = 1; k * k < n; k++) {
        if (ugcd(k, n) != 1) continue;
        if (!is_prime(n - k * k)) { *wit = k; return 0; }
    }
    *wit = 0; return 1;
}

static const int primes127[] = {3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97,101,103,107,109,113,127};
#define NPRIMES 30
/* groups of primes with product period L (in m) */
static const int groups[][6] = {
    {3,5,7,11,13,17}, {19,23,29,31,0,0}, {37,41,43,0,0,0}, {47,53,59,0,0,0},
    {61,67,71,0,0,0}, {73,79,83,0,0,0}, {89,97,101,0,0,0}, {103,107,109,0,0,0},
    {113,127,0,0,0,0}
};
#define NGROUPS 9

static int is_qr_nonzero(int a, int p) {
    a %= p; if (a < 0) a += p;
    if (a == 0) return 0;
    for (int r = 1; r < p; r++) if ((r * r) % p == a) return 1;
    return 0;
}

int main(int argc, char **argv) {
    if (argc != 4) { fprintf(stderr, "usage: census1141 X N0 out_prefix\n"); return 2; }
    u64 X = strtoull(argv[1], NULL, 10);
    u64 N0 = strtoull(argv[2], NULL, 10);
    const char *prefix = argv[3];
    if (X >= 341550071728321ULL) { fprintf(stderr, "X too large for MR bases\n"); return 2; }
    char path[1024];
    snprintf(path, sizeof path, "%s_terms.txt", prefix);
    FILE *fterms = fopen(path, "w");
    snprintf(path, sizeof path, "%s_survivors.txt", prefix);
    FILE *fsurv = fopen(path, "w");
    if (!fterms || !fsurv) { perror("fopen"); return 2; }

    u64 nterms = 0;
    /* direct check n<=min(N0,X) */
    u64 direct_upto = N0 < X ? N0 : X;
    for (u64 n = 1; n <= direct_upto; n++) {
        u64 wit;
        if (check_P(n, &wit)) { fprintf(fterms, "%llu\n", n); nterms++; }
    }
    printf("direct_upto=%llu terms_so_far=%llu\n", direct_upto, nterms);
    fflush(stdout);
    if (X <= N0) { fclose(fterms); fclose(fsurv); printf("total_terms=%llu survivors=0\n", nterms); return 0; }

    /* Build group masks: table[t] = 64 allowed bits for m starting at phase t mod L */
    typedef struct { u64 L; u64 *table; } Group;
    Group G[NGROUPS];
    for (int g = 0; g < NGROUPS; g++) {
        u64 L = 1;
        for (int i = 0; i < 6 && groups[g][i]; i++) L *= (u64)groups[g][i];
        unsigned char *allowed = malloc(L);
        for (u64 m = 0; m < L; m++) {
            int ok = 1;
            for (int i = 0; i < 6 && groups[g][i] && ok; i++) {
                int p = groups[g][i];
                int nmod = (int)((2 * (m % (u64)p)) % (u64)p);
                if (is_qr_nonzero(nmod, p)) ok = 0;
            }
            allowed[m] = ok;
        }
        /* pack allowed bits duplicated to length 2L+64, then table[t] is
           the 64-bit window starting at bit t (rotation of the period) */
        u64 nwordsA = (2 * L + 128) / 64 + 1;
        u64 *A = calloc(nwordsA, sizeof(u64));
        for (u64 i = 0; i < 2 * L + 64; i++)
            if (allowed[i % L]) A[i / 64] |= 1ULL << (i % 64);
        u64 *table = malloc(L * sizeof(u64));
        for (u64 t = 0; t < L; t++) {
            u64 idx = t / 64; int sh = (int)(t % 64);
            table[t] = sh ? (A[idx] >> sh) | (A[idx + 1] << (64 - sh)) : A[idx];
        }
        free(A);
        free(allowed);
        G[g].L = L; G[g].table = table;
        printf("group %d period %llu\n", g, L);
    }
    fflush(stdout);

    /* m range: n=2m in (N0, X] */
    u64 m_lo = N0 / 2 + 1;
    u64 m_hi = X / 2;
    const u64 BLOCK_WORDS = 1ULL << 20; /* 67M m-values, 8 MiB */
    u64 *bits = malloc(BLOCK_WORDS * sizeof(u64));
    u64 total_survivors = 0, block_id = 0;
    for (u64 m_start = m_lo; m_start <= m_hi; m_start += BLOCK_WORDS * 64, block_id++) {
        u64 m_end = m_start + BLOCK_WORDS * 64 - 1;
        if (m_end > m_hi) m_end = m_hi;
        u64 nwords = (m_end - m_start) / 64 + 1;
        for (u64 w = 0; w < nwords; w++) bits[w] = ~0ULL;
        for (int g = 0; g < NGROUPS; g++) {
            u64 L = G[g].L; u64 *table = G[g].table;
            u64 t = m_start % L;
            for (u64 w = 0; w < nwords; w++) {
                bits[w] &= table[t];
                t += 64; if (t >= L) t %= L;
            }
        }
        u64 block_surv = 0;
        for (u64 w = 0; w < nwords; w++) {
            u64 word = bits[w];
            while (word) {
                int j = __builtin_ctzll(word);
                word &= word - 1;
                u64 m = m_start + w * 64 + j;
                if (m > m_hi) continue;
                u64 n = 2 * m;
                block_surv++; total_survivors++;
                u64 wit;
                int ok = check_P(n, &wit);
                fprintf(fsurv, "%llu %llu\n", n, ok ? 0ULL : wit);
                if (ok) { fprintf(fterms, "%llu\n", n); nterms++; }
            }
        }
        printf("block %llu m=[%llu,%llu] survivors=%llu cum_terms=%llu\n",
               block_id, m_start, m_end, block_surv, nterms);
        fflush(stdout);
    }
    fclose(fterms); fclose(fsurv);
    printf("total_terms=%llu survivors=%llu X=%llu N0=%llu\n", nterms, total_survivors, X, N0);
    return 0;
}
