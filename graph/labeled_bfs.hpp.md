---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: graph/bfs.hpp
    title: BFS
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
    path: verify/graph/labeled_bfs.test.cpp
    title: verify/graph/labeled_bfs.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/range_edge_graph.test.cpp
    title: verify/graph/range_edge_graph.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"graph/labeled_bfs.hpp\"\n\n\n\n#include <algorithm>\n#include\
    \ <cassert>\n#include <utility>\n#include <vector>\n\n#line 1 \"graph/bfs.hpp\"\
    \n\n\n\n#line 6 \"graph/bfs.hpp\"\n#include <concepts>\n#include <functional>\n\
    #include <queue>\n#line 11 \"graph/bfs.hpp\"\n\n#line 1 \"graph/graph.hpp\"\n\n\
    \n\n#line 5 \"graph/graph.hpp\"\n#include <array>\n#line 7 \"graph/graph.hpp\"\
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
    \ namespace graph\n}  // namespace m1une\n\n\n#line 13 \"graph/bfs.hpp\"\n\nnamespace\
    \ m1une {\nnamespace graph {\n\nstruct BfsResult {\n    std::vector<int> dist;\n\
    \    std::vector<int> parent;\n    std::vector<int> parent_edge;\n\n    bool reachable(int\
    \ v) const {\n        assert(0 <= v && v < int(dist.size()));\n        return\
    \ dist[v] != -1;\n    }\n\n    std::vector<int> path(int t) const {\n        assert(reachable(t));\n\
    \        std::vector<int> result;\n        for (int v = t; v != -1; v = parent[v])\
    \ result.push_back(v);\n        std::reverse(result.begin(), result.end());\n\
    \        return result;\n    }\n};\n\nnamespace bfs_detail {\n\ntemplate <class\
    \ Callback>\nconcept BfsCallback =\n    std::invocable<Callback&, int, int> ||\n\
    \    std::invocable<Callback&, int>;\n\ntemplate <BfsCallback Callback>\nvoid\
    \ invoke_callback(Callback& callback, int vertex, int parent) {\n    if constexpr\
    \ (std::invocable<Callback&, int, int>) {\n        std::invoke(callback, vertex,\
    \ parent);\n    } else {\n        std::invoke(callback, vertex);\n    }\n}\n\n\
    template <class T, class Callback>\nBfsResult run_bfs(\n    const Graph<T>& g,\n\
    \    const std::vector<int>& sources,\n    Callback& callback\n) {\n    int n\
    \ = g.size();\n    BfsResult result;\n    result.dist.assign(n, -1);\n    result.parent.assign(n,\
    \ -1);\n    result.parent_edge.assign(n, -1);\n\n    std::queue<int> que;\n  \
    \  for (int s : sources) {\n        assert(0 <= s && s < n);\n        if (result.dist[s]\
    \ != -1) continue;\n        result.dist[s] = 0;\n        invoke_callback(callback,\
    \ s, -1);\n        que.push(s);\n    }\n\n    while (!que.empty()) {\n       \
    \ int v = que.front();\n        que.pop();\n        for (const auto& e : g[v])\
    \ {\n            if (!e.alive) continue;\n            if (result.dist[e.to] !=\
    \ -1) continue;\n            result.dist[e.to] = result.dist[v] + 1;\n       \
    \     result.parent[e.to] = v;\n            result.parent_edge[e.to] = e.id;\n\
    \            invoke_callback(callback, e.to, v);\n            que.push(e.to);\n\
    \        }\n    }\n\n    return result;\n}\n\n}  // namespace bfs_detail\n\ntemplate\
    \ <class T>\nBfsResult bfs(const Graph<T>& g, const std::vector<int>& sources)\
    \ {\n    auto callback = [](int) {};\n    return bfs_detail::run_bfs(g, sources,\
    \ callback);\n}\n\ntemplate <class T>\nBfsResult bfs(const Graph<T>& g, int s)\
    \ {\n    return bfs(g, std::vector<int>{s});\n}\n\ntemplate <class T, class Callback>\n\
    requires bfs_detail::BfsCallback<Callback>\nBfsResult bfs(\n    const Graph<T>&\
    \ g,\n    const std::vector<int>& sources,\n    Callback&& callback\n) {\n   \
    \ return bfs_detail::run_bfs(g, sources, callback);\n}\n\ntemplate <class T, class\
    \ Callback>\nrequires bfs_detail::BfsCallback<Callback>\nBfsResult bfs(const Graph<T>&\
    \ g, int source, Callback&& callback) {\n    return bfs(\n        g,\n       \
    \ std::vector<int>{source},\n        std::forward<Callback>(callback)\n    );\n\
    }\n\n}  // namespace graph\n}  // namespace m1une\n\n\n#line 10 \"graph/labeled_bfs.hpp\"\
    \n\nnamespace m1une::graph {\n\ntemplate <class T>\nstruct LexicographicBfsResult\
    \ : BfsResult {\n    std::vector<int> order, rank;\n    std::vector<T> last_label;\n\
    };\n\ntemplate <class T>\nLexicographicBfsResult<T> lexicographic_bfs(const Graph<T>&\
    \ g, int s) {\n    const int n = g.size();\n    assert(0 <= s && s < n);\n   \
    \ LexicographicBfsResult<T> res;\n    res.dist.assign(n, -1);\n    res.parent.assign(n,\
    \ -1);\n    res.parent_edge.assign(n, -1);\n    res.last_label.resize(n);\n  \
    \  res.rank.assign(n, -1);\n    res.dist[s] = res.rank[s] = 0;\n    auto& order\
    \ = res.order;\n    order.reserve(n);\n    order.push_back(s);\n    auto less\
    \ = [&](int a, const T& x, int b, const T& y) {\n        if (res.rank[a] != res.rank[b])\
    \ return res.rank[a] < res.rank[b];\n        return x < y;\n    };\n    auto before\
    \ = [&](int a, int b) {\n        return less(res.parent[a], res.last_label[a],\
    \ res.parent[b], res.last_label[b]);\n    };\n    for (int l = 0, r = 1; l < r;)\
    \ {\n        // Finish choosing the whole next layer before assigning any new\
    \ ranks.\n        for (int i = l; i < r; ++i) {\n            int u = order[i];\n\
    \            for (const auto& e : g[u]) {\n                int v = e.to;\n   \
    \             if (!e.alive || res.dist[v] != -1) continue;\n                if\
    \ (res.parent[v] == -1) order.push_back(v);\n                else if (!less(u,\
    \ e.cost, res.parent[v], res.last_label[v])) continue;\n                res.parent[v]\
    \ = u;\n                res.parent_edge[v] = e.id;\n                res.last_label[v]\
    \ = e.cost;\n            }\n        }\n        l = r;\n        r = int(order.size());\n\
    \        std::sort(order.begin() + l, order.end(), before);\n        int rank\
    \ = 0;\n        for (int i = l; i < r; ++i) {\n            int v = order[i];\n\
    \            if (i != l && before(order[i - 1], v)) ++rank;\n            res.dist[v]\
    \ = res.dist[res.parent[v]] + 1;\n            res.rank[v] = rank;\n        }\n\
    \    }\n    return res;\n}\n\nstruct AlternatingColorBfsResult {\n    std::vector<int>\
    \ dist;\n    // States 2*v and 2*v+1 are arrivals with different last colors.\n\
    \    std::vector<int> parent_state, parent_edge;\n\n    bool reachable(int v)\
    \ const {\n        assert(0 <= v && v < int(dist.size()));\n        return dist[v]\
    \ != -1;\n    }\n\n    std::vector<int> path(int v) const {\n        assert(reachable(v));\n\
    \        std::vector<int> result;\n        for (int i = 2 * v; i != -1; i = parent_state[i])\
    \ result.push_back(i / 2);\n        std::reverse(result.begin(), result.end());\n\
    \        return result;\n    }\n\n    std::vector<int> edge_path(int v) const\
    \ {\n        assert(reachable(v));\n        std::vector<int> result;\n       \
    \ for (int i = 2 * v; parent_state[i] != -1; i = parent_state[i]) {\n        \
    \    result.push_back(parent_edge[i]);\n        }\n        std::reverse(result.begin(),\
    \ result.end());\n        return result;\n    }\n};\n\nnamespace bfs_detail {\n\
    \ntemplate <bool Restore, class T>\nAlternatingColorBfsResult alternating(const\
    \ Graph<T>& g, int s) {\n    const int n = g.size();\n    assert(0 <= s && s <\
    \ n);\n    AlternatingColorBfsResult res;\n    res.dist.assign(n, -1);\n    if\
    \ constexpr (Restore) {\n        res.parent_state.assign(2 * n, -1);\n       \
    \ res.parent_edge.assign(2 * n, -1);\n    }\n    std::vector<const T*> first(n);\n\
    \    std::vector<char> second(n);\n    std::vector<int> queue = {2 * s};\n   \
    \ res.dist[s] = 0;\n    for (int i = 0, d = 0; i < int(queue.size()); ++d) {\n\
    \        int end = int(queue.size());\n        while (i < end) {\n           \
    \ int state = queue[i++], u = state / 2;\n            for (const auto& e : g[u])\
    \ {\n                int v = e.to;\n                if (!e.alive || v == s ||\
    \ second[v]) continue;\n                // Only edges blocked on the first visit\
    \ need a second visit.\n                if (u != s && (e.cost == *first[u]) !=\
    \ bool(state & 1)) continue;\n                if (!first[v]) {\n             \
    \       first[v] = &e.cost;\n                    res.dist[v] = d + 1;\n      \
    \          } else {\n                    if (e.cost == *first[v]) continue;\n\
    \                    second[v] = true;\n                }\n                int\
    \ to = 2 * v + second[v];\n                queue.push_back(to);\n            \
    \    if constexpr (Restore) {\n                    res.parent_state[to] = state;\n\
    \                    res.parent_edge[to] = e.id;\n                }\n        \
    \    }\n        }\n    }\n    return res;\n}\n\n}  // namespace bfs_detail\n\n\
    template <class T>\nAlternatingColorBfsResult alternating_color_bfs(const Graph<T>&\
    \ g, int s) {\n    return bfs_detail::alternating<true>(g, s);\n}\n\ntemplate\
    \ <class T>\nstd::vector<int> alternating_color_distances(const Graph<T>& g, int\
    \ s) {\n    return bfs_detail::alternating<false>(g, s).dist;\n}\n\n}  // namespace\
    \ m1une::graph\n\n\n"
  code: "#ifndef M1UNE_GRAPH_LABELED_BFS_HPP\n#define M1UNE_GRAPH_LABELED_BFS_HPP\
    \ 1\n\n#include <algorithm>\n#include <cassert>\n#include <utility>\n#include\
    \ <vector>\n\n#include \"bfs.hpp\"\n\nnamespace m1une::graph {\n\ntemplate <class\
    \ T>\nstruct LexicographicBfsResult : BfsResult {\n    std::vector<int> order,\
    \ rank;\n    std::vector<T> last_label;\n};\n\ntemplate <class T>\nLexicographicBfsResult<T>\
    \ lexicographic_bfs(const Graph<T>& g, int s) {\n    const int n = g.size();\n\
    \    assert(0 <= s && s < n);\n    LexicographicBfsResult<T> res;\n    res.dist.assign(n,\
    \ -1);\n    res.parent.assign(n, -1);\n    res.parent_edge.assign(n, -1);\n  \
    \  res.last_label.resize(n);\n    res.rank.assign(n, -1);\n    res.dist[s] = res.rank[s]\
    \ = 0;\n    auto& order = res.order;\n    order.reserve(n);\n    order.push_back(s);\n\
    \    auto less = [&](int a, const T& x, int b, const T& y) {\n        if (res.rank[a]\
    \ != res.rank[b]) return res.rank[a] < res.rank[b];\n        return x < y;\n \
    \   };\n    auto before = [&](int a, int b) {\n        return less(res.parent[a],\
    \ res.last_label[a], res.parent[b], res.last_label[b]);\n    };\n    for (int\
    \ l = 0, r = 1; l < r;) {\n        // Finish choosing the whole next layer before\
    \ assigning any new ranks.\n        for (int i = l; i < r; ++i) {\n          \
    \  int u = order[i];\n            for (const auto& e : g[u]) {\n             \
    \   int v = e.to;\n                if (!e.alive || res.dist[v] != -1) continue;\n\
    \                if (res.parent[v] == -1) order.push_back(v);\n              \
    \  else if (!less(u, e.cost, res.parent[v], res.last_label[v])) continue;\n  \
    \              res.parent[v] = u;\n                res.parent_edge[v] = e.id;\n\
    \                res.last_label[v] = e.cost;\n            }\n        }\n     \
    \   l = r;\n        r = int(order.size());\n        std::sort(order.begin() +\
    \ l, order.end(), before);\n        int rank = 0;\n        for (int i = l; i <\
    \ r; ++i) {\n            int v = order[i];\n            if (i != l && before(order[i\
    \ - 1], v)) ++rank;\n            res.dist[v] = res.dist[res.parent[v]] + 1;\n\
    \            res.rank[v] = rank;\n        }\n    }\n    return res;\n}\n\nstruct\
    \ AlternatingColorBfsResult {\n    std::vector<int> dist;\n    // States 2*v and\
    \ 2*v+1 are arrivals with different last colors.\n    std::vector<int> parent_state,\
    \ parent_edge;\n\n    bool reachable(int v) const {\n        assert(0 <= v &&\
    \ v < int(dist.size()));\n        return dist[v] != -1;\n    }\n\n    std::vector<int>\
    \ path(int v) const {\n        assert(reachable(v));\n        std::vector<int>\
    \ result;\n        for (int i = 2 * v; i != -1; i = parent_state[i]) result.push_back(i\
    \ / 2);\n        std::reverse(result.begin(), result.end());\n        return result;\n\
    \    }\n\n    std::vector<int> edge_path(int v) const {\n        assert(reachable(v));\n\
    \        std::vector<int> result;\n        for (int i = 2 * v; parent_state[i]\
    \ != -1; i = parent_state[i]) {\n            result.push_back(parent_edge[i]);\n\
    \        }\n        std::reverse(result.begin(), result.end());\n        return\
    \ result;\n    }\n};\n\nnamespace bfs_detail {\n\ntemplate <bool Restore, class\
    \ T>\nAlternatingColorBfsResult alternating(const Graph<T>& g, int s) {\n    const\
    \ int n = g.size();\n    assert(0 <= s && s < n);\n    AlternatingColorBfsResult\
    \ res;\n    res.dist.assign(n, -1);\n    if constexpr (Restore) {\n        res.parent_state.assign(2\
    \ * n, -1);\n        res.parent_edge.assign(2 * n, -1);\n    }\n    std::vector<const\
    \ T*> first(n);\n    std::vector<char> second(n);\n    std::vector<int> queue\
    \ = {2 * s};\n    res.dist[s] = 0;\n    for (int i = 0, d = 0; i < int(queue.size());\
    \ ++d) {\n        int end = int(queue.size());\n        while (i < end) {\n  \
    \          int state = queue[i++], u = state / 2;\n            for (const auto&\
    \ e : g[u]) {\n                int v = e.to;\n                if (!e.alive ||\
    \ v == s || second[v]) continue;\n                // Only edges blocked on the\
    \ first visit need a second visit.\n                if (u != s && (e.cost == *first[u])\
    \ != bool(state & 1)) continue;\n                if (!first[v]) {\n          \
    \          first[v] = &e.cost;\n                    res.dist[v] = d + 1;\n   \
    \             } else {\n                    if (e.cost == *first[v]) continue;\n\
    \                    second[v] = true;\n                }\n                int\
    \ to = 2 * v + second[v];\n                queue.push_back(to);\n            \
    \    if constexpr (Restore) {\n                    res.parent_state[to] = state;\n\
    \                    res.parent_edge[to] = e.id;\n                }\n        \
    \    }\n        }\n    }\n    return res;\n}\n\n}  // namespace bfs_detail\n\n\
    template <class T>\nAlternatingColorBfsResult alternating_color_bfs(const Graph<T>&\
    \ g, int s) {\n    return bfs_detail::alternating<true>(g, s);\n}\n\ntemplate\
    \ <class T>\nstd::vector<int> alternating_color_distances(const Graph<T>& g, int\
    \ s) {\n    return bfs_detail::alternating<false>(g, s).dist;\n}\n\n}  // namespace\
    \ m1une::graph\n\n#endif  // M1UNE_GRAPH_LABELED_BFS_HPP\n"
  dependsOn:
  - graph/bfs.hpp
  - graph/graph.hpp
  isVerificationFile: false
  path: graph/labeled_bfs.hpp
  requiredBy:
  - graph/directed.hpp
  - graph/undirected.hpp
  - graph/all.hpp
  - graph/shortest_path.hpp
  timestamp: '2026-12-24 15:15:53+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/labeled_bfs.test.cpp
  - verify/graph/graph_algorithms.test.cpp
documentation_of: graph/labeled_bfs.hpp
layout: document
title: Labeled BFS
---

## Overview

Use edge costs as labels on directed or undirected graphs. Each active edge takes one step. Both searches start at `s`, use `dist[v] == -1` for unreachable vertices and ignore disabled edges.

`lexicographic_bfs` minimizes the number of edges, breaking ties by the full sequence of labels. `T` must be default constructible, copyable and strictly weakly ordered by `<`. `order` lists reached vertices by distance and then by label sequence. Within a layer, `rank[v]` is a dense zero-based rank, equal for equal sequences. Read `parent[v]`, `parent_edge[v]` and `last_label[v]` for reached vertices other than the source.

`alternating_color_bfs` forbids equal consecutive labels (`T` needs equality). A shortest walk can repeat vertices. Each vertex needs just two arrivals with different final colors since the second can take every edge blocked on the first visit. The distances-only version omits predecessor storage. All versions use $O(N)$ auxiliary space. In the restoration result, state
`2*v` is the first arrival and `2*v+1` is the alternative. Index `parent_state`
and `parent_edge` by state. The path helpers return the first arrival's walk
of length $d_v$ without requiring state arithmetic.

## Methods

| Signature | Behavior | Time |
| --- | --- | --- |
| `LexicographicBfsResult<T> lexicographic_bfs(const Graph<T>& g, int s)` | Rank paths layer by layer. | $O(M+N\log(N+1))$ |
| `AlternatingColorBfsResult alternating_color_bfs(const Graph<T>& g, int s)` | Find shortest valid walks with restoration. | $O(N+M)$ |
| `std::vector<int> alternating_color_distances(const Graph<T>& g, int s)` | Return only the minimum hop counts. | $O(N+M)$ |
| `bool reachable(int v) const` | Both results. Test reachability. | $O(1)$ |
| `std::vector<int> path(int v) const` | Both results. Return vertices to a reachable target, including endpoints. | $O(1+d_v)$ |
| `std::vector<int> edge_path(int v) const` | Alternating colors only. Return edge IDs to a reachable target. | $O(1+d_v)$ |

## Example

<!-- verify-run -->
```cpp
#include "graph/labeled_bfs.hpp"
#include <cassert>
int main() {
    using namespace m1une::graph;
    Graph<> g(4);
    g.add_directed_edge(0, 1, 1);
    g.add_directed_edge(0, 2, 2);
    g.add_directed_edge(1, 3, 1);
    g.add_directed_edge(2, 3, 1);
    auto a = lexicographic_bfs(g, 0);
    std::vector<int> value(4);
    for (int v : a.order) {
        if (v != 0) value[v] = value[a.parent[v]] * 10 + a.last_label[v];
    }
    assert(value[3] == 11);
    auto b = alternating_color_bfs(g, 0);
    assert(b.path(3) == std::vector<int>({0, 2, 3}));
}
```
