---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: string/detail/symbols.hpp
    title: string/detail/symbols.hpp
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: string/all.hpp
    title: String Algorithms Bundle
  _extendedVerifiedWith:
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
  bundledCode: "#line 1 \"string/longest_common_subsequence.hpp\"\n\n\n\n#include\
    \ <algorithm>\n#include <array>\n#include <bit>\n#include <cassert>\n#include\
    \ <cstdint>\n#include <string_view>\n#include <type_traits>\n#include <utility>\n\
    #include <vector>\n\n#line 1 \"string/detail/symbols.hpp\"\n\n\n\n#include <cstddef>\n\
    #include <string>\n#line 8 \"string/detail/symbols.hpp\"\n\nnamespace m1une::string::detail\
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
    \n\n#line 15 \"string/longest_common_subsequence.hpp\"\n\nnamespace m1une {\n\
    namespace string {\n\nstruct LongestCommonSubsequence {\n    std::vector<std::pair<int,\
    \ int>> matches;\n\n    int length() const {\n        return int(matches.size());\n\
    \    }\n\n    bool empty() const {\n        return matches.empty();\n    }\n\n\
    \    std::vector<int> first_indices() const {\n        std::vector<int> result;\n\
    \        result.reserve(matches.size());\n        for (auto [i, j] : matches)\
    \ {\n            (void)j;\n            result.push_back(i);\n        }\n     \
    \   return result;\n    }\n\n    std::vector<int> second_indices() const {\n \
    \       std::vector<int> result;\n        result.reserve(matches.size());\n  \
    \      for (auto [i, j] : matches) {\n            (void)i;\n            result.push_back(j);\n\
    \        }\n        return result;\n    }\n\n    template <class Sequence>\n \
    \   std::vector<std::remove_cv_t<std::remove_reference_t<decltype(std::declval<const\
    \ Sequence&>()[0])>>>\n    values_from_first(const Sequence& first) const {\n\
    \        using Value = std::remove_cv_t<std::remove_reference_t<decltype(std::declval<const\
    \ Sequence&>()[0])>>;\n        std::vector<Value> result;\n        result.reserve(matches.size());\n\
    \        for (auto [i, j] : matches) {\n            (void)j;\n            result.push_back(first[i]);\n\
    \        }\n        return result;\n    }\n\n    template <class Sequence>\n \
    \   std::vector<std::remove_cv_t<std::remove_reference_t<decltype(std::declval<const\
    \ Sequence&>()[0])>>>\n    values_from_second(const Sequence& second) const {\n\
    \        using Value = std::remove_cv_t<std::remove_reference_t<decltype(std::declval<const\
    \ Sequence&>()[0])>>;\n        std::vector<Value> result;\n        result.reserve(matches.size());\n\
    \        for (auto [i, j] : matches) {\n            (void)i;\n            result.push_back(second[j]);\n\
    \        }\n        return result;\n    }\n};\n\nnamespace detail {\n\n// Bit\
    \ i records whether extending the prefix to i + 1 raises the DP value.\ninline\
    \ int byte_lcs_length(std::string_view a, std::string_view b) {\n    if (a.size()\
    \ > b.size()) std::swap(a, b);\n    using Word = std::uint64_t;\n    const std::size_t\
    \ words = (a.size() + 63) / 64;\n    std::array<int, 256> row;\n    row.fill(-1);\n\
    \    int alphabet = 0;\n    for (unsigned char c : a) {\n        if (row[c] ==\
    \ -1) row[c] = alphabet++;\n    }\n    std::vector<Word> matches(alphabet * words),\
    \ dp(words);\n    for (std::size_t i = 0; i < a.size(); i++) {\n        int r\
    \ = row[static_cast<unsigned char>(a[i])];\n        matches[r * words + i / 64]\
    \ |= Word(1) << (i % 64);\n    }\n    for (unsigned char c : b) {\n        if\
    \ (row[c] == -1) continue;\n        const Word* mask = matches.data() + row[c]\
    \ * words;\n        // x & ~(x - ((dp << 1) | 1)), with carry and borrow across\
    \ words.\n        Word carry = 1, borrow = 0;\n        for (std::size_t i = 0;\
    \ i < words; i++) {\n            const Word x = dp[i] | mask[i];\n           \
    \ const Word y = (dp[i] << 1) | carry;\n            carry = dp[i] >> 63;\n   \
    \         const Word diff = x - y - borrow;\n            borrow = x < y || (x\
    \ == y && borrow);\n            dp[i] = x & ~diff;\n        }\n    }\n    int\
    \ length = 0;\n    for (Word word : dp) length += std::popcount(word);\n    return\
    \ length;\n}\n\n}  // namespace detail\n\ntemplate <class FirstSequence, class\
    \ SecondSequence>\nint longest_common_subsequence_length(const FirstSequence&\
    \ first, const SecondSequence& second) {\n    const auto& a = detail::symbols(first);\n\
    \    const auto& b = detail::symbols(second);\n    const int n = int(a.size());\n\
    \    const int m = int(b.size());\n    if (n == 0 || m == 0) return 0;\n    if\
    \ constexpr (detail::is_byte_string<std::remove_cvref_t<decltype(a)>> &&\n   \
    \               detail::is_byte_string<std::remove_cvref_t<decltype(b)>>) {\n\
    \        if (std::min(n, m) >= 64) {\n            return detail::byte_lcs_length(a,\
    \ b);\n        }\n    }\n    if (m <= n) {\n        std::vector<int> dp(m + 1,\
    \ 0);\n        for (int i = 0; i < n; i++) {\n            int diagonal = 0;\n\
    \            for (int j = 0; j < m; j++) {\n                int up = dp[j + 1];\n\
    \                if (first[i] == second[j]) {\n                    dp[j + 1] =\
    \ diagonal + 1;\n                } else {\n                    dp[j + 1] = std::max(dp[j\
    \ + 1], dp[j]);\n                }\n                diagonal = up;\n         \
    \   }\n        }\n        return dp[m];\n    } else {\n        std::vector<int>\
    \ dp(n + 1, 0);\n        for (int j = 0; j < m; j++) {\n            int diagonal\
    \ = 0;\n            for (int i = 0; i < n; i++) {\n                int up = dp[i\
    \ + 1];\n                if (first[i] == second[j]) {\n                    dp[i\
    \ + 1] = diagonal + 1;\n                } else {\n                    dp[i + 1]\
    \ = std::max(dp[i + 1], dp[i]);\n                }\n                diagonal =\
    \ up;\n            }\n        }\n        return dp[n];\n    }\n}\n\n// dp[i][j]\
    \ is the LCS length of first[0, i) and second[0, j).\ntemplate <class FirstSequence,\
    \ class SecondSequence>\nstd::vector<std::vector<int>> longest_common_subsequence_dp(\n\
    \    const FirstSequence& first,\n    const SecondSequence& second\n) {\n    int\
    \ n = int(detail::symbols(first).size());\n    int m = int(detail::symbols(second).size());\n\
    \    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(m + 1, 0));\n  \
    \  for (int i = 0; i < n; i++) {\n        for (int j = 0; j < m; j++) {\n    \
    \        if (first[i] == second[j]) {\n                dp[i + 1][j + 1] = dp[i][j]\
    \ + 1;\n            } else {\n                dp[i + 1][j + 1] = std::max(dp[i][j\
    \ + 1], dp[i + 1][j]);\n            }\n        }\n    }\n    return dp;\n}\n\n\
    template <class FirstSequence, class SecondSequence>\nLongestCommonSubsequence\
    \ longest_common_subsequence(\n    const FirstSequence& first,\n    const SecondSequence&\
    \ second\n) {\n    const auto dp = longest_common_subsequence_dp(first, second);\n\
    \    int i = int(dp.size()) - 1;\n    int j = int(dp.front().size()) - 1;\n  \
    \  LongestCommonSubsequence result;\n    result.matches.reserve(dp[i][j]);\n \
    \   while (i > 0 && j > 0) {\n        if (first[i - 1] == second[j - 1]) {\n \
    \           result.matches.emplace_back(i - 1, j - 1);\n            i--;\n   \
    \         j--;\n        } else if (dp[i - 1][j] >= dp[i][j - 1]) {\n         \
    \   i--;\n        } else {\n            j--;\n        }\n    }\n    std::reverse(result.matches.begin(),\
    \ result.matches.end());\n    return result;\n}\n\n}  // namespace string\n} \
    \ // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_STRING_LONGEST_COMMON_SUBSEQUENCE_HPP\n#define M1UNE_STRING_LONGEST_COMMON_SUBSEQUENCE_HPP\
    \ 1\n\n#include <algorithm>\n#include <array>\n#include <bit>\n#include <cassert>\n\
    #include <cstdint>\n#include <string_view>\n#include <type_traits>\n#include <utility>\n\
    #include <vector>\n\n#include \"detail/symbols.hpp\"\n\nnamespace m1une {\nnamespace\
    \ string {\n\nstruct LongestCommonSubsequence {\n    std::vector<std::pair<int,\
    \ int>> matches;\n\n    int length() const {\n        return int(matches.size());\n\
    \    }\n\n    bool empty() const {\n        return matches.empty();\n    }\n\n\
    \    std::vector<int> first_indices() const {\n        std::vector<int> result;\n\
    \        result.reserve(matches.size());\n        for (auto [i, j] : matches)\
    \ {\n            (void)j;\n            result.push_back(i);\n        }\n     \
    \   return result;\n    }\n\n    std::vector<int> second_indices() const {\n \
    \       std::vector<int> result;\n        result.reserve(matches.size());\n  \
    \      for (auto [i, j] : matches) {\n            (void)i;\n            result.push_back(j);\n\
    \        }\n        return result;\n    }\n\n    template <class Sequence>\n \
    \   std::vector<std::remove_cv_t<std::remove_reference_t<decltype(std::declval<const\
    \ Sequence&>()[0])>>>\n    values_from_first(const Sequence& first) const {\n\
    \        using Value = std::remove_cv_t<std::remove_reference_t<decltype(std::declval<const\
    \ Sequence&>()[0])>>;\n        std::vector<Value> result;\n        result.reserve(matches.size());\n\
    \        for (auto [i, j] : matches) {\n            (void)j;\n            result.push_back(first[i]);\n\
    \        }\n        return result;\n    }\n\n    template <class Sequence>\n \
    \   std::vector<std::remove_cv_t<std::remove_reference_t<decltype(std::declval<const\
    \ Sequence&>()[0])>>>\n    values_from_second(const Sequence& second) const {\n\
    \        using Value = std::remove_cv_t<std::remove_reference_t<decltype(std::declval<const\
    \ Sequence&>()[0])>>;\n        std::vector<Value> result;\n        result.reserve(matches.size());\n\
    \        for (auto [i, j] : matches) {\n            (void)i;\n            result.push_back(second[j]);\n\
    \        }\n        return result;\n    }\n};\n\nnamespace detail {\n\n// Bit\
    \ i records whether extending the prefix to i + 1 raises the DP value.\ninline\
    \ int byte_lcs_length(std::string_view a, std::string_view b) {\n    if (a.size()\
    \ > b.size()) std::swap(a, b);\n    using Word = std::uint64_t;\n    const std::size_t\
    \ words = (a.size() + 63) / 64;\n    std::array<int, 256> row;\n    row.fill(-1);\n\
    \    int alphabet = 0;\n    for (unsigned char c : a) {\n        if (row[c] ==\
    \ -1) row[c] = alphabet++;\n    }\n    std::vector<Word> matches(alphabet * words),\
    \ dp(words);\n    for (std::size_t i = 0; i < a.size(); i++) {\n        int r\
    \ = row[static_cast<unsigned char>(a[i])];\n        matches[r * words + i / 64]\
    \ |= Word(1) << (i % 64);\n    }\n    for (unsigned char c : b) {\n        if\
    \ (row[c] == -1) continue;\n        const Word* mask = matches.data() + row[c]\
    \ * words;\n        // x & ~(x - ((dp << 1) | 1)), with carry and borrow across\
    \ words.\n        Word carry = 1, borrow = 0;\n        for (std::size_t i = 0;\
    \ i < words; i++) {\n            const Word x = dp[i] | mask[i];\n           \
    \ const Word y = (dp[i] << 1) | carry;\n            carry = dp[i] >> 63;\n   \
    \         const Word diff = x - y - borrow;\n            borrow = x < y || (x\
    \ == y && borrow);\n            dp[i] = x & ~diff;\n        }\n    }\n    int\
    \ length = 0;\n    for (Word word : dp) length += std::popcount(word);\n    return\
    \ length;\n}\n\n}  // namespace detail\n\ntemplate <class FirstSequence, class\
    \ SecondSequence>\nint longest_common_subsequence_length(const FirstSequence&\
    \ first, const SecondSequence& second) {\n    const auto& a = detail::symbols(first);\n\
    \    const auto& b = detail::symbols(second);\n    const int n = int(a.size());\n\
    \    const int m = int(b.size());\n    if (n == 0 || m == 0) return 0;\n    if\
    \ constexpr (detail::is_byte_string<std::remove_cvref_t<decltype(a)>> &&\n   \
    \               detail::is_byte_string<std::remove_cvref_t<decltype(b)>>) {\n\
    \        if (std::min(n, m) >= 64) {\n            return detail::byte_lcs_length(a,\
    \ b);\n        }\n    }\n    if (m <= n) {\n        std::vector<int> dp(m + 1,\
    \ 0);\n        for (int i = 0; i < n; i++) {\n            int diagonal = 0;\n\
    \            for (int j = 0; j < m; j++) {\n                int up = dp[j + 1];\n\
    \                if (first[i] == second[j]) {\n                    dp[j + 1] =\
    \ diagonal + 1;\n                } else {\n                    dp[j + 1] = std::max(dp[j\
    \ + 1], dp[j]);\n                }\n                diagonal = up;\n         \
    \   }\n        }\n        return dp[m];\n    } else {\n        std::vector<int>\
    \ dp(n + 1, 0);\n        for (int j = 0; j < m; j++) {\n            int diagonal\
    \ = 0;\n            for (int i = 0; i < n; i++) {\n                int up = dp[i\
    \ + 1];\n                if (first[i] == second[j]) {\n                    dp[i\
    \ + 1] = diagonal + 1;\n                } else {\n                    dp[i + 1]\
    \ = std::max(dp[i + 1], dp[i]);\n                }\n                diagonal =\
    \ up;\n            }\n        }\n        return dp[n];\n    }\n}\n\n// dp[i][j]\
    \ is the LCS length of first[0, i) and second[0, j).\ntemplate <class FirstSequence,\
    \ class SecondSequence>\nstd::vector<std::vector<int>> longest_common_subsequence_dp(\n\
    \    const FirstSequence& first,\n    const SecondSequence& second\n) {\n    int\
    \ n = int(detail::symbols(first).size());\n    int m = int(detail::symbols(second).size());\n\
    \    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(m + 1, 0));\n  \
    \  for (int i = 0; i < n; i++) {\n        for (int j = 0; j < m; j++) {\n    \
    \        if (first[i] == second[j]) {\n                dp[i + 1][j + 1] = dp[i][j]\
    \ + 1;\n            } else {\n                dp[i + 1][j + 1] = std::max(dp[i][j\
    \ + 1], dp[i + 1][j]);\n            }\n        }\n    }\n    return dp;\n}\n\n\
    template <class FirstSequence, class SecondSequence>\nLongestCommonSubsequence\
    \ longest_common_subsequence(\n    const FirstSequence& first,\n    const SecondSequence&\
    \ second\n) {\n    const auto dp = longest_common_subsequence_dp(first, second);\n\
    \    int i = int(dp.size()) - 1;\n    int j = int(dp.front().size()) - 1;\n  \
    \  LongestCommonSubsequence result;\n    result.matches.reserve(dp[i][j]);\n \
    \   while (i > 0 && j > 0) {\n        if (first[i - 1] == second[j - 1]) {\n \
    \           result.matches.emplace_back(i - 1, j - 1);\n            i--;\n   \
    \         j--;\n        } else if (dp[i - 1][j] >= dp[i][j - 1]) {\n         \
    \   i--;\n        } else {\n            j--;\n        }\n    }\n    std::reverse(result.matches.begin(),\
    \ result.matches.end());\n    return result;\n}\n\n}  // namespace string\n} \
    \ // namespace m1une\n\n#endif  // M1UNE_STRING_LONGEST_COMMON_SUBSEQUENCE_HPP\n"
  dependsOn:
  - string/detail/symbols.hpp
  isVerificationFile: false
  path: string/longest_common_subsequence.hpp
  requiredBy:
  - string/all.hpp
  timestamp: '2026-12-23 13:57:33+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/string/string_algorithms.test.cpp
  - verify/string/longest_common_subsequence.test.cpp
  - verify/string/prefix_substring_lcs.test.cpp
documentation_of: string/longest_common_subsequence.hpp
layout: document
title: Longest Common Subsequence
---

## Overview

`longest_common_subsequence(first, second)` finds one longest sequence that is
a subsequence of both inputs. The returned object stores matched index pairs,
so the values can be recovered from either input.

Use `longest_common_subsequence_length(first, second)` when only the length is
needed. It avoids storing the full DP table.

`FirstSequence` and `SecondSequence` must provide `size()` and `operator[]`.
The expression `first[i] == second[j]` must be valid. For example, two
`std::vector<long long>` inputs work directly. Character arrays ignore one
trailing null terminator and preserve embedded nulls.

## Result

| Field or Method | Description | Complexity |
| --- | --- | --- |
| `std::vector<std::pair<int, int>> matches` | Matched index pairs in increasing order. | $O(1)$ |
| `int length() const` | Returns the LCS length. | $O(1)$ |
| `bool empty() const` | Returns whether the length is zero. | $O(1)$ |
| `std::vector<int> first_indices() const` | Returns matched indices in the first sequence. | $O(L)$ |
| `std::vector<int> second_indices() const` | Returns matched indices in the second sequence. | $O(L)$ |
| `std::vector<T> values_from_first(first) const` | Returns the matched values from the first sequence. | $O(L)$ |
| `std::vector<T> values_from_second(second) const` | Returns the matched values from the second sequence. | $O(L)$ |

Here $L$ is the LCS length. If several longest subsequences exist, any one of
them may be returned.

## Functions

Let $N$ = `first.size()` and $M$ = `second.size()`.

| Function | Description | Complexity |
| --- | --- | --- |
| `int longest_common_subsequence_length(const FirstSequence& first, const SecondSequence& second)` | Returns the LCS length. | $O(NM)$ time, $O(\min(N, M))$ memory |
| `std::vector<std::vector<int>> longest_common_subsequence_dp(const FirstSequence& first, const SecondSequence& second)` | Returns all prefix lengths. Entry `dp[i][j]` is the LCS length of `first[0,i)` and `second[0,j)`. | $O((N+1)(M+1))$ time and memory |
| `LongestCommonSubsequence longest_common_subsequence(const FirstSequence& first, const SecondSequence& second)` | Returns one LCS as matched index pairs. | $O(NM)$ time and memory |

The length-only function uses one DP row for general sequences. If both
inputs are byte strings (`std::string`, `std::string_view` or character
arrays) of at least 64 bytes each, it uses bit-parallel DP. Write
$S=\min(N,M)$, $T=\max(N,M)$, $W=\lceil S/64\rceil$ and let $D$ be the
number of distinct bytes in the shorter string. This takes
$O(S+(T+D)W+256)$ time and $O((D+1)W+256)$ auxiliary words.

## Prefix queries

The table has `N + 1` rows and `M + 1` columns. Row zero and column zero
represent empty prefixes. Each lookup takes $O(1)$. For offline queries
where the second range may start later, see
[Prefix-Substring LCS](https://m1une.github.io/m1une_library/string/prefix_substring_lcs.hpp).

<!-- verify-run -->
```cpp
#include "string/longest_common_subsequence.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{1, 3, 2, 4}, b{3, 1, 2};
    const auto dp = m1une::string::longest_common_subsequence_dp(a, b);
    assert(dp[0][3] == 0);
    assert(dp[2][2] == 1);
    assert(dp[3][3] == 2);
    assert(dp.back().back() == m1une::string::longest_common_subsequence_length(a, b));
}
```

## Example

```cpp
#include "string/longest_common_subsequence.hpp"

#include <iostream>
#include <string>

int main() {
    std::string first = "abcbdab";
    std::string second = "bdcaba";
    auto result = m1une::string::longest_common_subsequence(first, second);

    std::cout << result.length() << "\n"; // 4
    for (char value : result.values_from_first(first)) {
        std::cout << value;
    }
    std::cout << "\n";
}
```
