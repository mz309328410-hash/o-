# Three-delay stars: a computer-assisted proof for every size

**Theorem.** For every finite plane rooted star whose initial leaf delays
belong to {1, 2, 3}, the delayed plucking polynomial is unimodal. The
zero polynomial is counted as unimodal.

This answers the three-delay **star** question raised in §4 of
[D. Ibarra, A. Landry, G. Montoya-Vega and J. H. Przytycki, *Exploring
unimodality of the plucking polynomial with delay function* (2023)](https://arxiv.org/pdf/2311.18059v1#page=12).
It does not assert unimodality for arbitrary rooted trees or for four or
more delays. In particular, Remark 3.4 of the source gives the
nonunimodal four-delay star 21412. The separate {1,2} star result is
[already formalized](https://the-omega-institute.github.io/trureturing-mdbook/Problems/ibarra-2023-star-plucking-unimodality.html).
The present proof uses analytic inequalities and exact finite
certificates, not Lean; no literature priority or independent peer review
is claimed.

## 1. Reduction and coverage of all sizes

Number the n rays from right to left. For n>=2, let S be the initially
delay-one rays and T the initially delay-at-most-two rays. Thus S is a
subset of T. The first two plucks are precisely the distinct ordered
pairs (x,y) with x in S, y in T. Their exponents are

    e(x,y) = x+y-1[x<y].

After two plucks, every surviving ray has delay one. Therefore

    Q = H A,  A = [n-2]_q!,
    H = sum_{x in S, y in T, x!=y} q^e(x,y).

This follows directly from Definition 1.7 of the source. The empty prefix
sum gives zero; n=0 has polynomial 1, and n=1 has polynomial 0 or 1.
The factorization was also independently compared with the original
deletion recursion on all 3,280 assignments for n=0,...,7
([crosscheck_definition.py](crosscheck_definition.py)).

The preceding [universal smoothing proof](effective-cutoff-three-delays.md)
covers n>=37, including an analytic estimate for m=n-2>=1000
and two exact finite checks for 35<=m<=999. The earlier
[legal-prefix certificate](legal-prefix-boundary.md) covers n=35,36.
For n<=12, we check every ordered delay assignment directly.
The new certificate below covers **every n=13,...,34**. These intervals
cover all n without gaps.

## 2. Necessary witness for nonunimodality

Write a_j for the coefficients of A extended by zero, d(j)=a_j-a_(j-1),
C=floor(deg(A)/2), and w=2n-3. The q-factorial is symmetric unimodal.
The supported exponents of H belong to [0,w].

If Q is not unimodal, there exist J<K with D_Q(J)<0<D_Q(K), where
D_Q is its first difference. The two-shift reduction in §1 of the
[universal smoothing proof](effective-cutoff-three-delays.md)
then gives supported exponents p<q such that

    C+p < J < K <= C+q,
    d(J-q)d(K-p) > d(J-p)d(K-q).                         (1)

For each candidate (p,q,J,K) satisfying (1), select any two legal
moves (i,l) and (s,t) whose exponents are p and q respectively.
They force

    F={i,s} subset S,  P={i,s,l,t} subset T.

All witnesses are enumerated, including those sharing a first or
second ray. If H actually has supported p and q, at least one such
enumerated pair belongs to it. Thus excluding all these witness classes
excludes every possible violation.

## 3. A coupled row/column lower bound

Fix the candidate and witness. Let M be any integer matrix on ordered
rays with M_xx=0, and write

    L_M(S,T) = sum_{x in S, y in T} M_xy.

At a node of a decision tree, assume F subset S subset T, P subset T,
and T subset P union U, where U is the set of still-undecided columns
and P and U are disjoint. Initially U is the complement of P. The
columns outside P union U are excluded from T. Define

    c_y = sum_{x in F} M_xy,
    r_x = sum_{y in P} M_xy + sum_{y in U} min(0,M_xy).

The contribution of forced rows is exactly sum_{y in T} c_y.
An additional row x in S minus F contributes at least r_x, since
selecting an arbitrary subset of the undecided columns cannot lower its
sum beyond taking every negative weight. Because S is a subset of T,
an optional row x cannot contribute unless column x is also selected.

For x in P minus F, the optional row contribution is at least
min(0,r_x). For x in U, there are two possibilities: if x is outside T,
its forced-row column contribution and optional-row contribution are
both zero; if x is inside T, together they are at least
c_x+min(0,r_x). Summing these independent lower bounds gives

    B_M(F,P,U) =
      sum_{y in P} c_y
      + sum_{x in P minus F} min(0,r_x)
      + sum_{x in U} min(0, c_x + min(0,r_x))
      <= L_M(S,T).                                     (2)

There is no assumption of independence of the actual rows/columns:
each row's relaxation enlarges the feasible choices, so the inequality
is safe even though the true choices are coupled. The diagonal is zero
throughout, excluding plucking a ray twice.

## 4. Three objectives and exhaustive splitting

For this J,K, use three matrices, zero on the diagonal:

    M1_xy = d(J-e(x,y)) - d(K-e(x,y)),
    M2_xy = d(J-e(x,y)),
    M3_xy = -d(K-e(x,y)).

Their actual sums are D_Q(J)-D_Q(K), D_Q(J), and -D_Q(K),
respectively. **All three must be strictly negative** in a
nonunimodal witness. If (2) is nonnegative for even one objective,
the entire node is impossible. We need not determine the exact
minimizer of any matrix.

If none of these bounds is nonnegative, split on one x in U.
One child excludes x from T (remove x from U); the other includes it
(move x from U to P). These cases partition every possible T. The
bounds remain valid for each child and every S with F subset S subset T.
Success requires both children to be excluded. If U is empty and none
of the bounds succeeds, the program reports a certificate failure, not
an alleged counterexample. No such failure occurred in the verified range.
Since each branch decreases |U| by one, the procedure terminates.
The choice of splitting order affects performance but not correctness.

## 5. Exact finite verification

[verify_three_delays.cpp](verify_three_delays.cpp) uses GMP integers,
direct polynomial convolution and direct enumeration of p,q,J,K.
It branches on the least undecided column. The independent
[crosscheck_three_delays.mjs](crosscheck_three_delays.mjs) uses JavaScript
BigInt, sliding-window convolution, relative shift enumeration followed
by translation, and a different order for splitting. Both check the
same candidate and witness counts; their node counts need not agree.

For n=0,...,12 the C++ program directly multiplies each legal prefix
polynomial by the q-factorial and checks every coefficient difference.
It visits 797,161 assignments, of which 788,894 are nonzero
(including the empty star), with no negative-to-positive sign change.
For n=13,...,34, the C++ certificate checks 182,737 candidate quadruples
and 1,372,138 ordered witness pairs, visiting 1,992,206 decision nodes;
84,346 witness pairs need branching beyond the initial node.
All were excluded. The two exact implementations give the same coverage
counts (including the 84,346 split witnesses). The JavaScript run visits
1,934,714 nodes, with at most 53 per witness; both complete successfully.

| n | Candidate quadruples | Witness pairs | C++ decision nodes |
|---:|---:|---:|---:|
| 13 | 5139 | 44823 | 64981 |
| 14 | 6560 | 58435 | 87971 |
| 15 | 7804 | 71483 | 111711 |
| 16 | 8898 | 83073 | 133333 |
| 17 | 9966 | 92348 | 148358 |
| 18 | 11056 | 101780 | 168196 |
| 19 | 11884 | 107680 | 175510 |
| 20 | 12538 | 111400 | 176252 |
| 21 | 12907 | 110498 | 171150 |
| 22 | 12928 | 104847 | 157099 |
| 23 | 12719 | 98207 | 138823 |
| 24 | 12234 | 89105 | 118613 |
| 25 | 11384 | 76249 | 96025 |
| 26 | 10480 | 64904 | 77316 |
| 27 | 9151 | 50627 | 56989 |
| 28 | 7851 | 39319 | 41791 |
| 29 | 6403 | 28037 | 28657 |
| 30 | 4855 | 17904 | 18012 |
| 31 | 3580 | 11399 | 11399 |
| 32 | 2379 | 6245 | 6245 |
| 33 | 1386 | 2826 | 2826 |
| 34 | 635 | 949 | 949 |

Run from this directory:

    g++ -O3 -std=c++17 verify_three_delays.cpp -lgmpxx -lgmp -o verify_three
    ./verify_three 0 34
    node crosscheck_three_delays.mjs 13 34
    python3 crosscheck_definition.py

The older certificates for n>=35 can be reproduced with the commands
in the two preceding notes. Their checks were replayed for this proof:
the universal cutoff at m=35, the 857 central-concavity sizes and
1,961,244 full indices, and the 197 witness checks for n=35,36 all
matched the earlier outputs. The analytic bound for m>=1000 is separate
from those finite computations.

Combining the covered intervals proves the theorem.

Developed with OpenAI ChatGPT. The proof, exact programs and results
are included for independent reproduction and review.
