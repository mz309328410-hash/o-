#!/usr/bin/env python3
"""Cross-check the prefix formula against the source deletion recursion."""
from functools import lru_cache
from itertools import product


@lru_cache(None)
def direct(delays):
    if not delays:
        return (1,)
    # Right-to-left order, so index i counts remaining rays on the right.
    out = [0] * (len(delays)*(len(delays)-1)//2 + 1)
    for i, v in enumerate(delays):
        if v != 1:
            continue
        child = tuple(max(1, w-1) for j, w in enumerate(delays) if j != i)
        for k, a in enumerate(direct(child)):
            out[i+k] += a
    return tuple(out)


def prefix(delays):
    n = len(delays)
    if n == 0:
        return (1,)
    if n == 1:
        return (int(delays[0] == 1),)
    a = [1]
    for r in range(2, n-1):
        b = [0]*(len(a)+r-1)
        for i, z in enumerate(a):
            for j in range(r):
                b[i+j] += z
        a = b
    out = [0]*(n*(n-1)//2+1)
    for x, f in enumerate(delays):
        if f != 1:
            continue
        for y, g in enumerate(delays):
            if x == y or g > 2:
                continue
            shift = x+y-int(x<y)
            for j, z in enumerate(a):
                out[shift+j] += z
    return tuple(out)


if __name__ == "__main__":
    count = 0
    for n in range(8):
        for delays in product((1, 2, 3), repeat=n):
            assert direct(delays) == prefix(delays), delays
            count += 1
    # Garstka's known nonunimodal four-delay example from Remark 3.4.
    control = direct((2, 1, 4, 1, 2))
    assert control == (0, 0, 1, 4, 5, 4, 5, 4, 1, 0, 0)
    print(f"Source-recursion cross-check passed: {count} assignments and 21412 control.")
