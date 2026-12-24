---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: algo/all.hpp
    title: Algorithms All
  - icon: ':warning:'
    path: algo/dp/all.hpp
    title: DP Algorithms All
  - icon: ':heavy_check_mark:'
    path: algo/dp/knapsack.hpp
    title: Knapsack Helpers
  - icon: ':heavy_check_mark:'
    path: algo/dp/subset_sum.hpp
    title: Integer Subset Sum
  - icon: ':heavy_check_mark:'
    path: graph/all.hpp
    title: Graph All
  - icon: ':heavy_check_mark:'
    path: graph/dag.hpp
    title: DAG Algorithms
  - icon: ':heavy_check_mark:'
    path: graph/dag_reachability.hpp
    title: DAG Reachability and Transitive Reduction
  - icon: ':heavy_check_mark:'
    path: graph/directed.hpp
    title: Directed Graph Algorithms
  - icon: ':heavy_check_mark:'
    path: utilities/dynamic_bitset.hpp
    title: Dynamic Bitset
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/algo/dp/bounded_knapsack.test.cpp
    title: verify/algo/dp/bounded_knapsack.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/algo/dp/knapsack.test.cpp
    title: verify/algo/dp/knapsack.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/algo/dp/subset_sum.test.cpp
    title: verify/algo/dp/subset_sum.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/algo/dp/zero_one_knapsack.test.cpp
    title: verify/algo/dp/zero_one_knapsack.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/dag_algorithms.test.cpp
    title: verify/graph/dag_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/graph_algorithms.test.cpp
    title: verify/graph/graph_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/range_edge_graph.test.cpp
    title: verify/graph/range_edge_graph.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/utilities/dynamic_bitset.test.cpp
    title: verify/utilities/dynamic_bitset.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"utilities/detail/bit_shift.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <cassert>\n#include <cstddef>\n#include <limits>\n#include <type_traits>\n\
    #include <vector>\n\nnamespace m1une {\nnamespace utilities {\nnamespace detail\
    \ {\n\n// Shift packed unsigned words in place. The caller masks the last word.\n\
    // An optional callback observes only newly set bits of an OR shift.\ntemplate\
    \ <bool Merge, class Word, class OnNew = std::nullptr_t>\nvoid shift_left_blocks(std::vector<Word>&\
    \ blocks, int k, OnNew on_new = nullptr) {\n    constexpr int width = std::numeric_limits<Word>::digits;\n\
    \    assert(k >= 0);\n    const std::size_t offset = k / width;\n    const int\
    \ shift = k % width;\n    assert(offset <= blocks.size());\n    // Descending\
    \ writes preserve every source, including when offset == 0.\n    for (std::size_t\
    \ i = blocks.size(); i > offset;) {\n        const std::size_t src = --i - offset;\n\
    \        Word value = blocks[src] << shift;\n        if (shift && src) value |=\
    \ blocks[src - 1] >> (width - shift);\n        if constexpr (Merge) {\n      \
    \      if constexpr (!std::is_same_v<OnNew, std::nullptr_t>) {\n             \
    \   const Word fresh = value & ~blocks[i];\n                if (fresh) on_new(i,\
    \ fresh);\n            }\n            blocks[i] |= value;\n        } else {\n\
    \            blocks[i] = value;\n        }\n    }\n    if constexpr (!Merge) std::fill_n(blocks.begin(),\
    \ offset, Word(0));\n}\n\n}  // namespace detail\n}  // namespace utilities\n\
    }  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_UTILITIES_DETAIL_BIT_SHIFT_HPP\n#define M1UNE_UTILITIES_DETAIL_BIT_SHIFT_HPP\
    \ 1\n\n#include <algorithm>\n#include <cassert>\n#include <cstddef>\n#include\
    \ <limits>\n#include <type_traits>\n#include <vector>\n\nnamespace m1une {\nnamespace\
    \ utilities {\nnamespace detail {\n\n// Shift packed unsigned words in place.\
    \ The caller masks the last word.\n// An optional callback observes only newly\
    \ set bits of an OR shift.\ntemplate <bool Merge, class Word, class OnNew = std::nullptr_t>\n\
    void shift_left_blocks(std::vector<Word>& blocks, int k, OnNew on_new = nullptr)\
    \ {\n    constexpr int width = std::numeric_limits<Word>::digits;\n    assert(k\
    \ >= 0);\n    const std::size_t offset = k / width;\n    const int shift = k %\
    \ width;\n    assert(offset <= blocks.size());\n    // Descending writes preserve\
    \ every source, including when offset == 0.\n    for (std::size_t i = blocks.size();\
    \ i > offset;) {\n        const std::size_t src = --i - offset;\n        Word\
    \ value = blocks[src] << shift;\n        if (shift && src) value |= blocks[src\
    \ - 1] >> (width - shift);\n        if constexpr (Merge) {\n            if constexpr\
    \ (!std::is_same_v<OnNew, std::nullptr_t>) {\n                const Word fresh\
    \ = value & ~blocks[i];\n                if (fresh) on_new(i, fresh);\n      \
    \      }\n            blocks[i] |= value;\n        } else {\n            blocks[i]\
    \ = value;\n        }\n    }\n    if constexpr (!Merge) std::fill_n(blocks.begin(),\
    \ offset, Word(0));\n}\n\n}  // namespace detail\n}  // namespace utilities\n\
    }  // namespace m1une\n\n#endif  // M1UNE_UTILITIES_DETAIL_BIT_SHIFT_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: utilities/detail/bit_shift.hpp
  requiredBy:
  - utilities/dynamic_bitset.hpp
  - graph/directed.hpp
  - graph/all.hpp
  - graph/dag_reachability.hpp
  - graph/dag.hpp
  - algo/all.hpp
  - algo/dp/subset_sum.hpp
  - algo/dp/all.hpp
  - algo/dp/knapsack.hpp
  timestamp: '2026-12-23 16:23:01+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/utilities/dynamic_bitset.test.cpp
  - verify/graph/dag_algorithms.test.cpp
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/graph_algorithms.test.cpp
  - verify/algo/dp/knapsack.test.cpp
  - verify/algo/dp/zero_one_knapsack.test.cpp
  - verify/algo/dp/subset_sum.test.cpp
  - verify/algo/dp/bounded_knapsack.test.cpp
documentation_of: utilities/detail/bit_shift.hpp
layout: document
redirect_from:
- /library/utilities/detail/bit_shift.hpp
- /library/utilities/detail/bit_shift.hpp.html
title: utilities/detail/bit_shift.hpp
---
