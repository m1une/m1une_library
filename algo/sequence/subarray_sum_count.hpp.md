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
    path: verify/algo/sequence/subarray_sum_count.test.cpp
    title: verify/algo/sequence/subarray_sum_count.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"algo/sequence/subarray_sum_count.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <limits>\n#include <type_traits>\n\
    #include <vector>\n\nnamespace m1une::algo {\n\n// Count nonempty subarrays whose\
    \ sums are in [lower, upper).\ntemplate <class T>\nlong long count_subarray_sums(const\
    \ std::vector<T>& a, __int128_t lower, __int128_t upper) {\n    static_assert(std::is_integral_v<T>\
    \ && sizeof(T) <= 8);\n    assert(lower <= upper && a.size() < std::numeric_limits<int>::max());\n\
    \    if (lower == upper || a.empty()) return 0;\n    const int n = int(a.size());\n\
    \    using Wide = __int128_t;\n    if (std::all_of(a.begin(), a.end(), [](T x)\
    \ { return x >= 0; })) {\n        auto below = [&](Wide bound) -> long long {\n\
    \            if (bound <= 0) return 0;\n            long long count = 0;\n   \
    \         Wide sum = 0;\n            for (int l = 0, r = 0; r < n; ++r) {\n  \
    \              sum += a[r];\n                while (sum >= bound) sum -= a[l++];\n\
    \                count += r + 1 - l;\n            }\n            return count;\n\
    \        };\n        return below(upper) - below(lower);\n    }\n\n    std::vector<Wide>\
    \ prefix(n + 1), tmp(n + 1);\n    for (int i = 0; i < n; ++i) prefix[i + 1] =\
    \ prefix[i] + a[i];\n    auto solve = [&](auto& self, int l, int r) -> long long\
    \ {\n        if (r - l <= 1) return 0;\n        int m = l + (r - l) / 2;\n   \
    \     long long result = self(self, l, m) + self(self, m, r);\n        // Both\
    \ windows move right as the left prefix increases.\n        for (int i = l, lo\
    \ = m, hi = m; i < m; ++i) {\n            while (lo < r && prefix[lo] - prefix[i]\
    \ < lower) ++lo;\n            while (hi < r && prefix[hi] - prefix[i] < upper)\
    \ ++hi;\n            result += hi - lo;\n        }\n        auto p = prefix.begin();\n\
    \        std::merge(p + l, p + m, p + m, p + r, tmp.begin() + l);\n        std::copy(tmp.begin()\
    \ + l, tmp.begin() + r, p + l);\n        return result;\n    };\n    return solve(solve,\
    \ 0, n + 1);\n}\n\n}  // namespace m1une::algo\n\n\n"
  code: "#ifndef M1UNE_ALGO_SEQUENCE_SUBARRAY_SUM_COUNT_HPP\n#define M1UNE_ALGO_SEQUENCE_SUBARRAY_SUM_COUNT_HPP\
    \ 1\n\n#include <algorithm>\n#include <cassert>\n#include <cstdint>\n#include\
    \ <limits>\n#include <type_traits>\n#include <vector>\n\nnamespace m1une::algo\
    \ {\n\n// Count nonempty subarrays whose sums are in [lower, upper).\ntemplate\
    \ <class T>\nlong long count_subarray_sums(const std::vector<T>& a, __int128_t\
    \ lower, __int128_t upper) {\n    static_assert(std::is_integral_v<T> && sizeof(T)\
    \ <= 8);\n    assert(lower <= upper && a.size() < std::numeric_limits<int>::max());\n\
    \    if (lower == upper || a.empty()) return 0;\n    const int n = int(a.size());\n\
    \    using Wide = __int128_t;\n    if (std::all_of(a.begin(), a.end(), [](T x)\
    \ { return x >= 0; })) {\n        auto below = [&](Wide bound) -> long long {\n\
    \            if (bound <= 0) return 0;\n            long long count = 0;\n   \
    \         Wide sum = 0;\n            for (int l = 0, r = 0; r < n; ++r) {\n  \
    \              sum += a[r];\n                while (sum >= bound) sum -= a[l++];\n\
    \                count += r + 1 - l;\n            }\n            return count;\n\
    \        };\n        return below(upper) - below(lower);\n    }\n\n    std::vector<Wide>\
    \ prefix(n + 1), tmp(n + 1);\n    for (int i = 0; i < n; ++i) prefix[i + 1] =\
    \ prefix[i] + a[i];\n    auto solve = [&](auto& self, int l, int r) -> long long\
    \ {\n        if (r - l <= 1) return 0;\n        int m = l + (r - l) / 2;\n   \
    \     long long result = self(self, l, m) + self(self, m, r);\n        // Both\
    \ windows move right as the left prefix increases.\n        for (int i = l, lo\
    \ = m, hi = m; i < m; ++i) {\n            while (lo < r && prefix[lo] - prefix[i]\
    \ < lower) ++lo;\n            while (hi < r && prefix[hi] - prefix[i] < upper)\
    \ ++hi;\n            result += hi - lo;\n        }\n        auto p = prefix.begin();\n\
    \        std::merge(p + l, p + m, p + m, p + r, tmp.begin() + l);\n        std::copy(tmp.begin()\
    \ + l, tmp.begin() + r, p + l);\n        return result;\n    };\n    return solve(solve,\
    \ 0, n + 1);\n}\n\n}  // namespace m1une::algo\n\n#endif  // M1UNE_ALGO_SEQUENCE_SUBARRAY_SUM_COUNT_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: algo/sequence/subarray_sum_count.hpp
  requiredBy:
  - algo/sequence/all.hpp
  - algo/all.hpp
  timestamp: '2026-12-24 15:15:53+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/algo/sequence/subarray_sum_count.test.cpp
documentation_of: algo/sequence/subarray_sum_count.hpp
layout: document
title: Count Subarray Sums
---

## Overview

Count nonempty contiguous subarrays with sum in `[lower,upper)`.
Equal subarrays at different positions are counted separately. Use a vector
of integers up to 64 bits, with length below `INT_MAX`. The bounds and
intermediate sums use signed 128-bit integers. The input is unchanged.

Nonnegative arrays use two sliding windows in $O(N)$ time and constant
extra space. Signed inputs use merge sort on prefix sums with $O(N)$
extra space. Each merge counts pairs crossing the midpoint.

## Methods

| Signature | Behavior | Time |
| --- | --- | --- |
| `template <class T> long long count_subarray_sums(const std::vector<T>& a, __int128_t lower, __int128_t upper)` | Requires `lower <= upper`. An empty interval gives zero. | $O(N\log N)$ |

## Example

<!-- verify-run -->
```cpp
#include "algo/sequence/subarray_sum_count.hpp"
#include <cassert>
int main() {
    std::vector<int> a = {2, -1, 2};
    assert(m1une::algo::count_subarray_sums(a, 1, 3) == 4);
}
```
