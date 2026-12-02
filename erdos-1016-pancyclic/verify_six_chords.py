"""Verify the six-chord construction by listing undirected simple cycles."""


def cycle_groups(order, marked_edge):
    chords = [
        (1, 10), (6, order - 21), (7, 9),
        (7, order - 10), (8, 12), (8, 14),
    ]
    graph = [set() for _ in range(order)]
    for u, v in [(i, (i + 1) % order) for i in range(order)] + chords:
        assert 0 <= u < order and 0 <= v < order
        assert u != v and v not in graph[u]
        graph[u].add(v)
        graph[v].add(u)

    avoiding_lengths = set()
    using_deficiencies = set()
    cycle_count = 0

    def walk(start, path, visited, used_edge):
        nonlocal cycle_count
        for next_vertex in graph[path[-1]]:
            traverses_edge = {path[-1], next_vertex} == marked_edge
            if next_vertex == start and len(path) >= 3 and path[1] < path[-1]:
                cycle_count += 1
                if used_edge or traverses_edge:
                    using_deficiencies.add(order - len(path))
                else:
                    avoiding_lengths.add(len(path))
            if next_vertex > start and next_vertex not in visited:
                walk(
                    start,
                    path + (next_vertex,),
                    visited | {next_vertex},
                    used_edge or traverses_edge,
                )

    for start in range(order):
        walk(start, (start,), {start}, False)
    return avoiding_lengths, using_deficiencies, cycle_count


def main():
    for order in (36, 63, 64, 65):
        avoiding, using, count = cycle_groups(order, {14, 15})
        assert avoiding == set(range(3, 33))
        assert using == set(range(32))
        lengths = avoiding | {order - deficiency for deficiency in using}
        missing = set(range(3, order + 1)) - lengths
        assert missing == ({33} if order == 65 else set())
        print(f"Order {order}: {count} simple cycles, missing lengths {sorted(missing)}")


if __name__ == "__main__":
    main()
