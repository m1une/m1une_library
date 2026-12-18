---
title: Bit Ceil
documentation_of: ../../math/bit_ceil.hpp
---

## Overview

A math utility function that calculates the smallest power of two that is greater than or equal to a given number `n`.

This is frequently used internally to determine the optimal underlying array size for complete binary tree structures (like Segment Trees) so that their length is perfectly aligned to a power of 2.

## Interface

```cpp
template <typename T>
constexpr T bit_ceil(T n);
```

`T` is both the argument and return type. It must be an integer-like type that
supports comparison, left shift, and construction from `1`.

The function returns the smallest power of two greater than or equal to `n`.
If `n <= 1`, it returns `T(1)`. The result must be representable by `T`.

## Complexity

Built-in integer types use `std::bit_ceil` on the corresponding unsigned
type in $O(1)$ time. Custom integer-like types use $O(\log n)$ shifts.
Both paths use $O(1)$ additional memory.

## Example

```cpp
#include "math/bit_ceil.hpp"

#include <iostream>

int main() {
    std::cout << m1une::math::bit_ceil(13) << "\n"; // 16
}
```
