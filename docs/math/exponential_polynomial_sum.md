---
title: Exponential Polynomial Sums
documentation_of: ../../math/exponential_polynomial_sum.hpp
---

## Overview

Compute $\sum_{i=0}^{n-1}r^iP(i)$ in a prime field. Use
`exponential_power_sum` for a single monomial $P(i)=i^d$,
`exponential_polynomial_sum` for a polynomial given by coefficients, or
`exponential_power_sums` for all monomials through a specified degree.
All functions are in `m1une::math`.

The `_limit` variants evaluate the rational generating function
$\sum_{i\ge 0}P(i)z^i$ at $z=r$. They require $r\ne 1$. This definition
uses a rational function over the field, so no numerical convergence test
is involved.

## Requirements and behavior

Each function is a `template <class Mint>`. Supply `r` as a modular integer
such as `modint998244353`. Let $d$ be `degree`, `maximum` or the highest
input coefficient index. Use $d\ge 0$, `d + 1 < Mint::mod()` and $n\ge 0$.
The modulus must be prime. For polynomial and table calls, use a static
modulus and supported [convolution lengths](https://m1une.github.io/m1une_library/math/fps/convolution.hpp#complexity).

Coefficients are in ascending order, starting with the constant term.
An empty coefficient vector or a finite sum with `n == 0` gives zero.
We take $0^0=1$. For `r == 0` only the term at zero contributes to a
nonempty sum. For `r == 1` the finite version computes ordinary sums.
See [Bernoulli](https://m1une.github.io/m1une_library/math/bernoulli.hpp)
for repeated ordinary power sums and discrete integration.

## Functions

Let $D=d+1$. Bounds assume a fixed prime modulus and fast convolution.
Working space is $O(D)$ or less. Table calls return `maximum + 1` entries
in ascending degree order. None of the calls changes the input.

| Function | Result | Time |
| --- | --- | --- |
| `Mint exponential_power_sum(Mint r, int degree, long long n)` | $\sum_{i<n} r^i i^d$ | $O(D+\log(n+1))$ |
| `Mint exponential_power_sum_limit(Mint r, int degree)` | Rational sum for $i^d$. | $O(D)$ |
| `Mint exponential_polynomial_sum(Mint r, const std::vector<Mint>& coefficients, long long n)` | $\sum_{i<n}r^iP(i)$ | $O(D\log(D+1)+\log(n+1))$ |
| `Mint exponential_polynomial_sum_limit(Mint r, const std::vector<Mint>& coefficients)` | Rational sum for $P(i)$. | $O(D\log(D+1))$ |
| `std::vector<Mint> exponential_power_sums(Mint r, int maximum, long long n)` | Entry $j$ is $\sum_{i<n} r^i i^j$. | $O(D\log(D+1)+\log(n+1))$ |
| `std::vector<Mint> exponential_power_sums_limit(Mint r, int maximum)` | Entry $j$ is the rational sum for $i^j$. | $O(D\log(D+1))$ |

## Example

<!-- verify-run -->
```cpp
#include "math/exponential_polynomial_sum.hpp"
#include "math/modint.hpp"
#include <cassert>
#include <vector>

int main() {
    using namespace m1une::math;
    using Mint = modint998244353;
    Mint r = 2;
    auto sums = exponential_power_sums(r, 2, 3);
    assert(sums == std::vector<Mint>({7, 10, 18}));
    assert(exponential_power_sum(r, 2, 3) == 18);
    std::vector<Mint> polynomial = {1, 0, 1}; // 1 + x^2
    assert(exponential_polynomial_sum(r, polynomial, 3) == 25);
    Mint half = Mint(2).inv();
    assert(exponential_power_sum_limit(half, 1) == 2);
    assert(exponential_polynomial_sum_limit(half, polynomial) == 8);
}
```

## How it works

For a single positive degree and $r\ne 0,1$, the partial sum has the form
$S(t)=C+r^tQ(t)$ where $\deg Q\le d$. Applying the forward shift minus $r$
exactly $d+1$ times gives $(1-r)^{d+1}C$. This determines the rational limit
$C$ from consecutive samples. Interpolating $Q$ at $n$ then gives the
finite sum. At $r=1$, interpolate $S$ directly with degree at most $d+1$.
The sieve computes $i^d$ by multiplying the powers of factors, with binary
exponentiation only for primes. This takes $O(D+\pi(D)\log(D+1))=O(D)$
field operations.

For all degrees together the exponential generating function is

$$
\sum_{j\ge 0}\left(\sum_{i=0}^{n-1}r^i i^j\right)\frac{x^j}{j!}
=\frac{1-r^n e^{nx}}{1-r e^x}.
$$

At $r=1$ cancel the common factor $-x$ before series inversion.
For rational limits use numerator one. A dot product with the coefficients
of $P$ yields the polynomial sum.
