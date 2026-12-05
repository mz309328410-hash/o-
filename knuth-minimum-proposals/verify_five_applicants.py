"""Check five applicants and at most two firm rankings for all market sizes."""

from itertools import permutations, product

from proposal_polynomials import common_expectation, reverses_triple, scaled_expectation


def main():
    rankings = list(permutations(range(5)))
    identity = rankings[0]
    baseline = common_expectation(5)
    assert scaled_expectation((identity,) * 4) == baseline
    discovery_orders = {
        count: set(permutations((0,) * (5 - count) + (1,) * count))
        for count in range(1, 5)
    }

    checked = equal = 0
    for other in rankings[1:]:
        priorities = (identity, other)
        no_reversal = not (reverses_triple(identity, other) or reverses_triple(other, identity))
        difference = {
            types: tuple(x - y for x, y in zip(
                scaled_expectation(tuple(priorities[i] for i in types)), baseline
            ))
            for types in product(range(2), repeat=4)
        }
        for multiplicity, orders in discovery_orders.items():
            coeffs = [0] * len(baseline)
            for order in orders:
                for degree, value in enumerate(difference[order[:4]]):
                    coeffs[degree] += value
            assert min(coeffs) >= 0, (other, multiplicity, coeffs)
            assert (not any(coeffs)) == (coeffs[0] == 0) == no_reversal, (
                other, multiplicity, coeffs
            )
            checked += 1
            equal += no_reversal
    print(f"{checked} pairs of a ranking and a multiplicity checked; {equal} equality cases.")


if __name__ == "__main__":
    main()
