# Identification of a Gaussian AR(2) from block sums

This note proves the $p=2$ case of Mlikota's flow-aggregation identification conjecture for every block size $q$. It includes the nonreal-root case with $q=3$ proposed in GitHub issue #7942. The source already proves the general-order cases $q=1$, $q=2$, and odd $q$ when all dynamic roots are real. [Mlikota, Conjecture 2 and Proposition 7](https://arxiv.org/pdf/2608.13224v2) · [GitHub issue #7942](https://github.com/google-deepmind/formal-conjectures/issues/7942)

The covariance invariant also identifies arbitrary-order models with all real roots and several families with one nonreal pair. [Higher-order results](higher-order.md)

## Statement

Let $(X_t)$ be a stationary Gaussian AR(2) with innovation variance $v>0$ and normalized autoregressive polynomial

$$
\phi(z)=1-\phi_1z-\phi_2z^2=(1-\lambda z)(1-\mu z).
$$

Assume $0<|\lambda|,|\mu|<1$ and $\lambda^q\ne\mu^q$ for an integer $q\ge1$. Observe $Y_t=\sum_{j=0}^{q-1}X_{qt-j}$. Among stationary Gaussian AR models of order at most two with positive innovation variance, the law of $(Y_t)$ uniquely determines $\phi_1,\phi_2,v$. The argument uses only the autocovariances of the observed process.

## Invariants of the block sums

Write $g(h)=\operatorname{Cov}(X_t,X_{t-h})$ and $G(k)=\operatorname{Cov}(Y_t,Y_{t-k})$. Because $\lambda\ne\mu$, the impulse response at lag $j\ge0$ is

$$
h_j=\frac{\lambda^{j+1}-\mu^{j+1}}{\lambda-\mu}.
$$

For $h\ge0$, the expansion $g(h)=v\sum_{j\ge0}h_j h_{j+h}$ gives

$$
g(h)=C_\lambda\lambda^h+C_\mu\mu^h,\qquad
C_\lambda=\frac{v\lambda}{(\lambda-\mu)(1-\lambda^2)(1-\lambda\mu)}.
$$

Indeed $\sum_{j\ge0}h_j\lambda^j=1/[(1-\lambda^2)(1-\lambda\mu)]$. The formula for $C_\mu$ exchanges the two roots.

If $k\ge1$, all the lags $qk+j-i$ in the double sum for $G(k)$ are positive. Thus, with $s_q(z)=1+z+\cdots+z^{q-1}$,

$$
G(k)=D_\lambda(\lambda^q)^k+D_\mu(\mu^q)^k,\qquad
D_\lambda=C_\lambda\lambda^{1-q}s_q(\lambda)^2.
$$

Both $D_\lambda$ and $D_\mu$ are nonzero because the dynamic roots are nonzero and have modulus less than one.

To see why these powered roots are identified even against lower-order or repeated-root competitors, use the state matrix

$$
A=\begin{pmatrix}\phi_1&\phi_2\\1&0\end{pmatrix}.
$$

For any candidate of order at most two, take its missing coefficients to be zero. Its covariance at lag $h\ge0$ is $e_1^{\mathsf T}A^h\Sigma e_1$, where $\Sigma$ is the covariance of the state $(X_t,X_{t-1})^{\mathsf T}$. For $k\ge1$ the block covariance therefore has the form $e_1^{\mathsf T}(A^q)^{k-1}b$ with a fixed vector $b$, since $qk+j-i=q(k-1)+(q+j-i)$. By Cayley–Hamilton the characteristic polynomial of $A^q$ annihilates the positive-lag covariance sequence under the forward shift in $k$. If a polynomial annihilates the displayed two-exponential sequence, applying it at $k=1,2$ and using the distinct nonzero powers and nonzero coefficients shows it vanishes at both $\lambda^q$ and $\mu^q$. The candidate characteristic polynomial is monic of degree two. Its roots must be precisely these powers.

Consequently each equivalent candidate has two simple nonzero dynamic roots. Order them by their powers to agree with the true roots. The same two equations at $k=1,2$ identify the coefficients $D_\lambda,D_\mu$ attached to the powers.

The observed sequence also identifies the normalized sum of its covariances

$$
S=\frac{1}{q}\sum_{k\in\mathbb Z}G(k)
=\sum_{h\in\mathbb Z}g(h)=\frac{v}{\phi(1)^2}.
$$

All these series converge absolutely by stationarity with roots strictly inside the unit disk. For each fixed $i$, the pairs $(k,j)\in\mathbb Z\times\{0,\ldots,q-1\}$ enumerate each lag $qk+j-i$ once. This gives the first equality between covariance sums. The last equality follows from the impulse-response expansion and $\sum_{j\ge0}h_j=1/\phi(1)$.

Combining the coefficient, the powered root, and $S$ gives an identified quantity for each root:

$$
F_\lambda
=\frac{D_\lambda\lambda^q}{S(1-\lambda^q)^2}
=\frac{\lambda^2(1-\mu)^2}
{(\lambda-\mu)(1-\lambda^2)(1-\lambda\mu)}.
$$

The last equality uses $s_q(\lambda)=(1-\lambda^q)/(1-\lambda)$ and $\phi(1)=(1-\lambda)(1-\mu)$.

## A conjugate pair

Suppose $\mu=\overline\lambda$. The distinct powers form a nonreal conjugate pair, so any competitor also has conjugate roots. The number $R=\lambda\overline\lambda=|\lambda^q|^{2/q}\in(0,1)$ is identified, and

$$
(1-R)F_\lambda=\frac{(\lambda-R)^2}{(\lambda-\overline\lambda)(1-\lambda^2)}.
$$

For a fixed $R$, put $u=\operatorname{Re}\lambda$. The real part of this expression is

$$
\frac{(1-R)^2}{4(1+R-2u)}
-\frac{(1+R)^2}{4(1+R+2u)}.
$$

To verify the formula, decompose

$$
\frac{(z-R)^2}{1-z^2}
=-1+\frac{(1-R)^2}{2(1-z)}+\frac{(1+R)^2}{2(1+z)}
$$

and take half the divided difference at $\lambda,\overline\lambda$. The two denominators in the real-part formula are positive for $|u|<\sqrt R$. The first term and the negative second term are both strictly increasing functions of $u$. Hence the invariant determines $u$ and thus the autoregressive coefficients $\phi_1=2u$, $\phi_2=-R$.

## Two real roots

The two powered roots are real and distinct, which forces the competitor's roots to be real. Otherwise they would be conjugate and their real powers would coincide. For odd $q$ a real root is uniquely determined by its power.

For even $q$, the remaining alternatives are sign flips. Flipping both $\lambda$ and $\mu$ multiplies $F_\lambda$ by $-(1+\mu)^2/(1-\mu)^2$, so its nonzero value cannot stay the same. If one sign is flipped, label the unchanged root $\lambda$ and the flipped root $\mu$. Equality of $F_\lambda$ would imply

$$
(1-\mu)^2(\lambda+\mu)(1+\lambda\mu)
=(1+\mu)^2(\lambda-\mu)(1-\lambda\mu).
$$

The difference of the two sides is $2\mu(1+\mu^2)(1-\lambda)^2$, which is nonzero. Thus the root pair is unique in the real case as well.

Once the coefficients are identified, $v=S\phi(1)^2$ determines the innovation variance. This completes the AR(2) case of the conjecture.

This proof note was developed and written with OpenAI Codex.
