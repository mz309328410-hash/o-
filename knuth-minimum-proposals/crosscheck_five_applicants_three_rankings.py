"""Cross-check the independent C++ path evaluator against the existing Python implementation."""
from itertools import permutations
from pathlib import Path
import random
import subprocess
import sys

from proposal_polynomials import common_expectation, scaled_expectation


def main(executable):
    rankings = tuple(permutations(range(5)))
    rng = random.Random(20261228)
    # Include common, adjacent-swap, reverse, alternating and random priorities,
    # including unrestricted prefixes as a test of evaluator correctness.
    prefixes = [
        (0, 0, 0, 0), (119, 119, 119, 119),
        (0, 1, 6, 7), (0, 119, 0, 119),
        (0, 119, 24, 119), (119, 0, 6, 7),
    ] + [tuple(rng.randrange(120) for _ in range(4)) for _ in range(50)]
    for prefix in prefixes:
        cpp = list(map(int, subprocess.check_output([str(executable), *map(str, prefix)], text=True).split()))
        python = scaled_expectation(tuple(rankings[i] for i in prefix))
        assert cpp == python, prefix
        if len(set(prefix)) == 1:
            assert cpp == common_expectation(5), prefix
    print(f"{len(prefixes)} C++/Python coefficient vectors agree.")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("Usage: python3 crosscheck_five_applicants_three_rankings.py /path/to/verify-five-three")
    main(Path(sys.argv[1]).resolve())
