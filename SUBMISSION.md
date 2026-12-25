# Submission — Erdős Problem #684 (partial, finite computation)

**Claim.** Exact f(n) for every n ≤ 5,000,000, where f(n) is the
least k such that the part of C(n,k) supported on primes ≤ k
exceeds n² (−1/undefined for 18 small n, largest n = 23). Records:
max f(n) = 114 at n = 1,772,414; max f(n)/log n = 7.98928148… at
n = 397,231 (f = 103). This extends OEIS A392019 (n ≤ 73) and the
July 2026 records (n ≤ 100,000). The worst-case order of f(n)
remains open.

**Method.** Kummer carry counts n mod p^a < k mod p^a give
v_p(C(n,k)); u(n,k) is computed in exact integer arithmetic capped
at n². No floating point determines any value.

**How to check.** `python3 verify.py` (standard library only):
hash, brute-force recomputation for n ≤ 200, record summary,
tamper control. `verify684.c` independently recomputes the whole
table via Legendre's floor-sum formula; see `logs/verify.log`.
Table: `f_table.bin.xz`, SHA-256 in `logs/hashes.txt`.

**Novelty.** Searches on 24 December 2026 found no table beyond
n = 100,000. Bounded search, not a proof of priority.

**Disclosure.** Produced with AI assistance (Muse (Meta) Spark 1.3,
with adversarial self-audit; no independent adversarial subagent
review was available in this run), authorised by David Balsa, who
did not personally check the mathematics. Publication consent: yes.
Not peer reviewed. Partial finite result, not a complete solution
of Erdős Problem #684 and not a prize claim.

— David Balsa <davidbp87@gmail.com>

Repository: https://github.com/davidbp87-droid/erdos-684-f-table-5m
