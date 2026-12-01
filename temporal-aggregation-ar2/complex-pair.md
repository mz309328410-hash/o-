# Identification of AR(3) and models with one nonreal root pair

This note proves the AR(3) case of Mlikota's Conjecture 2 for every block size. For a general order $p$, it also proves identification when exactly one pair of dynamic roots is nonreal and any of these conditions holds.

- The block size $q$ is odd.
- The order is $p=4$.
- The order is $p\ge6$.
- The order is $p\ge4$ and the block size has $q\equiv2\pmod4$.

As in the source, the autoregression is stationary and Gaussian with positive innovation variance, the dynamic roots $\lambda_i$ are nonzero and strictly inside the unit circle, and their $q$-th powers are pairwise distinct. Competitors have order at most $p$. The earlier repository notes treat AR(2), arbitrary order with all roots real, and some cases with a nonreal root pair. [Mlikota, Conjecture 2 and Propositions 6–7](https://arxiv.org/pdf/2608.13224v2) · [GitHub issue #7942](https://github.com/google-deepmind/formal-conjectures/issues/7942) · [Block-size transfer and earlier cases](higher-order.md)

## An interpolation identity for the covariance invariants

Write $\phi(z)=\prod_i(1-\lambda_i z)$ and $S=v/\phi(1)^2$, where $v$ is the innovation variance. Let $C_i$ be the coefficient of $\lambda_i^h$ in the covariance at latent lag $h\ge0$. With the notation of the previous note, the observed law identifies the pairs $(\lambda_i^q,F_i)$, where

$$
F_i=\frac{J_i}{S}=\frac{C_i\lambda_i}{S(1-\lambda_i)^2}
=\frac{\lambda_i^p\prod_{j\ne i}(1-\lambda_j)^2}
{\prod_{j\ne i}(\lambda_i-\lambda_j)\prod_j(1-\lambda_i\lambda_j)}.
$$

It also identifies $S$. Set $t(z)=z^{-1}+z$ and $T(z)=z^{-1}-z$. A direct cancellation gives

$$
F_i T(\lambda_i)=\prod_{j\ne i}
\frac{2-t(\lambda_j)}{t(\lambda_i)-t(\lambda_j)}.
$$

Indeed, $2-t(\lambda_j)=-(1-\lambda_j)^2/\lambda_j$, and $t(\lambda_i)-t(\lambda_j)=-(\lambda_i-\lambda_j)(1-\lambda_i\lambda_j)/(\lambda_i\lambda_j)$. The nodes $t(\lambda_i)$ are distinct by the same formula and stability. By Lagrange interpolation evaluated at $2$,

$$
\sum_i F_i T(\lambda_i) H(t(\lambda_i))=H(2)
\qquad (\deg H<p).
$$

In particular, for $0\le j<p$ the choice $H(x)=x^j$ gives moment $2^j$.

## A circle lemma

Fix $F=U+iV\ne0$ and a radius $0<r<1$. Suppose two nonreal numbers $z,z'$ on the circle of radius $r$ give the same real parts $\operatorname{Re}(F T(z)t(z)^j)$ for $j=0,1$. If $V=0$ these observations determine $\operatorname{Re}z$. If $V\ne0$, they determine $z$ up to a possible exceptional choice $z'=-z$ in which the $j=0$ real part is zero. Equality for $j=2$ rules out that exceptional choice.

To prove this, write $z=r(c+i s)$ with $c^2+s^2=1$ and set $A=r^{-1}-r$, $B=r^{-1}+r$. Then $T(z)=Ac-iBs$ and $t(z)=Bc-iAs$. The first two real parts are

$$
UA c+VB s,\qquad
UAB(c^2-s^2)+V(A^2+B^2)cs.
$$

For $V=0$ the first expression determines $c$. For $V\ne0$, the first is the projection onto $L=(UA,VB)$. Two different circle points with the same projection are reflections across the span of $L$. If this projection is nonzero, equality of the quadratic expression at those two points would force its cross term in the orthogonal directions $L,L^\perp=(-VB,UA)$ to vanish. The bilinear coefficient in those directions is

$$
\frac V2\bigl[U^2 A^2(A^2-3B^2)-V^2 B^2(A^2+B^2)\bigr],
$$

which is nonzero for $V\ne0$ and $0<A<B$. Thus two distinct points can only have zero projection, in which case they are antipodal.

If $z'=-z$ and $\operatorname{Re}(F T(z))=0$, then $F T(z)$ is purely imaginary and nonzero. Equality of the $j=2$ values at the antipodal points would force both values to vanish because $T$ and $t$ are odd. Since $\operatorname{Im}t(z)\ne0$, this implies $\operatorname{Re}t(z)=0$. But then $c=0$, and the first expression is $VBs\ne0$. This contradiction proves the lemma.

## AR(3) and odd block sizes

Suppose there is exactly one nonreal pair $\lambda,\overline\lambda$. Its identified powered roots are nonreal and conjugate. In fact a real power of a nonreal root would coincide with the conjugate power, contrary to distinctness. Its modulus is also identified.

For odd $q$ all real roots are determined by their powers. For AR(3) there is only one real root $a$, and its sign can be recovered even for even $q$. The interpolation weight $F_a T(a)$ equals

$$
\frac{|2-t(\lambda)|^2}{|t(a)-t(\lambda)|^2}>0.
$$

Since $T(a)=(1-a^2)/a$, the sign of $F_a$ is the sign of $a$. Its magnitude is the positive $q$-th root of $|a^q|$. This identifies $a$ for every $q$.

In either case the real roots make known contributions to the moments for $j=0,1,2$, provided $p\ge3$. Subtract them. The conjugate pair contributes twice $\operatorname{Re}(F_\lambda T(\lambda)t(\lambda)^j)$, with $F_\lambda$ attached to the observed power $\lambda^q$. The circle lemma fixes $\lambda$ if $F_\lambda$ is nonreal, and otherwise fixes its real part and modulus, which suffice for the unordered conjugate pair. The root multiset is therefore identified. The innovation variance is $S\phi(1)^2$.

Together with the all-real case this proves identification for every AR(3) under the stated assumptions. For $p=2$, the previous note gives identification directly. [AR(2) proof](README.md)

## Even block sizes

For even $q$, every real root's square is identified. Use the identities $T(z^2)=T(z)t(z)$ and $t(z^2)=t(z)^2-2$. The interpolation identity applied to $H(x)=x(x^2-2)^j$ gives

$$
\sum_i F_i T(\lambda_i^2)t(\lambda_i^2)^j=2^{j+1}
\qquad (2j+1<p).
$$

All terms from real roots are determined. If there is only one nonreal pair, the remaining terms are twice the circle-lemma expressions for $z=\lambda^2$ and $F=F_\lambda$. This $z$ is nonreal because otherwise $(\lambda^2)^{q/2}$ would be real. For $p\ge6$ there are three moments, so the lemma identifies the squared pair while retaining its $F$ labels. If $F_\lambda$ is real, the two labels are identical and the unordered pair suffices. For $p\ge4$ the first two moments are available. The only extra possibility with nonreal $F_\lambda$ is $z\mapsto-z$. It changes the observed power $z^{q/2}$ when $q/2$ is odd, so it is excluded for $q\equiv2\pmod4$.

In each of these cases all squared roots and their $J_i=S F_i$ labels are determined. The distinct original powered roots ensure that the squares are distinct. By the block-size transfer formula this reconstructs the two-period block-sum law. Proposition 7(ii) of the source then identifies the parameters. [Block-size transfer](higher-order.md#changing-the-block-size)

## Order four

Only the case $q\equiv0\pmod4$ remains for order four with one nonreal pair. Denote the two real roots by $a,b$ with $|a|>|b|$. Their absolute values are distinct because $q$ is even. Since $|t(a)|<|t(b)|$ and $|t(b)|>2$, the interpolation weight

$$
F_a T(a)=\frac{2-t(b)}{t(a)-t(b)}
\frac{|2-t(\lambda)|^2}{|t(a)-t(\lambda)|^2}
$$

is positive. This identifies the sign of $a$ from $F_a$. The only real-root ambiguity is the sign of $b$.

The squared-pair argument from the previous section leaves one possibility. If $F=F_\lambda$ is nonreal, a competing complex root $\mu$ attached to the same powered root might have $\mu^2=-\lambda^2$. In that case $\mu=\pm i\lambda$ and the zeroth squared-root moment of the pair vanishes. Thus for some real $d\ne0$,

$$
F T(\lambda)t(\lambda)=i d,\qquad
F T(\mu)t(\mu)=-i d.
$$

For $j=0,2$, write $\Delta_j$ for the true minus candidate value of $\operatorname{Re}(F T(z)t(z)^j)$ for the complex root. Put $x=\operatorname{Im}t(\lambda)$ and $y=\operatorname{Im}t(\mu)$. With the same $A,B$ as in the circle lemma for $r=|\lambda|$, we have $x^2+y^2=A^2$ and

$$
\begin{aligned}
\Delta_2&=-d(x+y),\\
\Delta_0
&=d\left(\frac{x}{|t(\lambda)|^2}+\frac{y}{|t(\mu)|^2}\right)
=\frac{d(x+y)(B^2-4xy/A^2)}
{|t(\lambda)|^2|t(\mu)|^2}.
\end{aligned}
$$

For the last equality, use $B^2-A^2=4$ and $|t(\lambda)|^2=B^2-4x^2/A^2$, with the corresponding formula for $\mu$. Since $|xy|\le A^2/2$ and $B^2>4$, the two differences are either both zero or have opposite signs.

If the sign of $b$ is flipped, the real contribution to the original moments for $j=0,2$ changes by twice $F_b T(b)$ and twice $F_b T(b)t(b)^2$, respectively. These are nonzero and have the same sign. The unchanged root $a$ contributes no difference. The complex-pair differences $2\Delta_0,2\Delta_2$ cannot cancel the changes, contradicting the interpolation identities. If the sign of $b$ stays fixed, all real-root contributions to the first three original moments stay fixed. The circle lemma at $\lambda$ then identifies that root directly. Both cases exclude the antipodal square, completing the order-four result when there is one nonreal pair.

## Several nonreal pairs

For completeness, the interpolation identities also yield sufficient conditions when there are $k$ nonreal conjugate pairs. Under the same assumptions, identification holds if $q$ is odd and $p\ge4k$, or if $q$ is even and $p\ge8k$.

For odd $q$, the real roots and their weights are determined. Compare two observationally equivalent models and subtract the real-root terms in the original identity. In each model the remaining $p$ moments are those of a finite weighted set on the $2k$ nonreal nodes $t(\lambda_i)$, with respective weights $F_iT(\lambda_i)$. The difference is supported on at most $4k$ distinct nodes. The first $p$ moments of the difference vanish. If $p\ge4k$, a Lagrange interpolation polynomial that is $1$ at one support node and $0$ at all others shows that its weight is zero. Thus the two weighted sets are equal. Each original weight is nonzero, and $t$ is injective on nonzero points inside the unit disk, so the nonreal root sets must agree.

For even $q$, use the squared-root moments instead. Real squares and their weights are determined, and each model has at most $2k$ nonreal squared-root nodes. There are $\lfloor p/2\rfloor$ moments. If $p\ge8k$, the same interpolation argument identifies the weighted set of the nonreal squared-root nodes. For each recovered squared root $z$, its observed powered root is $z^{q/2}$. Distinctness of the observed powers identifies the label $F_i$ with each $z$. Together with the real squares, this reconstructs the two-period block-sum law and gives identification by Proposition 7(ii).

This proof note was developed with OpenAI Codex.
