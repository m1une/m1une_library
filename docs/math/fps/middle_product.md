---
title: Middle Product
documentation_of: ../../../math/fps/middle_product.hpp
---

## Overview

Compute the dot product of a fixed kernel with every full window of a
sequence. For input lengths $N$ and $M$, the result at position $i$ is

$$
c_i=\sum_{j=0}^{M-1}\mathrm{values}_{i+j}\,\mathrm{kernel}_j
\qquad (0\le i\le N-M).
$$

Pass the kernel in its original order. This is useful for sliding weighted
sums and transposed polynomial multiplication.

## Interface

| Function in `m1une::fps` | Result | Time |
| --- | --- | --- |
| `template <class Mint> std::vector<Mint> middle_product(const std::vector<Mint>& values, const std::vector<Mint>& kernel)` | All complete window scores. Both inputs stay unchanged. | $O(N\log(N+1)+1)$ with fast convolution |

An empty kernel gives $N+1$ zeroes. A longer kernel than the input gives an
empty vector. Otherwise set $R=N-M+1$. If $\min(M,R)\le 32$, direct
evaluation takes $O(MR)$ time. Space including the result is $O(N+1)$.

Use the modular integer types supported by
[`convolution`](https://m1une.github.io/m1une_library/math/fps/convolution.hpp#complexity).
With a static prime modulus supporting the next power of two $L\ge N$,
a cyclic product of length $L$ suffices. After reversing the kernel,
all coefficients wrapping around land before index $M-1$, outside the
requested slice $[M-1,N)$. Otherwise the ordinary convolution limits and
costs apply to the full product of length $N+M-1$.

## Example

<!-- verify-run -->
```cpp
#include "math/fps/middle_product.hpp"
#include <cassert>
#include <vector>

int main() {
    using Mint = m1une::math::modint998244353;
    std::vector<Mint> a = {1, 3, 2, 5}, weights = {2, 1};
    auto score = m1une::fps::middle_product(a, weights);
    const std::vector<Mint> expected = {5, 8, 9};
    assert(score == expected);
}
```
