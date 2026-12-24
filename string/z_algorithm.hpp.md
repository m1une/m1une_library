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
    path: verify/string/string_algorithms.test.cpp
    title: verify/string/string_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/string/yosupo_zalgorithm.test.cpp
    title: verify/string/yosupo_zalgorithm.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"string/z_algorithm.hpp\"\n\n\n\n#include <algorithm>\n#include\
    \ <vector>\n\n#line 1 \"string/detail/symbols.hpp\"\n\n\n\n#include <cstddef>\n\
    #include <string>\n#include <string_view>\n#include <type_traits>\n\nnamespace\
    \ m1une::string::detail {\n\ntemplate <class Sequence>\nconstexpr const Sequence&\
    \ symbols(const Sequence& sequence) {\n    return sequence;\n}\n\n// A literal\
    \ includes a trailing null in its array extent. Keep embedded nulls\n// and all\
    \ characters in non-terminated buffers.\ntemplate <std::size_t N>\nconstexpr std::string_view\
    \ symbols(const char (&text)[N]) {\n    return {text, N - (text[N - 1] == '\\\
    0')};\n}\n\ntemplate <int FirstCharacter, class Symbol>\nconstexpr int symbol_code(const\
    \ Symbol& symbol) {\n    if constexpr (FirstCharacter >= 0 && std::is_same_v<Symbol,\
    \ char>) {\n        return static_cast<unsigned char>(symbol);\n    } else {\n\
    \        return int(symbol);\n    }\n}\n\ntemplate <class Sequence>\ninline constexpr\
    \ bool is_byte_string = std::is_same_v<Sequence, std::string> ||\n           \
    \                            std::is_same_v<Sequence, std::string_view>;\n\n//\
    \ Match std::string and suffix_array for byte strings. Generic sequences\n// retain\
    \ their element ordering, including vectors of signed characters.\ntemplate <class\
    \ Sequence>\nconstexpr bool symbol_less(const Sequence& text, std::size_t i, std::size_t\
    \ j) {\n    if constexpr (is_byte_string<Sequence>) {\n        return static_cast<unsigned\
    \ char>(text[i]) < static_cast<unsigned char>(text[j]);\n    } else {\n      \
    \  return text[i] < text[j];\n    }\n}\n\n}  // namespace m1une::string::detail\n\
    \n\n#line 8 \"string/z_algorithm.hpp\"\n\nnamespace m1une {\nnamespace string\
    \ {\n\n// Returns z[i] = LCP(sequence, sequence[i..]).\ntemplate <class Sequence>\n\
    std::vector<int> z_algorithm(const Sequence& sequence) {\n    int n = int(detail::symbols(sequence).size());\n\
    \    if (n == 0) return {};\n\n    std::vector<int> z(n);\n    z[0] = n;\n   \
    \ int left = 0;\n    int right = 0;\n    for (int i = 1; i < n; i++) {\n     \
    \   if (i < right) z[i] = std::min(right - i, z[i - left]);\n        while (i\
    \ + z[i] < n && sequence[z[i]] == sequence[i + z[i]]) {\n            z[i]++;\n\
    \        }\n        if (right < i + z[i]) {\n            left = i;\n         \
    \   right = i + z[i];\n        }\n    }\n    return z;\n}\n\n}  // namespace string\n\
    }  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_STRING_Z_ALGORITHM_HPP\n#define M1UNE_STRING_Z_ALGORITHM_HPP\
    \ 1\n\n#include <algorithm>\n#include <vector>\n\n#include \"detail/symbols.hpp\"\
    \n\nnamespace m1une {\nnamespace string {\n\n// Returns z[i] = LCP(sequence, sequence[i..]).\n\
    template <class Sequence>\nstd::vector<int> z_algorithm(const Sequence& sequence)\
    \ {\n    int n = int(detail::symbols(sequence).size());\n    if (n == 0) return\
    \ {};\n\n    std::vector<int> z(n);\n    z[0] = n;\n    int left = 0;\n    int\
    \ right = 0;\n    for (int i = 1; i < n; i++) {\n        if (i < right) z[i] =\
    \ std::min(right - i, z[i - left]);\n        while (i + z[i] < n && sequence[z[i]]\
    \ == sequence[i + z[i]]) {\n            z[i]++;\n        }\n        if (right\
    \ < i + z[i]) {\n            left = i;\n            right = i + z[i];\n      \
    \  }\n    }\n    return z;\n}\n\n}  // namespace string\n}  // namespace m1une\n\
    \n#endif  // M1UNE_STRING_Z_ALGORITHM_HPP\n"
  dependsOn:
  - string/detail/symbols.hpp
  isVerificationFile: false
  path: string/z_algorithm.hpp
  requiredBy:
  - string/all.hpp
  timestamp: '2026-12-23 13:57:33+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/string/yosupo_zalgorithm.test.cpp
  - verify/string/string_algorithms.test.cpp
documentation_of: string/z_algorithm.hpp
layout: document
title: Z Algorithm
---

## Overview

`z_algorithm(sequence)` returns the longest common prefix length between the
whole sequence and every suffix. It is useful for exact pattern matching,
periodicity, borders, and comparing a fixed prefix against all positions.

The function is generic over indexable sequences such as `std::string` and
`std::vector<int>`.

## Requirements

$N$ is the input length. The sequence must support `size()` and indexed access,
and its elements need equality comparison. Bounds count one comparison as $O(1)$.

## Function

| Function | Description | Complexity |
| --- | --- | --- |
| `std::vector<int> z_algorithm(const Sequence& sequence)` | Returns `z[i] = LCP(sequence, sequence[i..])`. For a non-empty sequence, `z[0]` equals its length. | $O(N)$ |

An empty sequence returns an empty vector.

## Example

```cpp
#include "string/z_algorithm.hpp"

#include <iostream>
#include <string>

int main() {
    std::string text = "ababa";
    auto z = m1une::string::z_algorithm(text);

    for (int length : z) std::cout << length << " ";
    std::cout << "\n"; // 5 0 3 0 1
}
```
