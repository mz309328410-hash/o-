# Five applicants with at most three firm rankings

**Result (symbolic exhaustive verification, not a general resolution of Knuth's conjecture).** For five applicants with independent uniformly random complete preferences over $M\ge5$ firms, if the firms use at most three distinct strict rankings of the applicants, applicant-proposing deferred acceptance has expected proposal count at least

$$
B_5(M)=5+\frac1M+\frac2{M-1}+\frac3{M-2}+\frac4{M-3}.
$$

Equality holds exactly when no pair of firm rankings reverses the two extremes of any three-element subset of applicants (in either direction). This extends the repository’s [two-ranking calculation](five-applicants-two-rankings.md) to three distinct rankings. The computation itself is restricted. A literature check subsequently found [Han Wu’s December 2026 balanced-market proof](https://github.com/mimaowang/knuth-minimum-proposals); the [rectangular padding note](rectangular-markets.md) derives the general rectangular inequality and equality characterization from that external theorem. The present calculation is retained as an independent check, not a claim of novelty.

## 1. Reduction to five discovered firms

Fix a deterministic proposal schedule. After the currently free applicant has already tried $t$ firms and $k$ distinct firms have received a proposal, their next choice is uniform over the $M-t$ remaining firms. Each seen but untried firm has probability $1/(M-t)$, and the event of choosing an unseen firm has probability $(M-k)/(M-t)$. Conditional on the latter event the unseen firm is uniform among those not yet seen.

Consequently we may sample the order of first discoveries as a uniform permutation of the $M$ firm labels in advance and then realize proposals to seen firms and next-unseen firms with the probabilities just described. An occupied firm stays occupied, and the algorithm terminates precisely when the fifth distinct firm is discovered. The set $S$ of discovered firms is thus a uniform five-element subset. Given $S$, its $5!$ labeled discovery orders are equally likely before the proposal-path simulation.

Fix one such order. Only the first four firms' rankings affect the choices before termination. For a terminal path, let $e_t$ be the number of proposals made by an applicant who had previously tried exactly $t$ firms. Every $e_t$ is at most five and $5\le\sum_t e_t\le21$. The path has probability

$$
\frac{\prod_{k=0}^4(M-k)}{\prod_{t=0}^4(M-t)^{e_t}}.
$$

Multiplying by the positive polynomial $D_5(M)=\prod_{t=0}^4(M-t)^4$ gives precisely $\prod_{t=0}^4(M-t)^{5-e_t}$. Thus the scaled expectation is the sum over paths of this product multiplied by their terminal proposal count. In the variable $x=M-5$, each term has nonnegative integer coefficients and degree at most 20.

The common-priority expectation follows by sequentially assigning each applicant their preferred remaining firm. The expected full-list location of the first of $s$ available firms among $M$ is $(M+1)/(s+1)$. Summing this for $s=M,M-1,\ldots,M-4$ gives the stated $B_5(M)$.

## 2. Exhausting the remaining finite profiles

The total proposal count and matched firm set are independent of the valid proposal schedule: the proposing side's optimal stable matching is unique and an applicant proposes in order through their final matched firm's rank. Hence, conditional on an unordered set $S$, relabeling the applicants preserves the law of that count. Normalize one ranking occurring in $S$ to the identity. We do **not** renormalize the rankings separately within each ordered discovery sequence, since that might change the fixed proposal schedule conditional on the sequence.

There are $119$ other rankings. With exactly three types in $S$, choose an unordered pair of distinct nonidentity types, then choose the positive multiplicities $(c_0,c_1,c_2)$ summing to five. There are $\binom{119}{2}=7,021$ choices of the pair and $\binom{4}{2}=6$ choices of multiplicities, for $42,126$ normalized cases. Some represent equivalent profiles; including duplicates does not weaken coverage. The cases with one or two types are handled by the baseline and by the existing two-type calculation.

For each case the verifier:

1. Enumerates every distinct multiset discovery order, retaining its first four rankings.
2. Computes the scaled path expectation by recursion over seen untried firms and the next unseen firm, caching each ordered prefix.
3. Subtracts the scaled common-ranking expectation $D_5(M)B_5(M)$ for every order and adds the resulting polynomials.
4. Checks every coefficient for nonnegativity, independently detects reversals on all three-element subsets of applicants, and checks that a difference is identically zero exactly in the absence of reversals. It also checks that each nonzero polynomial has a strictly positive constant term.

Each distinct type order has the same number $\prod_i c_i!$ of labeled orders with those types, so summing and then dividing by the number of distinct orders gives the required conditional mean. Dividing by $D_5(M)$ preserves the sign. As $x\ge0$, the nonnegative coefficients prove the lower bound for all $M\ge5$ at once; the positive constant term proves strict inequality when a reversal exists. Averaging over $S$ proves the theorem. If any pair of actual firms has a reversal, some five-element $S$ includes that pair with positive probability. Conversely every $S$ is reversal-free when the full profile is.

The verifier uses signed 64-bit exact coefficients, with a simple bound. The total number of proposals is at most $5\cdot4+1=21$; at $x=1$ (i.e. $M=6$), each scaled expectation is at most $21\cdot720^4$. Its coefficients are nonnegative, so each coefficient is also bounded by that quantity. The same bound holds for the baseline. A sum of at most $5!$ signed differences has coefficient magnitude at most $120\cdot21\cdot720^4<2^{63}$. The intermediate nonnegative path-weight sums obey the same bound. Thus the check uses exact arithmetic without overflow.

### Reproduction

From the repository root, compile and run the standalone C++17 verifier:

```sh
c++ -O3 -std=c++17 -Wall -Wextra -pedantic \
  knuth-minimum-proposals/verify_five_applicants_three_rankings.cpp -o /tmp/verify-five-three
/tmp/verify-five-three
```

For an independent cross-check of the path evaluator, the executable accepts four lexicographic ranking indices (0–119) and prints the raw scaled expectation coefficients, which can be compared with `proposal_polynomials.scaled_expectation` as in the Python verifier. The run checks the known two-type result first: 476 normalized cases, 28 equality cases. The completed exact run checked **42,126** three-type cases, of which **54** were equality cases. There were **zero** negative-coefficient cases, equality failures, or constant-term failures. It cached 352,836 distinct prefixes (including the preliminary two-type check); the smallest positive constant coefficient in the unnormalized sums was 5,184,000.

The following independent implementation cross-check also passed for 56 deterministic test prefixes:

```sh
python3 knuth-minimum-proposals/crosscheck_five_applicants_three_rankings.py /tmp/verify-five-three
```

## 3. General equality families (without a coefficient check)

The no-reversal criterion used above has a structural description valid for any number of applicants. All firm rankings agree on the order of a partition into singleton and two-element blocks; within each two-element block either ordering is allowed at each firm.

To see this, fix one firm's order $1,2,\dots,n$. If another ranking reverses $i<j$ with $j\ge i+2$, then the triple $i,k,j$ for $i<k<j$ gives a reversal of extremes. Therefore every inversion relative to the reference order is an adjacent pair. Two consecutive such inversions in one ranking would imply a non-adjacent inversion by transitivity. It follows that each ranking is the reference order with a matching of disjoint adjacent swaps. Moreover the union of swaps across *all* rankings is also a matching: if one ranking swaps $i,i+1$ and another swaps $i+1,i+2$, the first orders the triple as $i+1,i,i+2$ and the second as $i,i+2,i+1$, giving a forbidden reversal. The union of swaps specifies exactly the required two-element blocks. Conversely, if all rankings respect an ordered partition into singleton and two-element blocks, the extremes of any triple must lie in different blocks and cannot be reversed.

In fact every such family has the **entire distribution** of the common-ranking proposal count, for any number of applicants and at least as many firms. Process one block at a time. Conditional on earlier blocks and their matched firms, the preferences in the current block remain independent uniform lists. On restriction to the available firms, a two-applicant block has two proposals when their first available firms differ, and exactly three when they coincide; in the latter case the matched restricted ranks are $1,2$ in some order, regardless of the firm's decision. For a singleton the restricted rank is always 1. The locations of the available firms in each applicant's full list are independent uniform subsets and are independent of the relative order of the available firms. Consequently the conditional distribution of the sum of the actual full-list ranks for the block depends only on the number of available firms and the block size, not the rankings of firms or the particular outcome of earlier blocks. This conditional distribution is the same as for a common priority ranking. Induction over blocks proves equality in distribution.

For five applicants, the compatible rankings relative to the identity are the eight matchings of the four adjacent edges (including the empty matching). Nine unordered pairs of distinct nonempty matchings have a union that is still a matching. Thus the structural criterion predicts $9\cdot6=54$ equality instances with three types, providing an independent check on the enumeration.

## 4. Consequence for balanced markets

Apply the [ordered-block reduction](README.md#ordered-blocks-in-a-balanced-market). Knuth's lower bound $(n+1)H_n-n$ holds for any balanced market in which every firm agrees on the order of the blocks and each block contains at most four applicants, or contains five and uses at most three distinct internal firm rankings. The restricted expected counts established here convert back to full-list ranks by the independent uniform-subset argument in that reduction. Equality requires and is implied by the absence of reversals within every block. If a block contains a reversing pair, there is positive probability both firms remain available for the block.

Sources: [Knuth, §6](https://arxiv.org/pdf/math/9503235#page=8), [Formal Conjectures issue #7834](https://github.com/google-deepmind/formal-conjectures/issues/7834). This note and verifier were developed with AI assistance. No Lean formalization or claim of priority/novelty is made.
