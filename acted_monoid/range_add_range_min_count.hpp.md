---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: monoid/min_count.hpp
    title: MinCount Monoid
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: acted_monoid/range_add_range_max_count.hpp
    title: Range Add Range Max Count
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/acted_monoid/range_add_range_max_count.test.cpp
    title: verify/acted_monoid/range_add_range_max_count.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/monoid/commutative_flags.test.cpp
    title: verify/monoid/commutative_flags.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/monoid/commutative_flags.test.cpp
    title: verify/monoid/commutative_flags.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"acted_monoid/range_add_range_min_count.hpp\"\n\n\n\n#include\
    \ <functional>\n#include <limits>\n\n#line 1 \"monoid/min_count.hpp\"\n\n\n\n\
    #line 6 \"monoid/min_count.hpp\"\n#include <utility>\n\nnamespace m1une {\nnamespace\
    \ monoid {\n\n// Monoid for finding the optimal value and its frequency in a range.\n\
    // Uses a comparison functor (Compare) to determine the optimal value (default\
    \ is less, i.e., minimum).\ntemplate <typename T, T Id = std::numeric_limits<T>::max(),\
    \ typename Compare = std::less<T>, typename Count = long long>\nstruct MinCount\
    \ {\n    using value_type = std::pair<T, Count>;\n    static constexpr bool commutative\
    \ = true;\n\n    // The identity element has the specified Id value and a count\
    \ of 0.\n    static constexpr value_type id() {\n        return {Id, 0};\n   \
    \ }\n\n    // Combines two elements, updating the optimal value and summing the\
    \ counts if they are equal.\n    static constexpr value_type op(const value_type&\
    \ a, const value_type& b) {\n        if (Compare()(a.first, b.first)) return a;\n\
    \        if (Compare()(b.first, a.first)) return b;\n        return {a.first,\
    \ a.second + b.second};\n    }\n\n    // Helper to securely create a leaf node\
    \ from a single value.\n    static constexpr value_type make(const T& val, Count\
    \ count = 1) {\n        return {val, count};\n    }\n};\n\n}  // namespace monoid\n\
    }  // namespace m1une\n\n\n#line 8 \"acted_monoid/range_add_range_min_count.hpp\"\
    \n\nnamespace m1une {\nnamespace acted_monoid {\n\ntemplate <typename T, T Id\
    \ = std::numeric_limits<T>::max(), typename Compare = std::less<T>, typename Count\
    \ = long long>\nstruct RangeAddRangeMinCount {\n    using BaseMonoid = m1une::monoid::MinCount<T,\
    \ Id, Compare, Count>;\n    using value_type = typename BaseMonoid::value_type;\
    \  // std::pair<T, Count>\n    using operator_type = T;\n    static constexpr\
    \ bool commutative = true;\n    static constexpr bool operator_commutative = true;\n\
    \n    // Value Monoid (Min Count)\n    static constexpr value_type id() {\n  \
    \      return BaseMonoid::id();\n    }\n    static constexpr value_type op(const\
    \ value_type& a, const value_type& b) {\n        return BaseMonoid::op(a, b);\n\
    \    }\n\n    // Operator Monoid (Add)\n    static constexpr operator_type op_id()\
    \ {\n        return T(0);\n    }\n    static constexpr operator_type op_comp(const\
    \ operator_type& f, const operator_type& g) {\n        return f + g;\n    }\n\n\
    \    // Mapping\n    static constexpr value_type mapping(const operator_type&\
    \ f, const value_type& x) {\n        if (x.second == 0) return x;  // Do not apply\
    \ to the identity element\n        return {x.first + f, x.second};\n    }\n\n\
    \    // Helper for initializing a leaf node\n    static constexpr value_type make(const\
    \ T& val, Count count = 1) {\n        return BaseMonoid::make(val, count);\n \
    \   }\n};\n\n}  // namespace acted_monoid\n}  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_ACTED_MONOID_RANGE_ADD_RANGE_MIN_COUNT_HPP\n#define M1UNE_ACTED_MONOID_RANGE_ADD_RANGE_MIN_COUNT_HPP\
    \ 1\n\n#include <functional>\n#include <limits>\n\n#include \"../monoid/min_count.hpp\"\
    \n\nnamespace m1une {\nnamespace acted_monoid {\n\ntemplate <typename T, T Id\
    \ = std::numeric_limits<T>::max(), typename Compare = std::less<T>, typename Count\
    \ = long long>\nstruct RangeAddRangeMinCount {\n    using BaseMonoid = m1une::monoid::MinCount<T,\
    \ Id, Compare, Count>;\n    using value_type = typename BaseMonoid::value_type;\
    \  // std::pair<T, Count>\n    using operator_type = T;\n    static constexpr\
    \ bool commutative = true;\n    static constexpr bool operator_commutative = true;\n\
    \n    // Value Monoid (Min Count)\n    static constexpr value_type id() {\n  \
    \      return BaseMonoid::id();\n    }\n    static constexpr value_type op(const\
    \ value_type& a, const value_type& b) {\n        return BaseMonoid::op(a, b);\n\
    \    }\n\n    // Operator Monoid (Add)\n    static constexpr operator_type op_id()\
    \ {\n        return T(0);\n    }\n    static constexpr operator_type op_comp(const\
    \ operator_type& f, const operator_type& g) {\n        return f + g;\n    }\n\n\
    \    // Mapping\n    static constexpr value_type mapping(const operator_type&\
    \ f, const value_type& x) {\n        if (x.second == 0) return x;  // Do not apply\
    \ to the identity element\n        return {x.first + f, x.second};\n    }\n\n\
    \    // Helper for initializing a leaf node\n    static constexpr value_type make(const\
    \ T& val, Count count = 1) {\n        return BaseMonoid::make(val, count);\n \
    \   }\n};\n\n}  // namespace acted_monoid\n}  // namespace m1une\n\n#endif  //\
    \ M1UNE_ACTED_MONOID_RANGE_ADD_RANGE_MIN_COUNT_HPP\n"
  dependsOn:
  - monoid/min_count.hpp
  isVerificationFile: false
  path: acted_monoid/range_add_range_min_count.hpp
  requiredBy:
  - acted_monoid/range_add_range_max_count.hpp
  timestamp: '2026-12-20 18:06:21+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/monoid/commutative_flags.test.cpp
  - verify/monoid/commutative_flags.test.cpp
  - verify/acted_monoid/range_add_range_max_count.test.cpp
documentation_of: acted_monoid/range_add_range_min_count.hpp
layout: document
title: Range Add Range Min Count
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
