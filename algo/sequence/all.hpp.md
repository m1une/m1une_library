---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: algo/sequence/inversion_count.hpp
    title: Inversion Count
  - icon: ':heavy_check_mark:'
    path: algo/sequence/lis.hpp
    title: Longest Increasing Subsequence (LIS)
  - icon: ':heavy_check_mark:'
    path: algo/sequence/merge_intervals.hpp
    title: Merge Intervals
  - icon: ':heavy_check_mark:'
    path: algo/sequence/mex.hpp
    title: Mex
  - icon: ':heavy_check_mark:'
    path: algo/sequence/non_adjacent_selection.hpp
    title: Non-Adjacent Selection Sums
  - icon: ':heavy_check_mark:'
    path: algo/sequence/number_of_subsequences.hpp
    title: Number of Subsequences
  - icon: ':heavy_check_mark:'
    path: algo/sequence/run_length_encoding.hpp
    title: Run Length Encoding
  - icon: ':heavy_check_mark:'
    path: algo/sequence/subset_sum.hpp
    title: Meet-in-the-Middle Subset Sum
  _extendedRequiredBy:
  - icon: ':warning:'
    path: algo/all.hpp
    title: Algorithms All
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"algo/sequence/all.hpp\"\n\n\n\n#line 1 \"algo/sequence/inversion_count.hpp\"\
    \n\n\n\n#include <vector>\n\nnamespace m1une {\nnamespace algo {\n\n// Returns\
    \ the number of pairs (i, j) with i < j and a[i] > a[j].\n// The vector is taken\
    \ by value because merge sort rearranges it.\ntemplate <typename T>\nlong long\
    \ inversion_count(std::vector<T> a) {\n    const int n = int(a.size());\n    std::vector<T>\
    \ temp = a;\n\n    auto merge_sort = [&](auto& self, int l, int r) -> long long\
    \ {\n        if (r - l <= 1) return 0;\n\n        const int m = l + (r - l) /\
    \ 2;\n        long long inv = self(self, l, m) + self(self, m, r);\n\n       \
    \ int i = l;\n        int j = m;\n        int k = l;\n        while (i < m &&\
    \ j < r) {\n            if (!(a[j] < a[i])) {\n                temp[k++] = a[i++];\n\
    \            } else {\n                temp[k++] = a[j++];\n                inv\
    \ += m - i;\n            }\n        }\n\n        while (i < m) temp[k++] = a[i++];\n\
    \        while (j < r) temp[k++] = a[j++];\n\n        for (int p = l; p < r; ++p)\
    \ {\n            a[p] = temp[p];\n        }\n\n        return inv;\n    };\n\n\
    \    return merge_sort(merge_sort, 0, n);\n}\n\n}  // namespace algo\n}  // namespace\
    \ m1une\n\n\n#line 1 \"algo/sequence/lis.hpp\"\n\n\n\n#include <algorithm>\n#include\
    \ <iterator>\n#line 7 \"algo/sequence/lis.hpp\"\n\nnamespace m1une {\nnamespace\
    \ algo {\n\n// Returns the zero-based indices of a longest increasing subsequence.\n\
    // If `strict` is false, equal adjacent values are also allowed.\ntemplate <typename\
    \ T>\nstd::vector<int> lis(const std::vector<T>& a, bool strict = true) {\n  \
    \  const int n = int(a.size());\n    std::vector<T> tails;\n    std::vector<int>\
    \ tail_positions;\n    std::vector<int> predecessor(n, -1);\n    tails.reserve(n);\n\
    \    tail_positions.reserve(n);\n\n    for (int i = 0; i < n; ++i) {\n       \
    \ auto it = strict ? std::lower_bound(tails.begin(), tails.end(), a[i])\n    \
    \                     : std::upper_bound(tails.begin(), tails.end(), a[i]);\n\
    \        const int length = int(std::distance(tails.begin(), it));\n\n       \
    \ if (it == tails.end()) {\n            tails.push_back(a[i]);\n            tail_positions.push_back(i);\n\
    \        } else {\n            *it = a[i];\n            tail_positions[length]\
    \ = i;\n        }\n\n        if (length > 0) {\n            predecessor[i] = tail_positions[length\
    \ - 1];\n        }\n    }\n\n    if (tail_positions.empty()) return {};\n\n  \
    \  std::vector<int> result;\n    result.reserve(tail_positions.size());\n    int\
    \ current = tail_positions.back();\n    while (current != -1) {\n        result.push_back(current);\n\
    \        current = predecessor[current];\n    }\n    std::reverse(result.begin(),\
    \ result.end());\n    return result;\n}\n\n}  // namespace algo\n}  // namespace\
    \ m1une\n\n\n#line 1 \"algo/sequence/merge_intervals.hpp\"\n\n\n\n#line 5 \"algo/sequence/merge_intervals.hpp\"\
    \n#include <cassert>\n#include <cstddef>\n#include <utility>\n#line 9 \"algo/sequence/merge_intervals.hpp\"\
    \n\nnamespace m1une {\nnamespace algo {\n\n// Returns the union of half-open intervals\
    \ as sorted, disjoint intervals.\ntemplate <typename T>\nstd::vector<std::pair<T,\
    \ T>> merge_intervals(\n    std::vector<std::pair<T, T>> intervals\n) {\n    for\
    \ (const auto& [left, right] : intervals) {\n        if (right < left) assert(false);\n\
    \    }\n\n    std::sort(\n        intervals.begin(),\n        intervals.end(),\n\
    \        [](const auto& lhs, const auto& rhs) {\n            if (lhs.first < rhs.first)\
    \ return true;\n            if (rhs.first < lhs.first) return false;\n       \
    \     return lhs.second < rhs.second;\n        }\n    );\n\n    std::size_t result_size\
    \ = 0;\n    for (std::size_t index = 0; index < intervals.size(); ++index) {\n\
    \        auto& [left, right] = intervals[index];\n        if (!(left < right))\
    \ continue;\n        if (result_size == 0 || intervals[result_size - 1].second\
    \ < left) {\n            if (result_size != index) {\n                intervals[result_size]\
    \ = std::move(intervals[index]);\n            }\n            ++result_size;\n\
    \        } else if (intervals[result_size - 1].second < right) {\n           \
    \ intervals[result_size - 1].second = std::move(right);\n        }\n    }\n  \
    \  intervals.erase(intervals.begin() + result_size, intervals.end());\n    return\
    \ intervals;\n}\n\n}  // namespace algo\n}  // namespace m1une\n\n\n#line 1 \"\
    algo/sequence/mex.hpp\"\n\n\n\n#line 5 \"algo/sequence/mex.hpp\"\n#include <cstdint>\n\
    #include <limits>\n#include <type_traits>\n#line 9 \"algo/sequence/mex.hpp\"\n\
    \nnamespace m1une {\nnamespace algo {\n\n// Returns the smallest nonnegative integer\
    \ absent from values.\ntemplate <class T>\nint mex(const std::vector<T>& values)\
    \ {\n    static_assert(\n        std::is_integral_v<T> && sizeof(T) <= sizeof(std::uintmax_t),\n\
    \        \"mex requires standard integral values\"\n    );\n    assert(values.size()\
    \ <= static_cast<std::size_t>(std::numeric_limits<int>::max()));\n    const int\
    \ n = int(values.size());\n    std::vector<unsigned char> present(n, 0);\n   \
    \ for (T value : values) {\n        if constexpr (std::is_signed_v<T>) {\n   \
    \         if (value < 0) continue;\n        }\n        if (static_cast<std::uintmax_t>(value)\
    \ < static_cast<std::uintmax_t>(n)) {\n            present[int(value)] = 1;\n\
    \        }\n    }\n    int answer = 0;\n    while (answer < n && present[answer])\
    \ ++answer;\n    return answer;\n}\n\n}  // namespace algo\n}  // namespace m1une\n\
    \n\n#line 1 \"algo/sequence/non_adjacent_selection.hpp\"\n\n\n\n#include <functional>\n\
    #include <queue>\n#line 7 \"algo/sequence/non_adjacent_selection.hpp\"\n\nnamespace\
    \ m1une {\nnamespace algo {\n\nnamespace detail {\n\ntemplate <typename T>\nstruct\
    \ NonAdjacentSelectionEntry {\n    T value;\n    int index;\n};\n\ntemplate <typename\
    \ T, typename Better>\nstruct NonAdjacentSelectionCompare {\n    Better better;\n\
    \n    bool operator()(\n        const NonAdjacentSelectionEntry<T>& lhs,\n   \
    \     const NonAdjacentSelectionEntry<T>& rhs\n    ) const {\n        if (better(lhs.value,\
    \ rhs.value)) return false;\n        if (better(rhs.value, lhs.value)) return\
    \ true;\n        return lhs.index > rhs.index;\n    }\n};\n\ntemplate <typename\
    \ T, typename Better>\nstd::vector<T> non_adjacent_selection_sums(const std::vector<T>&\
    \ values, Better better) {\n    const int n = int(values.size());\n    std::vector<T>\
    \ weight = values;\n    std::vector<int> left(n), right(n);\n    std::vector<char>\
    \ alive(n, true);\n    for (int i = 0; i < n; ++i) {\n        left[i] = i - 1;\n\
    \        right[i] = (i + 1 == n ? -1 : i + 1);\n    }\n\n    using Entry = NonAdjacentSelectionEntry<T>;\n\
    \    using Compare = NonAdjacentSelectionCompare<T, Better>;\n    std::priority_queue<Entry,\
    \ std::vector<Entry>, Compare> heap(Compare{better});\n    for (int i = 0; i <\
    \ n; ++i) heap.push(Entry{weight[i], i});\n\n    std::vector<T> result;\n    result.reserve((n\
    \ + 1) / 2);\n    T sum{};\n    while (int(result.size()) < (n + 1) / 2) {\n \
    \       while (!alive[heap.top().index]) heap.pop();\n        const int current\
    \ = heap.top().index;\n        heap.pop();\n\n        sum += weight[current];\n\
    \        result.push_back(sum);\n\n        const int l = left[current];\n    \
    \    const int r = right[current];\n        if (l != -1 && r != -1) {\n      \
    \      weight[current] = weight[l] + weight[r] - weight[current];\n\n        \
    \    const int ll = left[l];\n            const int rr = right[r];\n         \
    \   alive[l] = false;\n            alive[r] = false;\n            left[current]\
    \ = ll;\n            right[current] = rr;\n            if (ll != -1) right[ll]\
    \ = current;\n            if (rr != -1) left[rr] = current;\n            heap.push(Entry{weight[current],\
    \ current});\n        } else {\n            const int ll = (l == -1 ? -1 : left[l]);\n\
    \            const int rr = (r == -1 ? -1 : right[r]);\n            alive[current]\
    \ = false;\n            if (l != -1) alive[l] = false;\n            if (r != -1)\
    \ alive[r] = false;\n            if (ll != -1) right[ll] = rr;\n            if\
    \ (rr != -1) left[rr] = ll;\n        }\n    }\n    return result;\n}\n\n}  //\
    \ namespace detail\n\n// Entry k - 1 is the maximum sum obtained by selecting\
    \ exactly k values, with\n// no two selected indices adjacent.\ntemplate <typename\
    \ T>\nstd::vector<T> maximum_non_adjacent_selection_sums(const std::vector<T>&\
    \ values) {\n    return detail::non_adjacent_selection_sums(values, std::greater<T>{});\n\
    }\n\n// Entry k - 1 is the minimum sum obtained by selecting exactly k values,\
    \ with\n// no two selected indices adjacent.\ntemplate <typename T>\nstd::vector<T>\
    \ minimum_non_adjacent_selection_sums(const std::vector<T>& values) {\n    return\
    \ detail::non_adjacent_selection_sums(values, std::less<T>{});\n}\n\n}  // namespace\
    \ algo\n}  // namespace m1une\n\n\n#line 1 \"algo/sequence/number_of_subsequences.hpp\"\
    \n\n\n\n#line 6 \"algo/sequence/number_of_subsequences.hpp\"\n\nnamespace m1une\
    \ {\nnamespace algo {\n\n// Returns the number of distinct nonempty subsequences.\n\
    template <class Mint, class T>\nMint number_of_distinct_subsequences(const std::vector<T>&\
    \ values) {\n    std::vector<T> compressed = values;\n    std::sort(compressed.begin(),\
    \ compressed.end());\n    compressed.erase(\n        std::unique(compressed.begin(),\
    \ compressed.end()),\n        compressed.end()\n    );\n\n    std::vector<Mint>\
    \ previous_total(compressed.size(), Mint(0));\n    Mint total = 1;\n    for (const\
    \ T& value : values) {\n        int rank = int(\n            std::lower_bound(\n\
    \                compressed.begin(),\n                compressed.end(),\n    \
    \            value\n            ) - compressed.begin()\n        );\n        Mint\
    \ old_total = total;\n        total = total + total - previous_total[rank];\n\
    \        previous_total[rank] = old_total;\n    }\n    return total - Mint(1);\n\
    }\n\ntemplate <class Mint, class T>\nMint number_of_subsequences(const std::vector<T>&\
    \ values) {\n    return number_of_distinct_subsequences<Mint>(values);\n}\n\n\
    }  // namespace algo\n}  // namespace m1une\n\n\n#line 1 \"algo/sequence/run_length_encoding.hpp\"\
    \n\n\n\n#line 7 \"algo/sequence/run_length_encoding.hpp\"\n\nnamespace m1une {\n\
    namespace algo {\n\ntemplate <typename Container>\nauto run_length_encoding(const\
    \ Container& values) {\n    using T = typename Container::value_type;\n    std::vector<std::pair<T,\
    \ long long>> result;\n\n    auto it = std::begin(values);\n    auto last = std::end(values);\n\
    \    if (it == last) {\n        return result;\n    }\n\n    T current = *it;\n\
    \    long long count = 0;\n    for (; it != last; ++it) {\n        if (*it ==\
    \ current) {\n            ++count;\n        } else {\n            result.emplace_back(current,\
    \ count);\n            current = *it;\n            count = 1;\n        }\n   \
    \ }\n    result.emplace_back(current, count);\n    return result;\n}\n\n}  //\
    \ namespace algo\n}  // namespace m1une\n\n\n#line 1 \"algo/sequence/subset_sum.hpp\"\
    \n\n\n\n#line 8 \"algo/sequence/subset_sum.hpp\"\n\nnamespace m1une {\nnamespace\
    \ algo {\n\nnamespace internal {\n\ntemplate <typename T>\nstd::vector<T> enumerate_sorted_subset_sums(\n\
    \    const std::vector<T>& values,\n    int left,\n    int right\n) {\n    std::vector<T>\
    \ sums(1, T{});\n    std::vector<T> merged;\n\n    for (int i = left; i < right;\
    \ ++i) {\n        const std::size_t size = sums.size();\n        merged.clear();\n\
    \        merged.reserve(size * 2);\n\n        std::size_t without = 0;\n     \
    \   std::size_t with = 0;\n        while (without < size && with < size) {\n \
    \           const T with_current = sums[with] + values[i];\n            if (with_current\
    \ < sums[without]) {\n                merged.push_back(with_current);\n      \
    \          ++with;\n            } else {\n                merged.push_back(sums[without]);\n\
    \                ++without;\n            }\n        }\n        while (without\
    \ < size) {\n            merged.push_back(sums[without]);\n            ++without;\n\
    \        }\n        while (with < size) {\n            merged.push_back(sums[with]\
    \ + values[i]);\n            ++with;\n        }\n        sums.swap(merged);\n\
    \    }\n\n    return sums;\n}\n\n}  // namespace internal\n\n// Returns the sorted\
    \ subset sums of values[0, n / 2) and values[n / 2, n).\ntemplate <typename T>\n\
    std::pair<std::vector<T>, std::vector<T>> enumerate_half_subset_sums(\n    const\
    \ std::vector<T>& values\n) {\n    const int n = int(values.size());\n    const\
    \ int middle = n / 2;\n    return {\n        internal::enumerate_sorted_subset_sums(values,\
    \ 0, middle),\n        internal::enumerate_sorted_subset_sums(values, middle,\
    \ n)\n    };\n}\n\n// Returns the maximum subset sum not exceeding limit.\ntemplate\
    \ <typename T>\nT maximum_subset_sum(const std::vector<T>& values, const T& limit)\
    \ {\n    assert(!(limit < T{}));\n    auto [left_sums, right_sums] = enumerate_half_subset_sums(values);\n\
    \n    T answer{};\n    std::size_t right_count = right_sums.size();\n    for (const\
    \ T& left : left_sums) {\n        while (\n            right_count > 0 &&\n  \
    \          limit < left + right_sums[right_count - 1]\n        ) {\n         \
    \   --right_count;\n        }\n        if (right_count == 0) break;\n\n      \
    \  const T candidate = left + right_sums[right_count - 1];\n        if (answer\
    \ < candidate) answer = candidate;\n    }\n    return answer;\n}\n\n}  // namespace\
    \ algo\n}  // namespace m1une\n\n\n#line 12 \"algo/sequence/all.hpp\"\n\n\n"
  code: '#ifndef M1UNE_ALGO_SEQUENCE_ALL_HPP

    #define M1UNE_ALGO_SEQUENCE_ALL_HPP 1


    #include "inversion_count.hpp"

    #include "lis.hpp"

    #include "merge_intervals.hpp"

    #include "mex.hpp"

    #include "non_adjacent_selection.hpp"

    #include "number_of_subsequences.hpp"

    #include "run_length_encoding.hpp"

    #include "subset_sum.hpp"


    #endif  // M1UNE_ALGO_SEQUENCE_ALL_HPP

    '
  dependsOn:
  - algo/sequence/inversion_count.hpp
  - algo/sequence/lis.hpp
  - algo/sequence/merge_intervals.hpp
  - algo/sequence/mex.hpp
  - algo/sequence/non_adjacent_selection.hpp
  - algo/sequence/number_of_subsequences.hpp
  - algo/sequence/run_length_encoding.hpp
  - algo/sequence/subset_sum.hpp
  isVerificationFile: false
  path: algo/sequence/all.hpp
  requiredBy:
  - algo/all.hpp
  timestamp: '2026-10-06 02:15:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: algo/sequence/all.hpp
layout: document
title: Sequence Algorithms All
---

## Overview

`algo/sequence/all.hpp` includes one-shot algorithms over arrays and sequences.
The public namespace is `m1une::algo`.

## Included Headers

| Header | Contents |
| --- | --- |
| [`algo/sequence/lis.hpp`](https://m1une.github.io/m1une_library/algo/sequence/lis.hpp) | Longest increasing subsequence indices. |
| [`algo/sequence/inversion_count.hpp`](https://m1une.github.io/m1une_library/algo/sequence/inversion_count.hpp) | Inversion count by merge sort. |
| [`algo/sequence/merge_intervals.hpp`](https://m1une.github.io/m1une_library/algo/sequence/merge_intervals.hpp) | Union of half-open intervals. |
| [`algo/sequence/mex.hpp`](https://m1une.github.io/m1une_library/algo/sequence/mex.hpp) | Smallest nonnegative integer missing from a sequence. |
| [`algo/sequence/non_adjacent_selection.hpp`](https://m1une.github.io/m1une_library/algo/sequence/non_adjacent_selection.hpp) | Maximum and minimum exact-count sums with no adjacent selections. |
| [`algo/sequence/number_of_subsequences.hpp`](https://m1une.github.io/m1une_library/algo/sequence/number_of_subsequences.hpp) | Number of distinct nonempty subsequences. |
| [`algo/sequence/run_length_encoding.hpp`](https://m1une.github.io/m1une_library/algo/sequence/run_length_encoding.hpp) | Run-length encoding for consecutive equal values. |
| [`algo/sequence/subset_sum.hpp`](https://m1une.github.io/m1une_library/algo/sequence/subset_sum.hpp) | Meet-in-the-middle subset-sum helpers. |
