---
title: Linear RMQ
documentation_of: ../../../ds/range_query/linear_rmq.hpp
---

## Overview

`m1une::ds::LinearRMQ<T>` builds an immutable array index in $O(N)$ time and
space. It answers minimum and leftmost minimum position queries in $O(1)$.
Use a [sparse table](https://m1une.github.io/m1une_library/ds/range_query/sparse_table.hpp)
for other idempotent operations or queries that include empty ranges.

## Requirements and behavior

The length must fit in `int`. Values must have a strict weak ordering under
`<`. Equal minima keep the smallest index. Passing an lvalue copies the input,
and passing an rvalue transfers its storage. Returning a value from `prod`
requires copying it. Bounds assume constant-time comparisons and copies.

Both queries require `0 <= l < r <= size()` and leave the index unchanged.
A default-constructed or empty index supports `size`, `empty` and `values`.

## Methods

| Method | Description | Complexity |
| --- | --- | --- |
| `LinearRMQ()` | Constructs an empty index. | $O(1)$ |
| `explicit LinearRMQ(std::vector<T> values)` | Builds the index. | $O(N)$ |
| `int size() const` | Returns the array length. | $O(1)$ |
| `bool empty() const` | Tests whether the array is empty. | $O(1)$ |
| `const std::vector<T>& values() const` | Returns a read-only reference to the original values. | $O(1)$ |
| `int argmin(int l, int r) const` | Returns the first minimum's zero-based index in `[l, r)`. | $O(1)$ |
| `T prod(int l, int r) const` | Returns the minimum value in `[l, r)`. | $O(1)$ |

## Example

<!-- verify-run -->
```cpp
#include "ds/range_query/linear_rmq.hpp"
#include <cassert>

int main() {
    const m1une::ds::LinearRMQ<int> rmq({5, 2, 8, 2, 3});
    assert(rmq.prod(0, 5) == 2);
    assert(rmq.argmin(0, 5) == 1);
    assert(rmq.argmin(2, 5) == 3);
}
```

## Construction

Each block has $B = \lfloor\log_2 N\rfloor + 1$ positions, except possibly
the last. A monotone stack records suffix minima for every block prefix in one
unsigned word. Each position enters once and leaves at most once. Masking off
positions before the query start and finding the lowest set bit gives the
leftmost minimum within a block. A sparse table on block minima covers the
complete blocks between the two ends. Its $O((N/B)\log N)$ entries take
linear space and time to build.
