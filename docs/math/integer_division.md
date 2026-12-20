---
title: Integer Division and Remainders
documentation_of: ../../math/integer_division.hpp
---

## Overview

Use `m1une::math` for integer division rounded down or up, including when
either input is negative. For example, $5/(-2)=-2.5$ rounds down to $-3$
and up to $-2$. The floor remainder is $-1$ because $5=(-2)(-3)-1$.

## Functions

| Signature | Result | Time |
| --- | --- | --- |
| `template <class T> constexpr T floor_div(T x, T y)` | $\lfloor x/y\rfloor$ | $O(1)$ |
| `template <class T> constexpr T ceil_div(T x, T y)` | $\lceil x/y\rceil$ | $O(1)$ |
| `template <class T> constexpr std::pair<T, T> floor_divmod(T x, T y)` | $(q,r)$ with $q=\lfloor x/y\rfloor$ and $x=qy+r$ | $O(1)$ |

Use the same signed or unsigned integer type `T` for both arguments.
`bool` is excluded. The divisor must be nonzero and the quotient must fit
in `T`. In particular, do not divide the minimum signed value by $-1$.
A nonzero remainder has the sign of $y$ and magnitude below $\lvert y\rvert$.
All three functions use $O(1)$ space and leave the inputs unchanged.

## Example

<!-- verify-run -->
```cpp
#include "math/integer_division.hpp"
#include <cassert>
#include <climits>

int main() {
    using namespace m1une::math;
    static_assert(ceil_div(INT_MAX, 2) == INT_MAX / 2 + 1);
    static_assert(floor_div(-5, 2) == -3);
    auto [q, r] = floor_divmod(5, -2);
    assert(q == -3 && r == -1);
}
```

[Integer arithmetic](https://m1une.github.io/m1une_library/math/integer_arithmetic.hpp)
also includes this header. With the [contest template](https://m1une.github.io/m1une_library/guide.html#contest-template),
`floor`, `ceil`, `divmod` and `bmod` use the same rounding rules.
