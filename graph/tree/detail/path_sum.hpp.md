---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/preprocessing.cpp
    title: benchmarks/preprocessing.cpp
  - icon: ':heavy_check_mark:'
    path: graph/all.hpp
    title: Graph All
  - icon: ':heavy_check_mark:'
    path: graph/removal_connectivity.hpp
    title: Connectivity after a single deletion
  - icon: ':heavy_check_mark:'
    path: graph/tree/active_vertices.hpp
    title: Active Vertices on a Tree
  - icon: ':heavy_check_mark:'
    path: graph/tree/all.hpp
    title: Tree All
  - icon: ':heavy_check_mark:'
    path: graph/tree/cumulative_sum.hpp
    title: Tree Cumulative Sum
  - icon: ':heavy_check_mark:'
    path: graph/tree/heavy_light_decomposition.hpp
    title: Heavy Light Decomposition
  - icon: ':heavy_check_mark:'
    path: graph/tree/lazy_path_product.hpp
    title: Lazy Tree Path Product
  - icon: ':heavy_check_mark:'
    path: graph/tree/lca.hpp
    title: Lowest Common Ancestor (LCA)
  - icon: ':heavy_check_mark:'
    path: graph/tree/mo_on_tree.hpp
    title: Mo on Tree
  - icon: ':heavy_check_mark:'
    path: graph/tree/path_add.hpp
    title: Offline Tree Path Additions
  - icon: ':heavy_check_mark:'
    path: graph/tree/path_order_statistics.hpp
    title: Tree Path Order Statistics
  - icon: ':heavy_check_mark:'
    path: graph/tree/path_product.hpp
    title: Tree Path Product
  - icon: ':heavy_check_mark:'
    path: graph/tree/path_sum.hpp
    title: Vertex or Edge Add Path Sum
  - icon: ':heavy_check_mark:'
    path: graph/tree/range_contour_query.hpp
    title: Range Contour Query on Tree
  - icon: ':heavy_check_mark:'
    path: graph/tree/rooted_tree.hpp
    title: Rooted Tree
  - icon: ':heavy_check_mark:'
    path: graph/tree/tree.hpp
    title: Tree
  - icon: ':heavy_check_mark:'
    path: graph/tree/virtual_tree.hpp
    title: Virtual Tree
  - icon: ':heavy_check_mark:'
    path: graph/undirected.hpp
    title: Undirected Graph Algorithms
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/graph/biconnected_components.test.cpp
    title: verify/graph/biconnected_components.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/graph_algorithms.test.cpp
    title: verify/graph/graph_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/range_edge_graph.test.cpp
    title: verify/graph/range_edge_graph.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/active_vertices.test.cpp
    title: verify/graph/tree/active_vertices.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/distance_frequency.test.cpp
    title: verify/graph/tree/distance_frequency.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/jump_on_tree.test.cpp
    title: verify/graph/tree/jump_on_tree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/lazy_path_product.test.cpp
    title: verify/graph/tree/lazy_path_product.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/lca.test.cpp
    title: verify/graph/tree/lca.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/mo_on_tree.test.cpp
    title: verify/graph/tree/mo_on_tree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/path_add.test.cpp
    title: verify/graph/tree/path_add.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/path_order_statistics.test.cpp
    title: verify/graph/tree/path_order_statistics.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/tree_algorithms.test.cpp
    title: verify/graph/tree/tree_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/tree_cumulative_sum.test.cpp
    title: verify/graph/tree/tree_cumulative_sum.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/vertex_add_path_sum.test.cpp
    title: verify/graph/tree/vertex_add_path_sum.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/vertex_add_range_contour_sum_on_tree.test.cpp
    title: verify/graph/tree/vertex_add_range_contour_sum_on_tree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/vertex_get_range_contour_add_on_tree.test.cpp
    title: verify/graph/tree/vertex_get_range_contour_add_on_tree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/vertex_set_path_composite.test.cpp
    title: verify/graph/tree/vertex_set_path_composite.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/two_edge_connected_components.test.cpp
    title: verify/graph/two_edge_connected_components.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"graph/tree/detail/path_sum.hpp\"\n\n\n\n#include <cassert>\n\
    #include <limits>\n#include <type_traits>\n\nnamespace m1une::tree::internal {\n\
    \n// Cancel each branch's shared prefix before adding the two contributions.\n\
    // With signed weights even a single branch may exceed T before cancellation.\n\
    template <class T>\nT path_sum(const T& first, const T& second, const T& above_first,\
    \ const T& above_second) {\n    if constexpr (std::numeric_limits<T>::is_integer\
    \ && sizeof(T) <= 8) {\n        using Wide = std::conditional_t<(sizeof(T) <=\
    \ 4), long long, __int128_t>;\n        const Wide sum = (Wide(first) - above_first)\
    \ + (Wide(second) - above_second);\n        assert(std::numeric_limits<T>::lowest()\
    \ <= sum && sum <= std::numeric_limits<T>::max());\n        return T(sum);\n \
    \   } else {\n        return (first - above_first) + (second - above_second);\n\
    \    }\n}\n\n}  // namespace m1une::tree::internal\n\n\n"
  code: "#ifndef M1UNE_TREE_DETAIL_PATH_SUM_HPP\n#define M1UNE_TREE_DETAIL_PATH_SUM_HPP\
    \ 1\n\n#include <cassert>\n#include <limits>\n#include <type_traits>\n\nnamespace\
    \ m1une::tree::internal {\n\n// Cancel each branch's shared prefix before adding\
    \ the two contributions.\n// With signed weights even a single branch may exceed\
    \ T before cancellation.\ntemplate <class T>\nT path_sum(const T& first, const\
    \ T& second, const T& above_first, const T& above_second) {\n    if constexpr\
    \ (std::numeric_limits<T>::is_integer && sizeof(T) <= 8) {\n        using Wide\
    \ = std::conditional_t<(sizeof(T) <= 4), long long, __int128_t>;\n        const\
    \ Wide sum = (Wide(first) - above_first) + (Wide(second) - above_second);\n  \
    \      assert(std::numeric_limits<T>::lowest() <= sum && sum <= std::numeric_limits<T>::max());\n\
    \        return T(sum);\n    } else {\n        return (first - above_first) +\
    \ (second - above_second);\n    }\n}\n\n}  // namespace m1une::tree::internal\n\
    \n#endif  // M1UNE_TREE_DETAIL_PATH_SUM_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: graph/tree/detail/path_sum.hpp
  requiredBy:
  - benchmarks/preprocessing.cpp
  - graph/undirected.hpp
  - graph/tree/lazy_path_product.hpp
  - graph/tree/rooted_tree.hpp
  - graph/tree/cumulative_sum.hpp
  - graph/tree/heavy_light_decomposition.hpp
  - graph/tree/path_add.hpp
  - graph/tree/tree.hpp
  - graph/tree/path_order_statistics.hpp
  - graph/tree/mo_on_tree.hpp
  - graph/tree/all.hpp
  - graph/tree/path_product.hpp
  - graph/tree/active_vertices.hpp
  - graph/tree/virtual_tree.hpp
  - graph/tree/lca.hpp
  - graph/tree/range_contour_query.hpp
  - graph/tree/path_sum.hpp
  - graph/all.hpp
  - graph/removal_connectivity.hpp
  timestamp: '2026-12-20 20:52:56+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/tree/vertex_add_path_sum.test.cpp
  - verify/graph/tree/tree_cumulative_sum.test.cpp
  - verify/graph/tree/mo_on_tree.test.cpp
  - verify/graph/tree/tree_algorithms.test.cpp
  - verify/graph/tree/vertex_get_range_contour_add_on_tree.test.cpp
  - verify/graph/tree/distance_frequency.test.cpp
  - verify/graph/tree/path_order_statistics.test.cpp
  - verify/graph/tree/lca.test.cpp
  - verify/graph/tree/jump_on_tree.test.cpp
  - verify/graph/tree/vertex_set_path_composite.test.cpp
  - verify/graph/tree/path_add.test.cpp
  - verify/graph/tree/lazy_path_product.test.cpp
  - verify/graph/tree/vertex_add_range_contour_sum_on_tree.test.cpp
  - verify/graph/tree/active_vertices.test.cpp
  - verify/graph/graph_algorithms.test.cpp
  - verify/graph/two_edge_connected_components.test.cpp
  - verify/graph/biconnected_components.test.cpp
documentation_of: graph/tree/detail/path_sum.hpp
layout: document
redirect_from:
- /library/graph/tree/detail/path_sum.hpp
- /library/graph/tree/detail/path_sum.hpp.html
title: graph/tree/detail/path_sum.hpp
---
