---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/range_query/linear_rmq.hpp
    title: Linear RMQ
  - icon: ':heavy_check_mark:'
    path: string/detail/symbols.hpp
    title: string/detail/symbols.hpp
  - icon: ':heavy_check_mark:'
    path: string/suffix_array.hpp
    title: Suffix Array and LCP Array
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: string/all.hpp
    title: String Algorithms Bundle
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/string/distinct_substring_index.test.cpp
    title: verify/string/distinct_substring_index.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/string/string_algorithms.test.cpp
    title: verify/string/string_algorithms.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"string/distinct_substring_index.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <cassert>\n#include <utility>\n#include <vector>\n\n#line 1 \"ds/range_query/linear_rmq.hpp\"\
    \n\n\n\n#include <bit>\n#line 6 \"ds/range_query/linear_rmq.hpp\"\n#include <limits>\n\
    #line 9 \"ds/range_query/linear_rmq.hpp\"\n\nnamespace m1une::ds {\n\ntemplate\
    \ <class T>\nclass LinearRMQ {\n    std::vector<T> _values;\n    std::vector<unsigned>\
    \ _mask;\n    std::vector<std::vector<int>> _table;\n    int _width = 1;\n\n \
    \   // Candidates are passed in interval order. Keep the first on ties.\n    int\
    \ better(int a, int b) const {\n        return _values[b] < _values[a] ? b : a;\n\
    \    }\n\n    // The stack at r contains exactly the suffix minima of its block\
    \ up to r.\n    int within(int base, int l, int r) const {\n        return base\
    \ + std::countr_zero(_mask[r] & (~0u << (l - base)));\n    }\n\n   public:\n \
    \   LinearRMQ() = default;\n\n    explicit LinearRMQ(std::vector<T> values) :\
    \ _values(std::move(values)) {\n        assert(_values.size() <= std::numeric_limits<int>::max());\n\
    \        if (empty()) return;\n        const int n = size();\n        _width =\
    \ std::bit_width(unsigned(n));\n        _mask.resize(n);\n        const int blocks\
    \ = (n - 1) / _width + 1;\n        const int levels = std::bit_width(unsigned(blocks));\n\
    \        _table.reserve(levels);\n        auto& minima = _table.emplace_back();\n\
    \        minima.reserve(blocks);\n        for (int base = 0; base < n; ) {\n \
    \           unsigned stack = 0;\n            int i = base;\n            for (;\
    \ i < n && i - base < _width; ++i) {\n                while (stack) {\n      \
    \              const int top = int(std::bit_width(stack)) - 1;\n             \
    \       if (!(_values[i] < _values[base + top])) break;\n                    stack\
    \ ^= 1u << top;\n                }\n                stack |= 1u << (i - base);\n\
    \                _mask[i] = stack;\n            }\n            minima.push_back(base\
    \ + std::countr_zero(stack));\n            base = i;\n        }\n        // A\
    \ sparse table over O(n / log n) block minima takes O(n) words.\n        for (int\
    \ k = 1; k < levels; ++k) {\n            const int half = 1 << (k - 1);\n    \
    \        const int count = blocks - (1 << k) + 1;\n            const auto& prev\
    \ = _table[k - 1];\n            auto& row = _table.emplace_back();\n         \
    \   row.reserve(count);\n            for (int i = 0; i < count; ++i) {\n     \
    \           row.push_back(better(prev[i], prev[i + half]));\n            }\n \
    \       }\n    }\n\n    int size() const { return int(_values.size()); }\n   \
    \ bool empty() const { return _values.empty(); }\n\n    const std::vector<T>&\
    \ values() const { return _values; }\n\n    int argmin(int l, int r) const {\n\
    \        assert(0 <= l && l < r && r <= size());\n        const int a = l / _width,\
    \ b = (r - 1) / _width;\n        if (a == b) return within(a * _width, l, r -\
    \ 1);\n        int best = within(a * _width, l, (a + 1) * _width - 1);\n     \
    \   if (a + 1 < b) {\n            const int k = int(std::bit_width(unsigned(b\
    \ - a - 1))) - 1;\n            const auto& row = _table[k];\n            best\
    \ = better(best, better(row[a + 1], row[b - (1 << k)]));\n        }\n        return\
    \ better(best, within(b * _width, b * _width, r - 1));\n    }\n\n    T prod(int\
    \ l, int r) const { return _values[argmin(l, r)]; }\n};\n\n}  // namespace m1une::ds\n\
    \n\n#line 1 \"string/suffix_array.hpp\"\n\n\n\n#line 7 \"string/suffix_array.hpp\"\
    \n#include <numeric>\n#include <string>\n#include <string_view>\n#include <type_traits>\n\
    #line 13 \"string/suffix_array.hpp\"\n\n#line 1 \"string/detail/symbols.hpp\"\n\
    \n\n\n#include <cstddef>\n#line 8 \"string/detail/symbols.hpp\"\n\nnamespace m1une::string::detail\
    \ {\n\ntemplate <class Sequence>\nconstexpr const Sequence& symbols(const Sequence&\
    \ sequence) {\n    return sequence;\n}\n\n// A literal includes a trailing null\
    \ in its array extent. Keep embedded nulls\n// and all characters in non-terminated\
    \ buffers.\ntemplate <std::size_t N>\nconstexpr std::string_view symbols(const\
    \ char (&text)[N]) {\n    return {text, N - (text[N - 1] == '\\0')};\n}\n\ntemplate\
    \ <int FirstCharacter, class Symbol>\nconstexpr int symbol_code(const Symbol&\
    \ symbol) {\n    if constexpr (FirstCharacter >= 0 && std::is_same_v<Symbol, char>)\
    \ {\n        return static_cast<unsigned char>(symbol);\n    } else {\n      \
    \  return int(symbol);\n    }\n}\n\ntemplate <class Sequence>\ninline constexpr\
    \ bool is_byte_string = std::is_same_v<Sequence, std::string> ||\n           \
    \                            std::is_same_v<Sequence, std::string_view>;\n\n//\
    \ Match std::string and suffix_array for byte strings. Generic sequences\n// retain\
    \ their element ordering, including vectors of signed characters.\ntemplate <class\
    \ Sequence>\nconstexpr bool symbol_less(const Sequence& text, std::size_t i, std::size_t\
    \ j) {\n    if constexpr (is_byte_string<Sequence>) {\n        return static_cast<unsigned\
    \ char>(text[i]) < static_cast<unsigned char>(text[j]);\n    } else {\n      \
    \  return text[i] < text[j];\n    }\n}\n\n}  // namespace m1une::string::detail\n\
    \n\n#line 15 \"string/suffix_array.hpp\"\n\nnamespace m1une {\nnamespace string\
    \ {\nnamespace detail {\n\n// Input ends in a unique 0. All other symbols lie\
    \ in [1, alphabet).\ninline std::vector<int> induced_suffix_array(const std::vector<int>&\
    \ s, int alphabet) {\n    assert(s.size() <= std::numeric_limits<int>::max());\n\
    \    const int n = int(s.size());\n    std::vector<int> sa(n);\n    if (n <= 40)\
    \ {\n        std::iota(sa.begin(), sa.end(), 0);\n        if (n <= 10) {\n   \
    \         std::sort(sa.begin(), sa.end(), [&](int a, int b) {\n              \
    \  if (a == b) return false;\n                while (s[a] == s[b]) ++a, ++b;\n\
    \                return s[a] < s[b];\n            });\n            return sa;\n\
    \        }\n        std::vector<int> rank = s, next(n);\n        for (int width\
    \ = 1; width < n; width *= 2) {\n            auto key = [&](int i) {\n       \
    \         return std::pair(rank[i], i + width < n ? rank[i + width] : -1);\n \
    \           };\n            std::sort(sa.begin(), sa.end(), [&](int a, int b)\
    \ { return key(a) < key(b); });\n            next[sa[0]] = 0;\n            for\
    \ (int i = 1; i < n; ++i) {\n                next[sa[i]] = next[sa[i - 1]] + (key(sa[i])\
    \ != key(sa[i - 1]));\n            }\n            rank.swap(next);\n         \
    \   if (rank[sa.back()] == n - 1) break;\n        }\n        return sa;\n    }\n\
    \n    std::vector<unsigned char> small(n);\n    small.back() = 1;\n    for (int\
    \ i = n - 2; i >= 0; --i) {\n        small[i] = s[i] == s[i + 1] ? small[i + 1]\
    \ : s[i] < s[i + 1];\n    }\n    auto is_lms = [&](int i) { return i > 0 && small[i]\
    \ && !small[i - 1]; };\n    std::vector<int> lms;\n    lms.reserve(n / 2);\n \
    \   for (int i = 1; i < n; ++i) {\n        if (is_lms(i)) lms.push_back(i);\n\
    \    }\n    std::vector<int> end(alphabet), cursor(alphabet);\n    for (int c\
    \ : s) ++end[c];\n    std::partial_sum(end.begin(), end.end(), end.begin());\n\
    \    auto induce = [&](const std::vector<int>& seeds) {\n        std::fill(sa.begin(),\
    \ sa.end(), -1);\n        cursor = end;\n        for (auto it = seeds.rbegin();\
    \ it != seeds.rend(); ++it) {\n            sa[--cursor[s[*it]]] = *it;\n     \
    \   }\n        // Induce L predecessors at bucket heads and S predecessors at\
    \ tails.\n        cursor[0] = 0;\n        std::copy(end.begin(), end.end() - 1,\
    \ cursor.begin() + 1);\n        for (int i = 0; i < n; ++i) {\n            int\
    \ j = sa[i] - 1;\n            if (j >= 0 && !small[j]) sa[cursor[s[j]]++] = j;\n\
    \        }\n        cursor = end;\n        for (int i = n - 1; i >= 0; --i) {\n\
    \            int j = sa[i] - 1;\n            if (j >= 0 && small[j]) sa[--cursor[s[j]]]\
    \ = j;\n        }\n    };\n    induce(lms);\n\n    // Each LMS substring includes\
    \ the next LMS position. Adjacent comparisons\n    // scan each substring at most\
    \ twice. LMS positions are never adjacent.\n    const int m = int(lms.size());\n\
    \    std::vector<int> sorted;\n    sorted.reserve(m);\n    for (int i : sa) {\n\
    \        if (is_lms(i)) sorted.push_back(i);\n    }\n    auto equal = [&](int\
    \ a, int b) {\n        for (int k = 0; ; ++k) {\n            if (s[a + k] != s[b\
    \ + k] || small[a + k] != small[b + k]) return false;\n            if (k && (is_lms(a\
    \ + k) || is_lms(b + k))) return is_lms(a + k) && is_lms(b + k);\n        }\n\
    \    };\n    std::vector<int> name(n / 2);\n    int classes = 1;\n    for (int\
    \ i = 0; i < m; ++i) {\n        if (i && !equal(sorted[i - 1], sorted[i])) ++classes;\n\
    \        name[(sorted[i] - 1) / 2] = classes - 1;\n    }\n    if (classes < m)\
    \ {\n        std::vector<int> reduced(m);\n        for (int i = 0; i < m; ++i)\
    \ reduced[i] = name[(lms[i] - 1) / 2];\n        auto order = induced_suffix_array(reduced,\
    \ classes);\n        for (int i = 0; i < m; ++i) sorted[i] = lms[order[i]];\n\
    \    }\n    induce(sorted);\n    return sa;\n}\n\ninline std::vector<int> suffixes_without_sentinel(const\
    \ std::vector<int>& keys, int alphabet) {\n    auto sa = induced_suffix_array(keys,\
    \ alphabet);\n    sa.erase(sa.begin());\n    return sa;\n}\n\n}  // namespace\
    \ detail\n\n// Dense integer alphabet [0, upper], with no coordinate compression.\n\
    inline std::vector<int> suffix_array(const std::vector<int>& sequence, int upper)\
    \ {\n    assert(0 <= upper && upper <= std::numeric_limits<int>::max() - 2);\n\
    \    std::vector<int> keys(sequence.size() + 1);\n    for (std::size_t i = 0;\
    \ i < sequence.size(); ++i) {\n        assert(0 <= sequence[i] && sequence[i]\
    \ <= upper);\n        keys[i] = sequence[i] + 1;\n    }\n    return detail::suffixes_without_sentinel(keys,\
    \ upper + 2);\n}\n\ntemplate <class Sequence>\nstd::vector<int> suffix_array(const\
    \ Sequence& sequence) {\n    using Value = std::remove_cvref_t<decltype(sequence[0])>;\n\
    \    std::vector<Value> sorted(sequence.begin(), sequence.end());\n    std::sort(sorted.begin(),\
    \ sorted.end());\n    sorted.erase(std::unique(sorted.begin(), sorted.end()),\
    \ sorted.end());\n    std::vector<int> keys(sequence.size() + 1);\n    for (std::size_t\
    \ i = 0; i < sequence.size(); ++i) {\n        auto it = std::lower_bound(sorted.begin(),\
    \ sorted.end(), sequence[i]);\n        keys[i] = int(it - sorted.begin()) + 1;\n\
    \    }\n    return detail::suffixes_without_sentinel(keys, int(sorted.size())\
    \ + 1);\n}\n\ninline std::vector<int> suffix_array(std::string_view text) {\n\
    \    std::vector<int> keys(text.size() + 1);\n    for (std::size_t i = 0; i <\
    \ text.size(); ++i) keys[i] = static_cast<unsigned char>(text[i]) + 1;\n    return\
    \ detail::suffixes_without_sentinel(keys, 257);\n}\n\ninline std::vector<int>\
    \ suffix_array(const std::string& text) {\n    return suffix_array(std::string_view(text));\n\
    }\n\ntemplate <std::size_t N>\nstd::vector<int> suffix_array(const char (&text)[N])\
    \ {\n    return suffix_array(detail::symbols(text));\n}\n\ntemplate <class Sequence>\n\
    std::vector<int> lcp_array(const Sequence& sequence, const std::vector<int>& suffixes)\
    \ {\n    int n = int(detail::symbols(sequence).size());\n    assert(int(suffixes.size())\
    \ == n);\n    if (n == 0) return {};\n\n    std::vector<int> rank(n);\n    for\
    \ (int i = 0; i < n; i++) {\n        assert(0 <= suffixes[i] && suffixes[i] <\
    \ n);\n        rank[suffixes[i]] = i;\n    }\n\n    std::vector<int> lcp(n - 1);\n\
    \    int common = 0;\n    for (int i = 0; i < n; i++) {\n        int position\
    \ = rank[i];\n        if (position == n - 1) {\n            common = 0;\n    \
    \        continue;\n        }\n        int j = suffixes[position + 1];\n     \
    \   while (\n            i + common < n &&\n            j + common < n &&\n  \
    \          sequence[i + common] == sequence[j + common]\n        ) {\n       \
    \     common++;\n        }\n        lcp[position] = common;\n        if (common\
    \ > 0) common--;\n    }\n    return lcp;\n}\n\n}  // namespace string\n}  // namespace\
    \ m1une\n\n\n#line 11 \"string/distinct_substring_index.hpp\"\n\nnamespace m1une::string\
    \ {\n\nclass DistinctSubstringIndex {\n    std::vector<int> sa, pos;\n    ds::LinearRMQ<int>\
    \ lcp;\n    std::vector<long long> prefix;\n\n    int shared(int i) const { return\
    \ i == 0 ? 0 : lcp.values()[i - 1]; }\n\n    int first(int i, int len) const {\n\
    \        int l = 0, r = i;\n        while (l < r) {\n            int m = l + (r\
    \ - l) / 2;\n            if (lcp.prod(m, i) >= len) r = m;\n            else l\
    \ = m + 1;\n        }\n        return l;\n    }\n\npublic:\n    template <class\
    \ Sequence>\n    explicit DistinctSubstringIndex(const Sequence& text)\n     \
    \   : sa(suffix_array(text)), pos(sa.size()), lcp(lcp_array(text, sa)),\n    \
    \      prefix(sa.size() + 1) {\n        const int n = int(sa.size());\n      \
    \  for (int i = 0; i < n; ++i) {\n            pos[sa[i]] = i;\n            //\
    \ Shorter prefixes have already occurred on a previous suffix.\n            prefix[i\
    \ + 1] = prefix[i] + (n - sa[i] - shared(i));\n        }\n    }\n\n    long long\
    \ size() const { return prefix.back(); }\n\n    std::pair<int, int> kth(long long\
    \ k) const {\n        assert(0 <= k && k < size());\n        int i = int(std::upper_bound(prefix.begin(),\
    \ prefix.end(), k) - prefix.begin()) - 1;\n        return {sa[i], sa[i] + shared(i)\
    \ + int(k - prefix[i]) + 1};\n    }\n\n    long long rank(int l, int r) const\
    \ {\n        assert(0 <= l && l < r && r <= int(sa.size()));\n        int i =\
    \ first(pos[l], r - l);\n        return prefix[i] + (r - l - shared(i) - 1);\n\
    \    }\n\n    int count_occurrences(int l, int r) const {\n        assert(0 <=\
    \ l && l < r && r <= int(sa.size()));\n        int i = pos[l], lo = i, hi = int(sa.size());\n\
    \        while (hi - lo > 1) {\n            int m = lo + (hi - lo) / 2;\n    \
    \        if (lcp.prod(i, m) >= r - l) lo = m;\n            else hi = m;\n    \
    \    }\n        return hi - first(i, r - l);\n    }\n};\n\n}  // namespace m1une::string\n\
    \n\n"
  code: "#ifndef M1UNE_STRING_DISTINCT_SUBSTRING_INDEX_HPP\n#define M1UNE_STRING_DISTINCT_SUBSTRING_INDEX_HPP\
    \ 1\n\n#include <algorithm>\n#include <cassert>\n#include <utility>\n#include\
    \ <vector>\n\n#include \"../ds/range_query/linear_rmq.hpp\"\n#include \"suffix_array.hpp\"\
    \n\nnamespace m1une::string {\n\nclass DistinctSubstringIndex {\n    std::vector<int>\
    \ sa, pos;\n    ds::LinearRMQ<int> lcp;\n    std::vector<long long> prefix;\n\n\
    \    int shared(int i) const { return i == 0 ? 0 : lcp.values()[i - 1]; }\n\n\
    \    int first(int i, int len) const {\n        int l = 0, r = i;\n        while\
    \ (l < r) {\n            int m = l + (r - l) / 2;\n            if (lcp.prod(m,\
    \ i) >= len) r = m;\n            else l = m + 1;\n        }\n        return l;\n\
    \    }\n\npublic:\n    template <class Sequence>\n    explicit DistinctSubstringIndex(const\
    \ Sequence& text)\n        : sa(suffix_array(text)), pos(sa.size()), lcp(lcp_array(text,\
    \ sa)),\n          prefix(sa.size() + 1) {\n        const int n = int(sa.size());\n\
    \        for (int i = 0; i < n; ++i) {\n            pos[sa[i]] = i;\n        \
    \    // Shorter prefixes have already occurred on a previous suffix.\n       \
    \     prefix[i + 1] = prefix[i] + (n - sa[i] - shared(i));\n        }\n    }\n\
    \n    long long size() const { return prefix.back(); }\n\n    std::pair<int, int>\
    \ kth(long long k) const {\n        assert(0 <= k && k < size());\n        int\
    \ i = int(std::upper_bound(prefix.begin(), prefix.end(), k) - prefix.begin())\
    \ - 1;\n        return {sa[i], sa[i] + shared(i) + int(k - prefix[i]) + 1};\n\
    \    }\n\n    long long rank(int l, int r) const {\n        assert(0 <= l && l\
    \ < r && r <= int(sa.size()));\n        int i = first(pos[l], r - l);\n      \
    \  return prefix[i] + (r - l - shared(i) - 1);\n    }\n\n    int count_occurrences(int\
    \ l, int r) const {\n        assert(0 <= l && l < r && r <= int(sa.size()));\n\
    \        int i = pos[l], lo = i, hi = int(sa.size());\n        while (hi - lo\
    \ > 1) {\n            int m = lo + (hi - lo) / 2;\n            if (lcp.prod(i,\
    \ m) >= r - l) lo = m;\n            else hi = m;\n        }\n        return hi\
    \ - first(i, r - l);\n    }\n};\n\n}  // namespace m1une::string\n\n#endif  //\
    \ M1UNE_STRING_DISTINCT_SUBSTRING_INDEX_HPP\n"
  dependsOn:
  - ds/range_query/linear_rmq.hpp
  - string/suffix_array.hpp
  - string/detail/symbols.hpp
  isVerificationFile: false
  path: string/distinct_substring_index.hpp
  requiredBy:
  - string/all.hpp
  timestamp: '2026-12-24 15:15:53+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/string/distinct_substring_index.test.cpp
  - verify/string/string_algorithms.test.cpp
documentation_of: string/distinct_substring_index.hpp
layout: document
title: Distinct substring rank and selection
---

## Overview

Index the distinct nonempty contiguous substrings of one text in lexicographic order. Return half-open intervals without copying the text. Equal substrings at different positions have one rank. The index owns its arrays and retains no reference to the input.

Ordering follows [suffix_array](https://m1une.github.io/m1une_library/string/suffix_array.hpp). Byte strings use unsigned bytes, other sequences use the element order and require consistent equality. Construction uses $O(N)$ space.

## Methods

| Signature | Behavior | Time |
| --- | --- | --- |
| `explicit DistinctSubstringIndex(const Sequence& text)` | Index a byte string in linear time or a generic sequence using coordinate compression. | $O(N\text{ or }N\log(N+1))$ |
| `long long size() const` | Count distinct nonempty substrings. | $O(1)$ |
| `std::pair<int, int> kth(long long k) const` | Return a representative `[l,r)` of zero-based rank `k`, with `0 <= k < size()`. | $O(\log(N+1))$ |
| `long long rank(int l, int r) const` | Find the zero-based rank of `[l,r)`, requiring `l < r`. | $O(\log(N+1))$ |
| `int count_occurrences(int l, int r) const` | Count occurrences of nonempty `[l,r)` including overlaps. | $O(\log(N+1))$ |

## Example

<!-- verify-run -->
```cpp
#include "string/distinct_substring_index.hpp"
#include <cassert>
int main() {
    m1une::string::DistinctSubstringIndex index("ababa");
    assert(index.size() == 9);
    auto [l, r] = index.kth(2);  // "aba"
    assert(r - l == 3 && index.rank(l, r) == 2);
    assert(index.rank(0, 3) == index.rank(2, 5));
    assert(index.count_occurrences(l, r) == 2);
}
```
