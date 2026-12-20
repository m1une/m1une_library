---
title: Range Add Range Min Count
documentation_of: ../../acted_monoid/range_add_range_min_count.hpp
---

## Overview

Add a value to every element in $[l,r)$ and query the **minimum and its frequency**.
For $[8,4,8]$, the answer is $(4, 1)$. Adding $-6$ to the middle element
changes the answer to $(-2, 1)$. Empty ranges return `(Id, 0)`.

## Template Parameters

`RangeAddRangeMinCount<T, Id = std::numeric_limits<T>::max(), Compare = std::less<T>, Count = long long>`

`Compare` must preserve the ordering under uniform addition. For a maximum, both the comparator and the identity must change.
See also [`RangeAddRangeMaxCount<T>`](https://m1une.github.io/m1une_library/acted_monoid/range_add_range_max_count.hpp).

All values and composed updates must fit in `T`. The final template argument
`Count` stores the total weight of tied elements. A leaf normally has weight
one. Use a positive interval width after coordinate compression. Choose `int`
for smaller nodes when the sum of weights fits in 32 signed bits.

For example, to keep both fields as `int`, use
`RangeAddRangeMinCount<int, INT_MAX, std::less<int>, int>` with `<climits>`.

## Interface and Complexity

```cpp
using value_type = std::pair<T, Count>;
using operator_type = T;
```

| Method | Description | Complexity |
| --- | --- | --- |
| `static constexpr value_type id()` | Returns the empty value-monoid identity. | $O(1)$ |
| `static constexpr value_type op(const value_type& a, const value_type& b)` | Combines the two aggregates in left-to-right order. | $O(1)$ |
| `static constexpr operator_type op_id()` | Returns the identity update. | $O(1)$ |
| `static constexpr operator_type op_comp(const operator_type& f, const operator_type& g)` | Applies `g` first, then `f`. | $O(1)$ |
| `static constexpr value_type mapping(const operator_type& f, const value_type& x)` | Returns the aggregate after applying `f` without modifying `x`. | $O(1)$ |
| `static constexpr value_type make(const T& val, Count count = 1)` | Creates an aggregate containing `count` copies of `val`. | $O(1)$ |

## Example

<!-- verify-run -->
```cpp
#include <cassert>
#include <vector>
#include "acted_monoid/range_add_range_min_count.hpp"
#include "ds/segtree/lazy_segtree.hpp"

int main() {
    using AM = m1une::acted_monoid::RangeAddRangeMinCount<int>;
    std::vector<AM::value_type> a = {AM::make(8), AM::make(4), AM::make(8)};
    m1une::ds::LazySegtree<AM> seg(a);
    assert(seg.prod(0, 3) == AM::make(4, 1));
    seg.apply(1, 2, -6);
    assert(seg.prod(0, 3) == AM::make(-2, 1));
    assert(seg.prod(1, 1) == AM::id());
}
```
