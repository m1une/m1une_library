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
    path: verify/algo/sequence/longest_increasing_subsequence.test.cpp
    title: verify/algo/sequence/longest_increasing_subsequence.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/algo/sequence/sequence_algorithms.test.cpp
    title: verify/algo/sequence/sequence_algorithms.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"algo/sequence/lis.hpp\"\n\n\n\n#include <algorithm>\n#include\
    \ <cassert>\n#include <vector>\n\nnamespace m1une {\nnamespace algo {\n\nnamespace\
    \ lis_detail {\n\n// Traverse in either direction. Reversing both the order of\
    \ indices and\n// the comparison yields lengths starting at each position without\
    \ negation.\ntemplate <bool Reverse, bool Restore, class T>\nstd::vector<int>\
    \ scan(const std::vector<T>& a, bool strict) {\n    const int n = int(a.size());\n\
    \    std::vector<int> tails, data(n);\n    // In restoration mode tails becomes\
    \ the output. Keep its capacity\n    // proportional to the LIS length even for\
    \ a long decreasing input.\n    if constexpr (!Restore) tails.reserve(n);\n  \
    \  auto less = [&](int i, int j) {\n        if constexpr (Reverse) return a[j]\
    \ < a[i];\n        else return a[i] < a[j];\n    };\n    for (int step = 0; step\
    \ < n; ++step) {\n        const int i = Reverse ? n - 1 - step : step;\n     \
    \   auto it = strict ? std::lower_bound(tails.begin(), tails.end(), i, less)\n\
    \                         : std::upper_bound(tails.begin(), tails.end(), i, less);\n\
    \        const int k = int(it - tails.begin());\n        if constexpr (Restore)\
    \ data[i] = k ? tails[k - 1] : -1;\n        else data[i] = k + 1;\n        if\
    \ (it == tails.end()) tails.push_back(i);\n        else *it = i;\n    }\n    if\
    \ constexpr (!Restore) return data;\n    if (tails.empty()) return {};\n    int\
    \ i = tails.back();\n    for (int k = int(tails.size()) - 1; k >= 0; --k) {\n\
    \        tails[k] = i;\n        i = data[i];\n    }\n    return tails;\n}\n\n\
    }  // namespace lis_detail\n\n// Returns zero-based indices. Set strict=false\
    \ to allow equal neighbors.\ntemplate <class T>\nstd::vector<int> lis(const std::vector<T>&\
    \ a, bool strict = true) {\n    return lis_detail::scan<false, true>(a, strict);\n\
    }\n\ntemplate <class T>\nstd::vector<int> lis_dp(const std::vector<T>& a, bool\
    \ strict = true) {\n    return lis_detail::scan<false, false>(a, strict);\n}\n\
    \nstruct LisInfo {\n    int length = 0;\n    std::vector<int> ending, starting;\n\
    \    std::vector<int> candidates, required;\n};\n\nnamespace lis_detail {\n\n\
    template <class T>\nLisInfo classify(const std::vector<T>& a, bool strict) {\n\
    \    LisInfo result;\n    result.ending = lis_dp(a, strict);\n    result.starting\
    \ = scan<true, false>(a, strict);\n    for (int x : result.ending) result.length\
    \ = std::max(result.length, x);\n    for (int i = 0; i < int(a.size()); ++i) {\n\
    \        if (result.ending[i] + result.starting[i] == result.length + 1) {\n \
    \           result.candidates.push_back(i);\n        }\n    }\n    return result;\n\
    }\n\n}  // namespace lis_detail\n\ntemplate <class T>\nstd::vector<int> lis_candidates(const\
    \ std::vector<T>& a, bool strict = true) {\n    return lis_detail::classify(a,\
    \ strict).candidates;\n}\n\ntemplate <class T>\nLisInfo lis_info(const std::vector<T>&\
    \ a, bool strict = true) {\n    LisInfo result = lis_detail::classify(a, strict);\n\
    \    // Every LIS uses exactly one candidate at each length.\n    std::vector<int>\
    \ count(result.length + 1);\n    for (int i : result.candidates) ++count[result.ending[i]];\n\
    \    for (int i : result.candidates) {\n        if (count[result.ending[i]] ==\
    \ 1) result.required.push_back(i);\n    }\n    return result;\n}\n\ntemplate <class\
    \ Weight>\nstruct WeightedLisResult {\n    Weight weight{};\n    std::vector<int>\
    \ indices;\n};\n\n// Fenwick prefix maxima store ending indices. Index -1 is the\
    \ empty subsequence.\ntemplate <class T, class Weight>\nWeightedLisResult<Weight>\
    \ weighted_lis(const std::vector<T>& a,\n                                    \
    \   const std::vector<Weight>& weights,\n                                    \
    \   bool strict = true) {\n    assert(a.size() == weights.size());\n    const\
    \ int n = int(a.size());\n    std::vector<T> keys = a;\n    std::sort(keys.begin(),\
    \ keys.end());\n    std::vector<int> best(n + 1, -1), parent(n);\n    std::vector<Weight>\
    \ dp(n);\n    auto better = [&](int i, int j) {\n        if (j == -1) return i;\n\
    \        if (i == -1) return Weight{} < dp[j] ? j : i;\n        return dp[i] <\
    \ dp[j] ? j : i;\n    };\n    int last = -1;\n    for (int i = 0; i < n; ++i)\
    \ {\n        const int rank = int(std::lower_bound(keys.begin(), keys.end(), a[i])\
    \ - keys.begin()) + 1;\n        int prev = -1;\n        for (int j = rank - int(strict);\
    \ j; j -= j & -j) prev = better(prev, best[j]);\n        parent[i] = prev;\n \
    \       dp[i] = prev < 0 ? weights[i] : dp[prev] + weights[i];\n        for (int\
    \ j = rank; j <= n; j += j & -j) best[j] = better(best[j], i);\n        last =\
    \ better(last, i);\n    }\n    WeightedLisResult<Weight> result;\n    if (last\
    \ != -1) result.weight = dp[last];\n    for (int i = last; i != -1; i = parent[i])\
    \ result.indices.push_back(i);\n    std::reverse(result.indices.begin(), result.indices.end());\n\
    \    return result;\n}\n\n}  // namespace algo\n}  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_ALGO_SEQUENCE_LIS_HPP\n#define M1UNE_ALGO_SEQUENCE_LIS_HPP\
    \ 1\n\n#include <algorithm>\n#include <cassert>\n#include <vector>\n\nnamespace\
    \ m1une {\nnamespace algo {\n\nnamespace lis_detail {\n\n// Traverse in either\
    \ direction. Reversing both the order of indices and\n// the comparison yields\
    \ lengths starting at each position without negation.\ntemplate <bool Reverse,\
    \ bool Restore, class T>\nstd::vector<int> scan(const std::vector<T>& a, bool\
    \ strict) {\n    const int n = int(a.size());\n    std::vector<int> tails, data(n);\n\
    \    // In restoration mode tails becomes the output. Keep its capacity\n    //\
    \ proportional to the LIS length even for a long decreasing input.\n    if constexpr\
    \ (!Restore) tails.reserve(n);\n    auto less = [&](int i, int j) {\n        if\
    \ constexpr (Reverse) return a[j] < a[i];\n        else return a[i] < a[j];\n\
    \    };\n    for (int step = 0; step < n; ++step) {\n        const int i = Reverse\
    \ ? n - 1 - step : step;\n        auto it = strict ? std::lower_bound(tails.begin(),\
    \ tails.end(), i, less)\n                         : std::upper_bound(tails.begin(),\
    \ tails.end(), i, less);\n        const int k = int(it - tails.begin());\n   \
    \     if constexpr (Restore) data[i] = k ? tails[k - 1] : -1;\n        else data[i]\
    \ = k + 1;\n        if (it == tails.end()) tails.push_back(i);\n        else *it\
    \ = i;\n    }\n    if constexpr (!Restore) return data;\n    if (tails.empty())\
    \ return {};\n    int i = tails.back();\n    for (int k = int(tails.size()) -\
    \ 1; k >= 0; --k) {\n        tails[k] = i;\n        i = data[i];\n    }\n    return\
    \ tails;\n}\n\n}  // namespace lis_detail\n\n// Returns zero-based indices. Set\
    \ strict=false to allow equal neighbors.\ntemplate <class T>\nstd::vector<int>\
    \ lis(const std::vector<T>& a, bool strict = true) {\n    return lis_detail::scan<false,\
    \ true>(a, strict);\n}\n\ntemplate <class T>\nstd::vector<int> lis_dp(const std::vector<T>&\
    \ a, bool strict = true) {\n    return lis_detail::scan<false, false>(a, strict);\n\
    }\n\nstruct LisInfo {\n    int length = 0;\n    std::vector<int> ending, starting;\n\
    \    std::vector<int> candidates, required;\n};\n\nnamespace lis_detail {\n\n\
    template <class T>\nLisInfo classify(const std::vector<T>& a, bool strict) {\n\
    \    LisInfo result;\n    result.ending = lis_dp(a, strict);\n    result.starting\
    \ = scan<true, false>(a, strict);\n    for (int x : result.ending) result.length\
    \ = std::max(result.length, x);\n    for (int i = 0; i < int(a.size()); ++i) {\n\
    \        if (result.ending[i] + result.starting[i] == result.length + 1) {\n \
    \           result.candidates.push_back(i);\n        }\n    }\n    return result;\n\
    }\n\n}  // namespace lis_detail\n\ntemplate <class T>\nstd::vector<int> lis_candidates(const\
    \ std::vector<T>& a, bool strict = true) {\n    return lis_detail::classify(a,\
    \ strict).candidates;\n}\n\ntemplate <class T>\nLisInfo lis_info(const std::vector<T>&\
    \ a, bool strict = true) {\n    LisInfo result = lis_detail::classify(a, strict);\n\
    \    // Every LIS uses exactly one candidate at each length.\n    std::vector<int>\
    \ count(result.length + 1);\n    for (int i : result.candidates) ++count[result.ending[i]];\n\
    \    for (int i : result.candidates) {\n        if (count[result.ending[i]] ==\
    \ 1) result.required.push_back(i);\n    }\n    return result;\n}\n\ntemplate <class\
    \ Weight>\nstruct WeightedLisResult {\n    Weight weight{};\n    std::vector<int>\
    \ indices;\n};\n\n// Fenwick prefix maxima store ending indices. Index -1 is the\
    \ empty subsequence.\ntemplate <class T, class Weight>\nWeightedLisResult<Weight>\
    \ weighted_lis(const std::vector<T>& a,\n                                    \
    \   const std::vector<Weight>& weights,\n                                    \
    \   bool strict = true) {\n    assert(a.size() == weights.size());\n    const\
    \ int n = int(a.size());\n    std::vector<T> keys = a;\n    std::sort(keys.begin(),\
    \ keys.end());\n    std::vector<int> best(n + 1, -1), parent(n);\n    std::vector<Weight>\
    \ dp(n);\n    auto better = [&](int i, int j) {\n        if (j == -1) return i;\n\
    \        if (i == -1) return Weight{} < dp[j] ? j : i;\n        return dp[i] <\
    \ dp[j] ? j : i;\n    };\n    int last = -1;\n    for (int i = 0; i < n; ++i)\
    \ {\n        const int rank = int(std::lower_bound(keys.begin(), keys.end(), a[i])\
    \ - keys.begin()) + 1;\n        int prev = -1;\n        for (int j = rank - int(strict);\
    \ j; j -= j & -j) prev = better(prev, best[j]);\n        parent[i] = prev;\n \
    \       dp[i] = prev < 0 ? weights[i] : dp[prev] + weights[i];\n        for (int\
    \ j = rank; j <= n; j += j & -j) best[j] = better(best[j], i);\n        last =\
    \ better(last, i);\n    }\n    WeightedLisResult<Weight> result;\n    if (last\
    \ != -1) result.weight = dp[last];\n    for (int i = last; i != -1; i = parent[i])\
    \ result.indices.push_back(i);\n    std::reverse(result.indices.begin(), result.indices.end());\n\
    \    return result;\n}\n\n}  // namespace algo\n}  // namespace m1une\n\n#endif\
    \  // M1UNE_ALGO_SEQUENCE_LIS_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: algo/sequence/lis.hpp
  requiredBy:
  - algo/all.hpp
  - algo/sequence/all.hpp
  timestamp: '2026-12-23 16:23:01+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/algo/sequence/sequence_algorithms.test.cpp
  - verify/algo/sequence/longest_increasing_subsequence.test.cpp
documentation_of: algo/sequence/lis.hpp
layout: document
title: Longest Increasing Subsequence (LIS)
---

## Overview

Use `m1une::algo::lis` for one longest increasing subsequence or `lis_dp`
for the best length ending at each position. `lis_info` also classifies
which positions can or must occur in an optimal solution. `weighted_lis`
maximizes total weight and reconstructs one solution.

## Requirements and behavior

All indices are zero-based. All functions use `<` on `T` and take `strict = false`
to allow equal adjacent values. For the weighted version, both arrays
must have equal length. `Weight{}` is zero. Comparison, addition and every
intermediate sum must be supported by `Weight`. The empty subsequence is
allowed and is returned when the best weight is zero.

## Functions

Each call uses $O(N)$ space. No reverse pass is needed for `lis` or `lis_dp`.

| Function | Result | Time |
| --- | --- | --- |
| `std::vector<int> lis(const std::vector<T>& a, bool strict = true)` | Indices of one longest subsequence. | $O(N\log N)$ |
| `std::vector<int> lis_dp(const std::vector<T>& a, bool strict = true)` | Length of the longest subsequence ending at each index, including that index. | $O(N\log N)$ |
| `LisInfo lis_info(const std::vector<T>& a, bool strict = true)` | Length, both DP arrays and both index lists. | $O(N\log N)$ |
| `std::vector<int> lis_candidates(const std::vector<T>& a, bool strict = true)` | Indices belonging to at least one LIS, in increasing order. | $O(N\log N)$ |
| `WeightedLisResult<Weight> weighted_lis(const std::vector<T>& a, const std::vector<Weight>& weights, bool strict = true)` | Maximum `weight` and increasing `indices`. | $O(N\log N)$ |

`LisInfo` stores `int length` and four `std::vector<int>` fields.
`ending[i]` and `starting[i]` include `i`. Index `i` belongs to `candidates`
exactly when `ending[i] + starting[i] == length + 1`. Each LIS picks exactly
one candidate at each ending length. A candidate is in `required` if it is
the only choice at its length. Both lists contain original indices in
increasing order. Empty input yields length zero and empty lists.

## Example

<!-- verify-run -->
```cpp
#include "algo/sequence/lis.hpp"
#include <cassert>
#include <vector>

int main() {
    using namespace m1une::algo;
    std::vector<int> a = {1, 3, 2, 4};
    auto info = lis_info(a);
    assert(info.ending == std::vector<int>({1, 2, 2, 3}));
    assert(info.length == 3 && info.candidates.size() == 4);
    assert(info.required == std::vector<int>({0, 3}));
    std::vector<long long> weights = {2, 5, 8, -4};
    auto best = weighted_lis(a, weights);
    assert(best.weight == 10 && best.indices == std::vector<int>({0, 2}));
}
```
