# An upper bound on the order with six chords

The full fixed-order search lowers this upper bound to $67$ and finds a matching construction. [Six-chord maximum](six-chord-maximum.md)

A pancyclic graph with six chords relative to a Hamiltonian cycle has at most $74$ vertices. The proof enumerates chord endpoint orders and uses necessary constraints on the lengths of the cycles. Rautenbach and Stella found that a Hamiltonian graph with six chords can have at most $109$ simple cycles, which gives the starting upper bound of $111$ vertices for a pancyclic graph. [Erdős problem 1016](https://www.erdosproblems.com/1016) · [Rautenbach and Stella, *On the maximum number of cycles in a Hamiltonian graph*](https://doi.org/10.1016/j.disc.2005.09.007) · [Six-chord construction at order 64](six-chords.md)

## Cycles in the endpoint order

Put the twelve chord endpoints in cyclic order, splitting repeated vertices into consecutive slots. Let $g_i$ be the number of Hamiltonian edges between slots $i$ and $i+1$ modulo twelve. Then $g_i\ge0$ and $\sum_i g_i=n$. Two neighboring slots at the same vertex have a zero gap. Enumerate the matchings of the slots into six chords, retaining one representative for each rotation and reflection class.

Each simple cycle in the original graph lifts to a cycle in the slot multigraph. At a vertex with several slots, join the slots of its two incident cycle edges along the path of zero gaps between them. A slot cycle is a connected nonempty edge set in which each used vertex has degree two. To list them, select a subset of the chords and take the symmetric difference of their fundamental cycles. The fundamental cycle of a chord consists of the chord and the increasing circle path joining its endpoints. Toggling all circle arcs gives the only other even edge set with that same chord subset. For a nonempty chord subset, the selected circle arcs pair consecutive selected endpoints in cyclic order. Following these circle paths alternately with chosen chords tests whether the even edge set is connected. The empty subset contributes the slot circle.

Writing $I$ for the arcs and $c$ for the chord count of a slot cycle gives the length formula $c+\sum_{i\in I}g_i$. The computation independently reproduces the maximum of $109$ slot cycles, then constrains their length formulas.

## Pruning and completeness

In a partial gap assignment, let $U$ index the unassigned gaps and let $F$ be the sum of all assigned gaps. Each potential cycle length simplifies to

$$
b+\sum_{i\in V} g_i,\qquad V\subseteq U.
$$

Discard the formula if both ends of an assigned zero gap occur in the slot cycle and the cycle omits that arc. Such a cycle cannot be the lift of an original simple cycle, since the lift uses a single path of zero arcs at each original vertex. We also discard lengths that cannot be between $3$ and $n$. Identical simplified formulas can supply only one distinct length. If fewer than $L-2$ formulas remain, no completion can be pancyclic of order $n\ge L$. The search also discards assignments that make either Hamiltonian route joining a chord's endpoints shorter than two edges, once that route's length is fixed.

Every candidate with $n\ge L\ge10$ must have each length from $3$ to $10$ and each deficiency $n-\ell$ from $1$ to $7$. For a required length $\ell$, every proposed formula enforces $\sum_{i\in V}g_i=\ell-b$. For a required deficiency $d$, it enforces $\sum_{i\in U\setminus V}g_i=d+b-F$. If a requirement is already accounted for by a constant formula, it needs no branching. Otherwise the program chooses the requirement with the fewest enumerated assignments, tries every possible formula for it, and assigns its specified sum in all ways with nonnegative gaps. A completion that is pancyclic supplies one such formula at every branch, so at least one branch preserves it. The search may return a surviving set of necessary conditions before checking all cycle lengths. For the stated lower endpoint, every branch was excluded.

There are $554$ endpoint orders up to rotation and reflection. The $301$ diagrams with at least $73$ slot cycles require the gap search. Run the verifier from the repository root.

~~~sh
python3 erdos-1016-pancyclic/verify_six_order_bound.py 75
~~~

This calculation and proof note were developed with OpenAI Codex.
