---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: graph/graph.hpp
    title: Graph
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: graph/all.hpp
    title: Graph All
  - icon: ':heavy_check_mark:'
    path: graph/undirected.hpp
    title: Undirected Graph Algorithms
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/graph/graph_algorithms.test.cpp
    title: verify/graph/graph_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/range_edge_graph.test.cpp
    title: verify/graph/range_edge_graph.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree_decomposition_width_2.test.cpp
    title: verify/graph/tree_decomposition_width_2.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"graph/tree_decomposition_width_2.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <optional>\n#include <set>\n#include <vector>\n\n#line 1 \"graph/graph.hpp\"\
    \n\n\n\n#line 5 \"graph/graph.hpp\"\n#include <array>\n#include <cassert>\n#include\
    \ <limits>\n#include <utility>\n#line 10 \"graph/graph.hpp\"\n\nnamespace m1une\
    \ {\nnamespace graph {\n\ntemplate <class T = int>\nstruct Edge {\n    using cost_type\
    \ = T;\n\n    int from;\n    int to;\n    T cost;\n    int id;\n    bool alive;\n\
    \n    Edge() : from(-1), to(-1), cost(T()), id(-1), alive(true) {}\n    Edge(int\
    \ from_, int to_, T cost_ = T(1), int id_ = -1, bool alive_ = true)\n        :\
    \ from(from_), to(to_), cost(cost_), id(id_), alive(alive_) {}\n\n    int other(int\
    \ v) const {\n        assert(v == from || v == to);\n        return from ^ to\
    \ ^ v;\n    }\n};\n\ntemplate <class T = int>\nstruct Graph {\n    using edge_type\
    \ = Edge<T>;\n    using cost_type = T;\n\n   private:\n    struct EdgePositions\
    \ {\n        std::array<std::pair<int, int>, 2> value{};\n        int size = 0;\n\
    \n        void push_back(std::pair<int, int> position) {\n            assert(size\
    \ < 2);\n            value[size++] = position;\n        }\n    };\n\n    int _n;\n\
    \    int _edge_count;\n    std::vector<std::vector<edge_type>> _g;\n    std::vector<EdgePositions>\
    \ _edge_positions;\n\n   public:\n    Graph() : _n(0), _edge_count(0) {}\n   \
    \ explicit Graph(int n) : _n(n), _edge_count(0), _g(n) {\n        assert(0 <=\
    \ n);\n    }\n\n    int size() const {\n        return _n;\n    }\n\n    bool\
    \ empty() const {\n        return _n == 0;\n    }\n\n    int edge_count() const\
    \ {\n        return _edge_count;\n    }\n\n    int add_vertex() {\n        _g.emplace_back();\n\
    \        return _n++;\n    }\n\n    int add_directed_edge(int from, int to, T\
    \ cost = T(1)) {\n        assert(0 <= from && from < _n);\n        assert(0 <=\
    \ to && to < _n);\n        assert(_edge_count < std::numeric_limits<int>::max());\n\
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
    \ namespace graph\n}  // namespace m1une\n\n\n#line 10 \"graph/tree_decomposition_width_2.hpp\"\
    \n\nnamespace m1une::graph {\n\nstruct TreeDecompositionWidth2 {\n    int width\
    \ = -1;\n    int root = -1;\n    std::vector<std::vector<int>> bags;\n    std::vector<int>\
    \ parent;\n    std::vector<int> elimination_order;\n\n    Graph<> tree() const\
    \ {\n        Graph<> result(int(bags.size()));\n        for (int v : elimination_order)\
    \ {\n            if (parent[v] != -1) result.add_edge(v, parent[v]);\n       \
    \ }\n        return result;\n    }\n};\n\n// Each bag is indexed by the original\
    \ vertex eliminated at that step.\ntemplate <class T>\nstd::optional<TreeDecompositionWidth2>\
    \ tree_decomposition_width_2(const Graph<T>& g) {\n    const int n = g.size();\n\
    \    std::vector<std::set<int>> adj(n);\n    std::vector<int> leaves, pairs;\n\
    \    for (int v = 0; v < n; ++v) {\n        for (const auto& e : g[v]) {\n   \
    \         if (e.alive && e.to != v) adj[v].insert(e.to);\n        }\n        if\
    \ (adj[v].size() < 2) leaves.push_back(v);\n        else if (adj[v].size() ==\
    \ 2) pairs.push_back(v);\n    }\n    TreeDecompositionWidth2 result;\n    result.bags.resize(n);\n\
    \    result.elimination_order.reserve(n);\n    std::vector<int> rank(n);\n   \
    \ // Peel leaves first so a forest gets its optimal width of at most one.\n  \
    \  while (!leaves.empty() || !pairs.empty()) {\n        auto& ready = leaves.empty()\
    \ ? pairs : leaves;\n        const int v = ready.back();\n        ready.pop_back();\n\
    \        if (!result.bags[v].empty()) continue;  // A queued pair became a leaf.\n\
    \        rank[v] = int(result.elimination_order.size());\n        result.elimination_order.push_back(v);\n\
    \        auto& bag = result.bags[v];\n        bag.reserve(adj[v].size() + 1);\n\
    \        bag.push_back(v);\n        bag.insert(bag.end(), adj[v].begin(), adj[v].end());\n\
    \        result.width = std::max(result.width, int(adj[v].size()));\n\n      \
    \  // Suppressing a degree-two vertex is an edge contraction. A new\n        //\
    \ edge offsets both degree decreases, so no new vertex is ready.\n        bool\
    \ added = false;\n        if (bag.size() == 3) {\n            added = adj[bag[1]].insert(bag[2]).second;\n\
    \            if (added) adj[bag[2]].insert(bag[1]);\n        }\n        for (int\
    \ u : adj[v]) {\n            adj[u].erase(v);\n            if (!added) {\n   \
    \             if (adj[u].size() == 2) pairs.push_back(u);\n                else\
    \ if (adj[u].size() == 1) leaves.push_back(u);\n            }\n        }\n   \
    \     adj[v].clear();\n    }\n    if (int(result.elimination_order.size()) !=\
    \ n) return std::nullopt;\n    if (!n) return result;\n\n    // Remaining neighbors\
    \ form a clique. The first of them eliminated\n    // later has a bag containing\
    \ the entire separator.\n    result.root = result.elimination_order.back();\n\
    \    result.parent.resize(n, -1);\n    for (int v : result.elimination_order)\
    \ {\n        if (v == result.root) continue;\n        int p = result.root;  //\
    \ Connect roots of disjoint components.\n        for (int u : result.bags[v])\
    \ {\n            if (u != v && rank[u] < rank[p]) p = u;\n        }\n        result.parent[v]\
    \ = p;\n    }\n    return result;\n}\n\n}  // namespace m1une::graph\n\n\n"
  code: "#ifndef M1UNE_GRAPH_TREE_DECOMPOSITION_WIDTH_2_HPP\n#define M1UNE_GRAPH_TREE_DECOMPOSITION_WIDTH_2_HPP\
    \ 1\n\n#include <algorithm>\n#include <optional>\n#include <set>\n#include <vector>\n\
    \n#include \"graph.hpp\"\n\nnamespace m1une::graph {\n\nstruct TreeDecompositionWidth2\
    \ {\n    int width = -1;\n    int root = -1;\n    std::vector<std::vector<int>>\
    \ bags;\n    std::vector<int> parent;\n    std::vector<int> elimination_order;\n\
    \n    Graph<> tree() const {\n        Graph<> result(int(bags.size()));\n    \
    \    for (int v : elimination_order) {\n            if (parent[v] != -1) result.add_edge(v,\
    \ parent[v]);\n        }\n        return result;\n    }\n};\n\n// Each bag is\
    \ indexed by the original vertex eliminated at that step.\ntemplate <class T>\n\
    std::optional<TreeDecompositionWidth2> tree_decomposition_width_2(const Graph<T>&\
    \ g) {\n    const int n = g.size();\n    std::vector<std::set<int>> adj(n);\n\
    \    std::vector<int> leaves, pairs;\n    for (int v = 0; v < n; ++v) {\n    \
    \    for (const auto& e : g[v]) {\n            if (e.alive && e.to != v) adj[v].insert(e.to);\n\
    \        }\n        if (adj[v].size() < 2) leaves.push_back(v);\n        else\
    \ if (adj[v].size() == 2) pairs.push_back(v);\n    }\n    TreeDecompositionWidth2\
    \ result;\n    result.bags.resize(n);\n    result.elimination_order.reserve(n);\n\
    \    std::vector<int> rank(n);\n    // Peel leaves first so a forest gets its\
    \ optimal width of at most one.\n    while (!leaves.empty() || !pairs.empty())\
    \ {\n        auto& ready = leaves.empty() ? pairs : leaves;\n        const int\
    \ v = ready.back();\n        ready.pop_back();\n        if (!result.bags[v].empty())\
    \ continue;  // A queued pair became a leaf.\n        rank[v] = int(result.elimination_order.size());\n\
    \        result.elimination_order.push_back(v);\n        auto& bag = result.bags[v];\n\
    \        bag.reserve(adj[v].size() + 1);\n        bag.push_back(v);\n        bag.insert(bag.end(),\
    \ adj[v].begin(), adj[v].end());\n        result.width = std::max(result.width,\
    \ int(adj[v].size()));\n\n        // Suppressing a degree-two vertex is an edge\
    \ contraction. A new\n        // edge offsets both degree decreases, so no new\
    \ vertex is ready.\n        bool added = false;\n        if (bag.size() == 3)\
    \ {\n            added = adj[bag[1]].insert(bag[2]).second;\n            if (added)\
    \ adj[bag[2]].insert(bag[1]);\n        }\n        for (int u : adj[v]) {\n   \
    \         adj[u].erase(v);\n            if (!added) {\n                if (adj[u].size()\
    \ == 2) pairs.push_back(u);\n                else if (adj[u].size() == 1) leaves.push_back(u);\n\
    \            }\n        }\n        adj[v].clear();\n    }\n    if (int(result.elimination_order.size())\
    \ != n) return std::nullopt;\n    if (!n) return result;\n\n    // Remaining neighbors\
    \ form a clique. The first of them eliminated\n    // later has a bag containing\
    \ the entire separator.\n    result.root = result.elimination_order.back();\n\
    \    result.parent.resize(n, -1);\n    for (int v : result.elimination_order)\
    \ {\n        if (v == result.root) continue;\n        int p = result.root;  //\
    \ Connect roots of disjoint components.\n        for (int u : result.bags[v])\
    \ {\n            if (u != v && rank[u] < rank[p]) p = u;\n        }\n        result.parent[v]\
    \ = p;\n    }\n    return result;\n}\n\n}  // namespace m1une::graph\n\n#endif\
    \  // M1UNE_GRAPH_TREE_DECOMPOSITION_WIDTH_2_HPP\n"
  dependsOn:
  - graph/graph.hpp
  isVerificationFile: false
  path: graph/tree_decomposition_width_2.hpp
  requiredBy:
  - graph/undirected.hpp
  - graph/all.hpp
  timestamp: '2026-12-24 02:09:52+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/graph/tree_decomposition_width_2.test.cpp
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/graph_algorithms.test.cpp
documentation_of: graph/tree_decomposition_width_2.hpp
layout: document
title: Tree Decomposition of Width at Most Two
---

## Overview

`m1une::graph::tree_decomposition_width_2(g)` tests whether an undirected
graph has treewidth at most two. It returns a minimum-width decomposition
when successful and `std::nullopt` otherwise.

Each node of the decomposition tree holds a set of at most three original
vertices called a **bag**. Every vertex occurs in a bag, every edge has
both endpoints in some bag, and the bags containing a given vertex form
a connected subtree. These properties allow dynamic programming with
states indexed by the vertices in a bag.

## Requirements and output

Use [Graph<T>](https://m1une.github.io/m1une_library/graph/graph.hpp) with
undirected edges added by `add_edge`. Edge costs are ignored. The algorithm
skips inactive edges and loops, merges parallel edges, and leaves the graph
unchanged. Disconnected graphs are supported.

`TreeDecompositionWidth2` contains one bag per vertex. All IDs are zero-based.

| Member | Meaning |
| --- | --- |
| `int width` | Largest bag size minus one. The empty graph has width `-1`. |
| `int root` | Root bag ID, or `-1` for an empty graph. |
| `std::vector<std::vector<int>> bags` | `bags[v]` contains `v` followed by its remaining neighbors at elimination time. |
| `std::vector<int> parent` | Parent bag IDs, with `-1` at the root. Roots of other components attach to the last bag. |
| `std::vector<int> elimination_order` | Vertex and bag IDs in child-before-parent order, ready for bottom-up DP. |

## Functions and methods

Let $N$ be the vertex count and $M$ the number of stored edges. The
construction uses $O(N+M)$ extra space. The output occupies $O(N)$ space.

| Method | Description | Time |
| --- | --- | --- |
| `template <class T> std::optional<TreeDecompositionWidth2> tree_decomposition_width_2(const Graph<T>& g)` | Finds the decomposition or reports treewidth greater than two. | $O((N+M)\log(N+2))$ |
| `Graph<> TreeDecompositionWidth2::tree() const` | Builds a new undirected graph on the bag IDs from `parent`. | $O(N)$ |

## Construction

Remove isolated vertices and leaves first. When only vertices of degree
at least two remain, remove a degree-two vertex and join its neighbors.
This operation is equivalent to contracting an incident edge and simplifying
the graph. It preserves feasibility at width two. A nonempty graph of
minimum degree at least three cannot have treewidth at most two.

For reconstruction, attach each bag to the bag of its first subsequently
eliminated neighbor. That bag contains all remaining neighbors because
they form a clique. Eliminating leaves first also gives width one for
forests with edges and width zero for nonempty edgeless graphs.

## Example

<!-- verify-run -->
```cpp
#include "graph/tree_decomposition_width_2.hpp"
#include <cassert>

int main() {
    m1une::graph::Graph<> g(4);
    for (int i = 0; i < 4; ++i) g.add_edge(i, (i + 1) % 4);
    auto d = m1une::graph::tree_decomposition_width_2(g);
    assert(d && d->width == 2);
    for (int v : d->elimination_order) {
        assert(d->bags[v].front() == v);
    }
    assert(d->tree().edge_count() == 3);
    g.add_edge(0, 2);
    g.add_edge(1, 3);
    assert(!m1une::graph::tree_decomposition_width_2(g));
}
```
