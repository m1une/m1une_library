---
title: Formal Power Series
documentation_of: ../../../math/fps/formal_power_series.hpp
---

## Overview

`FormalPowerSeries<Mint>` is a vector-like polynomial and formal power
series type. Coefficients are stored from the constant term upward.

It provides the operations most often needed in polynomial problems:

* addition, subtraction, scalar multiplication, and fast multiplication;
* multiplication or division by a power of `x`;
* derivative, integral, and point evaluation;
* formal inverse, logarithm, exponential, integer power, and square root;
* polynomial quotient and remainder;
* Taylor shift from `f(x)` to `f(x + c)`.

## Type

```cpp
template <class Mint>
struct FormalPowerSeries : std::vector<Mint>;
```

`Mint` should be a static modular integer type with `mod()`, `val()`, `raw()`,
`pow()`, and `inv()`. The supplied `math/modint.hpp` types satisfy this
interface. Series functions assume a prime modulus, and degrees used by
integration must be smaller than the modulus.

## Basic Operations

Let `Fps` denote `FormalPowerSeries<Mint>`.
Here, `n` is the number of coefficients involved in the operation.

| Operation | Description | Complexity |
| --- | --- | --- |
| `f.shrink()` | Removes trailing zero coefficients. | $O(n)$ |
| `f.pre(n)` | Returns exactly the first `n` coefficients, padding with zero. | $O(n)$ |
| `f.reversed(n)` | Resizes to `n` when specified, then reverses coefficients. | $O(n)$ |
| `f + g`, `f - g` | Coefficient-wise addition or subtraction. | $O(n)$ |
| `f * g` | Polynomial convolution. | $O(n \log n)$ |
| `f * c`, `f / c` | Scalar multiplication or division. | $O(n)$ |
| `f << k` | Multiplies by $x^k$. | $O(n + k)$ |
| `f >> k` | Divides by $x^k$, discarding lower terms. | $O(n)$ |
| `f.derivative()` | Formal derivative. | $O(n)$ |
| `f.integral()` | Formal integral with constant term zero. | $O(n)$ |
| `f.evaluate(x)` | Evaluates by Horner's method. | $O(n)$ |

## Truncated products and quotients

Use `f.div_series(g, n)` to expand a fraction at zero. For example,
$1/(1-x)$ gives $n$ ones. The polynomial quotient `f / g` of the same
inputs is zero. Each method returns exactly $n$ coefficients, including
trailing zeros. Both leave their inputs unchanged. An omitted precision or
`-1` uses `f.size()`. Precision zero gives an empty result.

| Method | Result | Time |
| --- | --- | --- |
| `Fps mul_trunc(const Fps& rhs, int degree = -1) const` | Product modulo $x^n$, clipping both operands before multiplication. | $O(n\log n)$ |
| `Fps div_series(const Fps& rhs, int degree = -1) const` | Quotient modulo $x^n$. For positive precision `rhs[0]` must be invertible. | $O(n\log n)$ |

These bounds assume [fast convolution](https://m1une.github.io/m1une_library/math/fps/convolution.hpp#complexity).

## In-place sparse products and quotients

These methods update `f` modulo $x^n$ for $n=$ `f.size()`, preserve its length
and return `*this`. Set the precision with `resize` before the first update.
The [sparse representation](https://m1une.github.io/m1une_library/math/fps/sparse_formal_power_series.hpp)
lists $s$ pairs of strictly increasing nonnegative degrees and nonzero
coefficients. Here terms with degree at least $n$ are ignored.

| Method | Effect | Time |
| --- | --- | --- |
| `Fps& mul_sparse(const SparseFormalPowerSeries<Mint>& terms)` | Multiply by the sparse series. An empty list zeroes the result. | $O(ns)$ |
| `Fps& div_sparse(const SparseFormalPowerSeries<Mint>& terms)` | Divide by the sparse series. For $n>0$ the first term must be an invertible constant. | $O(ns)$ |
| `Fps& mul_binomial(int k, Mint a = 1)` | Multiply by $1+ax^k$. | $O(n-k)$ for $k<n$, otherwise $O(1)$ |
| `Fps& div_binomial(int k, Mint a = 1)` | Divide by $1+ax^k$. | $O(n-k)$ for $k<n$, otherwise $O(1)$ |

All four updates use $O(1)$ extra space. Require $k\ge 0$. At $k=0$ the
factor is the scalar $1+a$, which must be invertible for division at
positive precision.

### Bounded multiplicities

A weight of 2 used at most three times contributes
$(1-x^8)/(1-x^2)=1+x^2+x^4+x^6$.

<!-- verify-run -->
```cpp
#include "math/fps/formal_power_series.hpp"
#include <cassert>

int main() {
    using Mint = m1une::math::modint998244353;
    using Fps = m1une::fps::FormalPowerSeries<Mint>;
    Fps f(10);
    f[0] = 1;
    f.mul_binomial(8, -1).div_binomial(2, -1);
    assert(f[6] == 1 && f[8] == 0);
    m1une::fps::SparseFormalPowerSeries<Mint> g;
    g.emplace_back(0, 1);
    g.emplace_back(3, 2);
    Fps h = f;
    h.mul_sparse(g);
    assert(h[5] == 2);
    h.div_sparse(g);
    assert(h == f);
    Fps divisor = {1, -1};
    Fps q = f.div_series(divisor, 7);
    assert(q[6] == 4 && q.mul_trunc(divisor) == f.pre(7));
}
```

## Series Functions

| Method | Requirement | Result | Complexity |
| --- | --- | --- | --- |
| `f.inv(n)` | `f[0] != 0` | $1/f \pmod{x^n}$ | $O(n \log n)$ |
| `f.log(n)` | `f[0] == 1` | $\log f \pmod{x^n}$ | $O(n \log n)$ |
| `f.exp(n)` | `f[0] == 0` | $\exp f \pmod{x^n}$ | $O(n \log n)$ |
| `f.pow(k, n)` | `k >= 0` | $f^k \pmod{x^n}$ | $O(n \log n)$ |
| `f.sqrt(n)` | A square root exists | An optional $g$ with $g^2=f \pmod{x^n}$ | $O(n \log n)$ |

When `n` is omitted, the current series size is used. `sqrt` returns
`std::nullopt` if the leading degree is odd or its coefficient is not a
quadratic residue.

## Polynomial Operations

| Method | Description | Complexity |
| --- | --- | --- |
| `f.divmod(g)` | Returns the quotient and remainder of polynomial division. | $O(n \log n)$ |
| `f / g`, `f % g` | Returns only the quotient or remainder. | $O(n \log n)$ |
| `f.taylor_shift(c)` | Returns coefficients of `f(x + c)`. | $O(n \log n)$ |

The divisor must be nonzero. Taylor shift requires `f.size() < Mint::mod()`.

## Example

```cpp
#include "math/fps/formal_power_series.hpp"
#include "math/modint.hpp"
#include <iostream>

using mint = m1une::math::modint998244353;
using Fps = m1une::fps::FormalPowerSeries<mint>;

int main() {
    Fps f = {1, 2, 3};

    Fps inverse = f.inv(5);
    Fps logarithm = f.log(5);
    Fps cube = f.pow(3, 7);
    Fps shifted = f.taylor_shift(10);

    mint value = f.evaluate(4);
    std::cout << value << "\n";
}
```
