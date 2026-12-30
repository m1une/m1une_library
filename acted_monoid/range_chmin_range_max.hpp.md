---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: acted_monoid/internal/range_extremum.hpp
    title: acted_monoid/internal/range_extremum.hpp
  - icon: ':heavy_check_mark:'
    path: monoid/max.hpp
    title: Max Monoid
  - icon: ':heavy_check_mark:'
    path: monoid/min.hpp
    title: Min Monoid
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/acted_monoid/range_chmin_chmax.test.cpp
    title: verify/acted_monoid/range_chmin_chmax.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"acted_monoid/range_chmin_range_max.hpp\"\n\n\n\n#include\
    \ <limits>\n\n#line 1 \"monoid/max.hpp\"\n\n\n\n#include <algorithm>\n#line 6\
    \ \"monoid/max.hpp\"\n\nnamespace m1une {\nnamespace monoid {\n\n// Monoid for\
    \ maximum (Range Maximum).\n// The identity element defaults to the lowest possible\
    \ value of type T, but can be overridden.\ntemplate <typename T, T Id = std::numeric_limits<T>::lowest()>\n\
    struct Max {\n    using value_type = T;\n    static constexpr bool commutative\
    \ = true;\n\n    // Returns the identity element for maximum.\n    static constexpr\
    \ T id() {\n        return Id;\n    }\n\n    // Returns the maximum of a and b.\n\
    \    static constexpr T op(const T& a, const T& b) {\n        return std::max(a,\
    \ b);\n    }\n};\n\n}  // namespace monoid\n}  // namespace m1une\n\n\n#line 1\
    \ \"monoid/min.hpp\"\n\n\n\n#line 6 \"monoid/min.hpp\"\n\nnamespace m1une {\n\
    namespace monoid {\n\n// Monoid for minimum (Range Minimum).\n// The identity\
    \ element defaults to the maximum possible value of type T, but can be overridden.\n\
    template <typename T, T Id = std::numeric_limits<T>::max()>\nstruct Min {\n  \
    \  using value_type = T;\n    static constexpr bool commutative = true;\n\n  \
    \  // Returns the identity element for minimum.\n    static constexpr T id() {\n\
    \        return Id;\n    }\n\n    // Returns the minimum of a and b.\n    static\
    \ constexpr T op(const T& a, const T& b) {\n        return std::min(a, b);\n \
    \   }\n};\n\n}  // namespace monoid\n}  // namespace m1une\n\n\n#line 1 \"acted_monoid/internal/range_extremum.hpp\"\
    \n\n\n\nnamespace m1une::acted_monoid::internal {\n\n// Both chmin and chmax are\
    \ monotone, so applying either to an extremum\n// gives the extremum after the\
    \ update. No second extremum is needed.\ntemplate <class Aggregate, class Update>\n\
    struct RangeExtremum : Aggregate {\n    using value_type = typename Aggregate::value_type;\n\
    \    using operator_type = typename Update::value_type;\n    static constexpr\
    \ bool operator_commutative = true;\n\n    static constexpr operator_type op_id()\
    \ {\n        return Update::id();\n    }\n\n    static constexpr operator_type\
    \ op_comp(const operator_type& f, const operator_type& g) {\n        return Update::op(f,\
    \ g);\n    }\n\n    static constexpr value_type mapping(const operator_type& f,\
    \ const value_type& x) {\n        if (x == Aggregate::id()) return x;\n      \
    \  return Update::op(f, x);\n    }\n};\n\n}  // namespace m1une::acted_monoid::internal\n\
    \n\n#line 9 \"acted_monoid/range_chmin_range_max.hpp\"\n\nnamespace m1une::acted_monoid\
    \ {\n\ntemplate <typename T, T Id = std::numeric_limits<T>::lowest()>\nstruct\
    \ RangeChminRangeMax\n    : internal::RangeExtremum<monoid::Max<T, Id>, monoid::Min<T>>\
    \ {};\n\n}  // namespace m1une::acted_monoid\n\n\n"
  code: "#ifndef M1UNE_ACTED_MONOID_RANGE_CHMIN_RANGE_MAX_HPP\n#define M1UNE_ACTED_MONOID_RANGE_CHMIN_RANGE_MAX_HPP\
    \ 1\n\n#include <limits>\n\n#include \"../monoid/max.hpp\"\n#include \"../monoid/min.hpp\"\
    \n#include \"internal/range_extremum.hpp\"\n\nnamespace m1une::acted_monoid {\n\
    \ntemplate <typename T, T Id = std::numeric_limits<T>::lowest()>\nstruct RangeChminRangeMax\n\
    \    : internal::RangeExtremum<monoid::Max<T, Id>, monoid::Min<T>> {};\n\n}  //\
    \ namespace m1une::acted_monoid\n\n#endif  // M1UNE_ACTED_MONOID_RANGE_CHMIN_RANGE_MAX_HPP\n"
  dependsOn:
  - monoid/max.hpp
  - monoid/min.hpp
  - acted_monoid/internal/range_extremum.hpp
  isVerificationFile: false
  path: acted_monoid/range_chmin_range_max.hpp
  requiredBy: []
  timestamp: '2026-12-30 22:30:14+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/acted_monoid/range_chmin_chmax.test.cpp
documentation_of: acted_monoid/range_chmin_range_max.hpp
layout: document
title: Range Chmin Range Max
---

## Overview

`m1une::acted_monoid::RangeChminRangeMax<T, Id>` supports the update
$a_i\gets\min(a_i,v)$ on $[l,r)$ and returns the maximum of a range.
With [`LazySegtree`](https://m1une.github.io/m1une_library/ds/segtree/lazy_segtree.hpp)
both operations take $O(\log n)$ time. A node stores one scalar because
$\min(x,v)$ is monotone in $x$.

## Requirements

Use a totally ordered scalar `T`. The value identity `Id` defaults to
`std::numeric_limits<T>::lowest()`. Keep all real values strictly above `Id`, including
after updates. The identity represents an empty aggregate and is preserved
by every tag. Initialize the tree from a vector of actual values.

## Interface

Both `value_type` and `operator_type` are `T`. The flags `commutative` and
`operator_commutative` are both `true`. All methods return a value without
mutating their arguments.

| Method | Result | Time |
| --- | --- | --- |
| `static constexpr value_type id()` | `Id` for the empty range. | $O(1)$ |
| `static constexpr value_type op(const value_type& a, const value_type& b)` | `std::max(a, b)`. | $O(1)$ |
| `static constexpr operator_type op_id()` | `std::numeric_limits<T>::max()`, the no-op tag. | $O(1)$ |
| `static constexpr operator_type op_comp(const operator_type& f, const operator_type& g)` | `std::min(f, g)` combines two updates. | $O(1)$ |
| `static constexpr value_type mapping(const operator_type& f, const value_type& x)` | `std::min(x, f)` for a real aggregate, `Id` for an empty one. | $O(1)$ |

## Example

<!-- verify-run -->
```cpp
#include "acted_monoid/range_chmin_range_max.hpp"
#include "ds/segtree/lazy_segtree.hpp"
#include <cassert>
#include <vector>

int main() {
    using AM = m1une::acted_monoid::RangeChminRangeMax<int>;
    std::vector<int> a = {8, 10, 3, 6};
    m1une::ds::LazySegtree<AM> seg(a);
    seg.apply(0, 3, 5);  // 5, 5, 3, 6
    assert(seg.prod(0, 3) == 5);
    assert(seg.all_prod() == 6);
}
```
