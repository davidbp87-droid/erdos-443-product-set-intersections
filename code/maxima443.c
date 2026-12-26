/* Erdős problem #443, exact finite maxima of |A_m cap A_n|.
 *
 * A_r = { k(r-k) : 1 <= k <= r/2 }.  A value v = k*t with 1 <= k <= t
 * lies in A_{k+t} (take the factor k; note k <= (k+t)/2).  Conversely
 * every element of A_r arises this way.  Hence, writing R(v) for the set
 * of r <= N such that v in A_r, |A_m cap A_n| is the number of values v
 * with m,n both in R(v).
 *
 * This program enumerates all factor pairs (k,t), k <= t, k+t <= N, in
 * blocks of the value v = k*t, groups them by v (counting sort within a
 * block), and increments a triangular pair-count array for every pair
 * {m,n} subset of R(v), m != n.  It then reports:
 *   - the maximum count over distinct m,n <= N and all maximising pairs;
 *   - for each s >= 1, the least N0 such that some distinct m,n <= N0
 *     have |A_m cap A_n| >= s, with a witnessing pair (records);
 *   - maxima over m,n <= N0 for checkpoint values of N0.
 * Note f(m,n) does not depend on N, so records read off the full pair
 * table are exact.
 *
 * Usage: maxima443 N
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

static long N;
static uint16_t *paircount; /* triangular storage, 0-based m<n */
static inline size_t pcidx(long m, long n) {
    return (size_t)(m * (2 * N - m - 1) / 2 + (n - m - 1));
}
#define PC(m,n) paircount[pcidx(m, n)]

int main(int argc, char **argv) {
    if (argc != 2) { fprintf(stderr, "usage: maxima443 N\n"); return 2; }
    N = atol(argv[1]);
    if (N < 10 || N > 30000) { fprintf(stderr, "N out of range\n"); return 2; }
    paircount = calloc((size_t)N * (N - 1) / 2, sizeof(uint16_t));
    if (!paircount) { fprintf(stderr, "alloc fail\n"); return 1; }

    long vmax = (N / 2) * (N - N / 2);
    const long W = 1 << 20;                 /* value-block width */
    uint32_t *cnt = malloc(sizeof(uint32_t) * W);
    /* entries in a block: at most sum over k of (W/k + 1) < W*log(N)+N;
     * allocate generously and grow if needed */
    size_t ecap = 4 * (size_t)W + 1024;
    uint32_t *eval = malloc(sizeof(uint32_t) * ecap);   /* v - block_start */
    uint32_t *em = malloc(sizeof(uint32_t) * ecap);     /* r = k+t */
    uint32_t *sval = malloc(sizeof(uint32_t) * ecap);
    uint32_t *sm = malloc(sizeof(uint32_t) * ecap);

    for (long v0 = 1; v0 <= vmax; v0 += W) {
        long v1 = v0 + W - 1; if (v1 > vmax) v1 = vmax;
        size_t ne = 0;
        for (long k = 1; k <= N / 2; k++) {
            long tlo = (v0 + k - 1) / k; if (tlo < k) tlo = k;
            long thi = v1 / k; if (thi > N - k) thi = N - k;
            for (long t = tlo; t <= thi; t++) {
                if (ne == ecap) {
                    ecap *= 2;
                    eval = realloc(eval, sizeof(uint32_t) * ecap);
                    em = realloc(em, sizeof(uint32_t) * ecap);
                    sval = realloc(sval, sizeof(uint32_t) * ecap);
                    sm = realloc(sm, sizeof(uint32_t) * ecap);
                    if (!eval || !em || !sval || !sm) { fprintf(stderr, "alloc fail\n"); return 1; }
                }
                eval[ne] = (uint32_t)(k * t - v0);
                em[ne] = (uint32_t)(k + t);
                ne++;
            }
        }
        memset(cnt, 0, sizeof(uint32_t) * W);
        for (size_t i = 0; i < ne; i++) cnt[eval[i]]++;
        size_t sum = 0;
        for (long i = 0; i < W; i++) { size_t c = cnt[i]; cnt[i] = (uint32_t)sum; sum += c; }
        for (size_t i = 0; i < ne; i++) {
            size_t pos = cnt[eval[i]]++;
            sval[pos] = eval[i]; sm[pos] = em[i];
        }
        /* scan groups of equal v; R(v) = distinct m values in group */
        for (size_t i = 0; i < ne;) {
            size_t j = i;
            while (j < ne && sval[j] == sval[i]) j++;
            /* collect distinct m (group is small; insertion dedup) */
            uint32_t ms[512]; int nm = 0;
            for (size_t x = i; x < j; x++) {
                uint32_t m = sm[x]; int seen = 0;
                for (int y = 0; y < nm; y++) if (ms[y] == m) { seen = 1; break; }
                if (!seen) {
                    if (nm == 512) { fprintf(stderr, "R(v) too large\n"); return 1; }
                    ms[nm++] = m;
                }
            }
            for (int x = 0; x < nm; x++) for (int y = x + 1; y < nm; y++) {
                long a = ms[x], b = ms[y];
                if (a > b) { long t = a; a = b; b = t; }
                if (PC(a - 1, b - 1) == 65535) { fprintf(stderr, "count overflow\n"); return 1; }
                PC(a - 1, b - 1)++;
            }
            i = j;
        }
        fprintf(stderr, "value block up to %ld done\n", v1);
    }
    free(cnt); free(eval); free(em); free(sval); free(sm);

    int mx = 0;
    for (long m = 1; m <= N; m++) for (long n = m + 1; n <= N; n++)
        if (PC(m - 1, n - 1) > mx) mx = PC(m - 1, n - 1);
    printf("N %ld\nmax %d\n", N, mx);
    for (long m = 1; m <= N; m++) for (long n = m + 1; n <= N; n++)
        if (PC(m - 1, n - 1) == mx) printf("maxpair %ld %ld\n", m, n);

    /* records: least max(m,n) among pairs with count >= s */
    for (int s = 1; s <= mx; s++) {
        long best = N + 1, bm = 0, bn = 0;
        for (long m = 1; m <= N; m++) for (long n = m + 1; n <= N; n++) {
            if (PC(m - 1, n - 1) >= s && n < best) { best = n; bm = m; bn = n; }
        }
        printf("record %d %ld %ld %ld %d\n", s, best, bm, bn, PC(bm - 1, bn - 1));
    }
    /* checkpoint maxima */
    long checks[] = {100, 200, 500, 1000, 2000, 3000, 4000, 5000, 6000,
                     8000, 10000, 12000, 16000, 20000, 30000};
    for (size_t c = 0; c < sizeof(checks) / sizeof(long); c++) {
        long N0 = checks[c]; if (N0 > N) break;
        int cm = 0;
        for (long m = 1; m <= N0; m++) for (long n = m + 1; n <= N0; n++)
            if (PC(m - 1, n - 1) > cm) cm = PC(m - 1, n - 1);
        printf("checkpoint %ld %d\n", N0, cm);
    }
    free(paircount);
    return 0;
}
