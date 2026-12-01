"""Verify deterministic certificates for the two fixed-shift counterexamples."""

from collections import Counter
from math import gcd, prod

from verify import factorize, require


def certify_prime(number, base, factors):
    require(
        prod(p**exponent for p, exponent in factors.items()) == number - 1,
        "Incorrect factorization of n - 1.",
    )
    require(pow(base, number - 1, number) == 1, "The base fails the first congruence.")
    for p in factors:
        require(factorize(p) == [(p, 1)], f"A factor of n - 1 is composite: {p}")
        residue = pow(base, (number - 1) // p, number)
        require(gcd(residue - 1, number) == 1, f"The base fails the test at {p}.")


def check_counterexample(bound, k, base_c, base_p):
    shift_factors = {
        shift: factorize(shift) for shift in range(3, bound + 1, 4)
    }
    primes = {2} | {p for factors in shift_factors.values() for p, _ in factors}
    modulus = prod(primes)
    c = modulus * k + 1
    p = 4 * modulus * k + 1

    factors = Counter(primes)
    factors.update(dict(factorize(k)))
    certify_prime(c, base_c, factors)
    factors[2] += 2
    certify_prime(p, base_p, factors)

    require(p % 12 == 1 and c % 3 == 1 and 4 * c == p + 3, "Tier 3 check failed.")
    for shift, factors in shift_factors.items():
        require(
            all(p % prime == 1 for prime, _ in factors),
            f"Jacobi obstruction missing at A={shift}.",
        )
    print(f"B={bound}: both primes and all {len(shift_factors)} obstructions verified.")
    print(f"  p={p}")
    print(f"  c={c}")


if __name__ == "__main__":
    check_counterexample(159, 108, 61, 61)
    check_counterexample(1000, 897, 6, 373)
