---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/ds/binary_trie/binary_trie.test.cpp
    title: verify/ds/binary_trie/binary_trie.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"ds/binary_trie/binary_trie.hpp\"\n\n\n\n#include <cassert>\n\
    #include <cstdint>\n#include <initializer_list>\n#include <limits>\n#include <type_traits>\n\
    #include <vector>\n\nnamespace m1une {\nnamespace ds {\n\ntemplate <typename UInt\
    \ = std::uint32_t,\n          int BitWidth = std::numeric_limits<UInt>::digits,\n\
    \          bool ReuseNodes = true>\nstruct BinaryTrie {\n    static_assert(std::is_integral_v<UInt>);\n\
    \    static_assert(std::is_unsigned_v<UInt>);\n    static_assert(!std::is_same_v<UInt,\
    \ bool>);\n    static_assert(0 < BitWidth);\n    static_assert(BitWidth <= std::numeric_limits<UInt>::digits);\n\
    \n    using node_id = int;\n    static constexpr node_id null_node = -1;\n\n \
    \   struct Node {\n        node_id child[2];\n        int count;\n\n        Node()\
    \ : child{null_node, null_node}, count(0) {}\n    };\n\n   private:\n    std::vector<Node>\
    \ nodes;\n    UInt lazy_xor;\n    node_id free_head = null_node;\n\n    static\
    \ constexpr int bit(UInt value, int position) {\n        return int((value >>\
    \ position) & UInt(1));\n    }\n\n    static constexpr UInt value_mask() {\n \
    \       if constexpr (BitWidth == std::numeric_limits<UInt>::digits) {\n     \
    \       return std::numeric_limits<UInt>::max();\n        } else {\n         \
    \   return (UInt(1) << BitWidth) - UInt(1);\n        }\n    }\n\n    static constexpr\
    \ bool valid_value(UInt value) {\n        return (value & ~value_mask()) == UInt(0);\n\
    \    }\n\n    node_id new_node() {\n        if constexpr (ReuseNodes) {\n    \
    \        if (free_head != null_node) {\n                node_id id = free_head;\n\
    \                free_head = nodes[id].child[0];\n                nodes[id].child[0]\
    \ = null_node;\n                return id;\n            }\n        }\n       \
    \ assert(nodes.size() < std::size_t(std::numeric_limits<node_id>::max()));\n \
    \       nodes.emplace_back();\n        return int(nodes.size()) - 1;\n    }\n\n\
    \    // Unlink empty nodes from the leaf up. Only detached nodes use a\n    //\
    \ child link as free-list storage, and the root is never recycled.\n    void recycle_child(node_id\
    \ parent, int direction) {\n        node_id id = nodes[parent].child[direction];\n\
    \        assert(id != null_node && nodes[id].count == 0);\n        nodes[parent].child[direction]\
    \ = null_node;\n        nodes[id].child[0] = free_head;\n        free_head = id;\n\
    \    }\n\n    int subtree_size(node_id node) const {\n        return node == null_node\
    \ ? 0 : nodes[node].count;\n    }\n\n    node_id find_node(UInt value) const {\n\
    \        node_id node = 0;\n        value ^= lazy_xor;\n        for (int position\
    \ = BitWidth - 1; position >= 0; --position) {\n            node = nodes[node].child[bit(value,\
    \ position)];\n            if (node == null_node || nodes[node].count == 0) {\n\
    \                return null_node;\n            }\n        }\n        return node;\n\
    \    }\n\n    int erase_impl(UInt value, bool all) {\n        assert(valid_value(value));\n\
    \        value ^= lazy_xor;\n        node_id path[BitWidth + 1];\n        path[0]\
    \ = 0;\n        for (int depth = 0; depth < BitWidth; ++depth) {\n           \
    \ const int direction = bit(value, BitWidth - depth - 1);\n            node_id\
    \ id = nodes[path[depth]].child[direction];\n            if (id == null_node ||\
    \ !nodes[id].count) return 0;\n            path[depth + 1] = id;\n        }\n\
    \        int removed = all ? nodes[path[BitWidth]].count : 1;\n        for (int\
    \ depth = BitWidth; depth > 0; --depth) {\n            nodes[path[depth]].count\
    \ -= removed;\n            if constexpr (ReuseNodes) {\n                if (nodes[path[depth]].count\
    \ == 0) {\n                    recycle_child(path[depth - 1], bit(value, BitWidth\
    \ - depth));\n                }\n            }\n        }\n        nodes[0].count\
    \ -= removed;\n        return removed;\n    }\n\n   public:\n    BinaryTrie()\
    \ : nodes(1), lazy_xor(0) {}\n\n    BinaryTrie(std::initializer_list<UInt> init)\
    \ : BinaryTrie() {\n        for (UInt value : init) insert(value);\n    }\n\n\
    \    template <typename Iterator>\n    BinaryTrie(Iterator first, Iterator last)\
    \ : BinaryTrie() {\n        while (first != last) {\n            insert(*first);\n\
    \            ++first;\n        }\n    }\n\n    int size() const {\n        return\
    \ nodes[0].count;\n    }\n\n    bool empty() const {\n        return size() ==\
    \ 0;\n    }\n\n    node_id root() const {\n        return 0;\n    }\n\n    //\
    \ With reuse enabled, a non-root ID expires as soon as its subtree is empty.\n\
    \    const Node& node(node_id id) const {\n        assert(0 <= id && std::size_t(id)\
    \ < nodes.size());\n        if constexpr (ReuseNodes) assert(id == root() || nodes[id].count\
    \ > 0);\n        return nodes[id];\n    }\n\n    node_id find(UInt value) const\
    \ {\n        assert(valid_value(value));\n        return find_node(value);\n \
    \   }\n\n    std::size_t node_count() const {\n        return nodes.size();\n\
    \    }\n\n    void reserve(std::size_t node_capacity) {\n        nodes.reserve(node_capacity);\n\
    \    }\n\n    UInt xor_mask() const {\n        return lazy_xor;\n    }\n\n   \
    \ void clear() {\n        nodes.clear();\n        nodes.emplace_back();\n    \
    \    lazy_xor = 0;\n        free_head = null_node;\n    }\n\n    node_id insert(UInt\
    \ value, int multiplicity = 1) {\n        assert(valid_value(value));\n      \
    \  assert(multiplicity > 0);\n        value ^= lazy_xor;\n        node_id node\
    \ = 0;\n        nodes[node].count += multiplicity;\n        for (int position\
    \ = BitWidth - 1; position >= 0; --position) {\n            const int direction\
    \ = bit(value, position);\n            if (nodes[node].child[direction] == null_node)\
    \ {\n                const node_id child = new_node();\n                nodes[node].child[direction]\
    \ = child;\n            }\n            node = nodes[node].child[direction];\n\
    \            nodes[node].count += multiplicity;\n        }\n        return node;\n\
    \    }\n\n    int count(UInt value) const {\n        assert(valid_value(value));\n\
    \        const node_id node = find_node(value);\n        return node == null_node\
    \ ? 0 : nodes[node].count;\n    }\n\n    bool contains(UInt value) const {\n \
    \       return count(value) > 0;\n    }\n\n    bool erase_one(UInt value) {\n\
    \        return erase_impl(value, false) != 0;\n    }\n\n    bool erase(UInt value)\
    \ {\n        return erase_one(value);\n    }\n\n    int erase_all(UInt value)\
    \ {\n        return erase_impl(value, true);\n    }\n\n    void xor_all(UInt value)\
    \ {\n        assert(valid_value(value));\n        lazy_xor ^= value;\n    }\n\n\
    \    UInt kth_xor(int k, UInt value) const {\n        assert(0 <= k && k < size());\n\
    \        assert(valid_value(value));\n        const UInt effective_xor = lazy_xor\
    \ ^ value;\n        UInt result = 0;\n        int node = 0;\n        for (int\
    \ position = BitWidth - 1; position >= 0; --position) {\n            const int\
    \ preferred = bit(effective_xor, position);\n            const int preferred_size\
    \ = subtree_size(nodes[node].child[preferred]);\n            if (k < preferred_size)\
    \ {\n                node = nodes[node].child[preferred];\n            } else\
    \ {\n                k -= preferred_size;\n                node = nodes[node].child[preferred\
    \ ^ 1];\n                result |= UInt(1) << position;\n            }\n     \
    \   }\n        return result;\n    }\n\n    UInt kth(int k) const {\n        return\
    \ kth_xor(k, 0);\n    }\n\n    UInt min() const {\n        return kth(0);\n  \
    \  }\n\n    UInt max() const {\n        return kth(size() - 1);\n    }\n\n   \
    \ UInt min_xor(UInt value) const {\n        return kth_xor(0, value);\n    }\n\
    \n    UInt max_xor(UInt value) const {\n        return kth_xor(size() - 1, value);\n\
    \    }\n\n    int count_less_xor(UInt value, UInt upper) const {\n        assert(valid_value(value));\n\
    \        if (!valid_value(upper)) return size();\n        const UInt effective_xor\
    \ = lazy_xor ^ value;\n        int result = 0;\n        int node = 0;\n      \
    \  for (int position = BitWidth - 1; position >= 0 && node != -1; --position)\
    \ {\n            const int zero = bit(effective_xor, position);\n            if\
    \ (bit(upper, position) == 1) {\n                result += subtree_size(nodes[node].child[zero]);\n\
    \                node = nodes[node].child[zero ^ 1];\n            } else {\n \
    \               node = nodes[node].child[zero];\n            }\n        }\n  \
    \      return result;\n    }\n\n    int count_xor_less(UInt value, UInt upper)\
    \ const {\n        return count_less_xor(value, upper);\n    }\n\n    int count_xor_less_equal(UInt\
    \ value, UInt upper) const {\n        assert(valid_value(value));\n        assert(valid_value(upper));\n\
    \        if (upper == value_mask()) return size();\n        return count_xor_less(value,\
    \ upper + UInt(1));\n    }\n\n    int count_xor_greater(UInt value, UInt lower)\
    \ const {\n        assert(valid_value(value));\n        assert(valid_value(lower));\n\
    \        return size() - count_xor_less_equal(value, lower);\n    }\n\n    int\
    \ count_xor_greater_equal(UInt value, UInt lower) const {\n        assert(valid_value(value));\n\
    \        assert(valid_value(lower));\n        return size() - count_xor_less(value,\
    \ lower);\n    }\n\n    int count_xor_range(UInt value, UInt lower, UInt upper)\
    \ const {\n        assert(valid_value(value));\n        assert(valid_value(lower));\n\
    \        assert(lower <= upper);\n        return count_xor_less(value, upper)\
    \ -\n               count_xor_less(value, lower);\n    }\n\n    int order_of_key(UInt\
    \ value) const {\n        return count_less_xor(0, value);\n    }\n\n    int count_less(UInt\
    \ value) const {\n        return order_of_key(value);\n    }\n\n    int count_less_equal(UInt\
    \ value) const {\n        assert(valid_value(value));\n        if (value == value_mask())\
    \ return size();\n        return count_less(value + UInt(1));\n    }\n\n    int\
    \ count_greater(UInt value) const {\n        return size() - count_less_equal(value);\n\
    \    }\n\n    int count_greater_equal(UInt value) const {\n        return size()\
    \ - count_less(value);\n    }\n\n    std::vector<UInt> to_vector() const {\n \
    \       std::vector<UInt> result;\n        result.reserve(size());\n        for\
    \ (int k = 0; k < size(); ++k) {\n            result.push_back(kth(k));\n    \
    \    }\n        return result;\n    }\n};\n\n}  // namespace ds\n}  // namespace\
    \ m1une\n\n\n"
  code: "#ifndef M1UNE_DS_BINARY_TRIE_HPP\n#define M1UNE_DS_BINARY_TRIE_HPP 1\n\n\
    #include <cassert>\n#include <cstdint>\n#include <initializer_list>\n#include\
    \ <limits>\n#include <type_traits>\n#include <vector>\n\nnamespace m1une {\nnamespace\
    \ ds {\n\ntemplate <typename UInt = std::uint32_t,\n          int BitWidth = std::numeric_limits<UInt>::digits,\n\
    \          bool ReuseNodes = true>\nstruct BinaryTrie {\n    static_assert(std::is_integral_v<UInt>);\n\
    \    static_assert(std::is_unsigned_v<UInt>);\n    static_assert(!std::is_same_v<UInt,\
    \ bool>);\n    static_assert(0 < BitWidth);\n    static_assert(BitWidth <= std::numeric_limits<UInt>::digits);\n\
    \n    using node_id = int;\n    static constexpr node_id null_node = -1;\n\n \
    \   struct Node {\n        node_id child[2];\n        int count;\n\n        Node()\
    \ : child{null_node, null_node}, count(0) {}\n    };\n\n   private:\n    std::vector<Node>\
    \ nodes;\n    UInt lazy_xor;\n    node_id free_head = null_node;\n\n    static\
    \ constexpr int bit(UInt value, int position) {\n        return int((value >>\
    \ position) & UInt(1));\n    }\n\n    static constexpr UInt value_mask() {\n \
    \       if constexpr (BitWidth == std::numeric_limits<UInt>::digits) {\n     \
    \       return std::numeric_limits<UInt>::max();\n        } else {\n         \
    \   return (UInt(1) << BitWidth) - UInt(1);\n        }\n    }\n\n    static constexpr\
    \ bool valid_value(UInt value) {\n        return (value & ~value_mask()) == UInt(0);\n\
    \    }\n\n    node_id new_node() {\n        if constexpr (ReuseNodes) {\n    \
    \        if (free_head != null_node) {\n                node_id id = free_head;\n\
    \                free_head = nodes[id].child[0];\n                nodes[id].child[0]\
    \ = null_node;\n                return id;\n            }\n        }\n       \
    \ assert(nodes.size() < std::size_t(std::numeric_limits<node_id>::max()));\n \
    \       nodes.emplace_back();\n        return int(nodes.size()) - 1;\n    }\n\n\
    \    // Unlink empty nodes from the leaf up. Only detached nodes use a\n    //\
    \ child link as free-list storage, and the root is never recycled.\n    void recycle_child(node_id\
    \ parent, int direction) {\n        node_id id = nodes[parent].child[direction];\n\
    \        assert(id != null_node && nodes[id].count == 0);\n        nodes[parent].child[direction]\
    \ = null_node;\n        nodes[id].child[0] = free_head;\n        free_head = id;\n\
    \    }\n\n    int subtree_size(node_id node) const {\n        return node == null_node\
    \ ? 0 : nodes[node].count;\n    }\n\n    node_id find_node(UInt value) const {\n\
    \        node_id node = 0;\n        value ^= lazy_xor;\n        for (int position\
    \ = BitWidth - 1; position >= 0; --position) {\n            node = nodes[node].child[bit(value,\
    \ position)];\n            if (node == null_node || nodes[node].count == 0) {\n\
    \                return null_node;\n            }\n        }\n        return node;\n\
    \    }\n\n    int erase_impl(UInt value, bool all) {\n        assert(valid_value(value));\n\
    \        value ^= lazy_xor;\n        node_id path[BitWidth + 1];\n        path[0]\
    \ = 0;\n        for (int depth = 0; depth < BitWidth; ++depth) {\n           \
    \ const int direction = bit(value, BitWidth - depth - 1);\n            node_id\
    \ id = nodes[path[depth]].child[direction];\n            if (id == null_node ||\
    \ !nodes[id].count) return 0;\n            path[depth + 1] = id;\n        }\n\
    \        int removed = all ? nodes[path[BitWidth]].count : 1;\n        for (int\
    \ depth = BitWidth; depth > 0; --depth) {\n            nodes[path[depth]].count\
    \ -= removed;\n            if constexpr (ReuseNodes) {\n                if (nodes[path[depth]].count\
    \ == 0) {\n                    recycle_child(path[depth - 1], bit(value, BitWidth\
    \ - depth));\n                }\n            }\n        }\n        nodes[0].count\
    \ -= removed;\n        return removed;\n    }\n\n   public:\n    BinaryTrie()\
    \ : nodes(1), lazy_xor(0) {}\n\n    BinaryTrie(std::initializer_list<UInt> init)\
    \ : BinaryTrie() {\n        for (UInt value : init) insert(value);\n    }\n\n\
    \    template <typename Iterator>\n    BinaryTrie(Iterator first, Iterator last)\
    \ : BinaryTrie() {\n        while (first != last) {\n            insert(*first);\n\
    \            ++first;\n        }\n    }\n\n    int size() const {\n        return\
    \ nodes[0].count;\n    }\n\n    bool empty() const {\n        return size() ==\
    \ 0;\n    }\n\n    node_id root() const {\n        return 0;\n    }\n\n    //\
    \ With reuse enabled, a non-root ID expires as soon as its subtree is empty.\n\
    \    const Node& node(node_id id) const {\n        assert(0 <= id && std::size_t(id)\
    \ < nodes.size());\n        if constexpr (ReuseNodes) assert(id == root() || nodes[id].count\
    \ > 0);\n        return nodes[id];\n    }\n\n    node_id find(UInt value) const\
    \ {\n        assert(valid_value(value));\n        return find_node(value);\n \
    \   }\n\n    std::size_t node_count() const {\n        return nodes.size();\n\
    \    }\n\n    void reserve(std::size_t node_capacity) {\n        nodes.reserve(node_capacity);\n\
    \    }\n\n    UInt xor_mask() const {\n        return lazy_xor;\n    }\n\n   \
    \ void clear() {\n        nodes.clear();\n        nodes.emplace_back();\n    \
    \    lazy_xor = 0;\n        free_head = null_node;\n    }\n\n    node_id insert(UInt\
    \ value, int multiplicity = 1) {\n        assert(valid_value(value));\n      \
    \  assert(multiplicity > 0);\n        value ^= lazy_xor;\n        node_id node\
    \ = 0;\n        nodes[node].count += multiplicity;\n        for (int position\
    \ = BitWidth - 1; position >= 0; --position) {\n            const int direction\
    \ = bit(value, position);\n            if (nodes[node].child[direction] == null_node)\
    \ {\n                const node_id child = new_node();\n                nodes[node].child[direction]\
    \ = child;\n            }\n            node = nodes[node].child[direction];\n\
    \            nodes[node].count += multiplicity;\n        }\n        return node;\n\
    \    }\n\n    int count(UInt value) const {\n        assert(valid_value(value));\n\
    \        const node_id node = find_node(value);\n        return node == null_node\
    \ ? 0 : nodes[node].count;\n    }\n\n    bool contains(UInt value) const {\n \
    \       return count(value) > 0;\n    }\n\n    bool erase_one(UInt value) {\n\
    \        return erase_impl(value, false) != 0;\n    }\n\n    bool erase(UInt value)\
    \ {\n        return erase_one(value);\n    }\n\n    int erase_all(UInt value)\
    \ {\n        return erase_impl(value, true);\n    }\n\n    void xor_all(UInt value)\
    \ {\n        assert(valid_value(value));\n        lazy_xor ^= value;\n    }\n\n\
    \    UInt kth_xor(int k, UInt value) const {\n        assert(0 <= k && k < size());\n\
    \        assert(valid_value(value));\n        const UInt effective_xor = lazy_xor\
    \ ^ value;\n        UInt result = 0;\n        int node = 0;\n        for (int\
    \ position = BitWidth - 1; position >= 0; --position) {\n            const int\
    \ preferred = bit(effective_xor, position);\n            const int preferred_size\
    \ = subtree_size(nodes[node].child[preferred]);\n            if (k < preferred_size)\
    \ {\n                node = nodes[node].child[preferred];\n            } else\
    \ {\n                k -= preferred_size;\n                node = nodes[node].child[preferred\
    \ ^ 1];\n                result |= UInt(1) << position;\n            }\n     \
    \   }\n        return result;\n    }\n\n    UInt kth(int k) const {\n        return\
    \ kth_xor(k, 0);\n    }\n\n    UInt min() const {\n        return kth(0);\n  \
    \  }\n\n    UInt max() const {\n        return kth(size() - 1);\n    }\n\n   \
    \ UInt min_xor(UInt value) const {\n        return kth_xor(0, value);\n    }\n\
    \n    UInt max_xor(UInt value) const {\n        return kth_xor(size() - 1, value);\n\
    \    }\n\n    int count_less_xor(UInt value, UInt upper) const {\n        assert(valid_value(value));\n\
    \        if (!valid_value(upper)) return size();\n        const UInt effective_xor\
    \ = lazy_xor ^ value;\n        int result = 0;\n        int node = 0;\n      \
    \  for (int position = BitWidth - 1; position >= 0 && node != -1; --position)\
    \ {\n            const int zero = bit(effective_xor, position);\n            if\
    \ (bit(upper, position) == 1) {\n                result += subtree_size(nodes[node].child[zero]);\n\
    \                node = nodes[node].child[zero ^ 1];\n            } else {\n \
    \               node = nodes[node].child[zero];\n            }\n        }\n  \
    \      return result;\n    }\n\n    int count_xor_less(UInt value, UInt upper)\
    \ const {\n        return count_less_xor(value, upper);\n    }\n\n    int count_xor_less_equal(UInt\
    \ value, UInt upper) const {\n        assert(valid_value(value));\n        assert(valid_value(upper));\n\
    \        if (upper == value_mask()) return size();\n        return count_xor_less(value,\
    \ upper + UInt(1));\n    }\n\n    int count_xor_greater(UInt value, UInt lower)\
    \ const {\n        assert(valid_value(value));\n        assert(valid_value(lower));\n\
    \        return size() - count_xor_less_equal(value, lower);\n    }\n\n    int\
    \ count_xor_greater_equal(UInt value, UInt lower) const {\n        assert(valid_value(value));\n\
    \        assert(valid_value(lower));\n        return size() - count_xor_less(value,\
    \ lower);\n    }\n\n    int count_xor_range(UInt value, UInt lower, UInt upper)\
    \ const {\n        assert(valid_value(value));\n        assert(valid_value(lower));\n\
    \        assert(lower <= upper);\n        return count_xor_less(value, upper)\
    \ -\n               count_xor_less(value, lower);\n    }\n\n    int order_of_key(UInt\
    \ value) const {\n        return count_less_xor(0, value);\n    }\n\n    int count_less(UInt\
    \ value) const {\n        return order_of_key(value);\n    }\n\n    int count_less_equal(UInt\
    \ value) const {\n        assert(valid_value(value));\n        if (value == value_mask())\
    \ return size();\n        return count_less(value + UInt(1));\n    }\n\n    int\
    \ count_greater(UInt value) const {\n        return size() - count_less_equal(value);\n\
    \    }\n\n    int count_greater_equal(UInt value) const {\n        return size()\
    \ - count_less(value);\n    }\n\n    std::vector<UInt> to_vector() const {\n \
    \       std::vector<UInt> result;\n        result.reserve(size());\n        for\
    \ (int k = 0; k < size(); ++k) {\n            result.push_back(kth(k));\n    \
    \    }\n        return result;\n    }\n};\n\n}  // namespace ds\n}  // namespace\
    \ m1une\n\n#endif  // M1UNE_DS_BINARY_TRIE_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: ds/binary_trie/binary_trie.hpp
  requiredBy: []
  timestamp: '2026-12-20 19:39:40+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/binary_trie/binary_trie.test.cpp
documentation_of: ds/binary_trie/binary_trie.hpp
layout: document
title: Binary Trie
---

## Overview

`BinaryTrie` is a multiset of unsigned integers represented by their binary
digits. It supports insertion, deletion, order statistics, and minimum or
maximum xor queries in time proportional to the configured bit width.

Each leaf records the multiplicity of its value. `xor_all(value)` lazily applies xor to
every value already in the trie.

Use [PersistentBinaryTrie](https://m1une.github.io/m1une_library/ds/binary_trie/persistent_binary_trie.hpp)
to branch from a past multiset or query XOR results on array intervals.

## Template Parameters

* `UInt`: An unsigned integer type. Defaults to `std::uint32_t`.
* `BitWidth`: The number of low bits used by the trie. Defaults to all bits of
  `UInt`. Every inserted value and xor operand must fit in these bits.
* `ReuseNodes` defaults to `true`. Empty nodes are reused on later insertions.
  Use `BinaryTrie<std::uint32_t, 20, false>` to keep node IDs valid after erasure.

An exclusive `upper` bound may be larger than the largest representable
`BitWidth`-bit value when that bound fits in `UInt`. For example, with
`BitWidth == 30`, passing `1U << 30` includes every possible value.

## Methods

Let $B$ be `BitWidth` and $K$ be `node_count()`. Insertion costs are amortized.

| Method | Description | Complexity |
| --- | --- | --- |
| `BinaryTrie()` | Constructs an empty trie. | $O(1)$ |
| `BinaryTrie(std::initializer_list<UInt> init)` | Constructs a trie containing `init`. | $O(NB)$ |
| `BinaryTrie(Iterator first, Iterator last)` | Constructs a trie from a range. | $O(NB)$ |
| `int size() const` | Returns the number of values, including duplicates. | $O(1)$ |
| `bool empty() const` | Returns whether the trie is empty. | $O(1)$ |
| `node_id root() const` | Returns the root node handle. | $O(1)$ |
| `node_id find(UInt value) const` | Returns the leaf handle for `value`, or `null_node` if absent. | $O(B)$ |
| `const Node& node(node_id id) const` | Returns a read-only view of a node. | $O(1)$ |
| `std::size_t node_count() const` | Counts allocated slots, including the root and any free slots. | $O(1)$ |
| `void reserve(std::size_t node_capacity)` | Reserves space for at least `node_capacity` nodes. | $O(K)$ |
| `UInt xor_mask() const` | Returns the current lazy xor mask. | $O(1)$ |
| `void clear()` | Removes every value and resets the lazy xor. | $O(1)$ |
| `node_id insert(UInt value, int multiplicity = 1)` | Inserts copies of `value` and returns its leaf handle. | $O(B)$ |
| `bool erase_one(UInt value)`, `bool erase(UInt value)` | Removes one copy and returns whether one existed. | $O(B)$ |
| `int erase_all(UInt value)` | Removes every copy and returns the number removed. | $O(B)$ |
| `int count(UInt value) const` | Returns the multiplicity of `value`. | $O(B)$ |
| `bool contains(UInt value) const` | Returns whether `value` exists. | $O(B)$ |
| `void xor_all(UInt value)` | Applies xor with `value` to every stored value. | $O(1)$ |
| `UInt kth(int k) const` | Returns the zero-based `k`-th smallest stored value. | $O(B)$ |
| `UInt min() const`, `UInt max() const` | Returns the smallest or largest value. Requires a nonempty trie. | $O(B)$ |
| `UInt kth_xor(int k, UInt value) const` | Returns the zero-based `k`-th smallest result among `stored_value ^ value`. | $O(B)$ |
| `UInt min_xor(UInt value) const`, `UInt max_xor(UInt value) const` | Returns the minimum or maximum result among `stored_value ^ value`. Requires a nonempty trie. | $O(B)$ |
| `int order_of_key(UInt value) const`, `int count_less(UInt value) const` | Returns the number of stored values strictly less than `value`. | $O(B)$ |
| `int count_less_equal(UInt value) const` | Returns the number of stored values less than or equal to `value`. | $O(B)$ |
| `int count_greater(UInt value) const` | Returns the number of stored values strictly greater than `value`. | $O(B)$ |
| `int count_greater_equal(UInt value) const` | Returns the number of stored values greater than or equal to `value`. | $O(B)$ |
| `int count_xor_less(UInt value, UInt upper) const` | Counts stored values for which `(stored_value ^ value) < upper`. | $O(B)$ |
| `int count_xor_less_equal(UInt value, UInt upper) const` | Counts stored values for which `(stored_value ^ value) <= upper`. | $O(B)$ |
| `int count_xor_greater(UInt value, UInt lower) const` | Counts stored values for which `(stored_value ^ value) > lower`. | $O(B)$ |
| `int count_xor_greater_equal(UInt value, UInt lower) const` | Counts stored values for which `(stored_value ^ value) >= lower`. | $O(B)$ |
| `int count_xor_range(UInt value, UInt lower, UInt upper) const` | Counts stored values for which `lower <= (stored_value ^ value) < upper`. | $O(B)$ |
| `std::vector<UInt> to_vector() const` | Returns all values in sorted order, including duplicates. | $O(NB)$ |

`count_less_xor(value, upper)` is a compatibility alias for
`count_xor_less(value, upper)`.

### Node IDs and memory

`node_id` is an integer handle. `find` returns `null_node` for an absent key.
A `Node` exposes `child[2]` and `count`. Child links follow the physical bits.
`xor_all` preserves IDs and `find` accounts for the current xor mask.

| `ReuseNodes` | What happens on erasure |
| --- | --- |
| `true` (default) | IDs of nodes whose count drops to zero expire immediately and may be assigned to other paths. The root and all nonempty nodes keep their IDs. |
| `false` | IDs remain valid even when the count reaches zero. Use this mode for persistent per-node metadata. |

With reuse enabled, $K$ tracks the peak number of live nodes since the last
`clear()`. Erasing frees slots for later insertions without shrinking the vector.
In both modes `clear()` resets $K$ to one and invalidates all IDs except the root.
References returned by `node()` can also expire on `insert` or `reserve`.

## Example

<!-- verify-run -->
```cpp
#include "ds/binary_trie/binary_trie.hpp"

#include <cassert>
#include <cstdint>

int main() {
    m1une::ds::BinaryTrie<std::uint32_t, 20> trie;
    trie.insert(2);
    trie.insert(7);
    trie.insert(7);

    assert(trie.min_xor(5) == 2);  // min(2 ^ 5, 7 ^ 5)
    assert(trie.kth(1) == 7);

    trie.xor_all(3);
    assert(trie.min() == 1);
    assert(trie.count(4) == 2);
}
```
