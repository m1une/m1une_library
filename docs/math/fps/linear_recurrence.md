---
title: Linear Recurrences and Bostan-Mori
documentation_of: ../../../math/fps/linear_recurrence.hpp
---

## Overview

Use `m1une::fps` to jump to a distant term $a_k$, read a block of terms or infer a recurrence
from a finite prefix. All indices start at zero.

## Choosing a Recurrence Algorithm

| What you have | What you want | Call |
| --- | --- | --- |
| $a_0,\ldots,a_{d-1}$ and $a_i=\sum_{j=1}^d c_j a_{i-j}$ | $a_k$ | `linear_recurrence_kth(initial, c, k)` |
| The same initial terms and recurrence | $a_k,\ldots,a_{k+m-1}$ | `linear_recurrence_terms(initial, c, k, m)` |
| $A(x)=P(x)/Q(x)$ with $Q(0)\ne 0$ | $[x^k]A(x)$ | `coefficient_of_rational(P, Q, k)` |
| Observations $a_0,\ldots,a_{N-1}$ | Shortest recurrence fitting the prefix | `berlekamp_massey(observed)` |
{: .choice-list}

If you need every term through $a_k$, a direct recurrence costs $O(kd)$
after initialization. For a rational series, compute the first $k+1$
coefficients with [`P.div_series(Q, k + 1)`](https://m1une.github.io/m1une_library/math/fps/formal_power_series.hpp#truncated-products-and-quotients).

### From a recurrence to the arguments

Suppose $a_0=2$, $a_1=5$ and $a_i=2a_{i-1}+3a_{i-2}$.
The first coefficient multiplies the **most recent** term. Pass
`initial = {2, 5}` and `c = {2, 3}`. The sequence starts
$2,5,16,47,142,425,\ldots$, so index $5$ gives $425$.

### Consecutive terms

To read the three terms starting at index $3$, call
`linear_recurrence_terms(initial, c, 3, 3)`. It returns `{47, 142, 425}`.
Starting at $0$ works too, including when the block crosses the end of
the supplied initial terms. A count of zero returns an empty vector.

For a distant block, reduce the shift $x^k$ modulo the characteristic
polynomial $x^d-c_1x^{d-1}-\cdots-c_d$ by binary exponentiation. If the
remainder has coefficients $r_j$, then

$$
a_{k+i}=\sum_{j=0}^{d-1} r_j a_{i+j}.
$$

A single convolution with the reversed remainder applies the same shift
to the whole block. The implementation never needs to store $k+m$ in a
64-bit integer.

### From a generating function to the arguments

For the same sequence, move the recurrence terms to the left.
With $A(x)=\sum_{i\ge 0}a_ix^i$ this gives

$$
(1-2x-3x^2)A(x)=a_0+(a_1-2a_0)x=2+x.
$$

Pass `P = {2, 1}` and `Q = {1, -2, -3}` in increasing degree order.
The minus signs belong to the denominator. In general,

$$
Q(x)=1-\sum_{j=1}^{d}c_jx^j,\qquad
P(x)=Q(x)\left(\sum_{i=0}^{d-1}a_ix^i\right)\bmod x^d.
$$

`linear_recurrence_kth` builds these polynomials internally and uses
Bostan–Mori to extract the coefficient.

### From observations to a prediction

Berlekamp–Massey returns coefficients in the same order as `c`. If it
returns $d$ coefficients, pass the first $d$ observations as `initial`.
An empty or all-zero prefix gives an empty recurrence. In that case,
the fitted sequence is zero and `linear_recurrence_kth` requires a
nonempty input, so handle it separately.

A prefix can fit several recurrences. Extrapolation needs an assumption
about the underlying sequence. If it is known to satisfy a homogeneous
linear recurrence of order at most $D$ from the start, $2D$ consecutive
terms starting at $a_0$ suffice over a field.

Two such generating functions that agree to this precision coincide,
since the numerator of their difference has degree below $2D$.

## Methods

Use a static modular integer over a prime field such as `modint998244353`.
For coefficient and term queries, `Mint` must also support
[convolution](https://m1une.github.io/m1une_library/math/fps/convolution.hpp). The index $k$ is an unsigned
64-bit integer. Write $M(s)$ for the cost of multiplying two length-$s$
polynomials and $L$ for the larger of the two input polynomial lengths.

| Signature | Requirements | Time |
| --- | --- | --- |
| `template <class Mint> Mint linear_recurrence_kth(const std::vector<Mint>& initial, const std::vector<Mint>& recurrence, uint64_t index)` | Both vectors have the same length $d>0$. | $O(M(d)\log k)$ |
| `template <class Mint> std::vector<Mint> linear_recurrence_terms(const std::vector<Mint>& initial, const std::vector<Mint>& recurrence, uint64_t index, int count)` | Equal lengths $d>0$. The block length `count` is $m\ge 0$. | $O(M(d)\log k+M(d+m))$ |
| `template <class Mint> Mint coefficient_of_rational(FormalPowerSeries<Mint> numerator, FormalPowerSeries<Mint> denominator, uint64_t index)` | The denominator is nonempty with $Q(0)\ne 0$. | $O(M(L)\log k)$ |
| `template <class Mint> std::vector<Mint> berlekamp_massey(const std::vector<Mint>& sequence)` | Any prefix of length $N$, including an empty one. | $O(N^2)$ |

The calls use $O(d)$, $O(d+m)$, $O(L)$ and $O(N)$ space, respectively,
with linear-space convolution. They leave their inputs unchanged. A known
initial term ($k<d$) takes $O(1)$. A block entirely within the initial
terms takes $O(m)$ to copy.

## Example

<!-- verify-run -->
```cpp
#include "math/fps/linear_recurrence.hpp"
#include "math/modint.hpp"
#include <cassert>
#include <vector>

using mint = m1une::math::modint998244353;
using Fps = m1une::fps::FormalPowerSeries<mint>;

int main() {
    using namespace m1une::fps;
    std::vector<mint> initial = {2, 5};
    std::vector<mint> c = {2, 3};
    assert(linear_recurrence_kth(initial, c, 5) == 425);

    auto block = linear_recurrence_terms(initial, c, 3, 3);
    const std::vector<mint> expected{47, 142, 425};
    assert(block == expected);

    Fps P = {2, 1};
    Fps Q = {1, -2, -3};
    assert(coefficient_of_rational(P, Q, 5) == 425);

    std::vector<mint> observed = {2, 5, 16, 47};
    auto inferred = berlekamp_massey(observed);
    assert(inferred == c);
    assert(linear_recurrence_kth(initial, inferred, 5) == 425);
}
```
