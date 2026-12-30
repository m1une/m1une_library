---
title: Sums of Rational Functions and Weighted Power Sums
documentation_of: ../../../math/fps/rational_function.hpp
---

## Overview

Use `sum_of_rational_functions` to combine many fractions into a single
numerator and denominator. Use `weighted_power_sums` to enumerate the
moments of a weighted sequence, including the zeroth moment.

## Interface

The functions are in `m1une::fps`. In the signatures below `Fps` denotes
`FormalPowerSeries<Mint>`. Use a static prime-field modular integer such as
`m1une::math::modint998244353`. The bounds assume
[fast convolution](https://m1une.github.io/m1une_library/math/fps/convolution.hpp#complexity).
Write $M(d)=O(d\log(d+1))$ for multiplication of length-$d$ polynomials.

| Signature | Result | Time |
| --- | --- | --- |
| `template <class Mint> std::pair<Fps, Fps> sum_of_rational_functions(std::vector<std::pair<Fps, Fps>> terms)` | Pair $(P,Q)$ representing $\sum_i P_i/Q_i$. | $O(1+M(L)\log(s+1))$ |
| `template <class Mint> std::vector<Mint> weighted_power_sums(const std::vector<Mint>& bases, const std::vector<Mint>& weights, int count)` | $\sum_i w_i a_i^k$ for each $0\le k<C$. | $O(1+M(C)+N\log^2(\min(N,C)+2))$ |

### Rational sums

For $s$ terms, let $L$ be the sum of the input polynomial lengths.
Every $Q_i$ must be nonzero. Denominators may have zero constant terms
or shared factors. The returned pair has trailing zero coefficients removed
and satisfies

$$
Q=\prod_i Q_i,\qquad P=\sum_i P_i\prod_{j\ne i}Q_j.
$$

An empty sum returns the zero polynomial and denominator $1$. The function
merges the two smallest groups first and keeps common factors. It uses
$O(L+1)$ space. Pass `std::move(terms)` to transfer the input buffers.

If $Q(0)\ne 0$, call [`P.div_series(Q, n)`](https://m1une.github.io/m1une_library/math/fps/formal_power_series.hpp#truncated-products-and-quotients)
for a prefix or [`coefficient_of_rational(P, Q, k)`](https://m1une.github.io/m1une_library/math/fps/linear_recurrence.hpp)
for one distant coefficient.

### Weighted power sums

Require `bases.size() == weights.size()` and a nonnegative `count`.
Let $N$ be the common input length and $C$ the output length.
Zero and repeated bases are allowed, with $0^0=1$. An empty input gives
$C$ zeroes. The implementation uses

$$
\sum_{k\ge 0}\left(\sum_i w_i a_i^k\right)x^k
=\sum_i \frac{w_i}{1-a_ix}.
$$

It splits the bases into blocks of at most $C$ terms, so a short prefix
uses $O(C+1)$ extra space. With at most 32 bases or requested terms,
direct accumulation takes $O(1+C+NC)$ time.

## Example

<!-- verify-run -->
```cpp
#include "math/fps/rational_function.hpp"
#include <cassert>

int main() {
    using namespace m1une::fps;
    using Mint = m1une::math::modint998244353;
    using Fps = FormalPowerSeries<Mint>;
    std::vector<std::pair<Fps, Fps>> terms;
    terms.emplace_back(Fps{2}, Fps{1, -3});
    terms.emplace_back(Fps{1}, Fps{1, -4});
    auto [p, q] = sum_of_rational_functions(terms);
    // 2 * 3^k + 4^k for k = 0, 1, 2.
    std::vector<Mint> expected = {3, 10, 34};
    assert(p.div_series(q, 3) == expected);
    assert(weighted_power_sums<Mint>({3, 4}, {2, 1}, 3) == expected);
}
```
