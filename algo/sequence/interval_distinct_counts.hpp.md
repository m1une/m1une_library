---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: algo/all.hpp
    title: Algorithms All
  - icon: ':warning:'
    path: algo/sequence/all.hpp
    title: Sequence Algorithms All
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/algo/sequence/interval_distinct_counts.test.cpp
    title: verify/algo/sequence/interval_distinct_counts.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"algo/sequence/interval_distinct_counts.hpp\"\n\n\n\n#include\
    \ <algorithm>\n#include <cassert>\n#include <limits>\n#include <numeric>\n#include\
    \ <vector>\n\nnamespace m1une::algo {\n\ntemplate <class Color = int>\nstruct\
    \ ColoredInterval {\n    int l, r;\n    Color color;\n};\n\n// Count distinct\
    \ colors covering each position with half-open intervals.\ntemplate <class Color\
    \ = int>\nstd::vector<int> interval_distinct_counts(int n, std::vector<ColoredInterval<Color>>\
    \ intervals) {\n    assert(0 <= n && n < std::numeric_limits<int>::max());\n \
    \   assert(intervals.size() <= std::numeric_limits<int>::max());\n    std::sort(intervals.begin(),\
    \ intervals.end(), [](const auto& a, const auto& b) {\n        if (a.color < b.color)\
    \ return true;\n        if (b.color < a.color) return false;\n        return a.l\
    \ < b.l;\n    });\n\n    std::vector<int> delta(n + 1);\n    int end = 0;\n  \
    \  for (int i = 0; i < int(intervals.size()); ++i) {\n        const auto& [l,\
    \ r, color] = intervals[i];\n        assert(0 <= l && l <= r && r <= n);\n   \
    \     if (i == 0 || intervals[i - 1].color < color) end = 0;\n        // Earlier\
    \ intervals of this color already cover [l, min(end, r)).\n        const int start\
    \ = std::max(l, end);\n        if (start < r) {\n            ++delta[start];\n\
    \            --delta[r];\n            end = r;\n        }\n    }\n    delta.pop_back();\n\
    \    std::partial_sum(delta.begin(), delta.end(), delta.begin());\n    return\
    \ delta;\n}\n\n}  // namespace m1une::algo\n\n\n"
  code: "#ifndef M1UNE_ALGO_SEQUENCE_INTERVAL_DISTINCT_COUNTS_HPP\n#define M1UNE_ALGO_SEQUENCE_INTERVAL_DISTINCT_COUNTS_HPP\
    \ 1\n\n#include <algorithm>\n#include <cassert>\n#include <limits>\n#include <numeric>\n\
    #include <vector>\n\nnamespace m1une::algo {\n\ntemplate <class Color = int>\n\
    struct ColoredInterval {\n    int l, r;\n    Color color;\n};\n\n// Count distinct\
    \ colors covering each position with half-open intervals.\ntemplate <class Color\
    \ = int>\nstd::vector<int> interval_distinct_counts(int n, std::vector<ColoredInterval<Color>>\
    \ intervals) {\n    assert(0 <= n && n < std::numeric_limits<int>::max());\n \
    \   assert(intervals.size() <= std::numeric_limits<int>::max());\n    std::sort(intervals.begin(),\
    \ intervals.end(), [](const auto& a, const auto& b) {\n        if (a.color < b.color)\
    \ return true;\n        if (b.color < a.color) return false;\n        return a.l\
    \ < b.l;\n    });\n\n    std::vector<int> delta(n + 1);\n    int end = 0;\n  \
    \  for (int i = 0; i < int(intervals.size()); ++i) {\n        const auto& [l,\
    \ r, color] = intervals[i];\n        assert(0 <= l && l <= r && r <= n);\n   \
    \     if (i == 0 || intervals[i - 1].color < color) end = 0;\n        // Earlier\
    \ intervals of this color already cover [l, min(end, r)).\n        const int start\
    \ = std::max(l, end);\n        if (start < r) {\n            ++delta[start];\n\
    \            --delta[r];\n            end = r;\n        }\n    }\n    delta.pop_back();\n\
    \    std::partial_sum(delta.begin(), delta.end(), delta.begin());\n    return\
    \ delta;\n}\n\n}  // namespace m1une::algo\n\n#endif  // M1UNE_ALGO_SEQUENCE_INTERVAL_DISTINCT_COUNTS_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: algo/sequence/interval_distinct_counts.hpp
  requiredBy:
  - algo/sequence/all.hpp
  - algo/all.hpp
  timestamp: '2026-12-24 16:05:29+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/algo/sequence/interval_distinct_counts.test.cpp
documentation_of: algo/sequence/interval_distinct_counts.hpp
layout: document
title: Distinct Colors Covering Each Position
---

## Overview

Given Q colored half-open intervals, count how many different colors cover
each integer position in `[0, n)`. Repeated coverage of a position by the
same color contributes one. The function processes all intervals offline.

In `m1une::algo`, the aggregate `template <class Color = int> struct ColoredInterval`
has fields `int l, r` and `Color color`. Construct it in constant time for
constant-time color construction. Require `0 <= l <= r <= n < INT_MAX`
and Q fitting in `int`. Empty intervals are ignored. Colors must be sortable
using a strict weak ordering by `<`. Equivalent keys represent the same color.

## Functions

| Signature | Behavior | Time |
| --- | --- | --- |
| `template <class Color = int> std::vector<int> interval_distinct_counts(int n, std::vector<ColoredInterval<Color>> intervals)` | Return n counts indexed by position. Sort the by-value argument. | $O(n+Q\log(Q+1))$ |

The scan groups intervals by color and left endpoint. Within a group it
adds only the newly covered suffix of each interval to a difference array.
Total storage including input and output is $O(n+Q)$. Pass
`std::move(intervals)` when the original interval vector can be consumed.

## Example

<!-- verify-run -->
```cpp
#include "algo/sequence/interval_distinct_counts.hpp"
#include <cassert>
#include <vector>

int main() {
    using namespace m1une::algo;
    std::vector<ColoredInterval<>> intervals;
    intervals.push_back({0, 3, 7});
    intervals.push_back({1, 4, 7});
    intervals.push_back({2, 5, -1});
    auto counts = interval_distinct_counts(6, intervals);
    std::vector<int> expected{1, 1, 2, 2, 1, 0};
    assert(counts == expected);
}
```
