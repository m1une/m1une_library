---
title: Formal Power Series All
documentation_of: ../../../math/fps/all.hpp
---

## Overview

`math/fps/all.hpp` includes every formal power series header in this directory.

## Choosing a Convolution

For ordinary polynomial multiplication, coefficient $k$ sums the products
with $i+j=k$. For nonempty inputs of lengths $A$ and $B$, let $R=A+B-1$
and let $L$ be the smallest power of two at least $R$.

| Desired result | Use | Check before calling |
| --- | --- | --- |
| Coefficients modulo a prime, e.g. $998244353$ or $10^9+7$ | [`convolution`](https://m1une.github.io/m1une_library/math/fps/convolution.hpp) | Use modular integers. The modulus and $L$ determine the algorithm. |
| Both inputs can depend on earlier product coefficients | [`RelaxedConvolution`](https://m1une.github.io/m1une_library/math/fps/relaxed_convolution.hpp) | Push one pair per degree. The first $N$ outputs take $O(N\log^2(N+1))$ time. |
| One input is fixed and the other arrives online | [`SemiRelaxedConvolution`](https://m1une.github.io/m1une_library/math/fps/semi_relaxed_convolution.hpp) | Construct with the fixed kernel, then push one coefficient at a time. |
| Dot product with every complete window | [`middle_product`](https://m1une.github.io/m1une_library/math/fps/middle_product.hpp) | Supply the kernel in its original order. |
| Product with weights $\binom{k}{i}$ for each pair $i+j=k$ | [`binomial_convolution`](https://m1une.github.io/m1une_library/math/fps/exponential_generating_function.hpp) | The output length must be at most the prime modulus. |
| Product of many polynomials, optionally through degree $D$ | [`product_of_polynomials`](https://m1une.github.io/m1une_library/math/fps/product_of_polynomials.hpp) | The degree bound is inclusive. |
| Exact signed integer coefficients | [`convolution_ll`](https://m1une.github.io/m1une_library/math/fps/convolution_ll.hpp) | Every output must fit in `long long` and $L\le 2^{24}$. |
| Approximate real or complex coefficients | [`convolution_fft`](https://m1une.github.io/m1une_library/math/fps/floating_point_convolution.hpp) | Choose `float`, `double`, `long double` or the corresponding `std::complex` type. |
| Integer coefficients obtained by rounding an FFT | [`convolution_round`](https://m1une.github.io/m1une_library/math/fps/floating_point_convolution.hpp) | Every output must fit the input type and the absolute error must stay below $1/2$. |

For exact integer answers, prefer `convolution_ll` even when the inputs are
small integers. Large coefficients or long transforms can make rounding
unreliable. The precision of `long double` depends on the platform.

### Modular inputs

Start with `convolution(a, b)`. It uses a quadratic loop when
$\min(A,B)\le 32$. For larger inputs the usual transform paths take
$O(L\log L)$ time and $O(L)$ space, as do the FFT and exact integer
transforms above.

* For a static prime modulus $p$ with $L$ dividing $p-1$, one number-theoretic
  transform (NTT) convolution suffices. With $p=998244353$ this covers
  $L\le 2^{23}$. Larger products under this modulus use
  [block NTTs](https://m1une.github.io/m1une_library/math/fps/convolution.hpp#complexity) with different bounds.
* For $p=10^9+7$, the fast path uses three NTT primes and the Chinese
  remainder theorem (CRT). This costs more than one NTT convolution. The CRT
  path requires $L\le 2^{24}$ and the
  [coefficient bound](https://m1une.github.io/m1une_library/math/fps/convolution.hpp#complexity).

For indices combined by bitwise OR, AND or XOR, use
[bitwise convolution](https://m1une.github.io/m1une_library/math/bitwise_convolution.hpp). For disjoint subsets
use [subset convolution](https://m1une.github.io/m1une_library/math/subset_convolution.hpp). These operations
have separate headers outside the FPS bundle.

## Choosing an FPS Operation

Write $f(x)=\sum_{i\ge 0} f_i x^i$. In `m1une::fps`, `f[i]` stores $f_i$.
A precision of $n$ means degrees $0$ through $n-1$. The notation $[x^k]f$
asks for just the coefficient $f_k$.

The tables assume a static odd prime modulus $p$, supported transform
lengths and $0<n<p$. These are convenient common conditions. Individual
functions may allow more. Let $M(n)$ be the cost of multiplying two
length-$n$ polynomials, usually $O(n\log n)$.

### Working at a fixed precision

* [`f.mul_trunc(g, n)` and `f.div_series(g, n)`](https://m1une.github.io/m1une_library/math/fps/formal_power_series.hpp#truncated-products-and-quotients)
  return exactly $n$ coefficients of the product or quotient.
* [`f.mul_sparse(terms)` and `f.div_sparse(terms)`](https://m1une.github.io/m1une_library/math/fps/formal_power_series.hpp#in-place-sparse-products-and-quotients)
  keep the current length and update `f` in place. For $1+ax^k$, use
  `f.mul_binomial(k, a)` or `f.div_binomial(k, a)`.
* For counts on labeled objects, use [`to_egf` and `from_egf`](https://m1une.github.io/m1une_library/math/fps/exponential_generating_function.hpp)
  to divide and multiply coefficient $i$ by $i!$.
* For $\sum_{i=0}^n \binom{n}{i}a_i$ at every index, use [`binomial_transform(a)`](https://m1une.github.io/m1une_library/math/fps/exponential_generating_function.hpp#binomial-transform).
  Use `inverse_binomial_transform(a)` for inclusion-exclusion.
* For $1/f(x,y)$ modulo $(x^N,y^M)$, call [`bivariate_fps_inv(f)`](https://m1une.github.io/m1une_library/math/fps/bivariate_formal_power_series.hpp)
  on an $N\times M$ table with `f[0][0] != 0`.

### Dense and sparse series

Use `FormalPowerSeries<Mint>` for a coefficient array or
`SparseFormalPowerSeries<Mint>` for a short list `terms` of nonzero
`(degree, coefficient)` pairs. List the degrees in strictly increasing order
below $n$. Both versions return dense results.

| Result modulo $x^n$ | [Dense FPS](https://m1une.github.io/m1une_library/math/fps/formal_power_series.hpp) | [Sparse FPS](https://m1une.github.io/m1une_library/math/fps/sparse_formal_power_series.hpp) | Condition |
| --- | --- | --- | --- |
| $1/f(x)$ | `f.inv(n)` | `sparse_fps_inv(terms, n)` | $f_0\ne 0$ |
| $\log f(x)$ | `f.log(n)` | `sparse_fps_log(terms, n)` | $f_0=1$ |
| $\exp f(x)$ | `f.exp(n)` | `sparse_fps_exp(terms, n)` | $f_0=0$ |
| $f(x)^k$ | `f.pow(k, n)` | `sparse_fps_pow(terms, k, n)` | Integer $k\ge 0$ |
| $g(x)^2=f(x)$ | `f.sqrt(n)` | `sparse_fps_sqrt(terms, n)` | A root exists |

Both square-root functions return `std::nullopt` if no root exists.
For fixed-width exponents and modulus, a dense input of length $n$ takes
$O(M(n))$ time. A sparse input with $s>0$ terms takes $O(ns)$ time.
Writing the result for an empty input takes $O(n)$ time.
For example, $1/(1-x-x^2)$ needs only three input terms even though the
output is dense.

### Composition and equations

| Desired result | Call | Condition | Time |
| --- | --- | --- | --- |
| $f(g(x))\bmod x^n$ | [`compose(f, g, n)`](https://m1une.github.io/m1une_library/math/fps/composition.hpp) | $g_0=0$ | $O(M(n)\log n)$ |
| $g$ with $f(g(x))=x\pmod{x^n}$ | [`compositional_inverse(f, n)`](https://m1une.github.io/m1une_library/math/fps/compositional_inverse.hpp) | $f_0=0,\ f_1\ne 0$ | $O(M(n)\log n)$ |
| $[x^n]g(x)f(x)^k$ for $0\le k\le n$ | [`power_projection(f, g, n)`](https://m1une.github.io/m1une_library/math/fps/power_projection.hpp) | Omit `g` for $g=1$. | $O(M(n)\log n)$ |
| Solve for $y(x)$ in $G(x,y)=0$ given $y(0)=c$ | [`solve_fps_equation(n, c, G, dG)`](https://m1une.github.io/m1une_library/math/fps/solve_fps_equation.hpp) | $G(0,c)=0,\ \partial_y G(0,c)\ne 0$ | Newton steps with doubling precision. Cost depends on both callbacks. |

For example, $1+x$ has a multiplicative inverse. The series $x+x^2$
has a compositional inverse. The constant term tells you which operation
can apply.

For the [Catalan numbers](https://m1une.github.io/m1une_library/math/fps/solve_fps_equation.hpp#catalan-numbers),
$y=1+xy^2$ gives $c=1$, $G(x,y)=y-1-xy^2$ and $\partial_y G(x,y)=1-2xy$.
Capture the fixed series `x = {0, 1}` in both lambdas. The solver calls
`G(y, m)` and `dG(y, m)` with its current guess `y` and the requested number
of coefficients `m`.

For just one coefficient of the same solution, use the table below.

### Lagrange inversion

| Equation you have | Coefficient you want | Call |
| --- | --- | --- |
| $w(x)=x\phi(w(x))$ | $[x^n]w(x)$ | [`lagrange_inversion_coefficient(phi, n)`](https://m1une.github.io/m1une_library/math/fps/lagrange_inversion.hpp#coefficient-of-w) |
| $w(x)=x\phi(w(x))$ | $[x^n]H(w(x))$ | [`lagrange_burmann_coefficient(phi, H, n)`](https://m1une.github.io/m1une_library/math/fps/lagrange_inversion.hpp#coefficient-after-applying-another-series) |
| $f(g(x))=x$ | $[x^n]g(x)$ | [`compositional_inverse_coefficient(f, n)`](https://m1une.github.io/m1une_library/math/fps/lagrange_inversion.hpp#coefficient-of-a-compositional-inverse) |

For $0<n<p$ each call takes $O(M(n))$ time. The first two rows require
$\phi(0)\ne 0$. The last requires $f(0)=0$ and $f^{\prime}(0)\ne 0$.

**Example.** For $w=x(1+w)^2$, pass `phi = {1, 2, 1}` since
$\phi(t)=(1+t)^2$. The call `lagrange_inversion_coefficient(phi, 4)`
returns $[x^4]w=14$. For the Catalan equation $y=1+xy^2$ above, set
$w=y-1$ to get the same equation and $[x^4]y=[x^4]w$.

### Coefficients and recurrence terms

To combine several fractions, call
[`sum_of_rational_functions(terms)`](https://m1une.github.io/m1une_library/math/fps/rational_function.hpp)
and pass the resulting pair to `coefficient_of_rational` or `div_series`.
For $\sum_i w_i a_i^k$ over $0\le k<m$, use
[`weighted_power_sums(a, w, m)`](https://m1une.github.io/m1une_library/math/fps/rational_function.hpp#weighted-power-sums).

| Desired value | Call | Time |
| --- | --- | --- |
| $[x^k]\frac{P(x)}{Q(x)}$ with $Q(0)\ne 0$ | [`coefficient_of_rational(P, Q, k)`](https://m1une.github.io/m1une_library/math/fps/linear_recurrence.hpp) | $O(M(d)\log k)$ |
| $a_k$ from $a_i=\sum_{j=1}^d c_j a_{i-j}$ | [`linear_recurrence_kth(initial, recurrence, k)`](https://m1une.github.io/m1une_library/math/fps/linear_recurrence.hpp) | $O(M(d)\log k)$ |
| $a_k,\ldots,a_{k+m-1}$ from the same recurrence | [`linear_recurrence_terms(initial, recurrence, k, m)`](https://m1une.github.io/m1une_library/math/fps/linear_recurrence.hpp#consecutive-terms) | $O(M(d)\log k+M(d+m))$ |

Here $d$ bounds the lengths of $P,Q$ or is the recurrence
order. The index $k$ can be a 64-bit unsigned integer. Supply
$a_0,\ldots,a_{d-1}$ and $c_1,\ldots,c_d$. For $n$ observed terms,
[`berlekamp_massey`](https://m1une.github.io/m1une_library/math/fps/linear_recurrence.hpp#from-observations-to-a-prediction)
finds a shortest fitting recurrence in $O(n^2)$. See the [worked comparison of all three inputs](https://m1une.github.io/m1une_library/math/fps/linear_recurrence.hpp#choosing-a-recurrence-algorithm).

### Polynomial operations

These operate on whole polynomials. In particular, `f / g` computes a
polynomial quotient. For a series quotient with $g_0\ne 0$, use
[`f.div_series(g, n)`](https://m1une.github.io/m1une_library/math/fps/formal_power_series.hpp#truncated-products-and-quotients).

| Desired result | Call | Requirement |
| --- | --- | --- |
| $f^{\prime}(x)$ or $\int_0^x f(t)\,dt$ | [`f.derivative()` or `f.integral()`](https://m1une.github.io/m1une_library/math/fps/formal_power_series.hpp#basic-operations) | Integration divides by the new exponents. |
| $f(c+i)$ for $0\le i<m$ from $f(0),\ldots,f(n-1)$ | [`shift_sampling_points(values, c, m)`](https://m1une.github.io/m1une_library/math/fps/shift_sampling_points.hpp) | $\deg f<n\le p$ |
| $f(x)$ from $n$ values at equally spaced points | [`lagrange_interpolate(values, x, start, step)`](https://m1une.github.io/m1une_library/math/fps/lagrange_interpolation.hpp) | $O(n)$ time for one point. Require $\deg f < n$. |
| $f(x+c)$ | [`f.taylor_shift(c)`](https://m1une.github.io/m1une_library/math/fps/formal_power_series.hpp#polynomial-operations) | `f.size()` below $p$ |
| $f=qg+r$ with $\deg r<\deg g$ or $r=0$ | [`f.divmod(g)`](https://m1une.github.io/m1une_library/math/fps/formal_power_series.hpp#polynomial-operations) | $g\ne 0$ |
| $fh\equiv 1\pmod g$ | [`polynomial_inv_mod(f, g)`](https://m1une.github.io/m1une_library/math/fps/half_gcd.hpp) | $g\ne 0$, returns `std::nullopt` if impossible |
| $f^k\bmod g$ | [`polynomial_pow_mod(f, k, g)`](https://m1une.github.io/m1une_library/math/fps/polynomial_pow_mod.hpp) | $g\ne 0$, unsigned 64-bit exponent |
| Convert between ordinary and Newton coefficients | [`monomial_to_newton(a, nodes)` or `newton_to_monomial(b, nodes)`](https://m1une.github.io/m1une_library/math/fps/multipoint_evaluation.hpp#newton-basis-conversion) | One node per coefficient. Omit `nodes` for falling factorials. |
| $y_i=f(x_i)$ or recover $f$ from $(x_i,y_i)$ | [`multipoint_evaluate` or `polynomial_interpolate`](https://m1une.github.io/m1une_library/math/fps/multipoint_evaluation.hpp) | Interpolation needs distinct points. |
| $y_i=f(ar^i)$ or recover $f$ from these values | [`multipoint_evaluate_geometric` or `polynomial_interpolate_geometric`](https://m1une.github.io/m1une_library/math/fps/geometric_sequence_evaluation.hpp) | For interpolation at two or more points, $a,r\ne 0$ and points must be distinct. |
| All distinct $a$ with $f(a)=0$ in the field | [`polynomial_roots`](https://m1une.github.io/m1une_library/math/fps/polynomial_roots.hpp) | $f\ne 0$ |
| $f=c\prod_i p_i^{e_i}$ with monic irreducible $p_i$ | [`polynomial_factorize`](https://m1une.github.io/m1une_library/math/fps/polynomial_factorization.hpp) | $f\ne 0$ |

For polynomials in square-zero variables indexed by subsets, use
[set power series composition and power projection](https://m1une.github.io/m1une_library/math/set_power_series.hpp#composition-and-power-projection)
from `math/set_power_series.hpp`.

## Included Headers

| Header | Contents |
| --- | --- |
| [`math/fps/bivariate_formal_power_series.hpp`](https://m1une.github.io/m1une_library/math/fps/bivariate_formal_power_series.hpp) | Rectangular prefix of a bivariate series inverse. |
| [`math/fps/composition.hpp`](https://m1une.github.io/m1une_library/math/fps/composition.hpp) | Fast truncated formal power series composition. |
| [`math/fps/compositional_inverse.hpp`](https://m1une.github.io/m1une_library/math/fps/compositional_inverse.hpp) | Fast inversion under formal power series composition. |
| [`math/fps/convolution.hpp`](https://m1une.github.io/m1une_library/math/fps/convolution.hpp) | Naive, NTT, and CRT-based convolution. |
| [`math/fps/convolution_ll.hpp`](https://m1une.github.io/m1une_library/math/fps/convolution_ll.hpp) | Exact signed 64-bit convolution using three NTT primes. |
| [`math/fps/exponential_generating_function.hpp`](https://m1une.github.io/m1une_library/math/fps/exponential_generating_function.hpp) | EGF conversion, binomial convolution and binomial transforms. |
| [`math/fps/floating_point_convolution.hpp`](https://m1une.github.io/m1une_library/math/fps/floating_point_convolution.hpp) | FFT convolution for real, complex, and rounded integral coefficients. |
| [`math/fps/formal_power_series.hpp`](https://m1une.github.io/m1une_library/math/fps/formal_power_series.hpp) | Formal power series operations and polynomial utilities. |
| [`math/fps/geometric_sequence_evaluation.hpp`](https://m1une.github.io/m1une_library/math/fps/geometric_sequence_evaluation.hpp) | Fast evaluation and interpolation on geometric progressions. |
| [`math/fps/half_gcd.hpp`](https://m1une.github.io/m1une_library/math/fps/half_gcd.hpp) | Fast half-GCD, polynomial GCD, extended GCD, and modular inverse. |
| [`math/fps/lagrange_interpolation.hpp`](https://m1une.github.io/m1une_library/math/fps/lagrange_interpolation.hpp) | Linear-time evaluation at one point from equally spaced samples. |
| [`math/fps/lagrange_inversion.hpp`](https://m1une.github.io/m1une_library/math/fps/lagrange_inversion.hpp) | Coefficients from the Lagrange inversion and Lagrange-Bürmann formulas. |
| [`math/fps/linear_recurrence.hpp`](https://m1une.github.io/m1une_library/math/fps/linear_recurrence.hpp) | Berlekamp-Massey and linear-recurrence term evaluation. |
| [`math/fps/middle_product.hpp`](https://m1une.github.io/m1une_library/math/fps/middle_product.hpp) | Sliding dot products with a fixed kernel. |
| [`math/fps/multipoint_evaluation.hpp`](https://m1une.github.io/m1une_library/math/fps/multipoint_evaluation.hpp) | Multipoint evaluation, polynomial interpolation and Newton basis conversion. |
| [`math/fps/polynomial_factorization.hpp`](https://m1une.github.io/m1une_library/math/fps/polynomial_factorization.hpp) | Factorization into monic irreducible polynomials over a prime field. |
| [`math/fps/polynomial_pow_mod.hpp`](https://m1une.github.io/m1une_library/math/fps/polynomial_pow_mod.hpp) | Binary exponentiation modulo a polynomial. |
| [`math/fps/polynomial_roots.hpp`](https://m1une.github.io/m1une_library/math/fps/polynomial_roots.hpp) | Distinct roots of a polynomial over a finite prime field. |
| [`math/fps/power_projection.hpp`](https://m1une.github.io/m1une_library/math/fps/power_projection.hpp) | Extract a fixed coefficient from successive powers of a series. |
| [`math/fps/product_of_polynomials.hpp`](https://m1une.github.io/m1une_library/math/fps/product_of_polynomials.hpp) | Product of many polynomials with an optional degree limit. |
| [`math/fps/rational_function.hpp`](https://m1une.github.io/m1une_library/math/fps/rational_function.hpp) | Sums of rational functions and weighted power sums. |
| [`math/fps/relaxed_convolution.hpp`](https://m1une.github.io/m1une_library/math/fps/relaxed_convolution.hpp) | Online product of two streams of modular coefficients. |
| [`math/fps/semi_relaxed_convolution.hpp`](https://m1une.github.io/m1une_library/math/fps/semi_relaxed_convolution.hpp) | Online product with one fixed factor. |
| [`math/fps/shift_sampling_points.hpp`](https://m1une.github.io/m1une_library/math/fps/shift_sampling_points.hpp) | Evaluate a polynomial at a shifted sequence of consecutive points from sample values. |
| [`math/fps/solve_fps_equation.hpp`](https://m1une.github.io/m1une_library/math/fps/solve_fps_equation.hpp) | Newton lifting for equations over formal power series. |
| [`math/fps/sparse_formal_power_series.hpp`](https://m1une.github.io/m1une_library/math/fps/sparse_formal_power_series.hpp) | Sparse inverse, logarithm, exponential, power, and square root. |
{: .header-list}
