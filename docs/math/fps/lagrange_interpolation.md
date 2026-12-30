---
title: Lagrange Interpolation on an Arithmetic Progression
documentation_of: ../../../math/fps/lagrange_interpolation.hpp
---

## Overview

Given $N$ samples `values[i]` of a polynomial of degree less than $N$, find
its value at one point $x$. The samples lie at $s,s+d,\ldots,s+(N-1)d$.
By default they start at zero with step one.

## Interface

| Function in `m1une::fps` | Result | Time |
| --- | --- | --- |
| `template <class Mint> Mint lagrange_interpolate(const std::vector<Mint>& values, std::type_identity_t<Mint> x, std::type_identity_t<Mint> start = 0, std::type_identity_t<Mint> step = 1)` | Return $f(x)$ from `values[i] = f(start + i*step)`. | $O(N)$ |

Use modular integers over a prime field of order $p$. Require $1\le N\le p$
and a nonzero step in the field for $N>1$. The input stays unchanged.
The algorithm takes $O(N)$ extra space. It evaluates the Lagrange sum at
$(x-s)/d$ using prefix and suffix products and inverse factorials.
A point coinciding with a sample returns its value directly.

For many consecutive target points, use
[`shift_sampling_points`](https://m1une.github.io/m1une_library/math/fps/shift_sampling_points.hpp).
To recover the coefficients from arbitrary distinct points, use
[`polynomial_interpolate`](https://m1une.github.io/m1une_library/math/fps/multipoint_evaluation.hpp).

## Example

<!-- verify-run -->
```cpp
#include "math/fps/lagrange_interpolation.hpp"
#include "math/modint.hpp"
#include <cassert>
#include <vector>

int main() {
    using Mint = m1une::math::modint998244353;
    using m1une::fps::lagrange_interpolate;
    std::vector<Mint> squares = {0, 1, 4};
    assert(lagrange_interpolate(squares, 10) == 100);
    std::vector<Mint> odd_squares = {1, 9, 25};
    assert(lagrange_interpolate(odd_squares, 8, 1, 2) == 64);
}
```
