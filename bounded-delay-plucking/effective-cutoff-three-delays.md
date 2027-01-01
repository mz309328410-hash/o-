# Effective cutoff for the delayed-star question with delays 1, 2, 3

**Result (proof plus exact finite verification).** Every plane rooted star with
at least 37 leaves and initial delays in {1, 2, 3} has a unimodal plucking
polynomial (including zero under the convention of the earlier note).
The [subsequent legal-prefix certificate](legal-prefix-boundary.md) covers
35 and 36 leaves as well, without changing the sharp universal cutoff here.
The [later all-sizes theorem](three-delay-theorem.md) completes the remaining
star cases. In fact, we establish a
sharp cutoff for an auxiliary universal smoothing question: for every integer
m >= 35, multiplication by the q-factorial [m]_q! makes every nonnegative
polynomial of support width at most 2m+1 unimodal. At m=34 this auxiliary
statement fails, even for H=1+q^69. That H is not claimed to be a legal
delayed-star prefix.

This makes the asymptotic result in [README](README.md) and
[growing-delays.md](growing-delays.md) effective in the case of three delays.
The source question is in §4 of
[Ibarra–Landry–Montoya-Vega–Przytycki, arXiv:2311.18059v1](https://arxiv.org/pdf/2311.18059v1#page=12).
The {1,2} case is separate; see also the
[formalization of that case](https://the-omega-institute.github.io/trureturing-mdbook/Problems/ibarra-2023-star-plucking-unimodality.html).
We make no claim of an independently formalized proof or literature priority.

## 1. Reduction to two shifts

Let A(q) be nonzero with nonnegative unimodal coefficients a_j, extended by
zero to all integer indices, and put d_j=a_j-a_(j-1).
A finite nonnegative sequence is unimodal exactly when its first differences
never have a strict negative value followed by a strict positive value.

Suppose B=HA is not unimodal, where H has nonnegative coefficients h_i
and width at most w. For some j<k, the first differences of B are strictly
negative at j and strictly positive at k. Its difference pair is the sum of
h_i(d_(j-i), d_(k-i)) over i.

No column (d_(j-i), d_(k-i)) can have negative first entry and positive
second entry, by unimodality of A. Thus the columns with negative first
entry have the form (-a,-b), a>0 and b>=0; the columns with positive second
entry have the form (c,d), c>=0 and d>0. All remaining columns have first
entry nonnegative and second entry nonpositive. Discard those remaining
columns, which can only strengthen the strict inequalities. Write the two
weighted sums as (-P,-Q) and (R,S). Then P>R>=0 and S>Q>=0, so PS>QR.
Expanding the product difference shows that for some individual pair of
columns, ad>bc. They both have positive h_i. Choose positive weights
x,y with c/a < x/y < d/b (the upper bound is infinity if b=0).
The sum x(-a,-b)+y(c,d) is strictly negative in the first entry and
strictly positive in the second entry. This gives a non-unimodal product
with a factor supported on just two exponents, separated by at most w.

Consequently the universal smoothing property at width w holds if and
only if all factors x+yq^h with x,y>=0 and 1<=h<=w give unimodal products.
A monomial factor poses no problem.

For symmetric unimodal A of degree L and center mu=L/2, the ambiguous
first differences of (x+yq^h)A are only at
floor(mu)+1 <= j <= floor(mu)+h. Outside this interval both shifted
differences have the same weak sign (nonnegative before, nonpositive after).
Inside it the difference equals:

    -x N_j + y D_j,
    N_j = a_(j-1)-a_j >= 0,
    D_j = a_(j-h)-a_(j-h-1) >= 0.

The first difference can go from negative to positive for some positive
x,y if and only if N_j/D_j strictly decreases between two indices.
Ignore (0,0) pairs; when only D_j=0, use +infinity. Therefore exact
cross multiplication between successive nonzero pairs suffices. This
criterion includes zero plateaus: an intervening (0,0) is not a sign change.

## 2. Central concavity implies universal smoothing

Write A=[m]_q!, L=m(m-1)/2 and mu=L/2. It is symmetric and unimodal:
multiplying any nonnegative unimodal sequence by a q-integer preserves
unimodality because the new first differences are a_j-a_(j-r) for a window
of length r; they have a single weak sign transition.

Suppose

    a_(k+1)-2a_k+a_(k-1) < 0    whenever |k-mu| <= 2m+2.      (C_m)

For H supported in [u,v], v-u<=2m+1, the first differences of HA are
nonnegative at indices <= floor(mu)+u and nonpositive at indices
>= floor(mu)+v+1. At every integer k between floor(mu)+u and
floor(mu)+v inclusive, and every i in the support of H,
|k-i-mu| <= v-u+1/2 <= 2m+2. The centered second differences of
HA at these k are nonnegative weighted sums of the corresponding
strictly negative differences of A. If H is nonzero they are strictly
negative. Thus the first differences of HA decrease through the entire
possible transition interval and cannot go from negative to positive.

## 3. An effective analytic bound for (C_m), m >= 1000

Normalize the coefficients by m!, so a_k/m! is the law of the sum of
independent uniforms on {0,...,j-1}, 1<=j<=m. Its mean and variance are

    mu = m(m-1)/4,
    sigma^2 = m(m-1)(2m+5)/72.

In particular m^(3/2)/6 <= sigma <= m^(3/2)/4 for m>=2. Its centered
characteristic function is real and even:

    chi(theta) = product_(j=1)^m sin(j theta/2)/(j sin(theta/2)).

The Fourier inversion formula for the centered second difference of the
normalized mass at k is -1/pi times

    I = integral_0^pi 4 sin^2(theta/2) chi(theta)
                       cos((k-mu)theta) dtheta.

Fix |k-mu|<=2m+2 and m>=1000. We prove I>0 using three explicit tail
bounds. Set theta_0=2/(3m) and t=sigma*theta.

**Positive part.** For 0<=theta<=theta_0, all factors of chi are
nonnegative (j theta/2<=1/3) and the cosine is nonnegative
((2m+2)theta_0<pi/2). Also 1/sigma<=theta_0. On 0<=theta<=1/sigma,
we have 4 sin^2(theta/2)>=(3/4)theta^2, cos((k-mu)theta)>=3/4,
and chi(theta)>=1-sigma^2 theta^2/2. The sine bound follows from
sin z>=z-z^3/6 for 0<=z<=1/2; the cosine inequalities follow from
cos z>=1-z^2/2 and sigma>=m^(3/2)/6. The latter chi bound follows
by applying the same cosine inequality to the centered sum. Therefore

    sigma^3 * integral_0^theta_0 (...) dtheta
       >= (9/16) integral_0^1 t^2(1-t^2/2) dt = 21/160.

**Tail 1: theta_0<=theta<=2/m.** For each centered uniform variable X_j
and independent copy X'_j, |theta(X_j-X'_j)|<=2. The alternating Taylor
bound gives 1-cos z>=z^2/3 for |z|<=2. Hence

    |E exp(i theta X_j)|^2
      = E cos(theta(X_j-X'_j))
      <= 1 - (2/3) Var(X_j) theta^2.

Taking square roots, using 1-x<=exp(-x), and multiplying gives
|chi(theta)|<=exp(-sigma^2 theta^2/3). Also
4 sin^2(theta/2)<=theta^2. After multiplication by sigma^3, the
absolute tail is at most

    integral_A^infty t^2 exp(-t^2/3) dt
      <= (3A/2 + 9/(4A)) exp(-A^2/3),

where A=sigma theta_0 >= sqrt(m)/9 > 7/2. The inequality is one
integration by parts followed by bounding the Gaussian tail by
integral_A^infty (t/A) exp(-t^2/3) dt. At A=7/2 the bound is less
than 0.100 (and the integral decreases with A).

**Tail 2: 2/m<=theta<=4pi/m.** For j>=m/2, u=j theta/2>=1/2.
For u in [1/2,pi], sin(u)/u decreases; for u>=pi its absolute value
is at most 1/pi. Thus |sin u/u|<=sin(1/2)/(1/2)<0.959, using the
Taylor upper bound 1-1/24+1/1920. The denominator
sin(theta/2)/(theta/2)>=1-(2pi/m)^2/6>=0.999. The ratio of the two
is <0.96. There are at least m/2 such factors, so
|chi(theta)|<=0.96^(m/2)<=exp(-m/50).
The remaining factors are characteristic functions, of modulus at most
one. Using the same theta^2 bound on the multiplier, the scaled tail is
at most

    ((4pi)^3/3) (sigma/m)^3 exp(-m/50)
      <= ((4pi)^3/3) (sqrt(m)/4)^3 exp(-m/50) < 0.001.

The right side decreases for m>=1000 and is less than 0.000674 at 1000.

**Tail 3: 4pi/m<=theta<=pi.** Here sin(theta/2)>=theta/pi,
so for j>=m/2 each factor is bounded by pi/(j theta)<=1/2.
With multiplier at most 4 the scaled tail is bounded by

    4pi sigma^3 2^(-m/2) <= 4pi m^(9/2) 2^(-m/2)/64 < 0.001.

Again the bound decreases for m>=1000. The elementary numerical
inequalities above have considerable slack; see the explicit expressions.
The sum of all three tails is less than 0.102, whereas the positive
part is at least 21/160=0.13125. Therefore I>0 and (C_m) holds for
every m>=1000. This step does not rely on a floating-point calculation
of any Mahonian coefficient.

## 4. Finite certificates and sharpness

The remaining finite ranges are covered by two independent exact methods:

* For m=143,...,999, [verify_central_concavity.cpp](verify_central_concavity.cpp)
  computes the q-factorial coefficients with arbitrary-precision GMP
  integers, storing half by symmetry, using the sliding-window recurrence
  A_m(k)=A_m(k-1)+A_(m-1)(k)-A_(m-1)(k-m).
  It checks (C_m) at every relevant index, directly or by reflection.
  The run returned no failures in 857 sizes and 1,961,244 full indices.
  The central-concavity condition still fails at m=142.
* For m=35,...,142, [verify_two_shift.cpp](verify_two_shift.cpp) uses
  the full coefficient vector and checks the exact ratio criterion in §1
  for every shift h=1,...,2m+1. The last failing size in the complete
  scan from m=2 was 34. The reported 1,932,674 adjacent nonzero ratio
  comparisons include the earlier failing sizes (the loop stops at the
  first bad shift at those sizes).
* [crosscheck_two_shift.py](crosscheck_two_shift.py) independently forms
  coefficients by direct polynomial convolution, then checks all ordered
  pairs of ratios (not only adjacent) for m=32,...,45. It agrees with the
  pass/fail boundary. At m=34 the only failing shift is 69. The symmetric
  product (1+q^69)[34]_q! has center 315 and both adjacent coefficients
  exceed the center by exactly 3844588507799827389006184706915. Thus
  the universal property really fails at m=34 and the eventual cutoff
  m=35 cannot be lowered.

Reproduction (C++17, development headers for GMP, Python 3; no external
data needed):

    g++ -O3 -std=c++17 verify_central_concavity.cpp -lgmpxx -lgmp -o verify
    ./verify 999
    g++ -O3 -std=c++17 verify_two_shift.cpp -lgmpxx -lgmp -o verify_two
    ./verify_two 142
    python crosscheck_two_shift.py

The central test took about 27 seconds in the development environment.
The two finite checks are exact integer computations, not a sample or
an appeal to a numerical limit. The proof is computer-assisted in
the finite range, not a Lean certificate.

## 5. Application to the source question

On a star with n leaves and delays in {1,2,3}, a legal first-two-pluck
prefix leaves n-2 leaves all at delay one. (If there is no such prefix
the polynomial is zero.) Each pair of plucks contributes a monomial of
degree between 0 and (n-1)+(n-2)=2n-3. Therefore

    Q(q) = H(q) [n-2]_q!,     width(H) <= 2n-3 = 2(n-2)+1,

and H has nonnegative coefficients. Set m=n-2. Sections 1–4 prove
unimodality whenever n>=37. The cases n<=36 require a different argument or further exact
verification, since the auxiliary counterexample at m=34 does not
establish a star counterexample. The subsequent legal-prefix certificate
covers n=35 and n=36; the [later all-sizes theorem](three-delay-theorem.md)
settles n<=34 without lowering the universal smoothing cutoff.

Developed with OpenAI Codex/ChatGPT. Results, algorithms and limitations
are recorded to support independent reproduction.
