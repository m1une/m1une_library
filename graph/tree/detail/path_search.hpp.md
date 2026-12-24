---
data:
  _extendedDependsOn: []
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
  bundledCode: "#line 1 \"graph/tree/detail/path_search.hpp\"\n\n\n\n#include <cassert>\n\
    #include <utility>\n\nnamespace m1une::tree::internal {\n\n// Both segment tree\
    \ variants search whole chains, then descend in one chain.\ntemplate <bool EdgeValues,\
    \ class Monoid, class Hld, class Tree, class F, class Read>\nstd::pair<int, int>\
    \ search_path(const Hld& hld, Tree& tree, int u, int v, F& f, Read read) {\n \
    \   auto prefix = Monoid::id();\n    assert(f(prefix));\n    int length = 0, failure\
    \ = -1;\n    hld.for_each_path(u, v, [&](int l, int r, bool reversed) {\n    \
    \    if (failure != -1) return;\n        auto next = Monoid::op(prefix, read(tree.prod(l,\
    \ r), reversed));\n        if (f(next)) {\n            prefix = std::move(next);\n\
    \            length += r - l;\n            return;\n        }\n        // The\
    \ predicate is monotone only along this path. Restrict even\n        // speculative\
    \ products to this chain segment.\n        auto fits = [&](const auto& node) {\n\
    \            return f(Monoid::op(prefix, read(node, reversed)));\n        };\n\
    \        const int pos = reversed ? tree.min_left(l, r, fits) - 1\n          \
    \                       : tree.max_right(l, r, fits);\n        length += reversed\
    \ ? r - 1 - pos : pos - l;\n        failure = hld.order[pos];\n        if constexpr\
    \ (EdgeValues) failure = hld.parent_edge[failure];\n    }, EdgeValues);\n    return\
    \ {length, failure};\n}\n\n}  // namespace m1une::tree::internal\n\n\n"
  code: "#ifndef M1UNE_TREE_DETAIL_PATH_SEARCH_HPP\n#define M1UNE_TREE_DETAIL_PATH_SEARCH_HPP\
    \ 1\n\n#include <cassert>\n#include <utility>\n\nnamespace m1une::tree::internal\
    \ {\n\n// Both segment tree variants search whole chains, then descend in one\
    \ chain.\ntemplate <bool EdgeValues, class Monoid, class Hld, class Tree, class\
    \ F, class Read>\nstd::pair<int, int> search_path(const Hld& hld, Tree& tree,\
    \ int u, int v, F& f, Read read) {\n    auto prefix = Monoid::id();\n    assert(f(prefix));\n\
    \    int length = 0, failure = -1;\n    hld.for_each_path(u, v, [&](int l, int\
    \ r, bool reversed) {\n        if (failure != -1) return;\n        auto next =\
    \ Monoid::op(prefix, read(tree.prod(l, r), reversed));\n        if (f(next)) {\n\
    \            prefix = std::move(next);\n            length += r - l;\n       \
    \     return;\n        }\n        // The predicate is monotone only along this\
    \ path. Restrict even\n        // speculative products to this chain segment.\n\
    \        auto fits = [&](const auto& node) {\n            return f(Monoid::op(prefix,\
    \ read(node, reversed)));\n        };\n        const int pos = reversed ? tree.min_left(l,\
    \ r, fits) - 1\n                                 : tree.max_right(l, r, fits);\n\
    \        length += reversed ? r - 1 - pos : pos - l;\n        failure = hld.order[pos];\n\
    \        if constexpr (EdgeValues) failure = hld.parent_edge[failure];\n    },\
    \ EdgeValues);\n    return {length, failure};\n}\n\n}  // namespace m1une::tree::internal\n\
    \n#endif  // M1UNE_TREE_DETAIL_PATH_SEARCH_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: graph/tree/detail/path_search.hpp
  requiredBy:
  - graph/tree/lazy_path_product.hpp
  - graph/tree/all.hpp
  - graph/tree/path_product.hpp
  - graph/all.hpp
  timestamp: '2026-12-24 02:09:52+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/tree/vertex_add_path_sum.test.cpp
  - verify/graph/tree/tree_algorithms.test.cpp
  - verify/graph/tree/vertex_set_path_composite.test.cpp
  - verify/graph/tree/lazy_path_product.test.cpp
  - verify/graph/graph_algorithms.test.cpp
documentation_of: graph/tree/detail/path_search.hpp
layout: document
redirect_from:
- /library/graph/tree/detail/path_search.hpp
- /library/graph/tree/detail/path_search.hpp.html
title: graph/tree/detail/path_search.hpp
---
