"""Exclude an interval of orders for pancyclic graphs with six chords."""

from argparse import ArgumentParser
from functools import lru_cache
from math import comb


SLOTS = 12
ALL_ARCS = (1 << SLOTS) - 1
REQUIRED_LENGTHS = range(3, 11)
REQUIRED_DEFICIENCIES = range(1, 8)


def matchings(vertices):
    if not vertices:
        yield ()
        return
    first, *rest = vertices
    for index, partner in enumerate(rest):
        for tail in matchings(rest[:index] + rest[index + 1:]):
            yield ((first, partner),) + tail


def canonical(chords):
    return min(
        tuple(sorted(tuple(sorted((
            (sign * a + shift) % SLOTS, (sign * b + shift) % SLOTS,
        ))) for a, b in chords))
        for sign in (1, -1)
        for shift in range(SLOTS)
    )


def arc_between(a, b):
    return (1 << b) - (1 << a)


def slot_cycles(chords):
    """Yield the arc mask and chord count of each slot cycle."""
    masks = [0]
    for a, b in chords:
        path = arc_between(a, b)
        masks.extend(mask ^ path for mask in masks[:])

    yield ALL_ARCS, 0
    for choice, mask in enumerate(masks[1:], start=1):
        selected = [edge for i, edge in enumerate(chords) if choice & (1 << i)]
        mate = {u: v for a, b in selected for u, v in ((a, b), (b, a))}
        endpoints = sorted(mate)
        start = endpoints[0]

        for arcs in (mask, mask ^ ALL_ARCS):
            circle_mate = {}
            for i, a in enumerate(endpoints):
                if arcs & (1 << a):
                    b = endpoints[(i + 1) % len(endpoints)]
                    circle_mate[a], circle_mate[b] = b, a
            vertex = mate[circle_mate[start]]
            traversed_chords = 1
            while vertex != start:
                vertex = mate[circle_mate[vertex]]
                traversed_chords += 1
            if traversed_chords == len(selected):
                yield arcs, traversed_chords


@lru_cache(maxsize=None)
def indices(mask):
    return tuple(i for i in range(SLOTS) if mask & (1 << i))


def allocations(total, number):
    if number == 1:
        yield (total,)
        return
    for first in range(total + 1):
        for tail in allocations(total - first, number - 1):
            yield (first,) + tail


def forbidden_zero_arcs(arcs):
    active = arcs | (((arcs << 1) & ALL_ARCS) | (arcs >> (SLOTS - 1)))
    next_active = (active >> 1) | ((active & 1) << (SLOTS - 1))
    return active & next_active & ~arcs


def survives(chords, forms, minimum, maximum):
    chord_sides = [
        side for a, b in chords
        for side in (arc_between(a, b), arc_between(a, b) ^ ALL_ARCS)
    ]
    cycles = [
        (arcs, count, forbidden_zero_arcs(arcs))
        for arcs, count in forms
    ]
    requirements = (
        [(length, False) for length in REQUIRED_LENGTHS]
        + [(deficiency, True) for deficiency in REQUIRED_DEFICIENCIES]
    )

    @lru_cache(maxsize=None)
    def visit(gaps):
        unknown = sum(1 << i for i, gap in enumerate(gaps) if gap == -1)
        zeros = sum(1 << i for i, gap in enumerate(gaps) if gap == 0)
        known = ALL_ARCS ^ unknown
        fixed = sum(gap for gap in gaps if gap >= 0)
        if fixed > maximum or (not unknown and fixed < minimum):
            return False

        sums = {0: 0}

        def fixed_sum(mask):
            if mask not in sums:
                sums[mask] = sum(gaps[i] for i in indices(mask))
            return sums[mask]

        for side in chord_sides:
            if not (side & unknown) and fixed_sum(side) < 2:
                return False

        # Identical affine formulas can represent at most one distinct length.
        normalized = set()
        for arcs, count, forbidden in cycles:
            if zeros & forbidden:
                continue
            base = count + fixed_sum(arcs & known)
            variable = arcs & unknown
            if base > maximum or (not variable and base < 3):
                continue
            if variable == unknown and base > fixed:
                continue
            normalized.add((variable, base))
        if len(normalized) < minimum - 2:
            return False

        best = None
        best_cost = float("inf")
        for target, is_deficiency in requirements:
            options = set()
            for variable, base in normalized:
                if is_deficiency:
                    variable ^= unknown
                    remaining = target + base - fixed
                else:
                    remaining = target - base
                if not 0 <= remaining <= maximum - fixed:
                    continue
                if not variable and remaining == 0:
                    break
                if variable and (variable != unknown or remaining >= minimum - fixed):
                    options.add((variable, remaining))
            else:
                if not options:
                    return False
                cost = sum(
                    comb(total + mask.bit_count() - 1, mask.bit_count() - 1)
                    for mask, total in options
                )
                if cost < best_cost:
                    best, best_cost = options, cost

        if best is None:
            return True
        for mask, total in sorted(best):
            active = indices(mask)
            for assignment in allocations(total, len(active)):
                new_gaps = list(gaps)
                for i, gap in zip(active, assignment):
                    new_gaps[i] = gap
                if visit(tuple(new_gaps)):
                    return True
        return False

    result = visit((-1,) * SLOTS)
    states = visit.cache_info().currsize
    visit.cache_clear()
    return result, states


def main():
    parser = ArgumentParser(description=__doc__)
    parser.add_argument("minimum", type=int, help="lower endpoint of the tested interval")
    args = parser.parse_args()
    if not 10 <= args.minimum <= 111:
        parser.error("minimum must be in 10..111")

    diagrams = 0
    max_cycles = 0
    tested = 0
    states = 0
    for chords in matchings(list(range(SLOTS))):
        if chords != canonical(chords):
            continue
        diagrams += 1
        forms = tuple(slot_cycles(chords))
        max_cycles = max(max_cycles, len(forms))
        if len(forms) < args.minimum - 2:
            continue
        tested += 1
        feasible, visited = survives(chords, forms, args.minimum, len(forms) + 2)
        states += visited
        if feasible:
            print(f"Necessary conditions survive for {chords}.")
            return 1

    print(f"{diagrams} diagrams, maximum {max_cycles} slot cycles.")
    print(f"Checked {tested} eligible diagrams and {states} partial assignments.")
    print(f"No pancyclic graph with six chords has order at least {args.minimum}.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
