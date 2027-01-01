# Three-delay stars: the boundary cases of 35 and 36 leaves

**Result (exact finite certificate).** Every plane rooted star with delays
in {1,2,3} and at least **35** leaves has a unimodal plucking polynomial,
counting zero as unimodal. This extends the [earlier cutoff of 37
leaves](effective-cutoff-three-delays.md) by using the structure of legal
prefixes rather than a universal smoothing inequality. The cases of at
most 34 leaves are not settled by this certificate; they are covered in
the [later all-sizes theorem](three-delay-theorem.md).

The original question appears in §4 of
[Ibarra–Landry–Montoya-Vega–Przytycki,
arXiv:2311.18059v1](https://arxiv.org/abs/2311.18059v1).
The prior universal smoothing counterexample with 34 q-factorial
factors is unchanged; it is not a counterexample among actual stars.

## 1. Legal witnesses for coefficient support

Number the n leaves from right to left as 0,...,n-1. Let S be those
with initial delay 1, and T those with delay at most 2. In particular
S is a subset of T. The legal two-pluck prefixes are exactly the
ordered pairs (i,l) with i in S, l in T, i != l. Their weights are

    e(i,l) = i + l - 1[l > i].

The second weight subtracts one when the first plucked leaf was to
its right. After these two plucks all remaining delays equal one.
Consequently Q = H A, with

    A = [n-2]_q!, H = sum_{i in S, l in T, i != l} q^e(i,l).

All exponents of H lie between 0 and w=2n-3. If H=0 the result is
immediate. Let a_j denote the coefficients of A, extended by zero,
d(j)=a_j-a_(j-1), and C=floor(degree(A)/2).

Suppose Q is nonunimodal. Its first differences D_Q(J), D_Q(K) are
strictly negative and strictly positive respectively for some J<K.
The two-shift reduction in §1 of the earlier note selects supported
exponents p<q such that

    C+p < J < K <= C+q,
    d(J-q)d(K-p) > d(J-p)d(K-q).

For completeness, a summand with negative first difference must have
shift p satisfying J-p>C, while a summand with positive second
difference must have shift q satisfying K-q<=C. These imply p<q.
Grouping summands of the two kinds as in the earlier proof gives the
strict determinant inequality. Thus every counterexample has a pair
in the finite list described by these constraints.

For supported p,q choose a witness pair (i,l) for p and (s,t) for q.
Because i,s must belong to S and i,s,l,t to T, the following set of
moves is forced to be legal:

    F = {(x,y): x in {i,s}, y in {i,s,l,t}, x != y}.

This can impose more than the two witnessed moves themselves.

## 2. Bound the difference of differences

For fixed J,K set W(e)=d(J-e)-d(K-e). A counterexample requires

    D_Q(J)-D_Q(K) = sum_{legal (x,y)} W(e(x,y)) < 0.

A lower bound for this expression is obtained by summing **all**
negative-weight distinct-leaf moves (whether or not they are legal),
plus the nonnegative-weight forced moves in F. This only introduces
extra negative terms and omits some nonnegative terms; forced negative
moves are already included and must not be counted twice.

Therefore it suffices to show that this lower bound is nonnegative
for every candidate (p,q,J,K) and every pair of witnesses for p,q.
For n=35 and 36 all of the bounds are strictly positive.

## 3. Exact computation

[verify_legal_prefix.py](verify_legal_prefix.py) computes all integer
coefficients by direct polynomial convolution. It first tests relative
shifts h=q-p and indices j=J-p, k=K-p, then translates by every
p from 0 through w-h. For each candidate it enumerates all ordered
distinct-leaf witnesses and calculates the bound above. No assumption
about a particular delay assignment enters the enumeration.

| Leaves | Candidate quadruples | Witness checks | Bad shift gaps | Minimum bound |
|---:|---:|---:|:---|---:|
| 35 | 182 | 184 | 66, 67 | 203165381034380175668210234908967 |
| 36 | 13 | 13 | 69 | 11747876205047551336419170111706387 |

Reproduce from this directory with Python 3 (standard library only):

    python3 verify_legal_prefix.py

All comparisons, coefficients, and minima use unbounded integers. The
finite enumeration is exhaustive for these boundary sizes, not random
sampling of delay assignments. Together with the earlier theorem for
n>=37 this proves the asserted cutoff n>=35. We make no claim of full
resolution, proof formalization in Lean, or literature priority.

Developed with OpenAI ChatGPT; the certificate and its logic are
included for independent reproduction.
