---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: graph/graph.hpp
    title: Graph
  - icon: ':heavy_check_mark:'
    path: graph/tree/minimum_inversion_order.hpp
    title: Minimum Weighted Inversions on a Rooted Tree
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: graph/all.hpp
    title: Graph All
  - icon: ':heavy_check_mark:'
    path: graph/tree/all.hpp
    title: Tree All
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/graph/graph_algorithms.test.cpp
    title: verify/graph/graph_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/range_edge_graph.test.cpp
    title: verify/graph/range_edge_graph.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/minimum_inversion_order.test.cpp
    title: verify/graph/tree/minimum_inversion_order.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/tree_algorithms.test.cpp
    title: verify/graph/tree/tree_algorithms.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"graph/tree/zero_one_on_tree.hpp\"\n\n\n\n#include <cassert>\n\
    #include <utility>\n#include <vector>\n\n#line 1 \"graph/tree/minimum_inversion_order.hpp\"\
    \n\n\n\n#line 5 \"graph/tree/minimum_inversion_order.hpp\"\n#include <cstdint>\n\
    #include <limits>\n#include <numeric>\n#include <set>\n#line 11 \"graph/tree/minimum_inversion_order.hpp\"\
    \n\n#line 1 \"graph/graph.hpp\"\n\n\n\n#include <algorithm>\n#include <array>\n\
    #line 10 \"graph/graph.hpp\"\n\nnamespace m1une {\nnamespace graph {\n\ntemplate\
    \ <class T = int>\nstruct Edge {\n    using cost_type = T;\n\n    int from;\n\
    \    int to;\n    T cost;\n    int id;\n    bool alive;\n\n    Edge() : from(-1),\
    \ to(-1), cost(T()), id(-1), alive(true) {}\n    Edge(int from_, int to_, T cost_\
    \ = T(1), int id_ = -1, bool alive_ = true)\n        : from(from_), to(to_), cost(cost_),\
    \ id(id_), alive(alive_) {}\n\n    int other(int v) const {\n        assert(v\
    \ == from || v == to);\n        return from ^ to ^ v;\n    }\n};\n\ntemplate <class\
    \ T = int>\nstruct Graph {\n    using edge_type = Edge<T>;\n    using cost_type\
    \ = T;\n\n   private:\n    struct EdgePositions {\n        std::array<std::pair<int,\
    \ int>, 2> value{};\n        int size = 0;\n\n        void push_back(std::pair<int,\
    \ int> position) {\n            assert(size < 2);\n            value[size++] =\
    \ position;\n        }\n    };\n\n    int _n;\n    int _edge_count;\n    std::vector<std::vector<edge_type>>\
    \ _g;\n    std::vector<EdgePositions> _edge_positions;\n\n   public:\n    Graph()\
    \ : _n(0), _edge_count(0) {}\n    explicit Graph(int n) : _n(n), _edge_count(0),\
    \ _g(n) {\n        assert(0 <= n);\n    }\n\n    int size() const {\n        return\
    \ _n;\n    }\n\n    bool empty() const {\n        return _n == 0;\n    }\n\n \
    \   int edge_count() const {\n        return _edge_count;\n    }\n\n    int add_vertex()\
    \ {\n        _g.emplace_back();\n        return _n++;\n    }\n\n    int add_directed_edge(int\
    \ from, int to, T cost = T(1)) {\n        assert(0 <= from && from < _n);\n  \
    \      assert(0 <= to && to < _n);\n        assert(_edge_count < std::numeric_limits<int>::max());\n\
    \        int id = _edge_count++;\n        int idx = int(_g[from].size());\n  \
    \      _g[from].push_back(edge_type(from, to, cost, id));\n        _edge_positions.emplace_back();\n\
    \        _edge_positions.back().push_back({from, idx});\n        return id;\n\
    \    }\n\n    int add_edge(int u, int v, T cost = T(1)) {\n        assert(0 <=\
    \ u && u < _n);\n        assert(0 <= v && v < _n);\n        assert(_edge_count\
    \ < std::numeric_limits<int>::max());\n        int id = _edge_count++;\n     \
    \   int u_idx = int(_g[u].size());\n        _g[u].push_back(edge_type(u, v, cost,\
    \ id));\n        int v_idx = int(_g[v].size());\n        _g[v].push_back(edge_type(v,\
    \ u, cost, id));\n        _edge_positions.emplace_back();\n        _edge_positions.back().push_back({u,\
    \ u_idx});\n        _edge_positions.back().push_back({v, v_idx});\n        return\
    \ id;\n    }\n\n    // Rebuild the edge-id index after sorting, including both\
    \ arcs of a loop.\n    template <class Compare>\n    void sort_adjacency(Compare\
    \ comp) {\n        for (auto& arcs : _g) std::sort(arcs.begin(), arcs.end(), comp);\n\
    \        for (auto& positions : _edge_positions) positions.size = 0;\n       \
    \ for (int v = 0; v < _n; ++v) {\n            for (int i = 0; i < int(_g[v].size());\
    \ ++i) {\n                _edge_positions[_g[v][i].id].push_back({v, i});\n  \
    \          }\n        }\n    }\n\n    void set_edge_alive(int id, bool alive)\
    \ {\n        assert(0 <= id && id < _edge_count);\n        for (int i = 0; i <\
    \ _edge_positions[id].size; ++i) {\n            auto [v, idx] = _edge_positions[id].value[i];\n\
    \            _g[v][idx].alive = alive;\n        }\n    }\n\n    void erase_edge(int\
    \ id) {\n        set_edge_alive(id, false);\n    }\n\n    void revive_edge(int\
    \ id) {\n        set_edge_alive(id, true);\n    }\n\n    bool is_edge_alive(int\
    \ id) const {\n        assert(0 <= id && id < _edge_count);\n        assert(_edge_positions[id].size\
    \ != 0);\n        auto [v, idx] = _edge_positions[id].value[0];\n        return\
    \ _g[v][idx].alive;\n    }\n\n    const std::vector<edge_type>& operator[](int\
    \ v) const {\n        assert(0 <= v && v < _n);\n        return _g[v];\n    }\n\
    \n    std::vector<edge_type>& operator[](int v) {\n        assert(0 <= v && v\
    \ < _n);\n        return _g[v];\n    }\n\n    const std::vector<std::vector<edge_type>>&\
    \ adjacency() const {\n        return _g;\n    }\n\n    std::vector<std::vector<edge_type>>&\
    \ adjacency() {\n        return _g;\n    }\n\n    std::vector<edge_type> edges(bool\
    \ include_inactive = false) const {\n        std::vector<edge_type> result;\n\
    \        result.reserve(_edge_count);\n        std::vector<char> used(_edge_count,\
    \ false);\n        for (int v = 0; v < _n; v++) {\n            for (const auto&\
    \ e : _g[v]) {\n                if (!include_inactive && !e.alive) continue;\n\
    \                if (0 <= e.id && e.id < _edge_count) {\n                    if\
    \ (used[e.id]) continue;\n                    used[e.id] = true;\n           \
    \     }\n                result.push_back(e);\n            }\n        }\n    \
    \    return result;\n    }\n\n    Graph reversed() const {\n        Graph result(_n);\n\
    \        result._edge_count = _edge_count;\n        result._edge_positions.assign(_edge_count,\
    \ {});\n        for (int v = 0; v < _n; v++) {\n            for (const auto& e\
    \ : _g[v]) {\n                int idx = int(result._g[e.to].size());\n       \
    \         result._g[e.to].push_back(edge_type(e.to, e.from, e.cost, e.id, e.alive));\n\
    \                if (0 <= e.id && e.id < _edge_count) result._edge_positions[e.id].push_back({e.to,\
    \ idx});\n            }\n        }\n        return result;\n    }\n};\n\n}  //\
    \ namespace graph\n}  // namespace m1une\n\n\n#line 13 \"graph/tree/minimum_inversion_order.hpp\"\
    \n\nnamespace m1une::tree {\n\nstruct MinimumInversionOrder {\n    __int128_t\
    \ cost = 0;\n    std::vector<int> order;\n};\n\nnamespace internal {\n\n// Only\
    \ the parent relation matters here. Do not accumulate edge costs.\ntemplate <class\
    \ T>\nstd::vector<int> inversion_parents(const m1une::graph::Graph<T>& graph,\
    \ int root) {\n    const int n = graph.size();\n    if (n == 0) return {};\n \
    \   assert(0 <= root && root < n);\n    assert(int(graph.edges().size()) == n\
    \ - 1);\n    std::vector<int> parent(n, -2), stack = {root};\n    parent[root]\
    \ = -1;\n    while (!stack.empty()) {\n        const int v = stack.back();\n \
    \       stack.pop_back();\n        for (const auto& e : graph[v]) {\n        \
    \    if (!e.alive || parent[e.to] != -2) continue;\n            parent[e.to] =\
    \ v;\n            stack.push_back(e.to);\n        }\n    }\n    return parent;\n\
    }\n\ntemplate <bool Restore, class Weights>\nMinimumInversionOrder merge_inversion_groups(const\
    \ std::vector<int>& parent, Weights weights) {\n    assert(parent.size() <= std::numeric_limits<int>::max());\n\
    \    const int n = int(parent.size());\n    if (n == 0) return {};\n    int root\
    \ = -1;\n    std::vector<long long> c(n), d(n);\n    std::vector<int> leader(n),\
    \ tail, next;\n    std::iota(leader.begin(), leader.end(), 0);\n    if constexpr\
    \ (Restore) {\n        tail = leader;\n        next.assign(n, -1);\n    }\n\n\
    \    // Put larger c/d first. All d=0 groups can go first, including (0,0).\n\
    \    // Treating (0,0) as tied with every ratio would break strict ordering.\n\
    \    auto before = [&](int u, int v) {\n        if ((d[u] == 0) != (d[v] == 0))\
    \ return d[u] == 0;\n        const __int128_t lhs = __int128_t(c[u]) * d[v];\n\
    \        const __int128_t rhs = __int128_t(c[v]) * d[u];\n        return lhs !=\
    \ rhs ? lhs > rhs : u < v;\n    };\n    std::set<int, decltype(before)> groups(before);\n\
    \    for (int v = 0; v < n; ++v) {\n        const auto [cv, dv] = weights(v);\n\
    \        assert(0 <= cv && 0 <= dv);\n        assert(cv <= std::numeric_limits<long\
    \ long>::max());\n        assert(dv <= std::numeric_limits<long long>::max());\n\
    \        c[v] = cv;\n        d[v] = dv;\n        if (parent[v] == -1) {\n    \
    \        assert(root == -1);\n            root = v;\n        } else {\n      \
    \      assert(0 <= parent[v] && parent[v] < n && parent[v] != v);\n          \
    \  groups.insert(v);\n        }\n    }\n    assert(root != -1);\n\n    auto find\
    \ = [&](int v) {\n        while (leader[v] != v) {\n            leader[v] = leader[leader[v]];\n\
    \            v = leader[v];\n        }\n        return v;\n    };\n    MinimumInversionOrder\
    \ result;\n    while (!groups.empty()) {\n        const int v = *groups.begin();\n\
    \        groups.erase(groups.begin());\n        const int p = find(parent[v]);\n\
    \        assert(p != v);\n        // Remove p before changing the ratio used by\
    \ the set comparator.\n        if (p != root) groups.erase(p);\n        result.cost\
    \ += __int128_t(d[p]) * c[v];\n        assert(c[p] <= std::numeric_limits<long\
    \ long>::max() - c[v]);\n        assert(d[p] <= std::numeric_limits<long long>::max()\
    \ - d[v]);\n        c[p] += c[v];\n        d[p] += d[v];\n        leader[v] =\
    \ p;\n        if constexpr (Restore) {\n            next[tail[p]] = v;\n     \
    \       tail[p] = tail[v];\n        }\n        if (p != root) groups.insert(p);\n\
    \    }\n    if constexpr (Restore) {\n        result.order.reserve(n);\n     \
    \   for (int v = root; v != -1; v = next[v]) result.order.push_back(v);\n    }\n\
    \    return result;\n}\n\n}  // namespace internal\n\n// Minimize sum_{i<j} d[order[i]]\
    \ * c[order[j]] with parents before children.\ntemplate <class Weight = long long>\n\
    MinimumInversionOrder minimum_inversion_order(\n    const std::vector<int>& parent,\
    \ const std::vector<Weight>& c, const std::vector<Weight>& d\n) {\n    static_assert(std::numeric_limits<Weight>::is_integer);\n\
    \    assert(c.size() == parent.size() && d.size() == parent.size());\n    return\
    \ internal::merge_inversion_groups<true>(parent, [&](int v) {\n        return\
    \ std::pair<Weight, Weight>{c[v], d[v]};\n    });\n}\n\ntemplate <class T, class\
    \ Weight = long long>\nMinimumInversionOrder minimum_inversion_order(\n    const\
    \ m1une::graph::Graph<T>& graph, const std::vector<Weight>& c,\n    const std::vector<Weight>&\
    \ d, int root = 0\n) {\n    return minimum_inversion_order(internal::inversion_parents(graph,\
    \ root), c, d);\n}\n\n}  // namespace m1une::tree\n\n\n#line 9 \"graph/tree/zero_one_on_tree.hpp\"\
    \n\nnamespace m1une::tree {\n\ninline long long zero_one_on_tree(const std::vector<int>&\
    \ parent,\n                                  const std::vector<int>& value) {\n\
    \    assert(value.size() == parent.size());\n    auto result = internal::merge_inversion_groups<false>(parent,\
    \ [&](int v) {\n        assert(value[v] == 0 || value[v] == 1);\n        return\
    \ std::pair<int, int>{1 - value[v], value[v]};\n    });\n    return static_cast<long\
    \ long>(result.cost);\n}\n\ntemplate <class T>\nlong long zero_one_on_tree(const\
    \ m1une::graph::Graph<T>& graph,\n                           const std::vector<int>&\
    \ value, int root = 0) {\n    return zero_one_on_tree(internal::inversion_parents(graph,\
    \ root), value);\n}\n\n}  // namespace m1une::tree\n\n\n"
  code: "#ifndef M1UNE_TREE_ZERO_ONE_ON_TREE_HPP\n#define M1UNE_TREE_ZERO_ONE_ON_TREE_HPP\
    \ 1\n\n#include <cassert>\n#include <utility>\n#include <vector>\n\n#include \"\
    minimum_inversion_order.hpp\"\n\nnamespace m1une::tree {\n\ninline long long zero_one_on_tree(const\
    \ std::vector<int>& parent,\n                                  const std::vector<int>&\
    \ value) {\n    assert(value.size() == parent.size());\n    auto result = internal::merge_inversion_groups<false>(parent,\
    \ [&](int v) {\n        assert(value[v] == 0 || value[v] == 1);\n        return\
    \ std::pair<int, int>{1 - value[v], value[v]};\n    });\n    return static_cast<long\
    \ long>(result.cost);\n}\n\ntemplate <class T>\nlong long zero_one_on_tree(const\
    \ m1une::graph::Graph<T>& graph,\n                           const std::vector<int>&\
    \ value, int root = 0) {\n    return zero_one_on_tree(internal::inversion_parents(graph,\
    \ root), value);\n}\n\n}  // namespace m1une::tree\n\n#endif  // M1UNE_TREE_ZERO_ONE_ON_TREE_HPP\n"
  dependsOn:
  - graph/tree/minimum_inversion_order.hpp
  - graph/graph.hpp
  isVerificationFile: false
  path: graph/tree/zero_one_on_tree.hpp
  requiredBy:
  - graph/all.hpp
  - graph/tree/all.hpp
  timestamp: '2026-12-23 15:15:07+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/tree/minimum_inversion_order.test.cpp
  - verify/graph/tree/tree_algorithms.test.cpp
  - verify/graph/graph_algorithms.test.cpp
documentation_of: graph/tree/zero_one_on_tree.hpp
layout: document
title: 01 on Tree
---

## Overview

Each vertex of a rooted tree is labeled `0` or `1`. Consider every ordering of
the vertices in which each parent appears before its children. This header
computes the minimum possible number of inversions in the resulting binary
sequence.

For general weights or to recover an optimal order, use
[`minimum_inversion_order`](https://m1une.github.io/m1une_library/graph/tree/minimum_inversion_order.hpp)
with `c[v] = 1 - value[v]` and `d[v] = value[v]`. The binary helper skips
the storage for recovering the order.

The algorithm maintains contracted vertex groups. A non-root group with the
largest ratio

$$
\frac{\text{number of zeros}}{\text{number of ones}}
$$

is appended to its current parent group. A group containing no ones has
infinite ratio. A set maintains the ratios, and a disjoint-set structure finds
the current parent group after contractions.

## Interface

```cpp
long long zero_one_on_tree(
    const std::vector<int>& parent,
    const std::vector<int>& value);

template <class T>
long long zero_one_on_tree(
    const m1une::graph::Graph<T>& graph,
    const std::vector<int>& value,
    int root = 0);
```

The parent-array overload uses zero-based vertices. Exactly one vertex must
have parent `-1`; every other entry must be a valid parent and the resulting
directed edges must form a tree. Each entry of `value` must be `0` or `1`.

The graph overload expects a connected undirected tree built with `add_edge`.
Inactive edges are ignored. For an empty graph it returns `0` without using
`root`.

## Complexity

| Function | Time | Extra memory |
| --- | --- | --- |
| `zero_one_on_tree(parent, value)` | $O(N \log N)$ | $O(N)$ |
| `zero_one_on_tree(graph, value, root)` | $O(N \log N)$ | $O(N)$ |

The answer can be quadratic in $N$, so the return type is `long long`. Neither
overload mutates its arguments.

## Example

```cpp
#include "graph/tree/zero_one_on_tree.hpp"
#include <iostream>
#include <vector>

int main() {
    std::vector<int> parent = {-1, 0, 0, 1, 2, 2};
    std::vector<int> value = {0, 1, 1, 0, 0, 0};

    std::cout << m1une::tree::zero_one_on_tree(parent, value) << '\n';
}
```
