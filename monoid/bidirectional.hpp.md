---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: monoid/concept.hpp
    title: Monoid Concept
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: graph/all.hpp
    title: Graph All
  - icon: ':heavy_check_mark:'
    path: graph/tree/all.hpp
    title: Tree All
  - icon: ':heavy_check_mark:'
    path: graph/tree/lazy_path_product.hpp
    title: Lazy Tree Path Product
  - icon: ':heavy_check_mark:'
    path: graph/tree/path_product.hpp
    title: Tree Path Product
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/graph/graph_algorithms.test.cpp
    title: verify/graph/graph_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/range_edge_graph.test.cpp
    title: verify/graph/range_edge_graph.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/lazy_path_product.test.cpp
    title: verify/graph/tree/lazy_path_product.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/tree_algorithms.test.cpp
    title: verify/graph/tree/tree_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/vertex_add_path_sum.test.cpp
    title: verify/graph/tree/vertex_add_path_sum.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/vertex_set_path_composite.test.cpp
    title: verify/graph/tree/vertex_set_path_composite.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"monoid/bidirectional.hpp\"\n\n\n\n#line 1 \"monoid/concept.hpp\"\
    \n\n\n\n#include <concepts>\n\nnamespace m1une {\nnamespace monoid {\n\n// Concept\
    \ to check if a type satisfies the requirements of a Monoid.\n// A Monoid must\
    \ have a `value_type`, an identity element `id()`, and an associative binary operation\
    \ `op()`.\ntemplate <typename M>\nconcept IsMonoid = requires(typename M::value_type\
    \ a, typename M::value_type b) {\n    // 1. Must define `value_type`\n    typename\
    \ M::value_type;\n\n    // 2. Must have a static method `id()` returning `value_type`\n\
    \    { M::id() } -> std::same_as<typename M::value_type>;\n\n    // 3. Must have\
    \ a static method `op(a, b)` returning `value_type`\n    { M::op(a, b) } -> std::same_as<typename\
    \ M::value_type>;\n};\n\n// Concept for groups. A type satisfying this concept\
    \ must also obey the group\n// laws; concepts can check the interface but not\
    \ the algebraic properties.\ntemplate <typename M>\nconcept IsGroup = IsMonoid<M>\
    \ && requires(typename M::value_type a) {\n    { M::inv(a) } -> std::same_as<typename\
    \ M::value_type>;\n};\n\n// Concept for commutative groups. Commutativity is a\
    \ semantic requirement and\n// cannot be checked by a C++ concept.\ntemplate <typename\
    \ M>\nconcept IsCommutativeGroup = IsGroup<M>;\n\n}  // namespace monoid\n}  //\
    \ namespace m1une\n\n\n#line 5 \"monoid/bidirectional.hpp\"\n\nnamespace m1une::monoid\
    \ {\n\ntemplate <IsMonoid Monoid>\nstruct Bidirectional {\n    using T = typename\
    \ Monoid::value_type;\n    struct value_type {\n        T forward, backward;\n\
    \    };\n\n    static constexpr bool commutative = [] {\n        if constexpr\
    \ (requires { Monoid::commutative; }) return Monoid::commutative;\n        else\
    \ return false;\n    }();\n\n    static constexpr value_type make(const T& x)\
    \ { return {x, x}; }\n    static constexpr value_type id() { return make(Monoid::id());\
    \ }\n\n    static constexpr value_type op(const value_type& left, const value_type&\
    \ right) {\n        return {Monoid::op(left.forward, right.forward),\n       \
    \         Monoid::op(right.backward, left.backward)};\n    }\n};\n\n}  // namespace\
    \ m1une::monoid\n\n\n"
  code: "#ifndef M1UNE_MONOID_BIDIRECTIONAL_HPP\n#define M1UNE_MONOID_BIDIRECTIONAL_HPP\
    \ 1\n\n#include \"concept.hpp\"\n\nnamespace m1une::monoid {\n\ntemplate <IsMonoid\
    \ Monoid>\nstruct Bidirectional {\n    using T = typename Monoid::value_type;\n\
    \    struct value_type {\n        T forward, backward;\n    };\n\n    static constexpr\
    \ bool commutative = [] {\n        if constexpr (requires { Monoid::commutative;\
    \ }) return Monoid::commutative;\n        else return false;\n    }();\n\n   \
    \ static constexpr value_type make(const T& x) { return {x, x}; }\n    static\
    \ constexpr value_type id() { return make(Monoid::id()); }\n\n    static constexpr\
    \ value_type op(const value_type& left, const value_type& right) {\n        return\
    \ {Monoid::op(left.forward, right.forward),\n                Monoid::op(right.backward,\
    \ left.backward)};\n    }\n};\n\n}  // namespace m1une::monoid\n\n#endif  // M1UNE_MONOID_BIDIRECTIONAL_HPP\n"
  dependsOn:
  - monoid/concept.hpp
  isVerificationFile: false
  path: monoid/bidirectional.hpp
  requiredBy:
  - graph/tree/lazy_path_product.hpp
  - graph/tree/all.hpp
  - graph/tree/path_product.hpp
  - graph/all.hpp
  timestamp: '2026-12-23 15:15:07+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/tree/vertex_add_path_sum.test.cpp
  - verify/graph/tree/tree_algorithms.test.cpp
  - verify/graph/tree/vertex_set_path_composite.test.cpp
  - verify/graph/tree/lazy_path_product.test.cpp
  - verify/graph/graph_algorithms.test.cpp
documentation_of: monoid/bidirectional.hpp
layout: document
title: Bidirectional Monoid
---

## Overview

`m1une::monoid::Bidirectional<M>` stores the product of a sequence in
both directions. For a product `q` over `[l, r)`, `q.forward` folds from
`l` to `r - 1` and `q.backward` folds from `r - 1` to `l`. Reversing the
order leaves the individual values unchanged.

`M` must satisfy [`IsMonoid`](https://m1une.github.io/m1une_library/monoid/concept.hpp).
`T` is `M::value_type`. The wrapper's `value_type` contains two fields
of type `T`. Its `commutative` flag follows `M::commutative` when present
and defaults to `false`. The bounds assume constant-time operations on `T`.

## Methods

| Method | Description | Time |
| --- | --- | --- |
| `static constexpr value_type make(const T& x)` | Makes a leaf with `x` in both directions. | $O(1)$ |
| `static constexpr value_type id()` | Returns the identity in both directions. | $O(1)$ |
| `static constexpr value_type op(const value_type& left, const value_type& right)` | Concatenates two intervals, combining the backward products in reverse order. | $O(1)$ |

## Example

[`Affine`](https://m1une.github.io/m1une_library/monoid/affine.hpp) composes
the right operand first. Use `backward` to apply the maps in array order.
For paths on a tree, [`TreePathProduct`](https://m1une.github.io/m1une_library/graph/tree/path_product.hpp)
handles the directions automatically.

<!-- verify-run -->
```cpp
#include "ds/segtree/segtree.hpp"
#include "monoid/affine.hpp"
#include "monoid/bidirectional.hpp"
#include <cassert>
#include <vector>

int main() {
    using F = m1une::monoid::Affine<long long>;
    using Both = m1une::monoid::Bidirectional<F>;
    std::vector<F::value_type> a = {F::make_add(1), F::make_mul(3)};
    m1une::ds::Segtree<Both> tree(a);
    auto q = tree.prod(0, 2);
    assert(q.forward.second == 1);   // 3x + 1
    assert(q.backward.second == 3);  // 3x + 3
}
```
