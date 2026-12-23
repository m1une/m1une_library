---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/monoid/commutative_flags.test.cpp
    title: verify/monoid/commutative_flags.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"monoid/top_k_count.hpp\"\n\n\n\n#include <algorithm>\n#include\
    \ <functional>\n#include <utility>\n#include <vector>\n\nnamespace m1une {\nnamespace\
    \ monoid {\n\n// Monoid for finding the top K distinct elements and their frequencies\
    \ in a range.\n// The default Compare is std::greater<T> (descending order for\
    \ Top K).\ntemplate <typename T, int K, typename Compare = std::greater<T>, typename\
    \ Count = long long>\nstruct TopKCount {\n    static_assert(K >= 1);\n    using\
    \ value_type = std::vector<std::pair<T, Count>>;\n    static constexpr bool commutative\
    \ = true;\n\n    static constexpr value_type id() {\n        return value_type();\n\
    \    }\n\n    static constexpr value_type op(const value_type& a, const value_type&\
    \ b) {\n        value_type res;\n        res.reserve(std::min(K, (int)(a.size()\
    \ + b.size())));\n\n        int i = 0, j = 0;\n        while (res.size() < (std::size_t)K\
    \ && (i < (int)a.size() || j < (int)b.size())) {\n            if (i == (int)a.size())\
    \ {\n                res.push_back(b[j++]);\n            } else if (j == (int)b.size())\
    \ {\n                res.push_back(a[i++]);\n            } else if (a[i].first\
    \ == b[j].first) {\n                // If the values are identical, merge their\
    \ counts\n                res.push_back({a[i].first, a[i].second + b[j].second});\n\
    \                i++;\n                j++;\n            } else if (Compare()(a[i].first,\
    \ b[j].first)) {\n                res.push_back(a[i++]);\n            } else {\n\
    \                res.push_back(b[j++]);\n            }\n        }\n        return\
    \ res;\n    }\n\n    // Helper to securely create a leaf node from a single value.\n\
    \    static constexpr value_type make(const T& val, Count count = 1) {\n     \
    \   return value_type{std::pair<T, Count>{val, count}};\n    }\n};\n\n}  // namespace\
    \ monoid\n}  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_MONOID_TOP_K_COUNT_HPP\n#define M1UNE_MONOID_TOP_K_COUNT_HPP\
    \ 1\n\n#include <algorithm>\n#include <functional>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace m1une {\nnamespace monoid {\n\n// Monoid for finding the\
    \ top K distinct elements and their frequencies in a range.\n// The default Compare\
    \ is std::greater<T> (descending order for Top K).\ntemplate <typename T, int\
    \ K, typename Compare = std::greater<T>, typename Count = long long>\nstruct TopKCount\
    \ {\n    static_assert(K >= 1);\n    using value_type = std::vector<std::pair<T,\
    \ Count>>;\n    static constexpr bool commutative = true;\n\n    static constexpr\
    \ value_type id() {\n        return value_type();\n    }\n\n    static constexpr\
    \ value_type op(const value_type& a, const value_type& b) {\n        value_type\
    \ res;\n        res.reserve(std::min(K, (int)(a.size() + b.size())));\n\n    \
    \    int i = 0, j = 0;\n        while (res.size() < (std::size_t)K && (i < (int)a.size()\
    \ || j < (int)b.size())) {\n            if (i == (int)a.size()) {\n          \
    \      res.push_back(b[j++]);\n            } else if (j == (int)b.size()) {\n\
    \                res.push_back(a[i++]);\n            } else if (a[i].first ==\
    \ b[j].first) {\n                // If the values are identical, merge their counts\n\
    \                res.push_back({a[i].first, a[i].second + b[j].second});\n   \
    \             i++;\n                j++;\n            } else if (Compare()(a[i].first,\
    \ b[j].first)) {\n                res.push_back(a[i++]);\n            } else {\n\
    \                res.push_back(b[j++]);\n            }\n        }\n        return\
    \ res;\n    }\n\n    // Helper to securely create a leaf node from a single value.\n\
    \    static constexpr value_type make(const T& val, Count count = 1) {\n     \
    \   return value_type{std::pair<T, Count>{val, count}};\n    }\n};\n\n}  // namespace\
    \ monoid\n}  // namespace m1une\n\n#endif  // M1UNE_MONOID_TOP_K_COUNT_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: monoid/top_k_count.hpp
  requiredBy: []
  timestamp: '2026-12-23 13:57:33+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/monoid/commutative_flags.test.cpp
documentation_of: monoid/top_k_count.hpp
layout: document
title: Top K Count Monoid
---

## Overview

A monoid that maintains the Top $K$ (largest) distinct elements and their frequencies (counts) in a range. The underlying `value_type` is `std::vector<std::pair<T, Count>>`. Merging two nodes takes $O(K)$ time.

`TopKCount<T, K, Compare = std::greater<T>, Count = long long>`

`Count` defaults to `long long` for large coordinate ranges. Choose `int` as the
last template argument to reduce storage when all counts fit in 32 signed bits.

## Initialization

Use the `make(val)` method to construct a leaf node containing a single value with a count of 1.

## Requirements and Behavior

Use `K >= 1`. Each pair stores `(value, count)`; entries are distinct and
sorted in descending value order by default. `Compare` must be consistent
with `==`. Counts and sums of counts must fit in `Count`.

## Interface and Complexity

```cpp
using value_type = std::vector<std::pair<T, Count>>;
```

Here $K$ is the template capacity; input vectors must be sorted by `Compare`.

| Method | Description | Complexity |
| --- | --- | --- |
| `static constexpr value_type id()` | Returns the identity aggregate representing no elements. | $O(1)$ |
| `static constexpr value_type op(const value_type& a, const value_type& b)` | Combines the two aggregates in left-to-right order. | $O(K)$ |
| `static constexpr value_type make(const T& val, Count count = 1)` | Creates an aggregate containing `count` copies of `val`. | $O(1)$ |

Bounds count operations on the stored scalar type as $O(1)$; account for its cost when using a larger numeric type.

## Example

<!-- verify-run -->
```cpp
#include <cassert>
#include "ds/segtree/segtree.hpp"
#include "monoid/top_k_count.hpp"
#include <iostream>
#include <vector>

// Define a monoid to keep the Top 2 distinct elements and their counts
using Top2CM = m1une::monoid::TopKCount<long long, 2>;

int main() {
    std::vector<long long> A = {10, 50, 50, 40, 50};
    int N = A.size();

    std::vector<Top2CM::value_type> init_data(N);
    for (int i = 0; i < N; ++i) {
        init_data[i] = Top2CM::make(A[i]);
    }

    m1une::ds::Segtree<Top2CM> seg(init_data);

    // Get the top 2 elements in the range [0, 5) -> { (50, 3), (40, 1) }
    auto top2 = seg.prod(0, 5);

    assert(top2.size() == 2);
    assert(top2[0].first == 50 && top2[0].second == 3);
    assert(top2[1].first == 40 && top2[1].second == 1);
    for (auto p : top2) {
        std::cout << "Value: " << p.first << " Count: " << p.second << "\n";
    }

    return 0;
}
```
