---
title: Integer Roots and Powers
documentation_of: ../../math/integer_arithmetic.hpp
---

## Overview

This header includes [integer division](https://m1une.github.io/m1une_library/math/integer_division.hpp)
(`floor_div`, `ceil_div` and `floor_divmod`) and provides exact integer roots and powers. All functions are
`constexpr`. Square roots return the same integer type as the input.

```cpp
isqrt(value);
ceil_sqrt(value);
floor_kth_root(value, degree);
ipow(base, exponent);
checked_ipow(base, exponent);
```

The descriptive aliases `floor_sqrt`, `integer_pow`, and
`checked_integer_pow` are also available.

All functions accept standard integral types except `bool`. Root inputs must be
non-negative. The degree passed to `floor_kth_root` must be positive, and power
exponents must be unsigned integers.

## Square Root

Let $n$ be the nonnegative input `value`. The table assumes fixed-width
integer arithmetic and IEEE 754 binary64 `double`.

| Function | Result | Runtime | Constant evaluation |
| --- | --- | --- | --- |
| `isqrt(value)` | $\lfloor\sqrt n\rfloor$ | $O(1)$ | $O(\log n)$ |
| `floor_sqrt(value)` | Alias of `isqrt` | $O(1)$ | $O(\log n)$ |
| `ceil_sqrt(value)` | $\lceil\sqrt n\rceil$ | $O(1)$ | $O(\log n)$ |

The runtime bounds apply to types up to 64 bits and to 128-bit integers.
You can pass `int` or `long long` directly. The aliases `i128` and `u128`
from `template.hpp` also work when the standard library recognizes the
underlying types as `std::integral`.

At runtime, `std::sqrt` gives an initial estimate. For large 128-bit inputs,
one approximate Newton step reduces the error using a 64-bit division.
Integer comparisons then enforce $r^2 \le n < (r+1)^2$ without squaring
an out-of-range candidate. This also handles values just below a square,
such as $10^{18}-1$, whose square root can round up to $10^9$ in `double`.

Constant evaluation and other integer widths use integer binary search in
$O(\log n)$ time.

## K-th Root

Let $n$ be the nonnegative input `value` and $k$ the positive `degree`.
The result is the largest integer $r$ with $r^k \le n$. The degree may be
signed or unsigned.

| Exact signature | Result | Runtime |
| --- | --- | --- |
| `template <std::integral T, std::integral Degree> constexpr T floor_kth_root(T value, Degree degree)` | $\lfloor n^{1/k}\rfloor$ | $O(c\log k)$ |

Degree $1$ returns $n$ and degree $2$ calls `isqrt`. For $n > 0$, the
answer is $1$ whenever $k$ reaches the bit width of $n$.

For $k \ge 3$, the bit width can narrow the answer to a few small integers.
Otherwise the runtime implementation uses `std::cbrt` for cube roots and
`std::pow` for other roots. When $k$ is a power of two and the input type
has at most 64 bits, repeated integer square roots give the exact answer.

`checked_ipow` verifies floating-point estimates. An overflowing power is always
larger than $n$. For example, `floor_kth_root(999999999999999999LL, 3)`
returns $999999$ even if the floating-point estimate rounds up to $10^6$.

The runtime bound assumes fixed-width arithmetic up to 128 bits. Here $c$
counts the initial candidate and any integer corrections. Typically $c$ is
one or two.
Constant evaluation uses integer arithmetic and takes $O(\log n)$ time.
Both paths use $O(1)$ extra space.

## Integer Power

| Function | Result | Complexity |
| --- | --- | --- |
| `ipow(base, exponent)` | Exact `base` raised to `exponent` | $O(\log \mathrm{exponent})$ |
| `integer_pow(base, exponent)` | Alias of `ipow` | $O(\log \mathrm{exponent})$ |
| `checked_ipow(base, exponent)` | The power, or `std::nullopt` on overflow | $O(\log \mathrm{exponent})$ |
| `checked_integer_pow(base, exponent)` | Alias of `checked_ipow` | $O(\log \mathrm{exponent})$ |

`ipow` requires the result to fit in the base type and asserts this condition
in debug builds. Use `checked_ipow` when overflow is possible.

As usual, every nonzero integer to exponent zero is one. This library also
defines zero to exponent zero as one, which is convenient for binary
exponentiation and combinatorial formulas.

## Example

```cpp
#include "math/integer_arithmetic.hpp"

#include <iostream>

int main() {
    std::cout << m1une::math::isqrt(20LL) << "\n";      // 4
    std::cout << m1une::math::ceil_sqrt(20LL) << "\n"; // 5
    std::cout << m1une::math::floor_kth_root(1000ULL, 3) << "\n"; // 10
    std::cout << m1une::math::ipow(3LL, 10U) << "\n";  // 59049

    auto large = m1une::math::checked_ipow(10LL, 19U);
    if (!large) std::cout << "overflow\n";
}
```
