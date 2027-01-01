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
    path: verify/string/kmp.test.cpp
    title: verify/string/kmp.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/string/string_algorithms.test.cpp
    title: verify/string/string_algorithms.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"string/kmp.hpp\"\n\n\n\n#include <vector>\n\n#line 1 \"\
    string/detail/symbols.hpp\"\n\n\n\n#include <cstddef>\n#include <string>\n#include\
    \ <string_view>\n#include <type_traits>\n\nnamespace m1une::string::detail {\n\
    \ntemplate <class Sequence>\nconstexpr const Sequence& symbols(const Sequence&\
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
    \n\n#line 7 \"string/kmp.hpp\"\n\nnamespace m1une {\nnamespace string {\n\n//\
    \ Returns the KMP prefix function.\ntemplate <class Sequence>\nstd::vector<int>\
    \ prefix_function(const Sequence& sequence) {\n    int n = int(detail::symbols(sequence).size());\n\
    \    std::vector<int> prefix(n);\n    for (int i = 1; i < n; i++) {\n        int\
    \ j = prefix[i - 1];\n        while (j > 0 && sequence[i] != sequence[j]) {\n\
    \            j = prefix[j - 1];\n        }\n        if (sequence[i] == sequence[j])\
    \ j++;\n        prefix[i] = j;\n    }\n    return prefix;\n}\n\n// Returns every\
    \ starting position where pattern occurs in text.\n// An empty pattern occurs\
    \ at every position from 0 through text.size().\ntemplate <class Text, class Pattern>\n\
    std::vector<int> kmp_search(const Text& input, const Pattern& needle) {\n    const\
    \ auto& text = detail::symbols(input);\n    const auto& pattern = detail::symbols(needle);\n\
    \    int n = int(text.size());\n    int m = int(pattern.size());\n    if (m ==\
    \ 0) {\n        std::vector<int> occurrences(n + 1);\n        for (int i = 0;\
    \ i <= n; i++) occurrences[i] = i;\n        return occurrences;\n    }\n\n   \
    \ std::vector<int> prefix = prefix_function(pattern);\n    std::vector<int> occurrences;\n\
    \    int matched = 0;\n    for (int i = 0; i < n; i++) {\n        while (matched\
    \ > 0 && text[i] != pattern[matched]) {\n            matched = prefix[matched\
    \ - 1];\n        }\n        if (text[i] == pattern[matched]) matched++;\n    \
    \    if (matched == m) {\n            occurrences.push_back(i - m + 1);\n    \
    \        matched = prefix[matched - 1];\n        }\n    }\n    return occurrences;\n\
    }\n\n}  // namespace string\n}  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_STRING_KMP_HPP\n#define M1UNE_STRING_KMP_HPP 1\n\n#include\
    \ <vector>\n\n#include \"detail/symbols.hpp\"\n\nnamespace m1une {\nnamespace\
    \ string {\n\n// Returns the KMP prefix function.\ntemplate <class Sequence>\n\
    std::vector<int> prefix_function(const Sequence& sequence) {\n    int n = int(detail::symbols(sequence).size());\n\
    \    std::vector<int> prefix(n);\n    for (int i = 1; i < n; i++) {\n        int\
    \ j = prefix[i - 1];\n        while (j > 0 && sequence[i] != sequence[j]) {\n\
    \            j = prefix[j - 1];\n        }\n        if (sequence[i] == sequence[j])\
    \ j++;\n        prefix[i] = j;\n    }\n    return prefix;\n}\n\n// Returns every\
    \ starting position where pattern occurs in text.\n// An empty pattern occurs\
    \ at every position from 0 through text.size().\ntemplate <class Text, class Pattern>\n\
    std::vector<int> kmp_search(const Text& input, const Pattern& needle) {\n    const\
    \ auto& text = detail::symbols(input);\n    const auto& pattern = detail::symbols(needle);\n\
    \    int n = int(text.size());\n    int m = int(pattern.size());\n    if (m ==\
    \ 0) {\n        std::vector<int> occurrences(n + 1);\n        for (int i = 0;\
    \ i <= n; i++) occurrences[i] = i;\n        return occurrences;\n    }\n\n   \
    \ std::vector<int> prefix = prefix_function(pattern);\n    std::vector<int> occurrences;\n\
    \    int matched = 0;\n    for (int i = 0; i < n; i++) {\n        while (matched\
    \ > 0 && text[i] != pattern[matched]) {\n            matched = prefix[matched\
    \ - 1];\n        }\n        if (text[i] == pattern[matched]) matched++;\n    \
    \    if (matched == m) {\n            occurrences.push_back(i - m + 1);\n    \
    \        matched = prefix[matched - 1];\n        }\n    }\n    return occurrences;\n\
    }\n\n}  // namespace string\n}  // namespace m1une\n\n#endif  // M1UNE_STRING_KMP_HPP\n"
  dependsOn:
  - string/detail/symbols.hpp
  isVerificationFile: false
  path: string/kmp.hpp
  requiredBy:
  - string/all.hpp
  timestamp: '2026-12-23 13:57:33+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/string/kmp.test.cpp
  - verify/string/string_algorithms.test.cpp
documentation_of: string/kmp.hpp
layout: document
title: Knuth-Morris-Pratt
---

## Overview

The prefix function stores, for every prefix ending at position `i`, the length
of its longest proper prefix that is also a suffix. Knuth-Morris-Pratt uses it
to find every occurrence of a pattern without backing up in the text.

Both functions are generic over indexable sequences with comparable elements.

## Requirements

$N$ is the text length (the sequence length for `prefix_function`), and $M$ is
the pattern length. Elements must support equality comparison; the sequences
must support `size()` and indexed access. Returned positions are zero-based.

## Functions

| Function | Description | Complexity |
| --- | --- | --- |
| `std::vector<int> prefix_function(const Sequence& sequence)` | Returns the prefix-function array. | $O(N)$ |
| `std::vector<int> kmp_search(const Text& text, const Pattern& pattern)` | Returns every occurrence's starting index, including overlapping matches. | $O(N + M)$ |

An empty pattern occurs at every position from `0` through `text.size()`.

## Example

```cpp
#include "string/kmp.hpp"

#include <iostream>
#include <string>

int main() {
    std::string text = "ababa";
    std::string pattern = "aba";

    for (int position : m1une::string::kmp_search(text, pattern)) {
        std::cout << position << "\n"; // 0, then 2
    }
}
```
