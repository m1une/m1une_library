---
title: Range Update Range Longest True
documentation_of: ../../acted_monoid/range_update_range_longest_true.hpp
---

## Overview

An Acted Monoid designed to solve "Hotel Queries" or contiguous memory allocation problems. It supports range overwrite operations (setting a block to all `true` or all `false`) and queries the **maximum contiguous length** of `true` values in a range.

Because updating an entire segment to `true` simply makes the contiguous length equal to the segment's total length (and updating to `false` makes it `0`), the mapping operation executes in $O(1)$ time by leveraging the `m1une::monoid::LongestTrueNode`.

## Data Structure

* `using value_type = m1une::monoid::LongestTrueNode;`
  The state maintained in each segment tree node:
  * `len`: Total length of the segment.
  * `max_len`: The longest contiguous block of `true`.
  * `l_len`: The length of the contiguous `true` block starting from the left edge.
  * `r_len`: The length of the contiguous `true` block starting from the right edge.
* `using operator_type = std::optional<bool>;`
  An optional boolean representing the overwrite operation. `std::nullopt` represents the identity operation.

`RangeUpdateRangeLongestTrue` uses `long long` for all four lengths. Use `BasicRangeUpdateRangeLongestTrue<int>` to reduce node size when the full length fits in 32 signed bits.

## Interface and Complexity

```cpp
using value_type = m1une::monoid::LongestTrueNode;
using operator_type = std::optional<bool>;
```

| Method | Description | Complexity |
| --- | --- | --- |
| `static constexpr value_type id()` | Returns the empty value-monoid identity. | $O(1)$ |
| `static constexpr value_type op(const value_type& a, const value_type& b)` | Combines the two aggregates in left-to-right order. | $O(1)$ |
| `static constexpr operator_type op_id()` | Returns the identity update. | $O(1)$ |
| `static constexpr operator_type op_comp(const operator_type& f, const operator_type& g)` | Composes updates: apply `g` first, then `f`. | $O(1)$ |
| `static constexpr value_type mapping(const operator_type& f, const value_type& x)` | Returns the aggregate after applying `f`; does not modify `x`. | $O(1)$ |
| `static constexpr value_type make(bool val)` | Creates a one-element aggregate. | $O(1)$ |

Bounds count operations on the stored scalar type as $O(1)$; account for its cost when using a larger numeric type.

## Example

<!-- verify-run -->
```cpp
#include <cassert>
#include "ds/segtree/lazy_segtree.hpp"
#include "acted_monoid/range_update_range_longest_true.hpp"
#include <iostream>
#include <vector>
#include <optional>

using AM = m1une::acted_monoid::RangeUpdateRangeLongestTrue;

int main() {
    // 1 implies the seat is empty (true), 0 implies occupied (false)
    std::vector<bool> A = {true, false, true, true, false, true};
    int N = A.size();

    std::vector<AM::value_type> init_nodes(N);
    for (int i = 0; i < N; ++i) {
        init_nodes[i] = AM::make(A[i]);
    }

    m1une::ds::LazySegtree<AM> seg(init_nodes);

    // Initial longest block of empty seats is 2 (indices 2 to 3)
    assert(seg.all_prod().max_len == 2);
    std::cout << "Max empty block: " << seg.all_prod().max_len << "\n"; // Output: 2

    // Free up seats in range [4, 6) -> {true, false, true, true, true, true}
    seg.apply(4, 6, std::optional<bool>(true));

    // The new longest contiguous block of empty seats is now 4 (indices 2 to 5)
    assert(seg.all_prod().max_len == 4);
    std::cout << "Max empty block: " << seg.all_prod().max_len << "\n"; // Output: 4

    return 0;
}
```
