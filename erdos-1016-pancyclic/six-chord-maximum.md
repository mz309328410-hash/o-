# The maximum order with six chords

The largest order of a pancyclic graph with six chords relative to a Hamiltonian cycle is $67$. In particular, $h(n)=6$ for every $41\le n\le67$, where $n+h(n)$ is the minimum number of edges in a pancyclic graph on $n$ vertices. This combines explicit constructions and an exhaustive fixed-order search. [Erdős problem 1016](https://www.erdosproblems.com/1016) · [Five-chord exclusion](README.md) · [Six-chord constructions through order 64](six-chords.md)

## Constructions

Take the Hamiltonian cycle $0,1,\ldots,n-1,0$ and add these chords.

| Order | Chords |
| --- | --- |
| $65$ | $\{0,2\},\{0,58\},\{1,39\},\{11,40\},\{39,59\},\{57,60\}$ |
| $66,67$ | $\{0,27\},\{18,30\},\{28,33\},\{29,33\},\{31,38\},\{32,39\}$ |

The order-$65$ case was previously reported in George, Khodkar and Wallis's analysis of Sridharan's construction. The verifier checks the chords displayed here directly by enumerating simple cycles in each graph. For the common construction at orders $66$ and $67$, this enumeration also partitions the cycles into lengths $3$ through $32$ avoiding the Hamiltonian edge $\{39,40\}$ and deficiencies $0$ through $34$ using it. Increasing the length of that Hamiltonian segment by one preserves each of its cycles' deficiencies. [*Minimal Pancyclicity*, pp. 43–45](https://doi.org/10.1007/978-3-319-31951-3_4)

## Exhaustive exclusion

The earlier upper bound rules out all orders $n\ge75$. For each remaining order from $68$ to $74$, enumerate the $554$ possible chord endpoint diagrams up to rotation and reflection. Each diagram has twelve slots, and nonnegative gaps around the slot circle describe the numbers of Hamiltonian edges between them. A zero gap identifies the two neighboring slots. The slot cycle enumeration and the necessary tests for assigned zero gaps are the same as in the earlier upper bound. [Endpoint diagrams and cycle formulas](six-chord-upper-bound.md)

For a fixed $n$, the unassigned gaps have a fixed remaining sum $L$. Substituting the assigned gaps in a cycle formula gives $b+\sum_{i\in V}g_i$, where $V$ is a subset of the unassigned gap indices. Its length is constant if $V$ is empty or includes all unassigned gaps. Otherwise the possible lengths lie in $[b,b+L]$. Equal formulas can supply only one distinct length.

Any pancyclic completion must assign each required length a distinct formula. To test this necessary condition, visit the required lengths in increasing order. Use a constant formula of that length if one exists. Otherwise use the unused interval with the earliest right endpoint among those containing the length. The rule is exhaustive for interval matching. In any feasible matching, the interval chosen by the rule can replace the one assigned to the current length. If the chosen interval was assigned to a later length, the replaced interval also contains that later length, since it starts no later than the current length and ends no earlier than the chosen interval.

For branching, consider a required length $k$ with no constant formula. For each flexible formula with that length in its interval, either assign the gaps in $V$ to sum to $k-b$, or assign the complementary unassigned gaps to sum to $L-k+b$. The verifier uses the side with fewer allocations for each formula and chooses a required length for which the resulting total number of allocations is small. If distributing all remaining gaps is cheaper, it does that instead. Every pancyclic completion survives at least one branch because it realizes the chosen length by one of the listed formulas. At a complete assignment the verifier constructs the original graph, rejects invalid or duplicate chords, and checks all cycle lengths by depth-first search.

| Order | Eligible diagrams searched | Search visits |
| --- | ---: | ---: |
| $68$ | $364$ | $54{,}209{,}914$ |
| $69$ | $362$ | $39{,}630{,}945$ |
| $70$ | $347$ | $28{,}477{,}067$ |
| $71$ | $337$ | $20{,}469{,}138$ |
| $72$ | $324$ | $14{,}662{,}224$ |
| $73$ | $318$ | $10{,}945{,}392$ |
| $74$ | $310$ | $8{,}097{,}993$ |

No witness occurs at any of these orders. A diagram with fewer than $n-2$ length formulas is ineligible because lengths $3$ through $n$ are all required.

Run the C++17 verifier from the repository root. The optional second and third numbers after an order restrict the search to a half-open interval of diagram indices.

~~~sh
g++ -O3 -std=c++17 erdos-1016-pancyclic/verify_exact_six_chords.cpp -o verify_exact_six_chords
./verify_exact_six_chords --check
for n in 68 69 70 71 72 73 74; do ./verify_exact_six_chords "$n"; done
~~~

This calculation and proof note were developed with OpenAI Codex.
