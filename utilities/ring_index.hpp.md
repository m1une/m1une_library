---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: utilities/ring.hpp
    title: Ring
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/utilities/ring.test.cpp
    title: verify/utilities/ring.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/utilities/ring_index.test.cpp
    title: verify/utilities/ring_index.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"utilities/ring_index.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <cassert>\n#include <concepts>\n#include <limits>\n#include <utility>\n\
    \nnamespace m1une::utilities {\n\n// Positions 0,1,...,n-1 run clockwise. No array\
    \ of elements is stored.\ntemplate <std::integral Index = int>\nclass RingIndex\
    \ {\n    Index _n, _head;\n\n    constexpr bool valid(Index i) const {\n     \
    \   return 0 <= i && i < _n;\n    }\n\n   public:\n    using Interval = std::pair<Index,\
    \ Index>;\n\n    // At most two nonempty half-open intervals, in traversal order.\n\
    \    class Ranges {\n        friend class RingIndex;\n        Interval parts[2]{};\n\
    \        int count = 0;\n\n       public:\n        constexpr int size() const\
    \ { return count; }\n        constexpr bool empty() const { return count == 0;\
    \ }\n        constexpr Interval operator[](int i) const {\n            assert(0\
    \ <= i && i < count);\n            return parts[i];\n        }\n        constexpr\
    \ const Interval* begin() const { return parts; }\n        constexpr const Interval*\
    \ end() const { return parts + count; }\n    };\n\n    explicit constexpr RingIndex(Index\
    \ n, Index head = 0) : _n(n), _head(head) {\n        assert(n > 0 && n <= std::numeric_limits<long\
    \ long>::max());\n        assert(valid(head));\n    }\n\n    constexpr Index size()\
    \ const { return _n; }\n\n    constexpr Index normalize(long long i) const {\n\
    \        const auto n = static_cast<long long>(_n);\n        if (0 <= i && i <\
    \ n) return Index(i);\n        long long r = i % n;\n        return Index(r <\
    \ 0 ? r + n : r);\n    }\n\n    // Logical position i maps to position (*this)[i]\
    \ in the original array.\n    constexpr Index operator[](long long i) const {\
    \ return advance(_head, i); }\n\n    constexpr void rotate(long long steps) {\
    \ _head = advance(_head, steps); }\n\n    constexpr Index next(Index i) const\
    \ {\n        assert(valid(i));\n        return i == _n - 1 ? 0 : i + 1;\n    }\n\
    \n    constexpr Index prev(Index i) const {\n        assert(valid(i));\n     \
    \   return i == 0 ? _n - 1 : i - 1;\n    }\n\n    // Reduce the offset first,\
    \ then add without overflowing even at LLONG_MAX.\n    constexpr Index advance(Index\
    \ i, long long steps) const {\n        assert(valid(i));\n        const Index\
    \ d = normalize(steps);\n        const Index tail = _n - i;\n        return d\
    \ < tail ? i + d : d - tail;\n    }\n\n    constexpr Index cw_dist(Index from,\
    \ Index to) const {\n        assert(valid(from) && valid(to));\n        return\
    \ from <= to ? to - from : (_n - from) + to;\n    }\n\n    constexpr Index ccw_dist(Index\
    \ from, Index to) const {\n        return cw_dist(to, from);\n    }\n\n    constexpr\
    \ Index dist(Index from, Index to) const {\n        const Index d = cw_dist(from,\
    \ to);\n        return std::min(d, Index(_n - d));\n    }\n\n    // Clockwise\
    \ [l,r). Equal endpoints mean empty. The right bound may be n.\n    constexpr\
    \ bool contains(Index l, Index r, Index x) const {\n        assert(valid(l) &&\
    \ 0 <= r && r <= _n && valid(x));\n        return l <= r ? l <= x && x < r : l\
    \ <= x || x < r;\n    }\n\n    constexpr Ranges split(Index l, Index r) const\
    \ {\n        assert(valid(l) && 0 <= r && r <= _n);\n        return split_length(l,\
    \ l <= r ? r - l : (_n - l) + r);\n    }\n\n    // A length of n visits the whole\
    \ ring beginning at start.\n    constexpr Ranges split_length(Index start, Index\
    \ length) const {\n        assert(valid(start) && 0 <= length && length <= _n);\n\
    \        Ranges result;\n        if (!length) return result;\n        const Index\
    \ pos = (*this)[start];\n        const Index first = std::min(length, Index(_n\
    \ - pos));\n        result.parts[result.count++] = {pos, pos + first};\n     \
    \   if (first < length) result.parts[result.count++] = {0, length - first};\n\
    \        return result;\n    }\n};\n\n}  // namespace m1une::utilities\n\n\n"
  code: "#ifndef M1UNE_UTILITIES_RING_INDEX_HPP\n#define M1UNE_UTILITIES_RING_INDEX_HPP\
    \ 1\n\n#include <algorithm>\n#include <cassert>\n#include <concepts>\n#include\
    \ <limits>\n#include <utility>\n\nnamespace m1une::utilities {\n\n// Positions\
    \ 0,1,...,n-1 run clockwise. No array of elements is stored.\ntemplate <std::integral\
    \ Index = int>\nclass RingIndex {\n    Index _n, _head;\n\n    constexpr bool\
    \ valid(Index i) const {\n        return 0 <= i && i < _n;\n    }\n\n   public:\n\
    \    using Interval = std::pair<Index, Index>;\n\n    // At most two nonempty\
    \ half-open intervals, in traversal order.\n    class Ranges {\n        friend\
    \ class RingIndex;\n        Interval parts[2]{};\n        int count = 0;\n\n \
    \      public:\n        constexpr int size() const { return count; }\n       \
    \ constexpr bool empty() const { return count == 0; }\n        constexpr Interval\
    \ operator[](int i) const {\n            assert(0 <= i && i < count);\n      \
    \      return parts[i];\n        }\n        constexpr const Interval* begin()\
    \ const { return parts; }\n        constexpr const Interval* end() const { return\
    \ parts + count; }\n    };\n\n    explicit constexpr RingIndex(Index n, Index\
    \ head = 0) : _n(n), _head(head) {\n        assert(n > 0 && n <= std::numeric_limits<long\
    \ long>::max());\n        assert(valid(head));\n    }\n\n    constexpr Index size()\
    \ const { return _n; }\n\n    constexpr Index normalize(long long i) const {\n\
    \        const auto n = static_cast<long long>(_n);\n        if (0 <= i && i <\
    \ n) return Index(i);\n        long long r = i % n;\n        return Index(r <\
    \ 0 ? r + n : r);\n    }\n\n    // Logical position i maps to position (*this)[i]\
    \ in the original array.\n    constexpr Index operator[](long long i) const {\
    \ return advance(_head, i); }\n\n    constexpr void rotate(long long steps) {\
    \ _head = advance(_head, steps); }\n\n    constexpr Index next(Index i) const\
    \ {\n        assert(valid(i));\n        return i == _n - 1 ? 0 : i + 1;\n    }\n\
    \n    constexpr Index prev(Index i) const {\n        assert(valid(i));\n     \
    \   return i == 0 ? _n - 1 : i - 1;\n    }\n\n    // Reduce the offset first,\
    \ then add without overflowing even at LLONG_MAX.\n    constexpr Index advance(Index\
    \ i, long long steps) const {\n        assert(valid(i));\n        const Index\
    \ d = normalize(steps);\n        const Index tail = _n - i;\n        return d\
    \ < tail ? i + d : d - tail;\n    }\n\n    constexpr Index cw_dist(Index from,\
    \ Index to) const {\n        assert(valid(from) && valid(to));\n        return\
    \ from <= to ? to - from : (_n - from) + to;\n    }\n\n    constexpr Index ccw_dist(Index\
    \ from, Index to) const {\n        return cw_dist(to, from);\n    }\n\n    constexpr\
    \ Index dist(Index from, Index to) const {\n        const Index d = cw_dist(from,\
    \ to);\n        return std::min(d, Index(_n - d));\n    }\n\n    // Clockwise\
    \ [l,r). Equal endpoints mean empty. The right bound may be n.\n    constexpr\
    \ bool contains(Index l, Index r, Index x) const {\n        assert(valid(l) &&\
    \ 0 <= r && r <= _n && valid(x));\n        return l <= r ? l <= x && x < r : l\
    \ <= x || x < r;\n    }\n\n    constexpr Ranges split(Index l, Index r) const\
    \ {\n        assert(valid(l) && 0 <= r && r <= _n);\n        return split_length(l,\
    \ l <= r ? r - l : (_n - l) + r);\n    }\n\n    // A length of n visits the whole\
    \ ring beginning at start.\n    constexpr Ranges split_length(Index start, Index\
    \ length) const {\n        assert(valid(start) && 0 <= length && length <= _n);\n\
    \        Ranges result;\n        if (!length) return result;\n        const Index\
    \ pos = (*this)[start];\n        const Index first = std::min(length, Index(_n\
    \ - pos));\n        result.parts[result.count++] = {pos, pos + first};\n     \
    \   if (first < length) result.parts[result.count++] = {0, length - first};\n\
    \        return result;\n    }\n};\n\n}  // namespace m1une::utilities\n\n#endif\
    \  // M1UNE_UTILITIES_RING_INDEX_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: utilities/ring_index.hpp
  requiredBy:
  - utilities/ring.hpp
  timestamp: '2026-12-30 22:30:14+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/utilities/ring.test.cpp
  - verify/utilities/ring_index.test.cpp
documentation_of: utilities/ring_index.hpp
layout: document
title: Ring Index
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
