---
title: Offline Stride Additions
documentation_of: ../../../algo/offline/stride_additions.hpp
---

## Overview

Use `m1une::algo::stride_additions` when each update adds a constant at
regularly spaced positions. Only the final array is computed. For example,
a periodic event starting at time 2 and repeating every 3 steps until time
10 contributes at 2, 5 and 8.

## Interface

`StrideAddition<T>` is an aggregate with fields `int left, right, step` and
`T value` in that order. Require `0 <= left <= right <= n` and `step > 0`.
Each update adds `value` at every `left + k * step < right` for $k \ge 0$.
An empty range has no effect. The update count $Q$ must fit in `int`.

`T` supports commutative addition, `+=` and `-=` with zero `T{}`.
Built-in signed integers use unsigned arithmetic for cancellation. Choose
a type wide enough for the final entries.

| Function | Description | Time | Space |
| --- | --- | --- | --- |
| `template<class T> std::vector<T> stride_additions(int n, const std::vector<StrideAddition<T>>& updates)` | Returns the length-`n` array obtained by applying all updates to zeros. The input stays unchanged. | $O(n\sqrt Q+n+Q)$ | $O(n+Q)$ |

## Example

<!-- verify-run -->
```cpp
#include "algo/offline/stride_additions.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<m1une::algo::StrideAddition<int>> updates;
    updates.push_back({2, 10, 3, 5});
    updates.push_back({1, 8, 2, -2});
    auto a = m1une::algo::stride_additions(10, updates);
    assert(a == std::vector<int>({0, -2, 5, -2, 0, 3, 0, -2, 5, 0}));
}
```

## How it works

Steps larger than $\lceil\sqrt Q\rceil$ visit few positions per update.
For each smaller step $d$, the algorithm counts the visits first. If there
are at most $n$, it adds directly. Otherwise a difference array records the
first affected index and the first index of the same progression outside the
range. Accumulating from $d$ positions earlier applies the entire group in
$O(n)$ time plus the cost of reading its updates. The array is reused for
the next step.
