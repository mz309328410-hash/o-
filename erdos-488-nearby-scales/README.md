# Density growth of sets of multiples at nearby cutoffs

For a finite nonempty set $A\subseteq\mathbb N_{\ge2}$, let $M_A(t)$ count the integers up to $t$ divisible by at least one member of $A$. The ratio of densities at $m$ and $n$ is

$$
\rho_A(n,m)=\frac{M_A(m)/m}{M_A(n)/n}.
$$

Erdős problem 488 asks whether this is always less than $2$ when $m>n\ge\max A$. The original inequality has counterexamples, and Benefield showed that the ratio is unbounded. Liu found the sharp growth order $\log N/\log\log N$ when $n\le N$. His quantitative lower bound uses $m=8n$. The result below adapts that lower-bound argument to every fixed upper ratio $C>1$. [Formal Conjectures statement](https://github.com/google-deepmind/formal-conjectures/blob/main/FormalConjectures/ErdosProblems/488.lean) · [Gessel's counterexample and Benefield's extension](https://jig.so/p/398) · [Liu, Theorem 2 and its proof](https://doi.org/10.5281/zenodo.23439872)

**Theorem.** For every fixed $C>1$, let $R_C(N)$ be the supremum of $\rho_A(n,m)$ over finite nonempty $A\subseteq\mathbb N_{\ge2}$ and integer cutoffs satisfying

$$
\max A\le n\le N,\qquad n<m\le Cn.
$$

Then $R_C(N)\asymp_C\log N/\log\log N$ for all sufficiently large $N$. The lower bound holds with $A$ primitive, meaning no member divides a different member.

The upper bound follows directly from Liu's unrestricted upper bound. We prove the lower bound.

## A band of smooth integers with controlled growth

Let $p$ be a sufficiently large prime. Write $\Psi_p(x)$ for the number of positive integers at most $x$ all of whose prime factors are at most $p$. Put

$$
d_i=\Psi_p(2^{i+1})-\Psi_p(2^i),\qquad
Z_p=\prod_{\ell\le p,\ \ell\text{ prime}}(1-\ell^{-1/2})^{-1}.
$$

The inequality $\Psi_p(x)\le x^{1/2}Z_p$ follows by summing $(x/s)^{1/2}$ over all $p$-smooth integers $s$ and evaluating the product of geometric series. In particular, $d_i\le2^{(i+1)/2}Z_p$. Put $\eta=1/\log p$ and choose $i_0$ maximizing $d_i2^{-(1/2+\eta)i}$ over $i\ge0$. A maximum exists since this quantity tends to zero and its value at $0$ is $1$. Its value at $i_0$ is at least $1$, so

$$
i_0\log 2\le\frac{\log Z_p+\tfrac12\log 2}{\eta}.
$$

The prime number theorem gives $\log Z_p\ll\sqrt p/\log p$. Indeed, $-\log(1-\ell^{-1/2})\ll \ell^{-1/2}$, and partial summation with $\pi(x)\ll x/\log x$ gives $\sum_{\ell\le p}\ell^{-1/2}\ll\sqrt p/\log p$ over primes. To see the last bound, split the partial summation integral at $\sqrt p$, use $\pi(t)\le t$ below it, and use $1/\log t\le2/\log p$ above it.

Set $T=2^{i_0}$. We have $\log T\ll\sqrt p$, with an absolute implied constant. The choice of $i_0$ also gives $d_{i_0+j}\le d_{i_0}2^{(1/2+\eta)j}$ for every $j\ge0$. Summing this geometric upper bound over the dyadic bands meeting $(T,2pT]$ yields

$$
\Psi_p(2pT)-\Psi_p(T)\ll \sqrt p\,d_{i_0}.
$$

The constant is absolute, since $(2p)^\eta$ stays bounded as $p$ increases. This is the scale selection used in Liu's proof.

## Multiples in a short multiplicative window

Choose fixed $\alpha,\beta>1$ with $\alpha<2$ and $\alpha\beta<C$. Split $(T,2T]$ into at most $K=\lceil\log 2/\log\alpha\rceil$ consecutive multiplicative bands of ratio at most $\alpha$. Let $A$ be the $p$-smooth integers in a band containing the most such integers. Thus $|A|\ge d_{i_0}/K$. If $b=\min A$, then $\max A<\alpha b<2b$, so $A$ is primitive. Set $n=pb$ and $m=\lfloor Cn\rfloor$. These cutoffs satisfy $\max A\le n<m\le Cn$ for large enough $p$.

If an integer $u\le n$ is divisible by a member $a$ of $A$, then its cofactor $u/a$ is at most $p$, since $a\ge b$. Thus $u$ is itself $p$-smooth and lies in $(T,2pT]$. Consequently

$$
M_A(n)\le\Psi_p(2pT)-\Psi_p(T)\ll \sqrt p\,d_{i_0}.
$$

For every prime $\ell\in(p,\beta p]$ and every $a\in A$, the product $a\ell$ is less than $Cpb=Cn$ and hence at most $m$. The products are distinct because each product has exactly one prime factor above $p$. The prime number theorem gives $\pi(\beta p)-\pi(p)\gg_\beta p/\log p$, so

$$
M_A(m)\ge |A|(\pi(\beta p)-\pi(p))
\gg_C d_{i_0}\,\frac{p}{\log p}.
$$

Using $n/m\ge1/C$ gives $\rho_A(n,m)\gg_C\sqrt p/\log p$. Meanwhile $n\le2pT$, so there is an absolute constant $K_0$ with $\log n\le K_0\sqrt p$ for all sufficiently large $p$. For every large $N$, a prime in $[X,2X]$ with $X=\lfloor(\log N/(2K_0))^2\rfloor$ satisfies $n\le N$ and $\sqrt p/\log p\gg\log N/\log\log N$. This yields the required lower bound.

In particular, even when the two cutoffs have a relative separation as small as a prescribed fixed $\varepsilon>0$, the factor by which the density grows can be arbitrarily large.

This proof note was developed with OpenAI Codex.
