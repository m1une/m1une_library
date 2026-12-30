---
title: Set Power Series
documentation_of: ../../math/set_power_series.hpp
---

## Overview

A set power series stores one coefficient for every subset of an `n`-element
ground set. Subsets are represented by masks, so a series has exactly `2^n`
coefficients. Multiplication is defined by subset convolution.

$$
(fg)[S] = \sum_{T \subseteq S} f[T]g[S \setminus T].
$$

This header provides division, inverse, exponential, logarithm, integer power,
normalized square root, [polynomial composition and power projection](https://m1une.github.io/m1une_library/math/set_power_series.hpp#composition-and-power-projection)
under that multiplication. The exponential and
logarithm are mutually inverse on series with constant coefficients zero and
one, respectively.

## Requirements and Behavior

Every set series must be nonempty and have power-of-two size. The outer
polynomial in a composition can have any length. Invalid sizes assert.

`T` must provide ordinary construction, equality, addition, subtraction, and
multiplication. Division and inverse additionally require division in `T` and a
nonzero denominator constant. `set_power_series_sqrt` requires that `2` be
invertible.

The normalized operations have these constant-term requirements:

* `set_power_series_exp(f)` requires `f[0] == 0`.
* `set_power_series_log(f)`, `set_power_series_pow(f, k)`, and
  `set_power_series_sqrt(f)` require `f[0] == 1`.

`set_power_series_sqrt` returns the square root whose constant coefficient is
one. `set_power_series_pow` accepts negative exponents because a series with
constant coefficient one is invertible.

## Interface

| Function | Exact signature | Description | Complexity |
| --- | --- | --- | --- |
| Division | `template <class T> std::vector<T> set_power_series_divide(const std::vector<T>& numerator, const std::vector<T>& denominator)` | Returns `numerator / denominator` under subset convolution. | $O(n^2 2^n)$ time, $O(n2^n)$ memory |
| Inverse | `template <class T> std::vector<T> set_power_series_inverse(const std::vector<T>& series)` | Returns the subset-convolution inverse. | $O(n^2 2^n)$ time, $O(n2^n)$ memory |
| Exponential | `template <class T> std::vector<T> set_power_series_exp(const std::vector<T>& series)` | Returns the normalized set-series exponential. | $O(n^2 2^n)$ time, $O(n2^n)$ memory |
| Logarithm | `template <class T> std::vector<T> set_power_series_log(const std::vector<T>& series)` | Returns the normalized set-series logarithm. | $O(n^2 2^n)$ time, $O(n2^n)$ memory |
| Integer power | `template <class T> std::vector<T> set_power_series_pow(const std::vector<T>& series, long long exponent)` | Returns the integer power under subset convolution. | $O(n^2 2^n)$ time, $O(n2^n)$ memory |
| Square root | `template <class T> std::vector<T> set_power_series_sqrt(const std::vector<T>& series)` | Returns the normalized square root. | $O(n^2 2^n)$ time, $O(n2^n)$ memory |

The implementation uses ranked subset-zeta transforms for division. The
exponential builds one variable at a time, and the logarithm solves the inverse
subset-convolution problem at each level. Geometrically increasing levels keep
the total bound at $O(n^2 2^n)$.

## Composition and power projection

Use `m1une::math::set_power_series_compose(f, s)` to evaluate an ordinary
polynomial $f$ at a set series $s$. For example, $f(x)=x^3$ returns the
subset convolution of three copies of $s$.

Power projection computes a weighted sum for each power $0\le k<M$.

$$
r_k=\sum_S w[S]\, (s^k)[S].
$$

The two-argument overload returns $(s^k)[U]$ for the full set $U$.
The zeroth power is $1$ at the empty set and $0$ everywhere else.
All three functions accept arbitrary `s[0]` and work over a commutative
ring with integer conversion. They require no division. Use modular
integers for counts that may overflow a machine integer.

Here $M$ is the length of `polynomial` or the nonnegative `count`. The
namespace is `m1une::math`.

| Signature | Result | Time |
| --- | --- | --- |
| `template <class T> std::vector<T> set_power_series_compose(const std::vector<T>& polynomial, const std::vector<T>& series)` | All $2^n$ coefficients of $f(s)$. An empty polynomial gives all zeroes. | $O((n+1)^2 2^n+(n+1)M)$ |
| `template <class T> std::vector<T> set_power_series_power_projection(const std::vector<T>& series, std::vector<T> weights, int count)` | The first $M$ weighted powers. Require `weights.size() == series.size()`. | $O((n+1)^2 2^n+(n+1)M)$ |
| `template <class T> std::vector<T> set_power_series_power_projection(const std::vector<T>& series, int count)` | The first $M$ full-set coefficients. | $O((n+1)^2 2^n+(n+1)M)$ |

Working memory is $O((n+1)2^n)$ excluding the output. The input series
and polynomial stay unchanged. Projection takes the weights by value so
`std::move(weights)` can transfer their buffer. A count of zero gives an empty
vector. When `s[0] == 0`, powers above $n$ vanish. Composition then reads
at most $n+1$ outer coefficients and projection can fill the remaining
outputs with zeroes.

For a new variable $u$ with $u^2=0$, the update
$f(a+ub)=f(a)+ubf'(a)$ uses a single subset convolution for its high
half. Keeping the remaining derivatives allows the same step for each
variable. Power projection applies the transposed updates in reverse order.

### Counting colorings

If $s[S]$ indicates that $S$ is a nonempty independent vertex set,
$(s^k)[U]$ counts partitions into $k$ ordered color classes. Divide by
$k!$ to get the coefficients of the chromatic polynomial in the
[falling factorial basis](https://m1une.github.io/m1une_library/math/fps/multipoint_evaluation.hpp#newton-basis-conversion).

<!-- verify-run -->
```cpp
#include "math/set_power_series.hpp"
#include "math/modint.hpp"
#include <cassert>

int main() {
    using namespace m1une::math;
    using Mint = modint998244353;
    // Independent sets of one edge, excluding the empty set.
    std::vector<Mint> s = {0, 1, 1, 0};
    auto ways = set_power_series_power_projection(s, 4);
    assert(ways[1] == 0 && ways[2] == 2 && ways[3] == 0);
    std::vector<Mint> weights = {1, 2, 3, 4};
    auto weighted = set_power_series_power_projection(s, weights, 3);
    assert(weighted[0] == 1 && weighted[1] == 5 && weighted[2] == 8);
    std::vector<Mint> f = {1, 2, 3};
    assert(set_power_series_compose(f, s)[3] == 6);
}
```

## Example

<!-- verify-run -->
```cpp
#include "math/modint.hpp"
#include "math/set_power_series.hpp"

#include <cassert>
#include <vector>

int main() {
    using Mint = m1une::math::modint998244353;

    std::vector<Mint> logarithm(8);
    logarithm[1] = 2;
    logarithm[2] = 3;
    logarithm[4] = 5;

    auto series = m1une::math::set_power_series_exp(logarithm);
    auto restored = m1une::math::set_power_series_log(series);
    assert(restored == logarithm);
}
```
