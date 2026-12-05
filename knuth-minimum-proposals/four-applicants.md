# Four applicants and arbitrarily many firms

The same representation also handles five applicants when their firms use at most two rankings. [Five applicants with two rankings](five-applicants-two-rankings.md)

For four applicants facing $M\ge4$ firms, applicant-proposing deferred acceptance has at least as many proposals in expectation as it does when all firms share a ranking. Equality holds exactly when no ordered pair of firms and no three-element subset of the applicants have the following property. On that subset, the second firm ranks the first firm's last applicant above its first applicant. Consequently, Knuth's lower bound holds in balanced markets where firms share the order of applicant blocks of size at most four. [Knuth, §6](https://arxiv.org/pdf/math/9503235#page=8) · [GitHub issue #7834](https://github.com/google-deepmind/formal-conjectures/issues/7834) · [Three-applicant formula and block reduction](README.md)

Knuth reports exhaustive verification for the balanced market through size four. Here a finite symbolic calculation establishes the four-applicant comparison for all $M$, including rectangular markets.

## Representing the first four firms

Choose a deterministic proposal schedule, such as the least-numbered free applicant. Suppose $k$ firms have received a proposal so far and the selected applicant has tried $t$ firms. Conditional on the history of proposals, this applicant's next firm is uniform among the $M-t$ untried firms. Each already seen but untried firm is chosen with probability $1/(M-t)$. An unseen firm is chosen with probability $(M-k)/(M-t)$ and is uniform among the unseen firms.

We can therefore sample a uniform firm permutation in advance and use its next entry whenever the process reaches an unseen firm. Independent draws choose between reaching an unseen firm and proposing to each available seen firm. A firm that has received a proposal always holds an applicant. The process stops at exactly the fourth distinct firm. Thus the unordered set $S$ of the four firms ever visited is a uniform four-element subset. Conditional on $S$, the simulator averages over its $4!$ discovery orders, following the same probabilities with the original parameter $M$.

For one fixed discovery order, enumerate paths through the simulator until the fourth firm is reached. Each path makes exactly one move to an unseen firm for each $k=0,1,2,3$. Let $e_t$ be the number of proposals on that path at which the proposing applicant has previously tried $t$ firms. Each applicant can contribute at most once to any $e_t$, so $0\le e_t\le4$. The path probability is

$$
\frac{\prod_{i=0}^3 (M-i)}{\prod_{t=0}^3(M-t)^{e_t}}.
$$

For $D(M)=\prod_{t=0}^3(M-t)^3$, multiplying the probability by $D(M)$ gives $\prod_{t=0}^3(M-t)^{4-e_t}$. Multiplying this polynomial by the path's proposal count and summing over paths gives the conditional expected proposal count times $D(M)$.

## The coefficient check

The last firm's ranking never affects the process, since its first proposal ends it. The program enumerates the scaled expectations for all $(4!)^3=13{,}824$ ordered triples of rankings for the first three firms. It then enumerates all $\binom{27}{4}=17{,}550$ multisets of four rankings for $S$. A multiset suffices because the program sums over all $24$ discovery orders, including each labeled order when multiple firms have the same ranking.

For the common-ranking market the mean proposal count is $4+1/M+2/(M-1)+3/(M-2)$. For each multiset the program subtracts this baseline scaled by $24D(M)$ from the sum of the $24$ scaled expectations. It expands that difference as a polynomial in $x=M-4$ using integer arithmetic. Every coefficient is nonnegative in all $17{,}550$ cases. The constant coefficient is zero exactly in the $246$ cases where the whole difference vanishes. The program independently checks that these are the multisets with no reversal of first and last applicants in any three-element subset, in the sense stated above.

Since $x\ge0$ and $D(M)>0$, each conditional difference is nonnegative and is strictly positive exactly for a multiset containing a reversal. Averaging over $S$ gives the theorem. A reversal between two actual firms is contained in a four-element set $S$ with positive probability.

## Balanced markets

Apply this comparison to size-four blocks in the ordered-block reduction. The restricted proposal expectation is at least the common-ranking expectation in every block, and the conversion to full-list ranks is the same as for three applicants. Equality holds if every block contains no triple with a reversal of the stated kind. If a block has such a reversal, there is positive probability that both firms involved remain available for the block, since all earlier applicants may choose distinct first-choice firms outside the pair. [Block reduction](README.md#ordered-blocks-in-a-balanced-market)

Run the symbolic verifier from the repository root.

~~~sh
python3 knuth-minimum-proposals/verify_four_applicants.py
~~~

This calculation and proof note were developed with OpenAI Codex.
