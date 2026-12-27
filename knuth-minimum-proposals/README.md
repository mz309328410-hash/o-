# Knuth's minimum-proposal conjecture for blocks of size at most three

**December 2026 literature update.** [Han Wu has published a balanced-market proof and equality characterization](https://github.com/mimaowang/knuth-minimum-proposals). The [rectangular padding corollary](rectangular-markets.md) derives the general result for unequal numbers of applicants and firms. The original calculations here are retained as independent evidence, including a new [five-applicant, three-ranking exact check](five-applicants-three-rankings.md) of 42,126 normalized profiles.

The four-applicant follow-up extends the block-size bound to four by checking polynomials that apply to every number of firms. [Four applicants](four-applicants.md)

Suppose $n$ applicants rank $n$ firms independently and uniformly, and the firms have arbitrary fixed strict rankings of the applicants. Knuth asked whether applicant-proposing deferred acceptance always takes at least $(n+1)H_n-n$ proposals in expectation. We prove the bound when all firms agree on the order of a partition of the applicants into blocks of size at most three. The rankings within a block may differ across firms. The proof gives an equality criterion and an exact distribution comparison for three applicants facing any number of firms. Knuth reported exhaustive verification of the balanced problem through $n=4$. Knoblauch proved the common leading asymptotic $n\log n$ for arbitrary firm profiles. [Knuth, §6](https://arxiv.org/pdf/math/9503235#page=8) · [Knoblauch, Proposition 3](https://media.economics.uconn.edu/working/2007-15.pdf#page=5) · [GitHub issue #7834](https://github.com/google-deepmind/formal-conjectures/issues/7834)

## Three applicants and $M$ firms

Let $M\ge3$ and let $T$ count proposals with three applicants. Let $T_0$ be the count when the firms all have the same ranking. Define $R$ to count ordered pairs $(f,g)$ of distinct firms such that $g$ ranks the last applicant in $f$'s list above the first applicant in $f$'s list. Then

$$
\Pr(T\ge6)-\Pr(T_0\ge6)=\frac{R}{M^3(M-1)^2},
\qquad
\Pr(T\ge7)-\Pr(T_0\ge7)=\frac{R}{M^3(M-1)^3}.
$$

The remaining integer tails agree. In particular,

$$
\mathbb E T=1+\frac{M+1}{M}+\frac{M+1}{M-1}
              +\frac{R}{M^2(M-1)^3}.
$$

Start with all three applicants making their first proposals. When the first choices are distinct, there are exactly three proposals. When all first choices coincide, the firm holds its favorite and the two rejected applicants face an ordinary two-applicant market on the other $M-1$ firms. With two applicants and at least two firms, both propose once, and a collision causes exactly one additional proposal. Thus the all-coincident case has a distribution independent of the firms' rankings.

In the remaining case, two applicants choose $f$ and the third, $k$, chooses $g\ne f$. Write $W$ for the applicant held by $f$ and $L$ for the applicant rejected by $f$. Conditional on this specific first round, let $X$ count additional proposals. The successive tails are

$$
\Pr(X\ge 1)=1,\qquad \Pr(X\ge2)=\frac{1}{M-1},\qquad
\Pr(X\ge3)=\frac{\mathbf 1\{L\succ_g k\}}{(M-1)^2},\qquad
\Pr(X\ge4)=\frac{\mathbf 1\{L\succ_g k,\ k\succ_f W\}}{(M-1)^3}.
$$

The first additional proposal is from $L$. A second is needed exactly when $L$ chooses $g$. To need a third, $L$ must displace $k$ at $g$, and $k$ must choose $f$. To need a fourth, $k$ must also displace $W$ at $f$, and $W$ must choose $g$. Each specified choice is the second choice of a different applicant, uniform among the $M-1$ firms left after that applicant's first choice. After the fourth proposal all applicants are held, because the final rejected applicant has already tried both $f$ and $g$.

For fixed $f,g$, write $a\succ_f b\succ_f c$. Summing the first indicator over $k=a,b,c$ gives

$$
\mathbf 1\{c\succ_g a\}+\mathbf 1\{c\succ_g b\}+\mathbf 1\{b\succ_g c\}
=1+\mathbf 1\{c\succ_g a\}.
$$

The second indicator can hold only for $k=a$, and its sum is $\mathbf 1\{c\succ_g a\}$. Each specified first round has probability $M^{-3}$. Under a common ranking the corresponding indicator sums are one and zero. Summing over ordered $f,g$ proves the two tail differences. Under the common ranking the applicants choose their favorite of $M$, then $M-1$, then $M-2$ available firms. The mean position of the first available firm in a uniformly random list is $(M+1)/(s+1)$ when $s$ firms are available. This gives the stated expectation.

## Ordered blocks in a balanced market

Let all firms rank every applicant of an earlier block ahead of every applicant of a later block. Run deferred acceptance one block at a time. Once an earlier block has been matched, those firms can reject every later applicant immediately. When the current block begins with $M$ firms available, the restriction of each current applicant's list to those firms is still an independent uniform ordering. Conditional on the available set and the restricted lists, an applicant matched at restricted rank $j$ has expected full-list rank $j(n+1)/(M+1)$. Indeed, the positions of the $M$ available firms form a uniform $M$-element subset of the full list, independently of their relative order, and its $M+1$ gaps have equal expected size.

For a block of size $r=1,2$ the expected count in the restricted market is the common-ranking value. For $r=3$ it is at least that value by the formula above. Hence the conditional expected full-list rank sum on the block is at least

$$
\sum_{i=0}^{r-1}\frac{n+1}{M-i+1}.
$$

Over all blocks the denominators range once from $n+1$ down to $2$. Their sum gives $(n+1)H_n-n$.

The inequality is strict exactly when some three-applicant block has an ordered pair of firms reversing its first and last applicants in the sense defining $R$. When such a pair exists there is positive probability that both firms remain available for the block. In fact, earlier applicants can all choose distinct first-choice firms outside the pair. If no three-applicant block has such a pair, the conditional correction is zero on every block.

Run `python3 knuth-minimum-proposals/verify.py` from the repository root. It enumerates proposal orders for all firm profiles up to relabeling the firms for $M=3,4$, and checks the complete tail comparison and the expectation. The proof holds for every $M\ge3$.

This proof note was developed with OpenAI Codex.
