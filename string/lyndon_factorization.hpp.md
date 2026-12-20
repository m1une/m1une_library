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
    string/detail/symbols.hpp\"\n\n\n\n#include <cstddef>\n#include <string_view>\n\
    \nnamespace m1une::string::detail {\n\ntemplate <class Sequence>\nconstexpr const\
    \ Sequence& symbols(const Sequence& sequence) {\n    return sequence;\n}\n\n//\
    \ A literal includes a trailing null in its array extent. Keep embedded nulls\n\
    // and all characters in non-terminated buffers.\ntemplate <std::size_t N>\nconstexpr\
    \ std::string_view symbols(const char (&text)[N]) {\n    return {text, N - (text[N\
    \ - 1] == '\\0')};\n}\n\n}  // namespace m1une::string::detail\n\n\n#line 5 \"\
    string/minimum_rotation.hpp\"\n\nnamespace m1une {\nnamespace string {\n\n// Returns\
    \ the smallest starting index of a lexicographically minimum cyclic shift.\ntemplate\
    \ <class Sequence>\nint minimum_cyclic_shift(const Sequence& sequence) {\n   \
    \ const int size = int(detail::symbols(sequence).size());\n    if (size == 0)\
    \ return 0;\n\n    auto less = [&](int left, int right) {\n        return sequence[left\
    \ < size ? left : left - size] <\n               sequence[right < size ? right\
    \ : right - size];\n    };\n\n    int answer = 0;\n    int start = 0;\n    while\
    \ (start < size) {\n        answer = start;\n        int scan = start + 1;\n \
    \       int matched = start;\n        while (scan < 2 * size && !less(scan, matched))\
    \ {\n            if (less(matched, scan)) {\n                matched = start;\n\
    \            } else {\n                matched++;\n            }\n           \
    \ scan++;\n        }\n\n        const int period = scan - matched;\n        while\
    \ (start <= matched) start += period;\n    }\n    return answer;\n}\n\n}  // namespace\
    \ string\n}  // namespace m1une\n\n\n#line 8 \"string/lyndon_factorization.hpp\"\
    \n\n#line 10 \"string/lyndon_factorization.hpp\"\n\nnamespace m1une {\nnamespace\
    \ string {\n\n// Returns boundaries 0 = a[0] < a[1] < ... < a[k] = sequence.size()\n\
    // of the Lyndon factorization.\ntemplate <class Sequence>\nstd::vector<int> lyndon_factor_boundaries(const\
    \ Sequence& sequence) {\n    int n = int(detail::symbols(sequence).size());\n\
    \    std::vector<int> boundaries;\n    boundaries.push_back(0);\n\n    int i =\
    \ 0;\n    while (i < n) {\n        int j = i + 1;\n        int k = i;\n      \
    \  while (j < n && !(sequence[j] < sequence[k])) {\n            if (sequence[k]\
    \ < sequence[j]) {\n                k = i;\n            } else {\n           \
    \     k++;\n            }\n            j++;\n        }\n\n        int length =\
    \ j - k;\n        while (i <= k) {\n            i += length;\n            boundaries.push_back(i);\n\
    \        }\n    }\n    return boundaries;\n}\n\n// Returns half-open intervals\
    \ [left, right) of the Lyndon factorization.\ntemplate <class Sequence>\nstd::vector<std::pair<int,\
    \ int>> lyndon_factorization(const Sequence& sequence) {\n    std::vector<int>\
    \ boundaries = lyndon_factor_boundaries(sequence);\n    std::vector<std::pair<int,\
    \ int>> factors;\n    factors.reserve(boundaries.size() - 1);\n    for (int i\
    \ = 0; i + 1 < int(boundaries.size()); i++) {\n        factors.emplace_back(boundaries[i],\
    \ boundaries[i + 1]);\n    }\n    return factors;\n}\n\n}  // namespace string\n\
    }  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_STRING_LYNDON_FACTORIZATION_HPP\n#define M1UNE_STRING_LYNDON_FACTORIZATION_HPP\
    \ 1\n\n#include <utility>\n#include <vector>\n\n#include \"minimum_rotation.hpp\"\
    \n\n#include \"detail/symbols.hpp\"\n\nnamespace m1une {\nnamespace string {\n\
    \n// Returns boundaries 0 = a[0] < a[1] < ... < a[k] = sequence.size()\n// of\
    \ the Lyndon factorization.\ntemplate <class Sequence>\nstd::vector<int> lyndon_factor_boundaries(const\
    \ Sequence& sequence) {\n    int n = int(detail::symbols(sequence).size());\n\
    \    std::vector<int> boundaries;\n    boundaries.push_back(0);\n\n    int i =\
    \ 0;\n    while (i < n) {\n        int j = i + 1;\n        int k = i;\n      \
    \  while (j < n && !(sequence[j] < sequence[k])) {\n            if (sequence[k]\
    \ < sequence[j]) {\n                k = i;\n            } else {\n           \
    \     k++;\n            }\n            j++;\n        }\n\n        int length =\
    \ j - k;\n        while (i <= k) {\n            i += length;\n            boundaries.push_back(i);\n\
    \        }\n    }\n    return boundaries;\n}\n\n// Returns half-open intervals\
    \ [left, right) of the Lyndon factorization.\ntemplate <class Sequence>\nstd::vector<std::pair<int,\
    \ int>> lyndon_factorization(const Sequence& sequence) {\n    std::vector<int>\
    \ boundaries = lyndon_factor_boundaries(sequence);\n    std::vector<std::pair<int,\
    \ int>> factors;\n    factors.reserve(boundaries.size() - 1);\n    for (int i\
    \ = 0; i + 1 < int(boundaries.size()); i++) {\n        factors.emplace_back(boundaries[i],\
    \ boundaries[i + 1]);\n    }\n    return factors;\n}\n\n}  // namespace string\n\
    }  // namespace m1une\n\n#endif  // M1UNE_STRING_LYNDON_FACTORIZATION_HPP\n"
  dependsOn:
  - string/minimum_rotation.hpp
  - string/detail/symbols.hpp
  isVerificationFile: false
  path: string/lyndon_factorization.hpp
  requiredBy:
  - string/all.hpp
  timestamp: '2026-12-20 20:36:47+09:00'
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

All functions are generic over indexable sequences such as `std::string` and
`std::vector<int>`. Elements are compared with `operator<`.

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
