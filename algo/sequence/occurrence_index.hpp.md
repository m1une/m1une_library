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
  - icon: ':heavy_check_mark:'
    path: string/all.hpp
    title: String Algorithms Bundle
  - icon: ':heavy_check_mark:'
    path: string/longest_common_subsequence.hpp
    title: Longest Common Subsequence
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/algo/sequence/occurrence_index.test.cpp
    title: verify/algo/sequence/occurrence_index.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/string/longest_common_subsequence.test.cpp
    title: verify/string/longest_common_subsequence.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/string/prefix_substring_lcs.test.cpp
    title: verify/string/prefix_substring_lcs.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/string/string_algorithms.test.cpp
    title: verify/string/string_algorithms.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"algo/sequence/occurrence_index.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <cassert>\n#include <limits>\n#include <numeric>\n#include <span>\n#include\
    \ <vector>\n\nnamespace m1une::algo {\n\n// Positions are stored contiguously\
    \ in (value, index) order.\ntemplate <class T>\nclass OccurrenceIndex {\n    std::vector<T>\
    \ _keys;\n    std::vector<int> _offset;\n    std::vector<int> _positions;\n\n\
    \   public:\n    template <class Sequence>\n    explicit OccurrenceIndex(const\
    \ Sequence& values) {\n        assert(values.size() <= std::numeric_limits<int>::max());\n\
    \        _positions.resize(values.size());\n        std::iota(_positions.begin(),\
    \ _positions.end(), 0);\n        std::sort(_positions.begin(), _positions.end(),\
    \ [&](int i, int j) {\n            if (values[i] < values[j]) return true;\n \
    \           if (values[j] < values[i]) return false;\n            return i < j;\n\
    \        });\n        for (int i = 0; i < size(); ++i) {\n            const auto&\
    \ x = values[_positions[i]];\n            if (_keys.empty() || _keys.back() <\
    \ x) {\n                _keys.push_back(x);\n                _offset.push_back(i);\n\
    \            }\n        }\n        _offset.push_back(size());\n    }\n\n    int\
    \ size() const { return int(_positions.size()); }\n\n    std::span<const int>\
    \ positions(const T& x) const {\n        auto it = std::lower_bound(_keys.begin(),\
    \ _keys.end(), x);\n        if (it == _keys.end() || x < *it) return {};\n   \
    \     int k = int(it - _keys.begin());\n        return std::span<const int>(_positions).subspan(_offset[k],\
    \ _offset[k + 1] - _offset[k]);\n    }\n\n    std::span<const int> positions(int\
    \ l, int r, const T& x) const {\n        assert(0 <= l && l <= r && r <= size());\n\
    \        auto p = positions(x);\n        if (p.empty()) return {};\n        auto\
    \ first = l == 0 ? p.begin() : std::lower_bound(p.begin(), p.end(), l);\n    \
    \    auto last = r == size() ? p.end() : std::lower_bound(first, p.end(), r);\n\
    \        return {first, last};\n    }\n\n    int count(int l, int r, const T&\
    \ x) const {\n        return int(positions(l, r, x).size());\n    }\n\n    int\
    \ next(int l, const T& x) const {\n        auto p = positions(l, size(), x);\n\
    \        return p.empty() ? size() : p.front();\n    }\n\n    int prev(int r,\
    \ const T& x) const {\n        auto p = positions(0, r, x);\n        return p.empty()\
    \ ? -1 : p.back();\n    }\n};\n\ntemplate <class Sequence>\nOccurrenceIndex(const\
    \ Sequence&) -> OccurrenceIndex<typename Sequence::value_type>;\n\n}  // namespace\
    \ m1une::algo\n\n\n"
  code: "#ifndef M1UNE_ALGO_SEQUENCE_OCCURRENCE_INDEX_HPP\n#define M1UNE_ALGO_SEQUENCE_OCCURRENCE_INDEX_HPP\
    \ 1\n\n#include <algorithm>\n#include <cassert>\n#include <limits>\n#include <numeric>\n\
    #include <span>\n#include <vector>\n\nnamespace m1une::algo {\n\n// Positions\
    \ are stored contiguously in (value, index) order.\ntemplate <class T>\nclass\
    \ OccurrenceIndex {\n    std::vector<T> _keys;\n    std::vector<int> _offset;\n\
    \    std::vector<int> _positions;\n\n   public:\n    template <class Sequence>\n\
    \    explicit OccurrenceIndex(const Sequence& values) {\n        assert(values.size()\
    \ <= std::numeric_limits<int>::max());\n        _positions.resize(values.size());\n\
    \        std::iota(_positions.begin(), _positions.end(), 0);\n        std::sort(_positions.begin(),\
    \ _positions.end(), [&](int i, int j) {\n            if (values[i] < values[j])\
    \ return true;\n            if (values[j] < values[i]) return false;\n       \
    \     return i < j;\n        });\n        for (int i = 0; i < size(); ++i) {\n\
    \            const auto& x = values[_positions[i]];\n            if (_keys.empty()\
    \ || _keys.back() < x) {\n                _keys.push_back(x);\n              \
    \  _offset.push_back(i);\n            }\n        }\n        _offset.push_back(size());\n\
    \    }\n\n    int size() const { return int(_positions.size()); }\n\n    std::span<const\
    \ int> positions(const T& x) const {\n        auto it = std::lower_bound(_keys.begin(),\
    \ _keys.end(), x);\n        if (it == _keys.end() || x < *it) return {};\n   \
    \     int k = int(it - _keys.begin());\n        return std::span<const int>(_positions).subspan(_offset[k],\
    \ _offset[k + 1] - _offset[k]);\n    }\n\n    std::span<const int> positions(int\
    \ l, int r, const T& x) const {\n        assert(0 <= l && l <= r && r <= size());\n\
    \        auto p = positions(x);\n        if (p.empty()) return {};\n        auto\
    \ first = l == 0 ? p.begin() : std::lower_bound(p.begin(), p.end(), l);\n    \
    \    auto last = r == size() ? p.end() : std::lower_bound(first, p.end(), r);\n\
    \        return {first, last};\n    }\n\n    int count(int l, int r, const T&\
    \ x) const {\n        return int(positions(l, r, x).size());\n    }\n\n    int\
    \ next(int l, const T& x) const {\n        auto p = positions(l, size(), x);\n\
    \        return p.empty() ? size() : p.front();\n    }\n\n    int prev(int r,\
    \ const T& x) const {\n        auto p = positions(0, r, x);\n        return p.empty()\
    \ ? -1 : p.back();\n    }\n};\n\ntemplate <class Sequence>\nOccurrenceIndex(const\
    \ Sequence&) -> OccurrenceIndex<typename Sequence::value_type>;\n\n}  // namespace\
    \ m1une::algo\n\n#endif  // M1UNE_ALGO_SEQUENCE_OCCURRENCE_INDEX_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: algo/sequence/occurrence_index.hpp
  requiredBy:
  - algo/sequence/all.hpp
  - algo/all.hpp
  - string/longest_common_subsequence.hpp
  - string/all.hpp
  timestamp: '2026-12-24 15:15:53+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/algo/sequence/occurrence_index.test.cpp
  - verify/string/prefix_substring_lcs.test.cpp
  - verify/string/string_algorithms.test.cpp
  - verify/string/longest_common_subsequence.test.cpp
documentation_of: algo/sequence/occurrence_index.hpp
layout: document
title: Occurrence Index
---

## Overview

`m1une::algo::OccurrenceIndex` groups the positions of each value in a static
sequence. Use `positions(l, r, x)` to get the original indices of all matches
in `[l,r)`. The returned span is sorted, so its first, last and k-th positions
are available in constant time after lookup.

Use a [wavelet matrix](https://m1une.github.io/m1une_library/ds/wavelet_matrix/wavelet_matrix.hpp)
when you also need the k-th smallest **value** or a count across a value range.

## Methods

The constructor deduces `T` from `Sequence::value_type`. The input needs
`size()` and indexed access. Keys must be copyable and ordered by `<`.
Equivalent keys share one list. The index owns its data and uses $O(N)$
space. Input indices must fit in `int`. Returned spans borrow the storage of
the index and require it to stay alive and unchanged.

Let $D$ be the number of distinct keys and $F$ the frequency of the queried
key in the entire input.

| Signature | Result | Time |
| --- | --- | --- |
| `template <class Sequence> explicit OccurrenceIndex(const Sequence& values)` | Builds a new index. | $O(N\log N)$ |
| `int size() const` | Input length. | $O(1)$ |
| `std::span<const int> positions(const T& x) const` | All positions of `x`, empty if absent. | $O(\log(D+1))$ |
| `std::span<const int> positions(int l, int r, const T& x) const` | Matching positions in `[l,r)`. | $O(\log(D+1)+\log(F+1))$ |
| `int count(int l, int r, const T& x) const` | Number of matches in `[l,r)`. | $O(\log(D+1)+\log(F+1))$ |
| `int next(int l, const T& x) const` | First match at or after `l`, or `size()`. | $O(\log(D+1)+\log(F+1))$ |
| `int prev(int r, const T& x) const` | Last match strictly before `r`, or `-1`. | $O(\log(D+1)+\log(F+1))$ |

## Example

<!-- verify-run -->
```cpp
#include "algo/sequence/occurrence_index.hpp"
#include <cassert>
#include <string>

int main() {
    m1une::algo::OccurrenceIndex index(std::string("abacaba"));
    auto p = index.positions(1, 6, 'a');
    assert(p.size() == 2 && p[0] == 2 && p[1] == 4);
    assert(index.prev(4, 'a') == 2);
    assert(index.next(4, 'a') == 4);
    assert(index.count(1, 6, 'z') == 0);
}
```
