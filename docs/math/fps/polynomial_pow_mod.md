---
title: Polynomial Modular Exponentiation
documentation_of: ../../../math/fps/polynomial_pow_mod.hpp
---

## Overview

Compute $f(x)^k\bmod g(x)$ by binary exponentiation, reducing after each
product. For example, reducing $x^k$ modulo the characteristic polynomial of
a recurrence gives the weights of its initial terms in term $k$.

## Interface

| Signature in `m1une::fps` | Result | Time |
| --- | --- | --- |
| `template <class Mint> FormalPowerSeries<Mint> polynomial_pow_mod(FormalPowerSeries<Mint> base, std::uint64_t exponent, FormalPowerSeries<Mint> modulus)` | Remainder of `base` raised to `exponent` modulo `modulus`. | $O(M(B)+M(d+1)\log(k+2))$ |

Use a static prime-field modular integer such as `modint998244353` and a
nonzero modulus polynomial. Let $B$ be the total input length, $d$ the
degree of the modulus, $k$ the exponent, and $M(n)$ the cost of
[multiplication](https://m1une.github.io/m1une_library/math/fps/convolution.hpp#complexity).
The inputs are taken by value. Working space is $O(B)$.

* The result has degree less than $d$. Trailing zeroes are removed and
  the zero polynomial is empty.
* The exponent may be zero, with $0^0=1$ before reduction. A nonzero
  constant modulus gives the zero polynomial for every exponent.
* The modulus can be nonmonic and can have a zero constant coefficient.
  Large reductions reuse a single series inverse of the reversed modulus.

For a single recurrence term given the initial values, see also
[`linear_recurrence_kth`](https://m1une.github.io/m1une_library/math/fps/linear_recurrence.hpp).

## Example

<!-- verify-run -->
```cpp
#include "math/fps/polynomial_pow_mod.hpp"
#include <cassert>

int main() {
    using namespace m1une::fps;
    using Fps = FormalPowerSeries<m1une::math::modint998244353>;
    Fps x = {0, 1}, modulus = {-1, -1, 1};
    // x^10 = 34 + 55x modulo x^2 - x - 1.
    Fps expected = {34, 55};
    assert(polynomial_pow_mod(x, 10, modulus) == expected);
}
```
