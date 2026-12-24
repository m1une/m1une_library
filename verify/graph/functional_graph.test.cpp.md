---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: graph/functional_graph.hpp
    title: Functional Graph
  - icon: ':heavy_check_mark:'
    path: graph/graph.hpp
    title: Graph
  - icon: ':heavy_check_mark:'
    path: graph/graph.hpp
    title: Graph
  - icon: ':heavy_check_mark:'
    path: graph/scc.hpp
    title: Strongly Connected Components
  - icon: ':heavy_check_mark:'
    path: graph/tree/detail/level_ancestor.hpp
    title: graph/tree/detail/level_ancestor.hpp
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
    PROBLEM: https://judge.yosupo.jp/problem/cycle_detection
    links:
    - https://judge.yosupo.jp/problem/cycle_detection
  bundledCode: "#line 1 \"verify/graph/functional_graph.test.cpp\"\n#define PROBLEM\
    \ \"https://judge.yosupo.jp/problem/cycle_detection\"\n\n#line 1 \"graph/functional_graph.hpp\"\
    \n\n\n\n#include <algorithm>\n#include <cassert>\n#include <cstdint>\n#include\
    \ <queue>\n#include <utility>\n#include <vector>\n\n#line 1 \"graph/tree/detail/level_ancestor.hpp\"\
    \n\n\n\n#include <bit>\n#line 6 \"graph/tree/detail/level_ancestor.hpp\"\n\nnamespace\
    \ m1une::tree::internal {\n\n// A longest-child decomposition with each chain\
    \ extended upward by its\n// own length. Roots have depth zero, even when their\
    \ parent is on a cycle.\nclass AncestorLadders {\n    std::vector<int> position,\
    \ ladder;\n\n   public:\n    // Parents precede their children in order.\n   \
    \ void build(const std::vector<int>& order, const std::vector<int>& parent,\n\
    \               const std::vector<int>& depth) {\n        position.assign(parent.size(),\
    \ 0);\n        ladder.clear();\n        ladder.reserve(2 * order.size());\n  \
    \      std::vector<int> child(parent.size(), -1);\n        // Reuse position for\
    \ the height until all longest children are known.\n        for (auto it = order.rbegin();\
    \ it != order.rend(); ++it) {\n            int v = *it;\n            if (depth[v]\
    \ == 0) continue;\n            int p = parent[v];\n            if (position[p]\
    \ <= position[v]) {\n                position[p] = position[v] + 1;\n        \
    \        child[p] = v;\n            }\n        }\n        for (int leaf : order)\
    \ {\n            if (child[leaf] != -1) continue;\n            int v = leaf;\n\
    \            while (true) {\n                position[v] = int(ladder.size());\n\
    \                ladder.push_back(v);\n                if (!depth[v] || child[parent[v]]\
    \ != v) break;\n                v = parent[v];\n            }\n            int\
    \ length = depth[leaf] - depth[v] + 1;\n            while (length-- && depth[v])\
    \ {\n                v = parent[v];\n                ladder.push_back(v);\n  \
    \          }\n        }\n    }\n\n    // Requires 0 <= k <= depth[v]. The first\
    \ jump lands at a vertex\n    // of height >= 2^bit, so its ladder covers the\
    \ whole remainder.\n    int ancestor(const std::vector<std::vector<int>>& up,\
    \ int v, int k) const {\n        if (!k) return v;\n        int bit = std::bit_width(unsigned(k))\
    \ - 1;\n        int u = up[bit][v];\n        return ladder[position[u] + (k -\
    \ (1 << bit))];\n    }\n};\n\n}  // namespace m1une::tree::internal\n\n\n#line\
    \ 12 \"graph/functional_graph.hpp\"\n\nnamespace m1une {\nnamespace graph {\n\n\
    struct FunctionalGraphDecomposition {\n    int component_count = 0;\n    std::vector<int>\
    \ successor;\n    std::vector<std::vector<int>> predecessors;\n    std::vector<std::vector<int>>\
    \ cycles;\n    std::vector<int> component;\n    std::vector<int> component_size;\n\
    \    std::vector<int> cycle_entry;\n    std::vector<int> cycle_position;\n   \
    \ std::vector<int> distance_to_cycle;\n\n   protected:\n    void check_vertex(int\
    \ vertex) const {\n        assert(0 <= vertex && vertex < size());\n    }\n\n\
    \    void decompose(const std::vector<int>& successor_) {\n        successor =\
    \ successor_;\n        const int n = size();\n        for (int to : successor)\
    \ assert(0 <= to && to < n);\n\n        component_count = 0;\n        predecessors.assign(n,\
    \ {});\n        cycles.clear();\n        component.assign(n, -1);\n        cycle_entry.assign(n,\
    \ -1);\n        cycle_position.assign(n, -1);\n        distance_to_cycle.assign(n,\
    \ -1);\n\n        std::vector<int> indegree(n, 0);\n        for (int vertex =\
    \ 0; vertex < n; vertex++) {\n            predecessors[successor[vertex]].push_back(vertex);\n\
    \            indegree[successor[vertex]]++;\n        }\n\n        std::queue<int>\
    \ queue;\n        std::vector<char> removed(n, false);\n        for (int vertex\
    \ = 0; vertex < n; vertex++) {\n            if (indegree[vertex] == 0) queue.push(vertex);\n\
    \        }\n        while (!queue.empty()) {\n            const int vertex = queue.front();\n\
    \            queue.pop();\n            removed[vertex] = true;\n            const\
    \ int to = successor[vertex];\n            indegree[to]--;\n            if (indegree[to]\
    \ == 0) queue.push(to);\n        }\n\n        for (int start = 0; start < n; start++)\
    \ {\n            if (removed[start] || component[start] != -1) continue;\n   \
    \         const int component_id = int(cycles.size());\n            std::vector<int>\
    \ cycle;\n            int vertex = start;\n            do {\n                const\
    \ int position = int(cycle.size());\n                cycle.push_back(vertex);\n\
    \                component[vertex] = component_id;\n                cycle_entry[vertex]\
    \ = vertex;\n                cycle_position[vertex] = position;\n            \
    \    distance_to_cycle[vertex] = 0;\n                vertex = successor[vertex];\n\
    \            } while (vertex != start);\n            cycles.push_back(std::move(cycle));\n\
    \        }\n        component_count = int(cycles.size());\n\n        for (const\
    \ std::vector<int>& cycle : cycles) {\n            for (int vertex : cycle) queue.push(vertex);\n\
    \        }\n        while (!queue.empty()) {\n            const int vertex = queue.front();\n\
    \            queue.pop();\n            for (int from : predecessors[vertex]) {\n\
    \                if (component[from] != -1) continue;\n                component[from]\
    \ = component[vertex];\n                cycle_entry[from] = cycle_entry[vertex];\n\
    \                cycle_position[from] = cycle_position[vertex];\n            \
    \    distance_to_cycle[from] = distance_to_cycle[vertex] + 1;\n              \
    \  queue.push(from);\n            }\n        }\n\n        component_size.assign(component_count,\
    \ 0);\n        for (int component_id : component) component_size[component_id]++;\n\
    \    }\n\n   public:\n    FunctionalGraphDecomposition() = default;\n\n    explicit\
    \ FunctionalGraphDecomposition(const std::vector<int>& successor_) {\n       \
    \ decompose(successor_);\n    }\n\n    int size() const {\n        return int(successor.size());\n\
    \    }\n\n    bool empty() const {\n        return successor.empty();\n    }\n\
    \n    bool same_component(int first, int second) const {\n        check_vertex(first);\n\
    \        check_vertex(second);\n        return component[first] == component[second];\n\
    \    }\n\n    bool on_cycle(int vertex) const {\n        check_vertex(vertex);\n\
    \        return distance_to_cycle[vertex] == 0;\n    }\n\n    int cycle_size(int\
    \ vertex) const {\n        check_vertex(vertex);\n        return cycle_size_by_component(component[vertex]);\n\
    \    }\n\n    int cycle_size_by_component(int component_id) const {\n        return\
    \ int(cycle_by_component(component_id).size());\n    }\n\n    const std::vector<int>&\
    \ cycle_by_component(int component_id) const {\n        assert(0 <= component_id\
    \ && component_id < component_count);\n        return cycles[component_id];\n\
    \    }\n\n    int orbit_size(int vertex) const {\n        check_vertex(vertex);\n\
    \        return distance_to_cycle[vertex] + cycle_size(vertex);\n    }\n\n   \
    \ // Rewind the cycle entry to time zero. Its vertex id identifies\n    // the\
    \ entire class, including the component.\n    int meeting_class(int vertex) const\
    \ {\n        check_vertex(vertex);\n        const auto& cycle = cycles[component[vertex]];\n\
    \        int phase = cycle_position[vertex] - distance_to_cycle[vertex] % int(cycle.size());\n\
    \        if (phase < 0) phase += int(cycle.size());\n        return cycle[phase];\n\
    \    }\n};\n\nstruct FunctionalGraph : FunctionalGraphDecomposition {\n   private:\n\
    \    std::vector<std::vector<int>> _up;\n    tree::internal::AncestorLadders _ladders;\n\
    \n    int advance_before_cycle(int vertex, int steps) const {\n        assert(0\
    \ <= steps && steps <= distance_to_cycle[vertex]);\n        return _ladders.ancestor(_up,\
    \ vertex, steps);\n    }\n\n   public:\n    FunctionalGraph() = default;\n\n \
    \   explicit FunctionalGraph(const std::vector<int>& successor_) {\n        build(successor_);\n\
    \    }\n\n    void build(const std::vector<int>& successor_) {\n        decompose(successor_);\n\
    \        const int n = size();\n        int log = 1;\n        while ((std::uint64_t(1)\
    \ << log) <= std::uint64_t(n)) log++;\n        _up.assign(log, successor);\n \
    \       for (int bit = 1; bit < log; bit++) {\n            for (int vertex = 0;\
    \ vertex < n; vertex++) {\n                _up[bit][vertex] = _up[bit - 1][_up[bit\
    \ - 1][vertex]];\n            }\n        }\n        // Ignore cycle edges when\
    \ ordering the reverse forest.\n        std::vector<int> order;\n        order.reserve(n);\n\
    \        for (const auto& cycle : cycles) {\n            order.insert(order.end(),\
    \ cycle.begin(), cycle.end());\n        }\n        if (int(order.size()) == n)\
    \ {\n            _ladders = {};\n            return;\n        }\n        for (int\
    \ i = 0; i < n; ++i) {\n            for (int v : predecessors[order[i]]) {\n \
    \               if (distance_to_cycle[v]) order.push_back(v);\n            }\n\
    \        }\n        _ladders.build(order, successor, distance_to_cycle);\n   \
    \ }\n\n    // Row k contains the successor after 2^k steps.\n    const std::vector<std::vector<int>>&\
    \ jump_table() const {\n        return _up;\n    }\n\n    int jump(int vertex,\
    \ std::uint64_t steps) const {\n        check_vertex(vertex);\n        const int\
    \ tail_length = distance_to_cycle[vertex];\n        if (steps < std::uint64_t(tail_length))\
    \ {\n            return advance_before_cycle(vertex, int(steps));\n        }\n\
    \n        steps -= std::uint64_t(tail_length);\n        const int entry = cycle_entry[vertex];\n\
    \        const int length = cycle_size(entry);\n        const int offset = int(steps\
    \ % std::uint64_t(length));\n        const int position = (cycle_position[entry]\
    \ + offset) % length;\n        return cycles[component[vertex]][position];\n \
    \   }\n\n    long long distance(int from, int to) const {\n        check_vertex(from);\n\
    \        check_vertex(to);\n        if (!same_component(from, to)) return -1;\n\
    \n        if (!on_cycle(to)) {\n            if (distance_to_cycle[from] < distance_to_cycle[to])\
    \ return -1;\n            const int difference = distance_to_cycle[from] - distance_to_cycle[to];\n\
    \            return advance_before_cycle(from, difference) == to ? difference\
    \ : -1;\n        }\n\n        const int entry = cycle_entry[from];\n        const\
    \ int length = cycle_size(from);\n        int cycle_distance = cycle_position[to]\
    \ - cycle_position[entry];\n        if (cycle_distance < 0) cycle_distance +=\
    \ length;\n        return static_cast<long long>(distance_to_cycle[from]) + cycle_distance;\n\
    \    }\n\n    bool reachable(int from, int to) const {\n        return distance(from,\
    \ to) != -1;\n    }\n\n    std::vector<int> path(int from, int to) const {\n \
    \       const long long path_length = distance(from, to);\n        if (path_length\
    \ == -1) return {};\n\n        std::vector<int> result;\n        result.reserve(path_length\
    \ + 1);\n        for (long long step = 0; step <= path_length; step++) {\n   \
    \         result.push_back(from);\n            from = successor[from];\n     \
    \   }\n        return result;\n    }\n\n    std::vector<int> orbit(int vertex)\
    \ const {\n        check_vertex(vertex);\n        const int length = orbit_size(vertex);\n\
    \        std::vector<int> result;\n        result.reserve(length);\n        for\
    \ (int step = 0; step < length; step++) {\n            result.push_back(vertex);\n\
    \            vertex = successor[vertex];\n        }\n        return result;\n\
    \    }\n\n    std::uint64_t visit_count(\n        int from,\n        int to,\n\
    \        std::uint64_t step_count\n    ) const {\n        const long long first_visit\
    \ = distance(from, to);\n        if (first_visit == -1 ||\n            std::uint64_t(first_visit)\
    \ >= step_count) {\n            return 0;\n        }\n        if (!on_cycle(to))\
    \ return 1;\n\n        const std::uint64_t remaining =\n            step_count\
    \ - 1 - std::uint64_t(first_visit);\n        return 1 + remaining / std::uint64_t(cycle_size(to));\n\
    \    }\n\n    long long first_meeting_time(int first, int second) const {\n  \
    \      check_vertex(first);\n        check_vertex(second);\n        if (!same_component(first,\
    \ second)) return -1;\n        if (first == second) return 0;\n\n        const\
    \ int first_depth = distance_to_cycle[first];\n        const int second_depth\
    \ = distance_to_cycle[second];\n        if (first_depth == second_depth &&\n \
    \           cycle_entry[first] == cycle_entry[second]) {\n            int elapsed\
    \ = 0;\n            for (int bit = int(_up.size()) - 1; bit >= 0; bit--) {\n \
    \               const int steps = 1 << bit;\n                if (first_depth -\
    \ elapsed < steps) continue;\n                const int next_first = _up[bit][first];\n\
    \                const int next_second = _up[bit][second];\n                if\
    \ (next_first == next_second) continue;\n                first = next_first;\n\
    \                second = next_second;\n                elapsed += steps;\n  \
    \          }\n            return elapsed + 1;\n        }\n\n        if (meeting_class(first)\
    \ != meeting_class(second)) return -1;\n        return std::max(first_depth, second_depth);\n\
    \    }\n\n    int first_meeting_vertex(int first, int second) const {\n      \
    \  const long long time = first_meeting_time(first, second);\n        if (time\
    \ == -1) return -1;\n        return jump(first, std::uint64_t(time));\n    }\n\
    };\n\n}  // namespace graph\n}  // namespace m1une\n\n\n#line 1 \"graph/graph.hpp\"\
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
    \ namespace graph\n}  // namespace m1une\n\n\n#line 1 \"graph/scc.hpp\"\n\n\n\n\
    #line 6 \"graph/scc.hpp\"\n#include <cstddef>\n#line 9 \"graph/scc.hpp\"\n\n#line\
    \ 11 \"graph/scc.hpp\"\n\nnamespace m1une {\nnamespace graph {\n\nstruct SccResult\
    \ {\n    int count;\n    std::vector<int> comp;\n    std::vector<std::vector<int>>\
    \ groups;\n\n    bool same(int u, int v) const {\n        assert(0 <= u && u <\
    \ int(comp.size()));\n        assert(0 <= v && v < int(comp.size()));\n      \
    \  return comp[u] == comp[v];\n    }\n\n    template <class T>\n    Graph<int>\
    \ dag(const Graph<T>& g) const {\n        assert(int(comp.size()) == g.size());\n\
    \        // Deduplicate while scanning each component. Store only distinct edges.\n\
    \        std::vector<int> last(count, -1), offset(count + 1), to;\n        bool\
    \ sorted = true;\n        for (int a = 0; a < count; ++a) {\n            int previous\
    \ = -1;\n            for (int v : groups[a]) {\n                for (const auto&\
    \ e : g[v]) {\n                    if (!e.alive) continue;\n                 \
    \   int b = comp[e.to];\n                    if (a == b || last[b] == a) continue;\n\
    \                    last[b] = a;\n                    if (previous > b) sorted\
    \ = false;\n                    previous = b;\n                    to.push_back(b);\n\
    \                }\n            }\n            offset[a + 1] = int(to.size());\n\
    \        }\n\n        if (!sorted) {\n            // Group sources by destination,\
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
    #line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line 6 \"utilities/fast_io.hpp\"\n#include\
    \ <cerrno>\n#include <charconv>\n#line 9 \"utilities/fast_io.hpp\"\n#include <cstdio>\n\
    #include <cstdlib>\n#line 12 \"utilities/fast_io.hpp\"\n#include <cstring>\n#include\
    \ <iterator>\n#include <string>\n#include <sys/stat.h>\n#include <type_traits>\n\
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
    \        }\n        return _length != 0;\n    }\n\n   public:\n    explicit FastInput(std::FILE*\
    \ stream = stdin)\n        : _stream(stream),\n          _position(0),\n     \
    \     _length(0),\n          _file_descriptor(::fileno(stream)),\n          _streaming([&]\
    \ {\n              struct stat status;\n              return _file_descriptor\
    \ >= 0\n                     && ::fstat(_file_descriptor, &status) == 0\n    \
    \                 && !S_ISREG(status.st_mode);\n          }()) {}\n\n    FastInput(const\
    \ FastInput&) = delete;\n    FastInput& operator=(const FastInput&) = delete;\n\
    \n    int read_char_raw() {\n        if (_position == _length && !refill()) return\
    \ EOF;\n        return static_cast<unsigned char>(_buffer[_position++]);\n   \
    \ }\n\n    bool skip_spaces() {\n        int c = read_char_raw();\n        while\
    \ (c != EOF && c <= ' ') c = read_char_raw();\n        if (c == EOF) return false;\n\
    \        --_position;\n        return true;\n    }\n\n    bool read(char& value)\
    \ {\n        if (!skip_spaces()) return false;\n        value = char(read_char_raw());\n\
    \        return true;\n    }\n\n    bool read(std::string& value) {\n        if\
    \ (!skip_spaces()) return false;\n        value.clear();\n        while (true)\
    \ {\n            const int begin = _position;\n            while (_position <\
    \ _length &&\n                   static_cast<unsigned char>(_buffer[_position])\
    \ > ' ') {\n                ++_position;\n            }\n            value.append(_buffer\
    \ + begin, _position - begin);\n            if (_position < _length) {\n     \
    \           ++_position;\n                return true;\n            }\n      \
    \      if (!refill()) return true;\n        }\n    }\n\n    bool read(bool& value)\
    \ {\n        int x;\n        if (!read(x)) return false;\n        value = x !=\
    \ 0;\n        return true;\n    }\n\n    template <class T>\n    std::enable_if_t<\n\
    \        internal::is_integral_v<T>\n            && !std::is_same_v<std::remove_cv_t<T>,\
    \ bool>\n            && !std::is_same_v<std::remove_cv_t<T>, char>,\n        bool\n\
    \    >\n    read(T& value) {\n        if (!skip_spaces()) return false;\n    \
    \    int c = read_char_raw();\n        const bool negative = c == '-';\n     \
    \   if (negative || c == '+') c = read_char_raw();\n\n        // Accumulate the\
    \ magnitude unsigned so the signed minimum fits too.\n        using U = internal::make_unsigned_t<T>;\n\
    \        U result = 0;\n        const bool has_digits = '0' <= c && c <= '9';\n\
    \        while ('0' <= c && c <= '9') {\n            const int first = c - '0';\n\
    \            if (_position < _length && '0' <= _buffer[_position] && _buffer[_position]\
    \ <= '9') {\n                const int second = _buffer[_position++] - '0';\n\
    \                result = result * 100 + (first * 10 + second);\n            }\
    \ else {\n                result = result * 10 + first;\n            }\n     \
    \       c = read_char_raw();\n        }\n        if (!has_digits || c > ' ') {\n\
    \            while (c > ' ') c = read_char_raw();\n            return false;\n\
    \        }\n        value = static_cast<T>(negative ? U(0) - result : result);\n\
    \        return true;\n    }\n\n    template <class T>\n    std::enable_if_t<std::is_floating_point_v<T>,\
    \ bool>\n    read(T& value) {\n        if (!skip_spaces()) return false;\n   \
    \     // Parse in place for ordinary tokens. Only a split token needs copying.\n\
    \        const int begin = _position;\n        while (_position < _length && static_cast<unsigned\
    \ char>(_buffer[_position]) > ' ') {\n            ++_position;\n        }\n  \
    \      std::string token;\n        const char* first = _buffer + begin;\n    \
    \    const char* last = _buffer + _position;\n        if (_position == _length)\
    \ {\n            _position = begin;\n            if (!read(token)) return false;\n\
    \            first = token.data();\n            last = first + token.size();\n\
    \        } else {\n            ++_position;\n        }\n        if (*first ==\
    \ '+') {\n            if (++first == last || *first == '-' || *first == '+') return\
    \ false;\n        }\n\n        T parsed;\n        if constexpr (requires { std::from_chars(first,\
    \ last, parsed, std::chars_format::general); }) {\n            const auto [end,\
    \ ec] = std::from_chars(first, last, parsed, std::chars_format::general);\n  \
    \          if (end != last || ec == std::errc::invalid_argument) return false;\n\
    \            if (ec == std::errc()) {\n                value = parsed;\n     \
    \           return true;\n            }\n        }\n        // Preserve signed\
    \ underflow and overflow on range errors. Some\n        // standard libraries\
    \ also lack floating-point from_chars overloads.\n        const std::string terminated(first,\
    \ last);\n        char* end;\n        if constexpr (std::is_same_v<T, float>)\
    \ parsed = std::strtof(terminated.c_str(), &end);\n        else if constexpr (std::is_same_v<T,\
    \ double>) parsed = std::strtod(terminated.c_str(), &end);\n        else parsed\
    \ = std::strtold(terminated.c_str(), &end);\n        if (end != terminated.data()\
    \ + terminated.size()) return false;\n        value = parsed;\n        return\
    \ true;\n    }\n\n    template <class T>\n    std::enable_if_t<\n        internal::has_val_method_v<T>\n\
    \            && !internal::is_integral_v<T>\n            && !internal::is_range_v<T>,\n\
    \        bool\n    >\n    read(T& value) {\n        long long x;\n        if (!read(x))\
    \ return false;\n        if constexpr (internal::has_static_mod_raw_v<T>) {\n\
    \            if (x >= 0 && uint64_t(x) < uint64_t(T::mod())) {\n             \
    \   value = T::raw(uint32_t(x));\n            } else {\n                value\
    \ = T(x);\n            }\n        } else {\n            value = T(x);\n      \
    \  }\n        return true;\n    }\n\n    template <class First, class Second>\n\
    \    bool read(std::pair<First, Second>& value) {\n        if (!read(value.first))\
    \ return false;\n        return read(value.second);\n    }\n\n    template <class\
    \ Range>\n    std::enable_if_t<\n        internal::is_range_v<Range>\n       \
    \     && !internal::is_string_like_v<Range>,\n        bool\n    >\n    read(Range&\
    \ range) {\n        using StoredValue = internal::range_stored_value_t<Range>;\n\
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
    \    );\n        if (error == std::errc::value_too_large) {\n            std::string\
    \ large(2 * sizeof(digits), '\\0');\n            for (;;) {\n                auto\
    \ [ptr, ec] = std::to_chars(large.data(), large.data() + large.size(),\n     \
    \                                          value, _float_format, _precision);\n\
    \                if (ec == std::errc()) {\n                    large.resize(ptr\
    \ - large.data());\n                    write(large);\n                    return;\n\
    \                }\n                if (ec != std::errc::value_too_large) std::abort();\n\
    \                large.resize(large.size() * 2);\n            }\n        }\n \
    \       if (error != std::errc()) std::abort();\n        for (const char* pointer\
    \ = digits; pointer != end; pointer++) {\n            write_char(*pointer);\n\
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
    \ m1une\n\n\n#line 7 \"verify/graph/functional_graph.test.cpp\"\n\n#line 11 \"\
    verify/graph/functional_graph.test.cpp\"\n\nnamespace {\n\nint naive_jump(\n \
    \   const std::vector<int>& successor,\n    int vertex,\n    std::uint64_t steps\n\
    ) {\n    const int n = int(successor.size());\n    std::vector<long long> first_visit(n,\
    \ -1);\n    std::vector<int> path;\n    while (first_visit[vertex] == -1) {\n\
    \        first_visit[vertex] = int(path.size());\n        path.push_back(vertex);\n\
    \        vertex = successor[vertex];\n    }\n\n    if (steps < path.size()) return\
    \ path[steps];\n    const std::uint64_t cycle_start = std::uint64_t(first_visit[vertex]);\n\
    \    const std::uint64_t cycle_length = path.size() - cycle_start;\n    const\
    \ std::uint64_t position =\n        cycle_start + (steps - cycle_start) % cycle_length;\n\
    \    return path[position];\n}\n\nlong long naive_distance(\n    const std::vector<int>&\
    \ successor,\n    int from,\n    int to\n) {\n    const int n = int(successor.size());\n\
    \    std::vector<char> visited(n, false);\n    for (int distance = 0; !visited[from];\
    \ distance++) {\n        if (from == to) return distance;\n        visited[from]\
    \ = true;\n        from = successor[from];\n    }\n    return -1;\n}\n\nstd::vector<int>\
    \ naive_orbit(\n    const std::vector<int>& successor,\n    int vertex\n) {\n\
    \    std::vector<char> visited(successor.size(), false);\n    std::vector<int>\
    \ result;\n    while (!visited[vertex]) {\n        visited[vertex] = true;\n \
    \       result.push_back(vertex);\n        vertex = successor[vertex];\n    }\n\
    \    return result;\n}\n\nstd::uint64_t naive_visit_count(\n    const std::vector<int>&\
    \ successor,\n    int from,\n    int to,\n    std::uint64_t step_count\n) {\n\
    \    std::uint64_t result = 0;\n    for (std::uint64_t step = 0; step < step_count;\
    \ step++) {\n        if (from == to) result++;\n        from = successor[from];\n\
    \    }\n    return result;\n}\n\nlong long naive_first_meeting_time(\n    const\
    \ std::vector<int>& successor,\n    int first,\n    int second\n) {\n    const\
    \ int n = int(successor.size());\n    std::vector<char> visited(n * n, false);\n\
    \    for (int time = 0; !visited[first * n + second]; time++) {\n        if (first\
    \ == second) return time;\n        visited[first * n + second] = true;\n     \
    \   first = successor[first];\n        second = successor[second];\n    }\n  \
    \  return -1;\n}\n\nvoid test_focused_cases() {\n    std::vector<int> chain(1031);\n\
    \    for (int i = 1; i < int(chain.size()); ++i) chain[i] = i - 1;\n    m1une::graph::FunctionalGraph\
    \ tail(chain);\n    for (int k = 0; k <= 1030; ++k) {\n        assert(tail.jump(1030,\
    \ k) == 1030 - k);\n        assert(tail.distance(1030, k) == 1030 - k);\n    \
    \    assert(!k || !tail.reachable(0, k));\n    }\n    tail.build({1, 0});\n  \
    \  assert(tail.jump(1, 65537) == 0);\n    tail.build(chain);\n    assert(tail.jump(1030,\
    \ 1023) == 7);\n    const std::vector<int> successor = {1, 2, 0, 2, 3, 6, 5, 6,\
    \ 3};\n    m1une::graph::FunctionalGraph graph(successor);\n\n    assert(graph.size()\
    \ == 9);\n    assert(!graph.empty());\n    assert(graph.component_count == 2);\n\
    \    assert(graph.same_component(0, 4));\n    assert(!graph.same_component(0,\
    \ 5));\n    assert(graph.on_cycle(0));\n    assert(graph.on_cycle(5));\n    assert(!graph.on_cycle(4));\n\
    \    assert(graph.cycle_entry[4] == 2);\n    assert(graph.distance_to_cycle[4]\
    \ == 2);\n    assert(graph.cycle_size(4) == 3);\n    assert(graph.cycle_size(7)\
    \ == 2);\n    assert(graph.cycle_size_by_component(graph.component[4]) == 3);\n\
    \    assert(graph.cycle_size_by_component(graph.component[7]) == 2);\n    assert((graph.cycle_by_component(graph.component[4])\
    \ == std::vector<int>{0, 1, 2}));\n    assert((graph.cycle_by_component(graph.component[7])\
    \ == std::vector<int>{5, 6}));\n    assert(graph.component_size[graph.component[4]]\
    \ == 6);\n    assert(graph.component_size[graph.component[7]] == 3);\n    assert((graph.predecessors[3]\
    \ == std::vector<int>{4, 8}));\n    assert(graph.orbit_size(4) == 5);\n    assert((graph.orbit(4)\
    \ == std::vector<int>{4, 3, 2, 0, 1}));\n\n    assert(graph.jump(4, 0) == 4);\n\
    \    assert(graph.jump(4, 1) == 3);\n    assert(graph.jump(4, 2) == 2);\n    assert(graph.jump(4,\
    \ 4) == 1);\n    assert(graph.jump(7, 3) == 6);\n    assert(graph.jump(4, UINT64_C(1000000000000000000))\
    \ ==\n           naive_jump(successor, 4, UINT64_C(1000000000000000000)));\n\n\
    \    assert(graph.distance(4, 4) == 0);\n    assert(graph.distance(4, 3) == 1);\n\
    \    assert(graph.distance(4, 2) == 2);\n    assert(graph.distance(4, 1) == 4);\n\
    \    assert(graph.distance(1, 4) == -1);\n    assert(graph.distance(3, 4) == -1);\n\
    \    assert(graph.distance(4, 5) == -1);\n    assert(graph.distance(7, 5) == 2);\n\
    \    assert(graph.reachable(4, 1));\n    assert(!graph.reachable(1, 4));\n   \
    \ assert((graph.path(4, 1) == std::vector<int>{4, 3, 2, 0, 1}));\n    assert(graph.path(1,\
    \ 4).empty());\n\n    assert(graph.visit_count(4, 2, 0) == 0);\n    assert(graph.visit_count(4,\
    \ 2, 3) == 1);\n    assert(graph.visit_count(4, 2, 5) == 1);\n    assert(graph.visit_count(4,\
    \ 2, 6) == 2);\n    assert(graph.visit_count(4, 3, UINT64_MAX) == 1);\n    assert(graph.visit_count(4,\
    \ 5, UINT64_MAX) == 0);\n\n    assert(graph.first_meeting_time(4, 8) == 1);\n\
    \    assert(graph.meeting_class(4) == 0);\n    assert(graph.meeting_class(7) ==\
    \ 5);\n    assert(graph.first_meeting_vertex(4, 8) == 3);\n    assert(graph.first_meeting_time(4,\
    \ 0) == 2);\n    assert(graph.first_meeting_vertex(4, 0) == 2);\n    assert(graph.first_meeting_time(4,\
    \ 1) == -1);\n    assert(graph.first_meeting_vertex(4, 1) == -1);\n    assert(graph.first_meeting_time(7,\
    \ 5) == 1);\n    assert(graph.first_meeting_vertex(7, 5) == 6);\n    assert(graph.first_meeting_time(4,\
    \ 5) == -1);\n    assert(graph.first_meeting_time(2, 2) == 0);\n\n    graph.build(std::vector<int>{0});\n\
    \    assert(graph.size() == 1);\n    assert(graph.component_count == 1);\n   \
    \ assert(graph.on_cycle(0));\n    assert(graph.cycle_size_by_component(0) == 1);\n\
    \    assert((graph.cycle_by_component(0) == std::vector<int>{0}));\n    assert(graph.jump(0,\
    \ UINT64_MAX) == 0);\n    assert(graph.distance(0, 0) == 0);\n    assert(graph.orbit_size(0)\
    \ == 1);\n    assert(graph.visit_count(0, 0, UINT64_MAX) == UINT64_MAX);\n   \
    \ assert(graph.first_meeting_time(0, 0) == 0);\n\n    graph.build(std::vector<int>());\n\
    \    assert(graph.empty());\n    assert(graph.component_count == 0);\n    assert(graph.cycles.empty());\n\
    }\n\nvoid test_randomized() {\n    std::uint64_t state = UINT64_C(0x5f3759df12345678);\n\
    \    auto random = [&state]() {\n        state ^= state << 7;\n        state ^=\
    \ state >> 9;\n        return state;\n    };\n\n    for (int trial = 0; trial\
    \ < 500; trial++) {\n        const int n = 1 + int(random() % 60);\n        std::vector<int>\
    \ successor(n);\n        for (int& to : successor) to = int(random() % n);\n \
    \       m1une::graph::FunctionalGraph graph(successor);\n        const m1une::graph::FunctionalGraphDecomposition\
    \ parts(successor);\n        assert(parts.cycles == graph.cycles);\n        const\
    \ auto& jumps = graph.jump_table();\n        for (int k = 0; k < int(jumps.size());\
    \ k++) {\n            assert(jumps[k].size() == successor.size());\n         \
    \   for (int v = 0; v < graph.size(); v++) {\n                assert(jumps[k][v]\
    \ == naive_jump(successor, v, std::uint64_t(1) << k));\n            }\n      \
    \  }\n\n        assert(graph.size() == n);\n        assert(1 <= graph.component_count\
    \ && graph.component_count <= n);\n        std::vector<int> expected_component_size(graph.component_count,\
    \ 0);\n        for (int component : graph.component) expected_component_size[component]++;\n\
    \        assert(graph.component_size == expected_component_size);\n        int\
    \ cycle_vertex_count = 0;\n        for (int component = 0; component < graph.component_count;\
    \ component++) {\n            const std::vector<int>& cycle = graph.cycle_by_component(component);\n\
    \            assert(!cycle.empty());\n            const std::vector<int> expected_cycle\
    \ = naive_orbit(successor, cycle.front());\n            assert(cycle == expected_cycle);\n\
    \            assert(graph.cycle_size_by_component(component) == int(expected_cycle.size()));\n\
    \            assert(&cycle == &graph.cycles[component]);\n            cycle_vertex_count\
    \ += int(cycle.size());\n            for (int position = 0; position < int(cycle.size());\
    \ position++) {\n                const int vertex = cycle[position];\n       \
    \         const int next = cycle[(position + 1) % cycle.size()];\n           \
    \     assert(successor[vertex] == next);\n                assert(graph.component[vertex]\
    \ == component);\n                assert(graph.cycle_entry[vertex] == vertex);\n\
    \                assert(graph.cycle_position[vertex] == position);\n         \
    \       assert(graph.distance_to_cycle[vertex] == 0);\n            }\n       \
    \ }\n\n        int counted_cycle_vertices = 0;\n        for (int vertex = 0; vertex\
    \ < n; vertex++) {\n            assert(0 <= graph.component[vertex]);\n      \
    \      assert(graph.component[vertex] < graph.component_count);\n            assert(0\
    \ <= graph.cycle_position[vertex]);\n            assert(graph.cycle_position[vertex]\
    \ < graph.cycle_size(vertex));\n            assert(graph.cycles[graph.component[vertex]][graph.cycle_position[vertex]]\
    \ ==\n                   graph.cycle_entry[vertex]);\n            assert(graph.jump(vertex,\
    \ graph.distance_to_cycle[vertex]) ==\n                   graph.cycle_entry[vertex]);\n\
    \            assert(graph.orbit(vertex) == naive_orbit(successor, vertex));\n\
    \            assert(graph.orbit_size(vertex) == int(graph.orbit(vertex).size()));\n\
    \            if (graph.on_cycle(vertex)) counted_cycle_vertices++;\n\n       \
    \     int predecessor_count = 0;\n            for (int from = 0; from < n; from++)\
    \ {\n                if (successor[from] == vertex) predecessor_count++;\n   \
    \         }\n            assert(int(graph.predecessors[vertex].size()) == predecessor_count);\n\
    \            for (int from : graph.predecessors[vertex]) {\n                assert(successor[from]\
    \ == vertex);\n            }\n\n            for (int query = 0; query < 12; query++)\
    \ {\n                const std::uint64_t steps =\n                    query ==\
    \ 0 ? random() : random() % std::uint64_t(4 * n + 1);\n                assert(graph.jump(vertex,\
    \ steps) == naive_jump(successor, vertex, steps));\n            }\n          \
    \  for (int query = 0; query < 8; query++) {\n                const int to = int(random()\
    \ % n);\n                const std::uint64_t step_count = random() % std::uint64_t(4\
    \ * n + 1);\n                assert(graph.visit_count(vertex, to, step_count)\
    \ ==\n                       naive_visit_count(successor, vertex, to, step_count));\n\
    \            }\n        }\n        assert(counted_cycle_vertices == cycle_vertex_count);\n\
    \n        for (int from = 0; from < n; from++) {\n            int representative\
    \ = parts.meeting_class(from);\n            assert(parts.on_cycle(representative));\n\
    \            assert(representative == graph.meeting_class(from));\n          \
    \  assert(parts.meeting_class(representative) == representative);\n          \
    \  for (int to = 0; to < n; to++) {\n                assert((representative ==\
    \ parts.meeting_class(to)) ==\n                       (graph.jump(from, n) ==\
    \ graph.jump(to, n)));\n                const long long expected_distance = naive_distance(successor,\
    \ from, to);\n                assert(graph.distance(from, to) == expected_distance);\n\
    \                assert(graph.reachable(from, to) == (expected_distance != -1));\n\
    \                const std::vector<int> path = graph.path(from, to);\n       \
    \         if (expected_distance == -1) {\n                    assert(path.empty());\n\
    \                } else {\n                    assert(int(path.size()) == expected_distance\
    \ + 1);\n                    int vertex = from;\n                    for (int\
    \ value : path) {\n                        assert(value == vertex);\n        \
    \                vertex = successor[vertex];\n                    }\n        \
    \            assert(path.back() == to);\n                }\n            }\n  \
    \      }\n\n        for (int query = 0; query < 40; query++) {\n            const\
    \ int first = int(random() % n);\n            const int second = int(random()\
    \ % n);\n            const long long expected =\n                naive_first_meeting_time(successor,\
    \ first, second);\n            assert(graph.first_meeting_time(first, second)\
    \ == expected);\n            assert((parts.meeting_class(first) == parts.meeting_class(second))\
    \ ==\n                   (expected != -1));\n            assert(graph.first_meeting_time(second,\
    \ first) == expected);\n            const int meeting_vertex = graph.first_meeting_vertex(first,\
    \ second);\n            assert(meeting_vertex ==\n                   (expected\
    \ == -1 ? -1 : naive_jump(successor, first, expected)));\n        }\n    }\n}\n\
    \n}  // namespace\n\nint main() {\n    test_focused_cases();\n    test_randomized();\n\
    \n    m1une::utilities::FastInput fast_input;\n    m1une::utilities::FastOutput\
    \ fast_output;\n    int vertex_count, edge_count;\n    fast_input >> vertex_count\
    \ >> edge_count;\n    m1une::graph::Graph<> graph(vertex_count);\n    for (int\
    \ i = 0; i < edge_count; i++) {\n        int from, to;\n        fast_input >>\
    \ from >> to;\n        graph.add_directed_edge(from, to);\n    }\n\n    // Keep\
    \ one outgoing edge per vertex, preferring edges within an SCC.\n    // Every\
    \ SCC with a directed cycle then retains at least one cycle.\n    const auto scc\
    \ = m1une::graph::strongly_connected_components(graph);\n    std::vector<int>\
    \ successor(vertex_count);\n    std::vector<int> edge_id(vertex_count, -1);\n\
    \    for (int vertex = 0; vertex < vertex_count; vertex++) {\n        successor[vertex]\
    \ = vertex;\n        for (const auto& edge : graph[vertex]) {\n            successor[vertex]\
    \ = edge.to;\n            edge_id[vertex] = edge.id;\n            if (scc.same(vertex,\
    \ edge.to)) break;\n        }\n    }\n\n    const m1une::graph::FunctionalGraphDecomposition\
    \ functional_graph(successor);\n    for (int component = 0; component < functional_graph.component_count;\
    \ component++) {\n        const auto& cycle = functional_graph.cycle_by_component(component);\n\
    \        if (edge_id[cycle.front()] == -1) continue;  // Added self-loop at a\
    \ sink.\n        fast_output << functional_graph.cycle_size_by_component(component)\
    \ << '\\n';\n        for (int vertex : cycle) fast_output << edge_id[vertex] <<\
    \ '\\n';\n        return 0;\n    }\n    fast_output << -1 << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/cycle_detection\"\n\n#include\
    \ \"../../graph/functional_graph.hpp\"\n#include \"../../graph/graph.hpp\"\n#include\
    \ \"../../graph/scc.hpp\"\n#include \"../../utilities/fast_io.hpp\"\n\n#include\
    \ <cassert>\n#include <cstdint>\n#include <vector>\n\nnamespace {\n\nint naive_jump(\n\
    \    const std::vector<int>& successor,\n    int vertex,\n    std::uint64_t steps\n\
    ) {\n    const int n = int(successor.size());\n    std::vector<long long> first_visit(n,\
    \ -1);\n    std::vector<int> path;\n    while (first_visit[vertex] == -1) {\n\
    \        first_visit[vertex] = int(path.size());\n        path.push_back(vertex);\n\
    \        vertex = successor[vertex];\n    }\n\n    if (steps < path.size()) return\
    \ path[steps];\n    const std::uint64_t cycle_start = std::uint64_t(first_visit[vertex]);\n\
    \    const std::uint64_t cycle_length = path.size() - cycle_start;\n    const\
    \ std::uint64_t position =\n        cycle_start + (steps - cycle_start) % cycle_length;\n\
    \    return path[position];\n}\n\nlong long naive_distance(\n    const std::vector<int>&\
    \ successor,\n    int from,\n    int to\n) {\n    const int n = int(successor.size());\n\
    \    std::vector<char> visited(n, false);\n    for (int distance = 0; !visited[from];\
    \ distance++) {\n        if (from == to) return distance;\n        visited[from]\
    \ = true;\n        from = successor[from];\n    }\n    return -1;\n}\n\nstd::vector<int>\
    \ naive_orbit(\n    const std::vector<int>& successor,\n    int vertex\n) {\n\
    \    std::vector<char> visited(successor.size(), false);\n    std::vector<int>\
    \ result;\n    while (!visited[vertex]) {\n        visited[vertex] = true;\n \
    \       result.push_back(vertex);\n        vertex = successor[vertex];\n    }\n\
    \    return result;\n}\n\nstd::uint64_t naive_visit_count(\n    const std::vector<int>&\
    \ successor,\n    int from,\n    int to,\n    std::uint64_t step_count\n) {\n\
    \    std::uint64_t result = 0;\n    for (std::uint64_t step = 0; step < step_count;\
    \ step++) {\n        if (from == to) result++;\n        from = successor[from];\n\
    \    }\n    return result;\n}\n\nlong long naive_first_meeting_time(\n    const\
    \ std::vector<int>& successor,\n    int first,\n    int second\n) {\n    const\
    \ int n = int(successor.size());\n    std::vector<char> visited(n * n, false);\n\
    \    for (int time = 0; !visited[first * n + second]; time++) {\n        if (first\
    \ == second) return time;\n        visited[first * n + second] = true;\n     \
    \   first = successor[first];\n        second = successor[second];\n    }\n  \
    \  return -1;\n}\n\nvoid test_focused_cases() {\n    std::vector<int> chain(1031);\n\
    \    for (int i = 1; i < int(chain.size()); ++i) chain[i] = i - 1;\n    m1une::graph::FunctionalGraph\
    \ tail(chain);\n    for (int k = 0; k <= 1030; ++k) {\n        assert(tail.jump(1030,\
    \ k) == 1030 - k);\n        assert(tail.distance(1030, k) == 1030 - k);\n    \
    \    assert(!k || !tail.reachable(0, k));\n    }\n    tail.build({1, 0});\n  \
    \  assert(tail.jump(1, 65537) == 0);\n    tail.build(chain);\n    assert(tail.jump(1030,\
    \ 1023) == 7);\n    const std::vector<int> successor = {1, 2, 0, 2, 3, 6, 5, 6,\
    \ 3};\n    m1une::graph::FunctionalGraph graph(successor);\n\n    assert(graph.size()\
    \ == 9);\n    assert(!graph.empty());\n    assert(graph.component_count == 2);\n\
    \    assert(graph.same_component(0, 4));\n    assert(!graph.same_component(0,\
    \ 5));\n    assert(graph.on_cycle(0));\n    assert(graph.on_cycle(5));\n    assert(!graph.on_cycle(4));\n\
    \    assert(graph.cycle_entry[4] == 2);\n    assert(graph.distance_to_cycle[4]\
    \ == 2);\n    assert(graph.cycle_size(4) == 3);\n    assert(graph.cycle_size(7)\
    \ == 2);\n    assert(graph.cycle_size_by_component(graph.component[4]) == 3);\n\
    \    assert(graph.cycle_size_by_component(graph.component[7]) == 2);\n    assert((graph.cycle_by_component(graph.component[4])\
    \ == std::vector<int>{0, 1, 2}));\n    assert((graph.cycle_by_component(graph.component[7])\
    \ == std::vector<int>{5, 6}));\n    assert(graph.component_size[graph.component[4]]\
    \ == 6);\n    assert(graph.component_size[graph.component[7]] == 3);\n    assert((graph.predecessors[3]\
    \ == std::vector<int>{4, 8}));\n    assert(graph.orbit_size(4) == 5);\n    assert((graph.orbit(4)\
    \ == std::vector<int>{4, 3, 2, 0, 1}));\n\n    assert(graph.jump(4, 0) == 4);\n\
    \    assert(graph.jump(4, 1) == 3);\n    assert(graph.jump(4, 2) == 2);\n    assert(graph.jump(4,\
    \ 4) == 1);\n    assert(graph.jump(7, 3) == 6);\n    assert(graph.jump(4, UINT64_C(1000000000000000000))\
    \ ==\n           naive_jump(successor, 4, UINT64_C(1000000000000000000)));\n\n\
    \    assert(graph.distance(4, 4) == 0);\n    assert(graph.distance(4, 3) == 1);\n\
    \    assert(graph.distance(4, 2) == 2);\n    assert(graph.distance(4, 1) == 4);\n\
    \    assert(graph.distance(1, 4) == -1);\n    assert(graph.distance(3, 4) == -1);\n\
    \    assert(graph.distance(4, 5) == -1);\n    assert(graph.distance(7, 5) == 2);\n\
    \    assert(graph.reachable(4, 1));\n    assert(!graph.reachable(1, 4));\n   \
    \ assert((graph.path(4, 1) == std::vector<int>{4, 3, 2, 0, 1}));\n    assert(graph.path(1,\
    \ 4).empty());\n\n    assert(graph.visit_count(4, 2, 0) == 0);\n    assert(graph.visit_count(4,\
    \ 2, 3) == 1);\n    assert(graph.visit_count(4, 2, 5) == 1);\n    assert(graph.visit_count(4,\
    \ 2, 6) == 2);\n    assert(graph.visit_count(4, 3, UINT64_MAX) == 1);\n    assert(graph.visit_count(4,\
    \ 5, UINT64_MAX) == 0);\n\n    assert(graph.first_meeting_time(4, 8) == 1);\n\
    \    assert(graph.meeting_class(4) == 0);\n    assert(graph.meeting_class(7) ==\
    \ 5);\n    assert(graph.first_meeting_vertex(4, 8) == 3);\n    assert(graph.first_meeting_time(4,\
    \ 0) == 2);\n    assert(graph.first_meeting_vertex(4, 0) == 2);\n    assert(graph.first_meeting_time(4,\
    \ 1) == -1);\n    assert(graph.first_meeting_vertex(4, 1) == -1);\n    assert(graph.first_meeting_time(7,\
    \ 5) == 1);\n    assert(graph.first_meeting_vertex(7, 5) == 6);\n    assert(graph.first_meeting_time(4,\
    \ 5) == -1);\n    assert(graph.first_meeting_time(2, 2) == 0);\n\n    graph.build(std::vector<int>{0});\n\
    \    assert(graph.size() == 1);\n    assert(graph.component_count == 1);\n   \
    \ assert(graph.on_cycle(0));\n    assert(graph.cycle_size_by_component(0) == 1);\n\
    \    assert((graph.cycle_by_component(0) == std::vector<int>{0}));\n    assert(graph.jump(0,\
    \ UINT64_MAX) == 0);\n    assert(graph.distance(0, 0) == 0);\n    assert(graph.orbit_size(0)\
    \ == 1);\n    assert(graph.visit_count(0, 0, UINT64_MAX) == UINT64_MAX);\n   \
    \ assert(graph.first_meeting_time(0, 0) == 0);\n\n    graph.build(std::vector<int>());\n\
    \    assert(graph.empty());\n    assert(graph.component_count == 0);\n    assert(graph.cycles.empty());\n\
    }\n\nvoid test_randomized() {\n    std::uint64_t state = UINT64_C(0x5f3759df12345678);\n\
    \    auto random = [&state]() {\n        state ^= state << 7;\n        state ^=\
    \ state >> 9;\n        return state;\n    };\n\n    for (int trial = 0; trial\
    \ < 500; trial++) {\n        const int n = 1 + int(random() % 60);\n        std::vector<int>\
    \ successor(n);\n        for (int& to : successor) to = int(random() % n);\n \
    \       m1une::graph::FunctionalGraph graph(successor);\n        const m1une::graph::FunctionalGraphDecomposition\
    \ parts(successor);\n        assert(parts.cycles == graph.cycles);\n        const\
    \ auto& jumps = graph.jump_table();\n        for (int k = 0; k < int(jumps.size());\
    \ k++) {\n            assert(jumps[k].size() == successor.size());\n         \
    \   for (int v = 0; v < graph.size(); v++) {\n                assert(jumps[k][v]\
    \ == naive_jump(successor, v, std::uint64_t(1) << k));\n            }\n      \
    \  }\n\n        assert(graph.size() == n);\n        assert(1 <= graph.component_count\
    \ && graph.component_count <= n);\n        std::vector<int> expected_component_size(graph.component_count,\
    \ 0);\n        for (int component : graph.component) expected_component_size[component]++;\n\
    \        assert(graph.component_size == expected_component_size);\n        int\
    \ cycle_vertex_count = 0;\n        for (int component = 0; component < graph.component_count;\
    \ component++) {\n            const std::vector<int>& cycle = graph.cycle_by_component(component);\n\
    \            assert(!cycle.empty());\n            const std::vector<int> expected_cycle\
    \ = naive_orbit(successor, cycle.front());\n            assert(cycle == expected_cycle);\n\
    \            assert(graph.cycle_size_by_component(component) == int(expected_cycle.size()));\n\
    \            assert(&cycle == &graph.cycles[component]);\n            cycle_vertex_count\
    \ += int(cycle.size());\n            for (int position = 0; position < int(cycle.size());\
    \ position++) {\n                const int vertex = cycle[position];\n       \
    \         const int next = cycle[(position + 1) % cycle.size()];\n           \
    \     assert(successor[vertex] == next);\n                assert(graph.component[vertex]\
    \ == component);\n                assert(graph.cycle_entry[vertex] == vertex);\n\
    \                assert(graph.cycle_position[vertex] == position);\n         \
    \       assert(graph.distance_to_cycle[vertex] == 0);\n            }\n       \
    \ }\n\n        int counted_cycle_vertices = 0;\n        for (int vertex = 0; vertex\
    \ < n; vertex++) {\n            assert(0 <= graph.component[vertex]);\n      \
    \      assert(graph.component[vertex] < graph.component_count);\n            assert(0\
    \ <= graph.cycle_position[vertex]);\n            assert(graph.cycle_position[vertex]\
    \ < graph.cycle_size(vertex));\n            assert(graph.cycles[graph.component[vertex]][graph.cycle_position[vertex]]\
    \ ==\n                   graph.cycle_entry[vertex]);\n            assert(graph.jump(vertex,\
    \ graph.distance_to_cycle[vertex]) ==\n                   graph.cycle_entry[vertex]);\n\
    \            assert(graph.orbit(vertex) == naive_orbit(successor, vertex));\n\
    \            assert(graph.orbit_size(vertex) == int(graph.orbit(vertex).size()));\n\
    \            if (graph.on_cycle(vertex)) counted_cycle_vertices++;\n\n       \
    \     int predecessor_count = 0;\n            for (int from = 0; from < n; from++)\
    \ {\n                if (successor[from] == vertex) predecessor_count++;\n   \
    \         }\n            assert(int(graph.predecessors[vertex].size()) == predecessor_count);\n\
    \            for (int from : graph.predecessors[vertex]) {\n                assert(successor[from]\
    \ == vertex);\n            }\n\n            for (int query = 0; query < 12; query++)\
    \ {\n                const std::uint64_t steps =\n                    query ==\
    \ 0 ? random() : random() % std::uint64_t(4 * n + 1);\n                assert(graph.jump(vertex,\
    \ steps) == naive_jump(successor, vertex, steps));\n            }\n          \
    \  for (int query = 0; query < 8; query++) {\n                const int to = int(random()\
    \ % n);\n                const std::uint64_t step_count = random() % std::uint64_t(4\
    \ * n + 1);\n                assert(graph.visit_count(vertex, to, step_count)\
    \ ==\n                       naive_visit_count(successor, vertex, to, step_count));\n\
    \            }\n        }\n        assert(counted_cycle_vertices == cycle_vertex_count);\n\
    \n        for (int from = 0; from < n; from++) {\n            int representative\
    \ = parts.meeting_class(from);\n            assert(parts.on_cycle(representative));\n\
    \            assert(representative == graph.meeting_class(from));\n          \
    \  assert(parts.meeting_class(representative) == representative);\n          \
    \  for (int to = 0; to < n; to++) {\n                assert((representative ==\
    \ parts.meeting_class(to)) ==\n                       (graph.jump(from, n) ==\
    \ graph.jump(to, n)));\n                const long long expected_distance = naive_distance(successor,\
    \ from, to);\n                assert(graph.distance(from, to) == expected_distance);\n\
    \                assert(graph.reachable(from, to) == (expected_distance != -1));\n\
    \                const std::vector<int> path = graph.path(from, to);\n       \
    \         if (expected_distance == -1) {\n                    assert(path.empty());\n\
    \                } else {\n                    assert(int(path.size()) == expected_distance\
    \ + 1);\n                    int vertex = from;\n                    for (int\
    \ value : path) {\n                        assert(value == vertex);\n        \
    \                vertex = successor[vertex];\n                    }\n        \
    \            assert(path.back() == to);\n                }\n            }\n  \
    \      }\n\n        for (int query = 0; query < 40; query++) {\n            const\
    \ int first = int(random() % n);\n            const int second = int(random()\
    \ % n);\n            const long long expected =\n                naive_first_meeting_time(successor,\
    \ first, second);\n            assert(graph.first_meeting_time(first, second)\
    \ == expected);\n            assert((parts.meeting_class(first) == parts.meeting_class(second))\
    \ ==\n                   (expected != -1));\n            assert(graph.first_meeting_time(second,\
    \ first) == expected);\n            const int meeting_vertex = graph.first_meeting_vertex(first,\
    \ second);\n            assert(meeting_vertex ==\n                   (expected\
    \ == -1 ? -1 : naive_jump(successor, first, expected)));\n        }\n    }\n}\n\
    \n}  // namespace\n\nint main() {\n    test_focused_cases();\n    test_randomized();\n\
    \n    m1une::utilities::FastInput fast_input;\n    m1une::utilities::FastOutput\
    \ fast_output;\n    int vertex_count, edge_count;\n    fast_input >> vertex_count\
    \ >> edge_count;\n    m1une::graph::Graph<> graph(vertex_count);\n    for (int\
    \ i = 0; i < edge_count; i++) {\n        int from, to;\n        fast_input >>\
    \ from >> to;\n        graph.add_directed_edge(from, to);\n    }\n\n    // Keep\
    \ one outgoing edge per vertex, preferring edges within an SCC.\n    // Every\
    \ SCC with a directed cycle then retains at least one cycle.\n    const auto scc\
    \ = m1une::graph::strongly_connected_components(graph);\n    std::vector<int>\
    \ successor(vertex_count);\n    std::vector<int> edge_id(vertex_count, -1);\n\
    \    for (int vertex = 0; vertex < vertex_count; vertex++) {\n        successor[vertex]\
    \ = vertex;\n        for (const auto& edge : graph[vertex]) {\n            successor[vertex]\
    \ = edge.to;\n            edge_id[vertex] = edge.id;\n            if (scc.same(vertex,\
    \ edge.to)) break;\n        }\n    }\n\n    const m1une::graph::FunctionalGraphDecomposition\
    \ functional_graph(successor);\n    for (int component = 0; component < functional_graph.component_count;\
    \ component++) {\n        const auto& cycle = functional_graph.cycle_by_component(component);\n\
    \        if (edge_id[cycle.front()] == -1) continue;  // Added self-loop at a\
    \ sink.\n        fast_output << functional_graph.cycle_size_by_component(component)\
    \ << '\\n';\n        for (int vertex : cycle) fast_output << edge_id[vertex] <<\
    \ '\\n';\n        return 0;\n    }\n    fast_output << -1 << '\\n';\n}\n"
  dependsOn:
  - graph/functional_graph.hpp
  - graph/tree/detail/level_ancestor.hpp
  - graph/graph.hpp
  - graph/scc.hpp
  - graph/graph.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/graph/functional_graph.test.cpp
  requiredBy: []
  timestamp: '2026-12-25 01:10:31+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/graph/functional_graph.test.cpp
layout: document
redirect_from:
- /verify/verify/graph/functional_graph.test.cpp
- /verify/verify/graph/functional_graph.test.cpp.html
title: verify/graph/functional_graph.test.cpp
---
