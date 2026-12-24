---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: algo/all.hpp
    title: Algorithms All
  - icon: ':warning:'
    path: algo/offline/all.hpp
    title: Offline Algorithms All
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/algo/offline/stride_additions.test.cpp
    title: verify/algo/offline/stride_additions.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"algo/offline/stride_additions.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <cassert>\n#include <cmath>\n#include <limits>\n#include <type_traits>\n\
    #include <vector>\n\nnamespace m1une::algo {\n\ntemplate <class T>\nstruct StrideAddition\
    \ {\n    int left, right, step;\n    T value;\n};\n\n// Add value at left, left\
    \ + step, ... strictly before right.\ntemplate <class T>\nstd::vector<T> stride_additions(int\
    \ n, const std::vector<StrideAddition<T>>& updates) {\n    assert(n >= 0 && updates.size()\
    \ <= std::size_t(std::numeric_limits<int>::max()));\n    int limit = std::min(n,\
    \ int(std::ceil(std::sqrt(updates.size()))));\n    std::vector<std::vector<int>>\
    \ groups(limit + 1);\n    std::vector<long long> visits(limit + 1);\n    // A\
    \ cancellation can negate the minimum signed value. Accumulate modulo\n    //\
    \ the word size for built-in integers, including at the last update.\n    using\
    \ Cell = typename std::conditional_t<std::is_integral_v<T> && std::is_signed_v<T>,\n\
    \                                              std::make_unsigned<T>, std::type_identity<T>>::type;\n\
    \    std::vector<T> result(n);\n    std::vector<Cell> diff;\n    auto direct =\
    \ [&](const StrideAddition<T>& u) {\n        for (long long i = u.left; i < u.right;\
    \ i += u.step) result[i] += Cell(u.value);\n    };\n    for (int i = 0; i < int(updates.size());\
    \ ++i) {\n        const auto& u = updates[i];\n        assert(0 <= u.left && u.left\
    \ <= u.right && u.right <= n && u.step > 0);\n        if (u.left == u.right) continue;\n\
    \        if (u.step > limit) {\n            direct(u);\n        } else {\n   \
    \         groups[u.step].push_back(i);\n            visits[u.step] += 1 + (u.right\
    \ - u.left - 1) / u.step;\n        }\n    }\n    for (int d = 1; d <= limit; ++d)\
    \ {\n        if (visits[d] <= n) {\n            for (int i : groups[d]) direct(updates[i]);\n\
    \            continue;\n        }\n        diff.assign(n, Cell{});\n        for\
    \ (int i : groups[d]) {\n            const auto& u = updates[i];\n           \
    \ diff[u.left] += u.value;\n            // Cancel at the first index in this progression\
    \ outside the range.\n            long long stop = u.left + (1LL + (u.right -\
    \ u.left - 1) / d) * d;\n            if (stop < n) diff[stop] -= u.value;\n  \
    \      }\n        for (int i = 0; i < d; ++i) result[i] += diff[i];\n        for\
    \ (int i = d; i < n; ++i) {\n            diff[i] += diff[i - d];\n           \
    \ result[i] += diff[i];\n        }\n    }\n    return result;\n}\n\n}  // namespace\
    \ m1une::algo\n\n\n"
  code: "#ifndef M1UNE_ALGO_OFFLINE_STRIDE_ADDITIONS_HPP\n#define M1UNE_ALGO_OFFLINE_STRIDE_ADDITIONS_HPP\
    \ 1\n\n#include <algorithm>\n#include <cassert>\n#include <cmath>\n#include <limits>\n\
    #include <type_traits>\n#include <vector>\n\nnamespace m1une::algo {\n\ntemplate\
    \ <class T>\nstruct StrideAddition {\n    int left, right, step;\n    T value;\n\
    };\n\n// Add value at left, left + step, ... strictly before right.\ntemplate\
    \ <class T>\nstd::vector<T> stride_additions(int n, const std::vector<StrideAddition<T>>&\
    \ updates) {\n    assert(n >= 0 && updates.size() <= std::size_t(std::numeric_limits<int>::max()));\n\
    \    int limit = std::min(n, int(std::ceil(std::sqrt(updates.size()))));\n   \
    \ std::vector<std::vector<int>> groups(limit + 1);\n    std::vector<long long>\
    \ visits(limit + 1);\n    // A cancellation can negate the minimum signed value.\
    \ Accumulate modulo\n    // the word size for built-in integers, including at\
    \ the last update.\n    using Cell = typename std::conditional_t<std::is_integral_v<T>\
    \ && std::is_signed_v<T>,\n                                              std::make_unsigned<T>,\
    \ std::type_identity<T>>::type;\n    std::vector<T> result(n);\n    std::vector<Cell>\
    \ diff;\n    auto direct = [&](const StrideAddition<T>& u) {\n        for (long\
    \ long i = u.left; i < u.right; i += u.step) result[i] += Cell(u.value);\n   \
    \ };\n    for (int i = 0; i < int(updates.size()); ++i) {\n        const auto&\
    \ u = updates[i];\n        assert(0 <= u.left && u.left <= u.right && u.right\
    \ <= n && u.step > 0);\n        if (u.left == u.right) continue;\n        if (u.step\
    \ > limit) {\n            direct(u);\n        } else {\n            groups[u.step].push_back(i);\n\
    \            visits[u.step] += 1 + (u.right - u.left - 1) / u.step;\n        }\n\
    \    }\n    for (int d = 1; d <= limit; ++d) {\n        if (visits[d] <= n) {\n\
    \            for (int i : groups[d]) direct(updates[i]);\n            continue;\n\
    \        }\n        diff.assign(n, Cell{});\n        for (int i : groups[d]) {\n\
    \            const auto& u = updates[i];\n            diff[u.left] += u.value;\n\
    \            // Cancel at the first index in this progression outside the range.\n\
    \            long long stop = u.left + (1LL + (u.right - u.left - 1) / d) * d;\n\
    \            if (stop < n) diff[stop] -= u.value;\n        }\n        for (int\
    \ i = 0; i < d; ++i) result[i] += diff[i];\n        for (int i = d; i < n; ++i)\
    \ {\n            diff[i] += diff[i - d];\n            result[i] += diff[i];\n\
    \        }\n    }\n    return result;\n}\n\n}  // namespace m1une::algo\n\n#endif\
    \  // M1UNE_ALGO_OFFLINE_STRIDE_ADDITIONS_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: algo/offline/stride_additions.hpp
  requiredBy:
  - algo/all.hpp
  - algo/offline/all.hpp
  timestamp: '2026-12-24 23:54:53+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/algo/offline/stride_additions.test.cpp
documentation_of: algo/offline/stride_additions.hpp
layout: document
title: Offline Stride Additions
---

## Overview

Use `m1une::algo::stride_additions` when each update adds a constant at
regularly spaced positions. Only the final array is computed. For example,
a periodic event starting at time 2 and repeating every 3 steps until time
10 contributes at 2, 5 and 8.

## Interface

`StrideAddition<T>` is an aggregate with fields `int left, right, step` and
`T value` in that order. Require `0 <= left <= right <= n` and `step > 0`.
Each update adds `value` at every `left + k * step < right` for $k \ge 0$.
An empty range has no effect. The update count $Q$ must fit in `int`.

`T` supports commutative addition, `+=` and `-=` with zero `T{}`.
Built-in signed integers use unsigned arithmetic for cancellation. Choose
a type wide enough for the final entries.

| Function | Description | Time | Space |
| --- | --- | --- | --- |
| `template<class T> std::vector<T> stride_additions(int n, const std::vector<StrideAddition<T>>& updates)` | Returns the length-`n` array obtained by applying all updates to zeros. The input stays unchanged. | $O(n\sqrt Q+n+Q)$ | $O(n+Q)$ |

## Example

<!-- verify-run -->
```cpp
#include "algo/offline/stride_additions.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<m1une::algo::StrideAddition<int>> updates;
    updates.push_back({2, 10, 3, 5});
    updates.push_back({1, 8, 2, -2});
    auto a = m1une::algo::stride_additions(10, updates);
    assert(a == std::vector<int>({0, -2, 5, -2, 0, 3, 0, -2, 5, 0}));
}
```

## How it works

Steps larger than $\lceil\sqrt Q\rceil$ visit few positions per update.
For each smaller step $d$, the algorithm counts the visits first. If there
are at most $n$, it adds directly. Otherwise a difference array records the
first affected index and the first index of the same progression outside the
range. Accumulating from $d$ positions earlier applies the entire group in
$O(n)$ time plus the cost of reading its updates. The array is reused for
the next step.
