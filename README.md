# Erdős Problem #684 — exact f(n) for n ≤ 5,000,000

Erdős Problem #684: write C(n,k) = uv where u is the part supported
on primes ≤ k; let f(n) be the least k with u > n² (undefined for
18 small n, the last being n = 23; OEIS A392019 writes 0 there).
Give bounds for f(n). Known: f(n) ≪ (log n)² (Alexeev–Putterman–
Sawhney–Sellke–Valiant), f(n) ~ 4.730544237…·log n for almost all n
(Li, arXiv:2606.08216), and f(n)/log n is unbounded (Bae,
arXiv:2604.23784v3). The worst-case order remains open. This note is
a finite computation extending the exact table (OEIS A392019 through
n = 73; records through n = 100,000 in the July 2026 working report,
https://www.erdosproblemaday.com/report/684).

## Result

Exact values f(n) for every n ≤ 5,000,000, in `f_table.bin.xz`
(little-endian int32 per n, index 0 unused, −1 = undefined;
SHA-256 of the uncompressed table in `logs/hashes.txt`).

Records in this range:

- max f(n) = 114, first attained at n = 1,772,414;
- max f(n)/log n = 7.98928148…, at n = 397,231 with f(n) = 103
  (the previous ratio record 7.95472908 at n = 4,549, f = 67, is
  surpassed);
- f(n) is undefined exactly for 18 values of n, the largest n = 23;
- full record list and histogram in `logs/search.log`.

For scale, the density-one prediction 4.730544237·log n gives
≈ 73.0 at n = 5·10⁶, while the maximum in range is 114
(≈ 7.39·log n at its location), consistent with the known
unboundedness of f(n)/log n but far from the (log n)² upper bound.

## Method

By Kummer's theorem, v_p(C(n,k)) equals the number of carries when
adding k and n−k in base p, i.e. the number of a ≥ 1 with
n mod p^a < k mod p^a. Hence
u(n,k) = ∏_{p≤k} p^{#{a: n mod p^a < k mod p^a}}, computed in exact
integer arithmetic with cap n² (`search684.c`). No floating point
enters the determination of any f(n); logarithms are used only for
the ratio records.

## Verification

- `python3 verify.py` (standard library only): decompresses the
  table, checks its SHA-256, recomputes f(n) from the definition
  (exact binomial smooth part) for n ≤ 200, checks the record
  summary, and runs a tamper negative control.
- `verify684.c`: independent full recomputation to n = 5,000,000
  using Legendre's floor-sum formula for v_p(C(n,k)) (a different
  method from the search), comparing every entry. Build and run:
  `gcc -O3 -o verify684 verify684.c -lm && xz -dk f_table.bin.xz &&
  ./verify684 5000000 f_table.bin`. Output in `logs/verify.log`.

## Novelty check

Searches on 24 December 2026 found OEIS A392019 through n = 73 and
the July 2026 report's records through n = 100,000, and no table
beyond that. Bounded search, not a proof of priority. The
asymptotic problem #684 remains open; no prize is attached.

## Disclosure

Prepared with AI assistance (Muse (Meta) Spark 1.3, with adversarial
self-audit; no independent adversarial subagent review was available
in this run) at the authorisation of David Balsa, who did not
personally check the mathematics. Publication consent: yes. Not peer
reviewed. Partial finite result only — not a complete solution of
Erdős Problem #684 and not a prize claim.

Repository: https://github.com/davidbp87-droid/erdos-684-f-table-5m
