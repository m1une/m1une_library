---
title: Static Rectangle Count
documentation_of: ../../../ds/range_query/static_rectangle_count.hpp
---

## Overview

`m1une::ds::StaticRectangleCount<X, Y>` counts points in half-open rectangles
`[left, right) × [lower, upper)`. Each input point counts once, including
identical copies. Both bounds on x use the first position at or above the
bound, so all points at `left` are eligible and all points at `right` are excluded.

The structure sorts points by x and builds a
[WaveletMatrix](https://m1une.github.io/m1une_library/ds/wavelet_matrix/wavelet_matrix.hpp)
over compressed y-coordinates. For both counts and weight sums, use
[StaticRectangleSum](https://m1une.github.io/m1une_library/ds/range_query/static_rectangle_sum.hpp).

## Requirements

`Y` defaults to `X`. Both coordinate types must provide a strict weak ordering
through `<`. The aliases `x_type`, `y_type` and `point_type` denote `X`, `Y` and
`std::pair<X, Y>`. Parallel vectors must have the same size.

## Operations

| Method | Description | Complexity |
| --- | --- | --- |
| `StaticRectangleCount()` | Constructs an empty structure. | $O(1)$ |
| `explicit StaticRectangleCount(const std::vector<point_type>& points)` | Builds from pairs in any order. | $O(N\log N)$ |
| `StaticRectangleCount(const std::vector<X>& x_coordinates, const std::vector<Y>& y_coordinates)` | Builds from parallel vectors. | $O(N\log N)$ |
| `void build(std::vector<point_type> points)` | Replaces all points. | $O(N\log N)$ |
| `void build(const std::vector<X>& x_coordinates, const std::vector<Y>& y_coordinates)` | Replaces all points from parallel vectors. | $O(N\log N)$ |
| `int size() const` | Returns the number of points including duplicates. | $O(1)$ |
| `bool empty() const` | Returns whether there are no points. | $O(1)$ |
| `int count(const X& left, const X& right, const Y& lower, const Y& upper) const` | Counts points in the rectangle without modifying the index. | $O(\log N)$ |

For $N$ points the structure uses $O(N)$ machine words, including packed
bitvectors. Require `left <= right` and `lower <= upper`. Empty rectangles return zero.

## Example

<!-- verify-run -->
```cpp
#include "ds/range_query/static_rectangle_count.hpp"

#include <cassert>
#include <vector>

int main() {
    using Query = m1une::ds::StaticRectangleCount<int>;
    std::vector<Query::point_type> points;
    points.emplace_back(2, 1);
    points.emplace_back(1, 3);
    points.emplace_back(1, 1);
    points.emplace_back(1, 1);

    const Query query(points);
    assert(query.count(1, 2, 1, 4) == 3);
    assert(query.count(1, 2, 1, 3) == 2);
    assert(query.count(1, 1, 1, 4) == 0);
}
```
