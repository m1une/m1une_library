---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: monoid/concept.hpp
    title: Monoid Concept
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: acted_monoid/range_update_range_product.hpp
    title: Range Update Range Product
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/ds/interval_set/interval_map.test.cpp
    title: verify/ds/interval_set/interval_map.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/segtree/range_update_range_product.test.cpp
    title: verify/ds/segtree/range_update_range_product.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/monoid/commutative_flags.test.cpp
    title: verify/monoid/commutative_flags.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/monoid/commutative_flags.test.cpp
    title: verify/monoid/commutative_flags.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"monoid/power.hpp\"\n\n\n\n#include <cassert>\n\n#line 1\
    \ \"monoid/concept.hpp\"\n\n\n\n#include <concepts>\n\nnamespace m1une {\nnamespace\
    \ monoid {\n\n// Concept to check if a type satisfies the requirements of a Monoid.\n\
    // A Monoid must have a `value_type`, an identity element `id()`, and an associative\
    \ binary operation `op()`.\ntemplate <typename M>\nconcept IsMonoid = requires(typename\
    \ M::value_type a, typename M::value_type b) {\n    // 1. Must define `value_type`\n\
    \    typename M::value_type;\n\n    // 2. Must have a static method `id()` returning\
    \ `value_type`\n    { M::id() } -> std::same_as<typename M::value_type>;\n\n \
    \   // 3. Must have a static method `op(a, b)` returning `value_type`\n    { M::op(a,\
    \ b) } -> std::same_as<typename M::value_type>;\n};\n\n// Concept for groups.\
    \ A type satisfying this concept must also obey the group\n// laws; concepts can\
    \ check the interface but not the algebraic properties.\ntemplate <typename M>\n\
    concept IsGroup = IsMonoid<M> && requires(typename M::value_type a) {\n    { M::inv(a)\
    \ } -> std::same_as<typename M::value_type>;\n};\n\n// Concept for commutative\
    \ groups. Commutativity is a semantic requirement and\n// cannot be checked by\
    \ a C++ concept.\ntemplate <typename M>\nconcept IsCommutativeGroup = IsGroup<M>;\n\
    \n}  // namespace monoid\n}  // namespace m1une\n\n\n#line 7 \"monoid/power.hpp\"\
    \n\nnamespace m1une {\nnamespace monoid {\n\n// Computes a^n (a * a * ... * a,\
    \ n times) for an element 'a' in Monoid 'M'.\n// Uses binary exponentiation to\
    \ achieve O(log n) time complexity.\n// The template parameter 'M' is constrained\
    \ by the 'IsMonoid' concept.\ntemplate <IsMonoid M>\nconstexpr typename M::value_type\
    \ power(typename M::value_type a, long long n) {\n    assert(n >= 0);\n    typename\
    \ M::value_type res = M::id();\n    while (n > 0) {\n        if (n & 1) {\n  \
    \          res = M::op(res, a);\n        }\n        n >>= 1;\n        if (n) a\
    \ = M::op(a, a);\n    }\n    return res;\n}\n\n}  // namespace monoid\n}  // namespace\
    \ m1une\n\n\n"
  code: "#ifndef M1UNE_MONOID_POWER_HPP\n#define M1UNE_MONOID_POWER_HPP 1\n\n#include\
    \ <cassert>\n\n#include \"concept.hpp\"\n\nnamespace m1une {\nnamespace monoid\
    \ {\n\n// Computes a^n (a * a * ... * a, n times) for an element 'a' in Monoid\
    \ 'M'.\n// Uses binary exponentiation to achieve O(log n) time complexity.\n//\
    \ The template parameter 'M' is constrained by the 'IsMonoid' concept.\ntemplate\
    \ <IsMonoid M>\nconstexpr typename M::value_type power(typename M::value_type\
    \ a, long long n) {\n    assert(n >= 0);\n    typename M::value_type res = M::id();\n\
    \    while (n > 0) {\n        if (n & 1) {\n            res = M::op(res, a);\n\
    \        }\n        n >>= 1;\n        if (n) a = M::op(a, a);\n    }\n    return\
    \ res;\n}\n\n}  // namespace monoid\n}  // namespace m1une\n\n#endif  // M1UNE_MONOID_POWER_HPP\n"
  dependsOn:
  - monoid/concept.hpp
  isVerificationFile: false
  path: monoid/power.hpp
  requiredBy:
  - acted_monoid/range_update_range_product.hpp
  timestamp: '2026-12-23 13:57:33+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/interval_set/interval_map.test.cpp
  - verify/ds/segtree/range_update_range_product.test.cpp
  - verify/monoid/commutative_flags.test.cpp
  - verify/monoid/commutative_flags.test.cpp
documentation_of: monoid/power.hpp
layout: document
title: Monoid Power
---

## Overview

A utility function that computes the $n$-th power of an element $a$ in a generic Monoid using binary exponentiation. It uses $O(\log n)$ monoid operations.
Use it for fast matrix exponentiation, string repetition, or finding the $n$-th composition of a function.

## Template Parameters

* `M`: A struct representing the mathematical monoid, satisfying the `m1une::monoid::IsMonoid` concept.

## Parameters

* `typename M::value_type a`: The base element.
* `long long n`: The exponent (number of times to apply the operation).

## Interface and Complexity

| Function | Description | Complexity |
| --- | --- | --- |
| `template <IsMonoid M> constexpr typename M::value_type power(typename M::value_type a, long long n)` | Combines `n` copies of `a`; returns `M::id()` for `n == 0`. Requires `n >= 0`. | $O(\log n)$ calls to `M::op`, plus value copies. |

The function does not modify the supplied value. For a matrix monoid with
dimension $D$, the time is $O(D^3 \log n)$.

## Example

```cpp
#include "monoid/power.hpp"
#include "monoid/matrix.hpp"
#include <iostream>

using Mat = m1une::monoid::Matrix<long long, 2>;

int main() {
    Mat::value_type transition{};
    transition[0] = {1, 1};
    transition[1] = {1, 0};

    // Compute the 10th power of the Fibonacci transition matrix
    auto res = m1une::monoid::power<Mat>(transition, 10);

    std::cout << res[0][0] << "\n";
    return 0;
}
```
