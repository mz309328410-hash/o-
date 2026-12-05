"""Check the four-applicant comparison for every number of firms."""

from collections import Counter
from functools import lru_cache
from itertools import combinations, combinations_with_replacement, permutations, product


RANKINGS = tuple(permutations(range(4)))
PRIORITIES = tuple(tuple(order.index(a) for a in range(4)) for order in RANKINGS)
DISCOVERY_ORDERS = tuple(permutations(range(4)))
TRIPLES = tuple(combinations(range(4), 3))
POLYNOMIAL_SIZE = 13


@lru_cache(maxsize=None)
def expand_factors(exponents):
    """Expand the product of (x + 4 - t) to the given powers."""
    coefficients = [1]
    for t, exponent in enumerate(exponents):
        for _ in range(exponent):
            expanded = [0] * (len(coefficients) + 1)
            for degree, coefficient in enumerate(coefficients):
                expanded[degree] += (4 - t) * coefficient
                expanded[degree + 1] += coefficient
            coefficients = expanded
    return coefficients


def scaled_expectation(types):
    priorities = [PRIORITIES[i] for i in types]
    tried = [0] * 4
    holders = [-1] * 3
    counts = [0] * 4
    paths = Counter()

    def walk(seen_firms, free, proposals):
        applicant = (free & -free).bit_length() - 1
        before = tried[applicant]
        previously_tried = before.bit_count()
        counts[previously_tried] += 1
        without_applicant = free ^ (1 << applicant)
        step = proposals + 1

        # One path branch represents proposing to the next unseen firm.
        # Its numerator (M - seen_firms) is included in the terminal weight.
        if seen_firms == 3:
            paths[tuple(counts)] += step
        else:
            holders[seen_firms] = applicant
            tried[applicant] = before | (1 << seen_firms)
            walk(seen_firms + 1, without_applicant, step)

        for firm in range(seen_firms):
            if before & (1 << firm):
                continue
            tried[applicant] = before | (1 << firm)
            incumbent = holders[firm]
            if priorities[firm][incumbent] < priorities[firm][applicant]:
                walk(seen_firms, free, step)
            else:
                holders[firm] = applicant
                walk(seen_firms, without_applicant | (1 << incumbent), step)
                holders[firm] = incumbent

        tried[applicant] = before
        counts[previously_tried] -= 1

    walk(0, (1 << 4) - 1, 0)
    polynomial = [0] * POLYNOMIAL_SIZE
    for counts, weight in paths.items():
        for degree, value in enumerate(expand_factors(tuple(4 - count for count in counts))):
            polynomial[degree] += weight * value
    return polynomial


def common_expectation():
    """Compute D(M) times 4 + 1/M + 2/(M-1) + 3/(M-2)."""
    polynomial = [4 * coefficient for coefficient in expand_factors((3, 3, 3, 3))]
    for t in range(3):
        exponents = [3] * 4
        exponents[t] -= 1
        for degree, coefficient in enumerate(expand_factors(tuple(exponents))):
            polynomial[degree] += (t + 1) * coefficient
    return polynomial


def reverses_triple(first, second):
    for triple in TRIPLES:
        best, _, worst = sorted(triple, key=PRIORITIES[first].__getitem__)
        if PRIORITIES[second][worst] < PRIORITIES[second][best]:
            return True
    return False


def main():
    all_types = range(len(RANKINGS))
    baseline = common_expectation()
    assert scaled_expectation((0, 0, 0)) == baseline
    differences = {
        types: tuple(x - y for x, y in zip(scaled_expectation(types), baseline))
        for types in product(all_types, repeat=3)
    }
    reversals = {
        (a, b) for a, b in combinations(all_types, 2)
        if reverses_triple(a, b) or reverses_triple(b, a)
    }
    checked = equal = 0
    for types in combinations_with_replacement(all_types, 4):
        coeffs = [0] * POLYNOMIAL_SIZE
        for a, b, c, _ in DISCOVERY_ORDERS:
            difference = differences[types[a], types[b], types[c]]
            for degree, value in enumerate(difference):
                coeffs[degree] += value

        assert min(coeffs) >= 0, (types, coeffs)
        no_reversal = all(pair not in reversals for pair in combinations(types, 2))
        assert (not any(coeffs)) == (coeffs[0] == 0) == no_reversal, (types, coeffs)
        checked += 1
        equal += no_reversal
    print(f"{len(differences)} ordered triples; {checked} multisets checked; {equal} equality cases.")


if __name__ == "__main__":
    main()
