"""Check the four-applicant comparison for every number of firms."""

from itertools import combinations, combinations_with_replacement, permutations, product

from proposal_polynomials import common_expectation, reverses_triple, scaled_expectation


RANKINGS = tuple(permutations(range(4)))
PRIORITIES = tuple(tuple(order.index(a) for a in range(4)) for order in RANKINGS)
DISCOVERY_ORDERS = tuple(permutations(range(4)))


def main():
    all_types = range(len(RANKINGS))
    baseline = common_expectation(4)
    assert scaled_expectation((PRIORITIES[0],) * 3) == baseline
    differences = {
        types: tuple(x - y for x, y in zip(
            scaled_expectation(tuple(PRIORITIES[i] for i in types)), baseline
        ))
        for types in product(all_types, repeat=3)
    }
    reversals = {
        (a, b) for a, b in combinations(all_types, 2)
        if reverses_triple(PRIORITIES[a], PRIORITIES[b]) or reverses_triple(PRIORITIES[b], PRIORITIES[a])
    }
    checked = equal = 0
    for types in combinations_with_replacement(all_types, 4):
        coeffs = [0] * len(baseline)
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
