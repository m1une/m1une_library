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
  - icon: ':warning:'
    path: examples/stress/main.cpp
    title: examples/stress/main.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/algo/sequence/sequence_algorithms.test.cpp
    title: verify/algo/sequence/sequence_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/range_query/range_inversion_count.test.cpp
    title: verify/ds/range_query/range_inversion_count.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"algo/sequence/inversion_count.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <iterator>\n#include <utility>\n#include <vector>\n\nnamespace m1une\
    \ {\nnamespace algo {\n\n// Returns the number of pairs (i, j) with i < j and\
    \ a[i] > a[j].\n// The vector is taken by value because merge sort rearranges\
    \ it.\ntemplate <typename T>\nlong long inversion_count(std::vector<T> a) {\n\
    \    if (std::is_sorted(a.begin(), a.end())) return 0;\n    const int n = int(a.size());\n\
    \    std::vector<T> temp;\n    temp.reserve(n / 2);\n\n    auto merge_sort = [&](auto&\
    \ self, int l, int r) -> long long {\n        if (r - l <= 16) {\n           \
    \ long long inv = 0;\n            for (int i = l + 1; i < r; ++i) {\n        \
    \        if (!(a[i] < a[i - 1])) continue;\n                T value = std::move(a[i]);\n\
    \                int j = i;\n                do {\n                    a[j] =\
    \ std::move(a[j - 1]);\n                    --j;\n                } while (j >\
    \ l && value < a[j - 1]);\n                a[j] = std::move(value);\n        \
    \        inv += i - j;\n            }\n            return inv;\n        }\n\n\
    \        const int m = l + (r - l) / 2;\n        long long inv = self(self, l,\
    \ m) + self(self, m, r);\n        if (!(a[m] < a[m - 1])) return inv;\n\n    \
    \    // While the left half has unread elements, k < j. When it runs\n       \
    \ // out, k == j and the remaining right suffix is already in place.\n       \
    \ temp.assign(std::make_move_iterator(a.begin() + l),\n                    std::make_move_iterator(a.begin()\
    \ + m));\n        int i = 0, j = m, k = l;\n        while (i < m - l && j < r)\
    \ {\n            if (a[j] < temp[i]) {\n                a[k++] = std::move(a[j++]);\n\
    \                inv += m - l - i;\n            } else {\n                a[k++]\
    \ = std::move(temp[i++]);\n            }\n        }\n        std::move(temp.begin()\
    \ + i, temp.end(), a.begin() + k);\n        return inv;\n    };\n\n    return\
    \ merge_sort(merge_sort, 0, n);\n}\n\n}  // namespace algo\n}  // namespace m1une\n\
    \n\n"
  code: "#ifndef M1UNE_ALGO_SEQUENCE_INVERSION_COUNT_HPP\n#define M1UNE_ALGO_SEQUENCE_INVERSION_COUNT_HPP\
    \ 1\n\n#include <algorithm>\n#include <iterator>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace m1une {\nnamespace algo {\n\n// Returns the number of\
    \ pairs (i, j) with i < j and a[i] > a[j].\n// The vector is taken by value because\
    \ merge sort rearranges it.\ntemplate <typename T>\nlong long inversion_count(std::vector<T>\
    \ a) {\n    if (std::is_sorted(a.begin(), a.end())) return 0;\n    const int n\
    \ = int(a.size());\n    std::vector<T> temp;\n    temp.reserve(n / 2);\n\n   \
    \ auto merge_sort = [&](auto& self, int l, int r) -> long long {\n        if (r\
    \ - l <= 16) {\n            long long inv = 0;\n            for (int i = l + 1;\
    \ i < r; ++i) {\n                if (!(a[i] < a[i - 1])) continue;\n         \
    \       T value = std::move(a[i]);\n                int j = i;\n             \
    \   do {\n                    a[j] = std::move(a[j - 1]);\n                  \
    \  --j;\n                } while (j > l && value < a[j - 1]);\n              \
    \  a[j] = std::move(value);\n                inv += i - j;\n            }\n  \
    \          return inv;\n        }\n\n        const int m = l + (r - l) / 2;\n\
    \        long long inv = self(self, l, m) + self(self, m, r);\n        if (!(a[m]\
    \ < a[m - 1])) return inv;\n\n        // While the left half has unread elements,\
    \ k < j. When it runs\n        // out, k == j and the remaining right suffix is\
    \ already in place.\n        temp.assign(std::make_move_iterator(a.begin() + l),\n\
    \                    std::make_move_iterator(a.begin() + m));\n        int i =\
    \ 0, j = m, k = l;\n        while (i < m - l && j < r) {\n            if (a[j]\
    \ < temp[i]) {\n                a[k++] = std::move(a[j++]);\n                inv\
    \ += m - l - i;\n            } else {\n                a[k++] = std::move(temp[i++]);\n\
    \            }\n        }\n        std::move(temp.begin() + i, temp.end(), a.begin()\
    \ + k);\n        return inv;\n    };\n\n    return merge_sort(merge_sort, 0, n);\n\
    }\n\n}  // namespace algo\n}  // namespace m1une\n\n#endif  // M1UNE_ALGO_SEQUENCE_INVERSION_COUNT_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: algo/sequence/inversion_count.hpp
  requiredBy:
  - examples/stress/main.cpp
  - algo/all.hpp
  - algo/sequence/all.hpp
  timestamp: '2026-12-24 23:54:53+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/range_query/range_inversion_count.test.cpp
  - verify/algo/sequence/sequence_algorithms.test.cpp
documentation_of: algo/sequence/inversion_count.hpp
layout: document
title: Inversion Count
---

## Overview

Calculates the number of inversions in a sequence. An inversion is a pair of
indices `(i, j)` such that `i < j` and `a[i] > a[j]`.

The implementation uses merge sort and does not require coordinate compression.
Already sorted input takes linear time. Each merge buffers only its left
half, reusing space for at most $\lfloor N/2\rfloor$ elements. For many
queries on a fixed array, use
[RangeInversionCount](https://m1une.github.io/m1une_library/ds/range_query/range_inversion_count.hpp).

The return type is `long long` because a sequence of size $N$ can have
$N(N-1)/2$ inversions.

## Template Parameters

* `T` must be movable and support a strict weak ordering under `<`.
  Equal values do not count as inversions.

## Functions

| Function | Description | Complexity |
| --- | --- | --- |
| `long long inversion_count(std::vector<T> a)` | Returns the total number of inversions. The argument is taken by value. Use `std::move(a)` if you no longer need the original array to avoid an $O(N)$ copy. | $O(N \log N)$ time, $O(N)$ space |

## Counting subarrays below an average

For an integer threshold $x$, build prefix sums of $a_i-x$ starting with
zero. A nonempty subarray `[l,r)` has average strictly below $x$ exactly
when $p_l > p_r$. Counting inversions of the prefix array gives the answer
in $O(N\log N)$ time and $O(N)$ space. Equal prefixes represent a tie.

For a one-based rank $k$, the floor of the k-th smallest average is the
largest integer $x$ for which fewer than $k$ averages are below $x$.
Use [last_true](https://m1une.github.io/m1une_library/algo/search/bisect.hpp)
with a feasible lower bound and an infeasible upper bound. Choose a type
wide enough for every intermediate prefix sum.

<!-- verify-run -->
```cpp
#include "algo/search/bisect.hpp"
#include "algo/sequence/inversion_count.hpp"
#include <cassert>
#include <utility>

int main() {
    std::vector<long long> a = {1, 4, 1};
    long long k = 4;
    auto answer = m1une::algo::last_true(1, 5, [&](long long x) {
        std::vector<long long> p(a.size() + 1);
        for (int i = 0; i < int(a.size()); ++i) p[i + 1] = p[i] + a[i] - x;
        return m1une::algo::inversion_count(std::move(p)) < k;
    });
    assert(answer == 2);  // 1, 1, 2, 2.5, 2.5, 4
}
```

## Example

```cpp
#include "algo/sequence/inversion_count.hpp"
#include <iostream>
#include <vector>

int main() {
    std::vector<int> a = {2, 4, 1, 3, 5};

    const long long inversions = m1une::algo::inversion_count(a);

    // The inversions are:
    // (2, 1) -> indices 0 and 2
    // (4, 1) -> indices 1 and 2
    // (4, 3) -> indices 1 and 3
    std::cout << "Inversions: " << inversions << "\n"; // Output: 3

    // To avoid copying the array if you don't need it afterward:
    // long long fast_invs = m1une::algo::inversion_count(std::move(a));

    return 0;
}
```
