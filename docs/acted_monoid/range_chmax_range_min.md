---
title: Range Chmax Range Min
documentation_of: ../../acted_monoid/range_chmax_range_min.hpp
---

## Overview

`m1une::acted_monoid::RangeChmaxRangeMin<T, Id>` supports the update
$a_i\gets\max(a_i,v)$ on $[l,r)$ and returns the minimum of a range.
With [`LazySegtree`](https://m1une.github.io/m1une_library/ds/segtree/lazy_segtree.hpp)
both operations take $O(\log n)$ time. A node stores one scalar because
$\max(x,v)$ is monotone in $x$.

## Requirements

Use a totally ordered scalar `T`. The value identity `Id` defaults to
`std::numeric_limits<T>::max()`. Keep all real values strictly below `Id`, including
after updates. The identity represents an empty aggregate and is preserved
by every tag. Initialize the tree from a vector of actual values.

## Interface

Both `value_type` and `operator_type` are `T`. The flags `commutative` and
`operator_commutative` are both `true`. All methods return a value without
mutating their arguments.

| Method | Result | Time |
| --- | --- | --- |
| `static constexpr value_type id()` | `Id` for the empty range. | $O(1)$ |
| `static constexpr value_type op(const value_type& a, const value_type& b)` | `std::min(a, b)`. | $O(1)$ |
| `static constexpr operator_type op_id()` | `std::numeric_limits<T>::lowest()`, the no-op tag. | $O(1)$ |
| `static constexpr operator_type op_comp(const operator_type& f, const operator_type& g)` | `std::max(f, g)` combines two updates. | $O(1)$ |
| `static constexpr value_type mapping(const operator_type& f, const value_type& x)` | `std::max(x, f)` for a real aggregate, `Id` for an empty one. | $O(1)$ |

## Example

<!-- verify-run -->
```cpp
#include "acted_monoid/range_chmax_range_min.hpp"
#include "ds/segtree/lazy_segtree.hpp"
#include <cassert>
#include <vector>

int main() {
    using AM = m1une::acted_monoid::RangeChmaxRangeMin<int>;
    std::vector<int> a = {8, 10, 3, 6};
    m1une::ds::LazySegtree<AM> seg(a);
    seg.apply(1, 4, 7);  // 8, 10, 7, 7
    assert(seg.prod(1, 4) == 7);
    assert(seg.all_prod() == 7);
}
```
