/* Independent verifier for the Erdős #684 table.
 *
 * Recomputes f(n) for 1 <= n <= N by a different method from the
 * search program: v_p(C(n,k)) via Legendre's floor-sum formula
 *   v_p = sum_a ( floor(n/p^a) - floor(k/p^a) - floor((n-k)/p^a) ),
 * exact integer u(n,k) with cap n^2, and compares against the
 * binary table file (int32 per n, index 0 unused).
 *
 * Usage: verify684 N table.bin
 * Prints PASS and the record summary, or the first mismatch.
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

static int vp_legendre(int n, int k, int p) {
    int v = 0;
    long q = p;
    while (q <= n) {
        v += (int)(n / q) - (int)(k / q) - (int)((n - k) / q);
        if (q > n / p) break;
        q *= p;
    }
    return v;
}

int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "usage: verify684 N table.bin\n"); return 2; }
    int N = atoi(argv[1]);
    FILE *fh = fopen(argv[2], "rb");
    if (!fh) { perror("fopen"); return 2; }
    int *table = malloc((N + 1) * sizeof(int));
    if (fread(table, sizeof(int), N + 1, fh) != (size_t)(N + 1)) {
        fprintf(stderr, "table too short\n"); return 2;
    }
    fclose(fh);

    /* primes up to 500 by trial division (independent of search sieve) */
    int primes[100], np = 0;
    for (int c = 2; c <= 500; c++) {
        int prime = 1;
        for (int d = 2; d * d <= c; d++) if (c % d == 0) { prime = 0; break; }
        if (prime) primes[np++] = c;
    }

    int maxf = 0, maxn = 0, undef = 0, lastundef = 0;
    double bestratio = 0; int bestn = 0, bestf = 0;
    for (int n = 1; n <= N; n++) {
        long long cap = (long long)n * n;
        int fn = -1;
        int klim = n < 500 ? n : 500;
        for (int k = 1; k <= klim; k++) {
            long long u = 1;
            for (int i = 0; i < np && primes[i] <= k; i++) {
                int v = vp_legendre(n, k, primes[i]);
                for (int e = 0; e < v; e++) {
                    if (u > cap / primes[i]) { u = cap + 1; break; }
                    u *= primes[i];
                }
                if (u > cap) break;
            }
            if (u > cap) { fn = k; break; }
        }
        if (fn != table[n]) {
            printf("MISMATCH n=%d table=%d recomputed=%d\n", n, table[n], fn);
            return 1;
        }
        if (fn < 0) { undef++; lastundef = n; continue; }
        if (fn > maxf) { maxf = fn; maxn = n; }
        if (n >= 3) {
            double r = fn / log((double)n);
            if (r > bestratio) { bestratio = r; bestn = n; bestf = fn; }
        }
    }
    printf("PASS N=%d maxf=%d at n=%d bestratio=%.8f at n=%d f=%d undef=%d lastundef=%d\n",
           N, maxf, maxn, bestratio, bestn, bestf, undef, lastundef);
    return 0;
}
