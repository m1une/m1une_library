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
  - icon: ':heavy_check_mark:'
    path: utilities/fast_io.hpp
    title: Fast IO
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/unionfind
    links:
    - https://judge.yosupo.jp/problem/unionfind
  bundledCode: "#line 1 \"verify/ds/dynamic_connectivity/offline_dynamic_bipartiteness.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/unionfind\"\n\n#line 1 \"\
    ds/dynamic_connectivity/offline_dynamic_bipartiteness.hpp\"\n\n\n\n#include <cassert>\n\
    #include <utility>\n#include <vector>\n\n#line 1 \"monoid/xor.hpp\"\n\n\n\nnamespace\
    \ m1une {\nnamespace monoid {\n\n// Monoid for bitwise XOR (Range XOR).\ntemplate\
    \ <typename T>\nstruct Xor {\n    using value_type = T;\n    static constexpr\
    \ bool commutative = true;\n\n    // Returns the identity element for bitwise\
    \ XOR, which is 0.\n    static constexpr T id() {\n        return T(0);\n    }\n\
    \n    // Returns the bitwise XOR of a and b.\n    static constexpr T op(const\
    \ T& a, const T& b) {\n        return a ^ b;\n    }\n\n    static constexpr T\
    \ inv(const T& x) {\n        return x;\n    }\n};\n\n}  // namespace monoid\n\
    }  // namespace m1une\n\n\n#line 1 \"ds/dsu/rollback_potentialized_dsu.hpp\"\n\
    \n\n\n#include <algorithm>\n#line 6 \"ds/dsu/rollback_potentialized_dsu.hpp\"\n\
    #include <concepts>\n#include <cstddef>\n#line 10 \"ds/dsu/rollback_potentialized_dsu.hpp\"\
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
    \ m1une::ds\n\n\n#line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line 5 \"utilities/fast_io.hpp\"\
    \n#include <array>\n#include <cerrno>\n#include <charconv>\n#line 9 \"utilities/fast_io.hpp\"\
    \n#include <cstdio>\n#include <cstdlib>\n#include <cstdint>\n#include <cstring>\n\
    #include <iterator>\n#include <string>\n#include <sys/stat.h>\n#include <type_traits>\n\
    #line 18 \"utilities/fast_io.hpp\"\n#include <unistd.h>\n#line 20 \"utilities/fast_io.hpp\"\
    \n\nnamespace m1une {\nnamespace utilities {\n\nstruct FastOutput;\n\nnamespace\
    \ internal {\n\n// Shared with the convenience helpers in template.hpp.\ninline\
    \ FastOutput* standard_output_instance = nullptr;\n\n// Detect std::begin(x),\
    \ std::end(x).\ntemplate <class T, class = void>\nstruct is_range : std::false_type\
    \ {};\n\ntemplate <class T>\nstruct is_range<T, std::void_t<\n    decltype(std::begin(std::declval<T&>())),\n\
    \    decltype(std::end(std::declval<T&>()))\n>> : std::true_type {};\n\ntemplate\
    \ <class T>\ninline constexpr bool is_range_v = is_range<T>::value;\n\ntemplate\
    \ <class T>\nusing range_reference_t = decltype(*std::begin(std::declval<T&>()));\n\
    \ntemplate <class T>\nusing range_value_t = std::remove_cv_t<std::remove_reference_t<range_reference_t<T>>>;\n\
    \ntemplate <class T, class = void>\nstruct range_stored_value {\n    using type\
    \ = range_value_t<T>;\n};\n\ntemplate <class T>\nstruct range_stored_value<T,\
    \ std::void_t<typename std::remove_cv_t<std::remove_reference_t<T>>::value_type>>\
    \ {\n    using type = typename std::remove_cv_t<std::remove_reference_t<T>>::value_type;\n\
    };\n\ntemplate <class T>\nusing range_stored_value_t = typename range_stored_value<T>::type;\n\
    \n// Treat strings and C strings as scalar output objects, not as ranges.\ntemplate\
    \ <class T>\nstruct is_char_array : std::false_type {};\n\ntemplate <class T,\
    \ std::size_t N>\nstruct is_char_array<T[N]>\n    : std::bool_constant<std::is_same_v<std::remove_cv_t<T>,\
    \ char>> {};\n\ntemplate <class T>\nstruct is_string_like\n    : std::bool_constant<\n\
    \          std::is_same_v<std::decay_t<T>, std::string>\n          || std::is_same_v<std::decay_t<T>,\
    \ const char*>\n          || std::is_same_v<std::decay_t<T>, char*>\n        \
    \  || is_char_array<std::remove_reference_t<T>>::value\n      > {};\n\ntemplate\
    \ <class T>\ninline constexpr bool is_string_like_v = is_string_like<T>::value;\n\
    \n// ModInt-like type: x.val() is printable, and x can be assigned from long long.\n\
    template <class T, class = void>\nstruct has_val_method : std::false_type {};\n\
    \ntemplate <class T>\nstruct has_val_method<T, std::void_t<decltype(std::declval<const\
    \ T&>().val())>>\n    : std::true_type {};\n\ntemplate <class T>\ninline constexpr\
    \ bool has_val_method_v = has_val_method<T>::value;\n\ntemplate <class T, class\
    \ = void>\nstruct has_static_mod_raw : std::false_type {};\n\ntemplate <class\
    \ T>\nstruct has_static_mod_raw<\n    T, std::void_t<decltype(T::mod()), decltype(T::raw(std::declval<uint32_t>()))>>\n\
    \    : std::true_type {};\n\ntemplate <class T>\ninline constexpr bool has_static_mod_raw_v\
    \ = has_static_mod_raw<T>::value;\n\n// libstdc++ before GCC 16 does not classify\
    \ __int128 as an integral type in\n// strict ISO modes such as -std=c++23. Keep\
    \ the fast-I/O interface independent\n// of that implementation detail.\ntemplate\
    \ <class T>\ninline constexpr bool is_integral_v =\n    std::is_integral_v<T>\n\
    \    || std::is_same_v<std::remove_cv_t<T>, __int128_t>\n    || std::is_same_v<std::remove_cv_t<T>,\
    \ __uint128_t>;\n\ntemplate <class T>\ninline constexpr bool is_signed_v =\n \
    \   std::is_signed_v<T>\n    || std::is_same_v<std::remove_cv_t<T>, __int128_t>;\n\
    \ntemplate <class T>\nstruct make_unsigned {\n    using type = std::make_unsigned_t<T>;\n\
    };\n\ntemplate <>\nstruct make_unsigned<__int128_t> {\n    using type = __uint128_t;\n\
    };\n\ntemplate <>\nstruct make_unsigned<__uint128_t> {\n    using type = __uint128_t;\n\
    };\n\ntemplate <class T>\nusing make_unsigned_t = typename make_unsigned<std::remove_cv_t<T>>::type;\n\
    \n}  // namespace internal\n\nstruct FastInput {\n    static constexpr int buffer_size\
    \ = 1 << 20;\n\n   private:\n    std::FILE* _stream;\n    char _buffer[buffer_size];\n\
    \    int _position;\n    int _length;\n    int _file_descriptor;\n    bool _streaming;\n\
    \n    bool refill() {\n        _position = 0;\n        if (_streaming) {\n   \
    \         ssize_t length;\n            do {\n                length = ::read(_file_descriptor,\
    \ _buffer, buffer_size);\n            } while (length < 0 && errno == EINTR);\n\
    \            if (length <= 0) {\n                _length = 0;\n              \
    \  return false;\n            }\n            _length = int(length);\n        }\
    \ else {\n            _length = int(std::fread(_buffer, 1, buffer_size, _stream));\n\
    \        }\n        return _length != 0;\n    }\n\n    template <class T>\n  \
    \  bool read_integer_from_stream(T& value) {\n        if (!skip_spaces()) return\
    \ false;\n        int c = read_char_raw();\n\n        bool negative = false;\n\
    \        if (c == '-') {\n            negative = true;\n            c = read_char_raw();\n\
    \        }\n\n        if constexpr (internal::is_signed_v<T>) {\n            T\
    \ result = 0;\n            while ('0' <= c && c <= '9') {\n                result\
    \ = negative ? result * 10 - (c - '0')\n                                  : result\
    \ * 10 + (c - '0');\n                c = read_char_raw();\n            }\n   \
    \         value = result;\n        } else {\n            T result = 0;\n     \
    \       while ('0' <= c && c <= '9') {\n                result = result * 10 +\
    \ T(c - '0');\n                c = read_char_raw();\n            }\n         \
    \   value = negative ? T(0) - result : result;\n        }\n        return true;\n\
    \    }\n\n    bool prepare_number() {\n        if (_length - _position >= 64)\
    \ return true;\n        const int remaining = _length - _position;\n        if\
    \ (remaining > 0) std::memmove(_buffer, _buffer + _position, remaining);\n   \
    \     const int added = int(std::fread(_buffer + remaining, 1, buffer_size - remaining,\
    \ _stream));\n        _position = 0;\n        _length = remaining + added;\n \
    \       if (_length < buffer_size) _buffer[_length] = '\\0';\n        return _length\
    \ != 0;\n    }\n\n   public:\n    explicit FastInput(std::FILE* stream = stdin)\n\
    \        : _stream(stream),\n          _position(0),\n          _length(0),\n\
    \          _file_descriptor(::fileno(stream)),\n          _streaming([&] {\n \
    \             struct stat status;\n              return _file_descriptor >= 0\n\
    \                     && ::fstat(_file_descriptor, &status) == 0\n           \
    \          && !S_ISREG(status.st_mode);\n          }()) {}\n\n    FastInput(const\
    \ FastInput&) = delete;\n    FastInput& operator=(const FastInput&) = delete;\n\
    \n    int read_char_raw() {\n        if (_position == _length && !refill()) return\
    \ EOF;\n        return _buffer[_position++];\n    }\n\n    bool skip_spaces()\
    \ {\n        int c = read_char_raw();\n        while (c != EOF && c <= ' ') c\
    \ = read_char_raw();\n        if (c == EOF) return false;\n        --_position;\n\
    \        return true;\n    }\n\n    bool read(char& value) {\n        if (!skip_spaces())\
    \ return false;\n        value = char(read_char_raw());\n        return true;\n\
    \    }\n\n    bool read(std::string& value) {\n        if (!skip_spaces()) return\
    \ false;\n        value.clear();\n        while (true) {\n            const int\
    \ begin = _position;\n            while (_position < _length &&\n            \
    \       static_cast<unsigned char>(_buffer[_position]) > ' ') {\n            \
    \    ++_position;\n            }\n            value.append(_buffer + begin, _position\
    \ - begin);\n            if (_position < _length) {\n                ++_position;\n\
    \                return true;\n            }\n            if (!refill()) return\
    \ true;\n        }\n    }\n\n    bool read(bool& value) {\n        int x;\n  \
    \      if (!read(x)) return false;\n        value = x != 0;\n        return true;\n\
    \    }\n\n    template <class T>\n    std::enable_if_t<\n        internal::is_integral_v<T>\n\
    \            && !std::is_same_v<std::remove_cv_t<T>, bool>\n            && !std::is_same_v<std::remove_cv_t<T>,\
    \ char>,\n        bool\n    >\n    read(T& value) {\n        if (_streaming) return\
    \ read_integer_from_stream(value);\n        if (!prepare_number()) return false;\n\
    \        int c = static_cast<unsigned char>(_buffer[_position++]);\n        while\
    \ (c <= ' ') c = static_cast<unsigned char>(_buffer[_position++]);\n\n       \
    \ bool negative = false;\n        if (c == '-') {\n            negative = true;\n\
    \            c = static_cast<unsigned char>(_buffer[_position++]);\n        }\n\
    \n        if constexpr (internal::is_signed_v<T>) {\n            T result = 0;\n\
    \            while ('0' <= c && c <= '9') {\n                const int first =\
    \ c - '0';\n                const int second = static_cast<unsigned char>(_buffer[_position])\
    \ - '0';\n                if (0 <= second && second <= 9) {\n                \
    \    result = negative ? result * 100 - (first * 10 + second)\n              \
    \                        : result * 100 + (first * 10 + second);\n           \
    \         ++_position;\n                } else {\n                    result =\
    \ negative ? result * 10 - first : result * 10 + first;\n                }\n \
    \               c = static_cast<unsigned char>(_buffer[_position++]);\n      \
    \      }\n            value = result;\n        } else {\n            T result\
    \ = 0;\n            while ('0' <= c && c <= '9') {\n                const unsigned\
    \ first = unsigned(c - '0');\n                const int second = static_cast<unsigned\
    \ char>(_buffer[_position]) - '0';\n                if (0 <= second && second\
    \ <= 9) {\n                    result = result * 100 + T(first * 10 + unsigned(second));\n\
    \                    ++_position;\n                } else {\n                \
    \    result = result * 10 + T(first);\n                }\n                c =\
    \ static_cast<unsigned char>(_buffer[_position++]);\n            }\n         \
    \   value = negative ? T(0) - result : result;\n        }\n        if (_position\
    \ > _length) _position = _length;\n        return true;\n    }\n\n    template\
    \ <class T>\n    std::enable_if_t<std::is_floating_point_v<T>, bool>\n    read(T&\
    \ value) {\n        if (!skip_spaces()) return false;\n        int c = read_char_raw();\n\
    \        bool negative = false;\n        if (c == '-' || c == '+') {\n       \
    \     negative = c == '-';\n            c = read_char_raw();\n        }\n\n  \
    \      long double result = 0;\n        while ('0' <= c && c <= '9') {\n     \
    \       result = result * 10 + (c - '0');\n            c = read_char_raw();\n\
    \        }\n        if (c == '.') {\n            long double place = 0.1L;\n \
    \           c = read_char_raw();\n            while ('0' <= c && c <= '9') {\n\
    \                result += (c - '0') * place;\n                place *= 0.1L;\n\
    \                c = read_char_raw();\n            }\n        }\n        if (c\
    \ == 'e' || c == 'E') {\n            c = read_char_raw();\n            bool exponent_negative\
    \ = false;\n            if (c == '-' || c == '+') {\n                exponent_negative\
    \ = c == '-';\n                c = read_char_raw();\n            }\n         \
    \   int exponent = 0;\n            while ('0' <= c && c <= '9') {\n          \
    \      exponent = exponent * 10 + (c - '0');\n                c = read_char_raw();\n\
    \            }\n            long double scale = 1;\n            long double power\
    \ = 10;\n            while (exponent > 0) {\n                if (exponent & 1)\
    \ scale *= power;\n                power *= power;\n                exponent >>=\
    \ 1;\n            }\n            result = exponent_negative ? result / scale :\
    \ result * scale;\n        }\n        value = static_cast<T>(negative ? -result\
    \ : result);\n        return true;\n    }\n\n    template <class T>\n    std::enable_if_t<\n\
    \        internal::has_val_method_v<T>\n            && !internal::is_integral_v<T>\n\
    \            && !internal::is_range_v<T>,\n        bool\n    >\n    read(T& value)\
    \ {\n        long long x;\n        if (!read(x)) return false;\n        if constexpr\
    \ (internal::has_static_mod_raw_v<T>) {\n            if (x >= 0 && uint64_t(x)\
    \ < uint64_t(T::mod())) {\n                value = T::raw(uint32_t(x));\n    \
    \        } else {\n                value = T(x);\n            }\n        } else\
    \ {\n            value = T(x);\n        }\n        return true;\n    }\n\n   \
    \ template <class First, class Second>\n    bool read(std::pair<First, Second>&\
    \ value) {\n        if (!read(value.first)) return false;\n        return read(value.second);\n\
    \    }\n\n    template <class Range>\n    std::enable_if_t<\n        internal::is_range_v<Range>\n\
    \            && !internal::is_string_like_v<Range>,\n        bool\n    >\n   \
    \ read(Range& range) {\n        using StoredValue = internal::range_stored_value_t<Range>;\n\
    \        constexpr bool nested = internal::is_range_v<StoredValue>\n         \
    \                       && !internal::is_string_like_v<StoredValue>;\n\n     \
    \   for (auto&& value : range) {\n            if constexpr (std::is_same_v<StoredValue,\
    \ bool> && !nested) {\n                bool x;\n                if (!read(x))\
    \ return false;\n                value = x;\n            } else {\n          \
    \      if (!read(value)) return false;\n            }\n        }\n        return\
    \ true;\n    }\n\n    template <class First, class Second, class... Rest>\n  \
    \  bool read(First& first, Second& second, Rest&... rest) {\n        if (!read(first))\
    \ return false;\n        return read(second, rest...);\n    }\n\n    template\
    \ <class T>\n    FastInput& operator>>(T& value) {\n        if (!read(value))\
    \ std::abort();\n        return *this;\n    }\n};\n\nstruct FastOutput {\n   \
    \ static constexpr int buffer_size = 1 << 20;\n\n   private:\n    inline static\
    \ const auto digit_quads = [] {\n        std::array<char, 40000> result{};\n \
    \       for (int i = 0; i < 10000; i++) {\n            int value = i;\n      \
    \      for (int j = 3; j >= 0; j--) {\n                result[4 * i + j] = char('0'\
    \ + value % 10);\n                value /= 10;\n            }\n        }\n   \
    \     return result;\n    }();\n\n    std::FILE* _stream;\n    char _buffer[buffer_size];\n\
    \    int _position;\n    int _precision;\n    std::chars_format _float_format;\n\
    \    char _range_separator;\n    std::string* _capture = nullptr;\n\n    template\
    \ <class T>\n    std::string format_cell(const T& value) {\n        std::string\
    \ result;\n        struct CaptureGuard {\n            std::string*& target;\n\
    \            std::string* previous;\n            ~CaptureGuard() { target = previous;\
    \ }\n        } guard{_capture, _capture};\n        _capture = &result;\n     \
    \   write(value);\n        return result;\n    }\n\n    template <class Matrix>\n\
    \    void write_aligned_matrix(const Matrix& matrix) {\n        std::vector<std::vector<std::string>>\
    \ rows;\n        std::vector<std::size_t> widths;\n        for (const auto& row\
    \ : matrix) {\n            auto& cells = rows.emplace_back();\n            std::size_t\
    \ column = 0;\n            for (const auto& value : row) {\n                cells.push_back(format_cell(value));\n\
    \                if (column == widths.size()) widths.push_back(0);\n         \
    \       widths[column] = std::max(widths[column], cells.back().size());\n    \
    \            ++column;\n            }\n        }\n        bool first = true;\n\
    \        for (const auto& row : rows) {\n            if (!first) write_char('\\\
    n');\n            first = false;\n            for (std::size_t column = 0; column\
    \ < row.size(); ++column) {\n                if (column != 0) write_char(_range_separator);\n\
    \                for (std::size_t padding = row[column].size();\n            \
    \         padding < widths[column]; ++padding) {\n                    write_char('\
    \ ');\n                }\n                write(row[column]);\n            }\n\
    \        }\n    }\n\n   public:\n    explicit FastOutput(std::FILE* stream = stdout)\n\
    \        : _stream(stream),\n          _position(0),\n          _precision(6),\n\
    \          _float_format(std::chars_format::general),\n          _range_separator('\
    \ ') {\n        if (_stream == stdout\n            && internal::standard_output_instance\
    \ == nullptr) {\n            internal::standard_output_instance = this;\n    \
    \    }\n    }\n\n    FastOutput(const FastOutput&) = delete;\n    FastOutput&\
    \ operator=(const FastOutput&) = delete;\n\n    ~FastOutput() {\n        flush();\n\
    \        if (internal::standard_output_instance == this) {\n            internal::standard_output_instance\
    \ = nullptr;\n        }\n    }\n\n    void flush() {\n        if (_position !=\
    \ 0) {\n            std::fwrite(_buffer, 1, _position, _stream);\n           \
    \ _position = 0;\n        }\n        std::fflush(_stream);\n    }\n\n    void\
    \ write_char(char c) {\n        if (_capture != nullptr) {\n            _capture->push_back(c);\n\
    \            return;\n        }\n        if (_position == buffer_size) flush();\n\
    \        _buffer[_position++] = c;\n    }\n\n    void write(const char* s) {\n\
    \        while (*s != '\\0') write_char(*s++);\n    }\n\n    void write(const\
    \ std::string& s) {\n        if (_capture != nullptr) {\n            _capture->append(s);\n\
    \            return;\n        }\n        std::size_t position = 0;\n        while\
    \ (position < s.size()) {\n            if (_position == buffer_size) flush();\n\
    \            const std::size_t copied =\n                std::min<std::size_t>(buffer_size\
    \ - _position, s.size() - position);\n            std::memcpy(_buffer + _position,\
    \ s.data() + position, copied);\n            _position += int(copied);\n     \
    \       position += copied;\n        }\n    }\n\n    void write(char c) {\n  \
    \      write_char(c);\n    }\n\n    void write(bool value) {\n        write_char(value\
    \ ? '1' : '0');\n    }\n\n    template <class T>\n    std::enable_if_t<std::is_floating_point_v<T>>\n\
    \    write(T value) {\n        char digits[128];\n        auto [end, error] =\
    \ std::to_chars(\n            digits,\n            digits + sizeof(digits),\n\
    \            value,\n            _float_format,\n            _precision\n    \
    \    );\n        if (error != std::errc()) std::abort();\n        for (const char*\
    \ pointer = digits; pointer != end; pointer++) {\n            write_char(*pointer);\n\
    \        }\n    }\n\n    template <class T>\n    std::enable_if_t<\n        internal::is_integral_v<T>\n\
    \            && !std::is_same_v<std::remove_cv_t<T>, bool>\n            && !std::is_same_v<std::remove_cv_t<T>,\
    \ char>\n    >\n    write(T value) {\n        using Raw = std::remove_cv_t<T>;\n\
    \        using Unsigned = internal::make_unsigned_t<Raw>;\n\n        Unsigned\
    \ magnitude;\n        if constexpr (internal::is_signed_v<Raw>) {\n          \
    \  if (value < 0) {\n                write_char('-');\n                magnitude\
    \ = Unsigned(0) - Unsigned(value);\n            } else {\n                magnitude\
    \ = Unsigned(value);\n            }\n        } else {\n            magnitude =\
    \ value;\n        }\n\n        if (magnitude == 0) {\n            write_char('0');\n\
    \            return;\n        }\n\n        unsigned chunks[16];\n        int count\
    \ = 0;\n        while (magnitude >= 10000) {\n            const Unsigned quotient\
    \ = magnitude / 10000;\n            chunks[count++] = unsigned(magnitude - quotient\
    \ * 10000);\n            magnitude = quotient;\n        }\n        if (_capture\
    \ == nullptr && _position > buffer_size - 64) flush();\n        char captured[64];\n\
    \        char* const begin = _capture != nullptr ? captured : _buffer + _position;\n\
    \        char* destination = begin;\n        const unsigned leading = unsigned(magnitude);\n\
    \        const char* first = digit_quads.data() + 4 * leading;\n        int skip\
    \ = leading < 10 ? 3 : leading < 100 ? 2 : leading < 1000 ? 1 : 0;\n        for\
    \ (; skip < 4; skip++) *destination++ = first[skip];\n        while (count--)\
    \ {\n            const char* digits = digit_quads.data() + 4 * chunks[count];\n\
    \            std::memcpy(destination, digits, 4);\n            destination +=\
    \ 4;\n        }\n        if (_capture != nullptr) {\n            _capture->append(begin,\
    \ destination - begin);\n        } else {\n            _position += int(destination\
    \ - begin);\n        }\n    }\n\n    template <class T>\n    std::enable_if_t<\n\
    \        internal::has_val_method_v<T>\n            && !internal::is_integral_v<T>\n\
    \            && !internal::is_range_v<T>\n    >\n    write(const T& value) {\n\
    \        write(value.val());\n    }\n\n    template <class First, class Second>\n\
    \    void write(const std::pair<First, Second>& value) {\n        write(value.first);\n\
    \        write_char(' ');\n        write(value.second);\n    }\n\n    template\
    \ <class Range>\n    std::enable_if_t<\n        internal::is_range_v<Range>\n\
    \            && !internal::is_string_like_v<Range>\n    >\n    write(const Range&\
    \ range) {\n        using StoredValue = internal::range_stored_value_t<const Range>;\n\
    \        constexpr bool nested = internal::is_range_v<StoredValue>\n         \
    \                       && !internal::is_string_like_v<StoredValue>;\n\n     \
    \   bool first = true;\n        for (const auto& value : range) {\n          \
    \  if (!first) write_char(nested ? '\\n' : _range_separator);\n            first\
    \ = false;\n            if constexpr (std::is_same_v<StoredValue, bool> && !nested)\
    \ {\n                write(static_cast<bool>(value));\n            } else {\n\
    \                write(value);\n            }\n        }\n    }\n\n    template\
    \ <class First, class... Rest>\n    void print(const First& first, const Rest&...\
    \ rest) {\n        write(first);\n        ((write_char(' '), write(rest)), ...);\n\
    \    }\n\n    void println() {\n        write_char('\\n');\n    }\n\n    void\
    \ set_precision(int precision) {\n        _precision = precision;\n    }\n\n \
    \   void set_fixed(int precision = 6) {\n        _float_format = std::chars_format::fixed;\n\
    \        _precision = precision;\n    }\n\n    void set_general(int precision\
    \ = 6) {\n        _float_format = std::chars_format::general;\n        _precision\
    \ = precision;\n    }\n\n    void set_range_separator(char separator) {\n    \
    \    _range_separator = separator;\n    }\n\n    template <class Matrix>\n   \
    \ void write_aligned(const Matrix& matrix) {\n        using Row = internal::range_stored_value_t<const\
    \ Matrix>;\n        using Cell = internal::range_stored_value_t<const Row>;\n\
    \        static_assert(internal::is_range_v<Row> && !internal::is_string_like_v<Row>,\n\
    \                      \"write_aligned requires a two-dimensional range\");\n\
    \        static_assert(!internal::is_range_v<Cell> || internal::is_string_like_v<Cell>,\n\
    \                      \"write_aligned requires scalar cells\");\n        write_aligned_matrix(matrix);\n\
    \    }\n\n    template <class Matrix>\n    void println_aligned(const Matrix&\
    \ matrix) {\n        write_aligned(matrix);\n        write_char('\\n');\n    }\n\
    \n    template <class... Args>\n    void println(const Args&... args) {\n    \
    \    print(args...);\n        write_char('\\n');\n    }\n\n    template <class\
    \ T>\n    FastOutput& operator<<(const T& value) {\n        write(value);\n  \
    \      return *this;\n    }\n};\n\n}  // namespace utilities\n}  // namespace\
    \ m1une\n\n\n#line 5 \"verify/ds/dynamic_connectivity/offline_dynamic_bipartiteness.test.cpp\"\
    \n\n#line 7 \"verify/ds/dynamic_connectivity/offline_dynamic_bipartiteness.test.cpp\"\
    \n#include <random>\n#line 10 \"verify/ds/dynamic_connectivity/offline_dynamic_bipartiteness.test.cpp\"\
    \n\nusing Graph = m1une::ds::OfflineDynamicBipartiteness;\n\nbool naive(const\
    \ std::vector<std::vector<int>>& edges) {\n    int n = int(edges.size());\n  \
    \  std::vector<int> color(n, -1);\n    for (int s = 0; s < n; ++s) {\n       \
    \ if (color[s] >= 0) continue;\n        color[s] = 0;\n        std::vector<int>\
    \ queue = {s};\n        for (int i = 0; i < int(queue.size()); ++i) {\n      \
    \      int u = queue[i];\n            for (int v = 0; v < n; ++v) {\n        \
    \        if (!edges[u][v]) continue;\n                if (color[v] == color[u])\
    \ return false;\n                if (color[v] == -1) {\n                    color[v]\
    \ = color[u] ^ 1;\n                    queue.push_back(v);\n                }\n\
    \            }\n        }\n    }\n    return true;\n}\n\nvoid check() {\n    Graph\
    \ empty;\n    assert(empty.solve().empty());\n    empty.add_query();\n    assert(empty.solve()[0]);\n\
    \    std::mt19937 rng(42);\n    for (int n = 1; n <= 16; ++n) {\n        Graph\
    \ g(n);\n        std::vector<std::vector<int>> edges(n, std::vector<int>(n));\n\
    \        std::vector<std::pair<int, int>> endpoints;\n        std::vector<int>\
    \ active;\n        std::vector<bool> expected;\n        for (int step = 0; step\
    \ < 400; ++step) {\n            if (active.empty() || rng() % 2) {\n         \
    \       int u = rng() % n, v = rng() % n;\n                int id = g.add_edge(u,\
    \ v);\n                assert(id == int(endpoints.size()));\n                endpoints.emplace_back(u,\
    \ v);\n                active.push_back(id);\n                ++edges[u][v];\n\
    \                ++edges[v][u];\n            } else {\n                std::swap(active.back(),\
    \ active[rng() % active.size()]);\n                int id = active.back();\n \
    \               active.pop_back();\n                auto [u, v] = endpoints[id];\n\
    \                --edges[u][v];\n                --edges[v][u];\n            \
    \    bool erased = g.erase_edge(id);\n                assert(erased && !g.edge_alive(id));\n\
    \                int t = g.operation_count();\n                assert(!g.erase_edge(id)\
    \ && g.operation_count() == t);\n            }\n            int q = g.add_query();\n\
    \            assert(q == int(expected.size()));\n            expected.push_back(naive(edges));\n\
    \            if (step % 59 == 0) assert(g.solve() == expected);\n        }\n \
    \       assert(g.solve() == expected);\n        assert(g.solve() == expected);\n\
    \    }\n}\n\nint main() {\n    check();\n    m1une::utilities::FastInput input;\n\
    \    m1une::utilities::FastOutput output;\n    int n, q;\n    if (!input.read(n,\
    \ q)) return 0;\n    // A union adds an even path, forcing the endpoints to have\
    \ equal colors.\n    // A temporary edge creates an odd cycle iff they are already\
    \ connected.\n    Graph graph(n + q);\n    for (int i = 0; i < q; ++i) {\n   \
    \     int type, u, v;\n        input.read(type, u, v);\n        if (type == 0)\
    \ {\n            graph.add_edge(u, n + i);\n            graph.add_edge(n + i,\
    \ v);\n        } else {\n            int id = graph.add_edge(u, v);\n        \
    \    graph.add_query();\n            graph.erase_edge(id);\n        }\n    }\n\
    \    for (bool valid : graph.solve()) output.println(int(!valid));\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/unionfind\"\n\n#include\
    \ \"../../../ds/dynamic_connectivity/offline_dynamic_bipartiteness.hpp\"\n#include\
    \ \"../../../utilities/fast_io.hpp\"\n\n#include <cassert>\n#include <random>\n\
    #include <utility>\n#include <vector>\n\nusing Graph = m1une::ds::OfflineDynamicBipartiteness;\n\
    \nbool naive(const std::vector<std::vector<int>>& edges) {\n    int n = int(edges.size());\n\
    \    std::vector<int> color(n, -1);\n    for (int s = 0; s < n; ++s) {\n     \
    \   if (color[s] >= 0) continue;\n        color[s] = 0;\n        std::vector<int>\
    \ queue = {s};\n        for (int i = 0; i < int(queue.size()); ++i) {\n      \
    \      int u = queue[i];\n            for (int v = 0; v < n; ++v) {\n        \
    \        if (!edges[u][v]) continue;\n                if (color[v] == color[u])\
    \ return false;\n                if (color[v] == -1) {\n                    color[v]\
    \ = color[u] ^ 1;\n                    queue.push_back(v);\n                }\n\
    \            }\n        }\n    }\n    return true;\n}\n\nvoid check() {\n    Graph\
    \ empty;\n    assert(empty.solve().empty());\n    empty.add_query();\n    assert(empty.solve()[0]);\n\
    \    std::mt19937 rng(42);\n    for (int n = 1; n <= 16; ++n) {\n        Graph\
    \ g(n);\n        std::vector<std::vector<int>> edges(n, std::vector<int>(n));\n\
    \        std::vector<std::pair<int, int>> endpoints;\n        std::vector<int>\
    \ active;\n        std::vector<bool> expected;\n        for (int step = 0; step\
    \ < 400; ++step) {\n            if (active.empty() || rng() % 2) {\n         \
    \       int u = rng() % n, v = rng() % n;\n                int id = g.add_edge(u,\
    \ v);\n                assert(id == int(endpoints.size()));\n                endpoints.emplace_back(u,\
    \ v);\n                active.push_back(id);\n                ++edges[u][v];\n\
    \                ++edges[v][u];\n            } else {\n                std::swap(active.back(),\
    \ active[rng() % active.size()]);\n                int id = active.back();\n \
    \               active.pop_back();\n                auto [u, v] = endpoints[id];\n\
    \                --edges[u][v];\n                --edges[v][u];\n            \
    \    bool erased = g.erase_edge(id);\n                assert(erased && !g.edge_alive(id));\n\
    \                int t = g.operation_count();\n                assert(!g.erase_edge(id)\
    \ && g.operation_count() == t);\n            }\n            int q = g.add_query();\n\
    \            assert(q == int(expected.size()));\n            expected.push_back(naive(edges));\n\
    \            if (step % 59 == 0) assert(g.solve() == expected);\n        }\n \
    \       assert(g.solve() == expected);\n        assert(g.solve() == expected);\n\
    \    }\n}\n\nint main() {\n    check();\n    m1une::utilities::FastInput input;\n\
    \    m1une::utilities::FastOutput output;\n    int n, q;\n    if (!input.read(n,\
    \ q)) return 0;\n    // A union adds an even path, forcing the endpoints to have\
    \ equal colors.\n    // A temporary edge creates an odd cycle iff they are already\
    \ connected.\n    Graph graph(n + q);\n    for (int i = 0; i < q; ++i) {\n   \
    \     int type, u, v;\n        input.read(type, u, v);\n        if (type == 0)\
    \ {\n            graph.add_edge(u, n + i);\n            graph.add_edge(n + i,\
    \ v);\n        } else {\n            int id = graph.add_edge(u, v);\n        \
    \    graph.add_query();\n            graph.erase_edge(id);\n        }\n    }\n\
    \    for (bool valid : graph.solve()) output.println(int(!valid));\n}\n"
  dependsOn:
  - ds/dynamic_connectivity/offline_dynamic_bipartiteness.hpp
  - monoid/xor.hpp
  - ds/dsu/rollback_potentialized_dsu.hpp
  - monoid/concept.hpp
  - ds/dynamic_connectivity/offline_dynamic_connectivity.hpp
  - ds/dsu/rollback_dsu.hpp
  - ds/segtree/segment_tree_over_time.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/ds/dynamic_connectivity/offline_dynamic_bipartiteness.test.cpp
  requiredBy: []
  timestamp: '2026-12-22 21:01:00+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/ds/dynamic_connectivity/offline_dynamic_bipartiteness.test.cpp
layout: document
redirect_from:
- /verify/verify/ds/dynamic_connectivity/offline_dynamic_bipartiteness.test.cpp
- /verify/verify/ds/dynamic_connectivity/offline_dynamic_bipartiteness.test.cpp.html
title: verify/ds/dynamic_connectivity/offline_dynamic_bipartiteness.test.cpp
---
