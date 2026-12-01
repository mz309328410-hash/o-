# Higher-order identification from block sums

The moment argument in the follow-up closes the remaining AR(3) case and extends the result for one nonreal pair to further block sizes. [Follow-up proof](complex-pair.md)

The block-size invariant gives additional cases of Mlikota's Conjecture 2. Under the source's assumptions on a stationary Gaussian AR($p$), the following models are identified from nonoverlapping block sums.

- All dynamic roots are real, for arbitrary order $p$ and block size $q$. The even-$q$ case follows by reconstructing the law of the two-period block sums and applying the source's Proposition 7(ii).
- Exactly one conjugate pair is nonreal, for odd $q$ and at least two real roots.
- An AR(3) has one nonreal pair and a real root $a\le|\lambda|^2$, where $\lambda$ is a member of the pair. This holds for any $q$.

Throughout, the dynamic roots $\lambda_i$ are nonzero and satisfy $|\lambda_i|<1$, their $q$-th powers are pairwise distinct, and the innovation variance $v$ is positive. Competing stationary Gaussian autoregressions may have order at most $p$. The source already handles $q=1$, $q=2$ and the all-real case for odd $q$. [Mlikota, Conjecture 2 and Propositions 6–7](https://arxiv.org/pdf/2608.13224v2) · [GitHub issue #7942](https://github.com/google-deepmind/formal-conjectures/issues/7942)

## Changing the block size

Write $\phi(z)=\prod_i(1-\lambda_i z)$. The latent covariance at lag $h\ge0$ is $g(h)=\sum_i C_i\lambda_i^h$. Let $G_b(k)$ be the covariance of block sums of size $b$ at lag $k$. For $k\ge1$,

$$
G_b(k)=\sum_i D_i(b)(\lambda_i^b)^k,\qquad
D_i(b)=C_i\lambda_i^{1-b}\frac{(1-\lambda_i^b)^2}{(1-\lambda_i)^2}.
$$

Each positive lag in the block sum has the form $bk+j-i$ with $0\le i,j<b$. Summing the corresponding powers gives this formula. The covariance sum satisfies $\sum_{k\in\mathbb Z}G_b(k)=bS$, where $S=\sum_{h\in\mathbb Z}g(h)=v/\phi(1)^2$. For each fixed $i$, the lags $bk+j-i$ range over all integers exactly once as $k,j$ vary. Absolute convergence follows from stability.

By Proposition 6 of the source, the observed block size $q$ identifies the paired values $(\lambda_i^q,D_i(q))$, also against competitors in the source's parameter space of order at most $p$. It therefore identifies $S$ and

$$
J_i=\frac{D_i(q)\lambda_i^q}{(1-\lambda_i^q)^2}
=\frac{C_i\lambda_i}{(1-\lambda_i)^2}.
$$

The index of $J_i$ is attached to the identified power $\lambda_i^q$. If some other powers $\lambda_i^b$ are determined by these data, we recover $G_b(k)$ for $k\ge1$ by setting

$$
D_i(b)=J_i\,\frac{(1-\lambda_i^b)^2}{\lambda_i^b}.
$$

Then $G_b(0)=bS-2\sum_{k\ge1}G_b(k)$. This determines the entire centered Gaussian law for block size $b$.

When the true roots are real and $q$ is even, all identified powers $\lambda_i^q$ are positive. A nonreal root of a real competitor would have a conjugate root with the same real $q$-th power, which is impossible by the identification of the distinct powers. Thus every competitor also has real roots. For both the true model and all competitors,

$$
\lambda_i^2=(\lambda_i^q)^{2/q},
$$

where the positive real power is used. With $b=2$, the preceding reconstruction gives the same law of two-period block sums for all observationally equivalent candidates. The squares are distinct, so Proposition 7(ii) applies and identifies the original parameters. This proves the all-real case for even $q$. For odd $q$, the same transfer with $b=1$ uses the unique real $q$-th root of each powered value.

## One nonreal pair

Suppose the nonreal roots are $\lambda,\overline\lambda$. Set $R=|\lambda|^2\in(0,1)$, $u=\operatorname{Re}\lambda$, and $w=1+R-2u>0$. The powered roots distinguish the conjugate pair from the real roots, because the pair has distinct conjugate powers and hence neither power is real. The modulus $R$ is determined by these powers.

For nonzero simple roots, the impulse response is the coefficient of $z^j$ in $1/\phi(z)$, which by partial fractions is

$$
h_j=\sum_i\frac{\lambda_i^{p-1}\lambda_i^j}
{\prod_{k\ne i}(\lambda_i-\lambda_k)}.
$$

Substituting into $g(h)=v\sum_{j\ge0}h_jh_{j+h}$ gives

$$
C_i=\frac{v\lambda_i^{p-1}}
{\prod_{k\ne i}(\lambda_i-\lambda_k)\prod_{k}(1-\lambda_i\lambda_k)}.
$$

For a real root $a$, the invariant $J_a/S$ is consequently

$$
\frac{J_a}{S}=
\frac{a^p}{1-a^2}
\prod_{\substack{b\ \text{real root}\\b\ne a}}
\frac{(1-b)^2}{(a-b)(1-ab)}
\cdot f_a(w),
$$

where the contribution of the conjugate pair is

$$
f_a(w)=\frac{w^2}
{(aw+(1-a)(R-a))(aw+(1-a)(1-aR))}.
$$

The two denominator factors are $|a-\lambda|^2$ and $|1-a\lambda|^2$, so both are positive. If $a<0$, each of the two factors decreases in $w$, and the numerator increases. Thus $f_a$ is strictly increasing over the admissible values of $w$. If $0<a\le R$, write $f_a$ as the product of the two functions $w/(aw+c)$ using the respective constant terms. Both are nondecreasing in $w$ since their constant terms are nonnegative, and the second is strictly increasing. In either case $a\le R$ makes $f_a$ injective.

For odd $q$, every real root is fixed by its identified $q$-th power. Thus if any real root is at most $R$, that root identifies $w$ and the conjugate pair. Suppose instead there are two distinct real roots greater than $R$. If two different values $w,\widetilde w$ give the same $f_a$ for such a root $a$, take the reciprocals of both sides and cancel the common factor $w^{-1}-\widetilde w^{-1}$. This yields

$$
w^{-1}+\widetilde w^{-1}=\frac{a(1+R)}{(a-R)(1-aR)}.
$$

The right-hand side is strictly decreasing for $R<a<1$. Its reciprocal is

$$
\frac{1+R^2-R(a+a^{-1})}{1+R},
$$

which is strictly increasing on that interval. Hence the equality for two distinct real roots is impossible. This proves identification with a nonreal pair and at least two real roots for odd $q$.

Finally, for order three there is only one real root $a$. Its sign is the sign of $J_a/S$ because the empty product is $1$, $p=3$, and $f_a(w)>0$. Its magnitude is the positive $q$-th root of $|a^q|$. Thus $a$ is identified for any $q$. If it satisfies $a\le R$, injectivity of $f_a$ identifies the pair in this case as well.

The roots determine $\phi$, and the innovation variance is then $S\phi(1)^2$.

This proof note was developed and written with OpenAI Codex.
