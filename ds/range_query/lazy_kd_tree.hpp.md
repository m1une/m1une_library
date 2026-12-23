---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: acted_monoid/concept.hpp
    title: Acted Monoid Concept
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/ds/range_query/lazy_kd_tree.test.cpp
    title: verify/ds/range_query/lazy_kd_tree.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"ds/range_query/lazy_kd_tree.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <array>\n#include <cassert>\n#include <concepts>\n#include <cstddef>\n\
    #include <limits>\n#include <numeric>\n#include <vector>\n\n#line 1 \"acted_monoid/concept.hpp\"\
    \n\n\n\n#line 5 \"acted_monoid/concept.hpp\"\n\nnamespace m1une {\nnamespace acted_monoid\
    \ {\n\n// Concept defining the requirements for an Acted Monoid.\ntemplate <typename\
    \ AM>\nconcept IsActedMonoid = requires(typename AM::value_type a, typename AM::value_type\
    \ b, typename AM::operator_type f,\n                                 typename\
    \ AM::operator_type g) {\n    // 1. Value Monoid\n    typename AM::value_type;\n\
    \    { AM::id() } -> std::same_as<typename AM::value_type>;\n    { AM::op(a, b)\
    \ } -> std::same_as<typename AM::value_type>;\n\n    // 2. Operator Monoid\n \
    \   typename AM::operator_type;\n    { AM::op_id() } -> std::same_as<typename\
    \ AM::operator_type>;\n    { AM::op_comp(f, g) } -> std::same_as<typename AM::operator_type>;\
    \  // Composition order: f(g(x))\n\n    // 3. Mapping: Operator x Value -> Value\n\
    \    { AM::mapping(f, a) } -> std::same_as<typename AM::value_type>;\n};\n\n//\
    \ Concept for acted monoids whose value monoid is a commutative group.\n// The\
    \ value operation must obey commutativity and inverse laws.\ntemplate <typename\
    \ AM>\nconcept IsCommutativeActedGroup = IsActedMonoid<AM> && requires(typename\
    \ AM::value_type a) {\n    { AM::inv(a) } -> std::same_as<typename AM::value_type>;\n\
    };\n\n}  // namespace acted_monoid\n}  // namespace m1une\n\n\n#line 14 \"ds/range_query/lazy_kd_tree.hpp\"\
    \n\nnamespace m1une::ds {\n\n// Register coordinates once. Only active points\
    \ participate in box operations.\ntemplate <m1une::acted_monoid::IsActedMonoid\
    \ AM, class Coord = int, std::size_t K = 2>\nclass LazyKdTree {\n   public:\n\
    \    using point_type = std::array<Coord, K>;\n    using T = typename AM::value_type;\n\
    \    using F = typename AM::operator_type;\n\n   private:\n    static_assert(K\
    \ > 0);\n    static_assert([] {\n        if constexpr (requires { AM::commutative;\
    \ }) return bool(AM::commutative);\n        return true;\n    }(), \"LazyKdTree\
    \ requires a commutative value monoid\");\n    static_assert(!requires(F f) {\
    \ AM::op_shift(f, 0LL); },\n                  \"LazyKdTree requires position-independent\
    \ actions\");\n\n    struct Aggregate {\n        T value = AM::id();\n       \
    \ int count = 0;\n    };\n\n    // Preorder numbering puts the left child immediately\
    \ after its parent.\n    struct Node {\n        point_type lo, hi;\n        Aggregate\
    \ data;\n        int parent = -1, right = -1;\n        F lazy = AM::op_id();\n\
    \        bool pending = false;\n    };\n    std::vector<Node> _nodes;\n    std::vector<int>\
    \ _leaf;\n\n    template <class U>\n    static T make(const U& x, int i) {\n \
    \       if constexpr (std::same_as<T, U>) return x;\n        else if constexpr\
    \ (requires { AM::make(x); }) return AM::make(x);\n        else if constexpr (requires\
    \ { AM::make(x, i); }) return AM::make(x, i);\n        else return static_cast<T>(x);\n\
    \    }\n\n    static Aggregate combine(const Aggregate& a, const Aggregate& b)\
    \ {\n        return {AM::op(a.value, b.value), a.count + b.count};\n    }\n\n\
    \    void pull(int t) {\n        _nodes[t].data = combine(_nodes[t + 1].data,\
    \ _nodes[_nodes[t].right].data);\n    }\n\n    template <class U>\n    void build(int\
    \ t, int l, int r, std::size_t axis, std::vector<int>& ids,\n               const\
    \ std::vector<point_type>& points, const std::vector<U>& values) {\n        Node&\
    \ node = _nodes[t];\n        if (r - l == 1) {\n            const int i = ids[l];\n\
    \            _leaf[i] = t;\n            node.lo = node.hi = points[i];\n     \
    \       if (i < int(values.size())) node.data = {make(values[i], i), 1};\n   \
    \         return;\n        }\n        const int mid = l + (r - l) / 2;\n     \
    \   std::nth_element(ids.begin() + l, ids.begin() + mid, ids.begin() + r, [&](int\
    \ i, int j) {\n            const auto& a = points[i][axis];\n            const\
    \ auto& b = points[j][axis];\n            return a < b || (!(b < a) && i < j);\n\
    \        });\n        node.right = t + 2 * (mid - l);\n        Node& left = _nodes[t\
    \ + 1];\n        Node& right = _nodes[node.right];\n        left.parent = right.parent\
    \ = t;\n        build(t + 1, l, mid, (axis + 1) % K, ids, points, values);\n \
    \       build(node.right, mid, r, (axis + 1) % K, ids, points, values);\n    \
    \    for (std::size_t j = 0; j < K; ++j) {\n            node.lo[j] = std::min(left.lo[j],\
    \ right.lo[j]);\n            node.hi[j] = std::max(left.hi[j], right.hi[j]);\n\
    \        }\n        pull(t);\n    }\n\n    void apply_all(int t, const F& f) {\n\
    \        Node& node = _nodes[t];\n        if (!node.data.count) return;\n    \
    \    node.data.value = AM::mapping(f, node.data.value);\n        if (node.right\
    \ != -1) {\n            node.lazy = node.pending ? AM::op_comp(f, node.lazy) :\
    \ f;\n            node.pending = true;\n        }\n    }\n\n    void push(int\
    \ t) {\n        Node& node = _nodes[t];\n        if (!node.pending) return;\n\
    \        apply_all(t + 1, node.lazy);\n        apply_all(node.right, node.lazy);\n\
    \        node.pending = false;\n    }\n\n    void replace(int t, const Aggregate&\
    \ data) {\n        // Push before activation so past updates cannot reach the\
    \ new point.\n        int v = 0;\n        while (v != t) {\n            push(v);\n\
    \            v = t < _nodes[v].right ? v + 1 : _nodes[v].right;\n        }\n \
    \       _nodes[t].data = data;\n        for (v = _nodes[t].parent; v != -1; v\
    \ = _nodes[v].parent) pull(v);\n    }\n\n    enum class Cover { None, Partial,\
    \ Full };\n\n    static Cover cover(const Node& node, const point_type& l, const\
    \ point_type& r) {\n        if (!node.data.count) return Cover::None;\n      \
    \  bool full = true;\n        for (std::size_t j = 0; j < K; ++j) {\n        \
    \    if (node.hi[j] < l[j] || !(node.lo[j] < r[j])) return Cover::None;\n    \
    \        if (node.lo[j] < l[j] || !(node.hi[j] < r[j])) full = false;\n      \
    \  }\n        return full ? Cover::Full : Cover::Partial;\n    }\n\n    void update(int\
    \ t, const point_type& l, const point_type& r, const F& f) {\n        const Cover\
    \ c = cover(_nodes[t], l, r);\n        if (c == Cover::None) return;\n       \
    \ if (c == Cover::Full) return apply_all(t, f);\n        push(t);\n        update(t\
    \ + 1, l, r, f);\n        update(_nodes[t].right, l, r, f);\n        pull(t);\n\
    \    }\n\n    Aggregate query(int t, const point_type& l, const point_type& r)\
    \ const {\n        const Node& node = _nodes[t];\n        const Cover c = cover(node,\
    \ l, r);\n        if (c == Cover::None) return {};\n        if (c == Cover::Full)\
    \ return node.data;\n        auto result = combine(query(t + 1, l, r), query(node.right,\
    \ l, r));\n        // A pending parent action is newer than the actions below\
    \ it.\n        if (node.pending && result.count) result.value = AM::mapping(node.lazy,\
    \ result.value);\n        return result;\n    }\n\n    bool empty_box(const point_type&\
    \ l, const point_type& r) const {\n        bool skip = empty();\n        for (std::size_t\
    \ j = 0; j < K; ++j) {\n            assert(!(r[j] < l[j]));\n            if (!(l[j]\
    \ < r[j])) skip = true;\n        }\n        return skip;\n    }\n\n    int leaf(int\
    \ i) const {\n        assert(0 <= i && i < size());\n        return _leaf[i];\n\
    \    }\n\n   public:\n    template <class U = T>\n    explicit LazyKdTree(const\
    \ std::vector<point_type>& points, const std::vector<U>& values = {}) {\n    \
    \    assert(points.size() <= std::numeric_limits<int>::max() / 2);\n        assert(values.size()\
    \ <= points.size());\n        _leaf.resize(points.size());\n        if (empty())\
    \ return;\n        _nodes.resize(2 * size() - 1);\n        std::vector<int> ids(size());\n\
    \        std::iota(ids.begin(), ids.end(), 0);\n        build(0, 0, size(), 0,\
    \ ids, points, values);\n    }\n\n    int size() const { return int(_leaf.size());\
    \ }\n    bool empty() const { return _leaf.empty(); }\n    int active_count()\
    \ const { return empty() ? 0 : _nodes[0].data.count; }\n    bool active(int i)\
    \ const { return _nodes[leaf(i)].data.count != 0; }\n\n    template <class U =\
    \ T>\n    void set(int i, const U& value) {\n        replace(leaf(i), {make(value,\
    \ i), 1});\n    }\n\n    void erase(int i) { replace(leaf(i), {}); }\n\n    T\
    \ get(int i) const {\n        const int t = leaf(i);\n        if (!_nodes[t].data.count)\
    \ return AM::id();\n        T value = _nodes[t].data.value;\n        for (int\
    \ v = _nodes[t].parent; v != -1; v = _nodes[v].parent) {\n            if (_nodes[v].pending)\
    \ value = AM::mapping(_nodes[v].lazy, value);\n        }\n        return value;\n\
    \    }\n\n    void apply(const point_type& l, const point_type& r, const F& f)\
    \ {\n        if (!empty_box(l, r)) update(0, l, r, f);\n    }\n\n    T prod(const\
    \ point_type& l, const point_type& r) const {\n        return empty_box(l, r)\
    \ ? AM::id() : query(0, l, r).value;\n    }\n};\n\n}  // namespace m1une::ds\n\
    \n\n"
  code: "#ifndef M1UNE_DS_RANGE_QUERY_LAZY_KD_TREE_HPP\n#define M1UNE_DS_RANGE_QUERY_LAZY_KD_TREE_HPP\
    \ 1\n\n#include <algorithm>\n#include <array>\n#include <cassert>\n#include <concepts>\n\
    #include <cstddef>\n#include <limits>\n#include <numeric>\n#include <vector>\n\
    \n#include \"../../acted_monoid/concept.hpp\"\n\nnamespace m1une::ds {\n\n// Register\
    \ coordinates once. Only active points participate in box operations.\ntemplate\
    \ <m1une::acted_monoid::IsActedMonoid AM, class Coord = int, std::size_t K = 2>\n\
    class LazyKdTree {\n   public:\n    using point_type = std::array<Coord, K>;\n\
    \    using T = typename AM::value_type;\n    using F = typename AM::operator_type;\n\
    \n   private:\n    static_assert(K > 0);\n    static_assert([] {\n        if constexpr\
    \ (requires { AM::commutative; }) return bool(AM::commutative);\n        return\
    \ true;\n    }(), \"LazyKdTree requires a commutative value monoid\");\n    static_assert(!requires(F\
    \ f) { AM::op_shift(f, 0LL); },\n                  \"LazyKdTree requires position-independent\
    \ actions\");\n\n    struct Aggregate {\n        T value = AM::id();\n       \
    \ int count = 0;\n    };\n\n    // Preorder numbering puts the left child immediately\
    \ after its parent.\n    struct Node {\n        point_type lo, hi;\n        Aggregate\
    \ data;\n        int parent = -1, right = -1;\n        F lazy = AM::op_id();\n\
    \        bool pending = false;\n    };\n    std::vector<Node> _nodes;\n    std::vector<int>\
    \ _leaf;\n\n    template <class U>\n    static T make(const U& x, int i) {\n \
    \       if constexpr (std::same_as<T, U>) return x;\n        else if constexpr\
    \ (requires { AM::make(x); }) return AM::make(x);\n        else if constexpr (requires\
    \ { AM::make(x, i); }) return AM::make(x, i);\n        else return static_cast<T>(x);\n\
    \    }\n\n    static Aggregate combine(const Aggregate& a, const Aggregate& b)\
    \ {\n        return {AM::op(a.value, b.value), a.count + b.count};\n    }\n\n\
    \    void pull(int t) {\n        _nodes[t].data = combine(_nodes[t + 1].data,\
    \ _nodes[_nodes[t].right].data);\n    }\n\n    template <class U>\n    void build(int\
    \ t, int l, int r, std::size_t axis, std::vector<int>& ids,\n               const\
    \ std::vector<point_type>& points, const std::vector<U>& values) {\n        Node&\
    \ node = _nodes[t];\n        if (r - l == 1) {\n            const int i = ids[l];\n\
    \            _leaf[i] = t;\n            node.lo = node.hi = points[i];\n     \
    \       if (i < int(values.size())) node.data = {make(values[i], i), 1};\n   \
    \         return;\n        }\n        const int mid = l + (r - l) / 2;\n     \
    \   std::nth_element(ids.begin() + l, ids.begin() + mid, ids.begin() + r, [&](int\
    \ i, int j) {\n            const auto& a = points[i][axis];\n            const\
    \ auto& b = points[j][axis];\n            return a < b || (!(b < a) && i < j);\n\
    \        });\n        node.right = t + 2 * (mid - l);\n        Node& left = _nodes[t\
    \ + 1];\n        Node& right = _nodes[node.right];\n        left.parent = right.parent\
    \ = t;\n        build(t + 1, l, mid, (axis + 1) % K, ids, points, values);\n \
    \       build(node.right, mid, r, (axis + 1) % K, ids, points, values);\n    \
    \    for (std::size_t j = 0; j < K; ++j) {\n            node.lo[j] = std::min(left.lo[j],\
    \ right.lo[j]);\n            node.hi[j] = std::max(left.hi[j], right.hi[j]);\n\
    \        }\n        pull(t);\n    }\n\n    void apply_all(int t, const F& f) {\n\
    \        Node& node = _nodes[t];\n        if (!node.data.count) return;\n    \
    \    node.data.value = AM::mapping(f, node.data.value);\n        if (node.right\
    \ != -1) {\n            node.lazy = node.pending ? AM::op_comp(f, node.lazy) :\
    \ f;\n            node.pending = true;\n        }\n    }\n\n    void push(int\
    \ t) {\n        Node& node = _nodes[t];\n        if (!node.pending) return;\n\
    \        apply_all(t + 1, node.lazy);\n        apply_all(node.right, node.lazy);\n\
    \        node.pending = false;\n    }\n\n    void replace(int t, const Aggregate&\
    \ data) {\n        // Push before activation so past updates cannot reach the\
    \ new point.\n        int v = 0;\n        while (v != t) {\n            push(v);\n\
    \            v = t < _nodes[v].right ? v + 1 : _nodes[v].right;\n        }\n \
    \       _nodes[t].data = data;\n        for (v = _nodes[t].parent; v != -1; v\
    \ = _nodes[v].parent) pull(v);\n    }\n\n    enum class Cover { None, Partial,\
    \ Full };\n\n    static Cover cover(const Node& node, const point_type& l, const\
    \ point_type& r) {\n        if (!node.data.count) return Cover::None;\n      \
    \  bool full = true;\n        for (std::size_t j = 0; j < K; ++j) {\n        \
    \    if (node.hi[j] < l[j] || !(node.lo[j] < r[j])) return Cover::None;\n    \
    \        if (node.lo[j] < l[j] || !(node.hi[j] < r[j])) full = false;\n      \
    \  }\n        return full ? Cover::Full : Cover::Partial;\n    }\n\n    void update(int\
    \ t, const point_type& l, const point_type& r, const F& f) {\n        const Cover\
    \ c = cover(_nodes[t], l, r);\n        if (c == Cover::None) return;\n       \
    \ if (c == Cover::Full) return apply_all(t, f);\n        push(t);\n        update(t\
    \ + 1, l, r, f);\n        update(_nodes[t].right, l, r, f);\n        pull(t);\n\
    \    }\n\n    Aggregate query(int t, const point_type& l, const point_type& r)\
    \ const {\n        const Node& node = _nodes[t];\n        const Cover c = cover(node,\
    \ l, r);\n        if (c == Cover::None) return {};\n        if (c == Cover::Full)\
    \ return node.data;\n        auto result = combine(query(t + 1, l, r), query(node.right,\
    \ l, r));\n        // A pending parent action is newer than the actions below\
    \ it.\n        if (node.pending && result.count) result.value = AM::mapping(node.lazy,\
    \ result.value);\n        return result;\n    }\n\n    bool empty_box(const point_type&\
    \ l, const point_type& r) const {\n        bool skip = empty();\n        for (std::size_t\
    \ j = 0; j < K; ++j) {\n            assert(!(r[j] < l[j]));\n            if (!(l[j]\
    \ < r[j])) skip = true;\n        }\n        return skip;\n    }\n\n    int leaf(int\
    \ i) const {\n        assert(0 <= i && i < size());\n        return _leaf[i];\n\
    \    }\n\n   public:\n    template <class U = T>\n    explicit LazyKdTree(const\
    \ std::vector<point_type>& points, const std::vector<U>& values = {}) {\n    \
    \    assert(points.size() <= std::numeric_limits<int>::max() / 2);\n        assert(values.size()\
    \ <= points.size());\n        _leaf.resize(points.size());\n        if (empty())\
    \ return;\n        _nodes.resize(2 * size() - 1);\n        std::vector<int> ids(size());\n\
    \        std::iota(ids.begin(), ids.end(), 0);\n        build(0, 0, size(), 0,\
    \ ids, points, values);\n    }\n\n    int size() const { return int(_leaf.size());\
    \ }\n    bool empty() const { return _leaf.empty(); }\n    int active_count()\
    \ const { return empty() ? 0 : _nodes[0].data.count; }\n    bool active(int i)\
    \ const { return _nodes[leaf(i)].data.count != 0; }\n\n    template <class U =\
    \ T>\n    void set(int i, const U& value) {\n        replace(leaf(i), {make(value,\
    \ i), 1});\n    }\n\n    void erase(int i) { replace(leaf(i), {}); }\n\n    T\
    \ get(int i) const {\n        const int t = leaf(i);\n        if (!_nodes[t].data.count)\
    \ return AM::id();\n        T value = _nodes[t].data.value;\n        for (int\
    \ v = _nodes[t].parent; v != -1; v = _nodes[v].parent) {\n            if (_nodes[v].pending)\
    \ value = AM::mapping(_nodes[v].lazy, value);\n        }\n        return value;\n\
    \    }\n\n    void apply(const point_type& l, const point_type& r, const F& f)\
    \ {\n        if (!empty_box(l, r)) update(0, l, r, f);\n    }\n\n    T prod(const\
    \ point_type& l, const point_type& r) const {\n        return empty_box(l, r)\
    \ ? AM::id() : query(0, l, r).value;\n    }\n};\n\n}  // namespace m1une::ds\n\
    \n#endif  // M1UNE_DS_RANGE_QUERY_LAZY_KD_TREE_HPP\n"
  dependsOn:
  - acted_monoid/concept.hpp
  isVerificationFile: false
  path: ds/range_query/lazy_kd_tree.hpp
  requiredBy: []
  timestamp: '2026-12-24 01:33:37+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/range_query/lazy_kd_tree.test.cpp
documentation_of: ds/range_query/lazy_kd_tree.hpp
layout: document
title: Lazy K-d Tree
---

## Overview

`m1une::ds::LazyKdTree<AM, Coord, K>` applies a common action to active
points in a half-open box and returns the product of their values.
Register all possible point coordinates once. Activate points online with
`set` and deactivate them with `erase`. Each input position has its own
ID, so duplicate coordinates are supported.

For a sequence of insertions, read the queries first and append future
coordinates to `points`. Supply only the initial values. When processing
an insertion, call `set` on its assigned ID. Past actions have no effect on
the newly activated value. For reporting or nearest-neighbor queries see
[KdTree](https://m1une.github.io/m1une_library/ds/range_query/kd_tree.hpp).

## Requirements

- `Coord` defaults to `int` and `K` to `2`. Use a positive dimension,
  ordered coordinates and `point_type = std::array<Coord, K>`. A point `p`
  belongs to `[l, r)` if `l[j] <= p[j] < r[j]` for every dimension.
  Require `l[j] <= r[j]`. The number of registered points must be at most
  `INT_MAX / 2`.
- `AM` satisfies [IsActedMonoid](https://m1une.github.io/m1une_library/acted_monoid/concept.hpp)
  with a commutative product. `T` denotes `AM::value_type` and `F` denotes
  `AM::operator_type`. Actions are independent of position and distribute
  over the product. `op_comp(f, g)` applies `g` first.
- The constructor and `set` accept `T` directly. Other inputs use
  `AM::make(x)`, `AM::make(x, i)` with original ID `i`, or conversion to
  `T`, in that order.

## Methods

Let $N$ count registered points. For fixed dimension and constant-time
monoid operations the tree uses $O(N)$ space. A box operation visits $V$
nodes, including bounding-box checks. Median splits cycle through the
coordinates. In two dimensions a rectangle visits $O(\sqrt N)$ nodes,
in one dimension $O(\log N)$, and in fixed dimension $K>1$ the bound is
$O(N^{1-1/K})$. Construction uses `std::nth_element`.

| Method | Description | Time |
| --- | --- | --- |
| `template <class U = T> explicit LazyKdTree(const std::vector<point_type>& points, const std::vector<U>& values = {})` | Registers the points. The first `values.size()` IDs are active. The remaining IDs start inactive. | $O(N\log N)$ average |
| `int size() const` | Counts registered points. | $O(1)$ |
| `bool empty() const` | Tests whether zero points are registered. | $O(1)$ |
| `int active_count() const` | Counts currently active IDs. | $O(1)$ |
| `bool active(int i) const` | Tests whether ID `i` participates in queries. | $O(1)$ |
| `template <class U = T> void set(int i, const U& value)` | Activates ID `i` or overwrites its current value. | $O(\log N)$ |
| `void erase(int i)` | Deactivates ID `i`, including when already inactive. | $O(\log N)$ |
| `T get(int i) const` | Reads the value or returns `AM::id()` if inactive. | $O(\log N)$ |
| `void apply(const point_type& l, const point_type& r, const F& f)` | Updates active points in the box in place. | $O(V+1)$ |
| `T prod(const point_type& l, const point_type& r) const` | Aggregates active points in the box, returning the identity for an empty result. | $O(V+1)$ |

## Example

<!-- verify-run -->
```cpp
#include "ds/range_query/lazy_kd_tree.hpp"
#include "acted_monoid/range_affine_range_sum.hpp"
#include <cassert>
#include <vector>

int main() {
    using Sum = m1une::acted_monoid::RangeAffineRangeSum<long long>;
    using Tree = m1une::ds::LazyKdTree<Sum>;
    using Point = Tree::point_type;
    std::vector<Point> points = {Point{1, 2}, Point{4, 3}, Point{1, 2}};
    Tree tree(points, std::vector<int>{3, 5});
    tree.apply({0, 0}, {4, 4}, {2, 1});  // Only ID 0 is active in this box.
    tree.set(2, 10);
    assert(tree.prod({0, 0}, {4, 4}).sum == 17);
    tree.erase(0);
    assert(tree.active_count() == 2 && tree.get(2).sum == 10);
}
```
