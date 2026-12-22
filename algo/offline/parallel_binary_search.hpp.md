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
  - icon: ':warning:'
    path: benchmarks/library.cpp
    title: benchmarks/library.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/algo/offline/parallel_binary_search.test.cpp
    title: verify/algo/offline/parallel_binary_search.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"algo/offline/parallel_binary_search.hpp\"\n\n\n\n#include\
    \ <algorithm>\n#include <cassert>\n#include <limits>\n#include <numeric>\n#include\
    \ <vector>\n\nnamespace m1une {\nnamespace algo {\n\ntemplate <class Apply, class\
    \ Check, class Reset>\nstd::vector<int> parallel_binary_search(\n    int query_count,\n\
    \    int event_count,\n    Apply apply,\n    Check check,\n    Reset reset\n)\
    \ {\n    assert(0 <= query_count);\n    assert(0 <= event_count && event_count\
    \ < std::numeric_limits<int>::max());\n    if (query_count == 0) return {};\n\n\
    \    std::vector<int> low(query_count, -1);\n    std::vector<int> high(query_count,\
    \ event_count + 1);\n    std::vector<int> head(event_count + 1, -1), next(query_count);\n\
    \n    while (true) {\n        int last = -1;\n        // Link in reverse so checks\
    \ at the same prefix keep query order.\n        for (int query = query_count -\
    \ 1; query >= 0; --query) {\n            if (low[query] + 1 == high[query]) continue;\n\
    \            const int middle = std::midpoint(low[query], high[query]);\n    \
    \        next[query] = head[middle];\n            head[middle] = query;\n    \
    \        last = std::max(last, middle);\n        }\n        if (last < 0) break;\n\
    \n        reset();\n        for (int middle = 0; middle <= last; ++middle) {\n\
    \            if (middle > 0) apply(middle - 1);\n            for (int query =\
    \ head[middle]; query != -1; query = next[query]) {\n                if (check(query))\
    \ high[query] = middle;\n                else low[query] = middle;\n         \
    \   }\n            head[middle] = -1;\n        }\n    }\n\n    return high;\n\
    }\n\n}  // namespace algo\n}  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_ALGO_OFFLINE_PARALLEL_BINARY_SEARCH_HPP\n#define M1UNE_ALGO_OFFLINE_PARALLEL_BINARY_SEARCH_HPP\
    \ 1\n\n#include <algorithm>\n#include <cassert>\n#include <limits>\n#include <numeric>\n\
    #include <vector>\n\nnamespace m1une {\nnamespace algo {\n\ntemplate <class Apply,\
    \ class Check, class Reset>\nstd::vector<int> parallel_binary_search(\n    int\
    \ query_count,\n    int event_count,\n    Apply apply,\n    Check check,\n   \
    \ Reset reset\n) {\n    assert(0 <= query_count);\n    assert(0 <= event_count\
    \ && event_count < std::numeric_limits<int>::max());\n    if (query_count == 0)\
    \ return {};\n\n    std::vector<int> low(query_count, -1);\n    std::vector<int>\
    \ high(query_count, event_count + 1);\n    std::vector<int> head(event_count +\
    \ 1, -1), next(query_count);\n\n    while (true) {\n        int last = -1;\n \
    \       // Link in reverse so checks at the same prefix keep query order.\n  \
    \      for (int query = query_count - 1; query >= 0; --query) {\n            if\
    \ (low[query] + 1 == high[query]) continue;\n            const int middle = std::midpoint(low[query],\
    \ high[query]);\n            next[query] = head[middle];\n            head[middle]\
    \ = query;\n            last = std::max(last, middle);\n        }\n        if\
    \ (last < 0) break;\n\n        reset();\n        for (int middle = 0; middle <=\
    \ last; ++middle) {\n            if (middle > 0) apply(middle - 1);\n        \
    \    for (int query = head[middle]; query != -1; query = next[query]) {\n    \
    \            if (check(query)) high[query] = middle;\n                else low[query]\
    \ = middle;\n            }\n            head[middle] = -1;\n        }\n    }\n\
    \n    return high;\n}\n\n}  // namespace algo\n}  // namespace m1une\n\n#endif\
    \  // M1UNE_ALGO_OFFLINE_PARALLEL_BINARY_SEARCH_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: algo/offline/parallel_binary_search.hpp
  requiredBy:
  - benchmarks/library.cpp
  - algo/all.hpp
  - algo/offline/all.hpp
  timestamp: '2026-12-22 22:26:03+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/algo/offline/parallel_binary_search.test.cpp
documentation_of: algo/offline/parallel_binary_search.hpp
layout: document
title: Parallel Binary Search
---

## Overview

`parallel_binary_search` solves many monotone prefix-decision queries at once.
It repeatedly resets a mutable state, applies events in increasing order, and
checks the queries whose current midpoint is that prefix length.

The public namespace is `m1une::algo`.

## Function

```cpp
template <class Apply, class Check, class Reset>
std::vector<int> parallel_binary_search(
    int query_count,
    int event_count,
    Apply apply,
    Check check,
    Reset reset
);
```

For each query, the return value is the minimum `k` such that the query is true
after applying events `[0, k)`. If a query is never true, its answer is
`event_count + 1`.

Callbacks:

| Callback | Meaning |
| --- | --- |
| `reset()` | Clears the mutable state to the zero-event state. |
| `apply(event)` | Applies event `event`; events are passed in increasing order inside each round. |
| `check(query)` | Returns whether query `query` is true in the current state. |

Let $E$ be `event_count` and $Q$ be `query_count`. Both counts must be
nonnegative and $E$ must be smaller than `INT_MAX`. Each round stops after
the largest prefix it needs. Callers should use the returned answers and
avoid relying on the final callback state. An empty query list runs no callbacks.
Checks at the same prefix run in query-ID order.

The worst case uses $O((E+Q+1)\log(E+2))$ time for constant-time callbacks
and $O(E+Q)$ auxiliary memory. A round with largest midpoint $P$ calls
`reset` once, `apply` exactly $P$ times and `check` once per unresolved query.
The implementation reuses two flat arrays for the midpoint buckets.

## Example

```cpp
#include "algo/offline/parallel_binary_search.hpp"

#include <vector>

int main() {
    std::vector<int> add = {3, 1, 4};
    std::vector<int> need = {0, 4, 9};
    int current = 0;

    std::vector<int> answer = m1une::algo::parallel_binary_search(
        int(need.size()),
        int(add.size()),
        [&](int event) {
            current += add[event];
        },
        [&](int query) {
            return need[query] <= current;
        },
        [&]() {
            current = 0;
        }
    );
}
```
