---
title: Range Add Range Sum Fenwick Tree
documentation_of: ../../../ds/range_query/range_add_fenwick_tree.hpp
---

## Overview

`m1une::ds::RangeAddFenwickTree<T>` adds a constant to `[l, r)` and
returns prefix or range sums. Two Fenwick aggregates share one traversal
per endpoint. Use the [ordinary Fenwick tree](https://m1une.github.io/m1une_library/ds/range_query/fenwick_tree.hpp)
when updates affect only a single element.

## Requirements

Indices are zero-based and `0 <= N < INT_MAX`. Values form an additive
commutative group with zero `T{}`, addition via `+=`, subtraction, and
multiplication by a nonnegative integer. Modular integers work.
For built-in signed integers, unsigned cells handle intermediate differences
and index products modulo the word size. Each requested result must fit in
`T`. Construction uses $O(N)$ memory.

## Methods

| Method | Description | Time |
| --- | --- | --- |
| `RangeAddFenwickTree()` | Creates an empty array. | $O(1)$ |
| `explicit RangeAddFenwickTree(int n)` | Creates `n` zeros. | $O(N)$ |
| `explicit RangeAddFenwickTree(const std::vector<T>& values)` | Builds from the initial values. | $O(N)$ |
| `int size() const` | Returns the array length. | $O(1)$ |
| `bool empty() const` | Tests for zero length. | $O(1)$ |
| `void add(int l, int r, const T& x)` | Adds `x` to each element of `[l, r)` in place. | $O(\log N)$ |
| `T get(int i) const` | Returns the value at `i`. | $O(\log N)$ |
| `T sum(int r) const` | Sums `[0, r)`. | $O(\log N)$ |
| `T sum(int l, int r) const` | Sums `[l, r)`. An empty range has sum zero. | $O(\log N)$ |

For the difference array $d_i=a_i-a_{i-1}$ with $a_{-1}=0$, a range
addition changes only the two endpoints. The stored aggregates give the
prefix sum $r\sum_{i<r}d_i-\sum_{i<r}i\,d_i$.

## Example

<!-- verify-run -->
```cpp
#include "ds/range_query/range_add_fenwick_tree.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<long long> a = {1, 2, 3, 4};
    m1une::ds::RangeAddFenwickTree tree(a);
    tree.add(1, 4, 5);
    assert(tree.get(2) == 8);
    assert(tree.sum(3) == 16);
    assert(tree.sum(1, 4) == 24);
}
```
