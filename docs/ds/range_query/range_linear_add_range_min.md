---
title: Range Linear Add Range Min
documentation_of: ../../../ds/range_query/range_linear_add_range_min.hpp
---

## Overview

`m1une::ds::RangeLinearAddRangeMin<T>` adds `a*i + b` at every index `i`
in `[l, r)`, then answers minimum and leftmost minimum-position queries.
The index is **absolute**. To add `a*(i-l) + c`, pass `c - a*l` as the
intercept if it fits.

## Requirements and representation

`T` is a signed integer type of up to 64 bits, defaulting to `long long`.
The array length must fit in `int`. Every resulting element must fit in
`T` after each update. The implementation uses signed 128-bit arithmetic
for lazy coefficients, evaluation and slope comparisons. Intermediate
expressions must fit that type.

Each [square-root block](https://m1une.github.io/m1une_library/ds/range_query/sqrt_blocks.hpp)
keeps the lower convex hull of points `(i, value[i])`. Adding a line to
the entire block preserves the hull and changes only two coefficients.
A binary search along this hull finds the leftmost minimum. Partial
updates materialize and rebuild only the affected boundary blocks.

## Methods

Let $B$ be the block size, defaulting to $\lceil\sqrt N\rceil$ for
nonempty input. The structure uses $O(N)$ space. All indices are zero-based.
Updates modify the object in place. Both queries require a nonempty interval.

| Method | Description | Time |
| --- | --- | --- |
| `explicit RangeLinearAddRangeMin(std::vector<T> values, int block_size = -1)` | Builds from the initial values. A nonpositive block size selects the default. | $O(N)$ |
| `int size() const` | Returns the array length. | $O(1)$ |
| `bool empty() const` | Tests whether the array is empty. | $O(1)$ |
| `T get(int i) const` | Reads the current value. | $O(1)$ |
| `void set(int i, T value)` | Assigns the value at `i`. | $O(B)$ |
| `void add(int l, int r, T a, T b)` | Adds `a*i + b` on `[l, r)`. Empty updates have no effect. | $O(B+N/B)$ |
| `T min(int l, int r) const` | Returns the minimum on `[l, r)`. | $O(B+(N/B)\log(B+1))$ |
| `int argmin(int l, int r) const` | Returns the smallest original index attaining that minimum. | $O(B+(N/B)\log(B+1))$ |

## Example

<!-- verify-run -->
```cpp
#include "ds/range_query/range_linear_add_range_min.hpp"
#include <cassert>

int main() {
    m1une::ds::RangeLinearAddRangeMin<> seg({6, 5, 3, 5});
    seg.add(1, 4, -2, 1);  // Values become 6, 4, 0, 0.
    assert(seg.min(0, 4) == 0 && seg.argmin(1, 4) == 2);
    seg.set(2, 9);
    assert(seg.argmin(1, 4) == 3);
}
```
