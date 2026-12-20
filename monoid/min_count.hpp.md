---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: acted_monoid/range_add_range_max_count.hpp
    title: Range Add Range Max Count
  - icon: ':heavy_check_mark:'
    path: acted_monoid/range_add_range_min_count.hpp
    title: Range Add Range Min Count
  - icon: ':heavy_check_mark:'
    path: monoid/max_count.hpp
    title: MaxCount Monoid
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
  - icon: ':heavy_check_mark:'
    path: verify/monoid/commutative_flags.test.cpp
    title: verify/monoid/commutative_flags.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"monoid/min_count.hpp\"\n\n\n\n#include <functional>\n#include\
    \ <limits>\n#include <utility>\n\nnamespace m1une {\nnamespace monoid {\n\n//\
    \ Monoid for finding the optimal value and its frequency in a range.\n// Uses\
    \ a comparison functor (Compare) to determine the optimal value (default is less,\
    \ i.e., minimum).\ntemplate <typename T, T Id = std::numeric_limits<T>::max(),\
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
    }  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_MONOID_MIN_COUNT_HPP\n#define M1UNE_MONOID_MIN_COUNT_HPP 1\n\
    \n#include <functional>\n#include <limits>\n#include <utility>\n\nnamespace m1une\
    \ {\nnamespace monoid {\n\n// Monoid for finding the optimal value and its frequency\
    \ in a range.\n// Uses a comparison functor (Compare) to determine the optimal\
    \ value (default is less, i.e., minimum).\ntemplate <typename T, T Id = std::numeric_limits<T>::max(),\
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
    }  // namespace m1une\n\n#endif  // M1UNE_MONOID_MIN_COUNT_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: monoid/min_count.hpp
  requiredBy:
  - acted_monoid/range_add_range_max_count.hpp
  - acted_monoid/range_add_range_min_count.hpp
  - monoid/max_count.hpp
  timestamp: '2026-12-20 18:06:21+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/acted_monoid/range_add_range_max_count.test.cpp
  - verify/monoid/commutative_flags.test.cpp
  - verify/monoid/commutative_flags.test.cpp
  - verify/monoid/commutative_flags.test.cpp
documentation_of: monoid/min_count.hpp
layout: document
title: MinCount Monoid
---

## Overview

A monoid for finding both the **minimum value** and **the frequency (count) of that minimum value** in a range. The underlying `value_type` is `std::pair<T, Count>`, where `first` is the value and `second` is the count.

`MinCount<T, Id = std::numeric_limits<T>::max(), Compare = std::less<T>, Count = long long>`

`Count` defaults to `long long` for large coordinate ranges. Choose `int` as the
last template argument to reduce storage when all counts fit in 32 signed bits.

## Initialization

When initializing a segment tree from an array of elements, use the `make(val)` method to construct a leaf node with a default count of 1.

## Requirements

`Compare` must define a strict weak ordering. `Id` must be no better than
any real element under that ordering.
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
#include "monoid/min_count.hpp"
#include <iostream>
#include <vector>

using MinCountM = m1une::monoid::MinCount<long long>;

int main() {
    std::vector<long long> A = {3, 1, 4, 1, 5, 1, 9};
    int N = A.size();

    std::vector<MinCountM::value_type> init_data(N);
    for (int i = 0; i < N; ++i) {
        init_data[i] = MinCountM::make(A[i]);
    }

    m1une::ds::Segtree<MinCountM> seg(init_data);

    // Query the range [0, 5) -> Elements: {3, 1, 4, 1, 5}
    // Minimum is 1, it appears 2 times.
    auto [min_val, count] = seg.prod(0, 5);
    assert(min_val == 1 && count == 2);
    std::cout << "Min: " << min_val << ", Count: " << count << "\n"; // Output: Min: 1, Count: 2

    return 0;
}
```
