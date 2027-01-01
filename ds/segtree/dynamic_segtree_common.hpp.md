---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/library.cpp
    title: benchmarks/library.cpp
  - icon: ':warning:'
    path: benchmarks/library.cpp
    title: benchmarks/library.cpp
  - icon: ':heavy_check_mark:'
    path: ds/binary_trie/persistent_binary_trie.hpp
    title: Persistent Binary Trie
  - icon: ':heavy_check_mark:'
    path: ds/detail/persistent_point_index.hpp
    title: ds/detail/persistent_point_index.hpp
  - icon: ':heavy_check_mark:'
    path: ds/range_query/static_range_mex.hpp
    title: Static Range Mex
  - icon: ':heavy_check_mark:'
    path: ds/segtree/dynamic_dual_segtree.hpp
    title: Dynamic Dual Segment Tree
  - icon: ':heavy_check_mark:'
    path: ds/segtree/dynamic_lazy_segtree.hpp
    title: Dynamic Lazy Segment Tree
  - icon: ':heavy_check_mark:'
    path: ds/segtree/dynamic_segtree.hpp
    title: Dynamic Segment Tree
  - icon: ':heavy_check_mark:'
    path: ds/segtree/persistent_dynamic_dual_segtree.hpp
    title: Persistent Dynamic Dual Segment Tree
  - icon: ':heavy_check_mark:'
    path: ds/segtree/persistent_dynamic_lazy_segtree.hpp
    title: Persistent Dynamic Lazy Segment Tree
  - icon: ':heavy_check_mark:'
    path: ds/segtree/persistent_dynamic_segtree.hpp
    title: Persistent Dynamic Segment Tree
  - icon: ':heavy_check_mark:'
    path: ds/segtree/persistent_frequency_segtree.hpp
    title: Persistent Frequency Segment Tree
  - icon: ':heavy_check_mark:'
    path: ds/segtree/rollback_dynamic_dual_segtree.hpp
    title: Rollback Dynamic Dual Segment Tree
  - icon: ':heavy_check_mark:'
    path: ds/segtree/rollback_dynamic_lazy_segtree.hpp
    title: Rollback Dynamic Lazy Segment Tree
  - icon: ':heavy_check_mark:'
    path: ds/segtree/rollback_dynamic_segtree.hpp
    title: Rollback Dynamic Segment Tree
  - icon: ':heavy_check_mark:'
    path: graph/all.hpp
    title: Graph All
  - icon: ':heavy_check_mark:'
    path: graph/tree/all.hpp
    title: Tree All
  - icon: ':heavy_check_mark:'
    path: graph/tree/path_order_statistics.hpp
    title: Tree Path Order Statistics
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/ds/binary_trie/persistent_binary_trie.test.cpp
    title: verify/ds/binary_trie/persistent_binary_trie.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/binary_trie/persistent_binary_trie_range_kth.test.cpp
    title: verify/ds/binary_trie/persistent_binary_trie_range_kth.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/persistent_cow.test.cpp
    title: verify/ds/persistent_cow.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/range_query/static_range_mex.test.cpp
    title: verify/ds/range_query/static_range_mex.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/rollback_counterparts.test.cpp
    title: verify/ds/rollback_counterparts.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/segtree/dynamic_dual_segtree.test.cpp
    title: verify/ds/segtree/dynamic_dual_segtree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/segtree/dynamic_lazy_segtree.test.cpp
    title: verify/ds/segtree/dynamic_lazy_segtree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/segtree/dynamic_segtree.test.cpp
    title: verify/ds/segtree/dynamic_segtree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/segtree/persistent_dynamic_dual_segtree.test.cpp
    title: verify/ds/segtree/persistent_dynamic_dual_segtree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/segtree/persistent_dynamic_lazy_segtree.test.cpp
    title: verify/ds/segtree/persistent_dynamic_lazy_segtree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/segtree/persistent_dynamic_segtree.test.cpp
    title: verify/ds/segtree/persistent_dynamic_segtree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/segtree/persistent_frequency_segtree.test.cpp
    title: verify/ds/segtree/persistent_frequency_segtree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/segtree/point_set_range_composite_large_array.test.cpp
    title: verify/ds/segtree/point_set_range_composite_large_array.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/graph_algorithms.test.cpp
    title: verify/graph/graph_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/range_edge_graph.test.cpp
    title: verify/graph/range_edge_graph.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/path_order_statistics.test.cpp
    title: verify/graph/tree/path_order_statistics.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/tree_algorithms.test.cpp
    title: verify/graph/tree/tree_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/monoid/commutative_flags.test.cpp
    title: verify/monoid/commutative_flags.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"ds/segtree/dynamic_segtree_common.hpp\"\n\n\n\n#include\
    \ <algorithm>\n#include <bit>\n#include <cassert>\n#include <cstddef>\n#include\
    \ <concepts>\n#include <limits>\n#include <numeric>\n#include <type_traits>\n\
    #include <utility>\n#include <vector>\n\nnamespace m1une {\nnamespace ds {\nnamespace\
    \ detail {\n\n// Keep integer node ids while growing without copying the whole\
    \ tree.\n// The first block grows on demand so even tiny trees stay inexpensive.\n\
    template <class Node>\nclass DynamicNodeStorage {\n    static constexpr std::size_t\
    \ block_size =\n        std::max<std::size_t>(1, std::bit_floor(128 * 1024 / sizeof(Node)));\n\
    \    std::vector<std::vector<Node>> blocks;\n    std::size_t count = 0;\n\n  \
    \ public:\n    std::size_t size() const { return count; }\n\n    Node& operator[](std::size_t\
    \ id) {\n        return blocks[id / block_size][id % block_size];\n    }\n\n \
    \   const Node& operator[](std::size_t id) const {\n        return blocks[id /\
    \ block_size][id % block_size];\n    }\n\n    template <class... Args>\n    void\
    \ emplace_back(Args&&... args) {\n        std::size_t i = count / block_size;\n\
    \        if (i == blocks.size()) {\n            blocks.emplace_back();\n     \
    \       if (i) blocks.back().reserve(block_size);\n        }\n        blocks[i].emplace_back(std::forward<Args>(args)...);\n\
    \        ++count;\n    }\n\n    void reserve(std::size_t n) {\n        if (n <=\
    \ count) return;\n        std::size_t total = 1 + (n - 1) / block_size;\n    \
    \    if (blocks.size() < total) blocks.resize(total);\n        for (std::size_t\
    \ i = count / block_size; i < total; ++i) {\n            blocks[i].reserve(i ==\
    \ 0 && n < block_size ? n : block_size);\n        }\n    }\n\n    // Keep the\
    \ sentinel at index zero and reuse allocated blocks.\n    void clear_nodes() {\n\
    \        for (std::size_t i = (count - 1) / block_size; i > 0; --i) blocks[i].clear();\n\
    \        blocks[0].erase(blocks[0].begin() + 1, blocks[0].end());\n        count\
    \ = 1;\n    }\n};\n\ntemplate <std::integral Index>\nusing dynamic_size_type =\
    \ std::make_unsigned_t<Index>;\n\ntemplate <std::integral Index>\nconstexpr dynamic_size_type<Index>\
    \ dynamic_distance(Index left, Index right) {\n    return static_cast<dynamic_size_type<Index>>(right)\
    \ - static_cast<dynamic_size_type<Index>>(left);\n}\n\ntemplate <class Monoid,\
    \ class Size>\ntypename Monoid::value_type monoid_repeat(typename Monoid::value_type\
    \ value, Size count) {\n    typename Monoid::value_type result = Monoid::id();\n\
    \    while (count != 0) {\n        if (count & 1) result = Monoid::op(result,\
    \ value);\n        count >>= 1;\n        if (count != 0) value = Monoid::op(value,\
    \ value);\n    }\n    return result;\n}\n\ntemplate <class ActedMonoid>\ntypename\
    \ ActedMonoid::value_type dynamic_mapping(\n    const typename ActedMonoid::operator_type&\
    \ f,\n    const typename ActedMonoid::value_type& value\n) {\n    using F = typename\
    \ ActedMonoid::operator_type;\n    using T = typename ActedMonoid::value_type;\n\
    \    if constexpr (requires(F g, T x, long long ord) { ActedMonoid::mapping(g,\
    \ x, ord); }) {\n        return ActedMonoid::mapping(f, value, 0);\n    } else\
    \ {\n        return ActedMonoid::mapping(f, value);\n    }\n}\n\ntemplate <class\
    \ ActedMonoid, class Size>\ntypename ActedMonoid::operator_type dynamic_shift(\n\
    \    const typename ActedMonoid::operator_type& f,\n    Size offset\n) {\n   \
    \ using F = typename ActedMonoid::operator_type;\n    if constexpr (requires(F\
    \ g, long long ord) { ActedMonoid::op_shift(g, ord); }) {\n        assert(offset\
    \ <= static_cast<Size>(std::numeric_limits<long long>::max()));\n        return\
    \ ActedMonoid::op_shift(f, static_cast<long long>(offset));\n    } else {\n  \
    \      return f;\n    }\n}\n\ntemplate <class Monoid, std::integral Index>\nclass\
    \ UniformMonoidDomain {\n   public:\n    using T = typename Monoid::value_type;\n\
    \    using size_type = dynamic_size_type<Index>;\n\n   private:\n    struct Level\
    \ {\n        size_type small_length;\n        T small_value;\n        T large_value;\n\
    \    };\n\n    Index _left;\n    Index _right;\n    T _initial_value;\n    std::vector<Level>\
    \ _levels;\n\n   public:\n    UniformMonoidDomain(Index left, Index right, T initial_value)\n\
    \        : _left(left), _right(right), _initial_value(std::move(initial_value))\
    \ {\n        assert(left <= right);\n        size_type n = size();\n        constexpr\
    \ int digits = std::numeric_limits<size_type>::digits;\n        _levels.reserve(digits\
    \ + 1);\n        for (int depth = 0; depth <= digits; depth++) {\n           \
    \ size_type small = depth == digits ? 0 : n >> depth;\n            size_type large\
    \ = small;\n            if (depth != 0) {\n                bool has_remainder;\n\
    \                if (depth == digits) {\n                    has_remainder = n\
    \ != 0;\n                } else {\n                    size_type mask = (size_type(1)\
    \ << depth) - 1;\n                    has_remainder = (n & mask) != 0;\n     \
    \           }\n                if (has_remainder) large++;\n            }\n  \
    \          _levels.push_back(Level{\n                small,\n                monoid_repeat<Monoid>(_initial_value,\
    \ small),\n                monoid_repeat<Monoid>(_initial_value, large),\n   \
    \         });\n        }\n    }\n\n    Index left_bound() const {\n        return\
    \ _left;\n    }\n\n    Index right_bound() const {\n        return _right;\n \
    \   }\n\n    size_type size() const {\n        return dynamic_distance(_left,\
    \ _right);\n    }\n\n    bool empty() const {\n        return _left == _right;\n\
    \    }\n\n    const T& initial_value() const {\n        return _initial_value;\n\
    \    }\n\n    const T& default_product(int depth, Index left, Index right) const\
    \ {\n        assert(0 <= depth && depth < int(_levels.size()));\n        const\
    \ Level& level = _levels[depth];\n        size_type length = dynamic_distance(left,\
    \ right);\n        if (length == level.small_length) return level.small_value;\n\
    \        assert(length == level.small_length + 1);\n        return level.large_value;\n\
    \    }\n};\n\n}  // namespace detail\n}  // namespace ds\n}  // namespace m1une\n\
    \n\n"
  code: "#ifndef M1UNE_DYNAMIC_SEGTREE_COMMON_HPP\n#define M1UNE_DYNAMIC_SEGTREE_COMMON_HPP\
    \ 1\n\n#include <algorithm>\n#include <bit>\n#include <cassert>\n#include <cstddef>\n\
    #include <concepts>\n#include <limits>\n#include <numeric>\n#include <type_traits>\n\
    #include <utility>\n#include <vector>\n\nnamespace m1une {\nnamespace ds {\nnamespace\
    \ detail {\n\n// Keep integer node ids while growing without copying the whole\
    \ tree.\n// The first block grows on demand so even tiny trees stay inexpensive.\n\
    template <class Node>\nclass DynamicNodeStorage {\n    static constexpr std::size_t\
    \ block_size =\n        std::max<std::size_t>(1, std::bit_floor(128 * 1024 / sizeof(Node)));\n\
    \    std::vector<std::vector<Node>> blocks;\n    std::size_t count = 0;\n\n  \
    \ public:\n    std::size_t size() const { return count; }\n\n    Node& operator[](std::size_t\
    \ id) {\n        return blocks[id / block_size][id % block_size];\n    }\n\n \
    \   const Node& operator[](std::size_t id) const {\n        return blocks[id /\
    \ block_size][id % block_size];\n    }\n\n    template <class... Args>\n    void\
    \ emplace_back(Args&&... args) {\n        std::size_t i = count / block_size;\n\
    \        if (i == blocks.size()) {\n            blocks.emplace_back();\n     \
    \       if (i) blocks.back().reserve(block_size);\n        }\n        blocks[i].emplace_back(std::forward<Args>(args)...);\n\
    \        ++count;\n    }\n\n    void reserve(std::size_t n) {\n        if (n <=\
    \ count) return;\n        std::size_t total = 1 + (n - 1) / block_size;\n    \
    \    if (blocks.size() < total) blocks.resize(total);\n        for (std::size_t\
    \ i = count / block_size; i < total; ++i) {\n            blocks[i].reserve(i ==\
    \ 0 && n < block_size ? n : block_size);\n        }\n    }\n\n    // Keep the\
    \ sentinel at index zero and reuse allocated blocks.\n    void clear_nodes() {\n\
    \        for (std::size_t i = (count - 1) / block_size; i > 0; --i) blocks[i].clear();\n\
    \        blocks[0].erase(blocks[0].begin() + 1, blocks[0].end());\n        count\
    \ = 1;\n    }\n};\n\ntemplate <std::integral Index>\nusing dynamic_size_type =\
    \ std::make_unsigned_t<Index>;\n\ntemplate <std::integral Index>\nconstexpr dynamic_size_type<Index>\
    \ dynamic_distance(Index left, Index right) {\n    return static_cast<dynamic_size_type<Index>>(right)\
    \ - static_cast<dynamic_size_type<Index>>(left);\n}\n\ntemplate <class Monoid,\
    \ class Size>\ntypename Monoid::value_type monoid_repeat(typename Monoid::value_type\
    \ value, Size count) {\n    typename Monoid::value_type result = Monoid::id();\n\
    \    while (count != 0) {\n        if (count & 1) result = Monoid::op(result,\
    \ value);\n        count >>= 1;\n        if (count != 0) value = Monoid::op(value,\
    \ value);\n    }\n    return result;\n}\n\ntemplate <class ActedMonoid>\ntypename\
    \ ActedMonoid::value_type dynamic_mapping(\n    const typename ActedMonoid::operator_type&\
    \ f,\n    const typename ActedMonoid::value_type& value\n) {\n    using F = typename\
    \ ActedMonoid::operator_type;\n    using T = typename ActedMonoid::value_type;\n\
    \    if constexpr (requires(F g, T x, long long ord) { ActedMonoid::mapping(g,\
    \ x, ord); }) {\n        return ActedMonoid::mapping(f, value, 0);\n    } else\
    \ {\n        return ActedMonoid::mapping(f, value);\n    }\n}\n\ntemplate <class\
    \ ActedMonoid, class Size>\ntypename ActedMonoid::operator_type dynamic_shift(\n\
    \    const typename ActedMonoid::operator_type& f,\n    Size offset\n) {\n   \
    \ using F = typename ActedMonoid::operator_type;\n    if constexpr (requires(F\
    \ g, long long ord) { ActedMonoid::op_shift(g, ord); }) {\n        assert(offset\
    \ <= static_cast<Size>(std::numeric_limits<long long>::max()));\n        return\
    \ ActedMonoid::op_shift(f, static_cast<long long>(offset));\n    } else {\n  \
    \      return f;\n    }\n}\n\ntemplate <class Monoid, std::integral Index>\nclass\
    \ UniformMonoidDomain {\n   public:\n    using T = typename Monoid::value_type;\n\
    \    using size_type = dynamic_size_type<Index>;\n\n   private:\n    struct Level\
    \ {\n        size_type small_length;\n        T small_value;\n        T large_value;\n\
    \    };\n\n    Index _left;\n    Index _right;\n    T _initial_value;\n    std::vector<Level>\
    \ _levels;\n\n   public:\n    UniformMonoidDomain(Index left, Index right, T initial_value)\n\
    \        : _left(left), _right(right), _initial_value(std::move(initial_value))\
    \ {\n        assert(left <= right);\n        size_type n = size();\n        constexpr\
    \ int digits = std::numeric_limits<size_type>::digits;\n        _levels.reserve(digits\
    \ + 1);\n        for (int depth = 0; depth <= digits; depth++) {\n           \
    \ size_type small = depth == digits ? 0 : n >> depth;\n            size_type large\
    \ = small;\n            if (depth != 0) {\n                bool has_remainder;\n\
    \                if (depth == digits) {\n                    has_remainder = n\
    \ != 0;\n                } else {\n                    size_type mask = (size_type(1)\
    \ << depth) - 1;\n                    has_remainder = (n & mask) != 0;\n     \
    \           }\n                if (has_remainder) large++;\n            }\n  \
    \          _levels.push_back(Level{\n                small,\n                monoid_repeat<Monoid>(_initial_value,\
    \ small),\n                monoid_repeat<Monoid>(_initial_value, large),\n   \
    \         });\n        }\n    }\n\n    Index left_bound() const {\n        return\
    \ _left;\n    }\n\n    Index right_bound() const {\n        return _right;\n \
    \   }\n\n    size_type size() const {\n        return dynamic_distance(_left,\
    \ _right);\n    }\n\n    bool empty() const {\n        return _left == _right;\n\
    \    }\n\n    const T& initial_value() const {\n        return _initial_value;\n\
    \    }\n\n    const T& default_product(int depth, Index left, Index right) const\
    \ {\n        assert(0 <= depth && depth < int(_levels.size()));\n        const\
    \ Level& level = _levels[depth];\n        size_type length = dynamic_distance(left,\
    \ right);\n        if (length == level.small_length) return level.small_value;\n\
    \        assert(length == level.small_length + 1);\n        return level.large_value;\n\
    \    }\n};\n\n}  // namespace detail\n}  // namespace ds\n}  // namespace m1une\n\
    \n#endif  // M1UNE_DYNAMIC_SEGTREE_COMMON_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: ds/segtree/dynamic_segtree_common.hpp
  requiredBy:
  - graph/tree/path_order_statistics.hpp
  - graph/tree/all.hpp
  - graph/all.hpp
  - benchmarks/library.cpp
  - benchmarks/library.cpp
  - ds/detail/persistent_point_index.hpp
  - ds/binary_trie/persistent_binary_trie.hpp
  - ds/segtree/persistent_frequency_segtree.hpp
  - ds/segtree/rollback_dynamic_lazy_segtree.hpp
  - ds/segtree/rollback_dynamic_segtree.hpp
  - ds/segtree/persistent_dynamic_segtree.hpp
  - ds/segtree/dynamic_lazy_segtree.hpp
  - ds/segtree/dynamic_segtree.hpp
  - ds/segtree/rollback_dynamic_dual_segtree.hpp
  - ds/segtree/dynamic_dual_segtree.hpp
  - ds/segtree/persistent_dynamic_dual_segtree.hpp
  - ds/segtree/persistent_dynamic_lazy_segtree.hpp
  - ds/range_query/static_range_mex.hpp
  timestamp: '2026-12-20 18:06:21+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/monoid/commutative_flags.test.cpp
  - verify/graph/tree/path_order_statistics.test.cpp
  - verify/graph/tree/tree_algorithms.test.cpp
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/graph_algorithms.test.cpp
  - verify/ds/persistent_cow.test.cpp
  - verify/ds/binary_trie/persistent_binary_trie_range_kth.test.cpp
  - verify/ds/binary_trie/persistent_binary_trie.test.cpp
  - verify/ds/rollback_counterparts.test.cpp
  - verify/ds/segtree/dynamic_lazy_segtree.test.cpp
  - verify/ds/segtree/persistent_dynamic_segtree.test.cpp
  - verify/ds/segtree/persistent_dynamic_lazy_segtree.test.cpp
  - verify/ds/segtree/point_set_range_composite_large_array.test.cpp
  - verify/ds/segtree/dynamic_segtree.test.cpp
  - verify/ds/segtree/dynamic_dual_segtree.test.cpp
  - verify/ds/segtree/persistent_frequency_segtree.test.cpp
  - verify/ds/segtree/persistent_dynamic_dual_segtree.test.cpp
  - verify/ds/range_query/static_range_mex.test.cpp
documentation_of: ds/segtree/dynamic_segtree_common.hpp
layout: document
redirect_from:
- /library/ds/segtree/dynamic_segtree_common.hpp
- /library/ds/segtree/dynamic_segtree_common.hpp.html
title: ds/segtree/dynamic_segtree_common.hpp
---
