# Eventual unimodality for delayed star plucking

**Three-delay theorem (all sizes):** a computer-assisted proof establishes unimodality for every finite plane rooted star with delays in {1, 2, 3}, counting zero as unimodal. [Full theorem and exact certificates](three-delay-theorem.md) · [Universal smoothing cutoff (37 leaves)](effective-cutoff-three-delays.md) · [Legal-prefix certificates for 35 and 36 leaves](legal-prefix-boundary.md). No claim for general trees or higher delays, formalization in Lean, or independent peer review.

The follow-up gives a sharp asymptotic smoothing width for the $q$-factorial and allows the maximum delay to grow on the order of the square root of the number of leaves. [Growing delays](growing-delays.md)

For each fixed maximum delay $D$, every plane rooted star with sufficiently many leaves and initial delays in $\{1,\ldots,D\}$ has a unimodal plucking polynomial. The size threshold depends only on $D$. In particular, for the question about delays $1,2,3$ in the source paper, any counterexample must lie below a finite size threshold. The paper's Theorem 2.3 treats anti-unimodal delays on stars, and a separate proof described in GitHub issue #7309 treats all stars with delays $1,2$, at every size. [Ibarra, Landry, Montoya-Vega and Przytycki, §4](https://arxiv.org/pdf/2311.18059v1#page=12) · [GitHub issue #7309](https://github.com/google-deepmind/formal-conjectures/issues/7309)

The main ingredient is a coefficient result for products with a $q$-factorial. All coefficient sequences below are extended by zero, and the zero polynomial is counted as unimodal.

## A smoothing result for $q$-factorials

Write $[j]_q=1+q+\cdots+q^{j-1}$ and $[m]_q!=\prod_{j=1}^m[j]_q$. For each fixed $C>0$, there is an $m_0$ such that for all $m\ge m_0$, the polynomial $H(q)[m]_q!$ is unimodal whenever $H$ has nonnegative coefficients and its nonzero exponents lie in an interval of length at most $Cm$.

Multiplication by a single $[j]_q$ preserves unimodality of a nonnegative sequence. If $(a_k)$ peaks at $t$ and the product has coefficients $(b_k)$, then

$$
b_k-b_{k-1}=a_k-a_{k-j}.
$$

This is nonnegative for $k\le t$, nonpositive for $k\ge t+j$, and nonincreasing as $k$ runs between $t$ and $t+j$. Thus the differences can change sign only from positive to negative. This also shows that a product of $q$-integers is unimodal. Its coefficients are symmetric about half its degree.

We use only a fixed number $K$ of the largest $q$-integers at first. Put

$$
A_m(q)=\prod_{i=0}^{K-1}[m-i]_q,\qquad
a_m(j)=[q^j]A_m(q),\qquad c_m=\tfrac12\deg A_m.
$$

For every fixed $R>0$, we can choose an even $K\ge4$ so that for all sufficiently large $m$,

$$
a_m(j)-2a_m(j-1)+a_m(j-2)<0
\qquad\text{whenever }|j-c_m|\le Rm.
$$

Here is a proof of this central concavity estimate. Let $f_K$ be the density of a sum of $K$ independent uniform random variables on $[-1/2,1/2]$. Its Fourier transform is $v(t)^K$, where $v(t)=\sin(t/2)/(t/2)$ and $v(0)=1$. Fourier inversion and differentiation give

$$
f_K''(x)=-\frac1{2\pi}\int_{\mathbb R} t^2\cos(tx)v(t)^K\,dt.
$$

The differentiated integral converges absolutely for $K\ge4$. Take $\delta\in(0,1)$ such that $R\delta\le\pi/3$. For $|x|\le R$, the cosine is at least $1/2$ on $|t|\le\delta$. For all large even $K$, the interval $|t|\le K^{-1/2}$ lies there. On this smaller interval, $v(t)\ge1-t^2/24$, so $v(t)^K\ge23/24$ by Bernoulli's inequality. The contribution to the integral from $|t|\le\delta$ is therefore at least a fixed positive constant times $K^{-3/2}$. Meanwhile $\eta=\sup_{|t|\ge\delta}|v(t)|<1$, and the absolute contribution from that region is bounded by

$$
\eta^{K-4}\int_{\mathbb R}t^2|v(t)|^4\,dt.
$$

This is exponentially smaller for large even $K$. Thus $f_K''(x)$ is strictly negative on $[-R,R]$ for some fixed $K$.

To transfer this estimate to coefficients, use

$$
(1-q)^2A_m(q)=\frac{\prod_{i=0}^{K-1}(1-q^{m-i})}{(1-q)^{K-2}}.
$$

Put $x=(j-c_m)/m$. For each subset $U\subseteq\{0,\ldots,K-1\}$, set $N_U=j-\sum_{i\in U}(m-i)$. The coefficient on the right at $q^j$ is the sum over $U$ of

$$
(-1)^{|U|}\binom{N_U+K-3}{K-3},
$$

where the contribution is zero if $N_U<0$. Since $c_m=Km/2+O(1)$, after division by $m^{K-3}$ this contribution converges uniformly on $|x|\le R$ to

$$
\frac{(-1)^{|U|}}{(K-3)!}
\bigl(x+K/2-|U|\bigr)_+^{K-3}.
$$

Here $z_+=\max(z,0)$. Uniformity follows from the fixed-degree binomial polynomial and $N_U/m=x+K/2-|U|+O(m^{-1})$. The sum of the limiting terms is $f_K''(x)$. Indeed, inclusion–exclusion for the volume of $\{(y_1,\ldots,y_K)\in[0,1]^K:\sum_i y_i\le x+K/2\}$ gives the cumulative distribution as the same alternating sum with exponent $K$ and denominator $K!$. Three derivatives give the stated sum. Since $f_K''$ is continuous and strictly negative on the compact interval, the discrete second differences are eventually negative there as well.

Now choose $R=C+2$. Suppose the exponents of a nonzero $H$ lie in $[u,v]$ with $v-u\le Cm$, and write $b(j)=[q^j]H(q)A_m(q)$. Symmetry and unimodality of $A_m$ show that the first differences of $b$ are nonnegative for $j\le\lfloor c_m\rfloor+u$ and nonpositive for $j\ge\lfloor c_m\rfloor+1+v$. For every $j$ from $\lfloor c_m\rfloor+u+1$ through $\lfloor c_m\rfloor+1+v$, and every exponent $i\in[u,v]$, we have $|j-i-c_m|\le (v-u)+1$. The second difference of $b$ at $j$ is a nonnegative weighted sum of the second differences of $a_m$ at $j-i$. These are negative in this range for large $m$. Consequently the first differences of $b$ cannot go from negative back to positive. This proves unimodality of $H A_m$. Multiplying by the remaining $q$-integers gives the claim for $H[m]_q!$.

## Application to stars

In a rooted star, removing a currently eligible leaf has weight $q^j$, with $j$ the number of surviving leaves to its right. A leaf is eligible at delay $1$. Each removal reduces the delay of every surviving leaf by one, with a floor at $1$. These are the conventions used in the source's examples and Proposition 2.5. [Definitions and examples](https://arxiv.org/pdf/2311.18059v1#page=4)

Fix $D$, let $s=D-1$, and suppose there are $n\ge s$ leaves. Following any legal sequence of $s$ removals, the remaining $m=n-s$ leaves all have delay $1$. Their polynomial is $[m]_q!$, because at each step the eligible weights run once through all powers from $q^0$ to $q^{j-1}$ when $j$ leaves remain. Therefore the full plucking polynomial factors as

$$
Q(q)=H(q)[m]_q!,
$$

where $H$ is the sum of the weights of the legal length-$s$ prefixes. Its coefficients are nonnegative, and its exponents lie between $0$ and $\sum_{t=1}^s(n-t)\le sn$. If no such prefix exists, $Q=0$. Since $sn=s(m+s)\le(s+1)m$ for all sufficiently large $m$, the smoothing result applies with $C=s+1$. This proves the assertion uniformly over the delay assignments.

This proof note was developed and written with OpenAI Codex.
