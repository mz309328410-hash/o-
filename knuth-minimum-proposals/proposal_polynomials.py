"""Exact proposal polynomials for markets with a fixed number of applicants."""

from collections import Counter
from functools import lru_cache
from itertools import combinations


@lru_cache(maxsize=None)
def expand_factors(exponents):
    """Expand the product of (x + size - t) to the given powers."""
    size = len(exponents)
    coefficients = [1]
    for t, exponent in enumerate(exponents):
        for _ in range(exponent):
            expanded = [0] * (len(coefficients) + 1)
            for degree, coefficient in enumerate(coefficients):
                expanded[degree] += (size - t) * coefficient
                expanded[degree + 1] += coefficient
            coefficients = expanded
    return coefficients


def scaled_expectation(priorities):
    """Return the scaled polynomial given the rankings before the last discovery."""
    size = len(priorities) + 1
    tried = [0] * size
    holders = [-1] * (size - 1)
    counts = [0] * size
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
        if seen_firms == size - 1:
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

    walk(0, (1 << size) - 1, 0)
    polynomial = [0] * (size * (size - 1) + 1)
    for counts, weight in paths.items():
        for degree, value in enumerate(expand_factors(tuple(size - count for count in counts))):
            polynomial[degree] += weight * value
    return polynomial


def common_expectation(size):
    """Compute the scaled expectation when all firms rank applicants identically."""
    exponents = (size - 1,) * size
    polynomial = [size * coefficient for coefficient in expand_factors(exponents)]
    for t in range(size - 1):
        exponents = [size - 1] * size
        exponents[t] -= 1
        for degree, coefficient in enumerate(expand_factors(tuple(exponents))):
            polynomial[degree] += (t + 1) * coefficient
    return polynomial


def reverses_triple(first, second):
    """Test whether the second priority list reverses extremes of a triple."""
    for triple in combinations(range(len(first)), 3):
        best, _, worst = sorted(triple, key=first.__getitem__)
        if second[worst] < second[best]:
            return True
    return False
