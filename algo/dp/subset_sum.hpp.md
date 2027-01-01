---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: utilities/detail/bit_shift.hpp
    title: utilities/detail/bit_shift.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: algo/all.hpp
    title: Algorithms All
  - icon: ':warning:'
    path: algo/dp/all.hpp
    title: DP Algorithms All
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/algo/dp/subset_sum.test.cpp
    title: verify/algo/dp/subset_sum.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"algo/dp/subset_sum.hpp\"\n\n\n\n#include <algorithm>\n#include\
    \ <bit>\n#include <cassert>\n#include <concepts>\n#include <cstddef>\n#include\
    \ <limits>\n#include <optional>\n#include <type_traits>\n#include <utility>\n\
    #include <vector>\n\n#line 1 \"utilities/detail/bit_shift.hpp\"\n\n\n\n#line 10\
    \ \"utilities/detail/bit_shift.hpp\"\n\nnamespace m1une {\nnamespace utilities\
    \ {\nnamespace detail {\n\n// Shift packed unsigned words in place. The caller\
    \ masks the last word.\n// An optional callback observes only newly set bits of\
    \ an OR shift.\ntemplate <bool Merge, class Word, class OnNew = std::nullptr_t>\n\
    void shift_left_blocks(std::vector<Word>& blocks, int k, OnNew on_new = nullptr)\
    \ {\n    constexpr int width = std::numeric_limits<Word>::digits;\n    assert(k\
    \ >= 0);\n    const std::size_t offset = k / width;\n    const int shift = k %\
    \ width;\n    assert(offset <= blocks.size());\n    // Descending writes preserve\
    \ every source, including when offset == 0.\n    for (std::size_t i = blocks.size();\
    \ i > offset;) {\n        const std::size_t src = --i - offset;\n        Word\
    \ value = blocks[src] << shift;\n        if (shift && src) value |= blocks[src\
    \ - 1] >> (width - shift);\n        if constexpr (Merge) {\n            if constexpr\
    \ (!std::is_same_v<OnNew, std::nullptr_t>) {\n                const Word fresh\
    \ = value & ~blocks[i];\n                if (fresh) on_new(i, fresh);\n      \
    \      }\n            blocks[i] |= value;\n        } else {\n            blocks[i]\
    \ = value;\n        }\n    }\n    if constexpr (!Merge) std::fill_n(blocks.begin(),\
    \ offset, Word(0));\n}\n\n}  // namespace detail\n}  // namespace utilities\n\
    }  // namespace m1une\n\n\n#line 16 \"algo/dp/subset_sum.hpp\"\n\nnamespace m1une::algo\
    \ {\n\n// 0/1 subset sums for all prefixes, in O(n + sum(weights)) time and space.\n\
    class SubsetSum {\n    std::vector<int> _weights;\n    std::vector<int> _first;\n\
    \n   public:\n    explicit SubsetSum(std::vector<int> weights) : _weights(std::move(weights))\
    \ {\n        assert(_weights.size() <= std::numeric_limits<int>::max());\n   \
    \     int total = 0;\n        for (int w : _weights) {\n            assert(0 <=\
    \ w && w <= std::numeric_limits<int>::max() - total);\n            total += w;\n\
    \        }\n        _first.assign(std::size_t(total) + 1, -1);\n        _first[0]\
    \ = 0;\n\n        // A zero changes no sums. Keep the last positive step and its\
    \ new sums.\n        int step = 0, prefix_sum = 0;\n        std::vector<int> previous,\
    \ current;\n        for (int i = 0; i < size(); ++i) {\n            const int\
    \ w = _weights[i];\n            if (w == 0) continue;\n            prefix_sum\
    \ += w;\n            if (step == 0) {\n                _first[w] = i + 1;\n  \
    \              previous.push_back(w);\n                step = w;\n           \
    \     continue;\n            }\n\n            current.clear();\n            //\
    \ Walk one run of new sums. The predecessor must predate this item.\n        \
    \    auto extend = [&](long long x) {\n                while (x >= w && x <= prefix_sum\
    \ && _first[x] == -1) {\n                    const int from = _first[x - w];\n\
    \                    if (from == -1 || from == i + 1) break;\n               \
    \     _first[x] = i + 1;\n                    current.push_back(int(x));\n   \
    \                 x += step;\n                }\n            };\n            //\
    \ Each run starts one step past a previous new sum, or at its\n            //\
    \ complement in the current prefix. Candidates may exceed INT_MAX.\n         \
    \   for (int p : previous) {\n                extend(static_cast<long long>(p)\
    \ + step);\n                extend(prefix_sum - p);\n            }\n         \
    \   previous.swap(current);\n            step = w;\n        }\n    }\n\n    int\
    \ size() const { return int(_weights.size()); }\n    int total_sum() const { return\
    \ int(_first.size() - 1); }\n\n    // Minimum prefix length that reaches each\
    \ sum, or -1 if unreachable.\n    const std::vector<int>& first_prefixes() const\
    \ { return _first; }\n\n    int first_prefix(int sum) const {\n        return\
    \ 0 <= sum && sum <= total_sum() ? _first[sum] : -1;\n    }\n\n    bool reachable(int\
    \ sum) const { return first_prefix(sum) != -1; }\n\n    bool reachable_prefix(int\
    \ length, int sum) const {\n        assert(0 <= length && length <= size());\n\
    \        const int first = first_prefix(sum);\n        return first != -1 && first\
    \ <= length;\n    }\n\n    // The earliest prefix forces its last item, so indices\
    \ strictly decrease.\n    std::optional<std::vector<int>> restore(int sum) const\
    \ {\n        if (!reachable(sum)) return std::nullopt;\n        std::vector<int>\
    \ indices;\n        while (sum > 0) {\n            const int i = _first[sum] -\
    \ 1;\n            indices.push_back(i);\n            sum -= _weights[i];\n   \
    \     }\n        std::reverse(indices.begin(), indices.end());\n        return\
    \ indices;\n    }\n};\n\n// Bounded target, still 0/1 items. Store two integers\
    \ per sum and no input copy.\nclass BoundedSubsetSum {\n    int _n;\n    std::vector<int>\
    \ _first, _previous;\n\n   public:\n    template <std::integral T = int>\n   \
    \ BoundedSubsetSum(const std::vector<T>& weights, int limit) {\n        assert(limit\
    \ >= 0 && weights.size() <= std::numeric_limits<int>::max());\n        _n = int(weights.size());\n\
    \        _first.assign(std::size_t(limit) + 1, -1);\n        _previous.resize(_first.size());\n\
    \        _first[0] = 0;\n        using Word = unsigned long long;\n        constexpr\
    \ int width = std::numeric_limits<Word>::digits;\n        std::vector<Word> bits(limit\
    \ / width + 1);\n        bits[0] = 1;\n        // Padding cannot shift back into\
    \ the domain. Mark it as already seen.\n        const int used = int(_first.size()\
    \ % width);\n        if (used) bits.back() |= ~Word(0) << used;\n        for (int\
    \ i = 0; i < _n; ++i) {\n            assert(weights[i] >= 0);\n            if\
    \ (!weights[i] || weights[i] > static_cast<std::common_type_t<T, int>>(limit))\
    \ continue;\n            const int w = int(weights[i]);\n            utilities::detail::shift_left_blocks<true>(bits,\
    \ w, [&](std::size_t block, Word fresh) {\n                while (fresh) {\n \
    \                   const int s = int(block * width + std::countr_zero(fresh));\n\
    \                    _first[s] = i + 1;\n                    _previous[s] = s\
    \ - w;\n                    fresh &= fresh - 1;\n                }\n         \
    \   });\n        }\n    }\n\n    int size() const { return _n; }\n    int limit()\
    \ const { return int(_first.size() - 1); }\n    const std::vector<int>& first_prefixes()\
    \ const { return _first; }\n    int first_prefix(int sum) const {\n        return\
    \ 0 <= sum && sum <= limit() ? _first[sum] : -1;\n    }\n    bool reachable(int\
    \ sum) const { return first_prefix(sum) != -1; }\n    bool reachable_prefix(int\
    \ length, int sum) const {\n        assert(0 <= length && length <= size());\n\
    \        const int first = first_prefix(sum);\n        return first != -1 && first\
    \ <= length;\n    }\n    std::optional<std::vector<int>> restore(int sum) const\
    \ {\n        if (!reachable(sum)) return std::nullopt;\n        std::vector<int>\
    \ indices;\n        for (; sum > 0; sum = _previous[sum]) indices.push_back(_first[sum]\
    \ - 1);\n        std::reverse(indices.begin(), indices.end());\n        return\
    \ indices;\n    }\n};\n\ntemplate <std::integral T = int>\nBoundedSubsetSum subset_sum_with_restore(const\
    \ std::vector<T>& weights, int limit) {\n    return BoundedSubsetSum(weights,\
    \ limit);\n}\n\n}  // namespace m1une::algo\n\n\n"
  code: "#ifndef M1UNE_ALGO_DP_SUBSET_SUM_HPP\n#define M1UNE_ALGO_DP_SUBSET_SUM_HPP\
    \ 1\n\n#include <algorithm>\n#include <bit>\n#include <cassert>\n#include <concepts>\n\
    #include <cstddef>\n#include <limits>\n#include <optional>\n#include <type_traits>\n\
    #include <utility>\n#include <vector>\n\n#include \"../../utilities/detail/bit_shift.hpp\"\
    \n\nnamespace m1une::algo {\n\n// 0/1 subset sums for all prefixes, in O(n + sum(weights))\
    \ time and space.\nclass SubsetSum {\n    std::vector<int> _weights;\n    std::vector<int>\
    \ _first;\n\n   public:\n    explicit SubsetSum(std::vector<int> weights) : _weights(std::move(weights))\
    \ {\n        assert(_weights.size() <= std::numeric_limits<int>::max());\n   \
    \     int total = 0;\n        for (int w : _weights) {\n            assert(0 <=\
    \ w && w <= std::numeric_limits<int>::max() - total);\n            total += w;\n\
    \        }\n        _first.assign(std::size_t(total) + 1, -1);\n        _first[0]\
    \ = 0;\n\n        // A zero changes no sums. Keep the last positive step and its\
    \ new sums.\n        int step = 0, prefix_sum = 0;\n        std::vector<int> previous,\
    \ current;\n        for (int i = 0; i < size(); ++i) {\n            const int\
    \ w = _weights[i];\n            if (w == 0) continue;\n            prefix_sum\
    \ += w;\n            if (step == 0) {\n                _first[w] = i + 1;\n  \
    \              previous.push_back(w);\n                step = w;\n           \
    \     continue;\n            }\n\n            current.clear();\n            //\
    \ Walk one run of new sums. The predecessor must predate this item.\n        \
    \    auto extend = [&](long long x) {\n                while (x >= w && x <= prefix_sum\
    \ && _first[x] == -1) {\n                    const int from = _first[x - w];\n\
    \                    if (from == -1 || from == i + 1) break;\n               \
    \     _first[x] = i + 1;\n                    current.push_back(int(x));\n   \
    \                 x += step;\n                }\n            };\n            //\
    \ Each run starts one step past a previous new sum, or at its\n            //\
    \ complement in the current prefix. Candidates may exceed INT_MAX.\n         \
    \   for (int p : previous) {\n                extend(static_cast<long long>(p)\
    \ + step);\n                extend(prefix_sum - p);\n            }\n         \
    \   previous.swap(current);\n            step = w;\n        }\n    }\n\n    int\
    \ size() const { return int(_weights.size()); }\n    int total_sum() const { return\
    \ int(_first.size() - 1); }\n\n    // Minimum prefix length that reaches each\
    \ sum, or -1 if unreachable.\n    const std::vector<int>& first_prefixes() const\
    \ { return _first; }\n\n    int first_prefix(int sum) const {\n        return\
    \ 0 <= sum && sum <= total_sum() ? _first[sum] : -1;\n    }\n\n    bool reachable(int\
    \ sum) const { return first_prefix(sum) != -1; }\n\n    bool reachable_prefix(int\
    \ length, int sum) const {\n        assert(0 <= length && length <= size());\n\
    \        const int first = first_prefix(sum);\n        return first != -1 && first\
    \ <= length;\n    }\n\n    // The earliest prefix forces its last item, so indices\
    \ strictly decrease.\n    std::optional<std::vector<int>> restore(int sum) const\
    \ {\n        if (!reachable(sum)) return std::nullopt;\n        std::vector<int>\
    \ indices;\n        while (sum > 0) {\n            const int i = _first[sum] -\
    \ 1;\n            indices.push_back(i);\n            sum -= _weights[i];\n   \
    \     }\n        std::reverse(indices.begin(), indices.end());\n        return\
    \ indices;\n    }\n};\n\n// Bounded target, still 0/1 items. Store two integers\
    \ per sum and no input copy.\nclass BoundedSubsetSum {\n    int _n;\n    std::vector<int>\
    \ _first, _previous;\n\n   public:\n    template <std::integral T = int>\n   \
    \ BoundedSubsetSum(const std::vector<T>& weights, int limit) {\n        assert(limit\
    \ >= 0 && weights.size() <= std::numeric_limits<int>::max());\n        _n = int(weights.size());\n\
    \        _first.assign(std::size_t(limit) + 1, -1);\n        _previous.resize(_first.size());\n\
    \        _first[0] = 0;\n        using Word = unsigned long long;\n        constexpr\
    \ int width = std::numeric_limits<Word>::digits;\n        std::vector<Word> bits(limit\
    \ / width + 1);\n        bits[0] = 1;\n        // Padding cannot shift back into\
    \ the domain. Mark it as already seen.\n        const int used = int(_first.size()\
    \ % width);\n        if (used) bits.back() |= ~Word(0) << used;\n        for (int\
    \ i = 0; i < _n; ++i) {\n            assert(weights[i] >= 0);\n            if\
    \ (!weights[i] || weights[i] > static_cast<std::common_type_t<T, int>>(limit))\
    \ continue;\n            const int w = int(weights[i]);\n            utilities::detail::shift_left_blocks<true>(bits,\
    \ w, [&](std::size_t block, Word fresh) {\n                while (fresh) {\n \
    \                   const int s = int(block * width + std::countr_zero(fresh));\n\
    \                    _first[s] = i + 1;\n                    _previous[s] = s\
    \ - w;\n                    fresh &= fresh - 1;\n                }\n         \
    \   });\n        }\n    }\n\n    int size() const { return _n; }\n    int limit()\
    \ const { return int(_first.size() - 1); }\n    const std::vector<int>& first_prefixes()\
    \ const { return _first; }\n    int first_prefix(int sum) const {\n        return\
    \ 0 <= sum && sum <= limit() ? _first[sum] : -1;\n    }\n    bool reachable(int\
    \ sum) const { return first_prefix(sum) != -1; }\n    bool reachable_prefix(int\
    \ length, int sum) const {\n        assert(0 <= length && length <= size());\n\
    \        const int first = first_prefix(sum);\n        return first != -1 && first\
    \ <= length;\n    }\n    std::optional<std::vector<int>> restore(int sum) const\
    \ {\n        if (!reachable(sum)) return std::nullopt;\n        std::vector<int>\
    \ indices;\n        for (; sum > 0; sum = _previous[sum]) indices.push_back(_first[sum]\
    \ - 1);\n        std::reverse(indices.begin(), indices.end());\n        return\
    \ indices;\n    }\n};\n\ntemplate <std::integral T = int>\nBoundedSubsetSum subset_sum_with_restore(const\
    \ std::vector<T>& weights, int limit) {\n    return BoundedSubsetSum(weights,\
    \ limit);\n}\n\n}  // namespace m1une::algo\n\n#endif  // M1UNE_ALGO_DP_SUBSET_SUM_HPP\n"
  dependsOn:
  - utilities/detail/bit_shift.hpp
  isVerificationFile: false
  path: algo/dp/subset_sum.hpp
  requiredBy:
  - algo/dp/all.hpp
  - algo/all.hpp
  timestamp: '2026-12-23 16:23:01+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/algo/dp/subset_sum.test.cpp
documentation_of: algo/dp/subset_sum.hpp
layout: document
title: Integer Subset Sum
---

## Overview

`m1une::algo::SubsetSum` computes the shortest prefix that can make each
sum using each item at most once. It answers reachability queries for any
prefix and can recover one subset of the original indices.

Let $N$ be the number of weights and $S$ their **total sum**. Construction
takes $O(N+S)$ time and space, or $O(S)$ for positive weights. If only sums
up to a small limit $L$ matter and $S$ is large, use `subset_sum_with_restore`
for reconstruction or the lightweight
[bitset helpers](https://m1une.github.io/m1une_library/algo/dp/knapsack.hpp).
For other constraints, see the
[subset sum guide](https://m1une.github.io/m1une_library/algo/sequence/subset_sum.hpp#choosing-a-subset-sum-algorithm).

## Requirements and behavior

Weights are nonnegative integers. Both $N$ and $S$ must fit in `int`.
The constructor owns its input. Pass `std::move(weights)` to reuse its storage.
Zero weights keep their positions in the input and are skipped during recovery.
The empty subset reaches zero even for an empty input.

`first_prefixes()[s]` stores the smallest length $i$ for which a subset of
`weights[0, i)` sums to $s$, or `-1` if none exists. This one array represents
the entire prefix DP. Query methods leave it unchanged. Targets outside
`[0, S]` are unreachable.

## Methods

| Method | Description | Complexity |
| --- | --- | --- |
| `explicit SubsetSum(std::vector<int> weights)` | Computes the first prefix for every sum. | $O(N+S)$ |
| `int size() const` | Returns the original number of items, including zeros. | $O(1)$ |
| `int total_sum() const` | Returns the sum of all weights. | $O(1)$ |
| `const std::vector<int>& first_prefixes() const` | Returns the table of length $S+1$ by reference. | $O(1)$ |
| `int first_prefix(int sum) const` | Returns the shortest prefix length, or `-1` if unreachable. | $O(1)$ |
| `bool reachable(int sum) const` | Tests the full input. | $O(1)$ |
| `bool reachable_prefix(int length, int sum) const` | Tests `weights[0, length)`. Requires `0 <= length <= size()`. | $O(1)$ |
| `std::optional<std::vector<int>> restore(int sum) const` | Returns increasing zero-based indices in the shortest prefix, or `std::nullopt` if unreachable. | $O(K)$ for $K$ returned indices |

If `reachable_prefix(i, s)` is true, all indices returned by `restore(s)`
are less than `i`. For zero, the optional contains an empty vector.

## Bounded targets

`m1une::algo::subset_sum_with_restore(weights, limit)` creates a
`BoundedSubsetSum`. Items are still used at most once. Only sums from zero
through `limit` are recorded. Individual weights can exceed the limit, and
the total need not fit in any integer type. `T` is an integral type, defaulting
to `int`. Weights must be nonnegative and `limit` must be a nonnegative `int`.

Let $L$ be `limit` and $w$ the bit width of `unsigned long long`.
Each shift scans $O(L/w)$ words and records a predecessor only when
a sum first becomes reachable. The result stores two
integer arrays of length $L+1$ and keeps no reference or copy of the input.
Queries use the same prefix convention as `SubsetSum`. A target outside
`[0, limit]` is treated as unreachable.

**Memory for reconstruction.** At $L=10^6$ with 32-bit `int` and $w=64$,
the two result arrays together take 8,000,008 bytes. The packed working
row needs only 125,008 bytes during construction. If you only need the
largest reachable sum, `subset_sum_max_value` avoids both result arrays.

| Method or function | Result | Time |
| --- | --- | --- |
| `BoundedSubsetSum(const std::vector<T>& weights, int limit)` | Builds the bounded tables. | $O(NL/w+L)$ |
| `BoundedSubsetSum subset_sum_with_restore(const std::vector<T>& weights, int limit)` | Returns the same index by value. | $O(NL/w+L)$ |
| `int size() const` | Original number of items. | $O(1)$ |
| `int limit() const` | Largest tracked target. | $O(1)$ |
| `const std::vector<int>& first_prefixes() const` | Earliest prefix lengths by reference. | $O(1)$ |
| `int first_prefix(int sum) const` | Earliest length or `-1`. | $O(1)$ |
| `bool reachable(int sum) const` | Whether a tracked subset exists. | $O(1)$ |
| `bool reachable_prefix(int length, int sum) const` | Whether the first `length` items suffice. Requires `0 <= length <= size()`. | $O(1)$ |
| `std::optional<std::vector<int>> restore(int sum) const` | Increasing original indices, or `std::nullopt`. | $O(K)$ for $K$ indices |

## Example

<!-- verify-run -->
```cpp
#include "algo/dp/subset_sum.hpp"
#include <cassert>
#include <vector>

int main() {
    m1une::algo::SubsetSum sums({0, 5, 2, 5});
    assert(!sums.reachable_prefix(2, 7));
    assert(sums.first_prefix(7) == 3);
    assert(sums.reachable_prefix(3, 7));
    auto indices = sums.restore(7);
    assert(indices && *indices == std::vector<int>({1, 2}));
    assert(!sums.restore(6));

    std::vector<long long> weights = {5, 1000000000000LL, 2, 9};
    auto small = m1une::algo::subset_sum_with_restore(weights, 7);
    assert(small.restore(7).value() == std::vector<int>({0, 2}));
    assert(!small.reachable(9)); // Above the tracked limit.
}
```

## Algorithm

The implementation follows [Um_nik's tutorial](https://codeforces.com/blog/entry/160077).
For consecutive positive weights $b$ and $w$, let $D$ be the sums first
reached when adding $b$. The sums newly reached after adding $w$ form runs
with step $b$. If the prefix now totals $M$, every run starts at $p+b$ or
$M-p$ for some $p\in D$. The second candidate uses the complementary subset.
Each new sum is marked once and supplies two candidates for the next step.

A sum first reached at prefix length $i$ must use index $i-1$. Subtracting
that weight leaves a sum reached strictly earlier, so recovery uses only
the first-prefix table and the weights.
