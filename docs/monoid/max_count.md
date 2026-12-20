---
title: MaxCount Monoid
documentation_of: ../../monoid/max_count.hpp
---

## Overview

A monoid for finding both the **maximum value** and **the frequency (count) of that maximum value** in a range. The underlying `value_type` is `std::pair<T, Count>`, where `first` is the value and `second` is the count.

This is the maximum counterpart to `monoid/min_count.hpp`.

`MaxCount<T, Id = std::numeric_limits<T>::lowest(), Count = long long>`

`Count` defaults to `long long` for large coordinate ranges. Choose `int` as the
last template argument to reduce storage when all counts fit in 32 signed bits.

## Initialization

When initializing a segment tree from an array of elements, use the `make(val)` method to construct a leaf node with a default count of 1.

## Requirements

`std::greater<T>` must define a strict weak ordering. `Id` must be at most
every real element.
Counts are nonnegative and their sums must fit in `Count`. The identity has count
zero, so an empty query is distinguishable from a real occurrence of `Id`.

## Interface and Complexity

```cpp
using value_type = std::pair<T, Count>;
```

| Method | Description | Complexity |
| --- | --- | --- |
| `static constexpr value_type id()` | Returns the identity aggregate representing no elements. | $O(1)$ |
| `static constexpr value_type op(const value_type& a, const value_type& b)` | Combines the two aggregates in left-to-right order. | $O(1)$ |
| `static constexpr value_type make(const T& val, Count count = 1)` | Creates an aggregate containing `count` copies of `val`. | $O(1)$ |

Bounds count operations on the stored scalar type as $O(1)$; account for its cost when using a larger numeric type.

## Example

<!-- verify-run -->
```cpp
#include <cassert>
#include "ds/segtree/segtree.hpp"
#include "monoid/max_count.hpp"
#include <iostream>
#include <vector>

using MaxCountM = m1une::monoid::MaxCount<long long>;

int main() {
    std::vector<long long> A = {3, 9, 4, 9, 5, 9, 1};
    int N = A.size();

    std::vector<MaxCountM::value_type> init_data(N);
    for (int i = 0; i < N; ++i) {
        init_data[i] = MaxCountM::make(A[i]);
    }

    m1une::ds::Segtree<MaxCountM> seg(init_data);

    // Query the range [0, 6) -> Elements: {3, 9, 4, 9, 5, 9}
    // Maximum is 9, it appears 3 times.
    auto [max_val, count] = seg.prod(0, 6);
    assert(max_val == 9 && count == 3);
    std::cout << "Max: " << max_val << ", Count: " << count << "\n"; // Output: Max: 9, Count: 3

    return 0;
}
```
