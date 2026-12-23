---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: string/detail/symbols.hpp
    title: string/detail/symbols.hpp
  - icon: ':heavy_check_mark:'
    path: string/minimum_rotation.hpp
    title: Minimum Rotation
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: string/all.hpp
    title: String Algorithms Bundle
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/string/lyndon_factorization.test.cpp
    title: verify/string/lyndon_factorization.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/string/string_algorithms.test.cpp
    title: verify/string/string_algorithms.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"string/lyndon_factorization.hpp\"\n\n\n\n#include <utility>\n\
    #include <vector>\n\n#line 1 \"string/minimum_rotation.hpp\"\n\n\n\n#line 1 \"\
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
    \n\n#line 5 \"string/minimum_rotation.hpp\"\n\nnamespace m1une {\nnamespace string\
    \ {\n\n// Returns the smallest starting index of a lexicographically minimum cyclic\
    \ shift.\ntemplate <class Sequence>\nint minimum_cyclic_shift(const Sequence&\
    \ sequence) {\n    const auto& text = detail::symbols(sequence);\n    const std::size_t\
    \ size = text.size();\n    if (size == 0) return 0;\n\n    auto less = [&](std::size_t\
    \ left, std::size_t right) {\n        return detail::symbol_less(text, left <\
    \ size ? left : left - size,\n                                   right < size\
    \ ? right : right - size);\n    };\n\n    std::size_t answer = 0;\n    std::size_t\
    \ start = 0;\n    while (start < size) {\n        answer = start;\n        std::size_t\
    \ scan = start + 1;\n        std::size_t matched = start;\n        while (scan\
    \ < 2 * size && !less(scan, matched)) {\n            if (less(matched, scan))\
    \ {\n                matched = start;\n            } else {\n                matched++;\n\
    \            }\n            scan++;\n        }\n\n        const std::size_t period\
    \ = scan - matched;\n        while (start <= matched) start += period;\n    }\n\
    \    return int(answer);\n}\n\n}  // namespace string\n}  // namespace m1une\n\
    \n\n#line 8 \"string/lyndon_factorization.hpp\"\n\n#line 10 \"string/lyndon_factorization.hpp\"\
    \n\nnamespace m1une {\nnamespace string {\n\n// Returns boundaries 0 = a[0] <\
    \ a[1] < ... < a[k] = sequence.size()\n// of the Lyndon factorization.\ntemplate\
    \ <class Sequence>\nstd::vector<int> lyndon_factor_boundaries(const Sequence&\
    \ sequence) {\n    const auto& text = detail::symbols(sequence);\n    const int\
    \ n = int(text.size());\n    std::vector<int> boundaries;\n    boundaries.push_back(0);\n\
    \n    int i = 0;\n    while (i < n) {\n        int j = i + 1;\n        int k =\
    \ i;\n        while (j < n && !detail::symbol_less(text, j, k)) {\n          \
    \  if (detail::symbol_less(text, k, j)) {\n                k = i;\n          \
    \  } else {\n                k++;\n            }\n            j++;\n        }\n\
    \n        int length = j - k;\n        while (i <= k) {\n            i += length;\n\
    \            boundaries.push_back(i);\n        }\n    }\n    return boundaries;\n\
    }\n\n// Returns half-open intervals [left, right) of the Lyndon factorization.\n\
    template <class Sequence>\nstd::vector<std::pair<int, int>> lyndon_factorization(const\
    \ Sequence& sequence) {\n    std::vector<int> boundaries = lyndon_factor_boundaries(sequence);\n\
    \    std::vector<std::pair<int, int>> factors;\n    factors.reserve(boundaries.size()\
    \ - 1);\n    for (int i = 0; i + 1 < int(boundaries.size()); i++) {\n        factors.emplace_back(boundaries[i],\
    \ boundaries[i + 1]);\n    }\n    return factors;\n}\n\n}  // namespace string\n\
    }  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_STRING_LYNDON_FACTORIZATION_HPP\n#define M1UNE_STRING_LYNDON_FACTORIZATION_HPP\
    \ 1\n\n#include <utility>\n#include <vector>\n\n#include \"minimum_rotation.hpp\"\
    \n\n#include \"detail/symbols.hpp\"\n\nnamespace m1une {\nnamespace string {\n\
    \n// Returns boundaries 0 = a[0] < a[1] < ... < a[k] = sequence.size()\n// of\
    \ the Lyndon factorization.\ntemplate <class Sequence>\nstd::vector<int> lyndon_factor_boundaries(const\
    \ Sequence& sequence) {\n    const auto& text = detail::symbols(sequence);\n \
    \   const int n = int(text.size());\n    std::vector<int> boundaries;\n    boundaries.push_back(0);\n\
    \n    int i = 0;\n    while (i < n) {\n        int j = i + 1;\n        int k =\
    \ i;\n        while (j < n && !detail::symbol_less(text, j, k)) {\n          \
    \  if (detail::symbol_less(text, k, j)) {\n                k = i;\n          \
    \  } else {\n                k++;\n            }\n            j++;\n        }\n\
    \n        int length = j - k;\n        while (i <= k) {\n            i += length;\n\
    \            boundaries.push_back(i);\n        }\n    }\n    return boundaries;\n\
    }\n\n// Returns half-open intervals [left, right) of the Lyndon factorization.\n\
    template <class Sequence>\nstd::vector<std::pair<int, int>> lyndon_factorization(const\
    \ Sequence& sequence) {\n    std::vector<int> boundaries = lyndon_factor_boundaries(sequence);\n\
    \    std::vector<std::pair<int, int>> factors;\n    factors.reserve(boundaries.size()\
    \ - 1);\n    for (int i = 0; i + 1 < int(boundaries.size()); i++) {\n        factors.emplace_back(boundaries[i],\
    \ boundaries[i + 1]);\n    }\n    return factors;\n}\n\n}  // namespace string\n\
    }  // namespace m1une\n\n#endif  // M1UNE_STRING_LYNDON_FACTORIZATION_HPP\n"
  dependsOn:
  - string/minimum_rotation.hpp
  - string/detail/symbols.hpp
  isVerificationFile: false
  path: string/lyndon_factorization.hpp
  requiredBy:
  - string/all.hpp
  timestamp: '2026-12-23 13:57:33+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/string/string_algorithms.test.cpp
  - verify/string/lyndon_factorization.test.cpp
documentation_of: string/lyndon_factorization.hpp
layout: document
title: Lyndon Factorization
---

## Overview

The Lyndon factorization decomposes a sequence into a lexicographically
non-increasing sequence of Lyndon words. It is useful in string ordering,
minimal rotations, runs, and suffix-related algorithms.

The implementation uses Duval's algorithm. Including this header also includes
`minimum_rotation.hpp` for compatibility, so `minimum_cyclic_shift` remains
available to existing users.

`std::string`, `std::string_view` and character arrays use unsigned byte order,
matching [suffix arrays](https://m1une.github.io/m1une_library/string/suffix_array.hpp).
Character arrays omit one trailing null if present and preserve embedded
zeroes. Other indexable sequences use their element type's `operator<`.

## Functions

| Function | Description | Complexity |
| --- | --- | --- |
| `std::vector<int> lyndon_factor_boundaries(const Sequence& sequence)` | Returns boundaries `0 = a[0] < a[1] < ... < a[k] = N`. | $O(N)$ |
| `std::vector<std::pair<int, int>> lyndon_factorization(const Sequence& sequence)` | Returns the factor intervals as half-open ranges `[left, right)`. | $O(N)$ |
| `int minimum_cyclic_shift(const Sequence& sequence)` | Compatibility re-export from `minimum_rotation.hpp`; returns the earliest minimum cyclic shift. | $O(N)$ |

For an empty sequence, `lyndon_factor_boundaries` returns `{0}`,
`lyndon_factorization` returns an empty vector, and `minimum_cyclic_shift`
returns `0`.

## Example

```cpp
#include "string/lyndon_factorization.hpp"

#include <iostream>
#include <string>

int main() {
    std::string text = "banana";
    auto factors = m1une::string::lyndon_factorization(text);

    for (auto [left, right] : factors) {
        std::cout << text.substr(left, right - left) << "\n";
    }

    int start = m1une::string::minimum_cyclic_shift(text);
    std::cout << text.substr(start) + text.substr(0, start) << "\n";
}
```
