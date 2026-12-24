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
  - icon: ':heavy_check_mark:'
    path: math/all.hpp
    title: Math All
  - icon: ':heavy_check_mark:'
    path: math/integer_arithmetic.hpp
    title: Integer Roots and Powers
  - icon: ':heavy_check_mark:'
    path: math/modular_kth_root.hpp
    title: Modular Kth Root
  - icon: ':heavy_check_mark:'
    path: math/squarefree_count.hpp
    title: Squarefree Count
  - icon: ':heavy_check_mark:'
    path: math/two_square_sum.hpp
    title: Sum of Two Squares
  - icon: ':warning:'
    path: pch.hpp
    title: pch.hpp
  - icon: ':heavy_check_mark:'
    path: template.hpp
    title: template.hpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/math/integer_arithmetic.test.cpp
    title: verify/math/integer_arithmetic.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/math/math_algorithms.test.cpp
    title: verify/math/math_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/math/modular_kth_root.test.cpp
    title: verify/math/modular_kth_root.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/math/squarefree_count.test.cpp
    title: verify/math/squarefree_count.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/math/two_square_sum.test.cpp
    title: verify/math/two_square_sum.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/utilities/template_fast_io.test.cpp
    title: verify/utilities/template_fast_io.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"math/integer_division.hpp\"\n\n\n\n#include <cassert>\n\
    #include <limits>\n#include <type_traits>\n#include <utility>\n\nnamespace m1une\
    \ {\nnamespace math {\n\n// The remainder has the sign of the divisor, or is zero.\n\
    template <class T>\nconstexpr std::pair<T, T> floor_divmod(T x, T y) {\n    static_assert(std::numeric_limits<T>::is_integer\
    \ && !std::is_same_v<T, bool>);\n    assert(y != 0);\n    assert(!(std::numeric_limits<T>::is_signed\
    \ && x == std::numeric_limits<T>::min() && y == T(-1)));\n    T q = x / y, r =\
    \ x % y;\n    if (r != 0 && (r < 0) != (y < 0)) {\n        --q;\n        r +=\
    \ y;\n    }\n    return {q, r};\n}\n\ntemplate <class T>\nconstexpr T floor_div(T\
    \ x, T y) {\n    return floor_divmod(x, y).first;\n}\n\ntemplate <class T>\nconstexpr\
    \ T ceil_div(T x, T y) {\n    auto [q, r] = floor_divmod(x, y);\n    return q\
    \ + (r != 0);\n}\n\n}  // namespace math\n}  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_MATH_INTEGER_DIVISION_HPP\n#define M1UNE_MATH_INTEGER_DIVISION_HPP\
    \ 1\n\n#include <cassert>\n#include <limits>\n#include <type_traits>\n#include\
    \ <utility>\n\nnamespace m1une {\nnamespace math {\n\n// The remainder has the\
    \ sign of the divisor, or is zero.\ntemplate <class T>\nconstexpr std::pair<T,\
    \ T> floor_divmod(T x, T y) {\n    static_assert(std::numeric_limits<T>::is_integer\
    \ && !std::is_same_v<T, bool>);\n    assert(y != 0);\n    assert(!(std::numeric_limits<T>::is_signed\
    \ && x == std::numeric_limits<T>::min() && y == T(-1)));\n    T q = x / y, r =\
    \ x % y;\n    if (r != 0 && (r < 0) != (y < 0)) {\n        --q;\n        r +=\
    \ y;\n    }\n    return {q, r};\n}\n\ntemplate <class T>\nconstexpr T floor_div(T\
    \ x, T y) {\n    return floor_divmod(x, y).first;\n}\n\ntemplate <class T>\nconstexpr\
    \ T ceil_div(T x, T y) {\n    auto [q, r] = floor_divmod(x, y);\n    return q\
    \ + (r != 0);\n}\n\n}  // namespace math\n}  // namespace m1une\n\n#endif  //\
    \ M1UNE_MATH_INTEGER_DIVISION_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: math/integer_division.hpp
  requiredBy:
  - main.cpp
  - examples/stress/main.cpp
  - examples/stress/gen.cpp
  - examples/stress/wrong.cpp
  - examples/stress/brute.cpp
  - pch.hpp
  - math/modular_kth_root.hpp
  - math/squarefree_count.hpp
  - math/two_square_sum.hpp
  - math/all.hpp
  - math/integer_arithmetic.hpp
  - template.hpp
  timestamp: '2026-12-20 17:36:51+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/utilities/template_fast_io.test.cpp
  - verify/math/integer_arithmetic.test.cpp
  - verify/math/modular_kth_root.test.cpp
  - verify/math/two_square_sum.test.cpp
  - verify/math/math_algorithms.test.cpp
  - verify/math/squarefree_count.test.cpp
documentation_of: math/integer_division.hpp
layout: document
title: Integer Division and Remainders
---

## Overview

Use `m1une::math` for integer division rounded down or up, including when
either input is negative. For example, $5/(-2)=-2.5$ rounds down to $-3$
and up to $-2$. The floor remainder is $-1$ because $5=(-2)(-3)-1$.

## Functions

| Signature | Result | Time |
| --- | --- | --- |
| `template <class T> constexpr T floor_div(T x, T y)` | $\lfloor x/y\rfloor$ | $O(1)$ |
| `template <class T> constexpr T ceil_div(T x, T y)` | $\lceil x/y\rceil$ | $O(1)$ |
| `template <class T> constexpr std::pair<T, T> floor_divmod(T x, T y)` | $(q,r)$ with $q=\lfloor x/y\rfloor$ and $x=qy+r$ | $O(1)$ |

Use the same signed or unsigned integer type `T` for both arguments.
`bool` is excluded. The divisor must be nonzero and the quotient must fit
in `T`. In particular, do not divide the minimum signed value by $-1$.
A nonzero remainder has the sign of $y$ and magnitude below $\lvert y\rvert$.
All three functions use $O(1)$ space and leave the inputs unchanged.

## Example

<!-- verify-run -->
```cpp
#include "math/integer_division.hpp"
#include <cassert>
#include <climits>

int main() {
    using namespace m1une::math;
    static_assert(ceil_div(INT_MAX, 2) == INT_MAX / 2 + 1);
    static_assert(floor_div(-5, 2) == -3);
    auto [q, r] = floor_divmod(5, -2);
    assert(q == -3 && r == -1);
}
```

[Integer arithmetic](https://m1une.github.io/m1une_library/math/integer_arithmetic.hpp)
also includes this header. With the [contest template](https://m1une.github.io/m1une_library/guide.html#contest-template),
`floor`, `ceil`, `divmod` and `bmod` use the same rounding rules.
