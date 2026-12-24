---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: graph/graph.hpp
    title: Graph
  - icon: ':heavy_check_mark:'
    path: graph/scc.hpp
    title: Strongly Connected Components
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: graph/all.hpp
    title: Graph All
  - icon: ':heavy_check_mark:'
    path: graph/directed.hpp
    title: Directed Graph Algorithms
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/graph/graph_algorithms.test.cpp
    title: verify/graph/graph_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/order_constraints.test.cpp
    title: verify/graph/order_constraints.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/range_edge_graph.test.cpp
    title: verify/graph/range_edge_graph.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"graph/order_constraints.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <cassert>\n#include <optional>\n#include <vector>\n\n#line 1 \"graph/scc.hpp\"\
    \n\n\n\n#line 6 \"graph/scc.hpp\"\n#include <cstddef>\n#include <utility>\n#line\
    \ 9 \"graph/scc.hpp\"\n\n#line 1 \"graph/graph.hpp\"\n\n\n\n#line 5 \"graph/graph.hpp\"\
    \n#include <array>\n#line 7 \"graph/graph.hpp\"\n#include <limits>\n#line 10 \"\
    graph/graph.hpp\"\n\nnamespace m1une {\nnamespace graph {\n\ntemplate <class T\
    \ = int>\nstruct Edge {\n    using cost_type = T;\n\n    int from;\n    int to;\n\
    \    T cost;\n    int id;\n    bool alive;\n\n    Edge() : from(-1), to(-1), cost(T()),\
    \ id(-1), alive(true) {}\n    Edge(int from_, int to_, T cost_ = T(1), int id_\
    \ = -1, bool alive_ = true)\n        : from(from_), to(to_), cost(cost_), id(id_),\
    \ alive(alive_) {}\n\n    int other(int v) const {\n        assert(v == from ||\
    \ v == to);\n        return from ^ to ^ v;\n    }\n};\n\ntemplate <class T = int>\n\
    struct Graph {\n    using edge_type = Edge<T>;\n    using cost_type = T;\n\n \
    \  private:\n    struct EdgePositions {\n        std::array<std::pair<int, int>,\
    \ 2> value{};\n        int size = 0;\n\n        void push_back(std::pair<int,\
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
    \ namespace graph\n}  // namespace m1une\n\n\n#line 11 \"graph/scc.hpp\"\n\nnamespace\
    \ m1une {\nnamespace graph {\n\nstruct SccResult {\n    int count;\n    std::vector<int>\
    \ comp;\n    std::vector<std::vector<int>> groups;\n\n    bool same(int u, int\
    \ v) const {\n        assert(0 <= u && u < int(comp.size()));\n        assert(0\
    \ <= v && v < int(comp.size()));\n        return comp[u] == comp[v];\n    }\n\n\
    \    template <class T>\n    Graph<int> dag(const Graph<T>& g) const {\n     \
    \   assert(int(comp.size()) == g.size());\n        // Deduplicate while scanning\
    \ each component. Store only distinct edges.\n        std::vector<int> last(count,\
    \ -1), offset(count + 1), to;\n        bool sorted = true;\n        for (int a\
    \ = 0; a < count; ++a) {\n            int previous = -1;\n            for (int\
    \ v : groups[a]) {\n                for (const auto& e : g[v]) {\n           \
    \         if (!e.alive) continue;\n                    int b = comp[e.to];\n \
    \                   if (a == b || last[b] == a) continue;\n                  \
    \  last[b] = a;\n                    if (previous > b) sorted = false;\n     \
    \               previous = b;\n                    to.push_back(b);\n        \
    \        }\n            }\n            offset[a + 1] = int(to.size());\n     \
    \   }\n\n        if (!sorted) {\n            // Group sources by destination,\
    \ then scatter in increasing\n            // destination order to retain lexicographic\
    \ edge IDs.\n            std::fill(last.begin(), last.end(), 0);\n           \
    \ for (int b : to) ++last[b];\n            for (int b = 1; b < count; ++b) last[b]\
    \ += last[b - 1];\n            std::vector<int> from(to.size());\n           \
    \ for (int a = 0; a < count; ++a) {\n                for (int i = offset[a]; i\
    \ < offset[a + 1]; ++i) from[--last[to[i]]] = a;\n            }\n            auto\
    \ cursor = offset;\n            for (int b = 0; b < count; ++b) {\n          \
    \      int end = b + 1 < count ? last[b + 1] : int(to.size());\n             \
    \   for (int i = last[b]; i < end; ++i) to[cursor[from[i]]++] = b;\n         \
    \   }\n        }\n        Graph<int> result(count);\n        for (int a = 0; a\
    \ < count; ++a) {\n            for (int i = offset[a]; i < offset[a + 1]; ++i)\
    \ result.add_directed_edge(a, to[i]);\n        }\n        return result;\n   \
    \ }\n};\n\ntemplate <class T>\nSccResult strongly_connected_components(const Graph<T>&\
    \ g) {\n    const int n = g.size();\n    std::vector<std::vector<int>> reverse_graph(n);\n\
    \    for (int vertex = 0; vertex < n; vertex++) {\n        for (const auto& edge\
    \ : g[vertex]) {\n            if (edge.alive) reverse_graph[edge.to].push_back(vertex);\n\
    \        }\n    }\n\n    std::vector<char> seen(n, false);\n    std::vector<int>\
    \ order;\n    order.reserve(n);\n    std::vector<std::pair<int, std::size_t>>\
    \ dfs_stack;\n    for (int start = 0; start < n; start++) {\n        if (seen[start])\
    \ continue;\n        seen[start] = true;\n        dfs_stack.emplace_back(start,\
    \ 0);\n        while (!dfs_stack.empty()) {\n            int vertex = dfs_stack.back().first;\n\
    \            std::size_t& edge_index = dfs_stack.back().second;\n            while\
    \ (edge_index < g[vertex].size() &&\n                   !g[vertex][edge_index].alive)\
    \ {\n                edge_index++;\n            }\n            if (edge_index\
    \ == g[vertex].size()) {\n                order.push_back(vertex);\n         \
    \       dfs_stack.pop_back();\n                continue;\n            }\n    \
    \        const int to = g[vertex][edge_index++].to;\n            if (!seen[to])\
    \ {\n                seen[to] = true;\n                dfs_stack.emplace_back(to,\
    \ 0);\n            }\n        }\n    }\n\n    std::vector<int> comp(n, -1);\n\
    \    std::vector<std::vector<int>> groups;\n    std::vector<int> stack;\n    for\
    \ (auto iterator = order.rbegin(); iterator != order.rend(); ++iterator) {\n \
    \       const int start = *iterator;\n        if (comp[start] != -1) continue;\n\
    \        const int component = int(groups.size());\n        groups.emplace_back();\n\
    \        comp[start] = component;\n        stack.push_back(start);\n        while\
    \ (!stack.empty()) {\n            const int vertex = stack.back();\n         \
    \   stack.pop_back();\n            groups.back().push_back(vertex);\n        \
    \    for (int to : reverse_graph[vertex]) {\n                if (comp[to] != -1)\
    \ continue;\n                comp[to] = component;\n                stack.push_back(to);\n\
    \            }\n        }\n    }\n\n    return SccResult{int(groups.size()), std::move(comp),\
    \ std::move(groups)};\n}\n\n}  // namespace graph\n}  // namespace m1une\n\n\n\
    #line 10 \"graph/order_constraints.hpp\"\n\nnamespace m1une::graph {\n\n// Each\
    \ active edge u -> v encodes x[u] + cost <= x[v], with cost 0 or 1.\n// Return\
    \ the componentwise least nonnegative integer solution, if it exists.\ninline\
    \ std::optional<std::vector<int>> solve_order_constraints(const Graph<int>& g)\
    \ {\n    const auto scc = strongly_connected_components(g);\n    std::vector<int>\
    \ lower(scc.count), answer(g.size());\n    // Components are already topologically\
    \ ordered. No condensed graph needed.\n    for (int c = 0; c < scc.count; ++c)\
    \ {\n        for (int u : scc.groups[c]) {\n            answer[u] = lower[c];\n\
    \            for (const auto& e : g[u]) {\n                if (!e.alive) continue;\n\
    \                assert(e.cost == 0 || e.cost == 1);\n                const int\
    \ d = scc.comp[e.to];\n                if (c == d) {\n                    if (e.cost\
    \ == 1) return std::nullopt;\n                } else {\n                    lower[d]\
    \ = std::max(lower[d], lower[c] + e.cost);\n                }\n            }\n\
    \        }\n    }\n    return answer;\n}\n\n}  // namespace m1une::graph\n\n\n"
  code: "#ifndef M1UNE_GRAPH_ORDER_CONSTRAINTS_HPP\n#define M1UNE_GRAPH_ORDER_CONSTRAINTS_HPP\
    \ 1\n\n#include <algorithm>\n#include <cassert>\n#include <optional>\n#include\
    \ <vector>\n\n#include \"scc.hpp\"\n\nnamespace m1une::graph {\n\n// Each active\
    \ edge u -> v encodes x[u] + cost <= x[v], with cost 0 or 1.\n// Return the componentwise\
    \ least nonnegative integer solution, if it exists.\ninline std::optional<std::vector<int>>\
    \ solve_order_constraints(const Graph<int>& g) {\n    const auto scc = strongly_connected_components(g);\n\
    \    std::vector<int> lower(scc.count), answer(g.size());\n    // Components are\
    \ already topologically ordered. No condensed graph needed.\n    for (int c =\
    \ 0; c < scc.count; ++c) {\n        for (int u : scc.groups[c]) {\n          \
    \  answer[u] = lower[c];\n            for (const auto& e : g[u]) {\n         \
    \       if (!e.alive) continue;\n                assert(e.cost == 0 || e.cost\
    \ == 1);\n                const int d = scc.comp[e.to];\n                if (c\
    \ == d) {\n                    if (e.cost == 1) return std::nullopt;\n       \
    \         } else {\n                    lower[d] = std::max(lower[d], lower[c]\
    \ + e.cost);\n                }\n            }\n        }\n    }\n    return answer;\n\
    }\n\n}  // namespace m1une::graph\n\n#endif  // M1UNE_GRAPH_ORDER_CONSTRAINTS_HPP\n"
  dependsOn:
  - graph/scc.hpp
  - graph/graph.hpp
  isVerificationFile: false
  path: graph/order_constraints.hpp
  requiredBy:
  - graph/all.hpp
  - graph/directed.hpp
  timestamp: '2026-12-24 16:05:29+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/graph_algorithms.test.cpp
  - verify/graph/order_constraints.test.cpp
documentation_of: graph/order_constraints.hpp
layout: document
title: Strict and Non-strict Order Constraints
---

## Overview

Solve integer inequalities between pairs of variables. Use a directed
`m1une::graph::Graph<int>` on N variables. Each active edge from u to v
encodes one of two constraints.

| Edge cost | Constraint |
| --- | --- |
| 0 | `x[u] <= x[v]` |
| 1 (default) | `x[u] < x[v]` |

Other costs are invalid. A pair of cost-zero edges in opposite directions
enforces equality. Parallel edges and self-loops are supported. For general
difference bounds use [CowGame](https://m1une.github.io/m1une_library/graph/cow_game.hpp).

## Functions

In namespace `m1une::graph`, M counts all stored arcs including disabled arcs.

| Signature | Behavior | Time |
| --- | --- | --- |
| `std::optional<std::vector<int>> solve_order_constraints(const Graph<int>& g)` | Return the componentwise least nonnegative integer solution or `std::nullopt` if inconsistent. Ignore disabled edges and leave g unchanged. | $O(N+M)$ |

Every feasible value in the returned solution is at most N minus one. An
empty graph gives an engaged optional containing an empty vector. Adding
one to every coordinate gives the least positive solution.

Within a [strongly connected component](https://m1une.github.io/m1une_library/graph/scc.hpp)
all variables must be equal. An internal strict inequality is therefore a
contradiction. Otherwise process components in topological order, propagating
each lower bound plus its edge cost. The maximum incoming bound, or zero
when none exists, is both necessary and sufficient. The algorithm uses
$O(N+M)$ extra space.

## Example

<!-- verify-run -->
```cpp
#include "graph/order_constraints.hpp"
#include <cassert>
#include <vector>

int main() {
    using namespace m1une::graph;
    Graph<> g(3);
    g.add_directed_edge(0, 1, 1);
    g.add_directed_edge(1, 2, 0);
    g.add_directed_edge(2, 1, 0);
    auto x = solve_order_constraints(g);
    std::vector<int> expected{0, 1, 1};
    assert(x && *x == expected);
    g.add_directed_edge(2, 0, 0);
    assert(!solve_order_constraints(g));
}
```
