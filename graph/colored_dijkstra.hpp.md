---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: algo/sequence/two_best_by_color.hpp
    title: Two best candidates of distinct colors
  - icon: ':heavy_check_mark:'
    path: graph/dijkstra.hpp
    title: Dijkstra
  - icon: ':heavy_check_mark:'
    path: graph/graph.hpp
    title: Graph
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: graph/all.hpp
    title: Graph All
  - icon: ':heavy_check_mark:'
    path: graph/directed.hpp
    title: Directed Graph Algorithms
  - icon: ':heavy_check_mark:'
    path: graph/shortest_path.hpp
    title: Shortest Path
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
    path: verify/graph/shortest_path.test.cpp
    title: verify/graph/shortest_path.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"graph/colored_dijkstra.hpp\"\n\n\n\n#include <cassert>\n\
    #include <limits>\n#include <utility>\n#include <vector>\n\n#line 1 \"algo/sequence/two_best_by_color.hpp\"\
    \n\n\n\n#include <functional>\n#include <optional>\n#line 7 \"algo/sequence/two_best_by_color.hpp\"\
    \n\nnamespace m1une::algo {\n\ntemplate <class T, class Compare = std::less<T>>\n\
    class TwoBestByColor {\n   public:\n    struct Entry {\n        int color;\n \
    \       T value;\n    };\n\n   private:\n    [[no_unique_address]] Compare better;\n\
    \    std::optional<Entry> first, other;\n\n   public:\n    TwoBestByColor() =\
    \ default;\n    explicit TwoBestByColor(Compare compare) : better(std::move(compare))\
    \ {}\n\n    bool offer(int color, const T& value) {\n        if (!first || color\
    \ == first->color) {\n            if (first && !better(value, first->value)) return\
    \ false;\n            first = Entry{color, value};\n            return true;\n\
    \        }\n        if (other && !better(value, other->value)) return false;\n\
    \        other = Entry{color, value};\n        if (better(other->value, first->value))\
    \ std::swap(first, other);\n        return true;\n    }\n\n    void merge(const\
    \ TwoBestByColor& rhs) {\n        if (rhs.first) offer(rhs.first->color, rhs.first->value);\n\
    \        if (rhs.other) offer(rhs.other->color, rhs.other->value);\n    }\n\n\
    \    std::optional<Entry> best() const { return first; }\n    std::optional<Entry>\
    \ second() const { return other; }\n    std::optional<Entry> excluding(int color)\
    \ const {\n        return first && first->color == color ? other : first;\n  \
    \  }\n};\n\n}  // namespace m1une::algo\n\n\n#line 1 \"graph/dijkstra.hpp\"\n\n\
    \n\n#include <algorithm>\n#line 8 \"graph/dijkstra.hpp\"\n\n#line 1 \"graph/graph.hpp\"\
    \n\n\n\n#line 5 \"graph/graph.hpp\"\n#include <array>\n#line 10 \"graph/graph.hpp\"\
    \n\nnamespace m1une {\nnamespace graph {\n\ntemplate <class T = int>\nstruct Edge\
    \ {\n    using cost_type = T;\n\n    int from;\n    int to;\n    T cost;\n   \
    \ int id;\n    bool alive;\n\n    Edge() : from(-1), to(-1), cost(T()), id(-1),\
    \ alive(true) {}\n    Edge(int from_, int to_, T cost_ = T(1), int id_ = -1, bool\
    \ alive_ = true)\n        : from(from_), to(to_), cost(cost_), id(id_), alive(alive_)\
    \ {}\n\n    int other(int v) const {\n        assert(v == from || v == to);\n\
    \        return from ^ to ^ v;\n    }\n};\n\ntemplate <class T = int>\nstruct\
    \ Graph {\n    using edge_type = Edge<T>;\n    using cost_type = T;\n\n   private:\n\
    \    struct EdgePositions {\n        std::array<std::pair<int, int>, 2> value{};\n\
    \        int size = 0;\n\n        void push_back(std::pair<int, int> position)\
    \ {\n            assert(size < 2);\n            value[size++] = position;\n  \
    \      }\n    };\n\n    int _n;\n    int _edge_count;\n    std::vector<std::vector<edge_type>>\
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
    \ namespace graph\n}  // namespace m1une\n\n\n#line 10 \"graph/dijkstra.hpp\"\n\
    \nnamespace m1une {\nnamespace graph {\n\ntemplate <class T>\nstruct DijkstraResult\
    \ {\n    std::vector<T> dist;\n    std::vector<char> reached;\n    std::vector<int>\
    \ parent;\n    std::vector<int> parent_edge;\n    T inf = T();\n\n    bool reachable(int\
    \ v) const {\n        assert(0 <= v && v < int(dist.size()));\n        return\
    \ reached[v];\n    }\n\n    std::vector<int> path(int t) const {\n        assert(reachable(t));\n\
    \        std::vector<int> result;\n        for (int v = t; v != -1; v = parent[v])\
    \ result.push_back(v);\n        std::reverse(result.begin(), result.end());\n\
    \        return result;\n    }\n};\n\nnamespace internal {\n\ntemplate <class\
    \ T>\nclass DijkstraHeap {\n   private:\n    const std::vector<T>& dist_;\n  \
    \  std::vector<int> heap_;\n    std::vector<int> position_;\n\n    bool less(int\
    \ first, int second) const {\n        return dist_[heap_[first]] < dist_[heap_[second]];\n\
    \    }\n\n    void swap_nodes(int first, int second) {\n        std::swap(heap_[first],\
    \ heap_[second]);\n        position_[heap_[first]] = first;\n        position_[heap_[second]]\
    \ = second;\n    }\n\n    void sift_up(int index) {\n        while (index != 0)\
    \ {\n            const int parent = (index - 1) / 2;\n            if (!less(index,\
    \ parent)) break;\n            swap_nodes(index, parent);\n            index =\
    \ parent;\n        }\n    }\n\n    void sift_down(int index) {\n        while\
    \ (2 * index + 1 < int(heap_.size())) {\n            int child = 2 * index + 1;\n\
    \            if (child + 1 < int(heap_.size()) && less(child + 1, child)) {\n\
    \                ++child;\n            }\n            if (!less(child, index))\
    \ break;\n            swap_nodes(index, child);\n            index = child;\n\
    \        }\n    }\n\n   public:\n    DijkstraHeap(const std::vector<T>& dist,\
    \ int size)\n        : dist_(dist), position_(size, -1) {\n        heap_.reserve(size);\n\
    \    }\n\n    bool empty() const {\n        return heap_.empty();\n    }\n\n \
    \   void push_or_decrease(int vertex) {\n        int& position = position_[vertex];\n\
    \        if (position == -1) {\n            position = int(heap_.size());\n  \
    \          heap_.push_back(vertex);\n        }\n        sift_up(position);\n \
    \   }\n\n    int pop_min() {\n        const int result = heap_.front();\n    \
    \    position_[result] = -1;\n        if (heap_.size() == 1) {\n            heap_.pop_back();\n\
    \            return result;\n        }\n        heap_.front() = heap_.back();\n\
    \        position_[heap_.front()] = 0;\n        heap_.pop_back();\n        sift_down(0);\n\
    \        return result;\n    }\n};\n\ntemplate <class T, class Initialize>\nDijkstraResult<T>\
    \ run_dijkstra(const Graph<T>& g, Initialize initialize) {\n    int n = g.size();\n\
    \    DijkstraResult<T> result;\n    result.dist.resize(n);\n    result.reached.assign(n,\
    \ false);\n    result.parent.assign(n, -1);\n    result.parent_edge.assign(n,\
    \ -1);\n\n    DijkstraHeap<T> que(result.dist, n);\n    initialize([&](int s,\
    \ const T& distance) {\n        assert(0 <= s && s < n);\n        if (result.reached[s]\
    \ && !(distance < result.dist[s])) return;\n        result.reached[s] = true;\n\
    \        result.dist[s] = distance;\n        que.push_or_decrease(s);\n    });\n\
    \n    while (!que.empty()) {\n        const int current = que.pop_min();\n   \
    \     for (const auto& e : g[current]) {\n            if (!e.alive) continue;\n\
    \            T nd = result.dist[current] + e.cost;\n            if (result.reached[e.to]\
    \ && !(nd < result.dist[e.to])) continue;\n            result.reached[e.to] =\
    \ true;\n            result.dist[e.to] = std::move(nd);\n            result.parent[e.to]\
    \ = current;\n            result.parent_edge[e.to] = e.id;\n            que.push_or_decrease(e.to);\n\
    \        }\n    }\n\n    return result;\n}\n\n}  // namespace internal\n\n// Minimize\
    \ initial_distance + path cost. Only edge costs must be nonnegative.\ntemplate\
    \ <class T>\nDijkstraResult<T> dijkstra_with_initial_distances(\n    const Graph<T>&\
    \ g, const std::vector<std::pair<int, T>>& sources) {\n    return internal::run_dijkstra(g,\
    \ [&](auto start) {\n        for (const auto& [s, distance] : sources) start(s,\
    \ distance);\n    });\n}\n\ntemplate <class T>\nDijkstraResult<T> dijkstra(const\
    \ Graph<T>& g, const std::vector<int>& sources) {\n    return internal::run_dijkstra(g,\
    \ [&](auto start) {\n        for (int s : sources) start(s, T());\n    });\n}\n\
    \ntemplate <class T>\nDijkstraResult<T> dijkstra(const Graph<T>& g, int s) {\n\
    \    return internal::run_dijkstra(g, [&](auto start) { start(s, T()); });\n}\n\
    \n// Compatibility overload: unreachable distances are replaced by inf after the\n\
    // search. Reachability itself never depends on this sentinel.\ntemplate <class\
    \ T>\nDijkstraResult<T> dijkstra(const Graph<T>& g,\n                        \
    \   const std::vector<int>& sources, const T& inf) {\n    DijkstraResult<T> result\
    \ = dijkstra(g, sources);\n    result.inf = inf;\n    for (int v = 0; v < int(result.dist.size());\
    \ v++) {\n        if (!result.reachable(v)) result.dist[v] = inf;\n    }\n   \
    \ return result;\n}\n\ntemplate <class T>\nDijkstraResult<T> dijkstra(const Graph<T>&\
    \ g, int s, const T& inf) {\n    return dijkstra(g, std::vector<int>{s}, inf);\n\
    }\n\n}  // namespace graph\n}  // namespace m1une\n\n\n#line 11 \"graph/colored_dijkstra.hpp\"\
    \n\nnamespace m1une::graph {\n\n// Retain the two best distinct source colors\
    \ at each vertex. A third\n// candidate is dominated for every possible single-color\
    \ exclusion, even\n// after extending all three by the same path.\ntemplate <class\
    \ T>\nstd::vector<algo::TwoBestByColor<std::pair<T, int>>> dijkstra_by_color(\n\
    \    const Graph<T>& g, const std::vector<int>& sources, const std::vector<int>&\
    \ color\n) {\n    using Key = std::pair<T, int>;\n    const int n = g.size();\n\
    \    assert(int(color.size()) == n && n <= std::numeric_limits<int>::max() / 2);\n\
    \    std::vector<Key> key(2 * n, Key{T{}, -1});\n    {\n        internal::DijkstraHeap<Key>\
    \ heap(key, 2 * n);\n        auto offer = [&](int v, const T& d, int s) {\n  \
    \          int a = 2 * v, b = a + 1;\n            auto matches = [&](int i) {\n\
    \                return key[i].second != -1 && color[key[i].second] == color[s];\n\
    \            };\n            // Keep each heap slot stable when its key decreases.\n\
    \            int i;\n            if (matches(a)) i = a;\n            else if (matches(b))\
    \ i = b;\n            else if (key[a].second == -1) i = a;\n            else if\
    \ (key[b].second == -1) i = b;\n            else i = key[a] < key[b] ? b : a;\n\
    \            Key next{d, s};\n            if (key[i].second != -1 && !(next <\
    \ key[i])) return;\n            key[i] = std::move(next);\n            heap.push_or_decrease(i);\n\
    \        };\n        for (int s : sources) {\n            assert(0 <= s && s <\
    \ n);\n            offer(s, T{}, s);\n        }\n        while (!heap.empty())\
    \ {\n            int i = heap.pop_min();\n            const auto& [d, s] = key[i];\n\
    \            for (const auto& e : g[i / 2]) if (e.alive) offer(e.to, d + e.cost,\
    \ s);\n        }\n    }\n    std::vector<algo::TwoBestByColor<Key>> result(n);\n\
    \    for (int i = 0; i < 2 * n; ++i) {\n        int s = key[i].second;\n     \
    \   if (s != -1) result[i / 2].offer(color[s], key[i]);\n    }\n    return result;\n\
    }\n\n}  // namespace m1une::graph\n\n\n"
  code: "#ifndef M1UNE_GRAPH_COLORED_DIJKSTRA_HPP\n#define M1UNE_GRAPH_COLORED_DIJKSTRA_HPP\
    \ 1\n\n#include <cassert>\n#include <limits>\n#include <utility>\n#include <vector>\n\
    \n#include \"../algo/sequence/two_best_by_color.hpp\"\n#include \"dijkstra.hpp\"\
    \n\nnamespace m1une::graph {\n\n// Retain the two best distinct source colors\
    \ at each vertex. A third\n// candidate is dominated for every possible single-color\
    \ exclusion, even\n// after extending all three by the same path.\ntemplate <class\
    \ T>\nstd::vector<algo::TwoBestByColor<std::pair<T, int>>> dijkstra_by_color(\n\
    \    const Graph<T>& g, const std::vector<int>& sources, const std::vector<int>&\
    \ color\n) {\n    using Key = std::pair<T, int>;\n    const int n = g.size();\n\
    \    assert(int(color.size()) == n && n <= std::numeric_limits<int>::max() / 2);\n\
    \    std::vector<Key> key(2 * n, Key{T{}, -1});\n    {\n        internal::DijkstraHeap<Key>\
    \ heap(key, 2 * n);\n        auto offer = [&](int v, const T& d, int s) {\n  \
    \          int a = 2 * v, b = a + 1;\n            auto matches = [&](int i) {\n\
    \                return key[i].second != -1 && color[key[i].second] == color[s];\n\
    \            };\n            // Keep each heap slot stable when its key decreases.\n\
    \            int i;\n            if (matches(a)) i = a;\n            else if (matches(b))\
    \ i = b;\n            else if (key[a].second == -1) i = a;\n            else if\
    \ (key[b].second == -1) i = b;\n            else i = key[a] < key[b] ? b : a;\n\
    \            Key next{d, s};\n            if (key[i].second != -1 && !(next <\
    \ key[i])) return;\n            key[i] = std::move(next);\n            heap.push_or_decrease(i);\n\
    \        };\n        for (int s : sources) {\n            assert(0 <= s && s <\
    \ n);\n            offer(s, T{}, s);\n        }\n        while (!heap.empty())\
    \ {\n            int i = heap.pop_min();\n            const auto& [d, s] = key[i];\n\
    \            for (const auto& e : g[i / 2]) if (e.alive) offer(e.to, d + e.cost,\
    \ s);\n        }\n    }\n    std::vector<algo::TwoBestByColor<Key>> result(n);\n\
    \    for (int i = 0; i < 2 * n; ++i) {\n        int s = key[i].second;\n     \
    \   if (s != -1) result[i / 2].offer(color[s], key[i]);\n    }\n    return result;\n\
    }\n\n}  // namespace m1une::graph\n\n#endif  // M1UNE_GRAPH_COLORED_DIJKSTRA_HPP\n"
  dependsOn:
  - algo/sequence/two_best_by_color.hpp
  - graph/dijkstra.hpp
  - graph/graph.hpp
  isVerificationFile: false
  path: graph/colored_dijkstra.hpp
  requiredBy:
  - graph/undirected.hpp
  - graph/shortest_path.hpp
  - graph/all.hpp
  - graph/directed.hpp
  timestamp: '2026-12-24 15:15:53+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/graph_algorithms.test.cpp
  - verify/graph/shortest_path.test.cpp
documentation_of: graph/colored_dijkstra.hpp
layout: document
title: Multi-source Dijkstra by source color
---

## Overview

For each destination find the nearest source whose color is allowed. Forbid a different color at each destination, or make multiple queries after one run. Set `color[v] = v` to exclude a particular source. Only the color of the source matters. Edge costs must be nonnegative. Use directed or undirected edges. Disabled edges are ignored.

Give one integer color per vertex. The result at `v` is a [TwoBestByColor](https://m1une.github.io/m1une_library/algo/sequence/two_best_by_color.hpp) with `value` equal to `(distance, source vertex)`. Smaller source IDs win ties. `excluding(c)` takes $O(1)$ and returns `std::nullopt` if no eligible source can reach the destination.

`T` needs zero initialization, addition and ordering, and every evaluated sum must fit. Two indexed heap slots per vertex give $O(N)$ auxiliary space. $S$ counts source entries, including duplicates.

## Methods

| Signature | Behavior | Time |
| --- | --- | --- |
| `std::vector<algo::TwoBestByColor<std::pair<T, int>>> dijkstra_by_color(const Graph<T>& g, const std::vector<int>& sources, const std::vector<int>& color)` | Compute the best two distinct source colors at each vertex. | $O(S+(N+M)\log(N+1))$ |

## Example

<!-- verify-run -->
```cpp
#include "graph/colored_dijkstra.hpp"
#include <cassert>
int main() {
    m1une::graph::Graph<> g(4);
    g.add_edge(0, 1, 2);
    g.add_edge(1, 2, 3);
    std::vector<int> color = {8, 8, 4, 4};
    auto near = m1une::graph::dijkstra_by_color(g, {0, 2}, color);
    auto candidate = near[1].excluding(color[1]);
    assert(candidate && candidate->value == std::pair(3, 2));
    assert(!near[3].best());
}
```
