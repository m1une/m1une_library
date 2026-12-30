---
title: Shift of Sampling Points of a Polynomial
documentation_of: ../../../math/fps/shift_sampling_points.hpp
---

## Overview

You know $f(0),f(1),\ldots,f(n-1)$ for a polynomial of degree below $n$.
Use `m1une::fps::shift_sampling_points` to compute $m$ consecutive values
starting at $c$. For $f(x)=x^2+1$, the input samples are `{1, 2, 5}`.
Starting at $c=2$ gives `{5, 10, 17, 26}` for $m=4$.

| Input and goal | Use |
| --- | --- |
| Values at consecutive integers → values at other consecutive integers | `shift_sampling_points(values, c, m)` |
| Equally spaced samples → one value | [`lagrange_interpolate(values, x, start, step)`](https://m1une.github.io/m1une_library/math/fps/lagrange_interpolation.hpp) |
| Coefficients of $f(x)$ → coefficients of $f(x+c)$ | [`f.taylor_shift(c)`](https://m1une.github.io/m1une_library/math/fps/formal_power_series.hpp#polynomial-operations) |
| Coefficients → values at arbitrary points | [Multipoint evaluation](https://m1une.github.io/m1une_library/math/fps/multipoint_evaluation.hpp) |

## Interface

| Signature | Result | Time |
| --- | --- | --- |
| `template <class Mint> std::vector<Mint> shift_sampling_points(const std::vector<Mint>& values, std::type_identity_t<Mint> start, int count)` | Entry $i$ is $f(c+i)$ for $0\le i<m$. | $O(n)$ for $m=1$, otherwise $O((n+m)\log(n+m))$ |

Use a static modular integer over a prime field of order $p$, such as
`modint998244353`. Set `values[i]` to $f(i)$, `start` to $c$ and `count` to
$m$. Require $1\le n\le p$, $m\ge 0$ and a supported
[convolution length](https://m1une.github.io/m1une_library/math/fps/convolution.hpp#complexity).
The bound assumes fast convolution. Space is $O(n+m)$. The input stays unchanged.
A zero count returns an empty vector. A single target uses linear-time
Lagrange interpolation without an NTT. Sample positions wrap modulo $p$.

## Example

<!-- verify-run -->
```cpp
#include "math/fps/shift_sampling_points.hpp"
#include "math/modint.hpp"
#include <cassert>
#include <vector>

int main() {
    using Mint = m1une::math::modint998244353;
    std::vector<Mint> samples{1, 2, 5};
    auto result = m1une::fps::shift_sampling_points(samples, 2, 4);
    const std::vector<Mint> expected{5, 10, 17, 26};
    assert(result == expected);
}
```

## How it works

At a new point $z$, Lagrange interpolation gives

$$
f(z)=\prod_{j=0}^{n-1}(z-j)
\sum_{i=0}^{n-1}\frac{(-1)^{n-1-i}f(i)}{i!(n-1-i)!(z-i)}.
$$

For $z=c+t$, the reciprocal depends only on $t-i$. One [middle product](https://m1une.github.io/m1une_library/math/fps/middle_product.hpp)
computes the sums and a sliding product supplies their prefactors.
At a known point the algorithm copies the input value and skips the
zero factor when computing inverses.
