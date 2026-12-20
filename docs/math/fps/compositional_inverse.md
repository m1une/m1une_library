---
title: Compositional Inverse of Formal Power Series
documentation_of: ../../../math/fps/compositional_inverse.hpp
---

## Overview

Given $f(x)$, use `compositional_inverse(f, n)` to find the first $n$
coefficients of $g(x)$ satisfying

$$
f(g(x))=g(f(x))=x \pmod{x^n}.
$$

For example, if $f(x)=x+x^2$, the equation for $g$ is $g+g^2=x$.
The solution starting at zero is $g=x-x^2+2x^3-5x^4+14x^5+\cdots$.

For a single coefficient, see
[`compositional_inverse_coefficient(f, k)`](https://m1une.github.io/m1une_library/math/fps/lagrange_inversion.hpp#coefficient-of-a-compositional-inverse).
For the multiplicative inverse satisfying $f(x)g(x)=1$, use
[`f.inv(n)`](https://m1une.github.io/m1une_library/math/fps/formal_power_series.hpp#series-functions).

## Interface

```cpp
template <class Mint>
FormalPowerSeries<Mint> compositional_inverse(
    const FormalPowerSeries<Mint>& f,
    int degree = -1);
```

Use a static modular integer type with prime modulus $p$ supported by
[`FormalPowerSeries`](https://m1une.github.io/m1une_library/math/fps/formal_power_series.hpp).
The function belongs to `m1une::fps`.

| Function | Result | Time |
| --- | --- | --- |
| `compositional_inverse(f, n)` | The coefficients of $g$ from degree $0$ through $n-1$. | $O(M(n)\log n)$ |
| `compositional_inverse(f)` | The same result with `n = f.size()`. | $O(M(n)\log n)$ |

* For $n=0$ the result is empty. Otherwise `f` must contain at least two
  coefficients with $f_0=0$ and $f_1\ne 0$. Missing higher coefficients
  count as zero. The input stays unchanged.
* $M(n)$ is the cost of multiplying two length-$n$ polynomials. With NTT
  multiplication the time is $O(n\log^2 n)$.
* Auxiliary space is $O(n)$ for $n\le p$ and $O(n\log n)$ for $n>p$.
  If $f(x)=f_1x\pmod{x^n}$, the function returns $x/f_1$ truncated to
  $n$ terms in $O(n)$ time.

## Example

<!-- verify-run -->
```cpp
#include "math/fps/compositional_inverse.hpp"
#include "math/modint.hpp"
#include <cassert>

using mint = m1une::math::modint998244353;
using Fps = m1une::fps::FormalPowerSeries<mint>;

int main() {
    Fps f = {0, 1, 1};
    Fps g = m1une::fps::compositional_inverse(f, 6);
    Fps expected = {0, 1, -1, 2, -5, 14};
    assert(g == expected);

    Fps x = {0, 1, 0, 0, 0, 0};
    assert(m1une::fps::compose(f, g, 6) == x);
    assert(m1une::fps::compose(g, f, 6) == x);
}
```

## Algorithm

For $2\le n\le p$, set $d=n-1$.
[Power projection](https://m1une.github.io/m1une_library/math/fps/power_projection.hpp)
computes $a_k=[x^d]f(x)^k$ for every $1\le k\le d$ in one call.
Since $f$ is also the compositional inverse of $g$, Lagrange inversion gives

$$
\frac{a_k}{k}=\frac{1}{d}[t^{d-k}]\left(\frac{t}{g(t)}\right)^d.
$$

Divide each $a_k$ by $k$, reverse the order and normalize the constant
term to one. The resulting series is $h(t)=(t/(f_1g(t)))^d$ modulo $t^d$.
Recover $g$ using

$$
g(x)=\frac{x}{f_1}\exp\left(-\frac{\log h(x)}{d}\right)\pmod{x^n}.
$$

For $n>p$, division by $k=p$ is undefined. The function uses Newton
lifting instead. Each step doubles the precision with one composition
$u=f(g)$ and the update $g\leftarrow g-(u-x)g^{\prime}/u^{\prime}$.
The denominator has nonzero constant term.
