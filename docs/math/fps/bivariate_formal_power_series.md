---
title: Bivariate Formal Power Series Inverse
documentation_of: ../../../math/fps/bivariate_formal_power_series.hpp
---

## Overview

Given the rectangular coefficient table `f[i][j]` of $x^iy^j$, compute
the $N\times M$ prefix $g$ satisfying

$$
f(x,y)g(x,y)\equiv 1\pmod{(x^N,y^M)}.
$$

For a two-dimensional DP with unit initial state and step generating
function $A$ with $A(0,0)=0$, set $f=1-A$ to obtain all path counts.

## Interface

| Signature in `m1une::fps` | Result | Time |
| --- | --- | --- |
| `template <class Mint> std::vector<std::vector<Mint>> bivariate_fps_inv(const std::vector<std::vector<Mint>>& f)` | Return the inverse with the same shape, leaving `f` unchanged. | $O(NM\log(NM+1))$ with fast convolution |

Use a nonempty rectangular table with at least one column, a nonzero
`f[0][0]` and a static prime-field modular integer such as `modint998244353`.
Working space is $O(NM)$. A single row or column uses the ordinary
[series inverse](https://m1une.github.io/m1une_library/math/fps/formal_power_series.hpp#series-functions).

Newton iteration doubles the number of known rows using $g-g(fg-1)$.
Each row occupies $2M-1$ consecutive positions in a univariate product,
so powers of $y$ never carry into the next row. When both dimensions exceed
one, require $N(2M-1)\le 2^{29}$. A supported cyclic NTT of length
`bit_ceil(N * (2*M-1))` suffices for the final step. Otherwise the
[ordinary convolution limits and costs](https://m1une.github.io/m1une_library/math/fps/convolution.hpp#complexity)
apply to the padded products.

## Example

<!-- verify-run -->
```cpp
#include "math/fps/bivariate_formal_power_series.hpp"
#include <cassert>

int main() {
    using Mint = m1une::math::modint998244353;
    std::vector<std::vector<Mint>> f(4, std::vector<Mint>(5));
    f[0][0] = 1;
    f[1][0] = f[0][1] = -1;
    auto ways = m1une::fps::bivariate_fps_inv(f);
    assert(ways[3][4] == 35);  // [x^3 y^4] 1/(1-x-y)
}
```
