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
    path: verify/algo/sequence/monotone_stack.test.cpp
    title: verify/algo/sequence/monotone_stack.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"algo/sequence/monotone_stack.hpp\"\n\n\n\n#include <cassert>\n\
    #include <limits>\n#include <vector>\n\nnamespace m1une::algo {\n\nnamespace detail\
    \ {\n\n// The answer at j links to the next candidate on the implicit stack.\n\
    // Each skipped candidate is popped permanently.\ntemplate <bool Left, class Sequence,\
    \ class Accept>\nstd::vector<int> nearest_indices(const Sequence& a, Accept accept)\
    \ {\n    assert(a.size() <= std::numeric_limits<int>::max());\n    const int n\
    \ = int(a.size());\n    std::vector<int> result(n);\n    constexpr int step =\
    \ Left ? 1 : -1;\n    const int missing = Left ? -1 : n;\n    for (int i = Left\
    \ ? 0 : n - 1; i != (Left ? n : -1); i += step) {\n        int j = i - step;\n\
    \        while (j != missing && !accept(a[j], a[i])) j = result[j];\n        result[i]\
    \ = j;\n    }\n    return result;\n}\n\n}  // namespace detail\n\ntemplate <class\
    \ Sequence>\nstd::vector<int> previous_smaller(const Sequence& a) {\n    return\
    \ detail::nearest_indices<true>(a, [](const auto& x, const auto& y) { return x\
    \ < y; });\n}\n\ntemplate <class Sequence>\nstd::vector<int> previous_smaller_or_equal(const\
    \ Sequence& a) {\n    return detail::nearest_indices<true>(a, [](const auto& x,\
    \ const auto& y) { return !(y < x); });\n}\n\ntemplate <class Sequence>\nstd::vector<int>\
    \ previous_greater(const Sequence& a) {\n    return detail::nearest_indices<true>(a,\
    \ [](const auto& x, const auto& y) { return y < x; });\n}\n\ntemplate <class Sequence>\n\
    std::vector<int> previous_greater_or_equal(const Sequence& a) {\n    return detail::nearest_indices<true>(a,\
    \ [](const auto& x, const auto& y) { return !(x < y); });\n}\n\ntemplate <class\
    \ Sequence>\nstd::vector<int> next_smaller(const Sequence& a) {\n    return detail::nearest_indices<false>(a,\
    \ [](const auto& x, const auto& y) { return x < y; });\n}\n\ntemplate <class Sequence>\n\
    std::vector<int> next_smaller_or_equal(const Sequence& a) {\n    return detail::nearest_indices<false>(a,\
    \ [](const auto& x, const auto& y) { return !(y < x); });\n}\n\ntemplate <class\
    \ Sequence>\nstd::vector<int> next_greater(const Sequence& a) {\n    return detail::nearest_indices<false>(a,\
    \ [](const auto& x, const auto& y) { return y < x; });\n}\n\ntemplate <class Sequence>\n\
    std::vector<int> next_greater_or_equal(const Sequence& a) {\n    return detail::nearest_indices<false>(a,\
    \ [](const auto& x, const auto& y) { return !(x < y); });\n}\n\n}  // namespace\
    \ m1une::algo\n\n\n"
  code: "#ifndef M1UNE_ALGO_SEQUENCE_MONOTONE_STACK_HPP\n#define M1UNE_ALGO_SEQUENCE_MONOTONE_STACK_HPP\
    \ 1\n\n#include <cassert>\n#include <limits>\n#include <vector>\n\nnamespace m1une::algo\
    \ {\n\nnamespace detail {\n\n// The answer at j links to the next candidate on\
    \ the implicit stack.\n// Each skipped candidate is popped permanently.\ntemplate\
    \ <bool Left, class Sequence, class Accept>\nstd::vector<int> nearest_indices(const\
    \ Sequence& a, Accept accept) {\n    assert(a.size() <= std::numeric_limits<int>::max());\n\
    \    const int n = int(a.size());\n    std::vector<int> result(n);\n    constexpr\
    \ int step = Left ? 1 : -1;\n    const int missing = Left ? -1 : n;\n    for (int\
    \ i = Left ? 0 : n - 1; i != (Left ? n : -1); i += step) {\n        int j = i\
    \ - step;\n        while (j != missing && !accept(a[j], a[i])) j = result[j];\n\
    \        result[i] = j;\n    }\n    return result;\n}\n\n}  // namespace detail\n\
    \ntemplate <class Sequence>\nstd::vector<int> previous_smaller(const Sequence&\
    \ a) {\n    return detail::nearest_indices<true>(a, [](const auto& x, const auto&\
    \ y) { return x < y; });\n}\n\ntemplate <class Sequence>\nstd::vector<int> previous_smaller_or_equal(const\
    \ Sequence& a) {\n    return detail::nearest_indices<true>(a, [](const auto& x,\
    \ const auto& y) { return !(y < x); });\n}\n\ntemplate <class Sequence>\nstd::vector<int>\
    \ previous_greater(const Sequence& a) {\n    return detail::nearest_indices<true>(a,\
    \ [](const auto& x, const auto& y) { return y < x; });\n}\n\ntemplate <class Sequence>\n\
    std::vector<int> previous_greater_or_equal(const Sequence& a) {\n    return detail::nearest_indices<true>(a,\
    \ [](const auto& x, const auto& y) { return !(x < y); });\n}\n\ntemplate <class\
    \ Sequence>\nstd::vector<int> next_smaller(const Sequence& a) {\n    return detail::nearest_indices<false>(a,\
    \ [](const auto& x, const auto& y) { return x < y; });\n}\n\ntemplate <class Sequence>\n\
    std::vector<int> next_smaller_or_equal(const Sequence& a) {\n    return detail::nearest_indices<false>(a,\
    \ [](const auto& x, const auto& y) { return !(y < x); });\n}\n\ntemplate <class\
    \ Sequence>\nstd::vector<int> next_greater(const Sequence& a) {\n    return detail::nearest_indices<false>(a,\
    \ [](const auto& x, const auto& y) { return y < x; });\n}\n\ntemplate <class Sequence>\n\
    std::vector<int> next_greater_or_equal(const Sequence& a) {\n    return detail::nearest_indices<false>(a,\
    \ [](const auto& x, const auto& y) { return !(x < y); });\n}\n\n}  // namespace\
    \ m1une::algo\n\n#endif  // M1UNE_ALGO_SEQUENCE_MONOTONE_STACK_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: algo/sequence/monotone_stack.hpp
  requiredBy:
  - algo/sequence/all.hpp
  - algo/all.hpp
  timestamp: '2026-12-24 16:05:29+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/algo/sequence/monotone_stack.test.cpp
documentation_of: algo/sequence/monotone_stack.hpp
layout: document
title: Previous and Next Smaller or Greater Elements
---

## Overview

For every position, find the nearest index on one side whose value satisfies
a comparison with the current value. All functions are in `m1une::algo`.
Use them when the array is fixed and all positions are needed.

The input must have constant-time indexing and `size()`. Values need a strict
weak ordering by `<`. Equivalent values count as equal. The length N must fit
in `int`. Each call returns one vector of N indices and leaves the input
unchanged. The result links each index to its predecessor on a monotone stack,
so the scan takes constant extra space beyond the result.

## Functions

For position i, a previous query returns the largest j below i, or -1 if
absent. A next query returns the smallest j above i, or N if absent. The
comparison below is between the candidate and the current element.

| Signature | Condition | Time |
| --- | --- | --- |
| `template <class Sequence> std::vector<int> previous_smaller(const Sequence& a)` | `a[j] < a[i]` | $O(N)$ |
| `template <class Sequence> std::vector<int> previous_smaller_or_equal(const Sequence& a)` | `a[j] <= a[i]` | $O(N)$ |
| `template <class Sequence> std::vector<int> previous_greater(const Sequence& a)` | `a[j] > a[i]` | $O(N)$ |
| `template <class Sequence> std::vector<int> previous_greater_or_equal(const Sequence& a)` | `a[j] >= a[i]` | $O(N)$ |
| `template <class Sequence> std::vector<int> next_smaller(const Sequence& a)` | `a[j] < a[i]` | $O(N)$ |
| `template <class Sequence> std::vector<int> next_smaller_or_equal(const Sequence& a)` | `a[j] <= a[i]` | $O(N)$ |
| `template <class Sequence> std::vector<int> next_greater(const Sequence& a)` | `a[j] > a[i]` | $O(N)$ |
| `template <class Sequence> std::vector<int> next_greater_or_equal(const Sequence& a)` | `a[j] >= a[i]` | $O(N)$ |

## Example

To sum the minima of all nonempty subarrays, assign ties to the rightmost
minimum. Use a strict comparison on the left and allow equality on the right.
Each subarray then contributes exactly once. Swapping the tie rules assigns
each subarray to its leftmost minimum.

<!-- verify-run -->
```cpp
#include "algo/sequence/monotone_stack.hpp"
#include <cassert>
#include <vector>

int main() {
    using namespace m1une::algo;
    std::vector<int> a{3, 1, 1, 2};
    auto l = previous_smaller(a);
    auto r = next_smaller_or_equal(a);
    long long sum = 0;
    for (int i = 0; i < int(a.size()); ++i) {
        sum += 1LL * a[i] * (i - l[i]) * (r[i] - i);
    }
    assert(l[2] == -1 && r[1] == 2 && sum == 13);
}
```
