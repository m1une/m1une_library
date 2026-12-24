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
    path: verify/ds/range_query/static_range_count_distinct.test.cpp
    title: verify/ds/range_query/static_range_count_distinct.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"algo/sequence/distinct_subarray.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <cassert>\n#include <limits>\n#include <numeric>\n#include <vector>\n\
    \nnamespace m1une::algo {\n\nnamespace detail {\n\n// Link each position to the\
    \ next equal key in one stable tie order.\ntemplate <class Sequence, bool Start>\n\
    std::vector<int> distinct_limits(const Sequence& a) {\n    assert(a.size() < std::numeric_limits<int>::max());\n\
    \    int n = int(a.size());\n    std::vector<int> order(n), limit(n + 1, Start\
    \ ? 0 : n);\n    std::iota(order.begin(), order.end(), 0);\n    std::sort(order.begin(),\
    \ order.end(), [&](int i, int j) {\n        if (a[i] < a[j]) return true;\n  \
    \      if (a[j] < a[i]) return false;\n        return i < j;\n    });\n    for\
    \ (int k = 1; k < n; ++k) {\n        int i = order[k - 1], j = order[k];\n   \
    \     if (a[i] < a[j]) continue;\n        if constexpr (Start) limit[j + 1] =\
    \ i + 1;\n        else limit[i] = j;\n    }\n    if constexpr (Start) {\n    \
    \    for (int r = 1; r <= n; ++r) limit[r] = std::max(limit[r], limit[r - 1]);\n\
    \    } else {\n        for (int l = n; l-- > 0;) limit[l] = std::min(limit[l],\
    \ limit[l + 1]);\n    }\n    return limit;\n}\n\n}  // namespace detail\n\ntemplate\
    \ <class Sequence>\nstd::vector<int> distinct_subarray_ends(const Sequence& a)\
    \ {\n    return detail::distinct_limits<Sequence, false>(a);\n}\n\ntemplate <class\
    \ Sequence>\nstd::vector<int> distinct_subarray_starts(const Sequence& a) {\n\
    \    return detail::distinct_limits<Sequence, true>(a);\n}\n\n}  // namespace\
    \ m1une::algo\n\n\n"
  code: "#ifndef M1UNE_ALGO_SEQUENCE_DISTINCT_SUBARRAY_HPP\n#define M1UNE_ALGO_SEQUENCE_DISTINCT_SUBARRAY_HPP\
    \ 1\n\n#include <algorithm>\n#include <cassert>\n#include <limits>\n#include <numeric>\n\
    #include <vector>\n\nnamespace m1une::algo {\n\nnamespace detail {\n\n// Link\
    \ each position to the next equal key in one stable tie order.\ntemplate <class\
    \ Sequence, bool Start>\nstd::vector<int> distinct_limits(const Sequence& a) {\n\
    \    assert(a.size() < std::numeric_limits<int>::max());\n    int n = int(a.size());\n\
    \    std::vector<int> order(n), limit(n + 1, Start ? 0 : n);\n    std::iota(order.begin(),\
    \ order.end(), 0);\n    std::sort(order.begin(), order.end(), [&](int i, int j)\
    \ {\n        if (a[i] < a[j]) return true;\n        if (a[j] < a[i]) return false;\n\
    \        return i < j;\n    });\n    for (int k = 1; k < n; ++k) {\n        int\
    \ i = order[k - 1], j = order[k];\n        if (a[i] < a[j]) continue;\n      \
    \  if constexpr (Start) limit[j + 1] = i + 1;\n        else limit[i] = j;\n  \
    \  }\n    if constexpr (Start) {\n        for (int r = 1; r <= n; ++r) limit[r]\
    \ = std::max(limit[r], limit[r - 1]);\n    } else {\n        for (int l = n; l--\
    \ > 0;) limit[l] = std::min(limit[l], limit[l + 1]);\n    }\n    return limit;\n\
    }\n\n}  // namespace detail\n\ntemplate <class Sequence>\nstd::vector<int> distinct_subarray_ends(const\
    \ Sequence& a) {\n    return detail::distinct_limits<Sequence, false>(a);\n}\n\
    \ntemplate <class Sequence>\nstd::vector<int> distinct_subarray_starts(const Sequence&\
    \ a) {\n    return detail::distinct_limits<Sequence, true>(a);\n}\n\n}  // namespace\
    \ m1une::algo\n\n#endif  // M1UNE_ALGO_SEQUENCE_DISTINCT_SUBARRAY_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: algo/sequence/distinct_subarray.hpp
  requiredBy:
  - algo/all.hpp
  - algo/sequence/all.hpp
  timestamp: '2026-12-24 15:15:53+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/range_query/static_range_count_distinct.test.cpp
documentation_of: algo/sequence/distinct_subarray.hpp
layout: document
title: Maximal Distinct Subarrays
---

## Overview

Find the longest interval with no repeated value at each boundary.
For `0 <= l <= r <= N`, the values in `[l,r)` are distinct exactly when
`r <= ends[l]`, equivalently `starts[r] <= l`.

The sequence must provide `size()` and constant-time indexing, with
$N$ below `INT_MAX`. Keys are compared by `<`. Sorting positions by key
and index finds consecutive occurrences. A suffix minimum or prefix
maximum then propagates the constraints. Each call uses $O(N)$ space
and returns an independent nondecreasing array of length $N+1$.

## Methods

| Signature | Behavior | Time |
| --- | --- | --- |
| `template <class Sequence> std::vector<int> distinct_subarray_ends(const Sequence& a)` | Greatest exclusive end for each left boundary. `ends[N] = N`. | $O(N\log N)$ |
| `template <class Sequence> std::vector<int> distinct_subarray_starts(const Sequence& a)` | Smallest start for each exclusive right boundary. `starts[0] = 0`. | $O(N\log N)$ |

## Example

<!-- verify-run -->
```cpp
#include "algo/sequence/distinct_subarray.hpp"
#include <cassert>
#include <string>

int main() {
    auto ends = m1une::algo::distinct_subarray_ends(std::string("abac"));
    long long count = 0;
    for (int l = 0; l < 4; ++l) count += ends[l] - l;
    assert(ends[0] == 2 && count == 8);
}
```
