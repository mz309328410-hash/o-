# Rectangular markets: padding the balanced theorem

**Corollary of Han Wu's 2026 balanced-market theorem.** This note records a short reduction for $r$ applicants and $M\ge r\ge1$ single-seat firms. It uses Wu's externally published result; it is not a claim of an independent solution of Knuth's conjecture or of priority for the corollary.

In December 2026, [Han Wu published a proof of the balanced case, including the equality characterization](https://github.com/mimaowang/knuth-minimum-proposals/commit/a7a6e2a4b4a605672b8fd2f1a0cce5e78caf5beb), together with [Lean source and verification instructions](https://github.com/mimaowang/knuth-minimum-proposals/tree/f00b3fb59b8e13d7e2c57041714ca1a9ec58d154). We read the mathematical statement and proof note; we did not rebuild the upstream Lean project. Its assumptions are complete independent uniform preferences for each applicant, fixed strict firm priorities, one seat per firm, and equal numbers of applicants and firms. In that setting Wu obtains the minimum $(n+1)H_n-n$, with equality iff the priorities have no Ergin cycle of length three (one firm orders $a>b>c$ and another orders $c>a$).

## Corollary

Let $T_{r,M}(Q)$ denote the expected total number of proposals made by $r$ applicants with independent uniform complete preference lists over $M$ firms whose fixed strict priorities are $Q$. Then

$$
T_{r,M}(Q)\;\ge\; (M+1)\bigl(H_{M+1}-H_{M-r+1}\bigr).
$$

Equality holds iff no pair of firms reverses the extremes of any ordered triple of distinct actual applicants. The right side is attained by a common priority order.

### Proof

Add $d=M-r$ dummy applicants, with independently sampled uniform full preference lists on the same $M$ firms. At every firm retain all existing relative priorities, then put all dummies strictly after the $r$ real applicants in the **same** order $z_1>z_2>\cdots>z_d$.

Run deferred acceptance in a permissible schedule that first completes the original $r$ applicants. Their matches and proposal counts in this phase are exactly those of the original rectangular market: no dummy has proposed yet and the original rankings and lists are unchanged. No later dummy can displace any real applicant. We may then process the dummies in priority order, one at a time. Every school occupied by an original applicant or a previous dummy rejects a later dummy; an available school accepts, and the first such acceptance finishes that dummy's proposals. Therefore the dummy phase is serial choice from the remaining schools.

For dummy $z_j$, exactly $d-j+1$ schools remain available before it enters. Conditional on the earlier matches, its independently sampled full list is still uniform. With $s$ available schools, the expected position of the first available school in a uniform list of length $M$ is $(M+1)/(s+1)$. One proof is that the available positions form a uniform $s$-element subset, whose $s+1$ gaps have equal expectations: the initial gap has mean $(M-s)/(s+1)$ and the first position is one more than that gap. Thus the expected dummy-phase total is independent of the original priorities and equals

$$
\sum_{j=1}^{d}\frac{M+1}{d-j+2}=(M+1)(H_{d+1}-1).
$$

Since valid proposal schedules have the same applicant-optimal stable matching and the total number of proposals equals the sum of assigned ranks, the padded balanced market has expectation $T_{r,M}(Q)+(M+1)(H_{d+1}-1)$. Applying the balanced theorem at size $M$ and subtracting the exact dummy contribution gives

$$
\begin{aligned}
T_{r,M}(Q)&\ge (M+1)H_M-M-(M+1)(H_{M-r+1}-1)\\
&=(M+1)(H_{M+1}-H_{M-r+1}),
\end{aligned}
$$

using $H_{M+1}=H_M+1/(M+1)$.

The padded priorities have an Ergin cycle iff the original priorities have one: a triple containing a dummy either has its lowest-priority member among the dummies or consists entirely of dummies; any real–dummy pair always has the same order, and the dummy order itself is common. Hence no triple containing a dummy can have its extremes reversed. The exact equality criterion of the balanced theorem thus passes through the reduction unchanged. Finally, when true applicants share a common order, the original process itself is serial choice from $M,M-1,\ldots,M-r+1$ available firms, giving the lower bound directly. This also handles $d=0$, $r=1$ and $r=2$.

## Relation to the repository's computations

The earlier notes established partial rectangular cases directly. The [three-ranking five-applicant calculation](five-applicants-three-rankings.md) now also checks 42,126 normalized profiles independently with exact polynomials. Those checks strengthen the reproducible computational record, while the general rectangular inequality and equality condition above follow from the subsequently discovered balanced theorem and the padding argument; no symbolic enumeration is needed to obtain this corollary.

Moreover, the elementary [ordered singleton/pair characterization and equality-in-distribution argument](five-applicants-three-rankings.md#3-general-equality-families-without-a-coefficient-check) explains why, for every $r,M$, the entire proposal-count distribution (not just its mean) agrees with the common-ranking case whenever equality holds. The converse follows from the mean equality criterion.

### Optional sanity check

`python3 knuth-minimum-proposals/verify_rectangular_padding.py` enumerates small rectangular and padded balanced profiles using literal complete preference lists and exact rational means, independently of the discovery-order computation. It tests the exact dummy contribution and baseline difference, not the full upstream theorem.
