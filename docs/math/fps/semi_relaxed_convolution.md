---
title: Semi-Relaxed Convolution
documentation_of: ../../../math/fps/semi_relaxed_convolution.hpp
---

## Overview

Use `m1une::fps::SemiRelaxedConvolution<Mint>` when one factor is fixed
and each term of the other factor can depend on earlier outputs. Given
a kernel $a$ of length $K$, call `push(b)` at index $n$ to append $b_n=b$
and immediately get

$$
c_n=\sum_{0\le i<K,\ i\le n} a_i b_{n-i}.
$$

The stream can grow past $K$. An empty kernel gives only zeroes. For
two growing inputs, use [`RelaxedConvolution`](https://m1une.github.io/m1une_library/math/fps/relaxed_convolution.hpp).

## Methods

Let $N$ be the number of pushes, and $L=\min(N,K)+2$. The constructor
takes ownership of a copy of the kernel. Pass `std::move(kernel)` to transfer
its buffer. A nonnegative `capacity` is an optional allocation hint.

| Method | Behavior | Time |
| --- | --- | --- |
| `explicit SemiRelaxedConvolution(std::vector<Mint> kernel, int capacity = 0)` | Set the fixed kernel and start with an empty stream. | $O(K+1)$ including a copy, plus allocation |
| `void reserve(int capacity)` | Reserve input and result buffers, preserving the stream. | $O(N+1)$ plus allocation |
| `Mint push(Mint value)` | Append one term and return the next product coefficient. | Amortized $O(\log^2 L)$ |
| `int size() const` | Number of pushes since construction or the last clear. | $O(1)$ |
| `bool empty() const` | Whether the stream is empty. | $O(1)$ |
| `const std::vector<Mint>& kernel() const` | Read the original fixed kernel. | $O(1)$ |
| `Mint operator[](int i) const` | Read the finalized coefficient at `0 <= i < size()`. | $O(1)$ |
| `std::span<const Mint> coefficients() const` | Read-only view of the finalized prefix. | $O(1)$ |
| `void clear()` | Restart with the same kernel, cached transforms and buffer capacities. | $O(N+1)$ |

Obtain a new coefficient view after `push`, `reserve` or `clear`.
The total time for $N$ pushes is $O(N\log^2 L)$. A push at a block
boundary can cost $O(L\log L)$ plus any buffer reallocation. Memory is
$O(N+K)$ plus retained or reserved capacity.

Use a static prime modulus such as `modint998244353` or `modint1000000007`.
`DynamicModInt` works with a fixed modulus for the lifetime of the object.
Size, kernel length and capacity are limited to $2^{30}$ by index arithmetic.

At each power-of-two block size $w$ the first $2w$ kernel entries, padded
with zeros, are transformed at most once when the modulus supports that
NTT length. Each new block then needs one forward and one inverse transform.
Block sizes stop growing once a block spans the kernel. If the transform
is unavailable, the [ordinary convolution limits and costs](https://m1une.github.io/m1une_library/math/fps/convolution.hpp#complexity)
apply to inputs of lengths $w$ and $\min(2w,K)$. The time bounds assume
fast convolution.

## Example

To generate $b_0=1$ and $b_{n+1}=b_n+b_{n-1}$ with $b_{-1}=0$, feed each
output back into the next call.

<!-- verify-run -->
```cpp
#include "math/fps/semi_relaxed_convolution.hpp"
#include <cassert>

int main() {
    using Mint = m1une::math::modint998244353;
    m1une::fps::SemiRelaxedConvolution<Mint> product({1, 1});
    Mint b = 1;
    for (int i = 0; i < 5; ++i) b = product.push(b);
    assert(b == 8 && product[2] == 3);
    product.clear();
    assert(product.push(4) == 4);
}
```
