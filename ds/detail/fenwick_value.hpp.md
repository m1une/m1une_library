---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/library.cpp
    title: benchmarks/library.cpp
  - icon: ':heavy_check_mark:'
    path: ds/range_query/dense_fenwick_tree_2d.hpp
    title: Dense Fenwick Tree 2D
  - icon: ':heavy_check_mark:'
    path: ds/range_query/fenwick_tree.hpp
    title: Fenwick Tree (Binary Indexed Tree)
  - icon: ':heavy_check_mark:'
    path: ds/range_query/fenwick_tree_2d.hpp
    title: Fenwick Tree 2D
  - icon: ':heavy_check_mark:'
    path: ds/range_query/offline_rectangle_add_rectangle_sum.hpp
    title: Offline Rectangle Add Rectangle Sum
  - icon: ':heavy_check_mark:'
    path: ds/range_query/range_add_fenwick_tree.hpp
    title: Range Add Range Sum Fenwick Tree
  - icon: ':heavy_check_mark:'
    path: geometry/all.hpp
    title: Geometry Bundle
  - icon: ':heavy_check_mark:'
    path: geometry/manhattan_segment_intersections.hpp
    title: Manhattan Segment Intersections
  - icon: ':heavy_check_mark:'
    path: graph/all.hpp
    title: Graph All
  - icon: ':heavy_check_mark:'
    path: graph/all.hpp
    title: Graph All
  - icon: ':heavy_check_mark:'
    path: graph/tree/all.hpp
    title: Tree All
  - icon: ':heavy_check_mark:'
    path: graph/tree/all.hpp
    title: Tree All
  - icon: ':heavy_check_mark:'
    path: graph/tree/path_add.hpp
    title: Offline Tree Path Additions
  - icon: ':heavy_check_mark:'
    path: graph/tree/path_sum.hpp
    title: Vertex or Edge Add Path Sum
  - icon: ':heavy_check_mark:'
    path: string/aho_corasick_weights.hpp
    title: Dynamic pattern weights for Aho-Corasick
  - icon: ':heavy_check_mark:'
    path: string/all.hpp
    title: String Algorithms Bundle
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/algo/offline/mo.test.cpp
    title: verify/algo/offline/mo.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/algo/offline/parallel_binary_search.test.cpp
    title: verify/algo/offline/parallel_binary_search.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/range_query/fenwick_tree.test.cpp
    title: verify/ds/range_query/fenwick_tree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/range_query/fenwick_tree_2d.test.cpp
    title: verify/ds/range_query/fenwick_tree_2d.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/range_query/offline_rectangle_add_rectangle_sum.test.cpp
    title: verify/ds/range_query/offline_rectangle_add_rectangle_sum.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/range_query/range_add_fenwick_tree.test.cpp
    title: verify/ds/range_query/range_add_fenwick_tree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/segtree/segment_tree_over_time.test.cpp
    title: verify/ds/segtree/segment_tree_over_time.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/geometry/centroid.test.cpp
    title: verify/geometry/centroid.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/geometry/geometry_algorithms.test.cpp
    title: verify/geometry/geometry_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/geometry/manhattan_segment_intersections.test.cpp
    title: verify/geometry/manhattan_segment_intersections.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/geometry/point_data.test.cpp
    title: verify/geometry/point_data.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/geometry/rational.test.cpp
    title: verify/geometry/rational.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/graph_algorithms.test.cpp
    title: verify/graph/graph_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/graph_algorithms.test.cpp
    title: verify/graph/graph_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/range_edge_graph.test.cpp
    title: verify/graph/range_edge_graph.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/range_edge_graph.test.cpp
    title: verify/graph/range_edge_graph.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/dsu_on_tree.test.cpp
    title: verify/graph/tree/dsu_on_tree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/path_add.test.cpp
    title: verify/graph/tree/path_add.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/path_add.test.cpp
    title: verify/graph/tree/path_add.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/tree_algorithms.test.cpp
    title: verify/graph/tree/tree_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/tree_algorithms.test.cpp
    title: verify/graph/tree/tree_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/vertex_add_path_sum.test.cpp
    title: verify/graph/tree/vertex_add_path_sum.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/vertex_add_subtree_sum.test.cpp
    title: verify/graph/tree/vertex_add_subtree_sum.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/string/aho_corasick.test.cpp
    title: verify/string/aho_corasick.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/string/string_algorithms.test.cpp
    title: verify/string/string_algorithms.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"ds/detail/fenwick_value.hpp\"\n\n\n\n#include <type_traits>\n\
    \nnamespace m1une::ds::detail {\n\n// Signed Fenwick cells and partial sums can\
    \ exceed T before cancellation.\n// Compute modulo 2^w and convert back to T only\
    \ at the public boundary.\ntemplate <class T, bool = std::is_integral_v<T> &&\
    \ std::is_signed_v<T>>\nstruct FenwickValue {\n    using type = T;\n};\n\ntemplate\
    \ <class T>\nstruct FenwickValue<T, true> {\n    using type = std::make_unsigned_t<T>;\n\
    };\n\n}  // namespace m1une::ds::detail\n\n\n"
  code: "#ifndef M1UNE_DS_DETAIL_FENWICK_VALUE_HPP\n#define M1UNE_DS_DETAIL_FENWICK_VALUE_HPP\
    \ 1\n\n#include <type_traits>\n\nnamespace m1une::ds::detail {\n\n// Signed Fenwick\
    \ cells and partial sums can exceed T before cancellation.\n// Compute modulo\
    \ 2^w and convert back to T only at the public boundary.\ntemplate <class T, bool\
    \ = std::is_integral_v<T> && std::is_signed_v<T>>\nstruct FenwickValue {\n   \
    \ using type = T;\n};\n\ntemplate <class T>\nstruct FenwickValue<T, true> {\n\
    \    using type = std::make_unsigned_t<T>;\n};\n\n}  // namespace m1une::ds::detail\n\
    \n#endif  // M1UNE_DS_DETAIL_FENWICK_VALUE_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: ds/detail/fenwick_value.hpp
  requiredBy:
  - ds/range_query/range_add_fenwick_tree.hpp
  - ds/range_query/fenwick_tree.hpp
  - ds/range_query/offline_rectangle_add_rectangle_sum.hpp
  - ds/range_query/fenwick_tree_2d.hpp
  - ds/range_query/dense_fenwick_tree_2d.hpp
  - benchmarks/library.cpp
  - geometry/all.hpp
  - geometry/manhattan_segment_intersections.hpp
  - graph/tree/path_add.hpp
  - graph/tree/all.hpp
  - graph/tree/all.hpp
  - graph/tree/path_sum.hpp
  - graph/all.hpp
  - graph/all.hpp
  - string/all.hpp
  - string/aho_corasick_weights.hpp
  timestamp: '2026-12-22 22:26:03+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/segtree/segment_tree_over_time.test.cpp
  - verify/ds/range_query/fenwick_tree_2d.test.cpp
  - verify/ds/range_query/range_add_fenwick_tree.test.cpp
  - verify/ds/range_query/offline_rectangle_add_rectangle_sum.test.cpp
  - verify/ds/range_query/fenwick_tree.test.cpp
  - verify/geometry/point_data.test.cpp
  - verify/geometry/geometry_algorithms.test.cpp
  - verify/geometry/manhattan_segment_intersections.test.cpp
  - verify/geometry/centroid.test.cpp
  - verify/geometry/rational.test.cpp
  - verify/algo/offline/mo.test.cpp
  - verify/algo/offline/parallel_binary_search.test.cpp
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/tree/vertex_add_path_sum.test.cpp
  - verify/graph/tree/dsu_on_tree.test.cpp
  - verify/graph/tree/vertex_add_subtree_sum.test.cpp
  - verify/graph/tree/tree_algorithms.test.cpp
  - verify/graph/tree/tree_algorithms.test.cpp
  - verify/graph/tree/path_add.test.cpp
  - verify/graph/tree/path_add.test.cpp
  - verify/graph/graph_algorithms.test.cpp
  - verify/graph/graph_algorithms.test.cpp
  - verify/string/string_algorithms.test.cpp
  - verify/string/aho_corasick.test.cpp
documentation_of: ds/detail/fenwick_value.hpp
layout: document
redirect_from:
- /library/ds/detail/fenwick_value.hpp
- /library/ds/detail/fenwick_value.hpp.html
title: ds/detail/fenwick_value.hpp
---
