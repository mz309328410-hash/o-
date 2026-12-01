"""Verify the finite certificates in the prime-square shift note."""

from fractions import Fraction
from math import gcd


def require(condition, message):
    if not condition:
        raise ValueError(message)


def factorize(number):
    """Return (prime, exponent) pairs by deterministic trial division."""
    factors = []
    divisor = 2
    while divisor * divisor <= number:
        exponent = 0
        while number % divisor == 0:
            number //= divisor
            exponent += 1
        if exponent:
            factors.append((divisor, exponent))
        divisor = 3 if divisor == 2 else divisor + 2
    if number > 1:
        factors.append((number, 1))
    return factors


def first_denominator(prime, shift):
    return (prime * prime + shift) // 4


def has_split(prime, shift):
    """Check all divisor residues of (p^2 x)^2, with p coprime to A."""
    require(gcd(prime, shift) == 1, "The split test assumes gcd(p, A) = 1.")
    x = first_denominator(prime, shift)
    denominator = prime * prime * x
    residues = {1}
    for factor, exponent in [(prime, 2)] + factorize(x):
        powers = {pow(factor, k, shift) for k in range(2 * exponent + 1)}
        residues = {r * power % shift for r in residues for power in powers}
    return (-denominator) % shift in residues


def check_tier_3(prime, expected_factors):
    require(factorize(prime) == [(prime, 1)], f"{prime} is composite.")
    require(prime % 12 == 1, f"{prime} is outside the residue class.")
    factors = factorize((prime + 3) // 4)
    require(factors == expected_factors, f"Unexpected factors for p={prime}.")
    require(all(q % 3 == 1 for q, _ in factors), f"{prime} is outside Tier 3.")


def main():
    check_tier_3(241, [(61, 1)])
    require(all(has_split(241, shift) for shift in (7, 35)), "Expected A=7 and A=35.")
    require(not has_split(241, 15), "A=15 should fail for p=241.")
    n_35 = 241**2 * first_denominator(241, 35)
    d_35 = Fraction(n_35 * 3 * 167, 241 * 29)
    require(d_35.denominator == 1, "The claimed divisor for A=35 is fractional.")
    require(n_35**2 % d_35.numerator == 0, "The claimed divisor for A=35 does not divide.")
    require((d_35.numerator + n_35) % 35 == 0, "The A=35 divisor fails the congruence.")
    print("p=241: A=7 and A=35 work; A=15 does not.")

    prime = 229681
    check_tier_3(prime, [(7, 1), (13, 1), (631, 1)])
    require(
        factorize(first_denominator(prime, 43)) == [(11, 1), (13, 1), (92226157, 1)],
        "The factorization for A=43 differs from the note.",
    )
    working_shifts = [shift for shift in range(3, 48, 4) if has_split(prime, shift)]
    require(working_shifts == [47], f"Unexpected working shifts: {working_shifts}")

    x = first_denominator(prime, 47)
    require(x == 6823 * 1932924, "The factorization for A=47 differs from the note.")
    n = prime * prime * x
    d = prime * x * 6823
    require(n * n % d == 0, "The claimed divisor for A=47 does not divide.")
    y, remainder_y = divmod(n + d, 47)
    z, remainder_z = divmod(n + n * n // d, 47)
    require(remainder_y == remainder_z == 0, "The claimed denominators are fractional.")
    require(
        (x, y, z) == (13188340452, 15242487675926445984, 513104178791508433248),
        "The reconstructed denominators differ from the note.",
    )
    require(0 < x < y < z, "The denominators should be positive and distinct.")
    require(
        Fraction(4, prime * prime) == sum(Fraction(1, term) for term in (x, y, z)),
        "The three fractions do not sum exactly to 4/p^2.",
    )
    print(f"p={prime}: all 11 shifts through A=47 checked, minimum A=47.")
    print(f"Exact decomposition checked: ({x}, {y}, {z}).")


if __name__ == "__main__":
    main()
