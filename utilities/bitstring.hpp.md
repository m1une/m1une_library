---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: examples/stress/brute.cpp
    title: examples/stress/brute.cpp
  - icon: ':warning:'
    path: examples/stress/gen.cpp
    title: examples/stress/gen.cpp
  - icon: ':warning:'
    path: examples/stress/main.cpp
    title: examples/stress/main.cpp
  - icon: ':warning:'
    path: examples/stress/wrong.cpp
    title: examples/stress/wrong.cpp
  - icon: ':warning:'
    path: main.cpp
    title: main.cpp
  - icon: ':warning:'
    path: pch.hpp
    title: pch.hpp
  - icon: ':heavy_check_mark:'
    path: template.hpp
    title: template.hpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/utilities/bitstring.test.cpp
    title: verify/utilities/bitstring.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/utilities/template_fast_io.test.cpp
    title: verify/utilities/template_fast_io.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"utilities/bitstring.hpp\"\n\n\n\n#include <cassert>\n#include\
    \ <concepts>\n#include <limits>\n#include <string>\n#include <type_traits>\n\n\
    namespace m1une::utilities {\n\n// Most significant bit first. A fixed width selects\
    \ low bits and extends\n// the sign when necessary. The default preserves the\
    \ input type for negatives.\ntemplate <class Integer>\nrequires (std::integral<Integer>\
    \ || std::same_as<Integer, __int128_t> ||\n          std::same_as<Integer, __uint128_t>)\n\
    std::string to_bitstring(Integer value, int width = -1) {\n    assert(width >=\
    \ -1);\n    using Word = std::conditional_t<(sizeof(Integer) <= 8), unsigned long\
    \ long, __uint128_t>;\n    Word bits = static_cast<Word>(value);\n    const bool\
    \ negative = std::numeric_limits<Integer>::is_signed && value < 0;\n    if (width\
    \ < 0) {\n        if (negative) {\n            width = std::numeric_limits<Integer>::digits\
    \ + 1;\n        } else {\n            width = 1;\n            for (Word rest =\
    \ bits; rest > 1; rest >>= 1) ++width;\n        }\n    }\n\n    std::string result(width,\
    \ negative ? '1' : '0');\n    for (int i = width; i > 0 && bits != 0; bits >>=\
    \ 1) {\n        result[--i] = char('0' + (bits & 1));\n    }\n    return result;\n\
    }\n\n}  // namespace m1une::utilities\n\n\n"
  code: "#ifndef M1UNE_UTILITIES_BITSTRING_HPP\n#define M1UNE_UTILITIES_BITSTRING_HPP\
    \ 1\n\n#include <cassert>\n#include <concepts>\n#include <limits>\n#include <string>\n\
    #include <type_traits>\n\nnamespace m1une::utilities {\n\n// Most significant\
    \ bit first. A fixed width selects low bits and extends\n// the sign when necessary.\
    \ The default preserves the input type for negatives.\ntemplate <class Integer>\n\
    requires (std::integral<Integer> || std::same_as<Integer, __int128_t> ||\n   \
    \       std::same_as<Integer, __uint128_t>)\nstd::string to_bitstring(Integer\
    \ value, int width = -1) {\n    assert(width >= -1);\n    using Word = std::conditional_t<(sizeof(Integer)\
    \ <= 8), unsigned long long, __uint128_t>;\n    Word bits = static_cast<Word>(value);\n\
    \    const bool negative = std::numeric_limits<Integer>::is_signed && value <\
    \ 0;\n    if (width < 0) {\n        if (negative) {\n            width = std::numeric_limits<Integer>::digits\
    \ + 1;\n        } else {\n            width = 1;\n            for (Word rest =\
    \ bits; rest > 1; rest >>= 1) ++width;\n        }\n    }\n\n    std::string result(width,\
    \ negative ? '1' : '0');\n    for (int i = width; i > 0 && bits != 0; bits >>=\
    \ 1) {\n        result[--i] = char('0' + (bits & 1));\n    }\n    return result;\n\
    }\n\n}  // namespace m1une::utilities\n\n#endif  // M1UNE_UTILITIES_BITSTRING_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: utilities/bitstring.hpp
  requiredBy:
  - template.hpp
  - main.cpp
  - examples/stress/main.cpp
  - examples/stress/wrong.cpp
  - examples/stress/brute.cpp
  - examples/stress/gen.cpp
  - pch.hpp
  timestamp: '2026-12-22 22:26:03+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/utilities/template_fast_io.test.cpp
  - verify/utilities/bitstring.test.cpp
documentation_of: utilities/bitstring.hpp
layout: document
title: Integer to Bit String
---

## Overview

`m1une::utilities::to_bitstring` formats an integer as a string of `0` and
`1` characters, most significant bit first. The
[contest template](https://m1une.github.io/m1une_library/guide.html#contest-template) also makes
`to_bitstring` available without a namespace prefix.

## Interface and Complexity

| Method | Description | Complexity |
| --- | --- | --- |
| `template<class Integer> std::string to_bitstring(Integer value, int width = -1)` | Returns the digits without a prefix or separators. | $O(1+W)$ time, $O(W)$ output, $O(1)$ auxiliary space |

$W$ is the number of output characters. The input can be a built-in integer,
including signed and unsigned 128-bit integers on GCC and Clang.

* With the default `width = -1`, zero becomes `"0"` and positive values have
  no leading zeroes. A negative input uses its type's full two's-complement
  representation.
* For `width >= 0`, the result contains **exactly** `width` bits. A narrower
  width keeps the low bits. A wider width pads nonnegative values with zeroes
  and negative values with ones. Width zero returns an empty string.
* Values of `width` below `-1` are invalid.

For base-$b$ digits as integers, see
[Base-N conversion](https://m1une.github.io/m1une_library/math/base_n.hpp).

## Example

<!-- verify-run -->
```cpp
#include "utilities/bitstring.hpp"
#include <cassert>

int main() {
    using m1une::utilities::to_bitstring;
    assert(to_bitstring(5) == "101");
    assert(to_bitstring(5, 8) == "00000101");
    assert(to_bitstring(13, 3) == "101");
    assert(to_bitstring(-2, 8) == "11111110");
}
```
