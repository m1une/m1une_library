---
title: Power Projection
documentation_of: ../../../math/fps/power_projection.hpp
---

## Overview

Fix a degree $n$ and read the coefficient of $x^n$ from each successive
power of $f$. The result is indexed by the **exponent** $k$.

* `f.pow(k, n+1)` fixes $k$ and returns degrees $0$ through $n$.
* `power_projection(f, n, m)` fixes $n$ and returns exponents $0$ through $m-1$.

For example, how many ways can you climb four stairs in **exactly** $k$
moves if each move climbs one or two stairs? One move has generating
function $f=x+x^2$. Each entry below counts the sequences for one $k$.

| Moves $k$ | $f(x)^k$ through degree 4 | $[x^4]f(x)^k$ |
| --- | --- | --- |
| 0 | $1$ | 0 |
| 1 | $x+x^2$ | 0 |
| 2 | $x^2+2x^3+x^4$ | 1 |
| 3 | $x^3+3x^4$ | 3 |
| 4 | $x^4$ | 1 |

## Interface

```cpp
template <class Mint>
FormalPowerSeries<Mint> power_projection(
    const FormalPowerSeries<Mint>& f, int degree, int count = -1);

template <class Mint>
FormalPowerSeries<Mint> power_projection(
    const FormalPowerSeries<Mint>& f, const FormalPowerSeries<Mint>& g,
    int degree, int count = -1);
```

Both functions are in `m1une::fps`. Let $n$ be `degree` and $m$ be
`count`. Omitting `count` or passing $-1$ gives $m=n+1$.

| Function | Result at index $k$ for $0\le k<m$ | Time |
| --- | --- | --- |
| `power_projection(f, n, m)` | $[x^n]f(x)^k$ | $O(M(n)\log n+M(m))$ |
| `power_projection(f, g, n, m)` | $[x^n]g(x)f(x)^k$ | $O(M(n)\log n+M(m))$ |

* $n,m\ge 0$. The result has exactly $m$ entries. The convention $f^0=1$
  applies even when $f=0$. The inputs stay unchanged. Missing coefficients
  are zero, and degrees above $n$ are ignored.
* If $f(0)=0$, all entries with $k>n$ vanish. Otherwise they can be
  nonzero. For example, `power_projection(Fps{1, 1}, 2, 6)` returns
  `{0, 0, 1, 3, 6, 10}` since $[x^2]\left(1+x\right)^k=\binom{k}{2}$.
* Use a static modular integer type supported by
  [convolution](https://m1une.github.io/m1une_library/math/fps/convolution.hpp).
  $M(s)$ is the time for a length-$s$ polynomial product, typically
  $O(s\log s)$. The algorithm uses $O(n+m)$ space. The packed
  products need transform lengths up to four times the smallest power
  of two at least $n+1$. For $f(0)\ne 0$ the final division also needs
  products of length-$m$ series.

## Example

The second call allows a free starting position at stair 0 or 1.
Multiplying by $g=1+x$ adds the counts for climbing four and three stairs.

<!-- verify-run -->
```cpp
#include "math/fps/power_projection.hpp"
#include "math/modint.hpp"

#include <cassert>

using mint = m1une::math::modint998244353;
using Fps = m1une::fps::FormalPowerSeries<mint>;

int main() {
    Fps f = {0, 1, 1};
    Fps ways = m1une::fps::power_projection(f, 4);
    Fps expected = {0, 0, 1, 3, 1};
    assert(ways == expected);

    Fps g = {1, 1};
    Fps both = m1une::fps::power_projection(f, g, 4);
    Fps total = {0, 0, 3, 4, 1};
    assert(both == total);
}
```

## Algorithm

Introduce $t$ to record the exponent. The generating function of the answers is

$$
\sum_{k\ge 0} t^k [x^n]g(x)f(x)^k
= [x^n]\frac{g(x)}{1-tf(x)}.
$$

Write the fraction as $P(x,t)/(1-tR(x,t))$. Multiply both parts by
$1-tR(-x,t)$ to make the denominator even in $x$. Keep the terms of the
numerator with the same parity as $n$, then halve the target degree.
Each step doubles the number of powers of $t$ retained, up to $m$.
Once the target reaches zero, set $x=0$ and divide the remaining series
in $t$. The denominator is already $1$ if $f(0)=0$.
