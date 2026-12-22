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
    path: ds/dynamic_connectivity/offline_dynamic_connectivity.hpp
    title: Offline Dynamic Connectivity
  - icon: ':heavy_check_mark:'
    path: ds/segtree/segment_tree_over_time.hpp
    title: Segment Tree over Time
  - icon: ':heavy_check_mark:'
    path: monoid/concept.hpp
    title: Monoid Concept
  - icon: ':heavy_check_mark:'
    path: monoid/xor.hpp
    title: Bitwise XOR Monoid
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: ds/dynamic_connectivity/all.hpp
    title: Dynamic Connectivity
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/ds/dynamic_connectivity/dynamic_connectivity.test.cpp
    title: verify/ds/dynamic_connectivity/dynamic_connectivity.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/dynamic_connectivity/offline_dynamic_bipartiteness.test.cpp
    title: verify/ds/dynamic_connectivity/offline_dynamic_bipartiteness.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"ds/dynamic_connectivity/offline_dynamic_bipartiteness.hpp\"\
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
    \ m1une::ds\n\n\n"
  code: "#ifndef M1UNE_DS_OFFLINE_DYNAMIC_BIPARTITENESS_HPP\n#define M1UNE_DS_OFFLINE_DYNAMIC_BIPARTITENESS_HPP\
    \ 1\n\n#include <cassert>\n#include <utility>\n#include <vector>\n\n#include \"\
    ../../monoid/xor.hpp\"\n#include \"../dsu/rollback_potentialized_dsu.hpp\"\n#include\
    \ \"offline_dynamic_connectivity.hpp\"\n\nnamespace m1une::ds {\n\nstruct OfflineDynamicBipartiteness\
    \ : internal::OfflineEdgeTimeline {\n   private:\n    struct State {\n       \
    \ RollbackPotentializedDsu<m1une::monoid::Xor<int>> parity;\n        bool valid\
    \ = true;\n\n        explicit State(int n) : parity(n) {}\n\n        std::pair<int,\
    \ bool> snapshot() { return {parity.snapshot(), valid}; }\n\n        void merge(int\
    \ u, int v) {\n            // Once a conflict appears, every descendant is also\
    \ invalid.\n            if (valid) valid = parity.merge(u, v, 1);\n        }\n\
    \n        void rollback(std::pair<int, bool> mark) {\n            parity.rollback(mark.first);\n\
    \            valid = mark.second;\n        }\n    };\n    std::vector<int> _queries;\n\
    \n   public:\n    OfflineDynamicBipartiteness() : OfflineDynamicBipartiteness(0)\
    \ {}\n    explicit OfflineDynamicBipartiteness(int n) : OfflineEdgeTimeline(n)\
    \ {}\n\n    int query_count() const { return int(_queries.size()); }\n\n    void\
    \ reserve_queries(int count) {\n        assert(count >= 0);\n        _queries.reserve(count);\n\
    \    }\n\n    int add_query() {\n        _queries.push_back(_time++);\n      \
    \  return query_count() - 1;\n    }\n\n    std::vector<bool> solve() const {\n\
    \        std::vector<bool> answers;\n        if (_queries.empty()) return answers;\n\
    \        answers.reserve(_queries.size());\n        State state(_n);\n       \
    \ traverse(state, [&](int time) {\n            if (answers.size() < _queries.size()\
    \ && _queries[answers.size()] == time) {\n                answers.push_back(state.valid);\n\
    \            }\n        });\n        return answers;\n    }\n};\n\n}  // namespace\
    \ m1une::ds\n\n#endif  // M1UNE_DS_OFFLINE_DYNAMIC_BIPARTITENESS_HPP\n"
  dependsOn:
  - monoid/xor.hpp
  - ds/dsu/rollback_potentialized_dsu.hpp
  - monoid/concept.hpp
  - ds/dynamic_connectivity/offline_dynamic_connectivity.hpp
  - ds/dsu/rollback_dsu.hpp
  - ds/segtree/segment_tree_over_time.hpp
  isVerificationFile: false
  path: ds/dynamic_connectivity/offline_dynamic_bipartiteness.hpp
  requiredBy:
  - ds/dynamic_connectivity/all.hpp
  timestamp: '2026-12-22 21:01:00+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/dynamic_connectivity/dynamic_connectivity.test.cpp
  - verify/ds/dynamic_connectivity/offline_dynamic_bipartiteness.test.cpp
documentation_of: ds/dynamic_connectivity/offline_dynamic_bipartiteness.hpp
layout: document
title: Offline Dynamic Bipartiteness
---

## Overview

`m1une::ds::OfflineDynamicBipartiteness` records undirected edge updates and
answers whether the entire graph can be two-colored at each query. It uses
a [segment tree over time](https://m1une.github.io/m1une_library/ds/segtree/segment_tree_over_time.hpp)
and a [rollback DSU with potentials](https://m1une.github.io/m1une_library/ds/dsu/rollback_potentialized_dsu.hpp).
Each active edge requires its endpoints to have different colors.

## Requirements and behavior

Vertices are numbered `[0, n)`. Parallel copies have separate edge IDs.
A self-loop makes the graph non-bipartite until removed. An empty graph
is bipartite. Store all operations before requesting answers. Each insertion,
successful deletion or query advances time once. Counts must fit in `int`.
Calling `solve()` preserves the log, so further operations can be appended.

## Methods

Let $N$ be the vertex count, $Q$ the operation count, $L$ the number of
insertions and $K$ the number of queries. The solver uses
$O(N+Q+L\log(Q+2))$ space. Edge and query IDs start at zero.

| Method | Description | Complexity |
| --- | --- | --- |
| `OfflineDynamicBipartiteness()` | Starts with zero vertices. | $O(1)$ |
| `explicit OfflineDynamicBipartiteness(int n)` | Starts with `n >= 0` isolated vertices. | $O(1)$ |
| `int size() const` | Returns the vertex count. | $O(1)$ |
| `int edge_count() const` | Counts insertions, including erased edges. | $O(1)$ |
| `int query_count() const` | Counts recorded queries. | $O(1)$ |
| `int operation_count() const` | Returns elapsed time. | $O(1)$ |
| `void reserve_edges(int count)` | Reserves insertion records. | $O(1+L)$ |
| `void reserve_queries(int count)` | Reserves query records. | $O(1+K)$ |
| `bool edge_alive(int edge_id) const` | Tests whether an inserted edge is currently active. | $O(1)$ |
| `int add_edge(int u, int v)` | Inserts an edge and returns its ID. | Amortized $O(1)$ |
| `bool erase_edge(int edge_id)` | Removes one inserted edge. Returns false without advancing time if already erased. | $O(1)$ |
| `int add_query()` | Records a whole-graph query and returns its ID. | Amortized $O(1)$ |
| `std::vector<bool> solve() const` | Returns answers in query order. | $O(1+N+Q+L\log(Q+2)\log(N+2))$ |

## Example

<!-- verify-run -->
```cpp
#include "ds/dynamic_connectivity/offline_dynamic_bipartiteness.hpp"
#include <cassert>

int main() {
    m1une::ds::OfflineDynamicBipartiteness g(3);
    g.add_edge(0, 1);
    g.add_edge(1, 2);
    int path = g.add_query();
    int edge = g.add_edge(2, 0);
    int triangle = g.add_query();
    g.erase_edge(edge);
    int restored = g.add_query();
    auto answers = g.solve();
    assert(answers[path] && !answers[triangle] && answers[restored]);
}
```
