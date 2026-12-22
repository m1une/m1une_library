---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/dsu/rollback_dsu.hpp
    title: Rollback DSU
  - icon: ':heavy_check_mark:'
    path: ds/dsu/rollback_potentialized_dsu.hpp
    title: Rollback Potentialized DSU
  - icon: ':heavy_check_mark:'
    path: ds/dynamic_connectivity/offline_dynamic_bipartiteness.hpp
    title: Offline Dynamic Bipartiteness
  - icon: ':heavy_check_mark:'
    path: ds/dynamic_connectivity/offline_dynamic_component_sum.hpp
    title: Offline Dynamic Graph Vertex Add Component Sum
  - icon: ':heavy_check_mark:'
    path: ds/dynamic_connectivity/offline_dynamic_connectivity.hpp
    title: Offline Dynamic Connectivity
  - icon: ':heavy_check_mark:'
    path: ds/dynamic_connectivity/online_dynamic_connectivity.hpp
    title: Online Dynamic Connectivity
  - icon: ':heavy_check_mark:'
    path: ds/dynamic_tree/link_cut_tree.hpp
    title: Link-Cut Tree
  - icon: ':heavy_check_mark:'
    path: ds/segtree/segment_tree_over_time.hpp
    title: Segment Tree over Time
  - icon: ':heavy_check_mark:'
    path: monoid/add.hpp
    title: Add Monoid
  - icon: ':heavy_check_mark:'
    path: monoid/concept.hpp
    title: Monoid Concept
  - icon: ':heavy_check_mark:'
    path: monoid/concept.hpp
    title: Monoid Concept
  - icon: ':heavy_check_mark:'
    path: monoid/xor.hpp
    title: Bitwise XOR Monoid
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/ds/dynamic_connectivity/dynamic_connectivity.test.cpp
    title: verify/ds/dynamic_connectivity/dynamic_connectivity.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"ds/dynamic_connectivity/all.hpp\"\n\n\n\n#line 1 \"ds/dynamic_connectivity/offline_dynamic_bipartiteness.hpp\"\
    \n\n\n\n#include <cassert>\n#include <utility>\n#include <vector>\n\n#line 1 \"\
    monoid/xor.hpp\"\n\n\n\nnamespace m1une {\nnamespace monoid {\n\n// Monoid for\
    \ bitwise XOR (Range XOR).\ntemplate <typename T>\nstruct Xor {\n    using value_type\
    \ = T;\n    static constexpr bool commutative = true;\n\n    // Returns the identity\
    \ element for bitwise XOR, which is 0.\n    static constexpr T id() {\n      \
    \  return T(0);\n    }\n\n    // Returns the bitwise XOR of a and b.\n    static\
    \ constexpr T op(const T& a, const T& b) {\n        return a ^ b;\n    }\n\n \
    \   static constexpr T inv(const T& x) {\n        return x;\n    }\n};\n\n}  //\
    \ namespace monoid\n}  // namespace m1une\n\n\n#line 1 \"ds/dsu/rollback_potentialized_dsu.hpp\"\
    \n\n\n\n#include <algorithm>\n#line 6 \"ds/dsu/rollback_potentialized_dsu.hpp\"\
    \n#include <concepts>\n#include <cstddef>\n#line 10 \"ds/dsu/rollback_potentialized_dsu.hpp\"\
    \n\n#line 1 \"monoid/concept.hpp\"\n\n\n\n#line 5 \"monoid/concept.hpp\"\n\nnamespace\
    \ m1une {\nnamespace monoid {\n\n// Concept to check if a type satisfies the requirements\
    \ of a Monoid.\n// A Monoid must have a `value_type`, an identity element `id()`,\
    \ and an associative binary operation `op()`.\ntemplate <typename M>\nconcept\
    \ IsMonoid = requires(typename M::value_type a, typename M::value_type b) {\n\
    \    // 1. Must define `value_type`\n    typename M::value_type;\n\n    // 2.\
    \ Must have a static method `id()` returning `value_type`\n    { M::id() } ->\
    \ std::same_as<typename M::value_type>;\n\n    // 3. Must have a static method\
    \ `op(a, b)` returning `value_type`\n    { M::op(a, b) } -> std::same_as<typename\
    \ M::value_type>;\n};\n\n// Concept for groups. A type satisfying this concept\
    \ must also obey the group\n// laws; concepts can check the interface but not\
    \ the algebraic properties.\ntemplate <typename M>\nconcept IsGroup = IsMonoid<M>\
    \ && requires(typename M::value_type a) {\n    { M::inv(a) } -> std::same_as<typename\
    \ M::value_type>;\n};\n\n// Concept for commutative groups. Commutativity is a\
    \ semantic requirement and\n// cannot be checked by a C++ concept.\ntemplate <typename\
    \ M>\nconcept IsCommutativeGroup = IsGroup<M>;\n\n}  // namespace monoid\n}  //\
    \ namespace m1une\n\n\n#line 12 \"ds/dsu/rollback_potentialized_dsu.hpp\"\n\n\
    namespace m1une {\nnamespace ds {\n\ntemplate <m1une::monoid::IsGroup Group>\n\
    \    requires std::equality_comparable<typename Group::value_type>\nstruct RollbackPotentializedDsu\
    \ {\n    using T = typename Group::value_type;\n\n   private:\n    struct HistoryEntry\
    \ {\n        int first;\n        int first_value;\n        int second;\n     \
    \   int second_value;\n        T second_diff;\n\n        HistoryEntry(int first_index,\
    \ int first_parent, int second_index,\n                     int second_parent,\
    \ T diff)\n            : first(first_index),\n              first_value(first_parent),\n\
    \              second(second_index),\n              second_value(second_parent),\n\
    \              second_diff(std::move(diff)) {}\n    };\n\n    int _n;\n    int\
    \ _component_count;\n    std::vector<int> _parent_or_size;\n    std::vector<T>\
    \ _diff_to_parent;\n    std::vector<HistoryEntry> _history;\n    std::vector<std::size_t>\
    \ _checkpoints;\n\n    static int check_size(int n) {\n        assert(0 <= n);\n\
    \        return n;\n    }\n\n    std::pair<int, T> leader_and_potential(int vertex)\
    \ const {\n        assert(0 <= vertex && vertex < _n);\n        T result = Group::id();\n\
    \        while (_parent_or_size[vertex] >= 0) {\n            result = Group::op(_diff_to_parent[vertex],\
    \ result);\n            vertex = _parent_or_size[vertex];\n        }\n       \
    \ return {vertex, std::move(result)};\n    }\n\n   public:\n    RollbackPotentializedDsu()\
    \ : RollbackPotentializedDsu(0) {}\n\n    explicit RollbackPotentializedDsu(int\
    \ n)\n        : _n(check_size(n)),\n          _component_count(_n),\n        \
    \  _parent_or_size(_n, -1),\n          _diff_to_parent(_n, Group::id()) {}\n\n\
    \    int size() const { return _n; }\n    bool empty() const { return _n == 0;\
    \ }\n    int component_count() const { return _component_count; }\n    int snapshot_count()\
    \ const { return int(_checkpoints.size()); }\n\n    void reserve_snapshots(int\
    \ count) {\n        assert(0 <= count);\n        _checkpoints.reserve(count);\n\
    \    }\n\n    int leader(int vertex) const {\n        return leader_and_potential(vertex).first;\n\
    \    }\n\n    bool same(int first, int second) const {\n        return leader(first)\
    \ == leader(second);\n    }\n\n    int group_size(int vertex) const {\n      \
    \  return -_parent_or_size[leader(vertex)];\n    }\n\n    int size(int vertex)\
    \ const { return group_size(vertex); }\n\n    T potential(int vertex) const {\n\
    \        return leader_and_potential(vertex).second;\n    }\n\n    T diff(int\
    \ first, int second) const {\n        assert(same(first, second));\n        return\
    \ Group::op(Group::inv(potential(first)), potential(second));\n    }\n\n    int\
    \ parent_or_size(int vertex) const {\n        assert(0 <= vertex && vertex < _n);\n\
    \        return _parent_or_size[vertex];\n    }\n\n    bool merge(int first, int\
    \ second, const T& difference) {\n        auto [first_root, first_potential] =\
    \ leader_and_potential(first);\n        auto [second_root, second_potential] =\
    \ leader_and_potential(second);\n        if (first_root == second_root) {\n  \
    \          return Group::op(Group::inv(first_potential), second_potential) ==\
    \ difference;\n        }\n\n        T second_from_first = Group::op(\n       \
    \     Group::op(first_potential, difference),\n            Group::inv(second_potential)\n\
    \        );\n        if (-_parent_or_size[first_root] < -_parent_or_size[second_root])\
    \ {\n            std::swap(first_root, second_root);\n            second_from_first\
    \ = Group::inv(second_from_first);\n        }\n\n        if (!_checkpoints.empty())\
    \ {\n            _history.emplace_back(\n                first_root, _parent_or_size[first_root],\
    \ second_root,\n                _parent_or_size[second_root], _diff_to_parent[second_root]\n\
    \            );\n        }\n        _parent_or_size[first_root] += _parent_or_size[second_root];\n\
    \        _parent_or_size[second_root] = first_root;\n        _diff_to_parent[second_root]\
    \ = std::move(second_from_first);\n        --_component_count;\n        return\
    \ true;\n    }\n\n   private:\n    void restore_one() {\n        HistoryEntry\
    \ entry = std::move(_history.back());\n        _history.pop_back();\n        _parent_or_size[entry.first]\
    \ = entry.first_value;\n        _parent_or_size[entry.second] = entry.second_value;\n\
    \        _diff_to_parent[entry.second] = std::move(entry.second_diff);\n     \
    \   ++_component_count;\n    }\n\n   public:\n    int snapshot() { _checkpoints.push_back(_history.size());\
    \ return int(_checkpoints.size()); }\n\n    void rollback(int state) {\n     \
    \   assert(1 <= state && state <= snapshot_count());\n        while (_history.size()\
    \ > _checkpoints[state - 1]) restore_one();\n        _checkpoints.resize(state);\n\
    \    }\n\n    void clear_history() { _history.clear(); _checkpoints.clear(); }\n\
    \n    std::vector<std::vector<int>> groups() const {\n        std::vector<int>\
    \ leaders(_n);\n        std::vector<int> sizes(_n);\n        for (int vertex =\
    \ 0; vertex < _n; ++vertex) {\n            leaders[vertex] = leader(vertex);\n\
    \            ++sizes[leaders[vertex]];\n        }\n        std::vector<std::vector<int>>\
    \ result(_n);\n        for (int vertex = 0; vertex < _n; ++vertex) {\n       \
    \     result[vertex].reserve(sizes[vertex]);\n        }\n        for (int vertex\
    \ = 0; vertex < _n; ++vertex) {\n            result[leaders[vertex]].push_back(vertex);\n\
    \        }\n        result.erase(\n            std::remove_if(\n             \
    \   result.begin(), result.end(),\n                [](const std::vector<int>&\
    \ group) { return group.empty(); }\n            ),\n            result.end()\n\
    \        );\n        return result;\n    }\n};\n\n}  // namespace ds\n}  // namespace\
    \ m1une\n\n\n#line 1 \"ds/dynamic_connectivity/offline_dynamic_connectivity.hpp\"\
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
    \n\n\n\n#include <bit>\n#line 7 \"ds/segtree/segment_tree_over_time.hpp\"\n#include\
    \ <limits>\n#line 10 \"ds/segtree/segment_tree_over_time.hpp\"\n\nnamespace m1une::ds\
    \ {\n\nnamespace internal {\n\n// Read intervals directly from the caller's log,\
    \ including open edge lifetimes.\n// Each node gets a contiguous slice of ids.\
    \ Events themselves stay in the log.\ntemplate <class Interval, class State, class\
    \ Apply, class Visit>\nvoid traverse_time_intervals(int times, int count, Interval\
    \ interval,\n                             State& state, Apply apply, Visit visit)\
    \ {\n    if (!times) return;\n    const std::size_t base = std::bit_ceil(std::size_t(times));\n\
    \    auto distribute = [&](auto append) {\n        for (int id = 0; id < count;\
    \ ++id) {\n            auto [l, r] = interval(id);\n            std::size_t left\
    \ = base + l, right = base + r;\n            while (left < right) {\n        \
    \        if (left & 1) append(left++, id);\n                if (right & 1) append(--right,\
    \ id);\n                left /= 2;\n                right /= 2;\n            }\n\
    \        }\n    };\n    std::vector<std::size_t> offset(2 * base + 1);\n    distribute([&](std::size_t\
    \ node, int) { ++offset[node + 1]; });\n    for (std::size_t i = 1; i <= 2 * base;\
    \ ++i) offset[i] += offset[i - 1];\n    std::vector<int> ids(offset.back());\n\
    \    // Fill from the start, then shift the end offsets back by one slot.\n  \
    \  distribute([&](std::size_t node, int id) { ids[offset[node]++] = id; });\n\
    \    for (std::size_t i = 2 * base; i > 0; --i) offset[i] = offset[i - 1];\n\n\
    \    auto dfs = [&](auto&& self, std::size_t node, std::size_t left, std::size_t\
    \ width) -> void {\n        if (left >= std::size_t(times)) return;\n        auto\
    \ mark = state.snapshot();\n        for (auto i = offset[node]; i < offset[node\
    \ + 1]; ++i) apply(state, ids[i]);\n        if (width == 1) {\n            visit(state,\
    \ int(left));\n        } else {\n            self(self, 2 * node, left, width\
    \ / 2);\n            self(self, 2 * node + 1, left + width / 2, width / 2);\n\
    \        }\n        state.rollback(mark);\n    };\n    dfs(dfs, 1, 0, base);\n\
    }\n\n}  // namespace internal\n\ntemplate <class Event>\nclass SegmentTreeOverTime\
    \ {\n    struct Entry {\n        int l, r;\n        Event event;\n    };\n   \
    \ int _times;\n    std::vector<Entry> _events;\n\n   public:\n    explicit SegmentTreeOverTime(int\
    \ times) : _times(times) { assert(times >= 0); }\n\n    int size() const { return\
    \ _times; }\n    int event_count() const { return int(_events.size()); }\n\n \
    \   void add(int l, int r, Event event) {\n        assert(0 <= l && l <= r &&\
    \ r <= _times);\n        assert(_events.size() < std::numeric_limits<int>::max());\n\
    \        _events.push_back({l, r, std::move(event)});\n    }\n\n    // The active\
    \ set is exact, but event order across nodes is unspecified.\n    template <class\
    \ State, class Apply, class Visit>\n    void run(State& state, Apply apply, Visit\
    \ visit) const {\n        auto interval = [&](int id) { return std::pair(_events[id].l,\
    \ _events[id].r); };\n        auto apply_id = [&](State& current, int id) { apply(current,\
    \ _events[id].event); };\n        internal::traverse_time_intervals(_times, event_count(),\
    \ interval, state, apply_id, visit);\n    }\n};\n\n}  // namespace m1une::ds\n\
    \n\n#line 11 \"ds/dynamic_connectivity/offline_dynamic_connectivity.hpp\"\n\n\
    namespace m1une {\nnamespace ds {\n\nnamespace internal {\n\n// Shared edge lifetimes.\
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
    }  // namespace ds\n}  // namespace m1une\n\n\n#line 11 \"ds/dynamic_connectivity/offline_dynamic_bipartiteness.hpp\"\
    \n\nnamespace m1une::ds {\n\nstruct OfflineDynamicBipartiteness : internal::OfflineEdgeTimeline\
    \ {\n   private:\n    struct State {\n        RollbackPotentializedDsu<m1une::monoid::Xor<int>>\
    \ parity;\n        bool valid = true;\n\n        explicit State(int n) : parity(n)\
    \ {}\n\n        std::pair<int, bool> snapshot() { return {parity.snapshot(), valid};\
    \ }\n\n        void merge(int u, int v) {\n            // Once a conflict appears,\
    \ every descendant is also invalid.\n            if (valid) valid = parity.merge(u,\
    \ v, 1);\n        }\n\n        void rollback(std::pair<int, bool> mark) {\n  \
    \          parity.rollback(mark.first);\n            valid = mark.second;\n  \
    \      }\n    };\n    std::vector<int> _queries;\n\n   public:\n    OfflineDynamicBipartiteness()\
    \ : OfflineDynamicBipartiteness(0) {}\n    explicit OfflineDynamicBipartiteness(int\
    \ n) : OfflineEdgeTimeline(n) {}\n\n    int query_count() const { return int(_queries.size());\
    \ }\n\n    void reserve_queries(int count) {\n        assert(count >= 0);\n  \
    \      _queries.reserve(count);\n    }\n\n    int add_query() {\n        _queries.push_back(_time++);\n\
    \        return query_count() - 1;\n    }\n\n    std::vector<bool> solve() const\
    \ {\n        std::vector<bool> answers;\n        if (_queries.empty()) return\
    \ answers;\n        answers.reserve(_queries.size());\n        State state(_n);\n\
    \        traverse(state, [&](int time) {\n            if (answers.size() < _queries.size()\
    \ && _queries[answers.size()] == time) {\n                answers.push_back(state.valid);\n\
    \            }\n        });\n        return answers;\n    }\n};\n\n}  // namespace\
    \ m1une::ds\n\n\n#line 1 \"ds/dynamic_connectivity/offline_dynamic_component_sum.hpp\"\
    \n\n\n\n#line 8 \"ds/dynamic_connectivity/offline_dynamic_component_sum.hpp\"\n\
    \n#line 10 \"ds/dynamic_connectivity/offline_dynamic_component_sum.hpp\"\n\nnamespace\
    \ m1une {\nnamespace ds {\n\ntemplate <class T>\nstruct OfflineDynamicComponentSum\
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
    \ ds\n}  // namespace m1une\n\n\n#line 1 \"ds/dynamic_connectivity/online_dynamic_connectivity.hpp\"\
    \n\n\n\n#line 6 \"ds/dynamic_connectivity/online_dynamic_connectivity.hpp\"\n\
    #include <cstdint>\n#line 9 \"ds/dynamic_connectivity/online_dynamic_connectivity.hpp\"\
    \n\n#line 1 \"monoid/add.hpp\"\n\n\n\nnamespace m1une {\nnamespace monoid {\n\n\
    // Monoid for addition (Range Sum).\ntemplate <typename T>\nstruct Add {\n   \
    \ using value_type = T;\n    static constexpr bool commutative = true;\n\n   \
    \ // Returns the identity element for addition, which is 0.\n    static constexpr\
    \ T id() {\n        return T(0);\n    }\n\n    // Returns the sum of a and b.\n\
    \    static constexpr T op(const T& a, const T& b) {\n        return a + b;\n\
    \    }\n\n    static constexpr T inv(const T& x) {\n        return -x;\n    }\n\
    };\n\n}  // namespace monoid\n}  // namespace m1une\n\n\n#line 1 \"ds/dynamic_tree/link_cut_tree.hpp\"\
    \n\n\n\n#line 6 \"ds/dynamic_tree/link_cut_tree.hpp\"\n#include <type_traits>\n\
    #line 9 \"ds/dynamic_tree/link_cut_tree.hpp\"\n\n#line 11 \"ds/dynamic_tree/link_cut_tree.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\n\ntemplate <m1une::monoid::IsCommutativeGroup\
    \ Group>\nstruct LinkCutTree {\n    using T = typename Group::value_type;\n\n\
    \   private:\n    struct Node {\n        int left = -1;\n        int right = -1;\n\
    \        int parent = -1;\n        bool rev = false;\n        int size = 1;\n\
    \        int virtual_size = 0;\n        int all_size = 1;\n        T value = Group::id();\n\
    \        T prod = Group::id();\n        T rev_prod = Group::id();\n        T virtual_prod\
    \ = Group::id();\n        T all_prod = Group::id();\n    };\n\n    struct EdgeInfo\
    \ {\n        int u = -1;\n        int v = -1;\n        int node = -1;\n      \
    \  bool alive = false;\n    };\n\n    std::vector<Node> _nodes;\n    std::vector<EdgeInfo>\
    \ _edges;\n    std::vector<int> _path_buffer;\n\n    static T make_node_value(const\
    \ T& value, int) {\n        return value;\n    }\n\n    static T make_node_value(T&&\
    \ value, int) {\n        return std::move(value);\n    }\n\n    template <class\
    \ U>\n    requires (!std::same_as<U, T>) && (\n        requires(U x) { Group::make(x);\
    \ } ||\n        requires(U x, int i) { Group::make(x, i); } ||\n        std::convertible_to<U,\
    \ T>\n    )\n    static T make_node_value(const U& value, int index) {\n     \
    \   if constexpr (requires(U x) { Group::make(x); }) {\n            return Group::make(value);\n\
    \        } else if constexpr (requires(U x, int i) { Group::make(x, i); }) {\n\
    \            return Group::make(value, index);\n        } else {\n           \
    \ return static_cast<T>(value);\n        }\n    }\n\n    int child_size(int node)\
    \ const {\n        return node == -1 ? 0 : _nodes[node].size;\n    }\n\n    int\
    \ child_all_size(int node) const {\n        return node == -1 ? 0 : _nodes[node].all_size;\n\
    \    }\n\n    T child_prod(int node) const {\n        return node == -1 ? Group::id()\
    \ : _nodes[node].prod;\n    }\n\n    T child_rev_prod(int node) const {\n    \
    \    return node == -1 ? Group::id() : _nodes[node].rev_prod;\n    }\n\n    T\
    \ child_all_prod(int node) const {\n        return node == -1 ? Group::id() :\
    \ _nodes[node].all_prod;\n    }\n\n    T node_subtree_prod(int node) const {\n\
    \        const Node& x = _nodes[node];\n        return Group::op(x.value, x.virtual_prod);\n\
    \    }\n\n    int node_subtree_size(int node) const {\n        return 1 + _nodes[node].virtual_size;\n\
    \    }\n\n    bool is_splay_root(int node) const {\n        int parent = _nodes[node].parent;\n\
    \        return parent == -1 || (_nodes[parent].left != node && _nodes[parent].right\
    \ != node);\n    }\n\n    void update(int node) {\n        Node& x = _nodes[node];\n\
    \        x.size = 1 + child_size(x.left) + child_size(x.right);\n        x.all_size\
    \ = 1 + x.virtual_size + child_all_size(x.left) + child_all_size(x.right);\n \
    \       x.prod = Group::op(Group::op(child_prod(x.left), x.value), child_prod(x.right));\n\
    \        x.rev_prod = Group::op(Group::op(child_rev_prod(x.right), x.value), child_rev_prod(x.left));\n\
    \        x.all_prod = Group::op(Group::op(child_all_prod(x.left), x.value),\n\
    \                                Group::op(x.virtual_prod, child_all_prod(x.right)));\n\
    \    }\n\n    void add_virtual_child(int node, int child) {\n        if (child\
    \ == -1) return;\n        Node& x = _nodes[node];\n        x.virtual_size += _nodes[child].all_size;\n\
    \        x.virtual_prod = Group::op(x.virtual_prod, _nodes[child].all_prod);\n\
    \    }\n\n    void remove_virtual_child(int node, int child) {\n        if (child\
    \ == -1) return;\n        Node& x = _nodes[node];\n        x.virtual_size -= _nodes[child].all_size;\n\
    \        x.virtual_prod = Group::op(x.virtual_prod, Group::inv(_nodes[child].all_prod));\n\
    \    }\n\n    void apply_reverse(int node) {\n        if (node == -1) return;\n\
    \        Node& x = _nodes[node];\n        std::swap(x.left, x.right);\n      \
    \  std::swap(x.prod, x.rev_prod);\n        x.rev = !x.rev;\n    }\n\n    void\
    \ push(int node) {\n        if (node == -1 || !_nodes[node].rev) return;\n   \
    \     apply_reverse(_nodes[node].left);\n        apply_reverse(_nodes[node].right);\n\
    \        _nodes[node].rev = false;\n    }\n\n    void push_to(int node) {\n  \
    \      _path_buffer.clear();\n        int cur = node;\n        _path_buffer.push_back(cur);\n\
    \        while (!is_splay_root(cur)) {\n            cur = _nodes[cur].parent;\n\
    \            _path_buffer.push_back(cur);\n        }\n        for (int i = int(_path_buffer.size())\
    \ - 1; i >= 0; i--) push(_path_buffer[i]);\n    }\n\n    void rotate(int node)\
    \ {\n        int parent = _nodes[node].parent;\n        int grand = _nodes[parent].parent;\n\
    \        bool is_right = _nodes[parent].right == node;\n        int middle = is_right\
    \ ? _nodes[node].left : _nodes[node].right;\n\n        if (!is_splay_root(parent))\
    \ {\n            if (_nodes[grand].left == parent) {\n                _nodes[grand].left\
    \ = node;\n            } else {\n                _nodes[grand].right = node;\n\
    \            }\n        }\n        _nodes[node].parent = grand;\n\n        if\
    \ (is_right) {\n            _nodes[node].left = parent;\n            _nodes[parent].right\
    \ = middle;\n        } else {\n            _nodes[node].right = parent;\n    \
    \        _nodes[parent].left = middle;\n        }\n        if (middle != -1) _nodes[middle].parent\
    \ = parent;\n        _nodes[parent].parent = node;\n\n        update(parent);\n\
    \        update(node);\n    }\n\n    void splay(int node) {\n        push_to(node);\n\
    \        while (!is_splay_root(node)) {\n            int parent = _nodes[node].parent;\n\
    \            int grand = _nodes[parent].parent;\n            if (!is_splay_root(parent))\
    \ {\n                bool zig_zig = (_nodes[parent].left == node) == (_nodes[grand].left\
    \ == parent);\n                rotate(zig_zig ? parent : node);\n            }\n\
    \            rotate(node);\n        }\n    }\n\n    int access(int node) {\n \
    \       int last = -1;\n        for (int cur = node; cur != -1; cur = _nodes[cur].parent)\
    \ {\n            splay(cur);\n            add_virtual_child(cur, _nodes[cur].right);\n\
    \            remove_virtual_child(cur, last);\n            _nodes[cur].right =\
    \ last;\n            if (last != -1) _nodes[last].parent = cur;\n            update(cur);\n\
    \            last = cur;\n        }\n        splay(node);\n        return last;\n\
    \    }\n\n    void check_vertex(int v) const {\n        assert(0 <= v && v < int(_nodes.size()));\n\
    \    }\n\n    void check_edge(int edge_id) const {\n        assert(0 <= edge_id\
    \ && edge_id < int(_edges.size()));\n    }\n\n   public:\n    LinkCutTree() =\
    \ default;\n\n    explicit LinkCutTree(int n) {\n        assert(0 <= n);\n   \
    \     _nodes.reserve(n);\n        for (int i = 0; i < n; i++) add_vertex();\n\
    \    }\n\n    explicit LinkCutTree(const std::vector<T>& values) {\n        _nodes.reserve(values.size());\n\
    \        for (int i = 0; i < int(values.size()); i++) add_vertex(values[i]);\n\
    \    }\n\n    explicit LinkCutTree(std::vector<T>&& values) {\n        _nodes.reserve(values.size());\n\
    \        for (int i = 0; i < int(values.size()); i++) add_vertex(std::move(values[i]));\n\
    \    }\n\n    template <class U>\n    requires (!std::same_as<U, T>) && (\n  \
    \      requires(U x) { Group::make(x); } ||\n        requires(U x, int i) { Group::make(x,\
    \ i); } ||\n        std::convertible_to<U, T>\n    )\n    explicit LinkCutTree(const\
    \ std::vector<U>& values) {\n        _nodes.reserve(values.size());\n        for\
    \ (int i = 0; i < int(values.size()); i++) add_vertex(make_node_value(values[i],\
    \ i));\n    }\n\n    int size() const {\n        return int(_nodes.size());\n\
    \    }\n\n    bool empty() const {\n        return _nodes.empty();\n    }\n\n\
    \    int add_vertex(const T& value = Group::id()) {\n        Node node;\n    \
    \    node.value = value;\n        node.prod = value;\n        node.rev_prod =\
    \ value;\n        node.all_prod = value;\n        _nodes.push_back(std::move(node));\n\
    \        return int(_nodes.size()) - 1;\n    }\n\n    int add_vertex(T&& value)\
    \ {\n        Node node;\n        node.value = std::move(value);\n        node.prod\
    \ = node.value;\n        node.rev_prod = node.value;\n        node.all_prod =\
    \ node.value;\n        _nodes.push_back(std::move(node));\n        return int(_nodes.size())\
    \ - 1;\n    }\n\n    template <class U>\n    requires (!std::same_as<std::remove_cvref_t<U>,\
    \ T>) && (\n        requires(U x) { Group::make(x); } ||\n        requires(U x,\
    \ int i) { Group::make(x, i); } ||\n        std::convertible_to<U, T>\n    )\n\
    \    int add_vertex(const U& value) {\n        return add_vertex(make_node_value(value,\
    \ size()));\n    }\n\n    int edge_count() const {\n        return int(_edges.size());\n\
    \    }\n\n    bool edge_alive(int edge_id) const {\n        check_edge(edge_id);\n\
    \        return _edges[edge_id].alive;\n    }\n\n    int edge_node(int edge_id)\
    \ const {\n        check_edge(edge_id);\n        return _edges[edge_id].node;\n\
    \    }\n\n    std::pair<int, int> edge_endpoints(int edge_id) const {\n      \
    \  check_edge(edge_id);\n        return {_edges[edge_id].u, _edges[edge_id].v};\n\
    \    }\n\n    const T& get(int v) const {\n        check_vertex(v);\n        return\
    \ _nodes[v].value;\n    }\n\n    const T& operator[](int v) const {\n        return\
    \ get(v);\n    }\n\n    void set(int v, const T& value) {\n        check_vertex(v);\n\
    \        access(v);\n        _nodes[v].value = value;\n        update(v);\n  \
    \  }\n\n    void set(int v, T&& value) {\n        check_vertex(v);\n        access(v);\n\
    \        _nodes[v].value = std::move(value);\n        update(v);\n    }\n\n  \
    \  template <class U>\n    requires (!std::same_as<std::remove_cvref_t<U>, T>)\
    \ && (\n        requires(U x) { Group::make(x); } ||\n        requires(U x, int\
    \ i) { Group::make(x, i); } ||\n        std::convertible_to<U, T>\n    )\n   \
    \ void set(int v, const U& value) {\n        set(v, make_node_value(value, v));\n\
    \    }\n\n    // Makes `v` the represented root of its component.\n    void evert(int\
    \ v) {\n        check_vertex(v);\n        access(v);\n        apply_reverse(v);\n\
    \    }\n\n    // Alias for `evert(v)`; changes the represented root to `v`.\n\
    \    void reroot(int v) {\n        evert(v);\n    }\n\n    // Returns the current\
    \ represented root of `v`'s component.\n    int component_root(int v) {\n    \
    \    check_vertex(v);\n        access(v);\n        int cur = v;\n        push(cur);\n\
    \        while (_nodes[cur].left != -1) {\n            cur = _nodes[cur].left;\n\
    \            push(cur);\n        }\n        splay(cur);\n        return cur;\n\
    \    }\n\n    // Alias for `component_root(v)`.\n    int root(int v) {\n     \
    \   return component_root(v);\n    }\n\n    bool connected(int u, int v) {\n \
    \       check_vertex(u);\n        check_vertex(v);\n        if (u == v) return\
    \ true;\n        return component_root(u) == component_root(v);\n    }\n\n   \
    \ bool same(int u, int v) {\n        return connected(u, v);\n    }\n\n    //\
    \ Links two components. Internally calls `evert(u)`, so the represented root may\
    \ change.\n    bool link(int u, int v) {\n        check_vertex(u);\n        check_vertex(v);\n\
    \        if (u == v) return false;\n        evert(u);\n        if (component_root(v)\
    \ == u) return false;\n        access(v);\n        _nodes[u].parent = v;\n   \
    \     add_virtual_child(v, u);\n        update(v);\n        return true;\n   \
    \ }\n\n    // Links `child` under `parent`. This is the same operation as `link(child,\
    \ parent)`;\n    // it internally calls `evert(child)`, so that side's represented\
    \ root may change.\n    bool link_parent(int child, int parent) {\n        return\
    \ link(child, parent);\n    }\n\n    int link_edge(int u, int v, const T& value\
    \ = Group::id()) {\n        check_vertex(u);\n        check_vertex(v);\n     \
    \   if (u == v || connected(u, v)) return -1;\n        int edge_id = int(_edges.size());\n\
    \        int node = add_vertex(value);\n        _edges.push_back(EdgeInfo{u, v,\
    \ node, true});\n        bool ok1 = link(u, node);\n        bool ok2 = link(node,\
    \ v);\n        assert(ok1 && ok2);\n        return edge_id;\n    }\n\n    int\
    \ link_edge(int u, int v, T&& value) {\n        check_vertex(u);\n        check_vertex(v);\n\
    \        if (u == v || connected(u, v)) return -1;\n        int edge_id = int(_edges.size());\n\
    \        int node = add_vertex(std::move(value));\n        _edges.push_back(EdgeInfo{u,\
    \ v, node, true});\n        bool ok1 = link(u, node);\n        bool ok2 = link(node,\
    \ v);\n        assert(ok1 && ok2);\n        return edge_id;\n    }\n\n    template\
    \ <class U>\n    requires (!std::same_as<std::remove_cvref_t<U>, T>) && (\n  \
    \      requires(U x) { Group::make(x); } ||\n        requires(U x, int i) { Group::make(x,\
    \ i); } ||\n        std::convertible_to<U, T>\n    )\n    int link_edge(int u,\
    \ int v, const U& value) {\n        check_vertex(u);\n        check_vertex(v);\n\
    \        if (u == v || connected(u, v)) return -1;\n        return link_edge(u,\
    \ v, make_node_value(value, size()));\n    }\n\n    // Cuts edge `(u, v)`. Internally\
    \ calls `evert(u)`, so the represented root may change.\n    bool cut(int u, int\
    \ v) {\n        check_vertex(u);\n        check_vertex(v);\n        if (u == v)\
    \ return false;\n        evert(u);\n        access(v);\n        if (_nodes[v].left\
    \ != u || _nodes[u].right != -1) return false;\n        _nodes[v].left = -1;\n\
    \        _nodes[u].parent = -1;\n        update(v);\n        return true;\n  \
    \  }\n\n    // Cuts the parent edge of `v` in the current represented-root orientation.\n\
    \    // Unlike `cut(u, v)`, this does not call `evert`.\n    bool cut_parent(int\
    \ v) {\n        check_vertex(v);\n        access(v);\n        int left = _nodes[v].left;\n\
    \        if (left == -1) return false;\n        _nodes[v].left = -1;\n       \
    \ _nodes[left].parent = -1;\n        update(v);\n        return true;\n    }\n\
    \n    bool cut_edge(int edge_id) {\n        check_edge(edge_id);\n        EdgeInfo&\
    \ edge = _edges[edge_id];\n        if (!edge.alive) return false;\n        bool\
    \ ok1 = cut(edge.u, edge.node);\n        bool ok2 = cut(edge.node, edge.v);\n\
    \        if (ok1 && ok2) edge.alive = false;\n        return ok1 && ok2;\n   \
    \ }\n\n    const T& get_edge(int edge_id) const {\n        return get(edge_node(edge_id));\n\
    \    }\n\n    void set_edge(int edge_id, const T& value) {\n        set(edge_node(edge_id),\
    \ value);\n    }\n\n    void set_edge(int edge_id, T&& value) {\n        set(edge_node(edge_id),\
    \ std::move(value));\n    }\n\n    template <class U>\n    requires (!std::same_as<std::remove_cvref_t<U>,\
    \ T>) && (\n        requires(U x) { Group::make(x); } ||\n        requires(U x,\
    \ int i) { Group::make(x, i); } ||\n        std::convertible_to<U, T>\n    )\n\
    \    void set_edge(int edge_id, const U& value) {\n        set(edge_node(edge_id),\
    \ make_node_value(value, edge_node(edge_id)));\n    }\n\n    // Returns the path\
    \ product from `u` to `v`. Internally calls `evert(u)`,\n    // so the represented\
    \ root may change.\n    T prod(int u, int v) {\n        check_vertex(u);\n   \
    \     check_vertex(v);\n        assert(connected(u, v));\n        evert(u);\n\
    \        access(v);\n        return _nodes[v].prod;\n    }\n\n    // Alias for\
    \ `prod(u, v)`. Internally calls `evert(u)`,\n    // so the represented root may\
    \ change.\n    T path_prod(int u, int v) {\n        return prod(u, v);\n    }\n\
    \n    // Returns the number of vertices on path `u`-`v`. Internally calls `evert(u)`,\n\
    \    // so the represented root may change.\n    int path_size(int u, int v) {\n\
    \        check_vertex(u);\n        check_vertex(v);\n        assert(connected(u,\
    \ v));\n        evert(u);\n        access(v);\n        return _nodes[v].size;\n\
    \    }\n\n    // Returns the `k`-th vertex on path `u`-`v`. Internally calls `evert(u)`,\n\
    \    // so the represented root may change.\n    int kth_vertex(int u, int v,\
    \ int k) {\n        check_vertex(u);\n        check_vertex(v);\n        assert(connected(u,\
    \ v));\n        evert(u);\n        access(v);\n        assert(0 <= k && k < _nodes[v].size);\n\
    \n        int cur = v;\n        while (true) {\n            push(cur);\n     \
    \       int left_size = child_size(_nodes[cur].left);\n            if (k < left_size)\
    \ {\n                cur = _nodes[cur].left;\n            } else if (k == left_size)\
    \ {\n                splay(cur);\n                return cur;\n            } else\
    \ {\n                k -= left_size + 1;\n                cur = _nodes[cur].right;\n\
    \            }\n        }\n    }\n\n    int lca(int u, int v) {\n        check_vertex(u);\n\
    \        check_vertex(v);\n        if (!connected(u, v)) return -1;\n        if\
    \ (u == v) return u;\n        access(u);\n        return access(v);\n    }\n\n\
    \    // Returns the aggregate of `v`'s subtree when the represented tree is rooted\
    \ at `root`.\n    // Internally calls `evert(root)`, so the represented root may\
    \ change.\n    T subtree_prod(int root, int v) {\n        check_vertex(root);\n\
    \        check_vertex(v);\n        assert(connected(root, v));\n        evert(root);\n\
    \        access(v);\n        return node_subtree_prod(v);\n    }\n\n    // Returns\
    \ the aggregate of `v`'s subtree with respect to the current represented root.\n\
    \    T subtree_prod(int v) {\n        check_vertex(v);\n        access(v);\n \
    \       return node_subtree_prod(v);\n    }\n\n    // Returns the size of `v`'s\
    \ subtree when the represented tree is rooted at `root`.\n    // Internally calls\
    \ `evert(root)`, so the represented root may change.\n    int subtree_size(int\
    \ root, int v) {\n        check_vertex(root);\n        check_vertex(v);\n    \
    \    assert(connected(root, v));\n        evert(root);\n        access(v);\n \
    \       return node_subtree_size(v);\n    }\n\n    // Returns the size of `v`'s\
    \ subtree with respect to the current represented root.\n    int subtree_size(int\
    \ v) {\n        check_vertex(v);\n        access(v);\n        return node_subtree_size(v);\n\
    \    }\n\n    // Returns the aggregate of the whole connected component containing\
    \ `v`.\n    T component_prod(int v) {\n        int r = root(v);\n        return\
    \ subtree_prod(r, r);\n    }\n\n    // Returns the number of vertices in the connected\
    \ component containing `v`.\n    int component_size(int v) {\n        int r =\
    \ root(v);\n        return subtree_size(r, r);\n    }\n\n    // Returns the child\
    \ of `root` that lies on path `root`-`v`.\n    int child_toward(int root, int\
    \ v) {\n        check_vertex(root);\n        check_vertex(v);\n        assert(root\
    \ != v);\n        assert(connected(root, v));\n        return kth_vertex(root,\
    \ v, 1);\n    }\n\n    // Returns the aggregate of the entire branch of `root`\
    \ that contains `v`.\n    T branch_prod(int root, int v) {\n        check_vertex(root);\n\
    \        check_vertex(v);\n        assert(root != v);\n        int child = child_toward(root,\
    \ v);\n        return subtree_prod(root, child);\n    }\n\n    // Returns the\
    \ size of the entire branch of `root` that contains `v`.\n    int branch_size(int\
    \ root, int v) {\n        check_vertex(root);\n        check_vertex(v);\n    \
    \    assert(root != v);\n        int child = child_toward(root, v);\n        return\
    \ subtree_size(root, child);\n    }\n\n    // Returns the parent of `v` when rooted\
    \ at `root`, or `-1` if `v == root`.\n    int parent(int root, int v) {\n    \
    \    check_vertex(root);\n        check_vertex(v);\n        if (root == v) return\
    \ -1;\n        assert(connected(root, v));\n        int d = path_size(root, v);\n\
    \        assert(2 <= d);\n        return kth_vertex(root, v, d - 2);\n    }\n\n\
    \    // Returns `v`'s rooted subtree aggregate excluding the child-side subtree.\n\
    \    T subtree_prod_excluding_child(int root, int v, int child) {\n        check_vertex(root);\n\
    \        check_vertex(v);\n        check_vertex(child);\n        assert(parent(root,\
    \ child) == v);\n        T whole = subtree_prod(root, v);\n        T sub = subtree_prod(root,\
    \ child);\n        return Group::op(whole, Group::inv(sub));\n    }\n\n    //\
    \ Returns `v`'s rooted subtree size excluding the child-side subtree.\n    int\
    \ subtree_size_excluding_child(int root, int v, int child) {\n        check_vertex(root);\n\
    \        check_vertex(v);\n        check_vertex(child);\n        assert(parent(root,\
    \ child) == v);\n        return subtree_size(root, v) - subtree_size(root, child);\n\
    \    }\n};\n\n}  // namespace ds\n}  // namespace m1une\n\n\n#line 12 \"ds/dynamic_connectivity/online_dynamic_connectivity.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\n\nstruct OnlineDynamicConnectivity {\n\
    \   private:\n    using Forest = LinkCutTree<m1une::monoid::Add<int>>;\n\n   \
    \ struct Edge {\n        int u;\n        int v;\n        bool alive;\n       \
    \ bool tree;\n        int previous_u = -1;\n        int next_u = -1;\n       \
    \ int previous_v = -1;\n        int next_v = -1;\n    };\n\n    int _n;\n    int\
    \ _component_count;\n    int _active_edge_count = 0;\n    Forest _forest;\n  \
    \  std::vector<Edge> _edges;\n    std::vector<int> _tree_head;\n    std::vector<int>\
    \ _non_tree_head;\n    std::vector<std::uint32_t> _visited;\n    std::vector<std::uint32_t>\
    \ _edge_visited;\n    std::uint32_t _visit_token = 0;\n    std::vector<int> _stack;\n\
    \    std::vector<int> _component;\n\n    int endpoint_side(const Edge& edge, int\
    \ v) const {\n        return edge.u == v ? 0 : 1;\n    }\n\n    int& previous(Edge&\
    \ edge, int side) {\n        return side == 0 ? edge.previous_u : edge.previous_v;\n\
    \    }\n\n    int& next(Edge& edge, int side) {\n        return side == 0 ? edge.next_u\
    \ : edge.next_v;\n    }\n\n    int next(const Edge& edge, int side) const {\n\
    \        return side == 0 ? edge.next_u : edge.next_v;\n    }\n\n    void insert_one(std::vector<int>&\
    \ head, int edge_id, int v, int side) {\n        Edge& edge = _edges[edge_id];\n\
    \        int old_head = head[v];\n        previous(edge, side) = -1;\n       \
    \ next(edge, side) = old_head;\n        if (old_head != -1) {\n            Edge&\
    \ old_edge = _edges[old_head];\n            previous(old_edge, endpoint_side(old_edge,\
    \ v)) = edge_id;\n        }\n        head[v] = edge_id;\n    }\n\n    void erase_one(std::vector<int>&\
    \ head, int edge_id, int v, int side) {\n        Edge& edge = _edges[edge_id];\n\
    \        int previous_id = previous(edge, side);\n        int next_id = next(edge,\
    \ side);\n        if (previous_id == -1) {\n            head[v] = next_id;\n \
    \       } else {\n            Edge& previous_edge = _edges[previous_id];\n   \
    \         next(previous_edge, endpoint_side(previous_edge, v)) = next_id;\n  \
    \      }\n        if (next_id != -1) {\n            Edge& next_edge = _edges[next_id];\n\
    \            previous(next_edge, endpoint_side(next_edge, v)) = previous_id;\n\
    \        }\n        previous(edge, side) = -1;\n        next(edge, side) = -1;\n\
    \    }\n\n    void insert_incident(std::vector<int>& head, int edge_id) {\n  \
    \      const Edge& edge = _edges[edge_id];\n        int u = edge.u;\n        int\
    \ v = edge.v;\n        insert_one(head, edge_id, u, 0);\n        if (u != v) insert_one(head,\
    \ edge_id, v, 1);\n    }\n\n    void erase_incident(std::vector<int>& head, int\
    \ edge_id) {\n        const Edge& edge = _edges[edge_id];\n        int u = edge.u;\n\
    \        int v = edge.v;\n        erase_one(head, edge_id, u, 0);\n        if\
    \ (u != v) erase_one(head, edge_id, v, 1);\n    }\n\n    void make_tree_edge(int\
    \ edge_id) {\n        Edge& edge = _edges[edge_id];\n        assert(edge.alive\
    \ && !edge.tree && edge.u != edge.v);\n        erase_incident(_non_tree_head,\
    \ edge_id);\n        bool linked = _forest.link(edge.u, edge.v);\n        assert(linked);\n\
    \        edge.tree = true;\n        insert_incident(_tree_head, edge_id);\n  \
    \      _component_count--;\n    }\n\n    void collect_component(int start) {\n\
    \        _visit_token++;\n        if (_visit_token == 0) {\n            std::fill(_visited.begin(),\
    \ _visited.end(), 0);\n            std::fill(_edge_visited.begin(), _edge_visited.end(),\
    \ 0);\n            _visit_token = 1;\n        }\n        _stack.clear();\n   \
    \     _component.clear();\n        _visited[start] = _visit_token;\n        _stack.push_back(start);\n\
    \        while (!_stack.empty()) {\n            int v = _stack.back();\n     \
    \       _stack.pop_back();\n            _component.push_back(v);\n           \
    \ for (int edge_id = _tree_head[v]; edge_id != -1;) {\n                const Edge&\
    \ edge = _edges[edge_id];\n                int edge_side = endpoint_side(edge,\
    \ v);\n                edge_id = next(edge, edge_side);\n                int to\
    \ = edge.u ^ edge.v ^ v;\n                if (_visited[to] == _visit_token) continue;\n\
    \                _visited[to] = _visit_token;\n                _stack.push_back(to);\n\
    \            }\n        }\n    }\n\n    void reconnect(int u, int v) {\n     \
    \   int start = _forest.component_size(u) <= _forest.component_size(v) ? u : v;\n\
    \        collect_component(start);\n        int replacement = -1;\n        for\
    \ (int x : _component) {\n            for (int edge_id = _non_tree_head[x]; edge_id\
    \ != -1;) {\n                const Edge& edge = _edges[edge_id];\n           \
    \     int edge_side = endpoint_side(edge, x);\n                int current_edge\
    \ = edge_id;\n                edge_id = next(edge, edge_side);\n             \
    \   if (_edge_visited[current_edge] == _visit_token) continue;\n             \
    \   _edge_visited[current_edge] = _visit_token;\n                if (_visited[edge.u]\
    \ != _visit_token || _visited[edge.v] != _visit_token) {\n                   \
    \ replacement = current_edge;\n                    break;\n                }\n\
    \            }\n            if (replacement != -1) break;\n        }\n       \
    \ if (replacement != -1) make_tree_edge(replacement);\n    }\n\n   public:\n \
    \   OnlineDynamicConnectivity() : OnlineDynamicConnectivity(0) {}\n\n    explicit\
    \ OnlineDynamicConnectivity(int n)\n        : _n(n),\n          _component_count(n),\n\
    \          _forest(n),\n          _tree_head(n, -1),\n          _non_tree_head(n,\
    \ -1),\n          _visited(n, 0) {\n        assert(0 <= n);\n    }\n\n    int\
    \ size() const {\n        return _n;\n    }\n\n    int edge_count() const {\n\
    \        return int(_edges.size());\n    }\n\n    int active_edge_count() const\
    \ {\n        return _active_edge_count;\n    }\n\n    int component_count() const\
    \ {\n        return _component_count;\n    }\n\n    void reserve_edges(int count)\
    \ {\n        assert(0 <= count);\n        _edges.reserve(count);\n        _edge_visited.reserve(count);\n\
    \    }\n\n    bool edge_alive(int edge_id) const {\n        assert(0 <= edge_id\
    \ && edge_id < int(_edges.size()));\n        return _edges[edge_id].alive;\n \
    \   }\n\n    std::pair<int, int> edge_endpoints(int edge_id) const {\n       \
    \ assert(0 <= edge_id && edge_id < int(_edges.size()));\n        return {_edges[edge_id].u,\
    \ _edges[edge_id].v};\n    }\n\n    bool connected(int u, int v) {\n        assert(0\
    \ <= u && u < _n);\n        assert(0 <= v && v < _n);\n        return _forest.connected(u,\
    \ v);\n    }\n\n    bool same(int u, int v) {\n        return connected(u, v);\n\
    \    }\n\n    int component_size(int v) {\n        assert(0 <= v && v < _n);\n\
    \        return _forest.component_size(v);\n    }\n\n    int add_edge(int u, int\
    \ v) {\n        assert(0 <= u && u < _n);\n        assert(0 <= v && v < _n);\n\
    \        bool is_tree = u != v && _forest.link(u, v);\n        int edge_id = int(_edges.size());\n\
    \        Edge edge;\n        edge.u = u;\n        edge.v = v;\n        edge.alive\
    \ = true;\n        edge.tree = is_tree;\n        _edges.push_back(edge);\n   \
    \     _edge_visited.push_back(0);\n        _active_edge_count++;\n        if (is_tree)\
    \ {\n            insert_incident(_tree_head, edge_id);\n            _component_count--;\n\
    \        } else {\n            insert_incident(_non_tree_head, edge_id);\n   \
    \     }\n        return edge_id;\n    }\n\n    bool erase_edge(int edge_id) {\n\
    \        assert(0 <= edge_id && edge_id < int(_edges.size()));\n        Edge&\
    \ edge = _edges[edge_id];\n        if (!edge.alive) return false;\n        edge.alive\
    \ = false;\n        _active_edge_count--;\n        if (!edge.tree) {\n       \
    \     erase_incident(_non_tree_head, edge_id);\n            return true;\n   \
    \     }\n\n        erase_incident(_tree_head, edge_id);\n        bool cut = _forest.cut(edge.u,\
    \ edge.v);\n        assert(cut);\n        _component_count++;\n        reconnect(edge.u,\
    \ edge.v);\n        return true;\n    }\n};\n\n}  // namespace ds\n}  // namespace\
    \ m1une\n\n\n#line 8 \"ds/dynamic_connectivity/all.hpp\"\n\n\n"
  code: '#ifndef M1UNE_DYNAMIC_CONNECTIVITY_ALL_HPP

    #define M1UNE_DYNAMIC_CONNECTIVITY_ALL_HPP 1


    #include "offline_dynamic_bipartiteness.hpp"

    #include "offline_dynamic_component_sum.hpp"

    #include "offline_dynamic_connectivity.hpp"

    #include "online_dynamic_connectivity.hpp"


    #endif  // M1UNE_DYNAMIC_CONNECTIVITY_ALL_HPP

    '
  dependsOn:
  - ds/dynamic_connectivity/offline_dynamic_bipartiteness.hpp
  - monoid/xor.hpp
  - ds/dsu/rollback_potentialized_dsu.hpp
  - monoid/concept.hpp
  - ds/dynamic_connectivity/offline_dynamic_connectivity.hpp
  - ds/dsu/rollback_dsu.hpp
  - ds/segtree/segment_tree_over_time.hpp
  - ds/dynamic_connectivity/offline_dynamic_component_sum.hpp
  - ds/dynamic_connectivity/online_dynamic_connectivity.hpp
  - monoid/add.hpp
  - ds/dynamic_tree/link_cut_tree.hpp
  - monoid/concept.hpp
  isVerificationFile: false
  path: ds/dynamic_connectivity/all.hpp
  requiredBy: []
  timestamp: '2026-12-22 21:01:00+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/dynamic_connectivity/dynamic_connectivity.test.cpp
documentation_of: ds/dynamic_connectivity/all.hpp
layout: document
title: Dynamic Connectivity
---

## Choosing a Connectivity Algorithm

For undirected graphs, choose by the updates you must support and when you
need each answer. Let $N$ be the vertex count and $M$ the stored edge count.
Include the linked header separately for static graphs and DSU variants.

| Workload | Use | Cost |
| --- | --- | --- |
| List the components of a fixed graph | [`connected_components`](https://m1une.github.io/m1une_library/graph/connected_components.hpp) | $O(N+M)$ total |
| Insert edges and ask whether two vertices are connected | [`Dsu`](https://m1une.github.io/m1une_library/ds/dsu/dsu.hpp) | Amortized $O(\alpha(N))$ per operation |
| Undo recent merges or return to a snapshot | [`RollbackDsu`](https://m1une.github.io/m1une_library/ds/dsu/rollback_dsu.hpp) | $O(\log N)$ queries and amortized merges, $O(1)$ per merge undone |
| Check for odd cycles after insertions or deletions | [`OfflineDynamicBipartiteness`](https://m1une.github.io/m1une_library/ds/dynamic_connectivity/offline_dynamic_bipartiteness.hpp) | Record whole-graph queries and call `solve()`. |
| Arbitrary deletions, all operations known | [`OfflineDynamicConnectivity`](https://m1une.github.io/m1une_library/ds/dynamic_connectivity/offline_dynamic_connectivity.hpp) | Record queries with `add_query` and call `solve()` once. |
| Edge updates, vertex additions and component sums, all operations known | [`OfflineDynamicComponentSum<T>`](https://m1une.github.io/m1une_library/ds/dynamic_connectivity/offline_dynamic_component_sum.hpp) | Record additions with `add_value` and queries with `add_query`. Call `solve()` once. |
| Arbitrary deletions, the next operation depends on an answer | [`OnlineDynamicConnectivity`](https://m1une.github.io/m1une_library/ds/dynamic_connectivity/online_dynamic_connectivity.hpp) | Amortized $O(\log N)$ insertions and queries. Tree-edge deletions may scan a component. |

For $Q$ recorded operations including $L$ insertions, all three offline solvers
use $O(N+(Q+L\log Q)\log N)$ time. All four dynamic solvers return a
distinct ID for each insertion. Pass that ID to `erase_edge` to delete
one copy of a parallel edge.

For **directed** graphs, `connected_components` ignores orientation.
Use [`strongly_connected_components`](https://m1une.github.io/m1une_library/graph/scc.hpp) for mutual
reachability. For a known insertion order, [`incremental_scc`](https://m1une.github.io/m1une_library/graph/incremental_scc.hpp)
computes when each inserted edge's endpoints first belong to the same SCC
at or after its insertion.

## Included Headers

| Header | Use case |
| --- | --- |
| [`ds/dynamic_connectivity/online_dynamic_connectivity.hpp`](https://m1une.github.io/m1une_library/ds/dynamic_connectivity/online_dynamic_connectivity.hpp) | Operations must be answered immediately. |
| [`ds/dynamic_connectivity/offline_dynamic_bipartiteness.hpp`](https://m1une.github.io/m1une_library/ds/dynamic_connectivity/offline_dynamic_bipartiteness.hpp) | Test whether all active edges admit a two-coloring. |
| [`ds/dynamic_connectivity/offline_dynamic_component_sum.hpp`](https://m1une.github.io/m1une_library/ds/dynamic_connectivity/offline_dynamic_component_sum.hpp) | Add to individual vertices and query component sums offline. |
| [`ds/dynamic_connectivity/offline_dynamic_connectivity.hpp`](https://m1une.github.io/m1une_library/ds/dynamic_connectivity/offline_dynamic_connectivity.hpp) | The operation log may be processed together for faster deletion handling. |

All four structures maintain an undirected multigraph and erase edges by id.
