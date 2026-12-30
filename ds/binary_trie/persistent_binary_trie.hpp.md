---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/segtree/dynamic_segtree_common.hpp
    title: ds/segtree/dynamic_segtree_common.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/ds/binary_trie/persistent_binary_trie.test.cpp
    title: verify/ds/binary_trie/persistent_binary_trie.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/binary_trie/persistent_binary_trie_range_kth.test.cpp
    title: verify/ds/binary_trie/persistent_binary_trie_range_kth.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"ds/binary_trie/persistent_binary_trie.hpp\"\n\n\n\n#include\
    \ <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <type_traits>\n#include <vector>\n\n#line 1 \"ds/segtree/dynamic_segtree_common.hpp\"\
    \n\n\n\n#include <algorithm>\n#include <bit>\n#line 8 \"ds/segtree/dynamic_segtree_common.hpp\"\
    \n#include <concepts>\n#line 10 \"ds/segtree/dynamic_segtree_common.hpp\"\n#include\
    \ <numeric>\n#line 12 \"ds/segtree/dynamic_segtree_common.hpp\"\n#include <utility>\n\
    #line 14 \"ds/segtree/dynamic_segtree_common.hpp\"\n\nnamespace m1une {\nnamespace\
    \ ds {\nnamespace detail {\n\n// Keep integer node ids while growing without copying\
    \ the whole tree.\n// The first block grows on demand so even tiny trees stay\
    \ inexpensive.\ntemplate <class Node>\nclass DynamicNodeStorage {\n    static\
    \ constexpr std::size_t block_size =\n        std::max<std::size_t>(1, std::bit_floor(128\
    \ * 1024 / sizeof(Node)));\n    std::vector<std::vector<Node>> blocks;\n    std::size_t\
    \ count = 0;\n\n   public:\n    std::size_t size() const { return count; }\n\n\
    \    Node& operator[](std::size_t id) {\n        return blocks[id / block_size][id\
    \ % block_size];\n    }\n\n    const Node& operator[](std::size_t id) const {\n\
    \        return blocks[id / block_size][id % block_size];\n    }\n\n    template\
    \ <class... Args>\n    void emplace_back(Args&&... args) {\n        std::size_t\
    \ i = count / block_size;\n        if (i == blocks.size()) {\n            blocks.emplace_back();\n\
    \            if (i) blocks.back().reserve(block_size);\n        }\n        blocks[i].emplace_back(std::forward<Args>(args)...);\n\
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
    \n\n#line 12 \"ds/binary_trie/persistent_binary_trie.hpp\"\n\nnamespace m1une::ds\
    \ {\n\n// Version 0 is empty. Every update branches from the supplied version.\n\
    // Selection between two versions requires a nonnegative multiset difference.\n\
    template <class UInt = std::uint32_t, int BitWidth = std::numeric_limits<UInt>::digits>\n\
    class PersistentBinaryTrie {\n    static_assert(std::is_integral_v<UInt> && std::is_unsigned_v<UInt>\
    \ &&\n                  !std::is_same_v<UInt, bool>);\n    static_assert(0 < BitWidth\
    \ && BitWidth <= std::numeric_limits<UInt>::digits);\n\n   public:\n    using\
    \ node_id = int;\n    static constexpr node_id null_node = 0;\n\n    struct Node\
    \ {\n        node_id child[2] = {};\n        int count = 0;\n    };\n\n   private:\n\
    \    struct Version {\n        node_id root = null_node;\n        UInt mask =\
    \ 0;\n    };\n    detail::DynamicNodeStorage<Node> _nodes;\n    std::vector<Version>\
    \ _versions;\n\n    static constexpr int bit(UInt x, int i) { return int((x >>\
    \ i) & UInt(1)); }\n\n    static constexpr bool fits(UInt x) {\n        return\
    \ x <= (std::numeric_limits<UInt>::max() >>\n                     (std::numeric_limits<UInt>::digits\
    \ - BitWidth));\n    }\n\n    Version version(int id) const {\n        assert(0\
    \ <= id && id < version_count());\n        return _versions[id];\n    }\n\n  \
    \  int save(Version v) {\n        assert(version_count() < std::numeric_limits<int>::max());\n\
    \        _versions.push_back(v);\n        return version_count() - 1;\n    }\n\
    \n    // Copy bottom up so erased subtrees can collapse to the zero sentinel.\n\
    \    int change(int id, UInt value, int delta, bool erase_all) {\n        assert(fits(value));\n\
    \        Version v = version(id);\n        value ^= v.mask;\n        node_id path[BitWidth\
    \ + 1];\n        path[BitWidth] = v.root;\n        for (int i = BitWidth - 1;\
    \ i >= 0; --i) {\n            path[i] = _nodes[path[i + 1]].child[bit(value, i)];\n\
    \        }\n        if (erase_all) delta = -_nodes[path[0]].count;\n        if\
    \ (!delta || (delta < 0 && !path[0])) return save(v);\n        assert(delta <=\
    \ std::numeric_limits<int>::max() - _nodes[v.root].count);\n        node_id child\
    \ = null_node;\n        for (int i = 0; i <= BitWidth; ++i) {\n            Node\
    \ copy = _nodes[path[i]];\n            copy.count += delta;\n            if (i)\
    \ copy.child[bit(value, i - 1)] = child;\n            if (copy.count == 0) continue;\n\
    \            assert(_nodes.size() < std::size_t(std::numeric_limits<int>::max()));\n\
    \            child = int(_nodes.size());\n            _nodes.emplace_back(copy);\n\
    \        }\n        v.root = child;\n        return save(v);\n    }\n\n   public:\n\
    \    PersistentBinaryTrie() : _versions(1) { _nodes.emplace_back(); }\n\n    //\
    \ Version i contains the first i values.\n    explicit PersistentBinaryTrie(const\
    \ std::vector<UInt>& values) : PersistentBinaryTrie() {\n        assert(values.size()\
    \ < std::size_t(std::numeric_limits<int>::max()));\n        _versions.reserve(values.size()\
    \ + 1);\n        for (UInt x : values) insert(version_count() - 1, x);\n    }\n\
    \n    int version_count() const { return int(_versions.size()); }\n    node_id\
    \ root(int id) const { return version(id).root; }\n    UInt xor_mask(int id) const\
    \ { return version(id).mask; }\n    int size(int id) const { return _nodes[root(id)].count;\
    \ }\n    bool empty(int id) const { return root(id) == null_node; }\n    std::size_t\
    \ node_count() const { return _nodes.size(); }\n\n    const Node& node(node_id\
    \ i) const {\n        assert(i >= 0 && std::size_t(i) < node_count());\n     \
    \   return _nodes[i];\n    }\n\n    int insert(int id, UInt value, int multiplicity\
    \ = 1) {\n        assert(multiplicity > 0);\n        return change(id, value,\
    \ multiplicity, false);\n    }\n\n    int erase_one(int id, UInt value) { return\
    \ change(id, value, -1, false); }\n    int erase(int id, UInt value) { return\
    \ erase_one(id, value); }\n    int erase_all(int id, UInt value) { return change(id,\
    \ value, 0, true); }\n\n    int xor_all(int id, UInt value) {\n        assert(fits(value));\n\
    \        Version v = version(id);\n        v.mask ^= value;\n        return save(v);\n\
    \    }\n\n    node_id find(int id, UInt value) const {\n        assert(fits(value));\n\
    \        Version v = version(id);\n        value ^= v.mask;\n        int u = v.root;\n\
    \        for (int i = BitWidth - 1; i >= 0 && u; --i) u = _nodes[u].child[bit(value,\
    \ i)];\n        return u;\n    }\n\n    int count(int id, UInt value) const {\
    \ return _nodes[find(id, value)].count; }\n    bool contains(int id, UInt value)\
    \ const { return count(id, value) != 0; }\n\n    UInt kth_xor(int before, int\
    \ after, int k, UInt value) const {\n        assert(fits(value));\n        Version\
    \ a = version(before), b = version(after);\n        assert(0 <= k && k < _nodes[b.root].count\
    \ - _nodes[a.root].count);\n        a.mask ^= value;\n        b.mask ^= value;\n\
    \        UInt answer = 0;\n        for (int i = BitWidth - 1; i >= 0; --i) {\n\
    \            // The physical direction for a logical zero can differ by version.\n\
    \            int x = bit(a.mask, i), y = bit(b.mask, i);\n            int l =\
    \ _nodes[a.root].child[x], r = _nodes[b.root].child[y];\n            int zeros\
    \ = _nodes[r].count - _nodes[l].count;\n            assert(0 <= zeros && zeros\
    \ <= _nodes[b.root].count - _nodes[a.root].count);\n            if (k < zeros)\
    \ {\n                a.root = l;\n                b.root = r;\n            } else\
    \ {\n                k -= zeros;\n                a.root = _nodes[a.root].child[x\
    \ ^ 1];\n                b.root = _nodes[b.root].child[y ^ 1];\n             \
    \   answer |= UInt(1) << i;\n            }\n        }\n        return answer;\n\
    \    }\n\n    UInt kth_xor(int id, int k, UInt value) const { return kth_xor(0,\
    \ id, k, value); }\n    UInt kth(int before, int after, int k) const { return\
    \ kth_xor(before, after, k, 0); }\n    UInt kth(int id, int k) const { return\
    \ kth(0, id, k); }\n    UInt min(int id) const { return kth(id, 0); }\n    UInt\
    \ max(int id) const { return kth(id, size(id) - 1); }\n    UInt min_xor(int before,\
    \ int after, UInt value) const {\n        return kth_xor(before, after, 0, value);\n\
    \    }\n    UInt max_xor(int before, int after, UInt value) const {\n        return\
    \ kth_xor(before, after, size(after) - size(before) - 1, value);\n    }\n    UInt\
    \ min_xor(int id, UInt value) const { return min_xor(0, id, value); }\n    UInt\
    \ max_xor(int id, UInt value) const { return max_xor(0, id, value); }\n\n    int\
    \ count_xor_less(int id, UInt value, UInt upper) const {\n        assert(fits(value));\n\
    \        Version v = version(id);\n        if (!fits(upper)) return _nodes[v.root].count;\n\
    \        UInt mask = v.mask ^ value;\n        int result = 0, u = v.root;\n  \
    \      for (int i = BitWidth - 1; i >= 0 && u; --i) {\n            int zero =\
    \ bit(mask, i);\n            if (bit(upper, i)) result += _nodes[_nodes[u].child[zero]].count;\n\
    \            u = _nodes[u].child[zero ^ bit(upper, i)];\n        }\n        return\
    \ result;\n    }\n\n    int count_xor_less(int before, int after, UInt value,\
    \ UInt upper) const {\n        return count_xor_less(after, value, upper) - count_xor_less(before,\
    \ value, upper);\n    }\n\n    int count_less(int id, UInt upper) const { return\
    \ count_xor_less(id, 0, upper); }\n    int count_less(int before, int after, UInt\
    \ upper) const {\n        return count_xor_less(before, after, 0, upper);\n  \
    \  }\n\n    int count_xor_range(int id, UInt value, UInt lower, UInt upper) const\
    \ {\n        assert(lower <= upper);\n        return count_xor_less(id, value,\
    \ upper) - count_xor_less(id, value, lower);\n    }\n\n    int count_xor_range(int\
    \ before, int after, UInt value, UInt lower, UInt upper) const {\n        return\
    \ count_xor_range(after, value, lower, upper) -\n               count_xor_range(before,\
    \ value, lower, upper);\n    }\n};\n\n}  // namespace m1une::ds\n\n\n"
  code: "#ifndef M1UNE_DS_PERSISTENT_BINARY_TRIE_HPP\n#define M1UNE_DS_PERSISTENT_BINARY_TRIE_HPP\
    \ 1\n\n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <type_traits>\n#include <vector>\n\n#include \"../segtree/dynamic_segtree_common.hpp\"\
    \n\nnamespace m1une::ds {\n\n// Version 0 is empty. Every update branches from\
    \ the supplied version.\n// Selection between two versions requires a nonnegative\
    \ multiset difference.\ntemplate <class UInt = std::uint32_t, int BitWidth = std::numeric_limits<UInt>::digits>\n\
    class PersistentBinaryTrie {\n    static_assert(std::is_integral_v<UInt> && std::is_unsigned_v<UInt>\
    \ &&\n                  !std::is_same_v<UInt, bool>);\n    static_assert(0 < BitWidth\
    \ && BitWidth <= std::numeric_limits<UInt>::digits);\n\n   public:\n    using\
    \ node_id = int;\n    static constexpr node_id null_node = 0;\n\n    struct Node\
    \ {\n        node_id child[2] = {};\n        int count = 0;\n    };\n\n   private:\n\
    \    struct Version {\n        node_id root = null_node;\n        UInt mask =\
    \ 0;\n    };\n    detail::DynamicNodeStorage<Node> _nodes;\n    std::vector<Version>\
    \ _versions;\n\n    static constexpr int bit(UInt x, int i) { return int((x >>\
    \ i) & UInt(1)); }\n\n    static constexpr bool fits(UInt x) {\n        return\
    \ x <= (std::numeric_limits<UInt>::max() >>\n                     (std::numeric_limits<UInt>::digits\
    \ - BitWidth));\n    }\n\n    Version version(int id) const {\n        assert(0\
    \ <= id && id < version_count());\n        return _versions[id];\n    }\n\n  \
    \  int save(Version v) {\n        assert(version_count() < std::numeric_limits<int>::max());\n\
    \        _versions.push_back(v);\n        return version_count() - 1;\n    }\n\
    \n    // Copy bottom up so erased subtrees can collapse to the zero sentinel.\n\
    \    int change(int id, UInt value, int delta, bool erase_all) {\n        assert(fits(value));\n\
    \        Version v = version(id);\n        value ^= v.mask;\n        node_id path[BitWidth\
    \ + 1];\n        path[BitWidth] = v.root;\n        for (int i = BitWidth - 1;\
    \ i >= 0; --i) {\n            path[i] = _nodes[path[i + 1]].child[bit(value, i)];\n\
    \        }\n        if (erase_all) delta = -_nodes[path[0]].count;\n        if\
    \ (!delta || (delta < 0 && !path[0])) return save(v);\n        assert(delta <=\
    \ std::numeric_limits<int>::max() - _nodes[v.root].count);\n        node_id child\
    \ = null_node;\n        for (int i = 0; i <= BitWidth; ++i) {\n            Node\
    \ copy = _nodes[path[i]];\n            copy.count += delta;\n            if (i)\
    \ copy.child[bit(value, i - 1)] = child;\n            if (copy.count == 0) continue;\n\
    \            assert(_nodes.size() < std::size_t(std::numeric_limits<int>::max()));\n\
    \            child = int(_nodes.size());\n            _nodes.emplace_back(copy);\n\
    \        }\n        v.root = child;\n        return save(v);\n    }\n\n   public:\n\
    \    PersistentBinaryTrie() : _versions(1) { _nodes.emplace_back(); }\n\n    //\
    \ Version i contains the first i values.\n    explicit PersistentBinaryTrie(const\
    \ std::vector<UInt>& values) : PersistentBinaryTrie() {\n        assert(values.size()\
    \ < std::size_t(std::numeric_limits<int>::max()));\n        _versions.reserve(values.size()\
    \ + 1);\n        for (UInt x : values) insert(version_count() - 1, x);\n    }\n\
    \n    int version_count() const { return int(_versions.size()); }\n    node_id\
    \ root(int id) const { return version(id).root; }\n    UInt xor_mask(int id) const\
    \ { return version(id).mask; }\n    int size(int id) const { return _nodes[root(id)].count;\
    \ }\n    bool empty(int id) const { return root(id) == null_node; }\n    std::size_t\
    \ node_count() const { return _nodes.size(); }\n\n    const Node& node(node_id\
    \ i) const {\n        assert(i >= 0 && std::size_t(i) < node_count());\n     \
    \   return _nodes[i];\n    }\n\n    int insert(int id, UInt value, int multiplicity\
    \ = 1) {\n        assert(multiplicity > 0);\n        return change(id, value,\
    \ multiplicity, false);\n    }\n\n    int erase_one(int id, UInt value) { return\
    \ change(id, value, -1, false); }\n    int erase(int id, UInt value) { return\
    \ erase_one(id, value); }\n    int erase_all(int id, UInt value) { return change(id,\
    \ value, 0, true); }\n\n    int xor_all(int id, UInt value) {\n        assert(fits(value));\n\
    \        Version v = version(id);\n        v.mask ^= value;\n        return save(v);\n\
    \    }\n\n    node_id find(int id, UInt value) const {\n        assert(fits(value));\n\
    \        Version v = version(id);\n        value ^= v.mask;\n        int u = v.root;\n\
    \        for (int i = BitWidth - 1; i >= 0 && u; --i) u = _nodes[u].child[bit(value,\
    \ i)];\n        return u;\n    }\n\n    int count(int id, UInt value) const {\
    \ return _nodes[find(id, value)].count; }\n    bool contains(int id, UInt value)\
    \ const { return count(id, value) != 0; }\n\n    UInt kth_xor(int before, int\
    \ after, int k, UInt value) const {\n        assert(fits(value));\n        Version\
    \ a = version(before), b = version(after);\n        assert(0 <= k && k < _nodes[b.root].count\
    \ - _nodes[a.root].count);\n        a.mask ^= value;\n        b.mask ^= value;\n\
    \        UInt answer = 0;\n        for (int i = BitWidth - 1; i >= 0; --i) {\n\
    \            // The physical direction for a logical zero can differ by version.\n\
    \            int x = bit(a.mask, i), y = bit(b.mask, i);\n            int l =\
    \ _nodes[a.root].child[x], r = _nodes[b.root].child[y];\n            int zeros\
    \ = _nodes[r].count - _nodes[l].count;\n            assert(0 <= zeros && zeros\
    \ <= _nodes[b.root].count - _nodes[a.root].count);\n            if (k < zeros)\
    \ {\n                a.root = l;\n                b.root = r;\n            } else\
    \ {\n                k -= zeros;\n                a.root = _nodes[a.root].child[x\
    \ ^ 1];\n                b.root = _nodes[b.root].child[y ^ 1];\n             \
    \   answer |= UInt(1) << i;\n            }\n        }\n        return answer;\n\
    \    }\n\n    UInt kth_xor(int id, int k, UInt value) const { return kth_xor(0,\
    \ id, k, value); }\n    UInt kth(int before, int after, int k) const { return\
    \ kth_xor(before, after, k, 0); }\n    UInt kth(int id, int k) const { return\
    \ kth(0, id, k); }\n    UInt min(int id) const { return kth(id, 0); }\n    UInt\
    \ max(int id) const { return kth(id, size(id) - 1); }\n    UInt min_xor(int before,\
    \ int after, UInt value) const {\n        return kth_xor(before, after, 0, value);\n\
    \    }\n    UInt max_xor(int before, int after, UInt value) const {\n        return\
    \ kth_xor(before, after, size(after) - size(before) - 1, value);\n    }\n    UInt\
    \ min_xor(int id, UInt value) const { return min_xor(0, id, value); }\n    UInt\
    \ max_xor(int id, UInt value) const { return max_xor(0, id, value); }\n\n    int\
    \ count_xor_less(int id, UInt value, UInt upper) const {\n        assert(fits(value));\n\
    \        Version v = version(id);\n        if (!fits(upper)) return _nodes[v.root].count;\n\
    \        UInt mask = v.mask ^ value;\n        int result = 0, u = v.root;\n  \
    \      for (int i = BitWidth - 1; i >= 0 && u; --i) {\n            int zero =\
    \ bit(mask, i);\n            if (bit(upper, i)) result += _nodes[_nodes[u].child[zero]].count;\n\
    \            u = _nodes[u].child[zero ^ bit(upper, i)];\n        }\n        return\
    \ result;\n    }\n\n    int count_xor_less(int before, int after, UInt value,\
    \ UInt upper) const {\n        return count_xor_less(after, value, upper) - count_xor_less(before,\
    \ value, upper);\n    }\n\n    int count_less(int id, UInt upper) const { return\
    \ count_xor_less(id, 0, upper); }\n    int count_less(int before, int after, UInt\
    \ upper) const {\n        return count_xor_less(before, after, 0, upper);\n  \
    \  }\n\n    int count_xor_range(int id, UInt value, UInt lower, UInt upper) const\
    \ {\n        assert(lower <= upper);\n        return count_xor_less(id, value,\
    \ upper) - count_xor_less(id, value, lower);\n    }\n\n    int count_xor_range(int\
    \ before, int after, UInt value, UInt lower, UInt upper) const {\n        return\
    \ count_xor_range(after, value, lower, upper) -\n               count_xor_range(before,\
    \ value, lower, upper);\n    }\n};\n\n}  // namespace m1une::ds\n\n#endif  //\
    \ M1UNE_DS_PERSISTENT_BINARY_TRIE_HPP\n"
  dependsOn:
  - ds/segtree/dynamic_segtree_common.hpp
  isVerificationFile: false
  path: ds/binary_trie/persistent_binary_trie.hpp
  requiredBy: []
  timestamp: '2026-12-30 19:10:54+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/binary_trie/persistent_binary_trie.test.cpp
  - verify/ds/binary_trie/persistent_binary_trie_range_kth.test.cpp
documentation_of: ds/binary_trie/persistent_binary_trie.hpp
layout: document
title: Persistent Binary Trie
---

## Overview

`m1une::ds::PersistentBinaryTrie` stores versions of an unsigned integer
multiset. Each update returns a new version ID. Any version can serve as the
base for another update. A whole-version XOR shares the same root and changes
only the mask.

Construct from a vector to use version `i` for the prefix `[0, i)`. Passing
`l, r` to a two-version query then selects the subarray `[l, r)`. For a single
mutable multiset, [BinaryTrie](https://m1une.github.io/m1une_library/ds/binary_trie/binary_trie.hpp)
can reuse nodes after erasure.

## Example

<!-- verify-run -->
```cpp
#include "ds/binary_trie/persistent_binary_trie.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<unsigned> a = {7, 2, 5, 2};
    m1une::ds::PersistentBinaryTrie<unsigned, 30> t(a);
    assert(t.min_xor(1, 4, 4) == 1);  // 5 ^ 4
    assert(t.kth(1, 4, 1) == 2);      // sorted values 2, 2, 5

    int v = t.insert(2, 3);          // branch from {7, 2}
    int w = t.xor_all(v, 1);         // {6, 3, 2}
    int u = t.erase_one(w, 2);       // {6, 3}
    assert(t.min(u) == 3 && t.min(w) == 2);
    assert(t.size(2) == 2 && t.count(4, 2) == 2);
}
```

## Requirements and storage

`UInt` defaults to `std::uint32_t` and must be an unsigned integer type other
than `bool`. The width $B$ is `BitWidth` and defaults to
`std::numeric_limits<UInt>::digits`. Choose a width between one and the number
of value bits of `UInt`. Keys and XOR operands must fit in $B$ bits. A count
bound may exceed the largest $B$-bit key if representable in `UInt`.

Each insertion copies $B+1$ nodes. An erasure copies at most that many.
Nodes are shared with older versions and retained for the object's lifetime.
Each node stores three `int` values. With 4-byte `int` and $B=30$, a single
insertion takes 372 bytes of node data, plus one version entry. The number
of versions, the number of nodes, and the size of each version must fit in
`int`. All update times below are amortized. Queries allocate no nodes.

## Construction and updates

Version 0 is empty. Every update appends one version, even when erasing an
absent key. The returned `int` is the new version ID.

| Signature | Behavior | Time |
| --- | --- | --- |
| `PersistentBinaryTrie()` | Create version 0. | $O(1)$ |
| `explicit PersistentBinaryTrie(const std::vector<UInt>& values)` | Create the $N+1$ prefix versions, including the empty prefix. | $O(1+NB)$ |
| `int version_count() const` | Number of versions, including version 0. | $O(1)$ |
| `int size(int id) const` | Count entries including duplicates. | $O(1)$ |
| `bool empty(int id) const` | Check whether the version is empty. | $O(1)$ |
| `int insert(int id, UInt value, int multiplicity = 1)` | Insert a positive number of copies. | $O(B)$ |
| `int erase_one(int id, UInt value)`, `int erase(int id, UInt value)` | Remove one copy if present. | $O(B)$ |
| `int erase_all(int id, UInt value)` | Remove every copy. | $O(B)$ |
| `int xor_all(int id, UInt value)` | XOR every current key with `value`. Future insertions use their supplied keys. | $O(1)$ |

## Queries

Ranks start at zero and include duplicates. Require `0 <= k < size`, and a
nonempty multiset for extrema. XOR selection returns the **XOR result**.
XOR it with `value` again to recover the selected key. Count ranges are
half-open and require `lower <= upper`.

| Signature | Behavior | Time |
| --- | --- | --- |
| `int count(int id, UInt value) const` | Multiplicity of `value`. | $O(B)$ |
| `bool contains(int id, UInt value) const` | Check membership. | $O(B)$ |
| `UInt kth(int id, int k) const` | Select the key of rank `k`. | $O(B)$ |
| `UInt min(int id) const`, `UInt max(int id) const` | Smallest or largest key. | $O(B)$ |
| `UInt kth_xor(int id, int k, UInt value) const` | Select rank `k` among `key ^ value`. | $O(B)$ |
| `UInt min_xor(int id, UInt value) const`, `UInt max_xor(int id, UInt value) const` | Smallest or largest XOR result. | $O(B)$ |
| `int count_less(int id, UInt upper) const` | Count keys below `upper`. | $O(B)$ |
| `int count_xor_less(int id, UInt value, UInt upper) const` | Count XOR results below `upper`. | $O(B)$ |
| `int count_xor_range(int id, UInt value, UInt lower, UInt upper) const` | Count XOR results in `[lower, upper)`. | $O(B)$ |

## Differences between versions

The following overloads subtract the multiplicities in `before` from those
in `after`, accounting for each version's own XOR mask. **Selection requires
a nonnegative difference for every key.** This holds for prefix versions
with `before <= after`. Branching, erasing or applying a global XOR can
break the condition. Count queries work on any two versions and return
signed differences.

| Signature | Behavior | Time |
| --- | --- | --- |
| `UInt kth(int before, int after, int k) const` | Key of rank `k` in the difference. | $O(B)$ |
| `UInt kth_xor(int before, int after, int k, UInt value) const` | XOR result of rank `k`. | $O(B)$ |
| `UInt min_xor(int before, int after, UInt value) const`, `UInt max_xor(int before, int after, UInt value) const` | Smallest or largest XOR result. | $O(B)$ |
| `int count_less(int before, int after, UInt upper) const` | Difference in counts below `upper`. | $O(B)$ |
| `int count_xor_less(int before, int after, UInt value, UInt upper) const` | Difference in counts of XOR results below `upper`. | $O(B)$ |
| `int count_xor_range(int before, int after, UInt value, UInt lower, UInt upper) const` | Difference in counts of XOR results in `[lower, upper)`. | $O(B)$ |

## Node access

`node_id` is `int`. The empty node `null_node` has ID zero, count zero and
two links to itself. A `Node` has fields `node_id child[2]` and `int count`.
Child directions follow the bits of `key ^ xor_mask(id)` from high to low.
Node IDs stay valid across updates. Reacquire references after an update.

| Signature | Behavior | Time |
| --- | --- | --- |
| `node_id root(int id) const` | Root node of a version. | $O(1)$ |
| `UInt xor_mask(int id) const` | Lazy XOR mask of a version. | $O(1)$ |
| `node_id find(int id, UInt value) const` | Leaf for the given key, or `null_node` if absent. | $O(B)$ |
| `const Node& node(node_id i) const` | Inspect a stored node. | $O(1)$ |
| `std::size_t node_count() const` | Total allocated nodes including the empty node. | $O(1)$ |
