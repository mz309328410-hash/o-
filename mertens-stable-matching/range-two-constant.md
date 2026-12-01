# The exponential base for the radius-two ring

Let $p_n$ be the probability that the radius-two ring admits a stable partial matching when each vertex independently ranks its four neighbors in uniform random order. The base $q$ in $p_n=\Theta(q^n)$ satisfies

$$
0.9731246901131<q<0.9731246901137.
$$

Furthermore, $24q$ is the unique root in the corresponding scaled interval of the degree-19 integer polynomial in the [certificate script](verify_range_two.py). The numerical interval and the polynomial identity are both checked with exact arithmetic. Mertens reported a simulation estimate of about $0.97$. The existing radius-two Lean proof establishes the same-base bounds, and the accompanying note relates the base to the growth of extendible preference words. [Mertens, §3.2](https://arxiv.org/pdf/cond-mat/0509221v2#page=7) · [Existing radius-two proof](https://www.trureturing.org/research/mertens-2005-range-two-stable-matching/) · [Growth and cyclic closure](README.md)

## From matchings to preference words

On $\mathbb Z$, label each vertex by its ranking of $-2,-1,1,2$ and a partner offset chosen from $0,-2,-1,1,2$. Offset $0$ means single, which is ranked below all neighbors. Two labels at distance $d\in\{1,2\}$ are compatible if the assertion “the left label chooses $d$” agrees with “the right label chooses $-d$,” and, when the two vertices are unpaired with each other, they do not both prefer each other to their indicated partners. These conditions for all pairs at distance $1$ or $2$ say exactly that the whole assignment is a stable partial matching of the given rankings.

There are $120$ labels. Make a directed graph whose states are consecutive pairs of labels. An edge $(a,b)\to(b,c)$ checks compatibility of $(a,b)$ and $(b,c)$ at distance $1$ and of $(a,c)$ at distance $2$. Delete states with zero indegree or zero outdegree until no more can be deleted. Every finite path in the remaining graph extends indefinitely at both ends. Conversely, a doubly infinite path survives every deletion. The remaining graph has $5{,}328$ states.

Forget the partner offsets while reading a word of preference rankings. After the first two letters, keep the set of surviving decorated pairs with those rankings. On reading another ranking, replace this set by the union of all successors with the prescribed next ranking. A nonempty state after the final letter is equivalent to the word being extendible to a doubly infinite stable profile. Each ranking word now gives exactly one run, even when it admits multiple choices of partners. This construction gives $24{,}963$ reachable nonempty states. Merging states with the same possible future words, by repeated partition refinement, leaves $269$. The omitted empty state rejects all extensions.

## The exact bounds

Write $A_{ij}$ for the number of letters taking state $i$ to state $j$, and let $u_i$ count the two-letter words starting in state $i$. Thus the number $B_m$ of extendible preference words of length $m\ge2$ is $u A^{m-2}\mathbf 1$, with $u$ a row vector. The first values are $B_2=576$, $B_3=13808$, $B_4=331008$, and $B_5=7911872$.

Take $v=A^{100}\mathbf 1$. All coordinates are positive. The verifier checks, for the rational endpoints $\ell$ and $h$ displayed above, the strict inequalities

$$
24\ell v_i < (Av)_i < 24h v_i
\qquad\text{for every }i.
$$

The minimum and maximum of $(Av)_i/v_i$ bound the growth rate of $u A^k\mathbf 1$. Indeed, nonnegativity of $A$ lets one iterate the coordinatewise inequalities starting from $v$, and a positive vector in finite dimension is bounded above and below by constant multiples of $\mathbf 1$. The word counts have growth rate $24q$ by the growth-and-closure proof. Dividing the resulting bounds by $24$ gives $\ell<q<h$.

## Verifying the polynomial

The script gives a monic polynomial $R$ of degree 63 in factored form, including the degree-19 factor $P$ for $24q$. It computes the first $63+269$ terms of the count sequence $s_k=B_{k+2}$ by applying $A$ to $\mathbf 1$. It checks that the residuals

$$
uA^k R(A)\mathbf 1
$$

vanish for $0\le k<269$. These residuals satisfy the degree-269 characteristic recurrence of $A$ by Cayley–Hamilton, so all of them vanish. Equivalently, $\sum_{k\ge0}s_k z^k$ is a rational function with denominator $z^{63}R(1/z)$.

The earlier growth proof gives positive constants bounding $s_k/(24q)^k$ from above and below. As $z$ increases to $1/(24q)$ from below, the generating function diverges by the lower bound. Its denominator must vanish there, giving $R(24q)=0$. On the small interval for $24q$, termwise rational bounds show that each other factor is bounded away from zero. The same bounds show $P'>0$ throughout the interval, and the script checks the endpoint signs of $P$. Thus the specified root of $P$ is unique.

Run the verifier from the repository root with Python 3.10 or later. It uses only the standard library.

~~~sh
python3 mertens-stable-matching/verify_range_two.py
~~~

This proof and its verifier were developed with OpenAI Codex.
