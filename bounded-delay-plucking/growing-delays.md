# Growing delays and the smoothing width of the q-factorial

For every fixed $0<c<1/3$, a rooted star on $n$ leaves with maximum initial delay at most $c\sqrt n$ has a unimodal plucking polynomial for all sufficiently large $n$. We obtain this from a sharp asymptotic smoothing theorem for the $q$-factorial. The threshold in the smoothing theorem concerns arbitrary nonnegative polynomial factors. The application to stars is a sufficient condition on their delays. [Delayed-star problem, §4](https://arxiv.org/pdf/2311.18059v1#page=12) · [Earlier bounded-delay argument](README.md) · [Related Mahonian local-limit work by Canfield, Janson and Zeilberger](https://arxiv.org/abs/0908.2089)

## The smoothing threshold

Let $\sigma_m^2=m(m-1)(2m+5)/72$. For a nonzero polynomial with nonnegative coefficients, its width is the difference of its largest and smallest nonzero exponents. Fix $0<\delta<2$. For all sufficiently large $m$, both of the following hold.

- Every nonnegative polynomial $H$ of width at most $(2-\delta)\sigma_m$ gives a unimodal product $H(q)[m]_q!$.
- There exists a nonnegative polynomial $H$ of width at most $(2+\delta)\sigma_m$ for which the product is not unimodal.

Since $\sigma_m\sim m^{3/2}/6$, the threshold is asymptotic to $m^{3/2}/3$.

## A local limit for the first two differences

Let $a_m(k)$ be the coefficient of $q^k$ in $[m]_q!$ divided by $m!$. This is the probability mass of a sum of independent uniform random variables on $\{0,\ldots,j-1\}$ for $1\le j\le m$. Its mean is $\mu_m=m(m-1)/4$, and its variance is $\sigma_m^2$ by summation of $(j^2-1)/12$. We extend the mass function by zero and use $\Delta a(k)=a(k)-a(k-1)$. For $d=0,1,2$ we claim

$$
\sup_{k\in\mathbb Z}\left|
\sigma_m^{d+1}\Delta^d a_m(k)
-\varphi^{(d)}\!\left(\frac{k-\mu_m}{\sigma_m}\right)
\right|\longrightarrow0,
$$

where $\varphi(x)=(2\pi)^{-1/2}e^{-x^2/2}$.

The characteristic function of the centered sum is

$$
\chi_m(\theta)=\prod_{j=1}^m\frac{\sin(j\theta/2)}{j\sin(\theta/2)}.
$$

For fixed $t$, $\chi_m(t/\sigma_m)\to e^{-t^2/2}$. For an elementary verification, expand each centered factor as $1-t^2\operatorname{Var}(X_j)/(2\sigma_m^2)$ plus a remainder bounded by a constant times $t^4m^2\operatorname{Var}(X_j)/\sigma_m^4$, where $X_j$ is the centered uniform variable. The total remainder is $O_t(m^2/\sigma_m^2)=o(1)$. The sum of the main decrements is $t^2/2$ and their maximum is $o(1)$, which gives the product limit.

We use two bounds to control inversion away from fixed $t$. For $|\theta|\le1/m$, taking a squared modulus and an independent copy $X_j'$ gives

$$
|\mathbb E e^{i\theta X_j}|^2
=\mathbb E\cos(\theta(X_j-X_j'))
\le1-\tfrac12\theta^2\operatorname{Var}(X_j).
$$

Here $1-\cos u\ge u^2/4$ for $|u|\le1$. Multiplication gives $|\chi_m(\theta)|\le e^{-\sigma_m^2\theta^2/4}$. For $1/m\le|\theta|\le4\pi/m$ and $j\ge m/2$, the argument $|j\theta/2|$ is at least $1/4$. The supremum of $|\sin u/u|$ for $|u|\ge1/4$ is less than $1$, and $\sin(\theta/2)/(\theta/2)$ tends to $1$ uniformly on this range. These factors are therefore bounded in modulus by a fixed constant less than $1$ for all large $m$. For $4\pi/m\le|\theta|\le\pi$ and $j\ge m/2$, use $|\sin(\theta/2)|\ge|\theta|/\pi$ to bound each factor by $1/2$. In both ranges the full product is exponentially small in $m$.

In Fourier inversion for $\Delta^d a_m(k)$, the multiplier is $(1-e^{i\theta})^d$. Change variables to $t=\sigma_m\theta$. The resulting integrand for $\sigma_m^{d+1}\Delta^d a_m(k)$, apart from the unit phase, converges in $L^1$ to $(-it)^d e^{-t^2/2}$. On $|\theta|\le1/m$ the dominating function is $|t|^d e^{-t^2/4}$, since $\sigma_m|1-e^{it/\sigma_m}|\le|t|$. Outside this region the extra multipliers and integration range are only polynomial in $m$, while the product is exponentially small. The inverse Fourier transform of the limit is $\varphi^{(d)}$. The $L^1$ convergence gives the claimed uniform estimate in $k$.

## Uniform unimodality below the threshold

Normalize the coefficients of $H$ to have sum one, and let $u,v$ be its extremal exponents. Put $\sigma=\sigma_m$, $\mu=\mu_m$, and let $\nu$ be the probability measure that gives each exponent $i$ its coefficient as a mass at $(i-u)/\sigma$. The normalized product coefficients are denoted by $b_k$. For $x=(k-\mu-u)/\sigma$, the local limit implies

$$
\sigma^{d+1}\Delta^d b_k=f^{(d)}(x)+o(1),\qquad
f(x)=\int\varphi(x-y)\,d\nu(y),\qquad 0\le d\le2.
$$

The error is uniform in $k$ and $H$ because it is an average of errors from the uniform local limit. The same approximation holds with $k+1$ and argument $x$ because the derivatives of $\varphi$ through order two are uniformly continuous.

Suppose the width is at most $(2-\delta)\sigma$. Give $\nu$ a new density proportional to $\varphi(x-y)$, and denote variance with respect to this probability measure by $\operatorname{Var}_x$. Differentiating the Gaussian convolution gives

$$
(\log f)''(x)=-1+\operatorname{Var}_x(y)
\le-1+(2-\delta)^2/4<0.
$$

The variance bound follows by comparing to the midpoint of the support interval. On $-1\le x\le3$, every $x-y$ is in $[-3,3]$, so $f(x)\ge\varphi(3)>0$. Consequently $f'(x)^2-f(x)f''(x)$ is bounded below by a strictly positive constant depending only on $\delta$. The identity

$$
b_k^2-b_{k-1}b_{k+1}
=(\Delta b_k)(\Delta b_{k+1})-b_k\Delta^2 b_{k+1}
$$

and the uniform approximations show that $b_k$ is positive and strictly log-concave at all indices in this window for all sufficiently large $m$.

The $q$-factorial is symmetric and unimodal, by repeated multiplication by $q$-integers. Hence each shifted kernel is nondecreasing up to its center and nonincreasing after it. The product first differences are nonnegative for $k\le\lfloor\mu\rfloor+u$ and nonpositive for $k\ge\lfloor\mu\rfloor+v+1$. All indices between these boundaries lie in the window of positive coefficients and strict log-concavity. There the successive coefficient ratios are nonincreasing, so the first differences cannot switch from negative back to positive. This proves unimodality.

## Failure above the threshold

Take $H(q)=1+q^w$ with $w=\lfloor(2+\delta/2)\sigma_m\rfloor$. In normalized coordinates, the limiting mixture has its two shifts at distance $2+\delta/2$. At the midpoint, its second derivative is $\varphi''(1+\delta/4)>0$. The local limit for $d=2$ makes the discrete second difference strictly positive at the middle of the product for all sufficiently large $m$. More precisely, at an integer center $c_m=\mu_m+w/2$ we use $b_{c_m+1}-2b_{c_m}+b_{c_m-1}$. At a half-integer center $c_m=j+1/2$ we use $b_{j+1}-2b_j+b_{j-1}$. Symmetry in the integer case gives both neighbors strictly above the middle coefficient. In the half-integer case $b_j=b_{j+1}$, and symmetry places both outside neighbors strictly above those middle coefficients. Each case contradicts unimodality.

## Application to delayed stars

Let $D$ be the maximum initial delay and $s=D-1$. After any legal sequence of $s$ plucks from a star, the remaining $m=n-s$ leaves all have delay one. Thus the polynomial is $H(q)[m]_q!$, with $H$ recording the weights of legal prefixes. The zero polynomial is unimodal, and otherwise the width of $H$ is at most $\sum_{t=1}^s(n-t)\le sn$.

If $D\le c\sqrt n$ for fixed $c<1/3$, then $m\sim n$ and $sn\le c n^{3/2}$. Since $2\sigma_m\sim n^{3/2}/3$, the width is at most $(2-\delta)\sigma_m$ for some fixed $\delta>0$ and all sufficiently large $n$. The smoothing theorem gives the asserted unimodality.

This proof note was developed with OpenAI Codex.
