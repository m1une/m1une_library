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
    path: graph/tree/all.hpp
    title: Tree All
  - icon: ':heavy_check_mark:'
    path: graph/tree/tree.hpp
    title: Tree
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/graph/graph_algorithms.test.cpp
    title: verify/graph/graph_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/range_edge_graph.test.cpp
    title: verify/graph/range_edge_graph.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/tree_algorithms.test.cpp
    title: verify/graph/tree/tree_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/tree_diameter.test.cpp
    title: verify/graph/tree/tree_diameter.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"graph/tree/diameter.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <cassert>\n#include <utility>\n#include <vector>\n\n#line 1 \"graph/graph.hpp\"\
    \n\n\n\n#line 5 \"graph/graph.hpp\"\n#include <array>\n#line 7 \"graph/graph.hpp\"\
    \n#include <limits>\n#line 10 \"graph/graph.hpp\"\n\nnamespace m1une {\nnamespace\
    \ graph {\n\ntemplate <class T = int>\nstruct Edge {\n    using cost_type = T;\n\
    \n    int from;\n    int to;\n    T cost;\n    int id;\n    bool alive;\n\n  \
    \  Edge() : from(-1), to(-1), cost(T()), id(-1), alive(true) {}\n    Edge(int\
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
    \ namespace graph\n}  // namespace m1une\n\n\n#line 10 \"graph/tree/diameter.hpp\"\
    \n\nnamespace m1une {\nnamespace tree {\n\ntemplate <class T = int>\nstruct TreeDiameter\
    \ {\n    T cost;\n    int edge_count;\n    int from;\n    int to;\n    std::vector<int>\
    \ vertices;\n    std::vector<int> edge_ids;\n\n    bool empty() const {\n    \
    \    return vertices.empty();\n    }\n};\n\ntemplate <class T>\nTreeDiameter<T>\
    \ tree_diameter(const m1une::graph::Graph<T>& g) {\n    int n = g.size();\n  \
    \  TreeDiameter<T> best;\n    best.cost = T(0);\n    best.edge_count = 0;\n  \
    \  best.from = -1;\n    best.to = -1;\n    if (n == 0) return best;\n\n    //\
    \ Each component gets two sweeps. Reuse the same storage across components.\n\
    \    std::vector<char> seen(n, 0);\n    std::vector<T> dist(n, T(0));\n    std::vector<int>\
    \ parent(n), parent_edge(n), stack;\n    auto farthest = [&](int source, char\
    \ sweep) {\n        int far = source;\n        stack.push_back(source);\n    \
    \    seen[source] = sweep;\n        dist[source] = T(0);\n        parent[source]\
    \ = -1;\n        while (!stack.empty()) {\n            int v = stack.back();\n\
    \            stack.pop_back();\n            if (dist[far] < dist[v]) far = v;\n\
    \            for (const auto& e : g[v]) {\n                if (!e.alive || seen[e.to]\
    \ == sweep) continue;\n                seen[e.to] = sweep;\n                dist[e.to]\
    \ = dist[v] + e.cost;\n                parent[e.to] = v;\n                parent_edge[e.to]\
    \ = e.id;\n                stack.push_back(e.to);\n            }\n        }\n\
    \        return far;\n    };\n    for (int start = 0; start < n; start++) {\n\
    \        if (seen[start]) continue;\n        int a = farthest(start, 1);\n   \
    \     int b = farthest(a, 2);\n        T cost = dist[b];\n        if (best.from\
    \ != -1 && !(best.cost < cost)) continue;\n\n        best.cost = cost;\n     \
    \   best.from = a;\n        best.to = b;\n        best.vertices.clear();\n   \
    \     best.edge_ids.clear();\n        for (int v = b; v != -1; v = parent[v])\
    \ {\n            best.vertices.push_back(v);\n            if (v != a) best.edge_ids.push_back(parent_edge[v]);\n\
    \        }\n        std::reverse(best.vertices.begin(), best.vertices.end());\n\
    \        std::reverse(best.edge_ids.begin(), best.edge_ids.end());\n        best.edge_count\
    \ = int(best.edge_ids.size());\n    }\n\n    return best;\n}\n\n// For a connected\
    \ tree with nonnegative integral weights, two distinct\n// vertices form a diameter\
    \ exactly when they belong to different groups.\ntemplate <class T>\nstd::vector<std::vector<int>>\
    \ tree_diameter_groups(const m1une::graph::Graph<T>& g) {\n    std::vector<std::vector<int>>\
    \ groups;\n    if (g.empty()) return groups;\n    const auto d = tree_diameter(g);\n\
    \    if (d.cost == T(0)) {\n        for (int v = 0; v < g.size(); ++v) groups.emplace_back(1,\
    \ v);\n        return groups;\n    }\n\n    // Collect the vertices at the specified\
    \ distance in one branch.\n    struct State {\n        int v, parent;\n      \
    \  T remaining;\n    };\n    std::vector<State> stack;\n    auto collect = [&](int\
    \ start, int parent, T distance) {\n        std::vector<int> ends;\n        stack.push_back({start,\
    \ parent, distance});\n        while (!stack.empty()) {\n            auto [v,\
    \ p, rem] = stack.back();\n            stack.pop_back();\n            if (rem\
    \ == T(0)) ends.push_back(v);\n            for (const auto& e : g[v]) {\n    \
    \            if (!e.alive || e.to == p || rem < e.cost) continue;\n          \
    \      stack.push_back({e.to, v, T(rem - e.cost)});\n            }\n        }\n\
    \        if (!ends.empty()) groups.push_back(std::move(ends));\n    };\n\n   \
    \ // Compare the two remaining lengths without doubling any distance.\n    T left\
    \ = T(0);\n    for (int i = 0; i < d.edge_count; ++i) {\n        const int v =\
    \ d.vertices[i];\n        if (left == d.cost - left) {\n            // Zero-weight\
    \ edges can join multiple vertices at the center.\n            std::vector<std::pair<int,\
    \ int>> center;\n            center.emplace_back(v, -1);\n            while (!center.empty())\
    \ {\n                auto [u, p] = center.back();\n                center.pop_back();\n\
    \                for (const auto& e : g[u]) {\n                    if (!e.alive\
    \ || e.to == p) continue;\n                    if (e.cost == T(0)) center.emplace_back(e.to,\
    \ u);\n                    else if (e.cost <= left) collect(e.to, u, left - e.cost);\n\
    \                }\n            }\n            return groups;\n        }\n   \
    \     for (const auto& e : g[v]) {\n            if (e.id != d.edge_ids[i]) continue;\n\
    \            T next = left + e.cost;\n            if (d.cost - next < next) {\n\
    \                // The midpoint lies strictly inside this edge.\n           \
    \     collect(v, e.to, left);\n                collect(e.to, v, d.cost - next);\n\
    \                return groups;\n            }\n            left = next;\n   \
    \         break;\n        }\n    }\n    assert(false);\n    return groups;\n}\n\
    \n}  // namespace tree\n}  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_TREE_DIAMETER_HPP\n#define M1UNE_TREE_DIAMETER_HPP 1\n\n#include\
    \ <algorithm>\n#include <cassert>\n#include <utility>\n#include <vector>\n\n#include\
    \ \"../graph.hpp\"\n\nnamespace m1une {\nnamespace tree {\n\ntemplate <class T\
    \ = int>\nstruct TreeDiameter {\n    T cost;\n    int edge_count;\n    int from;\n\
    \    int to;\n    std::vector<int> vertices;\n    std::vector<int> edge_ids;\n\
    \n    bool empty() const {\n        return vertices.empty();\n    }\n};\n\ntemplate\
    \ <class T>\nTreeDiameter<T> tree_diameter(const m1une::graph::Graph<T>& g) {\n\
    \    int n = g.size();\n    TreeDiameter<T> best;\n    best.cost = T(0);\n   \
    \ best.edge_count = 0;\n    best.from = -1;\n    best.to = -1;\n    if (n == 0)\
    \ return best;\n\n    // Each component gets two sweeps. Reuse the same storage\
    \ across components.\n    std::vector<char> seen(n, 0);\n    std::vector<T> dist(n,\
    \ T(0));\n    std::vector<int> parent(n), parent_edge(n), stack;\n    auto farthest\
    \ = [&](int source, char sweep) {\n        int far = source;\n        stack.push_back(source);\n\
    \        seen[source] = sweep;\n        dist[source] = T(0);\n        parent[source]\
    \ = -1;\n        while (!stack.empty()) {\n            int v = stack.back();\n\
    \            stack.pop_back();\n            if (dist[far] < dist[v]) far = v;\n\
    \            for (const auto& e : g[v]) {\n                if (!e.alive || seen[e.to]\
    \ == sweep) continue;\n                seen[e.to] = sweep;\n                dist[e.to]\
    \ = dist[v] + e.cost;\n                parent[e.to] = v;\n                parent_edge[e.to]\
    \ = e.id;\n                stack.push_back(e.to);\n            }\n        }\n\
    \        return far;\n    };\n    for (int start = 0; start < n; start++) {\n\
    \        if (seen[start]) continue;\n        int a = farthest(start, 1);\n   \
    \     int b = farthest(a, 2);\n        T cost = dist[b];\n        if (best.from\
    \ != -1 && !(best.cost < cost)) continue;\n\n        best.cost = cost;\n     \
    \   best.from = a;\n        best.to = b;\n        best.vertices.clear();\n   \
    \     best.edge_ids.clear();\n        for (int v = b; v != -1; v = parent[v])\
    \ {\n            best.vertices.push_back(v);\n            if (v != a) best.edge_ids.push_back(parent_edge[v]);\n\
    \        }\n        std::reverse(best.vertices.begin(), best.vertices.end());\n\
    \        std::reverse(best.edge_ids.begin(), best.edge_ids.end());\n        best.edge_count\
    \ = int(best.edge_ids.size());\n    }\n\n    return best;\n}\n\n// For a connected\
    \ tree with nonnegative integral weights, two distinct\n// vertices form a diameter\
    \ exactly when they belong to different groups.\ntemplate <class T>\nstd::vector<std::vector<int>>\
    \ tree_diameter_groups(const m1une::graph::Graph<T>& g) {\n    std::vector<std::vector<int>>\
    \ groups;\n    if (g.empty()) return groups;\n    const auto d = tree_diameter(g);\n\
    \    if (d.cost == T(0)) {\n        for (int v = 0; v < g.size(); ++v) groups.emplace_back(1,\
    \ v);\n        return groups;\n    }\n\n    // Collect the vertices at the specified\
    \ distance in one branch.\n    struct State {\n        int v, parent;\n      \
    \  T remaining;\n    };\n    std::vector<State> stack;\n    auto collect = [&](int\
    \ start, int parent, T distance) {\n        std::vector<int> ends;\n        stack.push_back({start,\
    \ parent, distance});\n        while (!stack.empty()) {\n            auto [v,\
    \ p, rem] = stack.back();\n            stack.pop_back();\n            if (rem\
    \ == T(0)) ends.push_back(v);\n            for (const auto& e : g[v]) {\n    \
    \            if (!e.alive || e.to == p || rem < e.cost) continue;\n          \
    \      stack.push_back({e.to, v, T(rem - e.cost)});\n            }\n        }\n\
    \        if (!ends.empty()) groups.push_back(std::move(ends));\n    };\n\n   \
    \ // Compare the two remaining lengths without doubling any distance.\n    T left\
    \ = T(0);\n    for (int i = 0; i < d.edge_count; ++i) {\n        const int v =\
    \ d.vertices[i];\n        if (left == d.cost - left) {\n            // Zero-weight\
    \ edges can join multiple vertices at the center.\n            std::vector<std::pair<int,\
    \ int>> center;\n            center.emplace_back(v, -1);\n            while (!center.empty())\
    \ {\n                auto [u, p] = center.back();\n                center.pop_back();\n\
    \                for (const auto& e : g[u]) {\n                    if (!e.alive\
    \ || e.to == p) continue;\n                    if (e.cost == T(0)) center.emplace_back(e.to,\
    \ u);\n                    else if (e.cost <= left) collect(e.to, u, left - e.cost);\n\
    \                }\n            }\n            return groups;\n        }\n   \
    \     for (const auto& e : g[v]) {\n            if (e.id != d.edge_ids[i]) continue;\n\
    \            T next = left + e.cost;\n            if (d.cost - next < next) {\n\
    \                // The midpoint lies strictly inside this edge.\n           \
    \     collect(v, e.to, left);\n                collect(e.to, v, d.cost - next);\n\
    \                return groups;\n            }\n            left = next;\n   \
    \         break;\n        }\n    }\n    assert(false);\n    return groups;\n}\n\
    \n}  // namespace tree\n}  // namespace m1une\n\n#endif  // M1UNE_TREE_DIAMETER_HPP\n"
  dependsOn:
  - graph/graph.hpp
  isVerificationFile: false
  path: graph/tree/diameter.hpp
  requiredBy:
  - graph/all.hpp
  - graph/tree/all.hpp
  - graph/tree/tree.hpp
  timestamp: '2026-12-24 15:15:53+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/tree/tree_diameter.test.cpp
  - verify/graph/tree/tree_algorithms.test.cpp
  - verify/graph/graph_algorithms.test.cpp
documentation_of: graph/tree/diameter.hpp
layout: document
title: Tree Diameter
---

## Overview

`tree_diameter(g)` returns a longest path in an undirected tree. It also works
on a forest and returns the longest diameter among its connected components.

The input uses `m1une::graph::Graph<T>` and should be built with `add_edge`.
Inactive edges are ignored.

For weighted trees, edge costs should be non-negative. The algorithm uses
two iterative traversals per component and reuses its arrays across the
forest. With $N$ vertices and $M$ stored edges, including inactive edges,
it takes $O(N+M)$ time and $O(N)$ extra space. For a forest with no inactive
edges, the time is $O(N)$ even if every vertex is isolated.

## Result

`TreeDiameter<T>` contains:

| Member | Description |
| --- | --- |
| `cost` | Sum of edge costs on the diameter path. |
| `edge_count` | Number of edges on the restored path. |
| `from`, `to` | Endpoints of the path, or `-1` for an empty graph. |
| `vertices` | Vertices on the path from `from` to `to`. |
| `edge_ids` | Edge ids on the path from `from` to `to`. |
| `empty()` | Returns whether no path vertices exist. |

## Function

| Function | Description | Complexity |
| --- | --- | --- |
| `template <class T> TreeDiameter<T> tree_diameter(const m1une::graph::Graph<T>& g)` | Finds a diameter path. | $O(N+M)$ |
| `template <class T> std::vector<std::vector<int>> tree_diameter_groups(const m1une::graph::Graph<T>& g)` | Groups all possible endpoints in a connected tree. | $O(N+M)$ |

## Counting diameter pairs

For a connected tree with nonnegative integral weights, two different
vertices form a diameter exactly when both appear in the output and belong
to different groups. Each group contains the farthest vertices of one
branch at the midpoint, treating zero-length edges there as one center.
A midpoint inside an edge gives two groups. Diameter zero gives one
singleton per vertex. Empty input gives no groups. Extra space is $O(N)$.

<!-- verify-run -->
```cpp
#include "graph/tree/diameter.hpp"
#include <cassert>
int main() {
    m1une::graph::Graph<> g(4);
    for (int v = 1; v < 4; ++v) g.add_edge(0, v);
    std::vector<int> color = {0, 1, 1, 2}, seen(3);
    long long pairs = 0;
    for (const auto& group : m1une::tree::tree_diameter_groups(g)) {
        for (int v : group) pairs += seen[color[v]];
        for (int v : group) ++seen[color[v]];
    }
    assert(pairs == 1);
}
```

## Example

```cpp
#include "graph/graph.hpp"
#include "graph/tree/diameter.hpp"
#include <iostream>

int main() {
    m1une::graph::Graph<int> g(4);
    g.add_edge(0, 1, 2);
    g.add_edge(1, 2, 3);
    g.add_edge(1, 3, 4);

    auto diameter = m1une::tree::tree_diameter(g);
    std::cout << diameter.cost << "\n"; // 7
}
```
