---
title: Ring Index
documentation_of: ../../utilities/ring_index.hpp
---

## Overview

`m1une::utilities::RingIndex<Index>` represents a circle of $n$ positions
using just its size and the storage slot of logical position zero. It
supports rotation, distances and interval splitting in $O(1)$ time and
space. For a circular container with elements, use
[`Ring<T>`](https://m1une.github.io/m1une_library/utilities/ring.hpp).

Positions $0,1,\ldots,n-1$ run clockwise. The template argument is an
integral index type, defaulting to `int`. Choose a positive size representable
by both `Index` and `long long`. For large circles use `RingIndex ring(1LL << 60)`.
Signed offsets may include `LLONG_MIN` and `LLONG_MAX`.

## Interface

Use logical positions in $[0,n)$ except for signed offsets and the right
endpoint $r$, which can also be $n$. Rotation affects the mapping to storage
slots. Logical distances, neighbors and membership are independent of the head.

| Method | Behavior | Time |
| --- | --- | --- |
| `explicit constexpr RingIndex(Index n, Index head = 0)` | Start with logical position zero in slot `head`, where $0\le\mathrm{head}<n$. | $O(1)$ |
| `constexpr Index size() const` | Return $n$. | $O(1)$ |
| `constexpr Index normalize(long long i) const` | Reduce a signed index into $[0,n)$. | $O(1)$ |
| `constexpr Index operator[](long long i) const` | Storage slot of logical position $i$, including the head shift. | $O(1)$ |
| `constexpr void rotate(long long steps)` | Advance the head by `steps`. Positive steps rotate the logical order left. | $O(1)$ |
| `constexpr Index next(Index i) const`, `constexpr Index prev(Index i) const` | Adjacent clockwise or counterclockwise position. | $O(1)$ |
| `constexpr Index advance(Index i, long long steps) const` | Move clockwise by a signed offset, without changing the head. | $O(1)$ |
| `constexpr Index cw_dist(Index from, Index to) const` | Clockwise distance in $[0,n)$. | $O(1)$ |
| `constexpr Index ccw_dist(Index from, Index to) const` | Counterclockwise distance in $[0,n)$. | $O(1)$ |
| `constexpr Index dist(Index from, Index to) const` | Minimum of the two distances. | $O(1)$ |
| `constexpr bool contains(Index l, Index r, Index x) const` | Whether $x$ belongs to clockwise $[l,r)$. | $O(1)$ |
| `constexpr Ranges split(Index l, Index r) const` | Split clockwise $[l,r)$ into linear storage ranges. Equal endpoints give an empty result. | $O(1)$ |
| `constexpr Ranges split_length(Index start, Index length) const` | Split the next `length` positions including `start`, with $0\le\mathrm{length}\le n$. | $O(1)$ |

## Splitting intervals

`Ranges` owns zero, one or two nonempty half-open intervals in traversal
order. Each `Interval` is a `std::pair<Index, Index>`. Iteration follows
the original clockwise order even for noncommutative products.

| Method of `Ranges` | Result | Time |
| --- | --- | --- |
| `constexpr int size() const`, `constexpr bool empty() const` | Number of intervals or whether there are none. | $O(1)$ |
| `constexpr Interval operator[](int i) const` | Interval $i$ for `0 <= i < size()`. | $O(1)$ |
| `constexpr const Interval* begin() const`, `constexpr const Interval* end() const` | Iterators over the stored intervals. | $O(1)$ |

For $n=8$ and head zero, `split(6, 2)` returns $[6,8)$ followed by
$[0,2)$. Use `split_length(6, 8)` for a full lap beginning at 6.
`split(0, 8)` visits the entire ring and `split(0, 0)` visits nothing.

## Example

Rotate an array, cap a range and query the minimum without moving
any segment tree elements.

<!-- verify-run -->
```cpp
#include "utilities/ring_index.hpp"
#include "acted_monoid/range_chmin_range_min.hpp"
#include "ds/segtree/lazy_segtree.hpp"
#include <algorithm>
#include <cassert>

int main() {
    using AM = m1une::acted_monoid::RangeChminRangeMin<int>;
    std::vector<int> a = {7, 2, 4, 6, 8};
    m1une::ds::LazySegtree<AM> seg(a);
    m1une::utilities::RingIndex ring(5);
    ring.rotate(-1);  // Logical order is now 8, 7, 2, 4, 6.
    assert(ring[0] == 4 && ring[-1] == 3);
    for (auto [l, r] : ring.split(0, 2)) seg.apply(l, r, 5);
    int answer = AM::id();
    for (auto [l, r] : ring.split(4, 2)) answer = std::min(answer, seg.prod(l, r));
    assert(answer == 5);  // Logical positions 4, 0, 1 hold 6, 5, 5.
}
```
