from collections import Counter, deque
from fractions import Fraction
from itertools import permutations


OFFSETS = (-2, -1, 1, 2)
PARTNERS = (0,) + OFFSETS
RANKINGS = tuple(permutations(OFFSETS))
PATTERNS = [(ranking, partner) for ranking in RANKINGS for partner in PARTNERS]
SYMBOLS = len(PATTERNS)
PAIRS = SYMBOLS**2
LOWER = Fraction(9731246901131, 10**13)
UPPER = Fraction(9731246901137, 10**13)

# Descending coefficients of the isolated factor for 24q.
FACTOR = [
    1, 0, -272, -2880, -83648, -169344, 2223680, 38254080, 666766336,
    -1271341056, -17774571520, -94051270656, -14024572928, 138174529536,
    141705609216, 590088241152, -566465921024, -1216012615680,
    1700807049216, -927712935936,
]
OTHER_FACTORS = [
    ([1, 6, -8], 1),
    ([1, -6, -8], 2),
    ([1, 0, -59, 0, 48], 2),
    ([1, 0, 52, 0, 64], 2),
    ([1, -6, 0, -504, -17872, -43392, -435072, -376320, 1337344,
      1597440, 3014656, 1572864], 2),
]


def require(condition, message):
    if not condition:
        raise ValueError(message)


def bits(mask):
    while mask:
        least = mask & -mask
        yield least.bit_length() - 1
        mask ^= least


def allowed_neighbors(distance):
    ranked = [
        ({0: 4, **{offset: i for i, offset in enumerate(ranking)}}, partner)
        for ranking, partner in PATTERNS
    ]
    allowed = []
    for rank_a, partner_a in ranked:
        mask = 0
        for b, (rank_b, partner_b) in enumerate(ranked):
            proposed_a = partner_a == distance
            proposed_b = partner_b == -distance
            if proposed_a != proposed_b:
                continue
            if not proposed_a and (
                rank_a[distance] < rank_a[partner_a]
                and rank_b[-distance] < rank_b[partner_b]
            ):
                continue
            mask |= 1 << b
        allowed.append(mask)
    return allowed


def core():
    near, far = (allowed_neighbors(d) for d in (1, 2))
    successor = [[] for _ in range(PAIRS)]
    predecessor = [[] for _ in range(PAIRS)]
    for a, allowed in enumerate(near):
        for b in bits(allowed):
            source = a * SYMBOLS + b
            for c in bits(near[b] & far[a]):
                target = b * SYMBOLS + c
                successor[source].append(target)
                predecessor[target].append(source)

    incoming = list(map(len, predecessor))
    outgoing = list(map(len, successor))
    alive = [True] * PAIRS
    dead = deque(i for i in range(PAIRS) if incoming[i] * outgoing[i] == 0)
    while dead:
        state = dead.popleft()
        if not alive[state]:
            continue
        alive[state] = False
        for target in successor[state]:
            incoming[target] -= 1
            if incoming[target] == 0 and alive[target]:
                dead.append(target)
        for source in predecessor[state]:
            outgoing[source] -= 1
            if outgoing[source] == 0 and alive[source]:
                dead.append(source)
    extensions = [
        sum(1 << (target % SYMBOLS) for target in successor[state] if alive[target])
        if alive[state]
        else 0
        for state in range(PAIRS)
    ]
    return alive, extensions


def deterministic_automaton(alive, extensions):
    states = []
    state_index = {}
    initial = []
    transitions = []

    def intern(state):
        if state not in state_index:
            state_index[state] = len(states)
            states.append(state)
        return state_index[state]

    for r1 in range(len(RANKINGS)):
        for r2 in range(len(RANKINGS)):
            mask = 0
            for p1 in range(5):
                for p2 in range(5):
                    if alive[(5 * r1 + p1) * SYMBOLS + 5 * r2 + p2]:
                        mask |= 1 << (5 * p1 + p2)
            if mask:
                initial.append(intern((r1, r2, mask)))

    for r1, r2, mask in states:
        options = []
        for pair in bits(mask):
            p1, p2 = divmod(pair, 5)
            extended = extensions[(5 * r1 + p1) * SYMBOLS + 5 * r2 + p2]
            options.append((5 * p2, extended))
        row = []
        for r3 in range(len(RANKINGS)):
            reachable = 0
            for position, extended in options:
                reachable |= ((extended >> (5 * r3)) & 31) << position
            row.append(intern((r2, r3, reachable)) if reachable else -1)
        transitions.append(row)
    return initial, transitions


def minimize(initial, transitions):
    classes = [0] * len(transitions)
    while True:
        refinement = {}
        next_classes = []
        rows = []
        for targets in transitions:
            key = tuple(classes[target] if target >= 0 else -1 for target in targets)
            if key not in refinement:
                refinement[key] = len(rows)
                rows.append(key)
            next_classes.append(refinement[key])
        if next_classes == classes:
            return [classes[i] for i in initial], rows
        classes = next_classes


def multiply_polynomials(left, right):
    result = [0] * (len(left) + len(right) - 1)
    for i, a in enumerate(left):
        for j, b in enumerate(right):
            result[i + j] += a * b
    return result


def evaluate(coefficients, x):
    value = 0
    for coefficient in coefficients:
        value = value * x + coefficient
    return value


def range_bounds(coefficients, lo, hi):
    lower = upper = 0
    degree = len(coefficients) - 1
    for i, coefficient in enumerate(coefficients):
        ends = (coefficient * lo**(degree - i), coefficient * hi**(degree - i))
        lower += min(ends)
        upper += max(ends)
    return lower, upper


def verify_isolation():
    lo, hi = 24 * LOWER, 24 * UPPER
    for coefficients, _ in OTHER_FACTORS:
        lower, upper = range_bounds(coefficients, lo, hi)
        require(lower > 0 or upper < 0, "Another factor may vanish in the interval.")
    degree = len(FACTOR) - 1
    derivative = [(degree - i) * a for i, a in enumerate(FACTOR[:-1])]
    require(range_bounds(derivative, lo, hi)[0] > 0, "The derivative is not bounded away from zero.")
    require(evaluate(FACTOR, lo) < 0 < evaluate(FACTOR, hi), "Missing endpoint sign change.")


def verify_recurrence(initial, transitions):
    matrix = [Counter(j for j in row if j >= 0) for row in transitions]
    polynomial = FACTOR
    for coefficients, power in OTHER_FACTORS:
        for _ in range(power):
            polynomial = multiply_polynomials(polynomial, coefficients)
    degree = len(polynomial) - 1
    require(degree == 63 and polynomial[0] == 1, "Unexpected recurrence polynomial.")

    counts = []
    v = [1] * len(matrix)
    for k in range(degree + len(matrix)):
        counts.append(sum(v[j] for j in initial))
        w = [sum(count * v[j] for j, count in row.items()) for row in matrix]
        if k == 100:
            require(all(x > 0 for x in v), "The power-iteration vector is not positive.")
            require(
                all(LOWER < Fraction(y, 24 * x) < UPPER for x, y in zip(v, w)),
                "The exponential base is outside the stated bounds.",
            )
        v = w

    require(counts[:4] == [576, 13808, 331008, 7911872], "Unexpected initial counts.")
    for k in range(len(matrix)):
        residual = sum(a * counts[k + degree - i] for i, a in enumerate(polynomial))
        require(residual == 0, f"Nonzero recurrence residual at k={k}.")


def main():
    alive, extensions = core()
    require(sum(alive) == 5328, "Unexpected number of surviving label pairs.")
    initial, transitions = deterministic_automaton(alive, extensions)
    require(len(transitions) == 24963, "Unexpected number of reachable subsets.")
    initial, transitions = minimize(initial, transitions)
    require(len(transitions) == 269, "Unexpected number of states after minimization.")
    verify_recurrence(initial, transitions)
    verify_isolation()
    print("Exact counts, a degree-63 recurrence, and degree-19 root isolation verified.")
    print("0.9731246901131 < q < 0.9731246901137")


if __name__ == "__main__":
    main()
