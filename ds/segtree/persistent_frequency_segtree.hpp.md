---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/detail/persistent_point_index.hpp
    title: ds/detail/persistent_point_index.hpp
  - icon: ':heavy_check_mark:'
    path: ds/segtree/dynamic_segtree_common.hpp
    title: ds/segtree/dynamic_segtree_common.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/library.cpp
    title: benchmarks/library.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/ds/segtree/persistent_frequency_segtree.test.cpp
    title: verify/ds/segtree/persistent_frequency_segtree.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"ds/segtree/persistent_frequency_segtree.hpp\"\n\n\n\n#include\
    \ <cassert>\n#include <limits>\n#include <vector>\n\n#line 1 \"ds/detail/persistent_point_index.hpp\"\
    \n\n\n\n#line 6 \"ds/detail/persistent_point_index.hpp\"\n\n#line 1 \"ds/segtree/dynamic_segtree_common.hpp\"\
    \n\n\n\n#include <algorithm>\n#include <bit>\n#line 7 \"ds/segtree/dynamic_segtree_common.hpp\"\
    \n#include <cstddef>\n#include <concepts>\n#line 10 \"ds/segtree/dynamic_segtree_common.hpp\"\
    \n#include <numeric>\n#include <type_traits>\n#include <utility>\n#line 14 \"\
    ds/segtree/dynamic_segtree_common.hpp\"\n\nnamespace m1une {\nnamespace ds {\n\
    namespace detail {\n\n// Keep integer node ids while growing without copying the\
    \ whole tree.\n// The first block grows on demand so even tiny trees stay inexpensive.\n\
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
    \n\n#line 8 \"ds/detail/persistent_point_index.hpp\"\n\nnamespace m1une::ds::detail\
    \ {\n\n// Append-only path copying. Node 0 represents an untouched interval of\
    \ zeros.\nclass PersistentPointIndex {\n    struct Node {\n        int left =\
    \ 0, right = 0, value = 0;\n    };\n    DynamicNodeStorage<Node> nodes;\n\n  \
    \ public:\n    PersistentPointIndex() { nodes.emplace_back(); }\n\n    const Node&\
    \ operator[](int id) const { return nodes[id]; }\n\n    template <class Update,\
    \ class Merge>\n    int update(int root, int l, int r, int pos, Update leaf, Merge\
    \ merge) {\n        Node node = nodes[root];\n        if (r - l == 1) {\n    \
    \        node.value = leaf(node.value);\n        } else {\n            const int\
    \ mid = l + (r - l) / 2;\n            if (pos < mid) node.left = update(node.left,\
    \ l, mid, pos, leaf, merge);\n            else node.right = update(node.right,\
    \ mid, r, pos, leaf, merge);\n            node.value = merge(nodes[node.left].value,\
    \ nodes[node.right].value);\n        }\n        assert(nodes.size() < std::numeric_limits<int>::max());\n\
    \        nodes.emplace_back(node);\n        return int(nodes.size()) - 1;\n  \
    \  }\n};\n\n}  // namespace m1une::ds::detail\n\n\n#line 9 \"ds/segtree/persistent_frequency_segtree.hpp\"\
    \n\nnamespace m1une::ds {\n\n// Version zero is empty. Compare two prefix histograms\
    \ by descending both\n// roots together. For selection the difference must be\
    \ nonnegative at every key.\nclass PersistentFrequencySegtree {\n    int _sigma;\n\
    \    detail::PersistentPointIndex _tree;\n    std::vector<int> _roots = {0};\n\
    \n    int root(int version) const {\n        assert(0 <= version && version <\
    \ version_count());\n        return _roots[version];\n    }\n\n    int prefix(int\
    \ a, int b, int upper) const {\n        int l = 0, r = _sigma, result = 0;\n \
    \       while (l < upper && a != b) {\n            if (r <= upper) return result\
    \ + (_tree[b].value - _tree[a].value);\n            const int mid = l + (r - l)\
    \ / 2;\n            if (upper <= mid) {\n                a = _tree[a].left;\n\
    \                b = _tree[b].left;\n                r = mid;\n            } else\
    \ {\n                result += _tree[_tree[b].left].value - _tree[_tree[a].left].value;\n\
    \                a = _tree[a].right;\n                b = _tree[b].right;\n  \
    \              l = mid;\n            }\n        }\n        return result;\n  \
    \  }\n\n   public:\n    explicit PersistentFrequencySegtree(int sigma) : _sigma(sigma)\
    \ {\n        assert(sigma >= 0);\n    }\n\n    PersistentFrequencySegtree(int\
    \ sigma, const std::vector<int>& values)\n        : PersistentFrequencySegtree(sigma)\
    \ {\n        _roots.reserve(values.size() + 1);\n        for (int x : values)\
    \ add(version_count() - 1, x);\n    }\n\n    int version_count() const { return\
    \ int(_roots.size()); }\n    int size(int version) const { return _tree[root(version)].value;\
    \ }\n\n    int add(int version, int x, int count = 1) {\n        assert(0 <= x\
    \ && x < _sigma);\n        assert(0 < count && count <= std::numeric_limits<int>::max()\
    \ - size(version));\n        assert(version_count() < std::numeric_limits<int>::max());\n\
    \        int id = _tree.update(root(version), 0, _sigma, x,\n                \
    \              [count](int old) { return old + count; },\n                   \
    \           [](int a, int b) { return a + b; });\n        _roots.push_back(id);\n\
    \        return version_count() - 1;\n    }\n\n    int range_freq(int before,\
    \ int after, int lower, int upper) const {\n        assert(0 <= lower && lower\
    \ <= upper && upper <= _sigma);\n        const int a = root(before), b = root(after);\n\
    \        return prefix(a, b, upper) - prefix(a, b, lower);\n    }\n\n    int kth_smallest(int\
    \ before, int after, int k) const {\n        int a = root(before), b = root(after);\n\
    \        assert(0 <= k && k < _tree[b].value - _tree[a].value);\n        int l\
    \ = 0, r = _sigma;\n        while (r - l > 1) {\n            const int mid = l\
    \ + (r - l) / 2;\n            int left_a = _tree[a].left, left_b = _tree[b].left;\n\
    \            const int count = _tree[left_b].value - _tree[left_a].value;\n  \
    \          if (k < count) {\n                a = left_a;\n                b =\
    \ left_b;\n                r = mid;\n            } else {\n                k -=\
    \ count;\n                a = _tree[a].right;\n                b = _tree[b].right;\n\
    \                l = mid;\n            }\n        }\n        return l;\n    }\n\
    };\n\n}  // namespace m1une::ds\n\n\n"
  code: "#ifndef M1UNE_DS_PERSISTENT_FREQUENCY_SEGTREE_HPP\n#define M1UNE_DS_PERSISTENT_FREQUENCY_SEGTREE_HPP\
    \ 1\n\n#include <cassert>\n#include <limits>\n#include <vector>\n\n#include \"\
    ../detail/persistent_point_index.hpp\"\n\nnamespace m1une::ds {\n\n// Version\
    \ zero is empty. Compare two prefix histograms by descending both\n// roots together.\
    \ For selection the difference must be nonnegative at every key.\nclass PersistentFrequencySegtree\
    \ {\n    int _sigma;\n    detail::PersistentPointIndex _tree;\n    std::vector<int>\
    \ _roots = {0};\n\n    int root(int version) const {\n        assert(0 <= version\
    \ && version < version_count());\n        return _roots[version];\n    }\n\n \
    \   int prefix(int a, int b, int upper) const {\n        int l = 0, r = _sigma,\
    \ result = 0;\n        while (l < upper && a != b) {\n            if (r <= upper)\
    \ return result + (_tree[b].value - _tree[a].value);\n            const int mid\
    \ = l + (r - l) / 2;\n            if (upper <= mid) {\n                a = _tree[a].left;\n\
    \                b = _tree[b].left;\n                r = mid;\n            } else\
    \ {\n                result += _tree[_tree[b].left].value - _tree[_tree[a].left].value;\n\
    \                a = _tree[a].right;\n                b = _tree[b].right;\n  \
    \              l = mid;\n            }\n        }\n        return result;\n  \
    \  }\n\n   public:\n    explicit PersistentFrequencySegtree(int sigma) : _sigma(sigma)\
    \ {\n        assert(sigma >= 0);\n    }\n\n    PersistentFrequencySegtree(int\
    \ sigma, const std::vector<int>& values)\n        : PersistentFrequencySegtree(sigma)\
    \ {\n        _roots.reserve(values.size() + 1);\n        for (int x : values)\
    \ add(version_count() - 1, x);\n    }\n\n    int version_count() const { return\
    \ int(_roots.size()); }\n    int size(int version) const { return _tree[root(version)].value;\
    \ }\n\n    int add(int version, int x, int count = 1) {\n        assert(0 <= x\
    \ && x < _sigma);\n        assert(0 < count && count <= std::numeric_limits<int>::max()\
    \ - size(version));\n        assert(version_count() < std::numeric_limits<int>::max());\n\
    \        int id = _tree.update(root(version), 0, _sigma, x,\n                \
    \              [count](int old) { return old + count; },\n                   \
    \           [](int a, int b) { return a + b; });\n        _roots.push_back(id);\n\
    \        return version_count() - 1;\n    }\n\n    int range_freq(int before,\
    \ int after, int lower, int upper) const {\n        assert(0 <= lower && lower\
    \ <= upper && upper <= _sigma);\n        const int a = root(before), b = root(after);\n\
    \        return prefix(a, b, upper) - prefix(a, b, lower);\n    }\n\n    int kth_smallest(int\
    \ before, int after, int k) const {\n        int a = root(before), b = root(after);\n\
    \        assert(0 <= k && k < _tree[b].value - _tree[a].value);\n        int l\
    \ = 0, r = _sigma;\n        while (r - l > 1) {\n            const int mid = l\
    \ + (r - l) / 2;\n            int left_a = _tree[a].left, left_b = _tree[b].left;\n\
    \            const int count = _tree[left_b].value - _tree[left_a].value;\n  \
    \          if (k < count) {\n                a = left_a;\n                b =\
    \ left_b;\n                r = mid;\n            } else {\n                k -=\
    \ count;\n                a = _tree[a].right;\n                b = _tree[b].right;\n\
    \                l = mid;\n            }\n        }\n        return l;\n    }\n\
    };\n\n}  // namespace m1une::ds\n\n#endif  // M1UNE_DS_PERSISTENT_FREQUENCY_SEGTREE_HPP\n"
  dependsOn:
  - ds/detail/persistent_point_index.hpp
  - ds/segtree/dynamic_segtree_common.hpp
  isVerificationFile: false
  path: ds/segtree/persistent_frequency_segtree.hpp
  requiredBy:
  - benchmarks/library.cpp
  timestamp: '2026-12-22 21:01:00+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/segtree/persistent_frequency_segtree.test.cpp
documentation_of: ds/segtree/persistent_frequency_segtree.hpp
layout: document
title: Persistent Frequency Segment Tree
---

## Overview

`m1une::ds::PersistentFrequencySegtree` stores histograms over integer keys
in `[0, sigma)`. Version zero is empty. Bulk construction makes version `i`
the histogram of `values[0, i)`. Subtracting versions `l` and `r` then gives
the histogram of `[l, r)`. Descending both roots together finds a rank in
one traversal.

## Requirements and behavior

Choose `sigma >= 0`. Compress arbitrary keys first. Let $\sigma$ be the
size of the key universe. Each insertion copies one root-to-leaf path
and keeps all previous versions. Storage grows by $O(\log \sigma)$ per
insertion until the object is destroyed.
Version counts, total nodes and the size of each histogram must fit in `int`.

Version IDs are zero-based. `range_freq` returns a signed difference for
any two versions. For `kth_smallest`, every frequency in `after` must be
at least its frequency in `before`. This holds whenever `before` is an
ancestor of `after`. Queries do not create versions.

## Methods

| Method | Description | Complexity |
| --- | --- | --- |
| `explicit PersistentFrequencySegtree(int sigma)` | Creates only the empty version. | $O(1)$ |
| `PersistentFrequencySegtree(int sigma, const std::vector<int>& values)` | Creates all $N+1$ prefix versions. | $O(N\log \sigma)$ |
| `int version_count() const` | Counts all versions, including version zero. | $O(1)$ |
| `int size(int version) const` | Returns total multiplicity. | $O(1)$ |
| `int add(int version, int x, int count = 1)` | Inserts `count > 0` copies of `x` into a new branch and returns its ID. | Amortized $O(\log \sigma)$ |
| `int range_freq(int before, int after, int lower, int upper) const` | Returns the count in `[lower, upper)` in `after` minus that in `before`. Both bounds lie in `[0, sigma]`. | $O(\log \sigma)$ |
| `int kth_smallest(int before, int after, int k) const` | Selects rank `0 <= k < size(after) - size(before)` in the difference. | $O(\log \sigma)$ |

## Example

<!-- verify-run -->
```cpp
#include "ds/segtree/persistent_frequency_segtree.hpp"
#include <cassert>

int main() {
    m1une::ds::PersistentFrequencySegtree tree(6, {4, 1, 4, 2});
    assert(tree.kth_smallest(1, 4, 1) == 2);
    assert(tree.range_freq(0, 4, 2, 5) == 3);
    int branch = tree.add(1, 0, 2);
    assert(tree.kth_smallest(1, branch, 1) == 0);
    assert(tree.size(1) == 1);
}
```
