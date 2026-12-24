---
title: Union of Axis-Aligned Rectangles
documentation_of: ../../geometry/rectangle_union_area.hpp
---

## Overview

`rectangle_union_area` returns the area covered by at least one axis-aligned
rectangle. Overlaps are counted once. Coordinates may be negative, rectangles
may touch, and zero-width or zero-height rectangles contribute no area.

The implementation sweeps rectangle edges from left to right. A segment tree
over compressed y-coordinates maintains the total y-length currently covered.
Between consecutive x-events, that length is multiplied by the x-distance.

## Interface

```cpp
template <Coordinate T>
struct AxisAlignedRectangle {
    T left;
    T right;
    T bottom;
    T top;
};

template <Coordinate T>
wide_type<T> rectangle_union_area(
    const std::vector<AxisAlignedRectangle<T>>& rectangles
);
```

| Member / Function | Complexity | Description |
| --- | --- | --- |
| `AxisAlignedRectangle<T>()` | $O(1)$ | Constructs a zero-area rectangle at the origin. |
| `AxisAlignedRectangle<T>(T left_value, T right_value, T bottom_value, T top_value)` | $O(1)$ | Constructs `[left, right]` by `[bottom, top]`. |
| `wide_type<T> rectangle_union_area(const std::vector<AxisAlignedRectangle<T>>& rectangles)` | $O(N\log N)$ time and $O(N)$ memory | Returns the union area without modifying the input. |

The constructor coordinates must satisfy `left <= right` and `bottom <= top`.
This is checked when the area is calculated. Boundary inclusion does not affect
area. The sweep treats rectangles as half-open.

For integral `T` calculations use signed `__int128_t`. Floating-point inputs
use `long double`, and custom coordinate types retain their own arithmetic.
All spans, products and totals must fit that type.

## Example

```cpp
#include "geometry/rectangle_union_area.hpp"

#include <iostream>
#include <vector>

int main() {
    using Rectangle = m1une::geometry::AxisAlignedRectangle<long long>;
    std::vector<Rectangle> rectangles;
    rectangles.emplace_back(0, 4, 0, 3);
    rectangles.emplace_back(2, 6, 1, 5);

    long long area = static_cast<long long>(
        m1une::geometry::rectangle_union_area(rectangles)
    );
    std::cout << area << "\n"; // 24
}
```

## Perimeter and maximum overlap

`RectangleUnionStats<T>` has `wide_type<T> area`, `wide_type<T> perimeter`
and `int max_overlap`. Perimeter includes holes and excludes shared edges.
Maximum overlap counts multiplicities on regions of positive area, so merely
touching along an edge or corner does not increase it. Ignore zero-area
rectangles. All three fields are zero for an empty union.

Each covered run contributes two horizontal sides. At a shared x-coordinate,
apply all entering events before the leaving events. This counts exactly the
vertical sides where coverage changes. Check maximum overlap between groups
of events. Extra profile arrays are allocated only for this call. Space is $O(N)$.

| Signature | Behavior | Time |
| --- | --- | --- |
| `RectangleUnionStats<T> rectangle_union_stats(const std::vector<AxisAlignedRectangle<T>>& rectangles)` | Compute all three values without modifying the input. | $O(N\log(N+1))$ |

<!-- verify-run -->
```cpp
#include "geometry/rectangle_union_area.hpp"
#include <cassert>
int main() {
    using namespace m1une::geometry;
    std::vector<AxisAlignedRectangle<int>> boxes;
    boxes.emplace_back(0, 3, 0, 2);
    boxes.emplace_back(2, 4, 0, 2);
    boxes.emplace_back(4, 5, 0, 2);
    auto stats = rectangle_union_stats(boxes);
    assert(stats.area == 10 && stats.perimeter == 14 && stats.max_overlap == 2);
}
```
