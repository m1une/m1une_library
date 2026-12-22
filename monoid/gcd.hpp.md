---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/ds/range_query/sparse_table.test.cpp
    title: verify/ds/range_query/sparse_table.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/monoid/commutative_flags.test.cpp
    title: verify/monoid/commutative_flags.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"monoid/gcd.hpp\"\n\n\n\n#include <cassert>\n#include <limits>\n\
    #include <numeric>\n#include <type_traits>\n\nnamespace m1une {\nnamespace monoid\
    \ {\n\n// Monoid for Greatest Common Divisor (Range GCD).\ntemplate <typename\
    \ T>\nstruct Gcd {\n    static_assert(std::is_integral_v<T> && !std::is_same_v<T,\
    \ bool>);\n    using value_type = T;\n    static constexpr bool commutative =\
    \ true;\n\n    // The identity element for GCD is 0.\n    static constexpr T id()\
    \ {\n        return T(0);\n    }\n\n    // Normalize signed inputs before storing\
    \ them as monoid elements.\n    static constexpr T make(T value) {\n        if\
    \ constexpr (std::is_signed_v<T>) {\n            assert(value != std::numeric_limits<T>::lowest());\n\
    \            if (value < 0) return -value;\n        }\n        return value;\n\
    \    }\n\n    // The monoid domain consists of nonnegative integers.\n    static\
    \ constexpr T op(const T& a, const T& b) {\n        return std::gcd(a, b);\n \
    \   }\n};\n\n}  // namespace monoid\n}  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_MONOID_GCD_HPP\n#define M1UNE_MONOID_GCD_HPP 1\n\n#include\
    \ <cassert>\n#include <limits>\n#include <numeric>\n#include <type_traits>\n\n\
    namespace m1une {\nnamespace monoid {\n\n// Monoid for Greatest Common Divisor\
    \ (Range GCD).\ntemplate <typename T>\nstruct Gcd {\n    static_assert(std::is_integral_v<T>\
    \ && !std::is_same_v<T, bool>);\n    using value_type = T;\n    static constexpr\
    \ bool commutative = true;\n\n    // The identity element for GCD is 0.\n    static\
    \ constexpr T id() {\n        return T(0);\n    }\n\n    // Normalize signed inputs\
    \ before storing them as monoid elements.\n    static constexpr T make(T value)\
    \ {\n        if constexpr (std::is_signed_v<T>) {\n            assert(value !=\
    \ std::numeric_limits<T>::lowest());\n            if (value < 0) return -value;\n\
    \        }\n        return value;\n    }\n\n    // The monoid domain consists\
    \ of nonnegative integers.\n    static constexpr T op(const T& a, const T& b)\
    \ {\n        return std::gcd(a, b);\n    }\n};\n\n}  // namespace monoid\n}  //\
    \ namespace m1une\n\n#endif  // M1UNE_MONOID_GCD_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: monoid/gcd.hpp
  requiredBy: []
  timestamp: '2026-12-22 21:39:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/range_query/sparse_table.test.cpp
  - verify/monoid/commutative_flags.test.cpp
documentation_of: monoid/gcd.hpp
layout: document
title: GCD Monoid
---

## Overview

`Gcd<T>` combines **nonnegative integers** with `std::gcd`. The identity is
zero. The operation is associative, commutative and idempotent, so it also
works in a sparse table.

`T` must be an integer type other than `bool`. Normalize negative inputs with
`make` before building a structure or assigning a leaf. The absolute value
must fit in `T`. For example, widen an `int` to `long long` before normalizing
`INT_MIN`. Constructors taking `std::vector<T>` may store the values directly.
A negative leaf would violate the identity law and could give inconsistent
results for one-element ranges.

## Interface and Complexity

Let $V$ bound the stored values. The monoid uses `value_type = T`.

| Method | Description | Complexity |
| --- | --- | --- |
| `static constexpr T id()` | Returns zero. | $O(1)$ |
| `static constexpr T make(T value)` | Returns the magnitude. Asserts that a signed input is above the minimum of `T`. | $O(1)$ |
| `static constexpr T op(const T& a, const T& b)` | Returns the GCD of two nonnegative values. | $O(\log(V+2))$ |

## Example

<!-- verify-run -->
```cpp
#include "monoid/gcd.hpp"
#include "ds/segtree/segtree.hpp"
#include <cassert>
#include <vector>

int main() {
    using M = m1une::monoid::Gcd<int>;
    std::vector<int> a = {-6, 0, 9};
    for (int& x : a) x = M::make(x);
    m1une::ds::Segtree<M> tree(a);
    assert(tree.prod(0, 1) == 6);
    assert(tree.all_prod() == 3);
    tree.set(2, M::make(-12));
    assert(tree.all_prod() == 6);
}
```
