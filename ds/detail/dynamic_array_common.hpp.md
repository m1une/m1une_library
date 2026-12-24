---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: ds/dynamic_array/dynamic_array.hpp
    title: Dynamic Array
  - icon: ':heavy_check_mark:'
    path: ds/dynamic_array/dynamic_lazy_monoid_array.hpp
    title: Dynamic Lazy Monoid Array
  - icon: ':heavy_check_mark:'
    path: ds/dynamic_array/dynamic_monoid_array.hpp
    title: Dynamic Monoid Array
  - icon: ':heavy_check_mark:'
    path: ds/dynamic_array/persistent_dynamic_array.hpp
    title: Persistent Dynamic Array
  - icon: ':heavy_check_mark:'
    path: ds/dynamic_array/persistent_dynamic_lazy_monoid_array.hpp
    title: Persistent Dynamic Lazy Monoid Array
  - icon: ':heavy_check_mark:'
    path: ds/dynamic_array/persistent_dynamic_monoid_array.hpp
    title: Persistent Dynamic Monoid Array
  - icon: ':heavy_check_mark:'
    path: ds/dynamic_array/rollback_dynamic_array.hpp
    title: Rollback Dynamic Array
  - icon: ':heavy_check_mark:'
    path: ds/dynamic_array/rollback_dynamic_lazy_monoid_array.hpp
    title: Rollback Dynamic Lazy Monoid Array
  - icon: ':heavy_check_mark:'
    path: ds/dynamic_array/rollback_dynamic_monoid_array.hpp
    title: Rollback Dynamic Monoid Array
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/ds/dynamic_array/dynamic_array.test.cpp
    title: verify/ds/dynamic_array/dynamic_array.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/dynamic_array/dynamic_lazy_monoid_array.test.cpp
    title: verify/ds/dynamic_array/dynamic_lazy_monoid_array.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/dynamic_array/dynamic_lazy_monoid_array_range_linear.test.cpp
    title: verify/ds/dynamic_array/dynamic_lazy_monoid_array_range_linear.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/dynamic_array/dynamic_monoid_array.test.cpp
    title: verify/ds/dynamic_array/dynamic_monoid_array.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/dynamic_array/persistent_dynamic_array.test.cpp
    title: verify/ds/dynamic_array/persistent_dynamic_array.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/dynamic_array/persistent_dynamic_lazy_monoid_array.test.cpp
    title: verify/ds/dynamic_array/persistent_dynamic_lazy_monoid_array.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/dynamic_array/persistent_dynamic_lazy_monoid_array_range_linear.test.cpp
    title: verify/ds/dynamic_array/persistent_dynamic_lazy_monoid_array_range_linear.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/dynamic_array/persistent_dynamic_monoid_array.test.cpp
    title: verify/ds/dynamic_array/persistent_dynamic_monoid_array.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/persistent_cow.test.cpp
    title: verify/ds/persistent_cow.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/persistent_release.test.cpp
    title: verify/ds/persistent_release.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/rollback_counterparts.test.cpp
    title: verify/ds/rollback_counterparts.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"ds/detail/dynamic_array_common.hpp\"\n\n\n\n#include <cassert>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <type_traits>\n\
    #include <utility>\n#include <vector>\n\nnamespace m1une {\nnamespace ds {\nnamespace\
    \ detail {\n\ntemplate <class M>\ninline constexpr bool array_commutative = []\
    \ {\n    if constexpr (requires { M::commutative; }) return bool(M::commutative);\n\
    \    else return false;\n}();\n\nstruct EmptyArrayProduct {};\n\ntemplate <class\
    \ M>\nusing ArrayReverseProduct = std::conditional_t<array_commutative<M>, EmptyArrayProduct,\
    \ typename M::value_type>;\n\ntemplate <class M>\nArrayReverseProduct<M> array_reverse_product(const\
    \ typename M::value_type& value) {\n    if constexpr (array_commutative<M>) return\
    \ {};\n    else return value;\n}\n\n// Sample a fresh rank for each join. Reusing\
    \ fixed priorities would turn\n// repeated concatenation of the same sequence\
    \ into a chain.\ninline int array_random_rank(std::uint32_t& state, int size)\
    \ {\n    state ^= state << 13;\n    state ^= state >> 17;\n    state ^= state\
    \ << 5;\n    return int((std::uint64_t(state) * size) >> 32);\n}\n\n// An erased\
    \ range is a detached tree. Reclaim one node per allocation\n// without walking\
    \ the entire range at erase time. Zero is the sentinel.\ntemplate <class Node>\n\
    class DynamicArrayPool {\n    std::vector<Node> nodes;\n    int free_head = 0;\n\
    \n   public:\n    DynamicArrayPool() : nodes(1) {}\n\n    Node& operator[](int\
    \ t) { return nodes[t]; }\n    const Node& operator[](int t) const { return nodes[t];\
    \ }\n\n    // Keep some growth room after a bulk build. Otherwise inserting even\n\
    \    // one element can move the whole tree and briefly keep two copies alive.\n\
    \    void reserve(std::size_t n) {\n        std::size_t extra = n / 8;\n     \
    \   if (n <= nodes.max_size() && extra <= nodes.max_size() - n) n += extra;\n\
    \        nodes.reserve(n);\n    }\n\n    void clear() {\n        nodes.clear();\n\
    \        nodes.emplace_back();\n        free_head = 0;\n    }\n\n    void recycle(int\
    \ root) {\n        if (!root) return;\n        // Only detached roots use the\
    \ count field as a free-list link.\n        nodes[root].count = free_head;\n \
    \       free_head = root;\n    }\n\n    int add(Node node) {\n        if (!free_head)\
    \ {\n            assert(nodes.size() < std::size_t(std::numeric_limits<int>::max()));\n\
    \            nodes.push_back(std::move(node));\n            return int(nodes.size())\
    \ - 1;\n        }\n        int t = free_head;\n        free_head = nodes[t].count;\n\
    \        recycle(nodes[t].l);\n        recycle(nodes[t].r);\n        nodes[t]\
    \ = std::move(node);\n        return t;\n    }\n};\n\n}  // namespace detail\n\
    }  // namespace ds\n}  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_DS_DETAIL_DYNAMIC_ARRAY_COMMON_HPP\n#define M1UNE_DS_DETAIL_DYNAMIC_ARRAY_COMMON_HPP\
    \ 1\n\n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <type_traits>\n#include <utility>\n#include <vector>\n\nnamespace m1une\
    \ {\nnamespace ds {\nnamespace detail {\n\ntemplate <class M>\ninline constexpr\
    \ bool array_commutative = [] {\n    if constexpr (requires { M::commutative;\
    \ }) return bool(M::commutative);\n    else return false;\n}();\n\nstruct EmptyArrayProduct\
    \ {};\n\ntemplate <class M>\nusing ArrayReverseProduct = std::conditional_t<array_commutative<M>,\
    \ EmptyArrayProduct, typename M::value_type>;\n\ntemplate <class M>\nArrayReverseProduct<M>\
    \ array_reverse_product(const typename M::value_type& value) {\n    if constexpr\
    \ (array_commutative<M>) return {};\n    else return value;\n}\n\n// Sample a\
    \ fresh rank for each join. Reusing fixed priorities would turn\n// repeated concatenation\
    \ of the same sequence into a chain.\ninline int array_random_rank(std::uint32_t&\
    \ state, int size) {\n    state ^= state << 13;\n    state ^= state >> 17;\n \
    \   state ^= state << 5;\n    return int((std::uint64_t(state) * size) >> 32);\n\
    }\n\n// An erased range is a detached tree. Reclaim one node per allocation\n\
    // without walking the entire range at erase time. Zero is the sentinel.\ntemplate\
    \ <class Node>\nclass DynamicArrayPool {\n    std::vector<Node> nodes;\n    int\
    \ free_head = 0;\n\n   public:\n    DynamicArrayPool() : nodes(1) {}\n\n    Node&\
    \ operator[](int t) { return nodes[t]; }\n    const Node& operator[](int t) const\
    \ { return nodes[t]; }\n\n    // Keep some growth room after a bulk build. Otherwise\
    \ inserting even\n    // one element can move the whole tree and briefly keep\
    \ two copies alive.\n    void reserve(std::size_t n) {\n        std::size_t extra\
    \ = n / 8;\n        if (n <= nodes.max_size() && extra <= nodes.max_size() - n)\
    \ n += extra;\n        nodes.reserve(n);\n    }\n\n    void clear() {\n      \
    \  nodes.clear();\n        nodes.emplace_back();\n        free_head = 0;\n   \
    \ }\n\n    void recycle(int root) {\n        if (!root) return;\n        // Only\
    \ detached roots use the count field as a free-list link.\n        nodes[root].count\
    \ = free_head;\n        free_head = root;\n    }\n\n    int add(Node node) {\n\
    \        if (!free_head) {\n            assert(nodes.size() < std::size_t(std::numeric_limits<int>::max()));\n\
    \            nodes.push_back(std::move(node));\n            return int(nodes.size())\
    \ - 1;\n        }\n        int t = free_head;\n        free_head = nodes[t].count;\n\
    \        recycle(nodes[t].l);\n        recycle(nodes[t].r);\n        nodes[t]\
    \ = std::move(node);\n        return t;\n    }\n};\n\n}  // namespace detail\n\
    }  // namespace ds\n}  // namespace m1une\n\n#endif  // M1UNE_DS_DETAIL_DYNAMIC_ARRAY_COMMON_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: ds/detail/dynamic_array_common.hpp
  requiredBy:
  - ds/dynamic_array/persistent_dynamic_array.hpp
  - ds/dynamic_array/rollback_dynamic_array.hpp
  - ds/dynamic_array/persistent_dynamic_monoid_array.hpp
  - ds/dynamic_array/dynamic_monoid_array.hpp
  - ds/dynamic_array/persistent_dynamic_lazy_monoid_array.hpp
  - ds/dynamic_array/rollback_dynamic_monoid_array.hpp
  - ds/dynamic_array/dynamic_array.hpp
  - ds/dynamic_array/dynamic_lazy_monoid_array.hpp
  - ds/dynamic_array/rollback_dynamic_lazy_monoid_array.hpp
  timestamp: '2026-12-20 19:03:22+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/rollback_counterparts.test.cpp
  - verify/ds/dynamic_array/dynamic_array.test.cpp
  - verify/ds/dynamic_array/persistent_dynamic_array.test.cpp
  - verify/ds/dynamic_array/persistent_dynamic_lazy_monoid_array.test.cpp
  - verify/ds/dynamic_array/dynamic_monoid_array.test.cpp
  - verify/ds/dynamic_array/dynamic_lazy_monoid_array.test.cpp
  - verify/ds/dynamic_array/dynamic_lazy_monoid_array_range_linear.test.cpp
  - verify/ds/dynamic_array/persistent_dynamic_monoid_array.test.cpp
  - verify/ds/dynamic_array/persistent_dynamic_lazy_monoid_array_range_linear.test.cpp
  - verify/ds/persistent_release.test.cpp
  - verify/ds/persistent_cow.test.cpp
documentation_of: ds/detail/dynamic_array_common.hpp
layout: document
redirect_from:
- /library/ds/detail/dynamic_array_common.hpp
- /library/ds/detail/dynamic_array_common.hpp.html
title: ds/detail/dynamic_array_common.hpp
---
