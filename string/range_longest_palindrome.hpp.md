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
    path: string/manacher.hpp
    title: Manacher Algorithm
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: string/all.hpp
    title: String Algorithms Bundle
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/string/manacher.test.cpp
    title: verify/string/manacher.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/string/string_algorithms.test.cpp
    title: verify/string/string_algorithms.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"string/range_longest_palindrome.hpp\"\n\n\n\n#include <cassert>\n\
    #include <utility>\n#include <vector>\n\n#line 1 \"ds/range_query/linear_rmq.hpp\"\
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
    \n\n#line 1 \"string/manacher.hpp\"\n\n\n\n#include <algorithm>\n#line 7 \"string/manacher.hpp\"\
    \n\n#line 1 \"string/detail/symbols.hpp\"\n\n\n\n#include <cstddef>\n#include\
    \ <string>\n#include <string_view>\n#include <type_traits>\n\nnamespace m1une::string::detail\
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
    \n\n#line 9 \"string/manacher.hpp\"\n\nnamespace m1une {\nnamespace string {\n\
    \nstruct ManacherResult {\n    // odd[i] is the radius including center i.\n \
    \   // The palindrome is [i - odd[i] + 1, i + odd[i]).\n    std::vector<int> odd;\n\
    \n    // even[i] is the radius centered between i - 1 and i.\n    // The palindrome\
    \ is [i - even[i], i + even[i]).\n    std::vector<int> even;\n\n    int size()\
    \ const {\n        return int(odd.size());\n    }\n\n    bool empty() const {\n\
    \        return odd.empty();\n    }\n\n    bool is_palindrome(int left, int right)\
    \ const {\n        int n = size();\n        assert(0 <= left && left <= right\
    \ && right <= n);\n        int length = right - left;\n        if (length == 0)\
    \ return true;\n        if (length & 1) {\n            int center = (left + right)\
    \ / 2;\n            return length / 2 + 1 <= odd[center];\n        }\n       \
    \ int center = (left + right) / 2;\n        return length / 2 <= even[center];\n\
    \    }\n\n    int longest_length() const {\n        int result = 0;\n        for\
    \ (int radius : odd) result = std::max(result, 2 * radius - 1);\n        for (int\
    \ radius : even) result = std::max(result, 2 * radius);\n        return result;\n\
    \    }\n};\n\ntemplate <class Sequence>\nManacherResult manacher(const Sequence&\
    \ sequence) {\n    int n = int(detail::symbols(sequence).size());\n    ManacherResult\
    \ result;\n    result.odd.assign(n, 0);\n    result.even.assign(n, 0);\n\n   \
    \ int left = 0;\n    int right = -1;\n    for (int i = 0; i < n; i++) {\n    \
    \    int radius = i > right ? 1 : std::min(result.odd[left + right - i], right\
    \ - i + 1);\n        while (\n            0 <= i - radius &&\n            i +\
    \ radius < n &&\n            sequence[i - radius] == sequence[i + radius]\n  \
    \      ) {\n            radius++;\n        }\n        result.odd[i] = radius;\n\
    \        if (right < i + radius - 1) {\n            left = i - radius + 1;\n \
    \           right = i + radius - 1;\n        }\n    }\n\n    left = 0;\n    right\
    \ = -1;\n    for (int i = 0; i < n; i++) {\n        int radius = i > right ? 0\
    \ : std::min(result.even[left + right - i + 1], right - i + 1);\n        while\
    \ (\n            0 <= i - radius - 1 &&\n            i + radius < n &&\n     \
    \       sequence[i - radius - 1] == sequence[i + radius]\n        ) {\n      \
    \      radius++;\n        }\n        result.even[i] = radius;\n        if (right\
    \ < i + radius - 1) {\n            left = i - radius;\n            right = i +\
    \ radius - 1;\n        }\n    }\n    return result;\n}\n\n}  // namespace string\n\
    }  // namespace m1une\n\n\n#line 10 \"string/range_longest_palindrome.hpp\"\n\n\
    namespace m1une::string {\n\nclass RangeLongestPalindrome {\n    ds::LinearRMQ<int>\
    \ odd, even;\n\n    static std::vector<int> negate(std::vector<int> v) {\n   \
    \     for (int& x : v) x = -x;\n        return v;\n    }\n\n    static int radius(const\
    \ ds::LinearRMQ<int>& rmq, int l, int r, int parity) {\n        int lo = 0, hi\
    \ = (r - l + parity) / 2 + 1;\n        while (hi - lo > 1) {\n            int\
    \ k = (lo + hi) / 2;\n            // A radius k fits precisely at centers in this\
    \ half-open interval.\n            if (-rmq.prod(l + k - parity, r - k + 1) >=\
    \ k) lo = k;\n            else hi = k;\n        }\n        return lo;\n    }\n\
    \npublic:\n    template <class Sequence>\n    explicit RangeLongestPalindrome(const\
    \ Sequence& text)\n        : RangeLongestPalindrome(manacher(text)) {}\n\n   \
    \ explicit RangeLongestPalindrome(ManacherResult radii)\n        : odd(negate(std::move(radii.odd))),\
    \ even(negate(std::move(radii.even))) {}\n\n    int size() const { return odd.size();\
    \ }\n\n    bool is_palindrome(int l, int r) const {\n        assert(0 <= l &&\
    \ l <= r && r <= size());\n        if (l == r) return true;\n        int d = r\
    \ - l;\n        return -(d & 1 ? odd : even).values()[l + d / 2] >= (d + 1) /\
    \ 2;\n    }\n\n    std::pair<int, int> longest(int l, int r) const {\n       \
    \ assert(0 <= l && l <= r && r <= size());\n        if (l == r) return {l, l};\n\
    \        int a = radius(odd, l, r, 1), b = radius(even, l, r, 0);\n        int\
    \ parity = a > b, k = parity ? a : b;\n        const auto& rmq = parity ? odd\
    \ : even;\n        // The maximum radius can lie to the right of the first feasible\
    \ center.\n        int start = l + k - parity, lo = start, hi = r - k;\n     \
    \   while (lo < hi) {\n            int m = lo + (hi - lo) / 2;\n            if\
    \ (-rmq.prod(start, m + 1) >= k) hi = m;\n            else lo = m + 1;\n     \
    \   }\n        return {lo - k + parity, lo + k};\n    }\n};\n\n}  // namespace\
    \ m1une::string\n\n\n"
  code: "#ifndef M1UNE_STRING_RANGE_LONGEST_PALINDROME_HPP\n#define M1UNE_STRING_RANGE_LONGEST_PALINDROME_HPP\
    \ 1\n\n#include <cassert>\n#include <utility>\n#include <vector>\n\n#include \"\
    ../ds/range_query/linear_rmq.hpp\"\n#include \"manacher.hpp\"\n\nnamespace m1une::string\
    \ {\n\nclass RangeLongestPalindrome {\n    ds::LinearRMQ<int> odd, even;\n\n \
    \   static std::vector<int> negate(std::vector<int> v) {\n        for (int& x\
    \ : v) x = -x;\n        return v;\n    }\n\n    static int radius(const ds::LinearRMQ<int>&\
    \ rmq, int l, int r, int parity) {\n        int lo = 0, hi = (r - l + parity)\
    \ / 2 + 1;\n        while (hi - lo > 1) {\n            int k = (lo + hi) / 2;\n\
    \            // A radius k fits precisely at centers in this half-open interval.\n\
    \            if (-rmq.prod(l + k - parity, r - k + 1) >= k) lo = k;\n        \
    \    else hi = k;\n        }\n        return lo;\n    }\n\npublic:\n    template\
    \ <class Sequence>\n    explicit RangeLongestPalindrome(const Sequence& text)\n\
    \        : RangeLongestPalindrome(manacher(text)) {}\n\n    explicit RangeLongestPalindrome(ManacherResult\
    \ radii)\n        : odd(negate(std::move(radii.odd))), even(negate(std::move(radii.even)))\
    \ {}\n\n    int size() const { return odd.size(); }\n\n    bool is_palindrome(int\
    \ l, int r) const {\n        assert(0 <= l && l <= r && r <= size());\n      \
    \  if (l == r) return true;\n        int d = r - l;\n        return -(d & 1 ?\
    \ odd : even).values()[l + d / 2] >= (d + 1) / 2;\n    }\n\n    std::pair<int,\
    \ int> longest(int l, int r) const {\n        assert(0 <= l && l <= r && r <=\
    \ size());\n        if (l == r) return {l, l};\n        int a = radius(odd, l,\
    \ r, 1), b = radius(even, l, r, 0);\n        int parity = a > b, k = parity ?\
    \ a : b;\n        const auto& rmq = parity ? odd : even;\n        // The maximum\
    \ radius can lie to the right of the first feasible center.\n        int start\
    \ = l + k - parity, lo = start, hi = r - k;\n        while (lo < hi) {\n     \
    \       int m = lo + (hi - lo) / 2;\n            if (-rmq.prod(start, m + 1) >=\
    \ k) hi = m;\n            else lo = m + 1;\n        }\n        return {lo - k\
    \ + parity, lo + k};\n    }\n};\n\n}  // namespace m1une::string\n\n#endif  //\
    \ M1UNE_STRING_RANGE_LONGEST_PALINDROME_HPP\n"
  dependsOn:
  - ds/range_query/linear_rmq.hpp
  - string/manacher.hpp
  - string/detail/symbols.hpp
  isVerificationFile: false
  path: string/range_longest_palindrome.hpp
  requiredBy:
  - string/all.hpp
  timestamp: '2026-12-24 15:15:53+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/string/manacher.test.cpp
  - verify/string/string_algorithms.test.cpp
documentation_of: string/range_longest_palindrome.hpp
layout: document
title: Longest palindrome in a range
---

## Overview

Find the leftmost longest palindromic substring contained in any half-open interval. The index uses $O(N)$ space for range maxima on [Manacher radii](https://m1une.github.io/m1une_library/string/manacher.hpp). Symbols need equality only. For palindrome checks alone use `manacher` directly.

## Methods

| Signature | Behavior | Time |
| --- | --- | --- |
| `explicit RangeLongestPalindrome(const Sequence& text)` | Compute radii and build both indices. | $O(N)$ |
| `explicit RangeLongestPalindrome(ManacherResult radii)` | Use existing radii. Move them to avoid copying. | $O(N)$ |
| `int size() const` | Return the text length. | $O(1)$ |
| `bool is_palindrome(int l, int r) const` | Check all of `[l,r)`, including the empty range. | $O(1)$ |
| `std::pair<int, int> longest(int l, int r) const` | Return the leftmost optimal interval, or `[l,l)` if empty. | $O(1+\log(r-l+1))$ |

## Example

<!-- verify-run -->
```cpp
#include "string/range_longest_palindrome.hpp"
#include <cassert>
int main() {
    m1une::string::RangeLongestPalindrome index("abbaxcdc");
    assert(index.longest(0, 8) == std::pair(0, 4));
    assert(index.longest(4, 8) == std::pair(5, 8));
    assert(index.is_palindrome(1, 3));
}
```
