---
data:
  _extendedDependsOn: []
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
  - icon: ':heavy_check_mark:'
    path: ds/dynamic_connectivity/offline_dynamic_connectivity.hpp
    title: Offline Dynamic Connectivity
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
  - icon: ':heavy_check_mark:'
    path: verify/ds/segtree/segment_tree_over_time.test.cpp
    title: verify/ds/segtree/segment_tree_over_time.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"ds/segtree/segment_tree_over_time.hpp\"\n\n\n\n#include\
    \ <bit>\n#include <cassert>\n#include <cstddef>\n#include <limits>\n#include <utility>\n\
    #include <vector>\n\nnamespace m1une::ds {\n\nnamespace internal {\n\n// Read\
    \ intervals directly from the caller's log, including open edge lifetimes.\n//\
    \ Each node gets a contiguous slice of ids. Events themselves stay in the log.\n\
    template <class Interval, class State, class Apply, class Visit>\nvoid traverse_time_intervals(int\
    \ times, int count, Interval interval,\n                             State& state,\
    \ Apply apply, Visit visit) {\n    if (!times) return;\n    const std::size_t\
    \ base = std::bit_ceil(std::size_t(times));\n    auto distribute = [&](auto append)\
    \ {\n        for (int id = 0; id < count; ++id) {\n            auto [l, r] = interval(id);\n\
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
    \ state, apply_id, visit);\n    }\n};\n\n}  // namespace m1une::ds\n\n\n"
  code: "#ifndef M1UNE_DS_SEGMENT_TREE_OVER_TIME_HPP\n#define M1UNE_DS_SEGMENT_TREE_OVER_TIME_HPP\
    \ 1\n\n#include <bit>\n#include <cassert>\n#include <cstddef>\n#include <limits>\n\
    #include <utility>\n#include <vector>\n\nnamespace m1une::ds {\n\nnamespace internal\
    \ {\n\n// Read intervals directly from the caller's log, including open edge lifetimes.\n\
    // Each node gets a contiguous slice of ids. Events themselves stay in the log.\n\
    template <class Interval, class State, class Apply, class Visit>\nvoid traverse_time_intervals(int\
    \ times, int count, Interval interval,\n                             State& state,\
    \ Apply apply, Visit visit) {\n    if (!times) return;\n    const std::size_t\
    \ base = std::bit_ceil(std::size_t(times));\n    auto distribute = [&](auto append)\
    \ {\n        for (int id = 0; id < count; ++id) {\n            auto [l, r] = interval(id);\n\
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
    \ state, apply_id, visit);\n    }\n};\n\n}  // namespace m1une::ds\n\n#endif \
    \ // M1UNE_DS_SEGMENT_TREE_OVER_TIME_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: ds/segtree/segment_tree_over_time.hpp
  requiredBy:
  - ds/dynamic_connectivity/offline_dynamic_connectivity.hpp
  - ds/dynamic_connectivity/offline_dynamic_component_sum.hpp
  - ds/dynamic_connectivity/offline_dynamic_bipartiteness.hpp
  - ds/dynamic_connectivity/all.hpp
  timestamp: '2026-12-22 21:01:00+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/dynamic_connectivity/offline_dynamic_bipartiteness.test.cpp
  - verify/ds/dynamic_connectivity/dynamic_connectivity.test.cpp
  - verify/ds/dynamic_connectivity/dynamic_graph_vertex_add_component_sum.test.cpp
  - verify/ds/segtree/segment_tree_over_time.test.cpp
documentation_of: ds/segtree/segment_tree_over_time.hpp
layout: document
title: Segment Tree over Time
---

## Overview

`m1une::ds::SegmentTreeOverTime<Event>` applies each recorded event for its
half-open lifetime `[l, r)`. A depth-first traversal visits every time in
increasing order. Rollback removes changes when the traversal exits a node.
Use this for offline deletions when the active set determines each answer.

## Requirements and behavior

There are $T$ times numbered `0` through `T - 1`. Recording an event does
not advance time. Ranges satisfy `0 <= l <= r <= T`. Empty intervals are
recorded and never applied. Each event is stored once and referenced by ID.
`Event` must be movable. The event count must fit in `int`.

Provide a state with `snapshot()` and `rollback(mark)`. The traversal calls
`apply(state, const_event)` for each active event on the path to a leaf,
then `visit(state, time)` at the leaf. Event order can differ from insertion
order. For example, component membership is independent of the order of
unions, but a DSU representative may change. Store answers outside the
rollback state. The traversal restores the initial state through its rollback
operations and leaves the event log available for another run.

## Methods

Let $M$ be the number of recorded events. Costs assume constant-time
moves and callbacks, including amortized rollback per applied event. For
other states add the actual costs of $O(M\log T)$ applications and $O(T)$
snapshots, rollbacks and visits. Auxiliary space is $O(T+M\log T)$ plus state history.

| Method | Description | Complexity |
| --- | --- | --- |
| `explicit SegmentTreeOverTime(int times)` | Creates a timeline of nonnegative length. | $O(1)$ |
| `int size() const` | Returns the number of times. | $O(1)$ |
| `int event_count() const` | Returns the number of recorded intervals. | $O(1)$ |
| `void add(int l, int r, Event event)` | Records one event. | Amortized $O(1)$ |
| `template <class State, class Apply, class Visit> void run(State& state, Apply apply, Visit visit) const` | Visits every time once, even with no active events. | $O(T+M\log T)$ |

## Example

<!-- verify-run -->
```cpp
#include "ds/dsu/rollback_dsu.hpp"
#include "ds/segtree/segment_tree_over_time.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    using Edge = std::pair<int, int>;
    m1une::ds::SegmentTreeOverTime<Edge> log(3);
    log.add(0, 2, {0, 1});
    log.add(1, 3, {1, 2});
    m1une::ds::RollbackDsu dsu(3);
    std::vector<bool> connected(3);
    log.run(dsu, [](auto& d, const Edge& e) { d.merge(e.first, e.second); },
            [&](const auto& d, int t) { connected[t] = d.same(0, 2); });
    assert(!connected[0] && connected[1] && !connected[2]);
    assert(!dsu.same(0, 1));
}
```
