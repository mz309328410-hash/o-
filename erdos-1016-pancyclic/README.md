# The maximum order with five chords

The six-chord follow-up extends the exact interval through order $64$. [Six chords at orders 63 and 64](six-chords.md)

A pancyclic graph on $n$ vertices has a simple cycle of each length from $3$ to $n$. Write $n+h(n)$ for its minimum edge count. The largest order of a pancyclic graph with five chords relative to a Hamiltonian cycle is $40$. In addition, $h(n)=6$ throughout $41\le n\le62$. These finite results use explicit constructions and an exhaustive computation. Griffin's table extends through $n=37$. A subsequent working report obtains $h(n)=5$ through $n=40$ from its five-chord family and leaves $5\le h(41)\le6$. The finite question is part of the study of Erdős problem 1016. [Erdős problem 1016](https://www.erdosproblems.com/1016) · [Griffin, *Minimal Pancyclicity*](https://arxiv.org/abs/1312.0274) · [Working report through order 40](https://erdosproblemaday.com/report/1016)

## Upper bound

Use the cycle $0,1,\ldots,n-1,0$ and add the five chords in the working report's family.

$$
\{1,10\},\quad \{6,n-9\},\quad \{7,9\},\quad
\{8,14\},\quad \{9,12\}.
$$

Add the sixth chord from the table. The verifier builds each graph and uses depth-first search to check that each length from $3$ to $n$ occurs.

| Order $n$ | Sixth chord |
| --- | --- |
| $41\le n\le44$ | $\{0,n-39\}$ |
| $45\le n\le46$ | $\{0,n-29\}$ |
| $47\le n\le58$ | $\{0,\lfloor(n-11)/2\rfloor\}$ |
| $59\le n\le60$ | $\{1,n-24\}$ |
| $61\le n\le62$ | $\{29,n-8\}$ |

## Exhaustive lower bound

Any pancyclic graph is Hamiltonian, so a candidate with $n+5$ edges is a Hamiltonian cycle plus five chords. With at most four chords its binary cycle space has dimension at most five. It would then have at most $31$ nonzero even subgraphs, fewer than the $n-2$ distinct simple cycles required at the orders in the table. It remains to exclude exactly five chords.

Expand the ten chord endpoints into ten distinct slots around a circle, retaining their cyclic order. At a vertex incident to more than one chord, put its slots consecutively in any order. Let $g_i$ be the number of Hamilton-cycle edges from slot $i$ to its successor. The $g_i$ are nonnegative integers with sum $n$. A zero gap means the slots refer to the same original vertex. Conversely, a pairing of the ten slots and ten such gaps determine a graph by reading the cumulative positions modulo $n$. We discard loops, coincident chords and chords that duplicate Hamilton-cycle edges.

Up to rotation and reflection there are $79$ pairings. The code enumerates all $9\cdot7\cdot5\cdot3=945$ pairings before symmetry reduction. For each pairing, view the slot circle as a ten-edge cycle with the five paired chords, temporarily allowing a chord parallel to a circle edge. For each subset of chords there are exactly two even edge sets with that subset of chords. Start with the symmetric difference of the chosen fundamental cycles formed by a chord and its increasing circle path, then optionally toggle the entire circle. The two choices are exhaustive because any two such edge sets differ by an even subset of the circle.

Keep the connected nonempty edge sets that are 2-regular. A retained cycle gives a length formula $c+\sum_{i\in I}g_i$, where $c$ is the number of chosen chords and $I$ lists its circle arcs. Every simple cycle in a valid original graph comes from one of these formulas. Indeed, it uses each collapsed slot group at most once. At such a group, lift its two incident edges by joining their slots along the unique path of zero-length arcs. The lifted cycle is connected and 2-regular. Coverage by the formulas is a necessary condition, since contracting a slot cycle can identify multiple vertices of that cycle. The check at a completed gap assignment uses the actual graph.

## Search and reproduction

The search visits partial assignments of the ten gaps. Each length formula has a known contribution, and its unassigned contribution is a sum of a subset of the remaining gaps. A candidate assignment can continue only if each required length is attainable by some formula. For a required length that is still unaccounted for, the program can branch over all formulas that realize the length and distribute the required sum among the gaps of that formula. Using the complementary gaps with the complementary sum is equivalent because the total outstanding sum is known. The implementation chooses a length with a smaller such branch count when available, and otherwise enumerates all compositions of the remaining sum. Equivalent partial assignments are visited once. These rules only discard subtrees in which some required length cannot occur, or enumerate equivalent descriptions of every continuation.

At each order from $41$ to $46$, none of the $79$ diagrams admits a five-chord witness. A diagram with fewer than $n-2$ distinct length formulas can be skipped immediately. Among the $79$ diagrams the largest number of distinct length formulas is $56$, so a pancyclic graph with five chords has at most $58$ vertices.

For the remaining interval $47\le n\le58$, the range search treats the total gap length as a variable. Every graph in this interval needs all lengths $3$ through $47$ and all deficiencies $d$ from $0$ through $44$, where a deficiency of $d$ means a cycle of length $n-d$. A length formula $c+\sum_{i\in I}g_i$ yields deficiency $\sum_{i\notin I}g_i-c$ because the gap sum is $n$. Thus both kinds of requirement reduce to sums of gaps with prescribed totals, independently of $n$. The range search branches over one such requirement at a time and maintains the allowed interval for the sum of all gaps. At a complete assignment it verifies the actual graph at its determined order. Each valid pancyclic graph within the interval satisfies every branch requirement, so a witness would survive. The search found none.

This excludes five chords above order $40$. The five-chord witness at order $40$ is in the working report and is rechecked by the verifier. The six-chord constructions give equality at each of the next $22$ orders.

Compile the standard C++17 verifier from the repository root. The quick check recomputes the diagram count and audits the explicit witnesses. The full searches print the outcome for each tested diagram and end by reporting no witness. Each takes several minutes. The optional pair of diagram indices gives a half-open range of the order used by the verifier. The range search was run in the two blocks shown below.

~~~sh
g++ -O3 -std=c++17 erdos-1016-pancyclic/verify_five_chords.cpp -o verify_five_chords
./verify_five_chords --check
for n in 41 42 43 44 45 46; do ./verify_five_chords "$n"; done
./verify_five_chords --range 47 58 0 69
./verify_five_chords --range 47 58 69 79
~~~

This calculation and proof note were developed with OpenAI Codex.
