---
title: All Furthest Neighbors of a Convex Polygon
documentation_of: ../../geometry/all_furthest_neighbors.hpp
---

## Overview

`m1une::geometry::all_furthest_neighbors` returns one farthest vertex
for **each** vertex of a strictly convex polygon. Entry `i` is an index
into the input. Ties go to the first maximum encountered at positions
`i+1, i+2, ...` in cyclic input order. For a single farthest pair in an
unordered point set, use [farthest_pair](https://m1une.github.io/m1une_library/geometry/farthest_pair.hpp).

## Requirements

Supply distinct vertices in clockwise or counterclockwise order without
repeating the first vertex at the end. The function assumes strict
convexity and `N <= INT_MAX / 2`. An empty input returns an empty vector,
one vertex returns `{0}`, and two distinct vertices return `{1, 0}`.

`P` may be a [Point](https://m1une.github.io/m1une_library/geometry/point.hpp)
or a record publicly derived from it. Squared distances must fit
`wide_type<T>`, which is signed 128-bit for integral coordinates.
Comparisons use no tolerance. Floating-point rounding near ties can
invalidate the ordering assumed by the search.

## Functions

| Function | Description | Time |
| --- | --- | --- |
| `template <PointRecord P> std::vector<int> all_furthest_neighbors(const std::vector<P>& polygon)` | Returns farthest vertex IDs in input order. | $O(N)$ |
| `template <Coordinate T> std::vector<int> all_furthest_neighbors(const std::vector<Point<T>>& polygon)` | Overload for an explicit coordinate type. | $O(N)$ |

Both overloads use $O(N)$ auxiliary space and leave the polygon unchanged.
Bounds assume constant-time arithmetic.

## Why the search works

Unroll the cyclic order so row $i$ can choose columns $i<j<i+N$.
For $i<h<j<k<i+N$ the diagonals $(i,j)$ and $(h,k)$ cross. By the triangle
inequality their total length exceeds the sum of the two opposite sides
$(i,k)$ and $(h,j)$. If vertex $i$ prefers $k$ over $j$, vertex $h$ does
too. This lets [SMAWK](https://m1une.github.io/m1une_library/convex/monge/smawk.hpp)
find the row maxima using a linear number of distance comparisons.

## Example

<!-- verify-run -->
```cpp
#include "geometry/all_furthest_neighbors.hpp"
#include <cassert>
#include <vector>

int main() {
    using P = m1une::geometry::Point<long long>;
    std::vector<P> polygon = {P(0, 0), P(4, 0), P(4, 3), P(0, 3)};
    auto far = m1une::geometry::all_furthest_neighbors(polygon);
    assert(far == std::vector<int>({2, 3, 0, 1}));
    assert(distance2(polygon[0], polygon[far[0]]) == 25);
}
```
