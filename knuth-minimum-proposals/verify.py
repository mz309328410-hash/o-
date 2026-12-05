"""Check the three-applicant tail and expectation formulas by enumeration."""

from collections import Counter
from fractions import Fraction
from itertools import combinations_with_replacement, permutations, product


def proposal_count(choices, priorities):
    held = [-1] * len(priorities)
    next_choice = [0, 0, 0]
    free = [0, 1, 2]
    while free:
        applicant = free.pop()
        firm = choices[applicant][next_choice[applicant]]
        next_choice[applicant] += 1
        incumbent = held[firm]
        if incumbent == -1 or priorities[firm][applicant] < priorities[firm][incumbent]:
            held[firm] = applicant
            if incumbent != -1:
                free.append(incumbent)
        else:
            free.append(applicant)
    return sum(next_choice)


def distribution(firm_orders, applicant_profiles):
    priorities = [tuple(order.index(a) for a in range(3)) for order in firm_orders]
    return Counter(proposal_count(profile, priorities) for profile in applicant_profiles)


def check(firms):
    rankings = list(permutations(range(3)))
    # An applicant can be rejected by at most two firms, since a firm that
    # receives a proposal stays occupied and there are only three applicants.
    top_choices = list(permutations(range(firms), 3))
    applicants = list(product(top_choices, repeat=3))
    total = len(applicants)
    baseline = distribution((rankings[0],) * firms, applicants)
    expected_baseline = 1 + Fraction(firms + 1, firms) + Fraction(firms + 1, firms - 1)
    assert Fraction(sum(k * v for k, v in baseline.items()), total) == expected_baseline

    profiles = 0
    for orders in combinations_with_replacement(rankings, firms):
        counts = distribution(orders, applicants)
        reversals = sum(g.index(f[-1]) < g.index(f[0]) for f in orders for g in orders)
        assert min(counts) >= 3 and max(counts) <= 7
        for threshold in range(3, 9):
            difference = sum(counts[k] - baseline[k] for k in range(threshold, 8))
            if threshold in (6, 7):
                predicted = Fraction(reversals, firms**3 * (firms - 1)**(threshold - 4))
            else:
                predicted = Fraction(0)
            assert Fraction(difference, total) == predicted, (orders, threshold)
        expectation = Fraction(sum(k * v for k, v in counts.items()), total)
        assert expectation == expected_baseline + Fraction(reversals, firms**2 * (firms - 1)**3)
        profiles += 1
    print(f"{firms} firms: checked {profiles} firm profiles and {total} applicant profiles per case")


if __name__ == "__main__":
    for size in (3, 4):
        check(size)
