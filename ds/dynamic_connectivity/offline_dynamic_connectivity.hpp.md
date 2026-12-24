---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/dsu/rollback_dsu.hpp
    title: Rollback DSU
  - icon: ':heavy_check_mark:'
    path: ds/segtree/segment_tree_over_time.hpp
    title: Segment Tree over Time
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: ds/dynamic_connectivity/all.hpp
    title: Dynamic Connectivity
  - icon: ':heavy_check_mark:'
    path: ds/dynamic_connectivity/offline_dynamic_bipartiteness.hpp
    title: Offline Dynamic Bipartiteness
  - icon: ':heavy_check_mark:'
    path: ds/dynamic_connectivity/offline_dynamic_component_sum.hpp
    title: Offline Dynamic Graph Vertex Add Component Sum
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/ds/dynamic_connectivity/dynamic_connectivity.test.cpp
    title: verify/ds/dynamic_connectivity/dynamic_connectivity.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/dynamic_connectivity/dynamic_graph_vertex_add_component_sum.test.cpp
    title: verify/ds/dynamic_connectivity/dynamic_graph_vertex_add_component_sum.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/dynamic_connectivity/offline_dynamic_bipartiteness.test.cpp
    title: verify/ds/dynamic_connectivity/offline_dynamic_bipartiteness.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"ds/dynamic_connectivity/offline_dynamic_connectivity.hpp\"\
    \n\n\n\n#include <algorithm>\n#include <cassert>\n#include <utility>\n#include\
    \ <vector>\n\n#line 1 \"ds/dsu/rollback_dsu.hpp\"\n\n\n\n#line 7 \"ds/dsu/rollback_dsu.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\n\nstruct RollbackDsu {\n   private:\n \
    \   struct HistoryEntry {\n        int first;\n        int first_value;\n    \
    \    int second;\n        int second_value;\n    };\n\n    int _n;\n    int _component_count;\n\
    \    std::vector<int> parent_or_size;\n    std::vector<HistoryEntry> history;\n\
    \n    static int check_size(int n) {\n        assert(0 <= n);\n        return\
    \ n;\n    }\n\n   public:\n    RollbackDsu() : RollbackDsu(0) {}\n\n    explicit\
    \ RollbackDsu(int n)\n        : _n(check_size(n)), _component_count(_n), parent_or_size(_n,\
    \ -1) {}\n\n    int size() const {\n        return _n;\n    }\n\n    bool empty()\
    \ const {\n        return _n == 0;\n    }\n\n    int component_count() const {\n\
    \        return _component_count;\n    }\n\n    int history_size() const {\n \
    \       return int(history.size());\n    }\n\n    void reserve_history(int count)\
    \ {\n        assert(0 <= count);\n        history.reserve(count);\n    }\n\n \
    \   int leader(int vertex) const {\n        assert(0 <= vertex && vertex < _n);\n\
    \        while (parent_or_size[vertex] >= 0) vertex = parent_or_size[vertex];\n\
    \        return vertex;\n    }\n\n    bool same(int first, int second) const {\n\
    \        return leader(first) == leader(second);\n    }\n\n    int group_size(int\
    \ vertex) const {\n        return -parent_or_size[leader(vertex)];\n    }\n\n\
    \    int size(int vertex) const {\n        return group_size(vertex);\n    }\n\
    \n    bool merge(int first, int second) {\n        first = leader(first);\n  \
    \      second = leader(second);\n        if (first == second) {\n            history.push_back(HistoryEntry{-1,\
    \ 0, -1, 0});\n            return false;\n        }\n        if (-parent_or_size[first]\
    \ < -parent_or_size[second]) {\n            std::swap(first, second);\n      \
    \  }\n        history.push_back(HistoryEntry{\n            first, parent_or_size[first],\
    \ second, parent_or_size[second]\n        });\n        parent_or_size[first] +=\
    \ parent_or_size[second];\n        parent_or_size[second] = first;\n        _component_count--;\n\
    \        return true;\n    }\n\n    bool undo() {\n        if (history.empty())\
    \ return false;\n        const HistoryEntry entry = history.back();\n        history.pop_back();\n\
    \        if (entry.first == -1) return true;\n        parent_or_size[entry.first]\
    \ = entry.first_value;\n        parent_or_size[entry.second] = entry.second_value;\n\
    \        _component_count++;\n        return true;\n    }\n\n    int snapshot()\
    \ const {\n        return history_size();\n    }\n\n    void rollback(int state)\
    \ {\n        assert(0 <= state && state <= history_size());\n        while (history_size()\
    \ > state) undo();\n    }\n\n    std::vector<std::vector<int>> groups() const\
    \ {\n        std::vector<int> leader_buffer(_n);\n        std::vector<int> group_sizes(_n,\
    \ 0);\n        for (int vertex = 0; vertex < _n; vertex++) {\n            leader_buffer[vertex]\
    \ = leader(vertex);\n            group_sizes[leader_buffer[vertex]]++;\n     \
    \   }\n        std::vector<std::vector<int>> result(_n);\n        for (int vertex\
    \ = 0; vertex < _n; vertex++) {\n            result[vertex].reserve(group_sizes[vertex]);\n\
    \        }\n        for (int vertex = 0; vertex < _n; vertex++) {\n          \
    \  result[leader_buffer[vertex]].push_back(vertex);\n        }\n        result.erase(\n\
    \            std::remove_if(\n                result.begin(), result.end(),\n\
    \                [](const std::vector<int>& group) { return group.empty(); }\n\
    \            ),\n            result.end()\n        );\n        return result;\n\
    \    }\n};\n\n}  // namespace ds\n}  // namespace m1une\n\n\n#line 1 \"ds/segtree/segment_tree_over_time.hpp\"\
    \n\n\n\n#include <bit>\n#line 6 \"ds/segtree/segment_tree_over_time.hpp\"\n#include\
    \ <cstddef>\n#include <limits>\n#line 10 \"ds/segtree/segment_tree_over_time.hpp\"\
    \n\nnamespace m1une::ds {\n\nnamespace internal {\n\n// Read intervals directly\
    \ from the caller's log, including open edge lifetimes.\n// Each node gets a contiguous\
    \ slice of ids. Events themselves stay in the log.\ntemplate <class Interval,\
    \ class State, class Apply, class Visit>\nvoid traverse_time_intervals(int times,\
    \ int count, Interval interval,\n                             State& state, Apply\
    \ apply, Visit visit) {\n    if (!times) return;\n    const std::size_t base =\
    \ std::bit_ceil(std::size_t(times));\n    auto distribute = [&](auto append) {\n\
    \        for (int id = 0; id < count; ++id) {\n            auto [l, r] = interval(id);\n\
    \            std::size_t left = base + l, right = base + r;\n            while\
    \ (left < right) {\n                if (left & 1) append(left++, id);\n      \
    \          if (right & 1) append(--right, id);\n                left /= 2;\n \
    \               right /= 2;\n            }\n        }\n    };\n    std::vector<std::size_t>\
    \ offset(2 * base + 1);\n    distribute([&](std::size_t node, int) { ++offset[node\
    \ + 1]; });\n    for (std::size_t i = 1; i <= 2 * base; ++i) offset[i] += offset[i\
    \ - 1];\n    std::vector<int> ids(offset.back());\n    // Fill from the start,\
    \ then shift the end offsets back by one slot.\n    distribute([&](std::size_t\
    \ node, int id) { ids[offset[node]++] = id; });\n    for (std::size_t i = 2 *\
    \ base; i > 0; --i) offset[i] = offset[i - 1];\n\n    auto dfs = [&](auto&& self,\
    \ std::size_t node, std::size_t left, std::size_t width) -> void {\n        if\
    \ (left >= std::size_t(times)) return;\n        auto mark = state.snapshot();\n\
    \        for (auto i = offset[node]; i < offset[node + 1]; ++i) apply(state, ids[i]);\n\
    \        if (width == 1) {\n            visit(state, int(left));\n        } else\
    \ {\n            self(self, 2 * node, left, width / 2);\n            self(self,\
    \ 2 * node + 1, left + width / 2, width / 2);\n        }\n        state.rollback(mark);\n\
    \    };\n    dfs(dfs, 1, 0, base);\n}\n\n}  // namespace internal\n\ntemplate\
    \ <class Event>\nclass SegmentTreeOverTime {\n    struct Entry {\n        int\
    \ l, r;\n        Event event;\n    };\n    int _times;\n    std::vector<Entry>\
    \ _events;\n\n   public:\n    explicit SegmentTreeOverTime(int times) : _times(times)\
    \ { assert(times >= 0); }\n\n    int size() const { return _times; }\n    int\
    \ event_count() const { return int(_events.size()); }\n\n    void add(int l, int\
    \ r, Event event) {\n        assert(0 <= l && l <= r && r <= _times);\n      \
    \  assert(_events.size() < std::numeric_limits<int>::max());\n        _events.push_back({l,\
    \ r, std::move(event)});\n    }\n\n    // The active set is exact, but event order\
    \ across nodes is unspecified.\n    template <class State, class Apply, class\
    \ Visit>\n    void run(State& state, Apply apply, Visit visit) const {\n     \
    \   auto interval = [&](int id) { return std::pair(_events[id].l, _events[id].r);\
    \ };\n        auto apply_id = [&](State& current, int id) { apply(current, _events[id].event);\
    \ };\n        internal::traverse_time_intervals(_times, event_count(), interval,\
    \ state, apply_id, visit);\n    }\n};\n\n}  // namespace m1une::ds\n\n\n#line\
    \ 11 \"ds/dynamic_connectivity/offline_dynamic_connectivity.hpp\"\n\nnamespace\
    \ m1une {\nnamespace ds {\n\nnamespace internal {\n\n// Shared edge lifetimes.\
    \ Visit leaves chronologically so a state can retain\n// vertex updates while\
    \ rolling back only the temporary edge merges.\nstruct OfflineEdgeTimeline {\n\
    \   private:\n    struct Edge {\n        int u;\n        int v;\n        int begin;\n\
    \        int end;\n        bool alive;\n    };\n\n    std::vector<Edge> _edges;\n\
    \n   protected:\n    int _n;\n    int _time = 0;\n\n    explicit OfflineEdgeTimeline(int\
    \ n) : _n(n) {\n        assert(n >= 0);\n    }\n\n    template <class State, class\
    \ Visit>\n    void traverse(State& state, Visit visit) const {\n        auto interval\
    \ = [&](int id) {\n            const Edge& e = _edges[id];\n            return\
    \ std::pair(e.begin, e.alive ? _time : e.end);\n        };\n        auto apply\
    \ = [&](State& current, int id) {\n            const Edge& e = _edges[id];\n \
    \           current.merge(e.u, e.v);\n        };\n        traverse_time_intervals(_time,\
    \ edge_count(), interval, state, apply,\n                                [&](State&,\
    \ int time) { visit(time); });\n    }\n\n   public:\n    int size() const {\n\
    \        return _n;\n    }\n\n    int edge_count() const {\n        return int(_edges.size());\n\
    \    }\n\n    int operation_count() const {\n        return _time;\n    }\n\n\
    \    void reserve_edges(int count) {\n        assert(0 <= count);\n        _edges.reserve(count);\n\
    \    }\n\n    bool edge_alive(int edge_id) const {\n        assert(0 <= edge_id\
    \ && edge_id < int(_edges.size()));\n        return _edges[edge_id].alive;\n \
    \   }\n\n    int add_edge(int u, int v) {\n        assert(0 <= u && u < _n);\n\
    \        assert(0 <= v && v < _n);\n        int edge_id = int(_edges.size());\n\
    \        _edges.push_back(Edge{u, v, _time, -1, true});\n        _time++;\n  \
    \      return edge_id;\n    }\n\n    bool erase_edge(int edge_id) {\n        assert(0\
    \ <= edge_id && edge_id < int(_edges.size()));\n        Edge& edge = _edges[edge_id];\n\
    \        if (!edge.alive) return false;\n        edge.end = _time;\n        edge.alive\
    \ = false;\n        _time++;\n        return true;\n    }\n};\n\n}  // namespace\
    \ internal\n\nstruct OfflineDynamicConnectivity : internal::OfflineEdgeTimeline\
    \ {\n   private:\n    struct Query {\n        int u;\n        int v;\n       \
    \ int time;\n    };\n\n    std::vector<Query> _queries;\n\n   public:\n    OfflineDynamicConnectivity()\
    \ : OfflineDynamicConnectivity(0) {}\n\n    explicit OfflineDynamicConnectivity(int\
    \ n) : OfflineEdgeTimeline(n) {}\n\n    int query_count() const {\n        return\
    \ int(_queries.size());\n    }\n\n    void reserve_queries(int count) {\n    \
    \    assert(0 <= count);\n        _queries.reserve(count);\n    }\n\n    int add_query(int\
    \ u, int v) {\n        assert(0 <= u && u < _n);\n        assert(0 <= v && v <\
    \ _n);\n        int query_id = int(_queries.size());\n        _queries.push_back(Query{u,\
    \ v, _time});\n        _time++;\n        return query_id;\n    }\n\n    std::vector<bool>\
    \ solve() const {\n        std::vector<bool> answer(_queries.size(), false);\n\
    \        if (_queries.empty()) return answer;\n        if (!edge_count()) {\n\
    \            for (int i = 0; i < query_count(); ++i) answer[i] = _queries[i].u\
    \ == _queries[i].v;\n            return answer;\n        }\n        RollbackDsu\
    \ dsu(_n);\n        dsu.reserve_history(std::min(_n, edge_count()));\n       \
    \ int next = 0;\n        traverse(dsu, [&](int time) {\n            if (next <\
    \ query_count() && _queries[next].time == time) {\n                const auto&\
    \ query = _queries[next];\n                answer[next++] = dsu.same(query.u,\
    \ query.v);\n            }\n        });\n        return answer;\n    }\n};\n\n\
    }  // namespace ds\n}  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_OFFLINE_DYNAMIC_CONNECTIVITY_HPP\n#define M1UNE_OFFLINE_DYNAMIC_CONNECTIVITY_HPP\
    \ 1\n\n#include <algorithm>\n#include <cassert>\n#include <utility>\n#include\
    \ <vector>\n\n#include \"../dsu/rollback_dsu.hpp\"\n#include \"../segtree/segment_tree_over_time.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\n\nnamespace internal {\n\n// Shared edge\
    \ lifetimes. Visit leaves chronologically so a state can retain\n// vertex updates\
    \ while rolling back only the temporary edge merges.\nstruct OfflineEdgeTimeline\
    \ {\n   private:\n    struct Edge {\n        int u;\n        int v;\n        int\
    \ begin;\n        int end;\n        bool alive;\n    };\n\n    std::vector<Edge>\
    \ _edges;\n\n   protected:\n    int _n;\n    int _time = 0;\n\n    explicit OfflineEdgeTimeline(int\
    \ n) : _n(n) {\n        assert(n >= 0);\n    }\n\n    template <class State, class\
    \ Visit>\n    void traverse(State& state, Visit visit) const {\n        auto interval\
    \ = [&](int id) {\n            const Edge& e = _edges[id];\n            return\
    \ std::pair(e.begin, e.alive ? _time : e.end);\n        };\n        auto apply\
    \ = [&](State& current, int id) {\n            const Edge& e = _edges[id];\n \
    \           current.merge(e.u, e.v);\n        };\n        traverse_time_intervals(_time,\
    \ edge_count(), interval, state, apply,\n                                [&](State&,\
    \ int time) { visit(time); });\n    }\n\n   public:\n    int size() const {\n\
    \        return _n;\n    }\n\n    int edge_count() const {\n        return int(_edges.size());\n\
    \    }\n\n    int operation_count() const {\n        return _time;\n    }\n\n\
    \    void reserve_edges(int count) {\n        assert(0 <= count);\n        _edges.reserve(count);\n\
    \    }\n\n    bool edge_alive(int edge_id) const {\n        assert(0 <= edge_id\
    \ && edge_id < int(_edges.size()));\n        return _edges[edge_id].alive;\n \
    \   }\n\n    int add_edge(int u, int v) {\n        assert(0 <= u && u < _n);\n\
    \        assert(0 <= v && v < _n);\n        int edge_id = int(_edges.size());\n\
    \        _edges.push_back(Edge{u, v, _time, -1, true});\n        _time++;\n  \
    \      return edge_id;\n    }\n\n    bool erase_edge(int edge_id) {\n        assert(0\
    \ <= edge_id && edge_id < int(_edges.size()));\n        Edge& edge = _edges[edge_id];\n\
    \        if (!edge.alive) return false;\n        edge.end = _time;\n        edge.alive\
    \ = false;\n        _time++;\n        return true;\n    }\n};\n\n}  // namespace\
    \ internal\n\nstruct OfflineDynamicConnectivity : internal::OfflineEdgeTimeline\
    \ {\n   private:\n    struct Query {\n        int u;\n        int v;\n       \
    \ int time;\n    };\n\n    std::vector<Query> _queries;\n\n   public:\n    OfflineDynamicConnectivity()\
    \ : OfflineDynamicConnectivity(0) {}\n\n    explicit OfflineDynamicConnectivity(int\
    \ n) : OfflineEdgeTimeline(n) {}\n\n    int query_count() const {\n        return\
    \ int(_queries.size());\n    }\n\n    void reserve_queries(int count) {\n    \
    \    assert(0 <= count);\n        _queries.reserve(count);\n    }\n\n    int add_query(int\
    \ u, int v) {\n        assert(0 <= u && u < _n);\n        assert(0 <= v && v <\
    \ _n);\n        int query_id = int(_queries.size());\n        _queries.push_back(Query{u,\
    \ v, _time});\n        _time++;\n        return query_id;\n    }\n\n    std::vector<bool>\
    \ solve() const {\n        std::vector<bool> answer(_queries.size(), false);\n\
    \        if (_queries.empty()) return answer;\n        if (!edge_count()) {\n\
    \            for (int i = 0; i < query_count(); ++i) answer[i] = _queries[i].u\
    \ == _queries[i].v;\n            return answer;\n        }\n        RollbackDsu\
    \ dsu(_n);\n        dsu.reserve_history(std::min(_n, edge_count()));\n       \
    \ int next = 0;\n        traverse(dsu, [&](int time) {\n            if (next <\
    \ query_count() && _queries[next].time == time) {\n                const auto&\
    \ query = _queries[next];\n                answer[next++] = dsu.same(query.u,\
    \ query.v);\n            }\n        });\n        return answer;\n    }\n};\n\n\
    }  // namespace ds\n}  // namespace m1une\n\n#endif  // M1UNE_OFFLINE_DYNAMIC_CONNECTIVITY_HPP\n"
  dependsOn:
  - ds/dsu/rollback_dsu.hpp
  - ds/segtree/segment_tree_over_time.hpp
  isVerificationFile: false
  path: ds/dynamic_connectivity/offline_dynamic_connectivity.hpp
  requiredBy:
  - ds/dynamic_connectivity/offline_dynamic_component_sum.hpp
  - ds/dynamic_connectivity/offline_dynamic_bipartiteness.hpp
  - ds/dynamic_connectivity/all.hpp
  timestamp: '2026-12-22 21:01:00+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/dynamic_connectivity/dynamic_connectivity.test.cpp
  - verify/ds/dynamic_connectivity/offline_dynamic_bipartiteness.test.cpp
  - verify/ds/dynamic_connectivity/dynamic_graph_vertex_add_component_sum.test.cpp
documentation_of: ds/dynamic_connectivity/offline_dynamic_connectivity.hpp
layout: document
title: Offline Dynamic Connectivity
---

## Overview

`OfflineDynamicConnectivity` records edge insertions, edge deletions, and
connectivity queries in chronological order, then answers every query together
with `solve()`.

For vertex additions and component sums, use
[`OfflineDynamicComponentSum`](https://m1une.github.io/m1une_library/ds/dynamic_connectivity/offline_dynamic_component_sum.hpp).

Each edge lifetime is inserted into a [segment tree over time](https://m1une.github.io/m1une_library/ds/segtree/segment_tree_over_time.hpp). `RollbackDsu`
traverses that tree, adding exactly the edges active at each query and restoring
its previous state when leaving a segment. Segment-tree edge lists use one
compact contiguous allocation instead of one allocation per node.

Parallel edges and self-loops are supported. Every insertion returns a distinct
edge id, and deletion refers to that id.

## Methods

| Method | Description | Complexity |
| --- | --- | --- |
| `OfflineDynamicConnectivity()` | Creates an empty graph. | $O(1)$ |
| `OfflineDynamicConnectivity(int n)` | Creates `n` vertices. | $O(1)$ |
| `int size() const` | Returns the number of vertices. | $O(1)$ |
| `int edge_count() const` | Returns the number of inserted edge ids. | $O(1)$ |
| `int query_count() const` | Returns the number of recorded queries. | $O(1)$ |
| `int operation_count() const` | Returns the number of recorded operations. | $O(1)$ |
| `void reserve_edges(int count)` | Reserves storage for inserted edges. | $O(L)$ when reallocation occurs |
| `void reserve_queries(int count)` | Reserves storage for connectivity queries. | $O(K)$ when reallocation occurs |
| `bool edge_alive(int id) const` | Returns whether edge `id` is active at the end of the log. | $O(1)$ |
| `int add_edge(int u, int v)` | Records an insertion and returns its edge id. | Amortized $O(1)$ |
| `bool erase_edge(int id)` | Records deletion of an active edge. Returns false if already erased. | $O(1)$ |
| `int add_query(int u, int v)` | Records a query and returns its query id. | Amortized $O(1)$ |
| `std::vector<bool> solve() const` | Returns answers in query-id order. | $O(N+(Q+L\log Q)\log N)$ |

Here $N$ counts vertices, $Q$ all recorded operations, $K$ connectivity
queries, and $L$ inserted edges. Initializing the rollback DSU takes $O(N)$
time and space. The segment tree uses $O(Q+L\log Q)$ space. DSU leader
queries take logarithmic time because they use union by size without path
compression. If there are no queries or no insertions, `solve()` skips both
structures.

Calling `solve()` does not modify the recorded log, so it may be called again.
More operations can also be appended afterward and solved as a longer log.

## Example

```cpp
#include "ds/dynamic_connectivity/offline_dynamic_connectivity.hpp"
#include <iostream>

int main() {
    m1une::ds::OfflineDynamicConnectivity graph(3);
    int e01 = graph.add_edge(0, 1);
    int first = graph.add_query(0, 2);
    int e12 = graph.add_edge(1, 2);
    int second = graph.add_query(0, 2);
    graph.erase_edge(e01);
    int third = graph.add_query(0, 2);

    std::vector<bool> answer = graph.solve();
    std::cout << answer[first] << '\n';   // 0
    std::cout << answer[second] << '\n';  // 1
    std::cout << answer[third] << '\n';   // 0

    (void)e12;
}
```
