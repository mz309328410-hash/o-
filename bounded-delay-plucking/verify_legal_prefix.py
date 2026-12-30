#!/usr/bin/env python3
"""Exact finite certificate for the two formerly unresolved boundary sizes.

Uses direct q-factorial convolution and checks every potential negative-to-
positive difference pair, then all legal-prefix witnesses for the two shifts.
No external dependencies. See legal-prefix-boundary.md for the proof.
"""

from collections import defaultdict
from itertools import product


def factorial_coeffs(m):
    a = [1]
    for r in range(2, m + 1):
        b = [0] * (len(a) + r - 1)
        for i, coefficient in enumerate(a):
            for j in range(r):
                b[i + j] += coefficient
        a = b
    return a


def exponent(i, l):
    # Number of leaves to the right of each of the two successive plucks.
    return i + l - int(l > i)


def certify(n):
    a = factorial_coeffs(n - 2)
    C = (len(a) - 1) // 2
    w = 2*n - 3
    def coeff(k):
        return a[k] if 0 <= k < len(a) else 0
    def d(k):
        return coeff(k) - coeff(k - 1)

    moves = defaultdict(list)
    for i, l in product(range(n), repeat=2):
        if i != l:
            moves[exponent(i, l)].append((i, l))
    assert sorted(moves) == list(range(w+1))
    assert sum(map(len, moves.values())) == n*(n-1)

    # Find the bad relative shifts before translating by p.
    # The determinant is strictly positive precisely when positive
    # weights on these two columns could create a negative then positive
    # first difference. Such a pair is necessary for a failure.
    candidates = checked = 0
    gaps = set()
    minimum = None
    for h in range(1, w+1):
        for j in range(C+1, C+h+1):
            for k in range(j+1, C+h+1):
                if d(j-h)*d(k) <= d(j)*d(k-h):
                    continue
                # Translate both shifts and both difference indices.
                for p in range(w-h+1):
                    q = p+h
                    J, K = j+p, k+p
                    candidates += 1
                    gaps.add(h)
                    weight = {e: d(J-e)-d(K-e) for e in moves}
                    base = sum(len(moves[e])*v for e, v in weight.items() if v < 0)
                    for (i,l), (s,t) in product(moves[p], moves[q]):
                        # Eligible first leaves: at least i,s.
                        # Surviving second leaves: at least i,s,l,t.
                        forced = {(x,y) for x in {i,s} for y in {i,s,l,t}
                                  if x != y}
                        bound = base + sum(max(0, weight[exponent(x,y)])
                                           for x,y in forced)
                        checked += 1
                        if minimum is None or bound < minimum:
                            minimum = bound
    return candidates, checked, sorted(gaps), minimum


if __name__ == "__main__":
    expected = {
        35: (182, 184, [66,67], 203165381034380175668210234908967),
        36: (13, 13, [69], 11747876205047551336419170111706387),
    }
    for n, target in expected.items():
        actual = certify(n)
        print(f"n={n}: candidates, witnesses, gaps, minimum = {actual}")
        assert actual == target
        assert actual[-1] > 0
    print("Both boundary sizes certified exactly.")
