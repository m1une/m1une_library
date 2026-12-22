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
    path: graph/all.hpp
    title: Graph All
  - icon: ':heavy_check_mark:'
    path: graph/tree/all.hpp
    title: Tree All
  - icon: ':heavy_check_mark:'
    path: graph/tree/all.hpp
    title: Tree All
  - icon: ':heavy_check_mark:'
    path: graph/tree/cumulative_sum.hpp
    title: Tree Cumulative Sum
  - icon: ':heavy_check_mark:'
    path: graph/tree/detail/euler_lca.hpp
    title: graph/tree/detail/euler_lca.hpp
  - icon: ':heavy_check_mark:'
    path: graph/tree/heavy_light_decomposition.hpp
    title: Heavy Light Decomposition
  - icon: ':heavy_check_mark:'
    path: graph/tree/linear_lca.hpp
    title: Linear LCA
  - icon: ':heavy_check_mark:'
    path: graph/tree/mo_on_tree.hpp
    title: Mo on Tree
  - icon: ':heavy_check_mark:'
    path: graph/tree/range_contour_query.hpp
    title: Range Contour Query on Tree
  - icon: ':heavy_check_mark:'
    path: graph/tree/rooted_tree.hpp
    title: Rooted Tree
  - icon: ':heavy_check_mark:'
    path: graph/tree/sparse_table_lca.hpp
    title: Sparse Table LCA
  - icon: ':heavy_check_mark:'
    path: graph/tree/tree.hpp
    title: Tree
  - icon: ':heavy_check_mark:'
    path: graph/tree/tree.hpp
    title: Tree
  - icon: ':heavy_check_mark:'
    path: graph/tree/virtual_tree.hpp
    title: Virtual Tree
  - icon: ':heavy_check_mark:'
    path: graph/tree/zero_one_on_tree.hpp
    title: 01 on Tree
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/graph/cow_game.test.cpp
    title: verify/graph/cow_game.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/cow_game.test.cpp
    title: verify/graph/cow_game.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/graph_algorithms.test.cpp
    title: verify/graph/graph_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/graph_algorithms.test.cpp
    title: verify/graph/graph_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/library_checker_lowest_common_ancestor.test.cpp
    title: verify/graph/library_checker_lowest_common_ancestor.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/range_edge_graph.test.cpp
    title: verify/graph/range_edge_graph.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/range_edge_graph.test.cpp
    title: verify/graph/range_edge_graph.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/jump_on_tree.test.cpp
    title: verify/graph/tree/jump_on_tree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/linear_lca.test.cpp
    title: verify/graph/tree/linear_lca.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/mo_on_tree.test.cpp
    title: verify/graph/tree/mo_on_tree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/tree_algorithms.test.cpp
    title: verify/graph/tree/tree_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/tree_algorithms.test.cpp
    title: verify/graph/tree/tree_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/tree_cumulative_sum.test.cpp
    title: verify/graph/tree/tree_cumulative_sum.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/vertex_add_range_contour_sum_on_tree.test.cpp
    title: verify/graph/tree/vertex_add_range_contour_sum_on_tree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/vertex_get_range_contour_add_on_tree.test.cpp
    title: verify/graph/tree/vertex_get_range_contour_add_on_tree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/zero_one_on_tree.test.cpp
    title: verify/graph/tree/zero_one_on_tree.test.cpp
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
  - graph/tree/rooted_tree.hpp
  - graph/tree/detail/euler_lca.hpp
  - graph/tree/cumulative_sum.hpp
  - graph/tree/heavy_light_decomposition.hpp
  - graph/tree/tree.hpp
  - graph/tree/tree.hpp
  - graph/tree/mo_on_tree.hpp
  - graph/tree/all.hpp
  - graph/tree/all.hpp
  - graph/tree/sparse_table_lca.hpp
  - graph/tree/zero_one_on_tree.hpp
  - graph/tree/virtual_tree.hpp
  - graph/tree/linear_lca.hpp
  - graph/tree/range_contour_query.hpp
  - graph/all.hpp
  - graph/all.hpp
  timestamp: '2026-12-20 20:52:56+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/library_checker_lowest_common_ancestor.test.cpp
  - verify/graph/cow_game.test.cpp
  - verify/graph/cow_game.test.cpp
  - verify/graph/tree/tree_cumulative_sum.test.cpp
  - verify/graph/tree/mo_on_tree.test.cpp
  - verify/graph/tree/tree_algorithms.test.cpp
  - verify/graph/tree/tree_algorithms.test.cpp
  - verify/graph/tree/vertex_get_range_contour_add_on_tree.test.cpp
  - verify/graph/tree/jump_on_tree.test.cpp
  - verify/graph/tree/zero_one_on_tree.test.cpp
  - verify/graph/tree/linear_lca.test.cpp
  - verify/graph/tree/vertex_add_range_contour_sum_on_tree.test.cpp
  - verify/graph/graph_algorithms.test.cpp
  - verify/graph/graph_algorithms.test.cpp
documentation_of: graph/tree/detail/path_sum.hpp
layout: document
redirect_from:
- /library/graph/tree/detail/path_sum.hpp
- /library/graph/tree/detail/path_sum.hpp.html
title: graph/tree/detail/path_sum.hpp
---
