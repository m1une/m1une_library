---
title: Dense Fenwick Tree 2D
documentation_of: ../../../ds/range_query/dense_fenwick_tree_2d.hpp
---

## Overview

`m1une::ds::DenseFenwickTree2D<T>` supports point additions and rectangle
sums on an $H \times W$ grid. Any cell can be updated immediately. The tree
stores $HW$ cells in one allocation and builds a matrix by propagating
horizontal sums, then vertical sums.

For large coordinate bounds with few update positions, use the
[coordinate-compressed Fenwick tree](https://m1une.github.io/m1une_library/ds/range_query/fenwick_tree_2d.hpp).

## Requirements

Dimensions are nonnegative `int` values and the matrix must be rectangular.
`T` is an additive commutative group with identity `T{}`, in-place addition,
addition and subtraction. For built-in signed integers only the answer needs
to fit in `T`. Internal sums use the corresponding unsigned type.

## Methods

The grid has $H$ rows and $W$ columns. The first coordinate indexes rows
and the second indexes columns. Each pair of bounds is half-open.

| Method | Description | Time |
| --- | --- | --- |
| `DenseFenwickTree2D()` | Creates an empty grid. | $O(1)$ |
| `DenseFenwickTree2D(int h, int w)` | Creates a zero-filled grid. | $O(HW)$ |
| `explicit DenseFenwickTree2D(const std::vector<std::vector<T>>& a)` | Builds from the given rows. An empty input has width zero. | $O(HW)$ |
| `int height() const` | Number of rows. | $O(1)$ |
| `int width() const` | Number of columns. | $O(1)$ |
| `bool empty() const` | True if either dimension is zero. | $O(1)$ |
| `void add(int x, int y, const T& delta)` | Adds `delta` to cell `(x,y)` in place. | $O(\log H\log W)$ |
| `T sum(int x, int y) const` | Sum on `[0,x) × [0,y)`. | $O(\log H\log W)$ |
| `T sum(int x1, int x2, int y1, int y2) const` | Sum on `[x1,x2) × [y1,y2)`. | $O(\log H\log W)$ |

## Example

<!-- verify-run -->
```cpp
#include "ds/range_query/dense_fenwick_tree_2d.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<std::vector<long long>> a = { {1, 2, 3}, {4, 5, 6} };
    m1une::ds::DenseFenwickTree2D<long long> bit(a);
    bit.add(1, 2, -4);
    assert(bit.sum(2, 3) == 17);
    assert(bit.sum(0, 2, 1, 3) == 12);
}
```
