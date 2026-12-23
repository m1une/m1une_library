---
title: Lazy K-d Tree
documentation_of: ../../../ds/range_query/lazy_kd_tree.hpp
---

## Overview

`m1une::ds::LazyKdTree<AM, Coord, K>` applies a common action to active
points in a half-open box and returns the product of their values.
Register all possible point coordinates once. Activate points online with
`set` and deactivate them with `erase`. Each input position has its own
ID, so duplicate coordinates are supported.

For a sequence of insertions, read the queries first and append future
coordinates to `points`. Supply only the initial values. When processing
an insertion, call `set` on its assigned ID. Past actions have no effect on
the newly activated value. For reporting or nearest-neighbor queries see
[KdTree](https://m1une.github.io/m1une_library/ds/range_query/kd_tree.hpp).

## Requirements

- `Coord` defaults to `int` and `K` to `2`. Use a positive dimension,
  ordered coordinates and `point_type = std::array<Coord, K>`. A point `p`
  belongs to `[l, r)` if `l[j] <= p[j] < r[j]` for every dimension.
  Require `l[j] <= r[j]`. The number of registered points must be at most
  `INT_MAX / 2`.
- `AM` satisfies [IsActedMonoid](https://m1une.github.io/m1une_library/acted_monoid/concept.hpp)
  with a commutative product. `T` denotes `AM::value_type` and `F` denotes
  `AM::operator_type`. Actions are independent of position and distribute
  over the product. `op_comp(f, g)` applies `g` first.
- The constructor and `set` accept `T` directly. Other inputs use
  `AM::make(x)`, `AM::make(x, i)` with original ID `i`, or conversion to
  `T`, in that order.

## Methods

Let $N$ count registered points. For fixed dimension and constant-time
monoid operations the tree uses $O(N)$ space. A box operation visits $V$
nodes, including bounding-box checks. Median splits cycle through the
coordinates. In two dimensions a rectangle visits $O(\sqrt N)$ nodes,
in one dimension $O(\log N)$, and in fixed dimension $K>1$ the bound is
$O(N^{1-1/K})$. Construction uses `std::nth_element`.

| Method | Description | Time |
| --- | --- | --- |
| `template <class U = T> explicit LazyKdTree(const std::vector<point_type>& points, const std::vector<U>& values = {})` | Registers the points. The first `values.size()` IDs are active. The remaining IDs start inactive. | $O(N\log N)$ average |
| `int size() const` | Counts registered points. | $O(1)$ |
| `bool empty() const` | Tests whether zero points are registered. | $O(1)$ |
| `int active_count() const` | Counts currently active IDs. | $O(1)$ |
| `bool active(int i) const` | Tests whether ID `i` participates in queries. | $O(1)$ |
| `template <class U = T> void set(int i, const U& value)` | Activates ID `i` or overwrites its current value. | $O(\log N)$ |
| `void erase(int i)` | Deactivates ID `i`, including when already inactive. | $O(\log N)$ |
| `T get(int i) const` | Reads the value or returns `AM::id()` if inactive. | $O(\log N)$ |
| `void apply(const point_type& l, const point_type& r, const F& f)` | Updates active points in the box in place. | $O(V+1)$ |
| `T prod(const point_type& l, const point_type& r) const` | Aggregates active points in the box, returning the identity for an empty result. | $O(V+1)$ |

## Example

<!-- verify-run -->
```cpp
#include "ds/range_query/lazy_kd_tree.hpp"
#include "acted_monoid/range_affine_range_sum.hpp"
#include <cassert>
#include <vector>

int main() {
    using Sum = m1une::acted_monoid::RangeAffineRangeSum<long long>;
    using Tree = m1une::ds::LazyKdTree<Sum>;
    using Point = Tree::point_type;
    std::vector<Point> points = {Point{1, 2}, Point{4, 3}, Point{1, 2}};
    Tree tree(points, std::vector<int>{3, 5});
    tree.apply({0, 0}, {4, 4}, {2, 1});  // Only ID 0 is active in this box.
    tree.set(2, 10);
    assert(tree.prod({0, 0}, {4, 4}).sum == 17);
    tree.erase(0);
    assert(tree.active_count() == 2 && tree.get(2).sum == 10);
}
```
