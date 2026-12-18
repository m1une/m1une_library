---
title: Integer Roots and Powers
documentation_of: ../../math/integer_arithmetic.hpp
---

## Overview

This header provides exact integer roots and powers. All functions are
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

| Function | Exact signature | Result | Complexity |
| --- | --- | --- | --- |
| `floor_kth_root` | `template <std::integral T, std::integral Degree> constexpr T floor_kth_root(T value, Degree degree)` | $\lfloor\mathrm{value}^{1/\mathrm{degree}}\rfloor$ | $O(\log \mathrm{value})$ integer operations |

`value` must be non-negative and `degree` must be positive. Both signed and
unsigned degree types are accepted. Degree `1` returns `value` and degree
`2` calls `isqrt` with the bounds above.
For positive `value`, any degree at least the number of value bits returns `1`.

Candidate powers are compared to `value` using a division bound. No
intermediate multiplication can overflow, including for
`std::numeric_limits<std::uint64_t>::max()`.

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
