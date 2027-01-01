---
title: Range Linear Add Range Min
documentation_of: ../../../ds/range_query/range_linear_add_range_min.hpp
---

## Overview

`m1une::ds::RangeLinearAddRangeMin<T>` adds `a*i + b` at every index `i`
in `[l, r)`, then answers minimum and leftmost minimum-position queries.
The index is **absolute**. To add `a*(i-l) + c`, pass `c - a*l` as the
intercept if it fits. For example, `add(3, 6, 2, -1)` adds $5,7,9$.
The [linear acted monoids](https://m1une.github.io/m1une_library/acted_monoid/concept.hpp#affine-functions-and-arithmetic-progressions)
use an offset from the left endpoint, so their tag for this progression
is `{2, 5}`.

## Requirements and representation

`T` is a signed integer type of up to 64 bits, defaulting to `long long`.
The array length must fit in `int`. Every resulting element must fit in
`T` after each update. The implementation uses signed 128-bit arithmetic
for lazy coefficients, evaluation and slope comparisons. Intermediate
expressions must fit that type.

Represent each element by the point $(i,A_i)$. Each internal node of a
segment tree stores just the lower common tangent between the two child
hulls, as an edge joining one point in each child. Adding a line to the
whole interval preserves the endpoints of this edge, so the node can
defer the update using two coefficients.

* For a partial update, rebuild each affected ancestor by finding a new
  tangent. One step discards half of one child interval. This costs
  $O(\log k)$ for a node covering $k$ elements.
* For a fully covered query node, follow the right child if the edge
  slopes down to the right. Otherwise follow the left child. A horizontal
  edge goes left to preserve the smallest index. Queries carry pending
  coefficients as they descend and never modify the tree.
* Both operations visit $O(\log N)$ boundary or fully covered nodes.
  Building bottom-up costs $O(N)$ because the sum over heights of
  $O(Nh/2^h)$ is linear.

See the [Library Checker reference solution](https://github.com/yosupo06/library-checker-problems/blob/master/data_structure/range_linear_add_range_min/sol/correct.cpp)
for the same bridge search.

## Methods

For an array of length $N$, the structure uses $O(N)$ space. All indices are
zero-based. Updates modify the object in place. Both minimum queries
require a nonempty interval.

| Method | Description | Time |
| --- | --- | --- |
| `explicit RangeLinearAddRangeMin(std::vector<T> values)` | Builds from the initial values. | $O(N)$ |
| `int size() const` | Returns the array length. | $O(1)$ |
| `bool empty() const` | Tests whether the array is empty. | $O(1)$ |
| `T get(int i) const` | Reads the current value. | $O(\log N)$ |
| `void set(int i, T value)` | Assigns the value at `i`. | $O(\log^2 N)$ |
| `void add(int l, int r, T a, T b)` | Adds `a*i + b` on `[l, r)`. Empty updates have no effect. | $O(\log^2 N)$ |
| `T min(int l, int r) const` | Returns the minimum on `[l, r)`. | $O(\log^2 N)$ |
| `int argmin(int l, int r) const` | Returns the smallest original index attaining that minimum. | $O(\log^2 N)$ |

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
