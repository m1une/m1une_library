---
title: Distinct Colors Covering Each Position
documentation_of: ../../../algo/sequence/interval_distinct_counts.hpp
---

## Overview

Given Q colored half-open intervals, count how many different colors cover
each integer position in `[0, n)`. Repeated coverage of a position by the
same color contributes one. The function processes all intervals offline.

In `m1une::algo`, the aggregate `template <class Color = int> struct ColoredInterval`
has fields `int l, r` and `Color color`. Construct it in constant time for
constant-time color construction. Require `0 <= l <= r <= n < INT_MAX`
and Q fitting in `int`. Empty intervals are ignored. Colors must be sortable
using a strict weak ordering by `<`. Equivalent keys represent the same color.

## Functions

| Signature | Behavior | Time |
| --- | --- | --- |
| `template <class Color = int> std::vector<int> interval_distinct_counts(int n, std::vector<ColoredInterval<Color>> intervals)` | Return n counts indexed by position. Sort the by-value argument. | $O(n+Q\log(Q+1))$ |

The scan groups intervals by color and left endpoint. Within a group it
adds only the newly covered suffix of each interval to a difference array.
Total storage including input and output is $O(n+Q)$. Pass
`std::move(intervals)` when the original interval vector can be consumed.

## Example

<!-- verify-run -->
```cpp
#include "algo/sequence/interval_distinct_counts.hpp"
#include <cassert>
#include <vector>

int main() {
    using namespace m1une::algo;
    std::vector<ColoredInterval<>> intervals;
    intervals.push_back({0, 3, 7});
    intervals.push_back({1, 4, 7});
    intervals.push_back({2, 5, -1});
    auto counts = interval_distinct_counts(6, intervals);
    std::vector<int> expected{1, 1, 2, 2, 1, 0};
    assert(counts == expected);
}
```
