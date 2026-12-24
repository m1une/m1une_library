---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: graph/bfs.hpp
    title: BFS
  - icon: ':heavy_check_mark:'
    path: graph/graph.hpp
    title: Graph
  - icon: ':heavy_check_mark:'
    path: graph/grid.hpp
    title: Grid
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://onlinejudge.u-aizu.ac.jp/problems/0558
    links:
    - https://onlinejudge.u-aizu.ac.jp/problems/0558
  bundledCode: "#line 1 \"verify/graph/grid_bfs.test.cpp\"\n#define PROBLEM \"https://onlinejudge.u-aizu.ac.jp/problems/0558\"\
    \n\n#line 1 \"graph/bfs.hpp\"\n\n\n\n#include <algorithm>\n#include <cassert>\n\
    #include <concepts>\n#include <functional>\n#include <queue>\n#include <utility>\n\
    #include <vector>\n\n#line 1 \"graph/graph.hpp\"\n\n\n\n#line 5 \"graph/graph.hpp\"\
    \n#include <array>\n#line 7 \"graph/graph.hpp\"\n#include <limits>\n#line 10 \"\
    graph/graph.hpp\"\n\nnamespace m1une {\nnamespace graph {\n\ntemplate <class T\
    \ = int>\nstruct Edge {\n    using cost_type = T;\n\n    int from;\n    int to;\n\
    \    T cost;\n    int id;\n    bool alive;\n\n    Edge() : from(-1), to(-1), cost(T()),\
    \ id(-1), alive(true) {}\n    Edge(int from_, int to_, T cost_ = T(1), int id_\
    \ = -1, bool alive_ = true)\n        : from(from_), to(to_), cost(cost_), id(id_),\
    \ alive(alive_) {}\n\n    int other(int v) const {\n        assert(v == from ||\
    \ v == to);\n        return from ^ to ^ v;\n    }\n};\n\ntemplate <class T = int>\n\
    struct Graph {\n    using edge_type = Edge<T>;\n    using cost_type = T;\n\n \
    \  private:\n    struct EdgePositions {\n        std::array<std::pair<int, int>,\
    \ 2> value{};\n        int size = 0;\n\n        void push_back(std::pair<int,\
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
    }\n\n}  // namespace graph\n}  // namespace m1une\n\n\n#line 1 \"graph/grid.hpp\"\
    \n\n\n\n#line 9 \"graph/grid.hpp\"\n\n#line 11 \"graph/grid.hpp\"\n\nnamespace\
    \ m1une {\nnamespace graph {\n\nstruct Grid {\n   private:\n    int _h;\n    int\
    \ _w;\n\n    template <bool Eight, class Passable>\n    std::vector<int> distances(const\
    \ std::vector<int>& sources, Passable& passable,\n                           \
    \    int max_distance) const {\n        assert(max_distance >= 0);\n        std::vector<int>\
    \ dist(size(), -1), queue;\n        auto visit = [&](int i, int j, int d) {\n\
    \            int v = id(i, j);\n            if (dist[v] != -1 || !passable(i,\
    \ j)) return;\n            dist[v] = d;\n            if (d < max_distance) queue.push_back(v);\n\
    \        };\n        for (int s : sources) {\n            auto [i, j] = pos(s);\n\
    \            visit(i, j, 0);\n        }\n        for (int head = 0; head < int(queue.size());\
    \ ++head) {\n            int v = queue[head];\n            auto [i, j] = pos(v);\n\
    \            auto step = [&](int r, int c) { visit(r, c, dist[v] + 1); };\n  \
    \          if constexpr (Eight) for_each_adj8(i, j, step);\n            else for_each_adj4(i,\
    \ j, step);\n        }\n        return dist;\n    }\n\n   public:\n    static\
    \ constexpr std::array<int, 4> di4 = {-1, 0, 1, 0};\n    static constexpr std::array<int,\
    \ 4> dj4 = {0, 1, 0, -1};\n    static constexpr std::array<int, 8> di8 = {-1,\
    \ -1, -1, 0, 0, 1, 1, 1};\n    static constexpr std::array<int, 8> dj8 = {-1,\
    \ 0, 1, -1, 1, -1, 0, 1};\n\n    Grid() : _h(0), _w(0) {}\n    Grid(int h, int\
    \ w) : _h(h), _w(w) {\n        assert(0 <= h);\n        assert(0 <= w);\n    \
    \    assert(1LL * h * w <= std::numeric_limits<int>::max());\n    }\n\n    int\
    \ height() const {\n        return _h;\n    }\n\n    int width() const {\n   \
    \     return _w;\n    }\n\n    int size() const {\n        return _h * _w;\n \
    \   }\n\n    bool empty() const {\n        return size() == 0;\n    }\n\n    bool\
    \ inside(int i, int j) const {\n        return 0 <= i && i < _h && 0 <= j && j\
    \ < _w;\n    }\n\n    int id(int i, int j) const {\n        assert(inside(i, j));\n\
    \        return i * _w + j;\n    }\n\n    std::pair<int, int> pos(int v) const\
    \ {\n        assert(0 <= v && v < size());\n        return {v / _w, v % _w};\n\
    \    }\n\n    template <class F>\n    void for_each_adj4(int i, int j, F&& f)\
    \ const {\n        assert(inside(i, j));\n        for (int k = 0; k < 4; k++)\
    \ {\n            int ni = i + di4[k], nj = j + dj4[k];\n            if (inside(ni,\
    \ nj)) f(ni, nj);\n        }\n    }\n\n    template <class F>\n    void for_each_adj4_id(int\
    \ v, F&& f) const {\n        auto [i, j] = pos(v);\n        for_each_adj4(i, j,\
    \ [&](int ni, int nj) { f(id(ni, nj)); });\n    }\n\n    std::vector<std::pair<int,\
    \ int>> adj4(int i, int j) const {\n        std::vector<std::pair<int, int>> result;\n\
    \        result.reserve(4);\n        for_each_adj4(i, j, [&](int ni, int nj) {\
    \ result.emplace_back(ni, nj); });\n        return result;\n    }\n\n    template\
    \ <class F>\n    void for_each_adj8(int i, int j, F&& f) const {\n        assert(inside(i,\
    \ j));\n        for (int k = 0; k < 8; k++) {\n            int ni = i + di8[k],\
    \ nj = j + dj8[k];\n            if (inside(ni, nj)) f(ni, nj);\n        }\n  \
    \  }\n\n    template <class F>\n    void for_each_adj8_id(int v, F&& f) const\
    \ {\n        auto [i, j] = pos(v);\n        for_each_adj8(i, j, [&](int ni, int\
    \ nj) { f(id(ni, nj)); });\n    }\n\n    std::vector<std::pair<int, int>> adj8(int\
    \ i, int j) const {\n        std::vector<std::pair<int, int>> result;\n      \
    \  result.reserve(8);\n        for_each_adj8(i, j, [&](int ni, int nj) { result.emplace_back(ni,\
    \ nj); });\n        return result;\n    }\n\n    std::vector<int> adj4_ids(int\
    \ v) const {\n        std::vector<int> result;\n        result.reserve(4);\n \
    \       for_each_adj4_id(v, [&](int to) { result.push_back(to); });\n        return\
    \ result;\n    }\n\n    std::vector<int> adj8_ids(int v) const {\n        std::vector<int>\
    \ result;\n        result.reserve(8);\n        for_each_adj8_id(v, [&](int to)\
    \ { result.push_back(to); });\n        return result;\n    }\n\n    // Results\
    \ are indexed by cell id. Blocked, unreachable and out-of-range\n    // cells\
    \ all have distance -1. No graph edges are materialized.\n    template <class\
    \ Passable>\n    std::vector<int> bfs4(const std::vector<int>& sources, Passable\
    \ passable,\n                          int max_distance = std::numeric_limits<int>::max())\
    \ const {\n        return distances<false>(sources, passable, max_distance);\n\
    \    }\n\n    template <class Passable>\n    std::vector<int> bfs8(const std::vector<int>&\
    \ sources, Passable passable,\n                          int max_distance = std::numeric_limits<int>::max())\
    \ const {\n        return distances<true>(sources, passable, max_distance);\n\
    \    }\n\n    Graph<int> graph4() const {\n        return graph4([](int, int)\
    \ { return true; });\n    }\n\n    Graph<int> graph8() const {\n        return\
    \ graph8([](int, int) { return true; });\n    }\n\n    template <class Passable>\n\
    \    Graph<int> graph4(Passable passable) const {\n        Graph<int> g(size());\n\
    \        for (int i = 0; i < _h; i++) {\n            for (int j = 0; j < _w; j++)\
    \ {\n                if (!passable(i, j)) continue;\n                int v = id(i,\
    \ j);\n                for_each_adj4(i, j, [&](int ni, int nj) {\n           \
    \         if (!passable(ni, nj)) return;\n                    int to = id(ni,\
    \ nj);\n                    if (v < to) g.add_edge(v, to);\n                });\n\
    \            }\n        }\n        return g;\n    }\n\n    template <class Passable>\n\
    \    Graph<int> graph8(Passable passable) const {\n        Graph<int> g(size());\n\
    \        for (int i = 0; i < _h; i++) {\n            for (int j = 0; j < _w; j++)\
    \ {\n                if (!passable(i, j)) continue;\n                int v = id(i,\
    \ j);\n                for_each_adj8(i, j, [&](int ni, int nj) {\n           \
    \         if (!passable(ni, nj)) return;\n                    int to = id(ni,\
    \ nj);\n                    if (v < to) g.add_edge(v, to);\n                });\n\
    \            }\n        }\n        return g;\n    }\n};\n\n}  // namespace graph\n\
    }  // namespace m1une\n\n\n#line 5 \"verify/graph/grid_bfs.test.cpp\"\n\n#line\
    \ 7 \"verify/graph/grid_bfs.test.cpp\"\n#include <iostream>\n#include <random>\n\
    #include <string>\n#line 11 \"verify/graph/grid_bfs.test.cpp\"\n\nusing m1une::graph::Grid;\n\
    \nvoid check_grid() {\n    std::mt19937 rng(472);\n    auto open = [](int, int)\
    \ { return true; };\n    assert(Grid(0, 3).bfs4({}, open).empty());\n    for (int\
    \ t = 0; t < 200; ++t) {\n        Grid g(1 + rng() % 9, 1 + rng() % 8);\n    \
    \    std::vector<int> cells(g.size());\n        for (int& x : cells) x = rng()\
    \ % 3;\n        auto passable = [&](int i, int j) { return cells[g.id(i, j)] !=\
    \ 0; };\n        std::vector<int> sources, starts;\n        for (int i = 0; i\
    \ < t % 13; ++i) {\n            int v = rng() % g.size();\n            sources.push_back(v);\n\
    \            if (cells[v]) starts.push_back(v);\n        }\n        for (bool\
    \ eight : {false, true}) {\n            auto graph = eight ? g.graph8(passable)\
    \ : g.graph4(passable);\n            auto expected = m1une::graph::bfs(graph,\
    \ starts).dist;\n            assert((eight ? g.bfs8(sources, passable) : g.bfs4(sources,\
    \ passable)) == expected);\n            int limit = rng() % 5;\n            for\
    \ (int& x : expected) if (x > limit) x = -1;\n            auto actual = eight\
    \ ? g.bfs8(sources, passable, limit) : g.bfs4(sources, passable, limit);\n   \
    \         assert(actual == expected);\n        }\n    }\n}\n\nint main() {\n \
    \   check_grid();\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int h, w, n;\n    std::cin >> h >> w >> n;\n    Grid grid(h, w);\n    std::vector<std::string>\
    \ board(h);\n    std::vector<int> stop(n + 1);\n    for (int i = 0; i < h; ++i)\
    \ {\n        std::cin >> board[i];\n        for (int j = 0; j < w; ++j) {\n  \
    \          char c = board[i][j];\n            if (c == 'S') stop[0] = grid.id(i,\
    \ j);\n            if ('1' <= c && c <= '9') stop[c - '0'] = grid.id(i, j);\n\
    \        }\n    }\n    int answer = 0;\n    auto passable = [&](int i, int j)\
    \ { return board[i][j] != 'X'; };\n    for (int i = 1; i <= n; ++i) {\n      \
    \  answer += grid.bfs4({stop[i - 1]}, passable)[stop[i]];\n    }\n    std::cout\
    \ << answer << '\\n';\n}\n"
  code: "#define PROBLEM \"https://onlinejudge.u-aizu.ac.jp/problems/0558\"\n\n#include\
    \ \"../../graph/bfs.hpp\"\n#include \"../../graph/grid.hpp\"\n\n#include <cassert>\n\
    #include <iostream>\n#include <random>\n#include <string>\n#include <vector>\n\
    \nusing m1une::graph::Grid;\n\nvoid check_grid() {\n    std::mt19937 rng(472);\n\
    \    auto open = [](int, int) { return true; };\n    assert(Grid(0, 3).bfs4({},\
    \ open).empty());\n    for (int t = 0; t < 200; ++t) {\n        Grid g(1 + rng()\
    \ % 9, 1 + rng() % 8);\n        std::vector<int> cells(g.size());\n        for\
    \ (int& x : cells) x = rng() % 3;\n        auto passable = [&](int i, int j) {\
    \ return cells[g.id(i, j)] != 0; };\n        std::vector<int> sources, starts;\n\
    \        for (int i = 0; i < t % 13; ++i) {\n            int v = rng() % g.size();\n\
    \            sources.push_back(v);\n            if (cells[v]) starts.push_back(v);\n\
    \        }\n        for (bool eight : {false, true}) {\n            auto graph\
    \ = eight ? g.graph8(passable) : g.graph4(passable);\n            auto expected\
    \ = m1une::graph::bfs(graph, starts).dist;\n            assert((eight ? g.bfs8(sources,\
    \ passable) : g.bfs4(sources, passable)) == expected);\n            int limit\
    \ = rng() % 5;\n            for (int& x : expected) if (x > limit) x = -1;\n \
    \           auto actual = eight ? g.bfs8(sources, passable, limit) : g.bfs4(sources,\
    \ passable, limit);\n            assert(actual == expected);\n        }\n    }\n\
    }\n\nint main() {\n    check_grid();\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int h, w, n;\n    std::cin >> h >> w >> n;\n\
    \    Grid grid(h, w);\n    std::vector<std::string> board(h);\n    std::vector<int>\
    \ stop(n + 1);\n    for (int i = 0; i < h; ++i) {\n        std::cin >> board[i];\n\
    \        for (int j = 0; j < w; ++j) {\n            char c = board[i][j];\n  \
    \          if (c == 'S') stop[0] = grid.id(i, j);\n            if ('1' <= c &&\
    \ c <= '9') stop[c - '0'] = grid.id(i, j);\n        }\n    }\n    int answer =\
    \ 0;\n    auto passable = [&](int i, int j) { return board[i][j] != 'X'; };\n\
    \    for (int i = 1; i <= n; ++i) {\n        answer += grid.bfs4({stop[i - 1]},\
    \ passable)[stop[i]];\n    }\n    std::cout << answer << '\\n';\n}\n"
  dependsOn:
  - graph/bfs.hpp
  - graph/graph.hpp
  - graph/grid.hpp
  isVerificationFile: true
  path: verify/graph/grid_bfs.test.cpp
  requiredBy: []
  timestamp: '2026-12-24 15:15:53+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/graph/grid_bfs.test.cpp
layout: document
redirect_from:
- /verify/verify/graph/grid_bfs.test.cpp
- /verify/verify/graph/grid_bfs.test.cpp.html
title: verify/graph/grid_bfs.test.cpp
---
