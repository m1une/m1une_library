---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: ds/bst/persistent_ordered_multiset.hpp
    title: Persistent Ordered Multiset
  - icon: ':heavy_check_mark:'
    path: ds/bst/persistent_ordered_set.hpp
    title: Persistent Ordered Set
  - icon: ':heavy_check_mark:'
    path: ds/dsu/persistent_dsu.hpp
    title: Persistent DSU
  - icon: ':heavy_check_mark:'
    path: ds/dsu/persistent_potentialized_dsu.hpp
    title: Persistent Potentialized DSU
  - icon: ':heavy_check_mark:'
    path: ds/dynamic_array/persistent_dynamic_array.hpp
    title: Persistent Dynamic Array
  - icon: ':heavy_check_mark:'
    path: ds/dynamic_array/persistent_dynamic_lazy_monoid_array.hpp
    title: Persistent Dynamic Lazy Monoid Array
  - icon: ':heavy_check_mark:'
    path: ds/dynamic_array/persistent_dynamic_monoid_array.hpp
    title: Persistent Dynamic Monoid Array
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/ds/bst/persistent_ordered_multiset.test.cpp
    title: verify/ds/bst/persistent_ordered_multiset.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/bst/persistent_ordered_set.test.cpp
    title: verify/ds/bst/persistent_ordered_set.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/dsu/persistent_dsu.test.cpp
    title: verify/ds/dsu/persistent_dsu.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/dsu/persistent_dsu_library_checker.test.cpp
    title: verify/ds/dsu/persistent_dsu_library_checker.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/dsu/persistent_potentialized_dsu.test.cpp
    title: verify/ds/dsu/persistent_potentialized_dsu.test.cpp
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
    path: verify/ds/persistent_cow.test.cpp
    title: verify/ds/persistent_cow.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/persistent_cow.test.cpp
    title: verify/ds/persistent_cow.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/persistent_release.test.cpp
    title: verify/ds/persistent_release.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/persistent_release.test.cpp
    title: verify/ds/persistent_release.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/persistent_release.test.cpp
    title: verify/ds/persistent_release.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"ds/detail/persistent_binary_node_pool.hpp\"\n\n\n\n#include\
    \ <cassert>\n#include <cstddef>\n#include <limits>\n#include <memory>\n#include\
    \ <optional>\n#include <utility>\n#include <vector>\n\nnamespace m1une {\nnamespace\
    \ ds {\nnamespace detail {\n\n// Node must have integer `l` and `r` members. New\
    \ nodes initially have no\n// owner; discard_unreferenced() removes temporary\
    \ path-copy nodes after the\n// result roots have been retained.\ntemplate <class\
    \ Node, int null_node = -1>\nstruct PersistentBinaryNodePool {\n   private:\n\
    \    // Growing the directory never moves a node. Keep reference counts in\n \
    \   // the same block, and reuse them as free-list links for empty slots.\n  \
    \  static constexpr int block_size = 64;\n    struct Block {\n        std::optional<Node>\
    \ values[block_size];\n        int refs[block_size];\n    };\n    std::vector<std::unique_ptr<Block>>\
    \ _blocks;\n    int _end = null_node == 0 ? 1 : 0;\n    std::vector<int> _unowned;\n\
    \    int _first_free = -1;\n    std::size_t _live_nodes = 0;\n\n    std::optional<Node>&\
    \ slot(int i) const {\n        return _blocks[i / block_size]->values[i % block_size];\n\
    \    }\n\n    int& refs(int i) const {\n        return _blocks[i / block_size]->refs[i\
    \ % block_size];\n    }\n\n    void release_zero(int node) {\n        auto& value\
    \ = slot(node);\n        assert(node != null_node && value.has_value());\n   \
    \     int left = value->l;\n        int right = value->r;\n        value.reset();\n\
    \        refs(node) = _first_free;\n        _first_free = node;\n        --_live_nodes;\n\
    \        if (left != null_node && --refs(left) == 0) release_zero(left);\n   \
    \     if (right != null_node && --refs(right) == 0) release_zero(right);\n   \
    \ }\n\n   public:\n    Node& operator[](int node) {\n        assert(node != null_node\
    \ && slot(node).has_value());\n        return *slot(node);\n    }\n\n    const\
    \ Node& operator[](int node) const {\n        assert(node != null_node && slot(node).has_value());\n\
    \        return *slot(node);\n    }\n\n    template <class... Args>\n    int emplace(Args&&...\
    \ args) {\n        int result = next_index();\n        if (_first_free == -1)\
    \ {\n            assert(_end < std::numeric_limits<int>::max());\n           \
    \ if (std::size_t(result / block_size) == _blocks.size()) {\n                _blocks.push_back(std::make_unique<Block>());\n\
    \            }\n            ++_end;\n        } else {\n            _first_free\
    \ = refs(result);\n        }\n        Node& value = slot(result).emplace(std::forward<Args>(args)...);\n\
    \        refs(result) = 0;\n        // In a postorder build the right child is\
    \ the newest temporary.\n        // Retain in reverse order to keep the pending\
    \ stack proportional to depth.\n        retain(value.r);\n        retain(value.l);\n\
    \        _unowned.push_back(result);\n        ++_live_nodes;\n        return result;\n\
    \    }\n\n    void retain(int node) {\n        if (node == null_node) return;\n\
    \        assert(slot(node).has_value());\n        if (!_unowned.empty() && _unowned.back()\
    \ == node) _unowned.pop_back();\n        ++refs(node);\n    }\n\n    void release(int\
    \ node) {\n        if (node == null_node) return;\n        assert(slot(node).has_value()\
    \ && refs(node) > 0);\n        if (--refs(node) == 0) release_zero(node);\n  \
    \  }\n\n    bool unique(int node) const {\n        return node == null_node ||\
    \ refs(node) == 1;\n    }\n\n    int clone(int node) {\n        assert(node !=\
    \ null_node && slot(node).has_value());\n        return emplace(*slot(node));\n\
    \    }\n\n    // Returns node itself when it has one owner, otherwise an unowned\
    \ clone.\n    // A returned clone becomes owned when a root or parent edge retains\
    \ it.\n    int clone_if_shared(int node) {\n        if (unique(node)) return node;\n\
    \        return clone(node);\n    }\n\n    void replace(int& edge, int node) {\n\
    \        if (edge == node) return;\n        retain(node);\n        int old = edge;\n\
    \        edge = node;\n        release(old);\n    }\n\n    void discard_unreferenced()\
    \ {\n        while (!_unowned.empty()) {\n            int node = _unowned.back();\n\
    \            _unowned.pop_back();\n            if (slot(node).has_value() && refs(node)\
    \ == 0) release_zero(node);\n        }\n    }\n\n    void reserve(std::size_t\
    \ count) {\n        _blocks.reserve((count + block_size - 1) / block_size);\n\
    \    }\n\n    int next_index() const { return _first_free == -1 ? _end : _first_free;\
    \ }\n\n    std::size_t size() const { return _live_nodes; }\n};\n\n}  // namespace\
    \ detail\n}  // namespace ds\n}  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_DS_DETAIL_PERSISTENT_BINARY_NODE_POOL_HPP\n#define M1UNE_DS_DETAIL_PERSISTENT_BINARY_NODE_POOL_HPP\
    \ 1\n\n#include <cassert>\n#include <cstddef>\n#include <limits>\n#include <memory>\n\
    #include <optional>\n#include <utility>\n#include <vector>\n\nnamespace m1une\
    \ {\nnamespace ds {\nnamespace detail {\n\n// Node must have integer `l` and `r`\
    \ members. New nodes initially have no\n// owner; discard_unreferenced() removes\
    \ temporary path-copy nodes after the\n// result roots have been retained.\ntemplate\
    \ <class Node, int null_node = -1>\nstruct PersistentBinaryNodePool {\n   private:\n\
    \    // Growing the directory never moves a node. Keep reference counts in\n \
    \   // the same block, and reuse them as free-list links for empty slots.\n  \
    \  static constexpr int block_size = 64;\n    struct Block {\n        std::optional<Node>\
    \ values[block_size];\n        int refs[block_size];\n    };\n    std::vector<std::unique_ptr<Block>>\
    \ _blocks;\n    int _end = null_node == 0 ? 1 : 0;\n    std::vector<int> _unowned;\n\
    \    int _first_free = -1;\n    std::size_t _live_nodes = 0;\n\n    std::optional<Node>&\
    \ slot(int i) const {\n        return _blocks[i / block_size]->values[i % block_size];\n\
    \    }\n\n    int& refs(int i) const {\n        return _blocks[i / block_size]->refs[i\
    \ % block_size];\n    }\n\n    void release_zero(int node) {\n        auto& value\
    \ = slot(node);\n        assert(node != null_node && value.has_value());\n   \
    \     int left = value->l;\n        int right = value->r;\n        value.reset();\n\
    \        refs(node) = _first_free;\n        _first_free = node;\n        --_live_nodes;\n\
    \        if (left != null_node && --refs(left) == 0) release_zero(left);\n   \
    \     if (right != null_node && --refs(right) == 0) release_zero(right);\n   \
    \ }\n\n   public:\n    Node& operator[](int node) {\n        assert(node != null_node\
    \ && slot(node).has_value());\n        return *slot(node);\n    }\n\n    const\
    \ Node& operator[](int node) const {\n        assert(node != null_node && slot(node).has_value());\n\
    \        return *slot(node);\n    }\n\n    template <class... Args>\n    int emplace(Args&&...\
    \ args) {\n        int result = next_index();\n        if (_first_free == -1)\
    \ {\n            assert(_end < std::numeric_limits<int>::max());\n           \
    \ if (std::size_t(result / block_size) == _blocks.size()) {\n                _blocks.push_back(std::make_unique<Block>());\n\
    \            }\n            ++_end;\n        } else {\n            _first_free\
    \ = refs(result);\n        }\n        Node& value = slot(result).emplace(std::forward<Args>(args)...);\n\
    \        refs(result) = 0;\n        // In a postorder build the right child is\
    \ the newest temporary.\n        // Retain in reverse order to keep the pending\
    \ stack proportional to depth.\n        retain(value.r);\n        retain(value.l);\n\
    \        _unowned.push_back(result);\n        ++_live_nodes;\n        return result;\n\
    \    }\n\n    void retain(int node) {\n        if (node == null_node) return;\n\
    \        assert(slot(node).has_value());\n        if (!_unowned.empty() && _unowned.back()\
    \ == node) _unowned.pop_back();\n        ++refs(node);\n    }\n\n    void release(int\
    \ node) {\n        if (node == null_node) return;\n        assert(slot(node).has_value()\
    \ && refs(node) > 0);\n        if (--refs(node) == 0) release_zero(node);\n  \
    \  }\n\n    bool unique(int node) const {\n        return node == null_node ||\
    \ refs(node) == 1;\n    }\n\n    int clone(int node) {\n        assert(node !=\
    \ null_node && slot(node).has_value());\n        return emplace(*slot(node));\n\
    \    }\n\n    // Returns node itself when it has one owner, otherwise an unowned\
    \ clone.\n    // A returned clone becomes owned when a root or parent edge retains\
    \ it.\n    int clone_if_shared(int node) {\n        if (unique(node)) return node;\n\
    \        return clone(node);\n    }\n\n    void replace(int& edge, int node) {\n\
    \        if (edge == node) return;\n        retain(node);\n        int old = edge;\n\
    \        edge = node;\n        release(old);\n    }\n\n    void discard_unreferenced()\
    \ {\n        while (!_unowned.empty()) {\n            int node = _unowned.back();\n\
    \            _unowned.pop_back();\n            if (slot(node).has_value() && refs(node)\
    \ == 0) release_zero(node);\n        }\n    }\n\n    void reserve(std::size_t\
    \ count) {\n        _blocks.reserve((count + block_size - 1) / block_size);\n\
    \    }\n\n    int next_index() const { return _first_free == -1 ? _end : _first_free;\
    \ }\n\n    std::size_t size() const { return _live_nodes; }\n};\n\n}  // namespace\
    \ detail\n}  // namespace ds\n}  // namespace m1une\n\n#endif  // M1UNE_DS_DETAIL_PERSISTENT_BINARY_NODE_POOL_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: ds/detail/persistent_binary_node_pool.hpp
  requiredBy:
  - ds/bst/persistent_ordered_set.hpp
  - ds/bst/persistent_ordered_multiset.hpp
  - ds/dsu/persistent_dsu.hpp
  - ds/dsu/persistent_potentialized_dsu.hpp
  - ds/dynamic_array/persistent_dynamic_array.hpp
  - ds/dynamic_array/persistent_dynamic_monoid_array.hpp
  - ds/dynamic_array/persistent_dynamic_lazy_monoid_array.hpp
  timestamp: '2026-12-20 19:03:22+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/bst/persistent_ordered_set.test.cpp
  - verify/ds/bst/persistent_ordered_multiset.test.cpp
  - verify/ds/dsu/persistent_potentialized_dsu.test.cpp
  - verify/ds/dsu/persistent_dsu_library_checker.test.cpp
  - verify/ds/dsu/persistent_dsu.test.cpp
  - verify/ds/dynamic_array/persistent_dynamic_array.test.cpp
  - verify/ds/dynamic_array/persistent_dynamic_lazy_monoid_array.test.cpp
  - verify/ds/dynamic_array/persistent_dynamic_monoid_array.test.cpp
  - verify/ds/dynamic_array/persistent_dynamic_lazy_monoid_array_range_linear.test.cpp
  - verify/ds/persistent_release.test.cpp
  - verify/ds/persistent_release.test.cpp
  - verify/ds/persistent_release.test.cpp
  - verify/ds/persistent_cow.test.cpp
  - verify/ds/persistent_cow.test.cpp
  - verify/ds/persistent_cow.test.cpp
documentation_of: ds/detail/persistent_binary_node_pool.hpp
layout: document
redirect_from:
- /library/ds/detail/persistent_binary_node_pool.hpp
- /library/ds/detail/persistent_binary_node_pool.hpp.html
title: ds/detail/persistent_binary_node_pool.hpp
---
