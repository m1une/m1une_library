---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/dsu/rollback_dsu.hpp
    title: Rollback DSU
  - icon: ':heavy_check_mark:'
    path: ds/dynamic_connectivity/offline_dynamic_connectivity.hpp
    title: Offline Dynamic Connectivity
  - icon: ':heavy_check_mark:'
    path: ds/segtree/segment_tree_over_time.hpp
    title: Segment Tree over Time
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: ds/dynamic_connectivity/all.hpp
    title: Dynamic Connectivity
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/ds/dynamic_connectivity/dynamic_connectivity.test.cpp
    title: verify/ds/dynamic_connectivity/dynamic_connectivity.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/dynamic_connectivity/dynamic_graph_vertex_add_component_sum.test.cpp
    title: verify/ds/dynamic_connectivity/dynamic_graph_vertex_add_component_sum.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"ds/dynamic_connectivity/offline_dynamic_component_sum.hpp\"\
    \n\n\n\n#include <algorithm>\n#include <cassert>\n#include <utility>\n#include\
    \ <vector>\n\n#line 1 \"ds/dynamic_connectivity/offline_dynamic_connectivity.hpp\"\
    \n\n\n\n#line 8 \"ds/dynamic_connectivity/offline_dynamic_connectivity.hpp\"\n\
    \n#line 1 \"ds/dsu/rollback_dsu.hpp\"\n\n\n\n#line 7 \"ds/dsu/rollback_dsu.hpp\"\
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
    }  // namespace ds\n}  // namespace m1une\n\n\n#line 10 \"ds/dynamic_connectivity/offline_dynamic_component_sum.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\n\ntemplate <class T>\nstruct OfflineDynamicComponentSum\
    \ : internal::OfflineEdgeTimeline {\n   private:\n    // A vertex increment is\
    \ permanent. Update every ancestor in the union\n    // forest so that later splits\
    \ preserve both sides' current values.\n    struct State {\n        std::vector<int>\
    \ parent;\n        std::vector<T> sums;\n        std::vector<std::pair<int, int>>\
    \ history;\n\n        explicit State(const std::vector<T>& values) : parent(values.size(),\
    \ -1), sums(values) {}\n\n        int leader(int v) const {\n            while\
    \ (parent[v] >= 0) v = parent[v];\n            return v;\n        }\n\n      \
    \  void add(int v, const T& delta) {\n            for (; v >= 0; v = parent[v])\
    \ sums[v] += delta;\n        }\n\n        int snapshot() const { return int(history.size());\
    \ }\n\n        void merge(int u, int v) {\n            u = leader(u);\n      \
    \      v = leader(v);\n            if (u == v) return;\n            if (parent[u]\
    \ > parent[v]) std::swap(u, v);\n            history.emplace_back(v, parent[v]);\n\
    \            parent[u] += parent[v];\n            parent[v] = u;\n           \
    \ sums[u] += sums[v];\n        }\n\n        void rollback(int snapshot) {\n  \
    \          while (int(history.size()) > snapshot) {\n                auto [v,\
    \ old_size] = history.back();\n                history.pop_back();\n         \
    \       const int u = parent[v];\n                sums[u] -= sums[v];\n      \
    \          parent[u] -= old_size;\n                parent[v] = old_size;\n   \
    \         }\n        }\n    };\n\n    struct Update {\n        int time;\n   \
    \     int vertex;\n        T delta;\n    };\n    std::vector<T> _initial;\n  \
    \  std::vector<Update> _updates;\n    std::vector<std::pair<int, int>> _queries;\n\
    \n   public:\n    OfflineDynamicComponentSum() : OfflineDynamicComponentSum(0)\
    \ {}\n\n    explicit OfflineDynamicComponentSum(int n) : OfflineEdgeTimeline(n),\
    \ _initial(n, T{}) {}\n\n    explicit OfflineDynamicComponentSum(std::vector<T>\
    \ values)\n        : OfflineEdgeTimeline(int(values.size())), _initial(std::move(values))\
    \ {}\n\n    int query_count() const { return int(_queries.size()); }\n\n    void\
    \ reserve_queries(int count) {\n        assert(count >= 0);\n        _queries.reserve(count);\n\
    \    }\n\n    void add_value(int v, const T& delta) {\n        assert(0 <= v &&\
    \ v < _n);\n        _updates.push_back(Update{_time++, v, delta});\n    }\n\n\
    \    int add_query(int v) {\n        assert(0 <= v && v < _n);\n        int id\
    \ = query_count();\n        _queries.emplace_back(_time++, v);\n        return\
    \ id;\n    }\n\n    std::vector<T> solve() const {\n        if (_queries.empty())\
    \ return {};\n        State state(_initial);\n        std::vector<T> answer;\n\
    \        answer.reserve(_queries.size());\n        int update = 0, query = 0;\n\
    \        traverse(state, [&](int time) {\n            if (update < int(_updates.size())\
    \ && _updates[update].time == time) {\n                const auto& change = _updates[update++];\n\
    \                state.add(change.vertex, change.delta);\n            } else if\
    \ (query < query_count() && _queries[query].first == time) {\n               \
    \ answer.push_back(state.sums[state.leader(_queries[query++].second)]);\n    \
    \        }\n        });\n        return answer;\n    }\n};\n\n}  // namespace\
    \ ds\n}  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_OFFLINE_DYNAMIC_COMPONENT_SUM_HPP\n#define M1UNE_OFFLINE_DYNAMIC_COMPONENT_SUM_HPP\
    \ 1\n\n#include <algorithm>\n#include <cassert>\n#include <utility>\n#include\
    \ <vector>\n\n#include \"offline_dynamic_connectivity.hpp\"\n\nnamespace m1une\
    \ {\nnamespace ds {\n\ntemplate <class T>\nstruct OfflineDynamicComponentSum :\
    \ internal::OfflineEdgeTimeline {\n   private:\n    // A vertex increment is permanent.\
    \ Update every ancestor in the union\n    // forest so that later splits preserve\
    \ both sides' current values.\n    struct State {\n        std::vector<int> parent;\n\
    \        std::vector<T> sums;\n        std::vector<std::pair<int, int>> history;\n\
    \n        explicit State(const std::vector<T>& values) : parent(values.size(),\
    \ -1), sums(values) {}\n\n        int leader(int v) const {\n            while\
    \ (parent[v] >= 0) v = parent[v];\n            return v;\n        }\n\n      \
    \  void add(int v, const T& delta) {\n            for (; v >= 0; v = parent[v])\
    \ sums[v] += delta;\n        }\n\n        int snapshot() const { return int(history.size());\
    \ }\n\n        void merge(int u, int v) {\n            u = leader(u);\n      \
    \      v = leader(v);\n            if (u == v) return;\n            if (parent[u]\
    \ > parent[v]) std::swap(u, v);\n            history.emplace_back(v, parent[v]);\n\
    \            parent[u] += parent[v];\n            parent[v] = u;\n           \
    \ sums[u] += sums[v];\n        }\n\n        void rollback(int snapshot) {\n  \
    \          while (int(history.size()) > snapshot) {\n                auto [v,\
    \ old_size] = history.back();\n                history.pop_back();\n         \
    \       const int u = parent[v];\n                sums[u] -= sums[v];\n      \
    \          parent[u] -= old_size;\n                parent[v] = old_size;\n   \
    \         }\n        }\n    };\n\n    struct Update {\n        int time;\n   \
    \     int vertex;\n        T delta;\n    };\n    std::vector<T> _initial;\n  \
    \  std::vector<Update> _updates;\n    std::vector<std::pair<int, int>> _queries;\n\
    \n   public:\n    OfflineDynamicComponentSum() : OfflineDynamicComponentSum(0)\
    \ {}\n\n    explicit OfflineDynamicComponentSum(int n) : OfflineEdgeTimeline(n),\
    \ _initial(n, T{}) {}\n\n    explicit OfflineDynamicComponentSum(std::vector<T>\
    \ values)\n        : OfflineEdgeTimeline(int(values.size())), _initial(std::move(values))\
    \ {}\n\n    int query_count() const { return int(_queries.size()); }\n\n    void\
    \ reserve_queries(int count) {\n        assert(count >= 0);\n        _queries.reserve(count);\n\
    \    }\n\n    void add_value(int v, const T& delta) {\n        assert(0 <= v &&\
    \ v < _n);\n        _updates.push_back(Update{_time++, v, delta});\n    }\n\n\
    \    int add_query(int v) {\n        assert(0 <= v && v < _n);\n        int id\
    \ = query_count();\n        _queries.emplace_back(_time++, v);\n        return\
    \ id;\n    }\n\n    std::vector<T> solve() const {\n        if (_queries.empty())\
    \ return {};\n        State state(_initial);\n        std::vector<T> answer;\n\
    \        answer.reserve(_queries.size());\n        int update = 0, query = 0;\n\
    \        traverse(state, [&](int time) {\n            if (update < int(_updates.size())\
    \ && _updates[update].time == time) {\n                const auto& change = _updates[update++];\n\
    \                state.add(change.vertex, change.delta);\n            } else if\
    \ (query < query_count() && _queries[query].first == time) {\n               \
    \ answer.push_back(state.sums[state.leader(_queries[query++].second)]);\n    \
    \        }\n        });\n        return answer;\n    }\n};\n\n}  // namespace\
    \ ds\n}  // namespace m1une\n\n#endif  // M1UNE_OFFLINE_DYNAMIC_COMPONENT_SUM_HPP\n"
  dependsOn:
  - ds/dynamic_connectivity/offline_dynamic_connectivity.hpp
  - ds/dsu/rollback_dsu.hpp
  - ds/segtree/segment_tree_over_time.hpp
  isVerificationFile: false
  path: ds/dynamic_connectivity/offline_dynamic_component_sum.hpp
  requiredBy:
  - ds/dynamic_connectivity/all.hpp
  timestamp: '2026-12-22 21:01:00+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/dynamic_connectivity/dynamic_connectivity.test.cpp
  - verify/ds/dynamic_connectivity/dynamic_graph_vertex_add_component_sum.test.cpp
documentation_of: ds/dynamic_connectivity/offline_dynamic_component_sum.hpp
layout: document
title: Offline Dynamic Graph Vertex Add Component Sum
---

## Overview

`m1une::ds::OfflineDynamicComponentSum<T>` records edge insertions, deletions,
vertex additions and component sum queries in an undirected multigraph.
Each query refers to the graph **at the time it was recorded**. Call `solve()`
to get the answers in order. A vertex keeps its updated value after a split.

Use zero-based vertices. `T{}` must be zero, and `+=` and `-=` must implement
an additive commutative group. All intermediate sums and differences must fit
in `T`. For integer weights, `long long` is a common choice.

## Methods

Let $N$ be the number of vertices, $Q$ the number of recorded operations
and $L$ the total number of edge insertions. Each successful insertion,
deletion, addition or query advances time by one. Accessors, reservations
and `solve()` leave time unchanged.

| Method | Behavior | Time |
| --- | --- | --- |
| `OfflineDynamicComponentSum()` | Creates an empty graph. | $O(1)$ |
| `explicit OfflineDynamicComponentSum(int n)` | Creates $n\ge 0$ isolated vertices of weight zero. | $O(N)$ |
| `explicit OfflineDynamicComponentSum(std::vector<T> values)` | Creates one isolated vertex per initial value. | $O(N)$ |
| `int size() const` | Number of vertices. | $O(1)$ |
| `int edge_count() const` | Number of edges inserted, including erased ones. | $O(1)$ |
| `int query_count() const` | Number of recorded queries. | $O(1)$ |
| `int operation_count() const` | Current time $Q$. | $O(1)$ |
| `void reserve_edges(int count)` | Reserves capacity for a nonnegative number of edges. | $O(L)$ if reallocated |
| `void reserve_queries(int count)` | Reserves capacity for a nonnegative number of queries. | $O(Q)$ if reallocated |
| `int add_edge(int u, int v)` | Records an edge and returns its new zero-based ID. Parallel edges and self-loops are allowed. | Amortized $O(1)$ |
| `bool edge_alive(int edge_id) const` | Whether this insertion is still active. | $O(1)$ |
| `bool erase_edge(int edge_id)` | Removes one insertion. Returns `false` without advancing time if already erased. | $O(1)$ |
| `void add_value(int v, const T& delta)` | Records an addition to vertex $v$ only. | Amortized $O(1)$ |
| `int add_query(int v)` | Records a component sum query for $v$ and returns its zero-based answer index. | Amortized $O(1)$ |
| `std::vector<T> solve() const` | Returns all answers. May be repeated, including after more operations. | $O(N+(Q+L\log Q)\log N)$ |

Edge IDs must come from earlier insertions. The log uses $O(N+Q)$ storage.
Solving needs $O(N+Q+L\log Q)$ additional space. With no queries it returns
an empty vector immediately.

## Example

<!-- verify-run -->
```cpp
#include "ds/dynamic_connectivity/offline_dynamic_component_sum.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<long long> weights{2, 5, 7};
    m1une::ds::OfflineDynamicComponentSum<long long> graph(weights);
    int edge = graph.add_edge(0, 1);
    graph.add_value(1, 3);
    int joined = graph.add_query(0);
    graph.erase_edge(edge);
    int left = graph.add_query(0);
    int right = graph.add_query(1);
    auto sums = graph.solve();
    assert(sums[joined] == 10 && sums[left] == 2 && sums[right] == 8);
}
```

## How it works

The algorithm visits the leaves of a segment tree over time from left to right,
as in [offline dynamic connectivity](https://m1une.github.io/m1une_library/ds/dynamic_connectivity/offline_dynamic_connectivity.hpp).
It merges active edges by component size. Each vertex addition updates every
ancestor in the union forest. Undoing a merge subtracts the child's **current**
sum from the parent, so each side retains its own additions.
