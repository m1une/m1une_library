---
title: Product of Polynomial Sequence
documentation_of: ../../../math/fps/product_of_polynomials.hpp
---

## Overview

`m1une::fps::product_of_polynomials` multiplies many polynomials by repeatedly
combining the two shortest factors. Use the degree limit to keep only low
coefficients, for example when multiplying generating functions to count
ways to obtain a bounded sum.

## Function

| Function | Result | Time |
| --- | --- | --- |
| `template <class Polynomial> Polynomial product_of_polynomials(std::vector<Polynomial> polys, int degree_limit = -1)` | Product in ascending coefficient order, optionally truncated. | $O(S+N\log(N+1)+\sum_j M(s_j))$ |

Here $N$ is the number of factors, $S$ is the total input length and
$M(s_j)$ is the cost of the $j$-th convolution at output length $s_j$
before truncation. For total degree $D$ and ordinary fast convolution,
a full product takes $O(N\log(N+1)+(D+1)\log(D+2)\log(N+2))$ time.
Storage is $O(N+S+1)$ including the input buffers. Pass `std::move(polys)`
to transfer those buffers. An lvalue is copied.

## Requirements and behavior

Use `std::vector<Mint>` or `FormalPowerSeries<Mint>` for `Polynomial`.
Each multiplication must meet the
[convolution requirements](https://m1une.github.io/m1une_library/math/fps/convolution.hpp#complexity).
The default `-1` requests a full product. A nonnegative limit $L$ keeps
degrees $0$ through $L$ **inclusive** after every multiplication.
There is no padding when the product is shorter.

The empty product is `{1}`. An empty coefficient array represents zero and
makes the result empty. Otherwise the full length is one plus the sum of
the input lengths minus one per factor. Trailing zeros are preserved.

## Example

<!-- verify-run -->
```cpp
#include "math/fps/product_of_polynomials.hpp"
#include "math/modint.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    using Poly = std::vector<m1une::math::modint998244353>;
    using m1une::fps::product_of_polynomials;
    std::vector<Poly> factors;
    factors.push_back({1, 1});
    factors.push_back({1, 0, 1});
    factors.push_back({1, 1});
    assert(product_of_polynomials(factors, 2) == Poly({1, 2, 2}));
    auto full = product_of_polynomials(std::move(factors));
    assert(full == Poly({1, 2, 2, 2, 1}));
}
```
