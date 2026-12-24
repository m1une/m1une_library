---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/dsu/dsu.hpp
    title: DSU (Disjoint Set Union)
  - icon: ':heavy_check_mark:'
    path: graph/graph.hpp
    title: Graph
  - icon: ':heavy_check_mark:'
    path: graph/incremental_scc.hpp
    title: Incremental Strongly Connected Components
  - icon: ':heavy_check_mark:'
    path: graph/scc.hpp
    title: Strongly Connected Components
  - icon: ':heavy_check_mark:'
    path: math/modint.hpp
    title: ModInt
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
    PROBLEM: https://judge.yosupo.jp/problem/incremental_scc
    links:
    - https://judge.yosupo.jp/problem/incremental_scc
  bundledCode: "#line 1 \"verify/graph/incremental_scc.test.cpp\"\n#define PROBLEM\
    \ \"https://judge.yosupo.jp/problem/incremental_scc\"\n\n#line 1 \"graph/incremental_scc.hpp\"\
    \n\n\n\n#include <algorithm>\n#include <cassert>\n#include <cstddef>\n#include\
    \ <utility>\n#include <vector>\n\n#line 1 \"graph/graph.hpp\"\n\n\n\n#line 5 \"\
    graph/graph.hpp\"\n#include <array>\n#line 7 \"graph/graph.hpp\"\n#include <limits>\n\
    #line 10 \"graph/graph.hpp\"\n\nnamespace m1une {\nnamespace graph {\n\ntemplate\
    \ <class T = int>\nstruct Edge {\n    using cost_type = T;\n\n    int from;\n\
    \    int to;\n    T cost;\n    int id;\n    bool alive;\n\n    Edge() : from(-1),\
    \ to(-1), cost(T()), id(-1), alive(true) {}\n    Edge(int from_, int to_, T cost_\
    \ = T(1), int id_ = -1, bool alive_ = true)\n        : from(from_), to(to_), cost(cost_),\
    \ id(id_), alive(alive_) {}\n\n    int other(int v) const {\n        assert(v\
    \ == from || v == to);\n        return from ^ to ^ v;\n    }\n};\n\ntemplate <class\
    \ T = int>\nstruct Graph {\n    using edge_type = Edge<T>;\n    using cost_type\
    \ = T;\n\n   private:\n    struct EdgePositions {\n        std::array<std::pair<int,\
    \ int>, 2> value{};\n        int size = 0;\n\n        void push_back(std::pair<int,\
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
    \ namespace graph\n}  // namespace m1une\n\n\n#line 11 \"graph/incremental_scc.hpp\"\
    \n\nnamespace m1une {\nnamespace graph {\n\nnamespace incremental_scc_detail {\n\
    \nstruct EdgeEvent {\n    int id;\n    int from;\n    int to;\n};\n\ninline std::vector<int>\
    \ component_ids(\n    int vertex_count,\n    const std::vector<EdgeEvent>& edges,\n\
    \    int time\n) {\n    std::vector<int> begin(vertex_count + 1, 0);\n    std::vector<int>\
    \ reverse_begin(vertex_count + 1, 0);\n    int edge_count = 0;\n    for (const\
    \ EdgeEvent& edge : edges) {\n        if (edge.id >= time) continue;\n       \
    \ begin[edge.from + 1]++;\n        reverse_begin[edge.to + 1]++;\n        edge_count++;\n\
    \    }\n    for (int vertex = 0; vertex < vertex_count; vertex++) {\n        begin[vertex\
    \ + 1] += begin[vertex];\n        reverse_begin[vertex + 1] += reverse_begin[vertex];\n\
    \    }\n\n    std::vector<int> adjacency(edge_count);\n    std::vector<int> reverse_adjacency(edge_count);\n\
    \    std::vector<int> cursor = begin;\n    std::vector<int> reverse_cursor = reverse_begin;\n\
    \    for (const EdgeEvent& edge : edges) {\n        if (edge.id >= time) continue;\n\
    \        adjacency[cursor[edge.from]++] = edge.to;\n        reverse_adjacency[reverse_cursor[edge.to]++]\
    \ = edge.from;\n    }\n    std::vector<int>().swap(cursor);\n    std::vector<int>().swap(reverse_cursor);\n\
    \n    std::vector<char> visited(vertex_count, false);\n    std::vector<int> next_position(begin.begin(),\
    \ begin.end() - 1);\n    std::vector<int> order;\n    order.reserve(vertex_count);\n\
    \    std::vector<int> stack;\n    for (int start = 0; start < vertex_count; start++)\
    \ {\n        if (visited[start]) continue;\n        visited[start] = true;\n \
    \       stack.push_back(start);\n        while (!stack.empty()) {\n          \
    \  const int vertex = stack.back();\n            int& position = next_position[vertex];\n\
    \            if (position < begin[vertex + 1]) {\n                const int to\
    \ = adjacency[position++];\n                if (!visited[to]) {\n            \
    \        visited[to] = true;\n                    stack.push_back(to);\n     \
    \           }\n            } else {\n                order.push_back(vertex);\n\
    \                stack.pop_back();\n            }\n        }\n    }\n\n    std::vector<int>\
    \ component(vertex_count, -1);\n    int component_count = 0;\n    for (auto iterator\
    \ = order.rbegin(); iterator != order.rend(); ++iterator) {\n        const int\
    \ start = *iterator;\n        if (component[start] != -1) continue;\n        component[start]\
    \ = component_count;\n        stack.push_back(start);\n        while (!stack.empty())\
    \ {\n            const int vertex = stack.back();\n            stack.pop_back();\n\
    \            for (int position = reverse_begin[vertex];\n                 position\
    \ < reverse_begin[vertex + 1]; position++) {\n                const int to = reverse_adjacency[position];\n\
    \                if (component[to] != -1) continue;\n                component[to]\
    \ = component_count;\n                stack.push_back(to);\n            }\n  \
    \      }\n        component_count++;\n    }\n    return component;\n}\n\n}  //\
    \ namespace incremental_scc_detail\n\n// For every directed edge e, returns the\
    \ first time t after e is inserted such\n// that its endpoints are in the same\
    \ SCC. At time t, edges with IDs less than\n// t have been inserted. edge_count()\
    \ + 1 means this never happens.\ntemplate <class T>\nstd::vector<int> incremental_scc(const\
    \ Graph<T>& graph) {\n    using incremental_scc_detail::EdgeEvent;\n    using\
    \ incremental_scc_detail::component_ids;\n\n    const int vertex_count = graph.size();\n\
    \    const int edge_count = graph.edge_count();\n    const int never = edge_count\
    \ + 1;\n    std::vector<int> merge_time(edge_count, never);\n    if (edge_count\
    \ == 0) return merge_time;\n\n    std::vector<EdgeEvent> edges_by_id(edge_count);\n\
    \    std::vector<char> initialized(edge_count, false);\n    for (int vertex =\
    \ 0; vertex < vertex_count; vertex++) {\n        for (const Edge<T>& edge : graph[vertex])\
    \ {\n            assert(0 <= edge.id && edge.id < edge_count);\n            assert(!initialized[edge.id]);\n\
    \            if (initialized[edge.id]) continue;\n            initialized[edge.id]\
    \ = true;\n            edges_by_id[edge.id] = EdgeEvent{edge.id, edge.from, edge.to};\n\
    \        }\n    }\n\n    std::vector<EdgeEvent> events;\n    events.reserve(edge_count);\n\
    \    for (int edge_id = 0; edge_id < edge_count; edge_id++) {\n        assert(initialized[edge_id]);\n\
    \        if (graph.is_edge_alive(edge_id)) {\n            events.push_back(edges_by_id[edge_id]);\n\
    \        }\n    }\n    std::vector<EdgeEvent>().swap(edges_by_id);\n    std::vector<char>().swap(initialized);\n\
    \n    std::vector<int> new_index(vertex_count, -1);\n    auto divide = [&](\n\
    \        auto&& self,\n        std::vector<EdgeEvent> current,\n        int left,\n\
    \        int right\n    ) -> void {\n        if (current.empty() || right == left\
    \ + 1) return;\n        const int middle = left + (right - left) / 2;\n\n    \
    \    std::vector<int> touched;\n        touched.reserve(std::min(\n          \
    \  std::size_t(vertex_count),\n            current.size() * 2\n        ));\n \
    \       int compressed_count = 0;\n        for (const EdgeEvent& edge : current)\
    \ {\n            if (new_index[edge.from] == -1) {\n                new_index[edge.from]\
    \ = compressed_count++;\n                touched.push_back(edge.from);\n     \
    \       }\n            if (new_index[edge.to] == -1) {\n                new_index[edge.to]\
    \ = compressed_count++;\n                touched.push_back(edge.to);\n       \
    \     }\n        }\n        for (EdgeEvent& edge : current) {\n            edge.from\
    \ = new_index[edge.from];\n            edge.to = new_index[edge.to];\n       \
    \ }\n        for (int vertex : touched) new_index[vertex] = -1;\n\n        std::vector<EdgeEvent>\
    \ earlier;\n        std::vector<EdgeEvent> later;\n        earlier.reserve(current.size()\
    \ / 2);\n        later.reserve(current.size() / 2);\n        {\n            std::vector<int>\
    \ component =\n                component_ids(compressed_count, current, middle);\n\
    \            for (const EdgeEvent& edge : current) {\n                const int\
    \ from_component = component[edge.from];\n                const int to_component\
    \ = component[edge.to];\n                if (edge.id < middle &&\n           \
    \         from_component == to_component) {\n                    merge_time[edge.id]\
    \ =\n                        std::min(merge_time[edge.id], middle);\n        \
    \            earlier.push_back(edge);\n                } else {\n            \
    \        later.push_back(EdgeEvent{\n                        edge.id,\n      \
    \                  from_component,\n                        to_component\n   \
    \                 });\n                }\n            }\n        }\n\n       \
    \ std::vector<EdgeEvent>().swap(current);\n        self(self, std::move(earlier),\
    \ left, middle);\n        self(self, std::move(later), middle, right);\n    };\n\
    \    divide(divide, std::move(events), 0, edge_count + 1);\n    return merge_time;\n\
    }\n\n}  // namespace graph\n}  // namespace m1une\n\n\n#line 4 \"verify/graph/incremental_scc.test.cpp\"\
    \n\n#line 6 \"verify/graph/incremental_scc.test.cpp\"\n#include <cstdint>\n#line\
    \ 9 \"verify/graph/incremental_scc.test.cpp\"\n\n#line 1 \"ds/dsu/dsu.hpp\"\n\n\
    \n\n#line 5 \"ds/dsu/dsu.hpp\"\n#include <numeric>\n#line 8 \"ds/dsu/dsu.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\n\nstruct Dsu {\n   private:\n    int _n;\n\
    \    // parent_or_size[i] is the parent of i if it's >= 0.\n    // If it's < 0,\
    \ then i is a root and -parent_or_size[i] is the size of the group.\n    std::vector<int>\
    \ parent_or_size;\n\n    // Returns {new leader, absorbed leader}. The absorbed\
    \ leader is -1 when\n    // both vertices already belong to the same component.\n\
    \    std::pair<int, int> merge_leaders(int a, int b) {\n        int x = leader(a),\
    \ y = leader(b);\n        if (x == y) return {x, -1};\n        if (-parent_or_size[x]\
    \ < -parent_or_size[y]) std::swap(x, y);\n        parent_or_size[x] += parent_or_size[y];\n\
    \        parent_or_size[y] = x;\n        return {x, y};\n    }\n\n   public:\n\
    \    Dsu() : _n(0) {}\n    explicit Dsu(int n) : _n(n), parent_or_size(n, -1)\
    \ {}\n\n    // Merges the group containing 'a' with the group containing 'b'.\n\
    \    // Returns the leader of the merged group.\n    int merge(int a, int b) {\n\
    \        return merge_leaders(a, b).first;\n    }\n\n    // Invokes callback(new_leader,\
    \ absorbed_leader) after an actual merge.\n    // Returns the leader of the merged\
    \ group.\n    template <class Callback>\n    int merge(int a, int b, Callback&&\
    \ callback) {\n        std::pair<int, int> merged = merge_leaders(a, b);\n   \
    \     if (merged.second != -1) callback(merged.first, merged.second);\n      \
    \  return merged.first;\n    }\n\n    // Returns true if 'a' and 'b' belong to\
    \ the same group.\n    bool same(int a, int b) {\n        return leader(a) ==\
    \ leader(b);\n    }\n\n    // Returns the leader (representative) of the group\
    \ containing 'a'.\n    int leader(int a) {\n        if (parent_or_size[a] < 0)\
    \ return a;\n        // Path compression\n        return parent_or_size[a] = leader(parent_or_size[a]);\n\
    \    }\n\n    // Returns the size of the group containing 'a'.\n    int size(int\
    \ a) {\n        return -parent_or_size[leader(a)];\n    }\n\n    // Returns a\
    \ list of all groups, where each group is a vector of its elements.\n    std::vector<std::vector<int>>\
    \ groups() {\n        std::vector<int> leader_buf(_n), group_size(_n);\n     \
    \   for (int i = 0; i < _n; i++) {\n            leader_buf[i] = leader(i);\n \
    \           group_size[leader_buf[i]]++;\n        }\n        std::vector<std::vector<int>>\
    \ result(_n);\n        for (int i = 0; i < _n; i++) {\n            result[i].reserve(group_size[i]);\n\
    \        }\n        for (int i = 0; i < _n; i++) {\n            result[leader_buf[i]].push_back(i);\n\
    \        }\n        result.erase(std::remove_if(result.begin(), result.end(),\
    \ [&](const std::vector<int>& v) { return v.empty(); }),\n                   \
    \  result.end());\n        return result;\n    }\n};\n\n}  // namespace ds\n}\
    \  // namespace m1une\n\n\n#line 1 \"graph/scc.hpp\"\n\n\n\n#line 9 \"graph/scc.hpp\"\
    \n\n#line 11 \"graph/scc.hpp\"\n\nnamespace m1une {\nnamespace graph {\n\nstruct\
    \ SccResult {\n    int count;\n    std::vector<int> comp;\n    std::vector<std::vector<int>>\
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
    #line 1 \"math/modint.hpp\"\n\n\n\n#line 7 \"math/modint.hpp\"\n#include <iostream>\n\
    #include <type_traits>\n#line 10 \"math/modint.hpp\"\n\nnamespace m1une {\nnamespace\
    \ math {\nnamespace modint_detail {\n\n// Some standard libraries exclude the\
    \ 128-bit extension in strict C++ mode.\ntemplate <class T>\nconcept IntegerInput\
    \ = std::is_integral_v<T> || std::is_same_v<T, __int128_t>\n                 \
    \   || std::is_same_v<T, __uint128_t>;\n\ntemplate <IntegerInput T>\nconstexpr\
    \ uint32_t normalize(T value, uint32_t mod) noexcept {\n    if constexpr (std::is_signed_v<T>\
    \ || std::is_same_v<T, __int128_t>) {\n        using Wide = std::conditional_t<(sizeof(T)\
    \ > sizeof(int64_t)), T, int64_t>;\n        Wide x = static_cast<Wide>(value)\
    \ % static_cast<Wide>(mod);\n        if (x < 0) x += mod;\n        return static_cast<uint32_t>(x);\n\
    \    } else {\n        return static_cast<uint32_t>(value % mod);\n    }\n}\n\n\
    }  // namespace modint_detail\n\ntemplate <uint32_t Modulus>\nstruct ModInt {\n\
    \    static_assert(0 < Modulus, \"Modulus must be positive\");\n\n   private:\n\
    \    uint32_t _v;\n\n    // For moduli greater than one, zero marks a missing\
    \ inverse.\n    static constexpr uint32_t inverse_or_zero(uint32_t value) noexcept\
    \ {\n        int64_t a = Modulus, b = value, u = 0, v = 1;\n        while (b)\
    \ {\n            const int64_t t = a / b;\n            a -= t * b;\n         \
    \   std::swap(a, b);\n            u -= t * v;\n            std::swap(u, v);\n\
    \        }\n        if (a != 1) return 0;\n        if (u < 0) u += Modulus;\n\
    \        return static_cast<uint32_t>(u);\n    }\n\n    static constexpr auto\
    \ small_inverses = [] {\n        std::array<uint32_t, 16> table{};\n        for\
    \ (uint32_t i = 1; i <= table.size() && i < Modulus; ++i) {\n            table[i\
    \ - 1] = inverse_or_zero(i);\n        }\n        return table;\n    }();\n\n \
    \  public:\n    static constexpr uint32_t mod() {\n        return Modulus;\n \
    \   }\n\n    static constexpr ModInt raw(uint32_t v) noexcept {\n        ModInt\
    \ x;\n        x._v = v;\n        return x;\n    }\n\n    constexpr ModInt() noexcept\
    \ : _v(0) {}\n\n    template <modint_detail::IntegerInput Integer>\n    constexpr\
    \ ModInt(Integer v) noexcept : _v(modint_detail::normalize(v, Modulus)) {}\n\n\
    \    constexpr uint32_t val() const noexcept {\n        return _v;\n    }\n\n\
    \    constexpr ModInt& operator++() noexcept {\n        _v++;\n        if (_v\
    \ == Modulus) _v = 0;\n        return *this;\n    }\n\n    constexpr ModInt& operator--()\
    \ noexcept {\n        if (_v == 0) _v = Modulus;\n        _v--;\n        return\
    \ *this;\n    }\n\n    constexpr ModInt operator++(int) noexcept {\n        ModInt\
    \ res = *this;\n        ++*this;\n        return res;\n    }\n\n    constexpr\
    \ ModInt operator--(int) noexcept {\n        ModInt res = *this;\n        --*this;\n\
    \        return res;\n    }\n\n    constexpr ModInt& operator+=(const ModInt&\
    \ rhs) noexcept {\n        if constexpr (Modulus <= (uint32_t(1) << 31)) {\n \
    \           _v += rhs._v;\n            if (_v >= Modulus) _v -= Modulus;\n   \
    \     } else {\n            const uint64_t sum = uint64_t(_v) + rhs._v;\n    \
    \        _v = static_cast<uint32_t>(sum >= Modulus ? sum - Modulus : sum);\n \
    \       }\n        return *this;\n    }\n\n    constexpr ModInt& operator-=(const\
    \ ModInt& rhs) noexcept {\n        const bool borrow = _v < rhs._v;\n        _v\
    \ -= rhs._v;\n        if (borrow) _v += Modulus;\n        return *this;\n    }\n\
    \n    constexpr ModInt& operator*=(const ModInt& rhs) noexcept {\n        uint64_t\
    \ z = _v;\n        z *= rhs._v;\n        _v = static_cast<uint32_t>(z % Modulus);\n\
    \        return *this;\n    }\n\n    constexpr ModInt& operator/=(const ModInt&\
    \ rhs) noexcept {\n        return *this *= rhs.inv();\n    }\n\n    constexpr\
    \ ModInt operator-() const noexcept {\n        return raw(_v == 0 ? 0 : Modulus\
    \ - _v);\n    }\n\n    constexpr ModInt operator+(const ModInt& rhs) const noexcept\
    \ {\n        return ModInt(*this) += rhs;\n    }\n    constexpr ModInt operator-(const\
    \ ModInt& rhs) const noexcept {\n        return ModInt(*this) -= rhs;\n    }\n\
    \    constexpr ModInt operator*(const ModInt& rhs) const noexcept {\n        return\
    \ ModInt(*this) *= rhs;\n    }\n    constexpr ModInt operator/(const ModInt& rhs)\
    \ const noexcept {\n        return ModInt(*this) /= rhs;\n    }\n\n    constexpr\
    \ bool operator==(const ModInt& rhs) const noexcept {\n        return _v == rhs._v;\n\
    \    }\n    constexpr bool operator!=(const ModInt& rhs) const noexcept {\n  \
    \      return _v != rhs._v;\n    }\n\n    constexpr ModInt pow(long long n) const\
    \ noexcept {\n        ModInt res = raw(1 % Modulus);\n        ModInt x = n < 0\
    \ ? inv() : *this;\n        uint64_t exponent = n < 0 ? uint64_t(-(n + 1)) + 1\
    \ : uint64_t(n);\n        while (exponent > 0) {\n            if (exponent & 1)\
    \ res *= x;\n            x *= x;\n            exponent >>= 1;\n        }\n   \
    \     return res;\n    }\n\n    constexpr ModInt inv() const noexcept {\n    \
    \    const uint32_t index = _v - 1;\n        const uint32_t result = index < small_inverses.size()\n\
    \            ? small_inverses[index]\n            : inverse_or_zero(_v);\n   \
    \     assert(result != 0 || Modulus == 1);\n        return raw(result);\n    }\n\
    \n    friend std::ostream& operator<<(std::ostream& os, const ModInt& rhs) {\n\
    \        return os << rhs._v;\n    }\n\n    friend std::istream& operator>>(std::istream&\
    \ is, ModInt& rhs) {\n        long long v;\n        is >> v;\n        rhs = ModInt(v);\n\
    \        return is;\n    }\n};\n\nusing modint998244353 = ModInt<998244353>;\n\
    using modint1000000007 = ModInt<1000000007>;\n\ntemplate <int Id = 0>\nstruct\
    \ DynamicModInt {\n   private:\n    uint32_t _v;\n    inline static uint32_t _mod\
    \ = 1;\n\n   public:\n    static uint32_t mod() noexcept {\n        return _mod;\n\
    \    }\n\n    static void set_mod(uint32_t modulus) noexcept {\n        assert(modulus\
    \ > 0);\n        assert(modulus <= uint32_t(1) << 31);\n        _mod = modulus;\n\
    \    }\n\n    static DynamicModInt raw(uint32_t v) noexcept {\n        assert(v\
    \ < _mod);\n        DynamicModInt x;\n        x._v = v;\n        return x;\n \
    \   }\n\n    DynamicModInt() noexcept : _v(0) {}\n\n    template <modint_detail::IntegerInput\
    \ Integer>\n    DynamicModInt(Integer v) noexcept : _v(modint_detail::normalize(v,\
    \ _mod)) {}\n\n    uint32_t val() const noexcept {\n        return _v;\n    }\n\
    \n    DynamicModInt& operator++() noexcept {\n        _v++;\n        if (_v ==\
    \ _mod) _v = 0;\n        return *this;\n    }\n\n    DynamicModInt& operator--()\
    \ noexcept {\n        if (_v == 0) _v = _mod;\n        _v--;\n        return *this;\n\
    \    }\n\n    DynamicModInt operator++(int) noexcept {\n        DynamicModInt\
    \ result = *this;\n        ++*this;\n        return result;\n    }\n\n    DynamicModInt\
    \ operator--(int) noexcept {\n        DynamicModInt result = *this;\n        --*this;\n\
    \        return result;\n    }\n\n    DynamicModInt& operator+=(const DynamicModInt&\
    \ rhs) noexcept {\n        _v += rhs._v;\n        if (_v >= _mod) _v -= _mod;\n\
    \        return *this;\n    }\n\n    DynamicModInt& operator-=(const DynamicModInt&\
    \ rhs) noexcept {\n        _v -= rhs._v;\n        if (_v >= _mod) _v += _mod;\n\
    \        return *this;\n    }\n\n    DynamicModInt& operator*=(const DynamicModInt&\
    \ rhs) noexcept {\n        _v = static_cast<uint32_t>(uint64_t(_v) * rhs._v %\
    \ _mod);\n        return *this;\n    }\n\n    DynamicModInt& operator/=(const\
    \ DynamicModInt& rhs) noexcept {\n        return *this *= rhs.inv();\n    }\n\n\
    \    DynamicModInt operator-() const noexcept {\n        return raw(_v == 0 ?\
    \ 0 : _mod - _v);\n    }\n\n    DynamicModInt operator+(const DynamicModInt& rhs)\
    \ const noexcept {\n        return DynamicModInt(*this) += rhs;\n    }\n\n   \
    \ DynamicModInt operator-(const DynamicModInt& rhs) const noexcept {\n       \
    \ return DynamicModInt(*this) -= rhs;\n    }\n\n    DynamicModInt operator*(const\
    \ DynamicModInt& rhs) const noexcept {\n        return DynamicModInt(*this) *=\
    \ rhs;\n    }\n\n    DynamicModInt operator/(const DynamicModInt& rhs) const noexcept\
    \ {\n        return DynamicModInt(*this) /= rhs;\n    }\n\n    bool operator==(const\
    \ DynamicModInt& rhs) const noexcept {\n        return _v == rhs._v;\n    }\n\n\
    \    bool operator!=(const DynamicModInt& rhs) const noexcept {\n        return\
    \ _v != rhs._v;\n    }\n\n    DynamicModInt pow(long long exponent) const noexcept\
    \ {\n        DynamicModInt result = raw(1 % _mod);\n        DynamicModInt base\
    \ = exponent < 0 ? inv() : *this;\n        uint64_t magnitude =\n            exponent\
    \ < 0 ? uint64_t(-(exponent + 1)) + 1 : uint64_t(exponent);\n        while (magnitude\
    \ > 0) {\n            if (magnitude & 1) result *= base;\n            base *=\
    \ base;\n            magnitude >>= 1;\n        }\n        return result;\n   \
    \ }\n\n    DynamicModInt inv() const noexcept {\n        int64_t a = _v, b = _mod,\
    \ u = 1, v = 0;\n        while (b) {\n            int64_t quotient = a / b;\n\
    \            a -= quotient * b;\n            std::swap(a, b);\n            u -=\
    \ quotient * v;\n            std::swap(u, v);\n        }\n        assert(a ==\
    \ 1);\n        u %= _mod;\n        if (u < 0) u += _mod;\n        return raw(static_cast<uint32_t>(u));\n\
    \    }\n\n    friend std::ostream& operator<<(std::ostream& os, const DynamicModInt&\
    \ rhs) {\n        return os << rhs._v;\n    }\n\n    friend std::istream& operator>>(std::istream&\
    \ is, DynamicModInt& rhs) {\n        long long value;\n        is >> value;\n\
    \        rhs = DynamicModInt(value);\n        return is;\n    }\n};\n\n}  // namespace\
    \ math\n}  // namespace m1une\n\n\n#line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line\
    \ 6 \"utilities/fast_io.hpp\"\n#include <cerrno>\n#include <charconv>\n#line 9\
    \ \"utilities/fast_io.hpp\"\n#include <cstdio>\n#include <cstdlib>\n#line 12 \"\
    utilities/fast_io.hpp\"\n#include <cstring>\n#include <iterator>\n#include <string>\n\
    #include <sys/stat.h>\n#line 18 \"utilities/fast_io.hpp\"\n#include <unistd.h>\n\
    #line 20 \"utilities/fast_io.hpp\"\n\nnamespace m1une {\nnamespace utilities {\n\
    \nstruct FastOutput;\n\nnamespace internal {\n\n// Shared with the convenience\
    \ helpers in template.hpp.\ninline FastOutput* standard_output_instance = nullptr;\n\
    \n// Detect std::begin(x), std::end(x).\ntemplate <class T, class = void>\nstruct\
    \ is_range : std::false_type {};\n\ntemplate <class T>\nstruct is_range<T, std::void_t<\n\
    \    decltype(std::begin(std::declval<T&>())),\n    decltype(std::end(std::declval<T&>()))\n\
    >> : std::true_type {};\n\ntemplate <class T>\ninline constexpr bool is_range_v\
    \ = is_range<T>::value;\n\ntemplate <class T>\nusing range_reference_t = decltype(*std::begin(std::declval<T&>()));\n\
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
    \ m1une\n\n\n#line 14 \"verify/graph/incremental_scc.test.cpp\"\n\nnamespace {\n\
    \nusing Graph = m1une::graph::Graph<>;\n\nvoid validate(const Graph& graph, const\
    \ std::vector<std::pair<int, int>>& edges) {\n    const int n = graph.size();\n\
    \    const int m = graph.edge_count();\n    assert(int(edges.size()) == m);\n\
    \    const std::vector<int> actual = m1une::graph::incremental_scc(graph);\n \
    \   assert(int(actual.size()) == m);\n\n    std::vector<int> expected(m, m + 1);\n\
    \    m1une::ds::Dsu replay(n);\n    for (int time = 1; time <= m; time++) {\n\
    \        Graph prefix(n);\n        for (int edge_id = 0; edge_id < time; edge_id++)\
    \ {\n            if (!graph.is_edge_alive(edge_id)) continue;\n            prefix.add_directed_edge(\n\
    \                edges[edge_id].first,\n                edges[edge_id].second\n\
    \            );\n        }\n        const auto components =\n            m1une::graph::strongly_connected_components(prefix);\n\
    \        for (int edge_id = 0; edge_id < m; edge_id++) {\n            if (edge_id\
    \ >= time || !graph.is_edge_alive(edge_id)) continue;\n            if (expected[edge_id]\
    \ == m + 1 && components.same(\n                    edges[edge_id].first,\n  \
    \                  edges[edge_id].second\n                )) {\n             \
    \   expected[edge_id] = time;\n            }\n            if (actual[edge_id]\
    \ == time) {\n                replay.merge(edges[edge_id].first, edges[edge_id].second);\n\
    \            }\n        }\n        for (int first = 0; first < n; first++) {\n\
    \            for (int second = 0; second < n; second++) {\n                assert(replay.same(first,\
    \ second) ==\n                       components.same(first, second));\n      \
    \      }\n        }\n    }\n    assert(actual == expected);\n}\n\nvoid test_fixed()\
    \ {\n    Graph empty(3);\n    validate(empty, std::vector<std::pair<int, int>>());\n\
    \n    Graph graph(4);\n    std::vector<std::pair<int, int>> edges;\n    edges.emplace_back(0,\
    \ 1);\n    graph.add_directed_edge(0, 1);\n    edges.emplace_back(1, 2);\n   \
    \ graph.add_directed_edge(1, 2);\n    edges.emplace_back(2, 0);\n    graph.add_directed_edge(2,\
    \ 0);\n    edges.emplace_back(2, 3);\n    graph.add_directed_edge(2, 3);\n   \
    \ edges.emplace_back(3, 3);\n    graph.add_directed_edge(3, 3);\n    validate(graph,\
    \ edges);\n    const std::vector<int> time = m1une::graph::incremental_scc(graph);\n\
    \    assert(time[0] == 3);\n    assert(time[1] == 3);\n    assert(time[2] == 3);\n\
    \    assert(time[3] == 6);\n    assert(time[4] == 5);\n\n    graph.erase_edge(2);\n\
    \    validate(graph, edges);\n}\n\nvoid test_randomized() {\n    std::uint64_t\
    \ state = 20260718;\n    auto random = [&state]() {\n        state ^= state <<\
    \ 7;\n        state ^= state >> 9;\n        return state;\n    };\n\n    for (int\
    \ trial = 0; trial < 500; trial++) {\n        const int n = 1 + int(random() %\
    \ 8);\n        const int m = int(random() % 17);\n        Graph graph(n);\n  \
    \      std::vector<std::pair<int, int>> edges;\n        edges.reserve(m);\n  \
    \      for (int edge_id = 0; edge_id < m; edge_id++) {\n            const int\
    \ from = int(random() % n);\n            const int to = int(random() % n);\n \
    \           edges.emplace_back(from, to);\n            const int id = graph.add_directed_edge(from,\
    \ to);\n            if (random() % 7 == 0) graph.erase_edge(id);\n        }\n\
    \        validate(graph, edges);\n    }\n}\n\n}  // namespace\n\nint main() {\n\
    \    test_fixed();\n    test_randomized();\n\n    using Mint = m1une::math::modint998244353;\n\
    \    m1une::utilities::FastInput fast_input;\n    m1une::utilities::FastOutput\
    \ fast_output;\n    int vertex_count, edge_count;\n    fast_input >> vertex_count\
    \ >> edge_count;\n\n    std::vector<Mint> weight(vertex_count);\n    for (Mint&\
    \ value : weight) {\n        int input;\n        fast_input >> input;\n      \
    \  value = Mint(input);\n    }\n\n    Graph graph(vertex_count);\n    std::vector<std::pair<int,\
    \ int>> edges;\n    edges.reserve(edge_count);\n    for (int edge_id = 0; edge_id\
    \ < edge_count; edge_id++) {\n        int from, to;\n        fast_input >> from\
    \ >> to;\n        edges.emplace_back(from, to);\n        graph.add_directed_edge(from,\
    \ to);\n    }\n\n    const std::vector<int> merge_time =\n        m1une::graph::incremental_scc(graph);\n\
    \    std::vector<std::vector<int>> edges_by_time(edge_count + 1);\n    for (int\
    \ edge_id = 0; edge_id < edge_count; edge_id++) {\n        if (merge_time[edge_id]\
    \ <= edge_count) {\n            edges_by_time[merge_time[edge_id]].push_back(edge_id);\n\
    \        }\n    }\n\n    m1une::ds::Dsu components(vertex_count);\n    Mint answer\
    \ = 0;\n    for (int time = 1; time <= edge_count; time++) {\n        for (int\
    \ edge_id : edges_by_time[time]) {\n            const int first = components.leader(edges[edge_id].first);\n\
    \            const int second = components.leader(edges[edge_id].second);\n  \
    \          if (first == second) continue;\n            answer += weight[first]\
    \ * weight[second];\n            components.merge(first, second, [&](int leader,\
    \ int absorbed) {\n                weight[leader] += weight[absorbed];\n     \
    \       });\n        }\n        fast_output << answer.val() << '\\n';\n    }\n\
    }\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/incremental_scc\"\n\n#include\
    \ \"../../graph/incremental_scc.hpp\"\n\n#include <cassert>\n#include <cstdint>\n\
    #include <utility>\n#include <vector>\n\n#include \"../../ds/dsu/dsu.hpp\"\n#include\
    \ \"../../graph/scc.hpp\"\n#include \"../../math/modint.hpp\"\n#include \"../../utilities/fast_io.hpp\"\
    \n\nnamespace {\n\nusing Graph = m1une::graph::Graph<>;\n\nvoid validate(const\
    \ Graph& graph, const std::vector<std::pair<int, int>>& edges) {\n    const int\
    \ n = graph.size();\n    const int m = graph.edge_count();\n    assert(int(edges.size())\
    \ == m);\n    const std::vector<int> actual = m1une::graph::incremental_scc(graph);\n\
    \    assert(int(actual.size()) == m);\n\n    std::vector<int> expected(m, m +\
    \ 1);\n    m1une::ds::Dsu replay(n);\n    for (int time = 1; time <= m; time++)\
    \ {\n        Graph prefix(n);\n        for (int edge_id = 0; edge_id < time; edge_id++)\
    \ {\n            if (!graph.is_edge_alive(edge_id)) continue;\n            prefix.add_directed_edge(\n\
    \                edges[edge_id].first,\n                edges[edge_id].second\n\
    \            );\n        }\n        const auto components =\n            m1une::graph::strongly_connected_components(prefix);\n\
    \        for (int edge_id = 0; edge_id < m; edge_id++) {\n            if (edge_id\
    \ >= time || !graph.is_edge_alive(edge_id)) continue;\n            if (expected[edge_id]\
    \ == m + 1 && components.same(\n                    edges[edge_id].first,\n  \
    \                  edges[edge_id].second\n                )) {\n             \
    \   expected[edge_id] = time;\n            }\n            if (actual[edge_id]\
    \ == time) {\n                replay.merge(edges[edge_id].first, edges[edge_id].second);\n\
    \            }\n        }\n        for (int first = 0; first < n; first++) {\n\
    \            for (int second = 0; second < n; second++) {\n                assert(replay.same(first,\
    \ second) ==\n                       components.same(first, second));\n      \
    \      }\n        }\n    }\n    assert(actual == expected);\n}\n\nvoid test_fixed()\
    \ {\n    Graph empty(3);\n    validate(empty, std::vector<std::pair<int, int>>());\n\
    \n    Graph graph(4);\n    std::vector<std::pair<int, int>> edges;\n    edges.emplace_back(0,\
    \ 1);\n    graph.add_directed_edge(0, 1);\n    edges.emplace_back(1, 2);\n   \
    \ graph.add_directed_edge(1, 2);\n    edges.emplace_back(2, 0);\n    graph.add_directed_edge(2,\
    \ 0);\n    edges.emplace_back(2, 3);\n    graph.add_directed_edge(2, 3);\n   \
    \ edges.emplace_back(3, 3);\n    graph.add_directed_edge(3, 3);\n    validate(graph,\
    \ edges);\n    const std::vector<int> time = m1une::graph::incremental_scc(graph);\n\
    \    assert(time[0] == 3);\n    assert(time[1] == 3);\n    assert(time[2] == 3);\n\
    \    assert(time[3] == 6);\n    assert(time[4] == 5);\n\n    graph.erase_edge(2);\n\
    \    validate(graph, edges);\n}\n\nvoid test_randomized() {\n    std::uint64_t\
    \ state = 20260718;\n    auto random = [&state]() {\n        state ^= state <<\
    \ 7;\n        state ^= state >> 9;\n        return state;\n    };\n\n    for (int\
    \ trial = 0; trial < 500; trial++) {\n        const int n = 1 + int(random() %\
    \ 8);\n        const int m = int(random() % 17);\n        Graph graph(n);\n  \
    \      std::vector<std::pair<int, int>> edges;\n        edges.reserve(m);\n  \
    \      for (int edge_id = 0; edge_id < m; edge_id++) {\n            const int\
    \ from = int(random() % n);\n            const int to = int(random() % n);\n \
    \           edges.emplace_back(from, to);\n            const int id = graph.add_directed_edge(from,\
    \ to);\n            if (random() % 7 == 0) graph.erase_edge(id);\n        }\n\
    \        validate(graph, edges);\n    }\n}\n\n}  // namespace\n\nint main() {\n\
    \    test_fixed();\n    test_randomized();\n\n    using Mint = m1une::math::modint998244353;\n\
    \    m1une::utilities::FastInput fast_input;\n    m1une::utilities::FastOutput\
    \ fast_output;\n    int vertex_count, edge_count;\n    fast_input >> vertex_count\
    \ >> edge_count;\n\n    std::vector<Mint> weight(vertex_count);\n    for (Mint&\
    \ value : weight) {\n        int input;\n        fast_input >> input;\n      \
    \  value = Mint(input);\n    }\n\n    Graph graph(vertex_count);\n    std::vector<std::pair<int,\
    \ int>> edges;\n    edges.reserve(edge_count);\n    for (int edge_id = 0; edge_id\
    \ < edge_count; edge_id++) {\n        int from, to;\n        fast_input >> from\
    \ >> to;\n        edges.emplace_back(from, to);\n        graph.add_directed_edge(from,\
    \ to);\n    }\n\n    const std::vector<int> merge_time =\n        m1une::graph::incremental_scc(graph);\n\
    \    std::vector<std::vector<int>> edges_by_time(edge_count + 1);\n    for (int\
    \ edge_id = 0; edge_id < edge_count; edge_id++) {\n        if (merge_time[edge_id]\
    \ <= edge_count) {\n            edges_by_time[merge_time[edge_id]].push_back(edge_id);\n\
    \        }\n    }\n\n    m1une::ds::Dsu components(vertex_count);\n    Mint answer\
    \ = 0;\n    for (int time = 1; time <= edge_count; time++) {\n        for (int\
    \ edge_id : edges_by_time[time]) {\n            const int first = components.leader(edges[edge_id].first);\n\
    \            const int second = components.leader(edges[edge_id].second);\n  \
    \          if (first == second) continue;\n            answer += weight[first]\
    \ * weight[second];\n            components.merge(first, second, [&](int leader,\
    \ int absorbed) {\n                weight[leader] += weight[absorbed];\n     \
    \       });\n        }\n        fast_output << answer.val() << '\\n';\n    }\n\
    }\n"
  dependsOn:
  - graph/incremental_scc.hpp
  - graph/graph.hpp
  - ds/dsu/dsu.hpp
  - graph/scc.hpp
  - math/modint.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/graph/incremental_scc.test.cpp
  requiredBy: []
  timestamp: '2026-12-24 16:05:29+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/graph/incremental_scc.test.cpp
layout: document
redirect_from:
- /verify/verify/graph/incremental_scc.test.cpp
- /verify/verify/graph/incremental_scc.test.cpp.html
title: verify/graph/incremental_scc.test.cpp
---
