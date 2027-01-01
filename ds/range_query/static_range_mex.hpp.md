---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/detail/persistent_point_index.hpp
    title: ds/detail/persistent_point_index.hpp
  - icon: ':heavy_check_mark:'
    path: ds/segtree/dynamic_segtree_common.hpp
    title: ds/segtree/dynamic_segtree_common.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/ds/range_query/static_range_mex.test.cpp
    title: verify/ds/range_query/static_range_mex.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"ds/range_query/static_range_mex.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <cassert>\n#include <concepts>\n#include <limits>\n#include <utility>\n\
    #include <vector>\n\n#line 1 \"ds/detail/persistent_point_index.hpp\"\n\n\n\n\
    #line 6 \"ds/detail/persistent_point_index.hpp\"\n\n#line 1 \"ds/segtree/dynamic_segtree_common.hpp\"\
    \n\n\n\n#line 5 \"ds/segtree/dynamic_segtree_common.hpp\"\n#include <bit>\n#line\
    \ 7 \"ds/segtree/dynamic_segtree_common.hpp\"\n#include <cstddef>\n#line 10 \"\
    ds/segtree/dynamic_segtree_common.hpp\"\n#include <numeric>\n#include <type_traits>\n\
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
    \  }\n};\n\n}  // namespace m1une::ds::detail\n\n\n#line 12 \"ds/range_query/static_range_mex.hpp\"\
    \n\nnamespace m1une::ds {\n\nclass StaticRangeMex {\n    detail::PersistentPointIndex\
    \ _tree;\n    std::vector<int> _roots = {0};\n    int _limit = 0;\n\n   public:\n\
    \    StaticRangeMex() = default;\n\n    template <std::integral T>\n    explicit\
    \ StaticRangeMex(const std::vector<T>& values, int required = 1) {\n        assert(required\
    \ >= 1 && values.size() < std::numeric_limits<int>::max());\n        const int\
    \ n = int(values.size());\n        _limit = n / required;\n        _roots.reserve(n\
    \ + 1);\n        std::vector<std::vector<int>> positions(required == 1 ? 0 : _limit);\n\
    \        for (int i = 0; i < n; ++i) {\n            int root = _roots.back();\n\
    \            // Values >= limit cannot affect the answer by pigeonhole.\n    \
    \        if (values[i] >= 0 && std::cmp_less(+values[i], _limit)) {\n        \
    \        const int x = int(values[i]);\n                int last = i + 1;\n  \
    \              if (required > 1) {\n                    auto& seen = positions[x];\n\
    \                    seen.push_back(last);\n                    last = int(seen.size())\
    \ < required ? 0 : seen[seen.size() - required];\n                }\n        \
    \        if (last) {\n                    root = _tree.update(root, 0, _limit,\
    \ x,\n                                        [last](int) { return last; },\n\
    \                                        [](int a, int b) { return std::min(a,\
    \ b); });\n                }\n            }\n            _roots.push_back(root);\n\
    \        }\n    }\n\n    int size() const { return int(_roots.size()) - 1; }\n\
    \    bool empty() const { return size() == 0; }\n\n    int mex(int l, int r) const\
    \ {\n        assert(0 <= l && l <= r && r <= size());\n        int id = _roots[r];\n\
    \        // Positions are one-based, with 0 for insufficient occurrences.\n  \
    \      if (_tree[id].value > l) return _limit;\n        int low = 0, high = _limit;\n\
    \        while (high - low > 1) {\n            const int mid = low + (high - low)\
    \ / 2;\n            const int left = _tree[id].left;\n            if (_tree[left].value\
    \ <= l) {\n                id = left;\n                high = mid;\n         \
    \   } else {\n                id = _tree[id].right;\n                low = mid;\n\
    \            }\n        }\n        return low;\n    }\n};\n\n}  // namespace m1une::ds\n\
    \n\n"
  code: "#ifndef M1UNE_DS_STATIC_RANGE_MEX_HPP\n#define M1UNE_DS_STATIC_RANGE_MEX_HPP\
    \ 1\n\n#include <algorithm>\n#include <cassert>\n#include <concepts>\n#include\
    \ <limits>\n#include <utility>\n#include <vector>\n\n#include \"../detail/persistent_point_index.hpp\"\
    \n\nnamespace m1une::ds {\n\nclass StaticRangeMex {\n    detail::PersistentPointIndex\
    \ _tree;\n    std::vector<int> _roots = {0};\n    int _limit = 0;\n\n   public:\n\
    \    StaticRangeMex() = default;\n\n    template <std::integral T>\n    explicit\
    \ StaticRangeMex(const std::vector<T>& values, int required = 1) {\n        assert(required\
    \ >= 1 && values.size() < std::numeric_limits<int>::max());\n        const int\
    \ n = int(values.size());\n        _limit = n / required;\n        _roots.reserve(n\
    \ + 1);\n        std::vector<std::vector<int>> positions(required == 1 ? 0 : _limit);\n\
    \        for (int i = 0; i < n; ++i) {\n            int root = _roots.back();\n\
    \            // Values >= limit cannot affect the answer by pigeonhole.\n    \
    \        if (values[i] >= 0 && std::cmp_less(+values[i], _limit)) {\n        \
    \        const int x = int(values[i]);\n                int last = i + 1;\n  \
    \              if (required > 1) {\n                    auto& seen = positions[x];\n\
    \                    seen.push_back(last);\n                    last = int(seen.size())\
    \ < required ? 0 : seen[seen.size() - required];\n                }\n        \
    \        if (last) {\n                    root = _tree.update(root, 0, _limit,\
    \ x,\n                                        [last](int) { return last; },\n\
    \                                        [](int a, int b) { return std::min(a,\
    \ b); });\n                }\n            }\n            _roots.push_back(root);\n\
    \        }\n    }\n\n    int size() const { return int(_roots.size()) - 1; }\n\
    \    bool empty() const { return size() == 0; }\n\n    int mex(int l, int r) const\
    \ {\n        assert(0 <= l && l <= r && r <= size());\n        int id = _roots[r];\n\
    \        // Positions are one-based, with 0 for insufficient occurrences.\n  \
    \      if (_tree[id].value > l) return _limit;\n        int low = 0, high = _limit;\n\
    \        while (high - low > 1) {\n            const int mid = low + (high - low)\
    \ / 2;\n            const int left = _tree[id].left;\n            if (_tree[left].value\
    \ <= l) {\n                id = left;\n                high = mid;\n         \
    \   } else {\n                id = _tree[id].right;\n                low = mid;\n\
    \            }\n        }\n        return low;\n    }\n};\n\n}  // namespace m1une::ds\n\
    \n#endif  // M1UNE_DS_STATIC_RANGE_MEX_HPP\n"
  dependsOn:
  - ds/detail/persistent_point_index.hpp
  - ds/segtree/dynamic_segtree_common.hpp
  isVerificationFile: false
  path: ds/range_query/static_range_mex.hpp
  requiredBy: []
  timestamp: '2026-12-22 21:01:00+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/range_query/static_range_mex.test.cpp
documentation_of: ds/range_query/static_range_mex.hpp
layout: document
title: Static Range Mex
---

## Overview

`m1une::ds::StaticRangeMex` answers online queries on a fixed integer array.
`mex(l, r)` gives the smallest nonnegative integer absent from `[l, r)`.
With `required = k` it gives the first value occurring fewer than $k$ times.
A query may depend on an earlier answer.

## Requirements and behavior

Use a positive `required`. Negative values are ignored. Let $B$ be the
integer quotient of $N$ by $k$. The answer is at most $B$, so large keys
need no compression. For $B\le 1$, count $\log B$ as constant.
Empty ranges return zero. Indices satisfy `0 <= l <= r <= size()`.
The array length plus one and total node count must fit in `int`.

Each prefix stores the position of the $k$-th most recent occurrence of
each key below $B$, using zero for missing positions and one-based indices
otherwise. In prefix `r` the first key whose position is at most `l` answers
the query. A persistent minimum tree finds that key in one descent.
Construction uses $O(N\log B)$ space. Queries leave all roots unchanged.

## Methods

| Method | Description | Complexity |
| --- | --- | --- |
| `StaticRangeMex()` | Creates an empty index. | $O(1)$ |
| `template <std::integral T> explicit StaticRangeMex(const std::vector<T>& values, int required = 1)` | Builds all prefix versions. | $O(N\log B)$ |
| `int size() const` | Returns the array length. | $O(1)$ |
| `bool empty() const` | Tests whether the array is empty. | $O(1)$ |
| `int mex(int l, int r) const` | Returns the first value below the required frequency in `[l, r)`. | $O(\log B)$ |

## Example

<!-- verify-run -->
```cpp
#include "ds/range_query/static_range_mex.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a = {0, 1, 0, 3, -4};
    m1une::ds::StaticRangeMex index(a), twice(a, 2);
    assert(index.mex(0, 5) == 2);
    assert(index.mex(1, 2) == 0);
    assert(twice.mex(0, 5) == 1);
}
```
