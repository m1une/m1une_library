---
title: Static Range Mex
documentation_of: ../../../ds/range_query/static_range_mex.hpp
---

## Overview

`m1une::ds::StaticRangeMex` answers online queries on a fixed integer array.
`mex(l, r)` gives the smallest nonnegative integer absent from `[l, r)`.
With `required = k` it gives the first value occurring fewer than $k$ times.
A query may depend on an earlier answer.

## Requirements and behavior

Use a positive `required`. Negative values are ignored. Let $B$ be the
integer quotient of $N$ by $k$. The answer is at most $B$, so large keys
need no compression. For $B\le 1$, count $\log B$ as constant.
Empty ranges return zero. Indices satisfy `0 <= l <= r <= size()`.
The array length plus one and total node count must fit in `int`.

Each prefix stores the position of the $k$-th most recent occurrence of
each key below $B$, using zero for missing positions and one-based indices
otherwise. In prefix `r` the first key whose position is at most `l` answers
the query. A persistent minimum tree finds that key in one descent.
Construction uses $O(N\log B)$ space. Queries leave all roots unchanged.

## Methods

| Method | Description | Complexity |
| --- | --- | --- |
| `StaticRangeMex()` | Creates an empty index. | $O(1)$ |
| `template <std::integral T> explicit StaticRangeMex(const std::vector<T>& values, int required = 1)` | Builds all prefix versions. | $O(N\log B)$ |
| `int size() const` | Returns the array length. | $O(1)$ |
| `bool empty() const` | Tests whether the array is empty. | $O(1)$ |
| `int mex(int l, int r) const` | Returns the first value below the required frequency in `[l, r)`. | $O(\log B)$ |

## Example

<!-- verify-run -->
```cpp
#include "ds/range_query/static_range_mex.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a = {0, 1, 0, 3, -4};
    m1une::ds::StaticRangeMex index(a), twice(a, 2);
    assert(index.mex(0, 5) == 2);
    assert(index.mex(1, 2) == 0);
    assert(twice.mex(0, 5) == 1);
}
```
