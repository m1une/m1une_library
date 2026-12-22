---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/ds/range_query/sqrt_decomposition.test.cpp
    title: verify/ds/range_query/sqrt_decomposition.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/monoid/commutative_flags.test.cpp
    title: verify/monoid/commutative_flags.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"monoid/or.hpp\"\n\n\n\nnamespace m1une {\nnamespace monoid\
    \ {\n\n// Monoid for bitwise OR (Range OR).\ntemplate <typename T>\nstruct Or\
    \ {\n    using value_type = T;\n    static constexpr bool commutative = true;\n\
    \n    // The identity element for bitwise OR is 0 (all bits 0).\n    static constexpr\
    \ T id() {\n        return T(0);\n    }\n\n    // Returns the bitwise OR of a\
    \ and b.\n    static constexpr T op(const T& a, const T& b) {\n        return\
    \ a | b;\n    }\n};\n\n}  // namespace monoid\n}  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_MONOID_OR_HPP\n#define M1UNE_MONOID_OR_HPP 1\n\nnamespace m1une\
    \ {\nnamespace monoid {\n\n// Monoid for bitwise OR (Range OR).\ntemplate <typename\
    \ T>\nstruct Or {\n    using value_type = T;\n    static constexpr bool commutative\
    \ = true;\n\n    // The identity element for bitwise OR is 0 (all bits 0).\n \
    \   static constexpr T id() {\n        return T(0);\n    }\n\n    // Returns the\
    \ bitwise OR of a and b.\n    static constexpr T op(const T& a, const T& b) {\n\
    \        return a | b;\n    }\n};\n\n}  // namespace monoid\n}  // namespace m1une\n\
    \n#endif  // M1UNE_MONOID_OR_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: monoid/or.hpp
  requiredBy: []
  timestamp: '2026-07-21 20:17:47+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/range_query/sqrt_decomposition.test.cpp
  - verify/monoid/commutative_flags.test.cpp
documentation_of: monoid/or.hpp
layout: document
title: Bitwise OR Monoid
---

## Overview

A monoid representing the bitwise OR operation. It is an idempotent monoid, meaning it is compatible with Sparse Tables.

## Template Parameters

* `T`: The underlying integer data type.

## Properties

* **Operation**: Bitwise OR ($a \ | \ b$)
* **Identity Element**: $0$ (All bits set to 0)

## Interface and Complexity

```cpp
using value_type = T;
```

| Method | Description | Complexity |
| --- | --- | --- |
| `static constexpr T id()` | Returns zero. | $O(1)$ |
| `static constexpr T op(const T& a, const T& b)` | Returns the bitwise OR. | $O(1)$ |

Bounds count operations on the stored scalar type as $O(1)$; account for its cost when using a larger numeric type.

## Example

```cpp
#include "monoid/or.hpp"
#include <cassert>

int main() {
    using M = m1une::monoid::Or<unsigned int>;
    assert(M::op(6, 3) == 7);
}
```
