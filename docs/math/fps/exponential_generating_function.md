---
title: Exponential Generating Functions and Binomial Convolution
documentation_of: ../../../math/fps/exponential_generating_function.hpp
---

## Overview

`to_egf(a)` builds the exponential generating function
$A(x)=\sum_i a_i x^i/i!$ as a
[`FormalPowerSeries`](https://m1une.github.io/m1une_library/math/fps/formal_power_series.hpp).
Use ordinary series operations on it, then call `from_egf` to recover the
counts. In particular, a product assigns $i$ of $k$ distinct labels to the
first object and the rest to the second. Its counts are

$$
c_k=\sum_{i=0}^k \binom{k}{i}a_i b_{k-i}.
$$

## Interface

All functions are in `m1une::fps` and take sequences by value. Pass
`std::move` to reuse an input buffer. Let $N$ be the length of a single
sequence and $L$ the output length for a convolution of two sequences.

| Signature | Result | Time |
| --- | --- | --- |
| `template <class Mint> FormalPowerSeries<Mint> to_egf(std::vector<Mint> values)` | Divide entry $i$ by $i!$. | $O(N+1)$ |
| `template <class Mint> FormalPowerSeries<Mint> to_egf(std::vector<Mint> values, const math::Combinatorics<Mint>& comb)` | Reuse inverse factorials from `comb`. | $O(N+1)$ |
| `template <class Mint> std::vector<Mint> from_egf(std::vector<Mint> coefficients)` | Multiply entry $i$ by $i!$. | $O(N+1)$ |
| `template <class Mint> std::vector<Mint> from_egf(std::vector<Mint> coefficients, const math::Combinatorics<Mint>& comb)` | Reuse factorials from `comb`. | $O(N+1)$ |
| `template <class Mint> std::vector<Mint> binomial_convolution(std::vector<Mint> a, std::vector<Mint> b)` | Return the binomial sums $c_k$, treating missing terms as zero. | $O(L\log(L+1)+1)$ with fast convolution |
| `template <class Mint> std::vector<Mint> binomial_transform(std::vector<Mint> values, std::type_identity_t<Mint> shift = 1)` | Multiply the EGF by $e^{sx}$ and recover the first $N$ counts. | $O(N\log(N+1)+1)$ with fast convolution |
| `template <class Mint> std::vector<Mint> inverse_binomial_transform(std::vector<Mint> values, std::type_identity_t<Mint> shift = 1)` | Undo the transform with the same shift $s$. | $O(N\log(N+1)+1)$ with fast convolution |

Use a prime modulus $p$ with $N\le p$ and $L\le p$. If supplied,
[`comb`](https://m1une.github.io/m1une_library/math/combinatorics.hpp)
must cover index $N-1$ for nonempty inputs. Both conversions preserve
length and use constant extra space beyond their argument and result.
Binomial convolution returns an empty vector if either input is empty.
Otherwise $L=|a|+|b|-1$ and the usual
[convolution limits and costs](https://m1une.github.io/m1une_library/math/fps/convolution.hpp#complexity)
apply. It takes $O(L)$ working space.

## Binomial transform

Let $s=$ `shift`. The forward and inverse transforms preserve the input
length and use $O(N+1)$ working space. Their formulas are

$$
b_n=\sum_{i=0}^n\binom{n}{i}s^{n-i}a_i,\qquad
a_n=\sum_{i=0}^n\binom{n}{i}(-s)^{n-i}b_i.
$$

The default $s=1$ gives the usual binomial transform and inclusion-exclusion
inverse. In particular, the inverse of $f(0), f(1), \ldots$ gives the
forward differences $\Delta^n f(0)$. For a polynomial these are $n!$ times
its [falling factorial coefficients](https://m1une.github.io/m1une_library/math/fps/multipoint_evaluation.hpp#newton-basis-conversion).

## Example

<!-- verify-run -->
```cpp
#include "math/fps/exponential_generating_function.hpp"
#include <cassert>
#include <vector>

int main() {
    using Mint = m1une::math::modint998244353;
    using namespace m1une::fps;
    std::vector<Mint> a = {1, 1, 1};
    auto f = to_egf(a);
    assert(f[2] * 2 == 1 && from_egf(f) == a);
    auto c = binomial_convolution(a, a);
    assert(c[2] == 4);  // 1 + 2 + 1
    std::vector<Mint> squares = {0, 1, 4, 9};
    std::vector<Mint> differences = {0, 1, 2, 0};
    assert(inverse_binomial_transform(squares) == differences);
    assert(binomial_transform(differences) == squares);

    // Set partitions have EGF exp(exp(x) - 1).
    std::vector<Mint> block = {0, 1, 1, 1, 1};
    auto bell = from_egf(to_egf(block).exp());
    assert(bell[4] == 15);
}
```
