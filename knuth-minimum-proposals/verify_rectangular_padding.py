"""Direct exhaustive small-instance checks of the rectangular padding identity."""
from fractions import Fraction
from itertools import permutations, product


def harmonic(n):
    return sum((Fraction(1, k) for k in range(1, n + 1)), Fraction(0))


def proposals(lists, ranks):
    r, m = len(lists), len(ranks)
    held = [-1] * m
    next_choice = [0] * r
    free = list(range(r - 1, -1, -1))
    while free:
        i = free.pop()
        f = lists[i][next_choice[i]]
        next_choice[i] += 1
        old = held[f]
        if old == -1 or ranks[f][i] < ranks[f][old]:
            held[f] = i
            if old != -1:
                free.append(old)
        else:
            free.append(i)
    return tuple(next_choice)


def exact_mean(r, m, ranks, real_r):
    prefs = tuple(permutations(range(m)))
    total_real = total_dummy = count = 0
    for lists in product(prefs, repeat=r):
        p = proposals(lists, ranks)
        total_real += sum(p[:real_r])
        total_dummy += sum(p[real_r:])
        count += 1
    return Fraction(total_real, count), Fraction(total_dummy, count)


def check(r, m, q):
    original, _ = exact_mean(r, m, q, r)
    padded_q = tuple(tuple(row) + tuple(range(r, m)) for row in q)
    real, dummy = exact_mean(m, m, padded_q, r)
    assert original == real
    assert dummy == (m + 1) * (harmonic(m-r+1)-1)
    rect_baseline = (m+1)*(harmonic(m+1)-harmonic(m-r+1))
    balanced_baseline = (m+1)*harmonic(m)-m
    assert original-rect_baseline == real+dummy-balanced_baseline
    print(f"r={r}, M={m}, rectangular mean={original}, dummy mean={dummy}, gap={original-rect_baseline}")


def main():
    # Rankings are indexed by applicant. Include reversal-free and reversing cases.
    check(1, 3, ((0,),)*3)
    check(2, 3, ((0,1),(1,0),(0,1)))
    check(3, 4, ((0,1,2),)*4)
    check(3, 4, ((0,1,2),(1,0,2),(0,1,2),(1,0,2)))
    check(3, 4, ((0,1,2),(2,1,0),(1,2,0),(0,2,1)))
    print("Five exact padding checks passed.")


if __name__ == "__main__":
    main()
