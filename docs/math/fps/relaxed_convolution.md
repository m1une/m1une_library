---
title: Relaxed Convolution
documentation_of: ../../../math/fps/relaxed_convolution.hpp
---

## Overview

`m1une::fps::RelaxedConvolution<Mint>` multiplies two series as their
coefficients arrive. The call `push(a, b)` at zero-based index $k$ appends
$a_k=a$ and $b_k=b$ and immediately returns

$$
c_k = \sum_{i=0}^k a_i b_{k-i}.
$$

Both next inputs can depend on $c_k$. This is useful for recurrences such
as the Catalan numbers. If both complete inputs are already available,
[`convolution`](https://m1une.github.io/m1une_library/math/fps/convolution.hpp)
computes the full product in one call. If only one input is known in advance,
[`SemiRelaxedConvolution`](https://m1une.github.io/m1une_library/math/fps/semi_relaxed_convolution.hpp)
reuses its transforms and accepts a single coefficient per push.

## Methods

Let $N$ be the number of pairs pushed. No final length is required.
`capacity` is a nonnegative allocation hint. Pushing past it grows the buffers.

| Method | Behavior | Time |
| --- | --- | --- |
| `RelaxedConvolution()` | Start with two empty inputs. | $O(1)$ |
| `explicit RelaxedConvolution(int capacity)` | Start empty and reserve space for `capacity` pairs. | $O(1)$ plus allocation |
| `void reserve(int capacity)` | Reserve input and result space, preserving all coefficients. | $O(N+1)$ plus allocation |
| `Mint push(Mint a, Mint b)` | Append one pair and return the next product coefficient. | Amortized $O(\log^2(N+2))$ |
| `int size() const` | Number of finalized coefficients. | $O(1)$ |
| `bool empty() const` | Whether there are no input pairs. | $O(1)$ |
| `Mint operator[](int i) const` | Read $c_i$ for `0 <= i < size()`. | $O(1)$ |
| `std::span<const Mint> coefficients() const` | Read-only view of all finalized coefficients in increasing degree. | $O(1)$ |
| `void clear()` | Discard both streams, all results and cached transforms. Retain the main buffer capacities. | $O(N+1)$ |

Obtain a fresh view after `push`, `reserve` or `clear`. For finite nonempty
inputs of lengths $A,B$, supply zeros for missing terms and make $A+B-1$
calls to recover the entire product.

## Example

Starting from $C_0=1$, the recurrence
$C_{k+1}=\sum_{i=0}^k C_i C_{k-i}$ feeds the result of each call into
both inputs of the next call.

<!-- verify-run -->
```cpp
#include "math/fps/relaxed_convolution.hpp"
#include <cassert>

int main() {
    using Mint = m1une::math::modint998244353;
    m1une::fps::RelaxedConvolution<Mint> product;
    Mint c = 1;
    for (int i = 0; i < 5; ++i) c = product.push(c, c);
    assert(c == 42);              // C[5]
    assert(product[2] == 5);      // C[3]

    product.clear();
    product.push(1, 3);
    product.push(2, 4);
    product.push(0, 0);
    auto values = product.coefficients();
    assert(values[0] == 3 && values[1] == 10 && values[2] == 8);
}
```

## Requirements and complexity

Use a [modular integer](https://m1une.github.io/m1une_library/math/modint.hpp)
such as `modint998244353` or `modint1000000007`. For `ModInt<p>` use a prime
$p<2^{31}$. `DynamicModInt` uses the CRT fallback. Keep its modulus fixed
throughout a stream.

For $N\le 2^{24}$, the total time is $O(N\log^2(N+1))$ and space is $O(N)$
plus any extra reserved capacity. A single push at a block boundary can take
$O(N\log(N+1))$ time. For longer streams the
[transform limits and blocked convolution costs](https://m1une.github.io/m1une_library/math/fps/convolution.hpp#complexity)
apply to each fallback product. Size and capacity must fit within $2^{30}$.

## How blocks are processed

Each term $a_i b_j$ becomes available at index $\max(i,j)$ and is needed at
index $i+j$. Terms with both indices in the same small block are accumulated
directly. Otherwise there is a unique aligned interval $[n-w,n+w)$ of
power-of-two length with the availability index in its left half and the
output index in its right half. Process these terms just before appending
pair $n$.

* When $n=w$, multiply the first $n$ terms of both inputs cyclically modulo
  $x^n-1$. Subtracting the known low coefficients recovers the high half.
  Cache the two forward transforms, sharing one when the prefixes coincide.
* Otherwise $n\ge 3w$. The other input index is below $2w$. Multiply the
  latest $w$ terms of each input by the opposite prefix of length $2w$.
  Only degrees $[w,2w)$ contribute. A cyclic transform of length $2w$
  sends any wraparound into the unused lower half.

When the modulus cannot support the required transform, ordinary
convolution provides the same coefficients.
