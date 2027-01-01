---
title: Convolution
documentation_of: ../../../math/fps/convolution.hpp
---

## Overview

Fast polynomial convolution for static modular integer types such as
`m1une::math::modint998244353`.

When an input depends on earlier outputs, use
[`RelaxedConvolution`](https://m1une.github.io/m1une_library/math/fps/relaxed_convolution.hpp)
to compute the product one coefficient at a time.

For exact signed `long long` coefficients rather than modular coefficients,
use [`convolution_ll`](https://m1une.github.io/m1une_library/math/fps/convolution_ll.hpp).

The implementation automatically chooses between:

* a quadratic loop for small inputs;
* one NTT convolution when the modulus supports the required transform length;
* block NTT convolution under `998244353` when the result is longer than
  $2^{23}$ coefficients;
* three NTT convolutions plus CRT reconstruction for moduli such as
  `1000000007`.

For modulus $998244353$, GCC builds on x86 can dispatch to AVX2 kernels
at runtime. Define `M1UNE_FPS_DISABLE_X86_SIMD` before including this header
to force the scalar implementation.

## Interface

```cpp
template <class Mint>
std::vector<Mint> convolution(
    const std::vector<Mint>& a,
    const std::vector<Mint>& b);

template <class Mint>
std::vector<Mint> convolution_naive(
    const std::vector<Mint>& a,
    const std::vector<Mint>& b);

template <class Mint>
std::vector<Mint> convolution_ntt(
    const std::vector<Mint>& a,
    const std::vector<Mint>& b);
```

`convolution(a, b)[k]` is the sum of `a[i] * b[j]` over all `i + j = k`.
If either input is empty, the result is empty.

`convolution_ntt` directly selects the single-NTT implementation. Both inputs
must be nonempty, and the smallest power of two at least
`a.size() + b.size() - 1` must divide `Mint::mod() - 1`. Prefer `convolution`
unless this precondition is already known.

## Complexity

Let $A$ and $B$ be the input sizes, $R=A+B-1$, and $L$ be the smallest power of
two with $L\ge R$.

| Function | Time | Memory including result |
|---|---:|---:|
| `convolution_naive` | $O(AB)$ | $O(R)$ for the returned vector |
| `convolution_ntt` | $O(L\log L)$ | $O(L)$ |
| `convolution` (one NTT or CRT) | $O(L\log L)$ | $O(L)$ |

**Transform counts.** For two distinct input vectors the single-modulus
path uses two forward transforms and one inverse. Passing the same vector
twice, as in `convolution(a, a)`, saves one forward transform on this path.
Equal contents in separate vectors do not trigger this shortcut. The CRT
path runs nine transforms plus coefficient reconstruction, even for a
square. When the shorter input has at most 32 coefficients, `convolution`
skips transforms altogether.

All functions return a new vector and do not modify either input. Their
additional memory usage is linear in the processed coefficient count. For
`998244353`, inputs as large as the Library Checker `convolution_mod_large`
limit ($2^{24}$ coefficients each) are split into blocks and processed with
$T=2^{23}$-point NTTs. Let $P$ and $Q$ count the blocks of up to $T/2$
coefficients in the two inputs. This path takes
$O((P+Q)T\log T+PQT)$ time and $O((P+Q)T+R)$ memory including the returned
vector. Under the stated Library Checker bounds, $P,Q\le4$.

For a single NTT convolution under a prime modulus $p$, $L$ must divide
$p-1$. The CRT fallback checks both $L\le 2^{24}$ and

$$
\min(A,B)(p-1)^2 < 167772161 \cdot 469762049 \cdot 754974721.
$$

This bound uses the largest possible residue even if the actual coefficients
are small. For $p=10^9+7$, the length limit already ensures the bound holds.

## Example

```cpp
#include "math/fps/convolution.hpp"
#include "math/modint.hpp"

#include <vector>

using mint = m1une::math::modint998244353;

int main() {
    std::vector<mint> a = {1, 2, 3};
    std::vector<mint> b = {4, 5};
    std::vector<mint> c = m1une::fps::convolution(a, b);
    // c is 4, 13, 22, 15.
}
```
