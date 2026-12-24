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
  - icon: ':heavy_check_mark:'
    path: string/lyndon_factorization.hpp
    title: Lyndon Factorization
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/string/lyndon_factorization.test.cpp
    title: verify/string/lyndon_factorization.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/string/minimum_rotation.test.cpp
    title: verify/string/minimum_rotation.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/string/string_algorithms.test.cpp
    title: verify/string/string_algorithms.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"string/minimum_rotation.hpp\"\n\n\n\n#line 1 \"string/detail/symbols.hpp\"\
    \n\n\n\n#include <cstddef>\n#include <string>\n#include <string_view>\n#include\
    \ <type_traits>\n\nnamespace m1une::string::detail {\n\ntemplate <class Sequence>\n\
    constexpr const Sequence& symbols(const Sequence& sequence) {\n    return sequence;\n\
    }\n\n// A literal includes a trailing null in its array extent. Keep embedded\
    \ nulls\n// and all characters in non-terminated buffers.\ntemplate <std::size_t\
    \ N>\nconstexpr std::string_view symbols(const char (&text)[N]) {\n    return\
    \ {text, N - (text[N - 1] == '\\0')};\n}\n\ntemplate <int FirstCharacter, class\
    \ Symbol>\nconstexpr int symbol_code(const Symbol& symbol) {\n    if constexpr\
    \ (FirstCharacter >= 0 && std::is_same_v<Symbol, char>) {\n        return static_cast<unsigned\
    \ char>(symbol);\n    } else {\n        return int(symbol);\n    }\n}\n\ntemplate\
    \ <class Sequence>\ninline constexpr bool is_byte_string = std::is_same_v<Sequence,\
    \ std::string> ||\n                                       std::is_same_v<Sequence,\
    \ std::string_view>;\n\n// Match std::string and suffix_array for byte strings.\
    \ Generic sequences\n// retain their element ordering, including vectors of signed\
    \ characters.\ntemplate <class Sequence>\nconstexpr bool symbol_less(const Sequence&\
    \ text, std::size_t i, std::size_t j) {\n    if constexpr (is_byte_string<Sequence>)\
    \ {\n        return static_cast<unsigned char>(text[i]) < static_cast<unsigned\
    \ char>(text[j]);\n    } else {\n        return text[i] < text[j];\n    }\n}\n\
    \n}  // namespace m1une::string::detail\n\n\n#line 5 \"string/minimum_rotation.hpp\"\
    \n\nnamespace m1une {\nnamespace string {\n\n// Returns the smallest starting\
    \ index of a lexicographically minimum cyclic shift.\ntemplate <class Sequence>\n\
    int minimum_cyclic_shift(const Sequence& sequence) {\n    const auto& text = detail::symbols(sequence);\n\
    \    const std::size_t size = text.size();\n    if (size == 0) return 0;\n\n \
    \   auto less = [&](std::size_t left, std::size_t right) {\n        return detail::symbol_less(text,\
    \ left < size ? left : left - size,\n                                   right\
    \ < size ? right : right - size);\n    };\n\n    std::size_t answer = 0;\n   \
    \ std::size_t start = 0;\n    while (start < size) {\n        answer = start;\n\
    \        std::size_t scan = start + 1;\n        std::size_t matched = start;\n\
    \        while (scan < 2 * size && !less(scan, matched)) {\n            if (less(matched,\
    \ scan)) {\n                matched = start;\n            } else {\n         \
    \       matched++;\n            }\n            scan++;\n        }\n\n        const\
    \ std::size_t period = scan - matched;\n        while (start <= matched) start\
    \ += period;\n    }\n    return int(answer);\n}\n\n}  // namespace string\n} \
    \ // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_STRING_MINIMUM_ROTATION_HPP\n#define M1UNE_STRING_MINIMUM_ROTATION_HPP\
    \ 1\n\n#include \"detail/symbols.hpp\"\n\nnamespace m1une {\nnamespace string\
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
    \n#endif  // M1UNE_STRING_MINIMUM_ROTATION_HPP\n"
  dependsOn:
  - string/detail/symbols.hpp
  isVerificationFile: false
  path: string/minimum_rotation.hpp
  requiredBy:
  - string/lyndon_factorization.hpp
  - string/all.hpp
  timestamp: '2026-12-23 13:57:33+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/string/string_algorithms.test.cpp
  - verify/string/minimum_rotation.test.cpp
  - verify/string/lyndon_factorization.test.cpp
documentation_of: string/minimum_rotation.hpp
layout: document
title: Minimum Rotation
---

## Overview

`minimum_cyclic_shift` finds where the lexicographically smallest rotation of a
sequence begins. If several starting positions produce the same minimum
rotation, it returns the smallest index.

```cpp
#include "string/minimum_rotation.hpp"
```

The function is in `m1une::string` and uses the same Duval-style linear scan as
the previous implementation in `lyndon_factorization.hpp`.

## Interface

```cpp
template <class Sequence>
int minimum_cyclic_shift(const Sequence& sequence);
```

| Function | Description | Complexity |
| --- | --- | --- |
| `minimum_cyclic_shift(sequence)` | Returns the earliest starting index of a lexicographically minimum cyclic shift. | $O(N)$ time and $O(1)$ additional memory |

Use a random-access sequence with `size()`, or a character array.
`std::string`, `std::string_view` and character arrays use unsigned byte
order, matching [suffix arrays](https://m1une.github.io/m1une_library/string/suffix_array.hpp).
For a character array, one final null is omitted if present. Embedded zeroes
are preserved. Other sequences retain their element type's `operator<`.

The empty sequence returns `0`. The function does not construct or modify a
rotation; it only returns its starting index.

`lyndon_factorization.hpp` includes this header, preserving the old include
behavior. New code that only needs minimum rotation can include this smaller
header directly.

## Example

```cpp
#include "string/minimum_rotation.hpp"

#include <iostream>
#include <string>

int main() {
    std::string text = "banana";
    int start = m1une::string::minimum_cyclic_shift(text);
    std::string rotation = text.substr(start) + text.substr(0, start);

    std::cout << start << '\n';     // 5
    std::cout << rotation << '\n';  // abanan
}
```
