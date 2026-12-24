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
    #include <array>\n#include <cassert>\n#include <limits>\n#include <numeric>\n\
    #include <type_traits>\n#include <vector>\n\nnamespace m1une::algo {\n\nnamespace\
    \ detail {\n\n// Fold each repeated key's boundary into the running limit in scan\
    \ order.\ntemplate <bool Start, class Position>\nstd::vector<int> scan_distinct_limits(int\
    \ n, Position position) {\n    std::vector<int> limit(n + 1, Start ? 0 : n);\n\
    \    if constexpr (Start) {\n        for (int i = 0; i < n; ++i) {\n         \
    \   int& last = position(i);\n            limit[i + 1] = std::max(limit[i], last);\n\
    \            last = i + 1;\n        }\n    } else {\n        for (int i = n; i--\
    \ > 0;) {\n            int& next = position(i);\n            limit[i] = std::min(limit[i\
    \ + 1], next);\n            next = i;\n        }\n    }\n    return limit;\n}\n\
    \ntemplate <bool Start, class Sequence>\nstd::vector<int> dense_distinct_limits(const\
    \ Sequence& a, int alphabet_size) {\n    assert(a.size() < std::numeric_limits<int>::max()\
    \ && alphabet_size >= 0);\n    const int n = int(a.size());\n    std::vector<int>\
    \ pos(alphabet_size, Start ? 0 : n);\n    return scan_distinct_limits<Start>(n,\
    \ [&](int i) -> int& {\n        assert(a[i] >= 0 && static_cast<std::size_t>(a[i])\
    \ < pos.size());\n        return pos[a[i]];\n    });\n}\n\n// Link each position\
    \ to the next equal key in one stable tie order.\ntemplate <class Sequence, bool\
    \ Start>\nstd::vector<int> distinct_limits(const Sequence& a) {\n    assert(a.size()\
    \ < std::numeric_limits<int>::max());\n    int n = int(a.size());\n    using Key\
    \ = std::remove_cvref_t<decltype(a[0])>;\n    if constexpr (std::is_integral_v<Key>\
    \ && sizeof(Key) == 1) {\n        std::array<int, 256> pos;\n        pos.fill(Start\
    \ ? 0 : n);\n        return scan_distinct_limits<Start>(n, [&](int i) -> int&\
    \ {\n            return pos[static_cast<unsigned char>(a[i])];\n        });\n\
    \    }\n    std::vector<int> order(n), limit(n + 1, Start ? 0 : n);\n    std::iota(order.begin(),\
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
    \ a) {\n    return detail::distinct_limits<Sequence, true>(a);\n}\n\ntemplate\
    \ <class Sequence>\nstd::vector<int> distinct_subarray_ends(const Sequence& a,\
    \ int alphabet_size) {\n    return detail::dense_distinct_limits<false>(a, alphabet_size);\n\
    }\n\ntemplate <class Sequence>\nstd::vector<int> distinct_subarray_starts(const\
    \ Sequence& a, int alphabet_size) {\n    return detail::dense_distinct_limits<true>(a,\
    \ alphabet_size);\n}\n\n}  // namespace m1une::algo\n\n\n"
  code: "#ifndef M1UNE_ALGO_SEQUENCE_DISTINCT_SUBARRAY_HPP\n#define M1UNE_ALGO_SEQUENCE_DISTINCT_SUBARRAY_HPP\
    \ 1\n\n#include <algorithm>\n#include <array>\n#include <cassert>\n#include <limits>\n\
    #include <numeric>\n#include <type_traits>\n#include <vector>\n\nnamespace m1une::algo\
    \ {\n\nnamespace detail {\n\n// Fold each repeated key's boundary into the running\
    \ limit in scan order.\ntemplate <bool Start, class Position>\nstd::vector<int>\
    \ scan_distinct_limits(int n, Position position) {\n    std::vector<int> limit(n\
    \ + 1, Start ? 0 : n);\n    if constexpr (Start) {\n        for (int i = 0; i\
    \ < n; ++i) {\n            int& last = position(i);\n            limit[i + 1]\
    \ = std::max(limit[i], last);\n            last = i + 1;\n        }\n    } else\
    \ {\n        for (int i = n; i-- > 0;) {\n            int& next = position(i);\n\
    \            limit[i] = std::min(limit[i + 1], next);\n            next = i;\n\
    \        }\n    }\n    return limit;\n}\n\ntemplate <bool Start, class Sequence>\n\
    std::vector<int> dense_distinct_limits(const Sequence& a, int alphabet_size) {\n\
    \    assert(a.size() < std::numeric_limits<int>::max() && alphabet_size >= 0);\n\
    \    const int n = int(a.size());\n    std::vector<int> pos(alphabet_size, Start\
    \ ? 0 : n);\n    return scan_distinct_limits<Start>(n, [&](int i) -> int& {\n\
    \        assert(a[i] >= 0 && static_cast<std::size_t>(a[i]) < pos.size());\n \
    \       return pos[a[i]];\n    });\n}\n\n// Link each position to the next equal\
    \ key in one stable tie order.\ntemplate <class Sequence, bool Start>\nstd::vector<int>\
    \ distinct_limits(const Sequence& a) {\n    assert(a.size() < std::numeric_limits<int>::max());\n\
    \    int n = int(a.size());\n    using Key = std::remove_cvref_t<decltype(a[0])>;\n\
    \    if constexpr (std::is_integral_v<Key> && sizeof(Key) == 1) {\n        std::array<int,\
    \ 256> pos;\n        pos.fill(Start ? 0 : n);\n        return scan_distinct_limits<Start>(n,\
    \ [&](int i) -> int& {\n            return pos[static_cast<unsigned char>(a[i])];\n\
    \        });\n    }\n    std::vector<int> order(n), limit(n + 1, Start ? 0 : n);\n\
    \    std::iota(order.begin(), order.end(), 0);\n    std::sort(order.begin(), order.end(),\
    \ [&](int i, int j) {\n        if (a[i] < a[j]) return true;\n        if (a[j]\
    \ < a[i]) return false;\n        return i < j;\n    });\n    for (int k = 1; k\
    \ < n; ++k) {\n        int i = order[k - 1], j = order[k];\n        if (a[i] <\
    \ a[j]) continue;\n        if constexpr (Start) limit[j + 1] = i + 1;\n      \
    \  else limit[i] = j;\n    }\n    if constexpr (Start) {\n        for (int r =\
    \ 1; r <= n; ++r) limit[r] = std::max(limit[r], limit[r - 1]);\n    } else {\n\
    \        for (int l = n; l-- > 0;) limit[l] = std::min(limit[l], limit[l + 1]);\n\
    \    }\n    return limit;\n}\n\n}  // namespace detail\n\ntemplate <class Sequence>\n\
    std::vector<int> distinct_subarray_ends(const Sequence& a) {\n    return detail::distinct_limits<Sequence,\
    \ false>(a);\n}\n\ntemplate <class Sequence>\nstd::vector<int> distinct_subarray_starts(const\
    \ Sequence& a) {\n    return detail::distinct_limits<Sequence, true>(a);\n}\n\n\
    template <class Sequence>\nstd::vector<int> distinct_subarray_ends(const Sequence&\
    \ a, int alphabet_size) {\n    return detail::dense_distinct_limits<false>(a,\
    \ alphabet_size);\n}\n\ntemplate <class Sequence>\nstd::vector<int> distinct_subarray_starts(const\
    \ Sequence& a, int alphabet_size) {\n    return detail::dense_distinct_limits<true>(a,\
    \ alphabet_size);\n}\n\n}  // namespace m1une::algo\n\n#endif  // M1UNE_ALGO_SEQUENCE_DISTINCT_SUBARRAY_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: algo/sequence/distinct_subarray.hpp
  requiredBy:
  - algo/all.hpp
  - algo/sequence/all.hpp
  timestamp: '2026-12-24 16:05:29+09:00'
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
$N$ below `INT_MAX`. Each call returns an independent nondecreasing array
of length $N+1$ and leaves the sequence unchanged.

- One-byte integral keys such as `char` use a 256-entry table of last
  positions. Signed bytes are indexed by their unsigned representation.
- For integer keys already in `[0, alphabet_size)`, pass a nonnegative
  alphabet size A to use an A-entry table. This takes $O(N+A)$ total space.
- For other ordered keys the single-argument functions sort positions by
  key and index. A suffix minimum or prefix maximum propagates the boundaries.
  Equivalence is defined by `<`. Total space is $O(N)$.


## Methods

| Signature | Behavior | Time |
| --- | --- | --- |
| `template <class Sequence> std::vector<int> distinct_subarray_ends(const Sequence& a)` | Greatest exclusive end for each left boundary. `ends[N] = N`. | $O(N)$ for bytes, $O(N\log N)$ otherwise |
| `template <class Sequence> std::vector<int> distinct_subarray_starts(const Sequence& a)` | Smallest start for each exclusive right boundary. `starts[0] = 0`. | $O(N)$ for bytes, $O(N\log N)$ otherwise |
| `template <class Sequence> std::vector<int> distinct_subarray_ends(const Sequence& a, int alphabet_size)` | Exclusive ends using dense integer keys. | $O(N+A)$ |
| `template <class Sequence> std::vector<int> distinct_subarray_starts(const Sequence& a, int alphabet_size)` | Starts using dense integer keys. | $O(N+A)$ |

## Example

<!-- verify-run -->
```cpp
#include "algo/sequence/distinct_subarray.hpp"
#include <cassert>
#include <string>
#include <vector>

int main() {
    auto ends = m1une::algo::distinct_subarray_ends(std::string("abac"));
    std::vector<int> ids{0, 1, 0, 2};
    assert(ends == m1une::algo::distinct_subarray_ends(ids, 3));
    long long count = 0;
    for (int l = 0; l < 4; ++l) count += ends[l] - l;
    assert(ends[0] == 2 && count == 8);
}
```
