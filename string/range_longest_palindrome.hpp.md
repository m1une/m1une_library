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
  bundledCode: "#line 1 \"string/range_longest_palindrome.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <array>\n#include <bit>\n#include <cassert>\n#include <limits>\n#include\
    \ <utility>\n#include <vector>\n\n#line 1 \"ds/range_query/linear_rmq.hpp\"\n\n\
    \n\n#line 9 \"ds/range_query/linear_rmq.hpp\"\n\nnamespace m1une::ds {\n\ntemplate\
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
    \n\n#line 1 \"string/manacher.hpp\"\n\n\n\n#line 7 \"string/manacher.hpp\"\n\n\
    #line 1 \"string/detail/symbols.hpp\"\n\n\n\n#include <cstddef>\n#include <string>\n\
    #include <string_view>\n#include <type_traits>\n\nnamespace m1une::string::detail\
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
    }  // namespace m1une\n\n\n#line 14 \"string/range_longest_palindrome.hpp\"\n\n\
    namespace m1une::string {\n\nclass RangeLongestPalindrome {\n    // Palindromic\
    \ suffix lengths, grouped by equal differences. A group\n    // represents length,\
    \ length-step, ... down to base. At base we\n    // continue in the series at\
    \ next, possibly partway through it.\n    struct Series {\n        int length\
    \ = 0, step = 0, base = 0, next = 0, table = 0;\n    };\n\n    class Suffixes\
    \ {\n        // The step is the least period p. A border of length >= 2p\n   \
    \     // still has least period p, so changing step cuts the length\n        //\
    \ below 2/3 of the old one. Share a directory within a bucket.\n        static\
    \ constexpr int digits = (std::numeric_limits<int>::digits - 1) / 5;\n       \
    \ using Directory = std::array<int, digits>;\n        std::vector<Series> groups;\n\
    \        std::vector<Directory> jumps;\n\n        static int bucket(int length)\
    \ {\n            return length ? (int(std::bit_width(unsigned(length))) - 1) /\
    \ 5 : 0;\n        }\n\n        void set(int id, int length, int step, int base,\
    \ int next) {\n            int table = groups[next].table;\n            int high\
    \ = bucket(base), low = bucket(groups[next].base);\n            if (high > low)\
    \ {\n                Directory row = jumps[table];\n                // Slot j\
    \ skips all bases at or above 32^(j+1).\n                for (int j = low; j <\
    \ high; ++j) row[j] = next;\n                table = int(jumps.size());\n    \
    \            jumps.push_back(row);\n            }\n            groups[id] = {length,\
    \ step, base, next, table};\n        }\n\n        // Find the first base below\
    \ limit. Skip all higher buckets\n        // at once, leaving only a bounded number\
    \ of groups.\n        int locate(int id, int limit) const {\n            int b\
    \ = bucket(limit);\n            if (b < digits) {\n                int jump =\
    \ jumps[groups[id].table][b];\n                if (jump) id = jump;\n        \
    \    }\n            while (groups[id].base >= limit) id = groups[id].next;\n \
    \           return id;\n        }\n\n       public:\n        Suffixes(const std::vector<int>&\
    \ lengths, bool reverse)\n            : groups(lengths.size() / 2 + 1), jumps(1)\
    \ {\n            int n = int(lengths.size() / 2);\n            // Centers are\
    \ doubled. Once a center expires it can never\n            // end a palindrome\
    \ again, so both cursors only move right.\n            int first = 1, second =\
    \ 2;\n            for (int r = 1; r <= n; ++r) {\n                auto expired\
    \ = [&](int c) {\n                    return -lengths[reverse ? 2 * n - c : c]\
    \ < 2 * r - c;\n                };\n                while (expired(first)) ++first;\n\
    \                second = std::max(second, first + 1);\n                while\
    \ (second < 2 * r && expired(second)) ++second;\n                int length =\
    \ 2 * r - first, shorter = 2 * r - second;\n                int step = length\
    \ - shorter;\n                // The second suffix is also a prefix of the longest.\n\
    \                // Reuse its already indexed occurrence ending at r-step.\n \
    \               int id = shorter ? locate(r - step, shorter) : 0;\n          \
    \      const Series& s = groups[id];\n                if (step == s.step) {\n\
    \                    set(r, length, step, s.base, s.next);\n                }\
    \ else {\n                    set(r, length, step, shorter, id);\n           \
    \     }\n            }\n        }\n\n        int longest(int r, int limit) const\
    \ {\n            if (groups[r].length <= limit) return groups[r].length;\n   \
    \         const Series& s = groups[locate(r, limit)];\n            return s.base\
    \ + (limit - s.base) / s.step * s.step;\n        }\n    };\n\n    // At doubled\
    \ center c = left + right, store the negative maximum\n    // length. The leftmost\
    \ minimum gives the tie-breaking rule for free.\n    ds::LinearRMQ<int> centers;\n\
    \    Suffixes suffix, prefix;\n\n    static std::vector<int> lengths(ManacherResult\
    \ radii) {\n        int n = radii.size();\n        assert(n <= std::numeric_limits<int>::max()\
    \ / 2 && int(radii.even.size()) == n);\n        std::vector<int> result(2 * n);\n\
    \        for (int i = 0; i < n; ++i) {\n            result[2 * i] = -2 * radii.even[i];\n\
    \            result[2 * i + 1] = 1 - 2 * radii.odd[i];\n        }\n        return\
    \ result;\n    }\n\n   public:\n    template <class Sequence>\n    explicit RangeLongestPalindrome(const\
    \ Sequence& text)\n        : RangeLongestPalindrome(manacher(text)) {}\n\n   \
    \ explicit RangeLongestPalindrome(ManacherResult radii)\n        : centers(lengths(std::move(radii))),\n\
    \          suffix(centers.values(), false),\n          prefix(centers.values(),\
    \ true) {}\n\n    int size() const { return centers.size() / 2; }\n\n    bool\
    \ is_palindrome(int l, int r) const {\n        assert(0 <= l && l <= r && r <=\
    \ size());\n        return l == r || -centers.values()[l + r] >= r - l;\n    }\n\
    \n    std::pair<int, int> longest(int l, int r) const {\n        assert(0 <= l\
    \ && l <= r && r <= size());\n        if (is_palindrome(l, r)) return {l, r};\n\
    \        int a = prefix.longest(size() - l, r - l), b = suffix.longest(r, r -\
    \ l);\n        // Between these two centers every maximal palindrome fits.\n \
    \       // Extending past either boundary would give a longer prefix/suffix.\n\
    \        int left = 2 * l + a, right = 2 * r - b;\n        if (left + 1 < right)\
    \ {\n            int c = centers.argmin(left + 1, right);\n            int len\
    \ = -centers.values()[c];\n            if (len > a && len >= b) return {(c - len)\
    \ / 2, (c + len) / 2};\n        }\n        return a >= b ? std::pair(l, l + a)\
    \ : std::pair(r - b, r);\n    }\n};\n\n}  // namespace m1une::string\n\n\n"
  code: "#ifndef M1UNE_STRING_RANGE_LONGEST_PALINDROME_HPP\n#define M1UNE_STRING_RANGE_LONGEST_PALINDROME_HPP\
    \ 1\n\n#include <algorithm>\n#include <array>\n#include <bit>\n#include <cassert>\n\
    #include <limits>\n#include <utility>\n#include <vector>\n\n#include \"../ds/range_query/linear_rmq.hpp\"\
    \n#include \"manacher.hpp\"\n\nnamespace m1une::string {\n\nclass RangeLongestPalindrome\
    \ {\n    // Palindromic suffix lengths, grouped by equal differences. A group\n\
    \    // represents length, length-step, ... down to base. At base we\n    // continue\
    \ in the series at next, possibly partway through it.\n    struct Series {\n \
    \       int length = 0, step = 0, base = 0, next = 0, table = 0;\n    };\n\n \
    \   class Suffixes {\n        // The step is the least period p. A border of length\
    \ >= 2p\n        // still has least period p, so changing step cuts the length\n\
    \        // below 2/3 of the old one. Share a directory within a bucket.\n   \
    \     static constexpr int digits = (std::numeric_limits<int>::digits - 1) / 5;\n\
    \        using Directory = std::array<int, digits>;\n        std::vector<Series>\
    \ groups;\n        std::vector<Directory> jumps;\n\n        static int bucket(int\
    \ length) {\n            return length ? (int(std::bit_width(unsigned(length)))\
    \ - 1) / 5 : 0;\n        }\n\n        void set(int id, int length, int step, int\
    \ base, int next) {\n            int table = groups[next].table;\n           \
    \ int high = bucket(base), low = bucket(groups[next].base);\n            if (high\
    \ > low) {\n                Directory row = jumps[table];\n                //\
    \ Slot j skips all bases at or above 32^(j+1).\n                for (int j = low;\
    \ j < high; ++j) row[j] = next;\n                table = int(jumps.size());\n\
    \                jumps.push_back(row);\n            }\n            groups[id]\
    \ = {length, step, base, next, table};\n        }\n\n        // Find the first\
    \ base below limit. Skip all higher buckets\n        // at once, leaving only\
    \ a bounded number of groups.\n        int locate(int id, int limit) const {\n\
    \            int b = bucket(limit);\n            if (b < digits) {\n         \
    \       int jump = jumps[groups[id].table][b];\n                if (jump) id =\
    \ jump;\n            }\n            while (groups[id].base >= limit) id = groups[id].next;\n\
    \            return id;\n        }\n\n       public:\n        Suffixes(const std::vector<int>&\
    \ lengths, bool reverse)\n            : groups(lengths.size() / 2 + 1), jumps(1)\
    \ {\n            int n = int(lengths.size() / 2);\n            // Centers are\
    \ doubled. Once a center expires it can never\n            // end a palindrome\
    \ again, so both cursors only move right.\n            int first = 1, second =\
    \ 2;\n            for (int r = 1; r <= n; ++r) {\n                auto expired\
    \ = [&](int c) {\n                    return -lengths[reverse ? 2 * n - c : c]\
    \ < 2 * r - c;\n                };\n                while (expired(first)) ++first;\n\
    \                second = std::max(second, first + 1);\n                while\
    \ (second < 2 * r && expired(second)) ++second;\n                int length =\
    \ 2 * r - first, shorter = 2 * r - second;\n                int step = length\
    \ - shorter;\n                // The second suffix is also a prefix of the longest.\n\
    \                // Reuse its already indexed occurrence ending at r-step.\n \
    \               int id = shorter ? locate(r - step, shorter) : 0;\n          \
    \      const Series& s = groups[id];\n                if (step == s.step) {\n\
    \                    set(r, length, step, s.base, s.next);\n                }\
    \ else {\n                    set(r, length, step, shorter, id);\n           \
    \     }\n            }\n        }\n\n        int longest(int r, int limit) const\
    \ {\n            if (groups[r].length <= limit) return groups[r].length;\n   \
    \         const Series& s = groups[locate(r, limit)];\n            return s.base\
    \ + (limit - s.base) / s.step * s.step;\n        }\n    };\n\n    // At doubled\
    \ center c = left + right, store the negative maximum\n    // length. The leftmost\
    \ minimum gives the tie-breaking rule for free.\n    ds::LinearRMQ<int> centers;\n\
    \    Suffixes suffix, prefix;\n\n    static std::vector<int> lengths(ManacherResult\
    \ radii) {\n        int n = radii.size();\n        assert(n <= std::numeric_limits<int>::max()\
    \ / 2 && int(radii.even.size()) == n);\n        std::vector<int> result(2 * n);\n\
    \        for (int i = 0; i < n; ++i) {\n            result[2 * i] = -2 * radii.even[i];\n\
    \            result[2 * i + 1] = 1 - 2 * radii.odd[i];\n        }\n        return\
    \ result;\n    }\n\n   public:\n    template <class Sequence>\n    explicit RangeLongestPalindrome(const\
    \ Sequence& text)\n        : RangeLongestPalindrome(manacher(text)) {}\n\n   \
    \ explicit RangeLongestPalindrome(ManacherResult radii)\n        : centers(lengths(std::move(radii))),\n\
    \          suffix(centers.values(), false),\n          prefix(centers.values(),\
    \ true) {}\n\n    int size() const { return centers.size() / 2; }\n\n    bool\
    \ is_palindrome(int l, int r) const {\n        assert(0 <= l && l <= r && r <=\
    \ size());\n        return l == r || -centers.values()[l + r] >= r - l;\n    }\n\
    \n    std::pair<int, int> longest(int l, int r) const {\n        assert(0 <= l\
    \ && l <= r && r <= size());\n        if (is_palindrome(l, r)) return {l, r};\n\
    \        int a = prefix.longest(size() - l, r - l), b = suffix.longest(r, r -\
    \ l);\n        // Between these two centers every maximal palindrome fits.\n \
    \       // Extending past either boundary would give a longer prefix/suffix.\n\
    \        int left = 2 * l + a, right = 2 * r - b;\n        if (left + 1 < right)\
    \ {\n            int c = centers.argmin(left + 1, right);\n            int len\
    \ = -centers.values()[c];\n            if (len > a && len >= b) return {(c - len)\
    \ / 2, (c + len) / 2};\n        }\n        return a >= b ? std::pair(l, l + a)\
    \ : std::pair(r - b, r);\n    }\n};\n\n}  // namespace m1une::string\n\n#endif\
    \  // M1UNE_STRING_RANGE_LONGEST_PALINDROME_HPP\n"
  dependsOn:
  - ds/range_query/linear_rmq.hpp
  - string/manacher.hpp
  - string/detail/symbols.hpp
  isVerificationFile: false
  path: string/range_longest_palindrome.hpp
  requiredBy:
  - string/all.hpp
  timestamp: '2026-12-25 01:10:31+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/string/string_algorithms.test.cpp
  - verify/string/manacher.test.cpp
documentation_of: string/range_longest_palindrome.hpp
layout: document
title: Longest palindrome in a range
---

## Overview

Find the leftmost longest palindromic substring contained in any half-open interval. The index uses $O(N)$ space for prefix and suffix queries and range maxima on [Manacher radii](https://m1une.github.io/m1une_library/string/manacher.hpp). Symbols need equality only. For palindrome checks alone use `manacher` directly.

## Methods

| Signature | Behavior | Time |
| --- | --- | --- |
| `explicit RangeLongestPalindrome(const Sequence& text)` | Compute radii and build both indices. | $O(N)$ |
| `explicit RangeLongestPalindrome(ManacherResult radii)` | Use existing radii. Move them to avoid copying. | $O(N)$ |
| `int size() const` | Return the text length. | $O(1)$ |
| `bool is_palindrome(int l, int r) const` | Check all of `[l,r)`, including the empty range. | $O(1)$ |
| `std::pair<int, int> longest(int l, int r) const` | Return the leftmost optimal interval, or `[l,l)` if empty. | $O(1)$ |

## Query algorithm

The longest palindromic prefix and suffix bound the centers to consider.
A center strictly between them has its entire maximal palindrome inside
the query. Otherwise it would yield a longer prefix or suffix. The best
interior candidate comes from a single leftmost range maximum. Ties go
to the prefix first, then the interior, then the suffix.

For each endpoint, palindromic suffix lengths form descending arithmetic
progressions grouped by equal consecutive differences. A shorter border
of a palindrome also occurs at its beginning, so the groups reuse earlier
endpoints. A directory skips higher base-32 length buckets. A difference $p$ is the least period of the palindrome.
A border of length at least $2p$ has the same least period, so a change
of difference reduces the length to less than two thirds. This bounds
the number of groups per bucket. The index uses fixed-width `int` positions and
requires $2N$ to fit in `int`. The reverse index handles prefixes.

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
