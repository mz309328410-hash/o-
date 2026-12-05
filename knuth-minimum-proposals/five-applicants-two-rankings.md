# Five applicants with at most two firm rankings

For five applicants facing $M\ge5$ firms, suppose the firms use at most two distinct strict rankings of the applicants. Then applicant-proposing deferred acceptance has at least as many proposals in expectation as in the common-ranking market. Equality holds exactly when no ordered pair of firms reverses the first and last applicants on any three-element subset, in the sense that the second firm ranks the first firm's last above its first. This proves Knuth's lower bound in any balanced market with a common order of applicant blocks if every block has size at most four or has size five and at most two rankings among the firms. [Knuth, §6](https://arxiv.org/pdf/math/9503235#page=8) · [GitHub issue #7834](https://github.com/google-deepmind/formal-conjectures/issues/7834) · [Four-applicant comparison](four-applicants.md)

Use the same discovery-order representation as for four applicants. Now the process stops at its fifth distinct firm. Their set $S$ is a uniform five-element subset. Conditional on the set, choose its discovery order uniformly. The observed set is the set of matched firms, because each firm stays occupied once it receives a proposal. Both the matched firms and the final rank sum are independent of the proposal schedule, by the proposer-optimality of deferred acceptance. Thus relabeling applicants preserves the conditional law of the total proposal count given $S$. We can label one of the two firm rankings on $S$ as the identity and consider the other as an arbitrary permutation of five applicants.

On any path up to the fifth discovery, let $e_t$ count proposals made after the proposer has previously tried $t$ firms. The path probability is

$$
\frac{\prod_{t=0}^4(M-t)}{\prod_{t=0}^4(M-t)^{e_t}}.
$$

Because each $e_t$ is at most five, multiplying by $D_5(M)=\prod_{t=0}^4(M-t)^4$ again produces a polynomial. For the common-ranking baseline the expected count is $5+1/M+2/(M-1)+3/(M-2)+4/(M-3)$.

For each of the $119$ nonidentity rankings, the verifier computes the scaled expected proposal counts for every sequence of the first four rankings drawn from the two types. It branches over every seen but untried firm and the move to the next unseen firm. It then tests each of the four possible multiplicities of the nonidentity ranking in $S$. Within a multiplicity, all distinct sequences of the two types in the discovery order are equally likely. For each of the resulting $476$ cases, the verifier adds the differences from the common-ranking baseline over the possible discovery orders, expanding the result in powers of $x=M-5$. All coefficients are nonnegative. In the $28$ cases with no reversal on a triple, the result is identically zero. In each other case its constant coefficient is positive.

After dividing by the positive scaling factor and averaging over $S$, the comparison and equality criterion follow. If an actual pair of firms has a reversal, some $S$ contains them with positive probability. A single ranking gives the baseline directly. Applying the usual block reduction gives the balanced-market result. Equality in that result requires that each block have no reversal on any triple, since every pair of firms has positive probability of remaining available for the block. [Block reduction](README.md#ordered-blocks-in-a-balanced-market)

Run the verifier from the repository root.

~~~sh
python3 knuth-minimum-proposals/verify_five_applicants.py
~~~

This calculation and proof note were developed with OpenAI Codex.
