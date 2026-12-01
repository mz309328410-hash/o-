# Stable matching on periodic Moore grids

For every fixed radius $r\ge2$, the probability of a stable matching on the one-dimensional ring is $\Theta(q^n)$ for a single $q\in(0,1)$, including both parities of $n$. In dimension $d\ge2$, the same argument gives $\log P_L=L^d\log q+O(L^{d-1})$ for the torus of side length $L$.

For the radius-two ring, a separate computation gives an algebraic equation and a certified interval for $q$. [The radius-two constant](range-two-constant.md)

Mertens asks for $\Theta(q^n)$ in Conjecture 3, where $n$ is the number of vertices. GitHub issue #7849 isolates the case $d=1,r=2$, which already has a Lean proof using padded concatenation and cyclic closure. The slab construction below works for arbitrary radii and dimensions, and gives the constant-factor result in dimension one. The higher-dimensional estimate has a surface-order error in the logarithm. [Mertens, §3.2, Conjecture 3](https://arxiv.org/pdf/cond-mat/0509221v2#page=7) · [GitHub issue #7849](https://github.com/google-deepmind/formal-conjectures/issues/7849) · [Existing Lean proof for $d=1,r=2$](https://github.com/the-omega-institute/trureturing/pull/29747)

## Statement

Fix integers $d,r\ge1$ with $d\ge2$ or $r\ge2$. On $\mathbb Z^d$, or on a product in which some coordinates are cyclic of length greater than $2r$, the acceptable neighbors of a vertex are obtained by adding offsets in

$$
S=\{-r,\ldots,r\}^d\setminus\{0\}.
$$

A preference at a vertex is a strict ordering of $S$. An acceptable neighbor is preferred to being single. A matching is stable if there is no acceptable pair outside the matching in which both endpoints would prefer to be paired with each other. On $(\mathbb Z/L\mathbb Z)^d$, each vertex independently draws a uniform preference. Write $P_L$ for the probability that the profile admits a stable matching. Set $\Delta=|S|=(2r+1)^d-1$, $K=\Delta!$, and $D=4r+2$.

There is a constant $\gamma\in[0,\log K)$ such that, with $q=e^\gamma/K$, for every $L>D$,

$$
q^{L^d}\exp\!\left(-\gamma\bigl[L^d-(L-D)^d\bigr]\right)
\ \le\ P_L\ \le\
q^{L^d}\exp\!\left(\gamma\bigl[(L+D)^d-L^d\bigr]\right).
$$

In particular, for $d=1$ the multiplicative factors on both sides are constants independent of $L$.

## Completing a slab

Consider a product $\mathbb Z\times T$, where each coordinate factor of $T$ is either infinite or cyclic of length greater than $2r$. Let $I$ be a nonempty finite interval in the first coordinate. Start from any profile on this product with a stable matching. Keep every preference on $I\times T$ and every matching edge that touches it. A kept edge with an endpoint outside the slab reaches at most $r$ layers beyond it.

Add $h=r+1$ layers on each side. Call a new vertex reserved if it is already paired to a vertex of the slab. On each side and in each column indexed by $t\in T$, list the free new vertices in increasing distance from the slab and pair successive entries. Two successive entries are separated by at most $r$ layers. A gap can cross reserved vertices only within the first $r$ layers, and layer $r+1$ is always free. If the list has odd length, its last vertex lies on the outermost layer and is left over.

On each outermost layer, take a maximal matching among the leftover vertices using same-layer edges. Such a matching exists even on an infinite layer, by enumerating the edges and adding each edge whose endpoints are still free. The remaining single vertices on that layer form an independent set. Give every matched new vertex a preference with its partner first, including reserved vertices whose partners are in the slab. Give each single new vertex any preference.

This completes the slab with no blocking edge within the enlarged block. A matched new vertex rejects any proposed change. A single new vertex is more than $r$ layers from the original slab, and any two single new vertices either lie on the same layer and are nonadjacent or lie on opposite outer layers more than $r$ apart. Two vertices of the original slab keep their preferences and partners, so the original stability applies to their pair.

Two such completed blocks can be joined along the first coordinate using $2r$ intervening layers. In those layers, pair successive layers within each column and give every vertex its partner as its first choice. There is no edge directly between the two completed blocks. Infinite tails can be filled by the same pairing. A single completed block can also be closed into a cycle in this coordinate using the same $2r$ intervening layers. The resulting cyclic length is $|I|+2h+2r=|I|+D$. Along either join, edges to the intervening layers cannot block. This construction leaves the full offset preferences on all original slabs intact.

## Counting extendible preferences

Let $B_L$ count the preference patterns on the labelled cube $\{0,\ldots,L-1\}^d$ that extend to a profile on $\mathbb Z^d$ with a stable matching. Each pattern is counted once. In particular $1\le B_L\le K^{L^d}$, since pairing adjacent vertices along the first coordinate and making the partners each other's first choices gives an infinite stable profile.

First, $\gamma=\lim_{L\to\infty}L^{-d}\log B_L$ exists and equals $\inf_{\ell\ge1}\ell^{-d}\log B_\ell$. To see this, fix $\ell$, tile the large cube with $\lfloor L/\ell\rfloor^d$ disjoint cubes of side $\ell$, and allow arbitrary preferences on the uncovered sites. A restriction of an extendible pattern is extendible, so with $t=\lfloor L/\ell\rfloor^d$,

$$
B_L\le B_\ell^{\,t} K^{L^d-t\ell^d}.
$$

The upper limit of $L^{-d}\log B_L$ is at most $\ell^{-d}\log B_\ell$ for every $\ell$. The lower limit is at least the infimum of those quantities.

Next, fix $\ell$ and $m\ge1$. Place $m^d$ cubes of side $\ell$ with their lower corners in

$$
\{0,\ell+D,\ldots,(m-1)(\ell+D)\}^d.
$$

Every choice of an extendible preference pattern for each cube occurs in a single extendible profile on $\mathbb Z^d$. Choose an infinite witness for each prescribed pattern. Along the first coordinate, join the witnesses for cubes with the same other coordinates, preserving whole slabs of width $\ell$. The distance between the prescribed slabs leaves room for both sets of $h$ added layers and the $2r$ intervening layers. This produces one infinite witness for each row of prescribed cubes. Along the second coordinate, join such witnesses in the same way. At this step each retained slab contains all the prescribed cubes already joined in the first coordinate. Induction over the coordinates combines all $m^d$ patterns.

The resulting large-cube restrictions distinguish all choices on the prescribed cubes. Thus $B_{m(\ell+D)}\ge B_\ell^{m^d}$. Taking $m\to\infty$ and using the limit just proved gives

$$
\gamma\ell^d\ \le\ \log B_\ell\ \le\ \gamma(\ell+D)^d
\qquad(\ell\ge1).
$$

## Comparing cubes and tori

Write $T_L=K^{L^d}P_L$ for the number of successful labelled torus profiles. For $L>2r$, a stable torus profile lifts periodically, together with its matching, to the integer lattice. Each acceptable torus pair has a unique offset, so the matching lifts consistently. Any blocking pair in the lift would project to a blocking pair on the torus. It follows that $T_L\le B_L$.

Conversely, suppose $L>D$ and choose an infinite witness for a pattern in the cube of side $L-D$. Use the slab completion and cyclic closure in the first coordinate, keeping a slab of width $L-D$. The witness now lives on a product with one cyclic coordinate of length $L$. Repeat this construction along each of the other coordinates. Each closure preserves all prescribed preferences of the cube and the already closed coordinates retain their cyclic lengths. The final torus profile admits a stable matching and contains the prescribed pattern at fixed labelled locations. Therefore $B_{L-D}\le T_L$. Using the bounds on $\log B_\ell$ and dividing by $K^{L^d}$ gives the claimed inequality.

## Strict exponential decay

For $r\ge2$, three consecutive vertices along the first coordinate form an acceptable triangle. For $r=1,d\ge2$, use the vertices $0,e_1,e_2$. In either case, three such vertices can be placed in a cube of side three. Orient the triangle cyclically and require each of its vertices to rank its successor first and its predecessor second. If no pair inside the triangle is matched, its vertices prefer their triangle neighbors to their partners or to being single. If one pair inside the triangle is matched, the vertex that has its predecessor as partner prefers the third vertex, and the third vertex prefers it to any partner outside the triangle. Both cases produce a blocking pair. This is the exclusive triangle obstruction from Mertens's paper. [Mertens, equation (14)](https://arxiv.org/pdf/cond-mat/0509221v2#page=7)

For the fixed orientation, this event has probability $\tau=[\Delta(\Delta-1)]^{-3}>0$. Taking one triangle in each of $\lfloor L/3\rfloor^d$ disjoint cubes gives independent obstructions. Every extendible pattern avoids all of them, hence

$$
\frac{B_L}{K^{L^d}}
\le (1-\tau)^{\lfloor L/3\rfloor^d}.
$$

Taking $L^d$-th roots shows $q\le(1-\tau)^{1/3^d}<1$. Also $B_L\ge1$ gives $q\ge1/K>0$.

This proof note was developed and written with OpenAI Codex.
