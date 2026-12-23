---
title: Large Factorials and Binomial Coefficients
documentation_of: ../../math/factorial_large.hpp
---

## Overview

Use `m1une::math::factorial_large<Mint>(n)` for one large factorial modulo
a prime. For many queries with the same modulus, build a
`m1une::math::LargeFactorial<Mint>` once. It also computes binomial
coefficients when `n` exceeds the modulus.

If all arguments fit a small table, [Combinatorics](https://m1une.github.io/m1une_library/math/combinatorics.hpp)
gives constant-time queries. For many binomial queries with a small prime,
[Lucas](https://m1une.github.io/m1une_library/math/lucas.hpp) stores every
factorial and inverse factorial below the modulus.

## Requirements

Use a [static modular integer](https://m1une.github.io/m1une_library/math/modint.hpp)
with a 32-bit prime modulus $p$, such as `modint998244353`.
The interpolation uses [shifted samples](https://m1une.github.io/m1une_library/math/fps/shift_sampling_points.hpp)
and inherits the [convolution limits](https://m1une.github.io/m1une_library/math/fps/convolution.hpp#complexity).
All methods require `n >= 0`. Factorials vanish for `n >= p`, while inverse
factorials require `n < p`.

## Methods

For a single query below $p$, let $m=1+\min(n,p-1-n)$. For the reusable
table let $B$ be the largest power of two at most $\sqrt{p-1}$, capped at
2048. For $p\le 4096$ the table uses $B=1$ and direct multiplication.
Write $S=B+\lfloor(p-1)/B\rfloor$ and $D$ for the number of base-$p$
digits of `n`. Times assume fast convolution and constant-time modular
multiplication. Modular inversion costs $O(\log p)$.

| Method | Description | Time |
| --- | --- | --- |
| `template <class Mint> Mint factorial_large(long long n)` | Computes $n!$ without a persistent table. Uses $O(\sqrt m)$ space below $p$. | $O(\sqrt m\log(m+1)+\log p)$ below $p$, otherwise $O(1)$ |
| `LargeFactorial()` | Precomputes factorials at multiples of $B$ in $O(S)$ space. | $O(S\log(S+1))$ |
| `Mint factorial(long long n) const` | Uses a table lookup and at most $B-1$ multiplications. | $O(B)$ |
| `Mint inverse_factorial(long long n) const` | Returns $1/n!$ below $p$. | $O(B+\log p)$ |
| `Mint binom(long long n, long long k) const` | Returns $\binom nk$ by Lucas's theorem, or zero for `k < 0` or `k > n`. | $O(DB+\log p)$ |

## How the table works

For block size $B$, sample the polynomial
$F_d(x)=\prod_{j=1}^{d}(Bx+j)$ at $0,\ldots,d$. Doubling the degree uses
$F_{2d}(x)=F_d(x)F_d(x+d/B)$. At $d=B$, the sample $F_B(i)$ is the product
of the next $B$ integers after $iB$. Prefix products yield $(iB)!$.
The single-query version uses Wilson's theorem near $p-1$ and chooses
a block size near the square root of the shorter distance.

## Example

<!-- verify-run -->
```cpp
#include "math/factorial_large.hpp"
#include "math/modint.hpp"
#include <cassert>

int main() {
    using Mint = m1une::math::modint998244353;
    const long long p = Mint::mod();
    assert(m1une::math::factorial_large<Mint>(p - 1) == Mint(-1));
    const m1une::math::LargeFactorial<Mint> table;
    assert(table.factorial(100000001) == table.factorial(100000000) * Mint(100000001));
    assert(table.binom(p + 5, p + 2) == Mint(10));
}
```
