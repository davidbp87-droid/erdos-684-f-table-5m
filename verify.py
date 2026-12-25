#!/usr/bin/env python3
"""Standard-library verifier (wrapper) for the Erdős #684 package.

- Decompresses f_table.bin.xz, checks its SHA-256.
- Recomputes f(n) from the definition (exact binomial smooth part)
  for n <= 200 and compares with the table.
- Checks the record summary claimed in the README from the table.
- Negative control: a tampered table entry must be detected.
The full independent recomputation to n = 5,000,000 is verify684.c
(Legendre floor-sum valuations, a different method from the search);
see logs/verify.log.
"""
import hashlib
import itertools
import lzma
import math
import os
import struct
import sys
from math import comb

N = 5_000_000
EXPECTED_SHA256 = "56cc5c6c40cd85e6e8fc08ee949006860a4bc24074892e098286aa3e1c755bf2"


def f_bruteforce(n):
    for k in range(0, n + 1):
        x = comb(n, k)
        u = 1
        for p in range(2, k + 1):
            if all(p % d for d in range(2, p)):
                while x % p == 0:
                    u *= p
                    x //= p
        if u > n * n:
            return k
    return -1


def main():
    here = os.path.dirname(os.path.abspath(__file__))
    raw = lzma.decompress(open(os.path.join(here, "f_table.bin.xz"), "rb").read())
    digest = hashlib.sha256(raw).hexdigest()
    print(f"table bytes={len(raw)} sha256={digest}")
    assert digest == EXPECTED_SHA256
    assert len(raw) == 4 * (N + 1)
    table = struct.unpack(f"<{N + 1}i", raw)

    for n in range(1, 201):
        assert table[n] == f_bruteforce(n), n
    print("brute-force check n<=200: OK")

    undef = [n for n in range(1, N + 1) if table[n] < 0]
    maxf = max(table[1:])
    maxn = table.index(maxf)
    bestn, bestf, bestratio = None, None, 0.0
    for n in range(3, N + 1):
        if table[n] > 0:
            r = table[n] / math.log(n)
            if r > bestratio:
                bestratio, bestn, bestf = r, n, table[n]
    print(f"max f = {maxf} at n = {maxn}")
    print(f"max f(n)/log n = {bestratio:.8f} at n = {bestn}, f = {bestf}")
    print(f"undefined count = {len(undef)}, last undefined n = {max(undef)}")
    assert (maxf, maxn) == (114, 1772414)
    assert (bestn, bestf) == (397231, 103)
    assert len(undef) == 18 and max(undef) == 23

    # Negative control: tampering must change the hash / brute check.
    tampered = bytearray(raw)
    tampered[4 * 100] ^= 1
    assert hashlib.sha256(bytes(tampered)).hexdigest() != EXPECTED_SHA256
    print("negative control (tampered table): rejected=True")

    print("ALL CHECKS PASS")
    return 0


if __name__ == "__main__":
    sys.exit(main())
