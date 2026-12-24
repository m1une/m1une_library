---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: algo/sequence/two_best_by_color.hpp
    title: Two best candidates of distinct colors
  - icon: ':heavy_check_mark:'
    path: graph/bellman_ford.hpp
    title: Bellman-Ford
  - icon: ':heavy_check_mark:'
    path: graph/bfs.hpp
    title: BFS
  - icon: ':heavy_check_mark:'
    path: graph/colored_dijkstra.hpp
    title: Multi-source Dijkstra by source color
  - icon: ':heavy_check_mark:'
    path: graph/cow_game.hpp
    title: Cow Game (Difference Constraints)
  - icon: ':heavy_check_mark:'
    path: graph/dag_shortest_path.hpp
    title: DAG Shortest Path
  - icon: ':heavy_check_mark:'
    path: graph/dijkstra.hpp
    title: Dijkstra
  - icon: ':heavy_check_mark:'
    path: graph/graph.hpp
    title: Graph
  - icon: ':heavy_check_mark:'
    path: graph/implicit_shortest_path.hpp
    title: Implicit Shortest Paths
  - icon: ':heavy_check_mark:'
    path: graph/k_shortest_walk.hpp
    title: K-Shortest Walk
  - icon: ':heavy_check_mark:'
    path: graph/labeled_bfs.hpp
    title: Labeled BFS
  - icon: ':heavy_check_mark:'
    path: graph/topological_sort.hpp
    title: Topological Sort
  - icon: ':heavy_check_mark:'
    path: graph/warshall_floyd.hpp
    title: Warshall-Floyd
  - icon: ':heavy_check_mark:'
    path: graph/zero_one_bfs.hpp
    title: 0-1 BFS
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: graph/all.hpp
    title: Graph All
  - icon: ':heavy_check_mark:'
    path: graph/directed.hpp
    title: Directed Graph Algorithms
  - icon: ':heavy_check_mark:'
    path: graph/undirected.hpp
    title: Undirected Graph Algorithms
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/graph/graph_algorithms.test.cpp
    title: verify/graph/graph_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/range_edge_graph.test.cpp
    title: verify/graph/range_edge_graph.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"graph/shortest_path.hpp\"\n\n\n\n#line 1 \"graph/bellman_ford.hpp\"\
    \n\n\n\n#include <algorithm>\n#include <cassert>\n#include <limits>\n#include\
    \ <queue>\n#include <vector>\n\n#line 1 \"graph/graph.hpp\"\n\n\n\n#line 5 \"\
    graph/graph.hpp\"\n#include <array>\n#line 8 \"graph/graph.hpp\"\n#include <utility>\n\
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
    \ namespace graph\n}  // namespace m1une\n\n\n#line 11 \"graph/bellman_ford.hpp\"\
    \n\nnamespace m1une {\nnamespace graph {\n\ntemplate <class T>\nstruct BellmanFordResult\
    \ {\n    std::vector<T> dist;\n    std::vector<int> parent;\n    std::vector<int>\
    \ parent_edge;\n    std::vector<bool> negative;\n    T inf;\n    bool has_negative_cycle;\n\
    \n    std::vector<bool> reached;\n\n    bool reachable(int v) const {\n      \
    \  assert(0 <= v && v < int(dist.size()));\n        return reached[v];\n    }\n\
    \n    bool affected_by_negative_cycle(int v) const {\n        assert(0 <= v &&\
    \ v < int(negative.size()));\n        return negative[v];\n    }\n\n    std::vector<int>\
    \ path(int t) const {\n        assert(reachable(t));\n        assert(!affected_by_negative_cycle(t));\n\
    \        std::vector<int> result;\n        for (int v = t; v != -1; v = parent[v])\
    \ result.push_back(v);\n        std::reverse(result.begin(), result.end());\n\
    \        return result;\n    }\n};\n\ntemplate <class T>\nBellmanFordResult<T>\
    \ bellman_ford(const Graph<T>& g, const std::vector<int>& sources,\n         \
    \                         T inf = std::numeric_limits<T>::max() / T(4)) {\n  \
    \  int n = g.size();\n    BellmanFordResult<T> result;\n    result.dist.assign(n,\
    \ inf);\n    result.reached.assign(n, false);\n    result.parent.assign(n, -1);\n\
    \    result.parent_edge.assign(n, -1);\n    result.negative.assign(n, false);\n\
    \    result.inf = inf;\n    result.has_negative_cycle = false;\n\n    for (int\
    \ s : sources) {\n        assert(0 <= s && s < n);\n        result.reached[s]\
    \ = true;\n        result.dist[s] = T(0);\n    }\n\n    std::vector<int> relaxed_vertices;\n\
    \    for (int iter = 0; iter < n; iter++) {\n        bool updated = false;\n \
    \       for (int v = 0; v < n; v++) {\n            if (!result.reached[v]) continue;\n\
    \            for (const auto& e : g[v]) {\n                if (!e.alive) continue;\n\
    \                T nd = result.dist[v] + e.cost;\n                if (result.reached[e.to]\
    \ && result.dist[e.to] <= nd) continue;\n                result.reached[e.to]\
    \ = true;\n                result.dist[e.to] = nd;\n                result.parent[e.to]\
    \ = v;\n                result.parent_edge[e.to] = e.id;\n                updated\
    \ = true;\n                if (iter == n - 1) relaxed_vertices.push_back(e.to);\n\
    \            }\n        }\n        if (!updated) break;\n    }\n\n    std::queue<int>\
    \ que;\n    for (int v : relaxed_vertices) {\n        if (result.negative[v])\
    \ continue;\n        result.negative[v] = true;\n        que.push(v);\n    }\n\
    \    while (!que.empty()) {\n        int v = que.front();\n        que.pop();\n\
    \        for (const auto& e : g[v]) {\n            if (!e.alive) continue;\n \
    \           if (result.negative[e.to]) continue;\n            result.negative[e.to]\
    \ = true;\n            que.push(e.to);\n        }\n    }\n\n    for (bool x :\
    \ result.negative) result.has_negative_cycle = result.has_negative_cycle || x;\n\
    \    return result;\n}\n\ntemplate <class T>\nBellmanFordResult<T> bellman_ford(const\
    \ Graph<T>& g, int s, T inf = std::numeric_limits<T>::max() / T(4)) {\n    return\
    \ bellman_ford(g, std::vector<int>{s}, inf);\n}\n\n}  // namespace graph\n}  //\
    \ namespace m1une\n\n\n#line 1 \"graph/bfs.hpp\"\n\n\n\n#line 6 \"graph/bfs.hpp\"\
    \n#include <concepts>\n#include <functional>\n#line 11 \"graph/bfs.hpp\"\n\n#line\
    \ 13 \"graph/bfs.hpp\"\n\nnamespace m1une {\nnamespace graph {\n\nstruct BfsResult\
    \ {\n    std::vector<int> dist;\n    std::vector<int> parent;\n    std::vector<int>\
    \ parent_edge;\n\n    bool reachable(int v) const {\n        assert(0 <= v &&\
    \ v < int(dist.size()));\n        return dist[v] != -1;\n    }\n\n    std::vector<int>\
    \ path(int t) const {\n        assert(reachable(t));\n        std::vector<int>\
    \ result;\n        for (int v = t; v != -1; v = parent[v]) result.push_back(v);\n\
    \        std::reverse(result.begin(), result.end());\n        return result;\n\
    \    }\n};\n\nnamespace bfs_detail {\n\ntemplate <class Callback>\nconcept BfsCallback\
    \ =\n    std::invocable<Callback&, int, int> ||\n    std::invocable<Callback&,\
    \ int>;\n\ntemplate <BfsCallback Callback>\nvoid invoke_callback(Callback& callback,\
    \ int vertex, int parent) {\n    if constexpr (std::invocable<Callback&, int,\
    \ int>) {\n        std::invoke(callback, vertex, parent);\n    } else {\n    \
    \    std::invoke(callback, vertex);\n    }\n}\n\ntemplate <class T, class Callback>\n\
    BfsResult run_bfs(\n    const Graph<T>& g,\n    const std::vector<int>& sources,\n\
    \    Callback& callback\n) {\n    int n = g.size();\n    BfsResult result;\n \
    \   result.dist.assign(n, -1);\n    result.parent.assign(n, -1);\n    result.parent_edge.assign(n,\
    \ -1);\n\n    std::queue<int> que;\n    for (int s : sources) {\n        assert(0\
    \ <= s && s < n);\n        if (result.dist[s] != -1) continue;\n        result.dist[s]\
    \ = 0;\n        invoke_callback(callback, s, -1);\n        que.push(s);\n    }\n\
    \n    while (!que.empty()) {\n        int v = que.front();\n        que.pop();\n\
    \        for (const auto& e : g[v]) {\n            if (!e.alive) continue;\n \
    \           if (result.dist[e.to] != -1) continue;\n            result.dist[e.to]\
    \ = result.dist[v] + 1;\n            result.parent[e.to] = v;\n            result.parent_edge[e.to]\
    \ = e.id;\n            invoke_callback(callback, e.to, v);\n            que.push(e.to);\n\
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
    }\n\n}  // namespace graph\n}  // namespace m1une\n\n\n#line 1 \"graph/colored_dijkstra.hpp\"\
    \n\n\n\n#line 8 \"graph/colored_dijkstra.hpp\"\n\n#line 1 \"algo/sequence/two_best_by_color.hpp\"\
    \n\n\n\n#line 5 \"algo/sequence/two_best_by_color.hpp\"\n#include <optional>\n\
    #line 7 \"algo/sequence/two_best_by_color.hpp\"\n\nnamespace m1une::algo {\n\n\
    template <class T, class Compare = std::less<T>>\nclass TwoBestByColor {\n   public:\n\
    \    struct Entry {\n        int color;\n        T value;\n    };\n\n   private:\n\
    \    [[no_unique_address]] Compare better;\n    std::optional<Entry> first, other;\n\
    \n   public:\n    TwoBestByColor() = default;\n    explicit TwoBestByColor(Compare\
    \ compare) : better(std::move(compare)) {}\n\n    bool offer(int color, const\
    \ T& value) {\n        if (!first || color == first->color) {\n            if\
    \ (first && !better(value, first->value)) return false;\n            first = Entry{color,\
    \ value};\n            return true;\n        }\n        if (other && !better(value,\
    \ other->value)) return false;\n        other = Entry{color, value};\n       \
    \ if (better(other->value, first->value)) std::swap(first, other);\n        return\
    \ true;\n    }\n\n    void merge(const TwoBestByColor& rhs) {\n        if (rhs.first)\
    \ offer(rhs.first->color, rhs.first->value);\n        if (rhs.other) offer(rhs.other->color,\
    \ rhs.other->value);\n    }\n\n    std::optional<Entry> best() const { return\
    \ first; }\n    std::optional<Entry> second() const { return other; }\n    std::optional<Entry>\
    \ excluding(int color) const {\n        return first && first->color == color\
    \ ? other : first;\n    }\n};\n\n}  // namespace m1une::algo\n\n\n#line 1 \"graph/dijkstra.hpp\"\
    \n\n\n\n#line 8 \"graph/dijkstra.hpp\"\n\n#line 10 \"graph/dijkstra.hpp\"\n\n\
    namespace m1une {\nnamespace graph {\n\ntemplate <class T>\nstruct DijkstraResult\
    \ {\n    std::vector<T> dist;\n    std::vector<char> reached;\n    std::vector<int>\
    \ parent;\n    std::vector<int> parent_edge;\n    T inf = T();\n\n    bool reachable(int\
    \ v) const {\n        assert(0 <= v && v < int(dist.size()));\n        return\
    \ reached[v];\n    }\n\n    std::vector<int> path(int t) const {\n        assert(reachable(t));\n\
    \        std::vector<int> result;\n        for (int v = t; v != -1; v = parent[v])\
    \ result.push_back(v);\n        std::reverse(result.begin(), result.end());\n\
    \        return result;\n    }\n};\n\nnamespace internal {\n\ntemplate <class\
    \ T>\nclass DijkstraHeap {\n   private:\n    const std::vector<T>& dist_;\n  \
    \  std::vector<int> heap_;\n    std::vector<int> position_;\n\n    bool less(int\
    \ first, int second) const {\n        return dist_[heap_[first]] < dist_[heap_[second]];\n\
    \    }\n\n    void swap_nodes(int first, int second) {\n        std::swap(heap_[first],\
    \ heap_[second]);\n        position_[heap_[first]] = first;\n        position_[heap_[second]]\
    \ = second;\n    }\n\n    void sift_up(int index) {\n        while (index != 0)\
    \ {\n            const int parent = (index - 1) / 2;\n            if (!less(index,\
    \ parent)) break;\n            swap_nodes(index, parent);\n            index =\
    \ parent;\n        }\n    }\n\n    void sift_down(int index) {\n        while\
    \ (2 * index + 1 < int(heap_.size())) {\n            int child = 2 * index + 1;\n\
    \            if (child + 1 < int(heap_.size()) && less(child + 1, child)) {\n\
    \                ++child;\n            }\n            if (!less(child, index))\
    \ break;\n            swap_nodes(index, child);\n            index = child;\n\
    \        }\n    }\n\n   public:\n    DijkstraHeap(const std::vector<T>& dist,\
    \ int size)\n        : dist_(dist), position_(size, -1) {\n        heap_.reserve(size);\n\
    \    }\n\n    bool empty() const {\n        return heap_.empty();\n    }\n\n \
    \   void push_or_decrease(int vertex) {\n        int& position = position_[vertex];\n\
    \        if (position == -1) {\n            position = int(heap_.size());\n  \
    \          heap_.push_back(vertex);\n        }\n        sift_up(position);\n \
    \   }\n\n    int pop_min() {\n        const int result = heap_.front();\n    \
    \    position_[result] = -1;\n        if (heap_.size() == 1) {\n            heap_.pop_back();\n\
    \            return result;\n        }\n        heap_.front() = heap_.back();\n\
    \        position_[heap_.front()] = 0;\n        heap_.pop_back();\n        sift_down(0);\n\
    \        return result;\n    }\n};\n\ntemplate <class T, class Initialize>\nDijkstraResult<T>\
    \ run_dijkstra(const Graph<T>& g, Initialize initialize) {\n    int n = g.size();\n\
    \    DijkstraResult<T> result;\n    result.dist.resize(n);\n    result.reached.assign(n,\
    \ false);\n    result.parent.assign(n, -1);\n    result.parent_edge.assign(n,\
    \ -1);\n\n    DijkstraHeap<T> que(result.dist, n);\n    initialize([&](int s,\
    \ const T& distance) {\n        assert(0 <= s && s < n);\n        if (result.reached[s]\
    \ && !(distance < result.dist[s])) return;\n        result.reached[s] = true;\n\
    \        result.dist[s] = distance;\n        que.push_or_decrease(s);\n    });\n\
    \n    while (!que.empty()) {\n        const int current = que.pop_min();\n   \
    \     for (const auto& e : g[current]) {\n            if (!e.alive) continue;\n\
    \            T nd = result.dist[current] + e.cost;\n            if (result.reached[e.to]\
    \ && !(nd < result.dist[e.to])) continue;\n            result.reached[e.to] =\
    \ true;\n            result.dist[e.to] = std::move(nd);\n            result.parent[e.to]\
    \ = current;\n            result.parent_edge[e.to] = e.id;\n            que.push_or_decrease(e.to);\n\
    \        }\n    }\n\n    return result;\n}\n\n}  // namespace internal\n\n// Minimize\
    \ initial_distance + path cost. Only edge costs must be nonnegative.\ntemplate\
    \ <class T>\nDijkstraResult<T> dijkstra_with_initial_distances(\n    const Graph<T>&\
    \ g, const std::vector<std::pair<int, T>>& sources) {\n    return internal::run_dijkstra(g,\
    \ [&](auto start) {\n        for (const auto& [s, distance] : sources) start(s,\
    \ distance);\n    });\n}\n\ntemplate <class T>\nDijkstraResult<T> dijkstra(const\
    \ Graph<T>& g, const std::vector<int>& sources) {\n    return internal::run_dijkstra(g,\
    \ [&](auto start) {\n        for (int s : sources) start(s, T());\n    });\n}\n\
    \ntemplate <class T>\nDijkstraResult<T> dijkstra(const Graph<T>& g, int s) {\n\
    \    return internal::run_dijkstra(g, [&](auto start) { start(s, T()); });\n}\n\
    \n// Compatibility overload: unreachable distances are replaced by inf after the\n\
    // search. Reachability itself never depends on this sentinel.\ntemplate <class\
    \ T>\nDijkstraResult<T> dijkstra(const Graph<T>& g,\n                        \
    \   const std::vector<int>& sources, const T& inf) {\n    DijkstraResult<T> result\
    \ = dijkstra(g, sources);\n    result.inf = inf;\n    for (int v = 0; v < int(result.dist.size());\
    \ v++) {\n        if (!result.reachable(v)) result.dist[v] = inf;\n    }\n   \
    \ return result;\n}\n\ntemplate <class T>\nDijkstraResult<T> dijkstra(const Graph<T>&\
    \ g, int s, const T& inf) {\n    return dijkstra(g, std::vector<int>{s}, inf);\n\
    }\n\n}  // namespace graph\n}  // namespace m1une\n\n\n#line 11 \"graph/colored_dijkstra.hpp\"\
    \n\nnamespace m1une::graph {\n\n// Retain the two best distinct source colors\
    \ at each vertex. A third\n// candidate is dominated for every possible single-color\
    \ exclusion, even\n// after extending all three by the same path.\ntemplate <class\
    \ T>\nstd::vector<algo::TwoBestByColor<std::pair<T, int>>> dijkstra_by_color(\n\
    \    const Graph<T>& g, const std::vector<int>& sources, const std::vector<int>&\
    \ color\n) {\n    using Key = std::pair<T, int>;\n    const int n = g.size();\n\
    \    assert(int(color.size()) == n && n <= std::numeric_limits<int>::max() / 2);\n\
    \    std::vector<Key> key(2 * n, Key{T{}, -1});\n    {\n        internal::DijkstraHeap<Key>\
    \ heap(key, 2 * n);\n        auto offer = [&](int v, const T& d, int s) {\n  \
    \          int a = 2 * v, b = a + 1;\n            auto matches = [&](int i) {\n\
    \                return key[i].second != -1 && color[key[i].second] == color[s];\n\
    \            };\n            // Keep each heap slot stable when its key decreases.\n\
    \            int i;\n            if (matches(a)) i = a;\n            else if (matches(b))\
    \ i = b;\n            else if (key[a].second == -1) i = a;\n            else if\
    \ (key[b].second == -1) i = b;\n            else i = key[a] < key[b] ? b : a;\n\
    \            Key next{d, s};\n            if (key[i].second != -1 && !(next <\
    \ key[i])) return;\n            key[i] = std::move(next);\n            heap.push_or_decrease(i);\n\
    \        };\n        for (int s : sources) {\n            assert(0 <= s && s <\
    \ n);\n            offer(s, T{}, s);\n        }\n        while (!heap.empty())\
    \ {\n            int i = heap.pop_min();\n            const auto& [d, s] = key[i];\n\
    \            for (const auto& e : g[i / 2]) if (e.alive) offer(e.to, d + e.cost,\
    \ s);\n        }\n    }\n    std::vector<algo::TwoBestByColor<Key>> result(n);\n\
    \    for (int i = 0; i < 2 * n; ++i) {\n        int s = key[i].second;\n     \
    \   if (s != -1) result[i / 2].offer(color[s], key[i]);\n    }\n    return result;\n\
    }\n\n}  // namespace m1une::graph\n\n\n#line 1 \"graph/cow_game.hpp\"\n\n\n\n\
    #line 7 \"graph/cow_game.hpp\"\n#include <type_traits>\n#line 10 \"graph/cow_game.hpp\"\
    \n\nnamespace m1une {\nnamespace graph {\n\ntemplate <class T>\nstruct CowGameConstraint\
    \ {\n    int a;\n    int b;\n    T upper_bound;\n};\n\ntemplate <class T>\nstruct\
    \ CowGameSolution {\n    bool feasible = false;\n    std::vector<T> value;\n\n\
    \    bool is_feasible() const {\n        return feasible;\n    }\n};\n\ntemplate\
    \ <class T>\nstruct CowGameUpperBounds {\n    bool feasible;\n    std::vector<T>\
    \ upper_bound;\n    T inf;\n    std::vector<char> reached;\n\n    bool is_feasible()\
    \ const {\n        return feasible;\n    }\n\n    bool bounded(int variable) const\
    \ {\n        assert(0 <= variable && variable < int(upper_bound.size()));\n  \
    \      return feasible && reached[variable];\n    }\n};\n\ntemplate <class T>\n\
    struct CowGameDifferenceBounds {\n    bool feasible;\n    std::optional<T> lower_bound;\n\
    \    std::optional<T> upper_bound;\n\n    bool is_feasible() const {\n       \
    \ return feasible;\n    }\n\n    bool bounded_below() const {\n        return\
    \ feasible && lower_bound.has_value();\n    }\n\n    bool bounded_above() const\
    \ {\n        return feasible && upper_bound.has_value();\n    }\n};\n\ntemplate\
    \ <class T>\nclass CowGame {\n    static_assert(std::is_arithmetic_v<T> && std::is_signed_v<T>);\n\
    \n    // Johnson's reduced distances can be wider than any original bound.\n \
    \   using Wide = std::conditional_t<\n        std::is_integral_v<T> && sizeof(T)\
    \ <= 8,\n        std::conditional_t<(sizeof(T) <= 4), long long, __int128_t>,\
    \ T>;\n\n    static T checked_bound(Wide value) {\n        assert(std::numeric_limits<T>::lowest()\
    \ <= value && value <= std::numeric_limits<T>::max());\n        return static_cast<T>(value);\n\
    \    }\n\n    struct RelaxationResult {\n        bool has_negative_cycle;\n  \
    \      std::vector<Wide> dist;\n    };\n\n    int _n;\n    std::vector<CowGameConstraint<T>>\
    \ _constraints;\n    std::vector<std::vector<int>> _outgoing_constraints;\n  \
    \  bool _has_negative_upper_bound = false;\n    mutable bool _solution_cached\
    \ = false;\n    mutable CowGameSolution<T> _cached_solution;\n\n    void assert_variable(int\
    \ variable) const {\n        (void)variable;\n        assert(0 <= variable &&\
    \ variable < _n);\n    }\n\n    T negate(T value) const {\n        assert(value\
    \ != std::numeric_limits<T>::lowest());\n        return -value;\n    }\n\n   \
    \ RelaxationResult check_feasibility() const {\n        std::vector<Wide> dist(_n);\n\
    \        for (int iteration = 0; iteration < _n; iteration++) {\n            bool\
    \ updated = false;\n            for (const auto& constraint : _constraints) {\n\
    \                Wide candidate = dist[constraint.b] + constraint.upper_bound;\n\
    \                if (dist[constraint.a] <= candidate) continue;\n            \
    \    dist[constraint.a] = candidate;\n                updated = true;\n      \
    \          if (iteration == _n - 1) return RelaxationResult{true, std::move(dist)};\n\
    \            }\n            if (!updated) break;\n        }\n        return RelaxationResult{false,\
    \ std::move(dist)};\n    }\n\n    void shortest_paths(int source, CowGameUpperBounds<T>&\
    \ result) const {\n        const auto& potential = _cached_solution.value;\n \
    \       std::vector<Wide> dist(_n);\n        std::vector<int> heap;\n        //\
    \ -1 is unseen, -2 is fixed, and every other value is a heap index.\n        std::vector<int>\
    \ position(_n, -1);\n        heap.reserve(_n);\n\n        auto swap_heap = [&](int\
    \ i, int j) {\n            std::swap(heap[i], heap[j]);\n            position[heap[i]]\
    \ = i;\n            position[heap[j]] = j;\n        };\n        auto sift_up =\
    \ [&](int i) {\n            while (i > 0) {\n                int parent = (i -\
    \ 1) / 2;\n                if (dist[heap[parent]] <= dist[heap[i]]) break;\n \
    \               swap_heap(parent, i);\n                i = parent;\n         \
    \   }\n        };\n        auto sift_down = [&](int i) {\n            while (i\
    \ < int(heap.size()) / 2) {\n                int child = 2 * i + 1;\n        \
    \        if (child + 1 < int(heap.size()) &&\n                    dist[heap[child\
    \ + 1]] < dist[heap[child]]) {\n                    child++;\n               \
    \ }\n                if (dist[heap[i]] <= dist[heap[child]]) break;\n        \
    \        swap_heap(i, child);\n                i = child;\n            }\n   \
    \     };\n\n        dist[source] = T();\n        position[source] = 0;\n     \
    \   heap.push_back(source);\n\n        while (!heap.empty()) {\n            int\
    \ b = heap[0];\n            position[b] = -2;\n            int last = heap.back();\n\
    \            heap.pop_back();\n            if (!heap.empty()) {\n            \
    \    heap[0] = last;\n                position[last] = 0;\n                sift_down(0);\n\
    \            }\n\n            for (int id : _outgoing_constraints[b]) {\n    \
    \            const auto& constraint = _constraints[id];\n                const\
    \ Wide cost = Wide(constraint.upper_bound) + potential[b] -\n                \
    \                  potential[constraint.a];\n                assert(cost >= Wide());\n\
    \                const Wide candidate = dist[b] + cost;\n                if (position[constraint.a]\
    \ != -1 && dist[constraint.a] <= candidate) continue;\n                dist[constraint.a]\
    \ = candidate;\n                assert(position[constraint.a] != -2);\n      \
    \          if (position[constraint.a] == -1) {\n                    position[constraint.a]\
    \ = int(heap.size());\n                    heap.push_back(constraint.a);\n   \
    \             }\n                sift_up(position[constraint.a]);\n          \
    \  }\n        }\n\n        for (int v = 0; v < _n; v++) {\n            if (position[v]\
    \ == -1) continue;\n            result.reached[v] = true;\n            result.upper_bound[v]\
    \ = checked_bound(dist[v] - potential[source] + potential[v]);\n        }\n  \
    \  }\n\n   public:\n    CowGame() : CowGame(0) {}\n\n    explicit CowGame(int\
    \ variable_count)\n        : _n(variable_count),\n          _outgoing_constraints(variable_count\
    \ < 0 ? 0 : variable_count) {\n        assert(variable_count >= 0);\n    }\n\n\
    \    int size() const {\n        return _n;\n    }\n\n    int constraint_count()\
    \ const {\n        return int(_constraints.size());\n    }\n\n    const CowGameConstraint<T>&\
    \ get_constraint(int id) const {\n        assert(0 <= id && id < int(_constraints.size()));\n\
    \        return _constraints[id];\n    }\n\n    const std::vector<CowGameConstraint<T>>&\
    \ constraints() const {\n        return _constraints;\n    }\n\n    bool can_use_dijkstra()\
    \ const {\n        return !_has_negative_upper_bound ||\n               (_solution_cached\
    \ && _cached_solution.feasible);\n    }\n\n    int add_upper_bound(int a, int\
    \ b, T upper_bound) {\n        assert_variable(a);\n        assert_variable(b);\n\
    \        int id = int(_constraints.size());\n        _constraints.push_back(CowGameConstraint<T>{a,\
    \ b, upper_bound});\n        _outgoing_constraints[b].push_back(id);\n       \
    \ _has_negative_upper_bound = _has_negative_upper_bound || upper_bound < T();\n\
    \        _solution_cached = false;\n        return id;\n    }\n\n    int add_constraint(int\
    \ a, int b, T upper_bound) {\n        return add_upper_bound(a, b, upper_bound);\n\
    \    }\n\n    int add_lower_bound(int a, int b, T lower_bound) {\n        return\
    \ add_upper_bound(b, a, negate(lower_bound));\n    }\n\n    void add_bounds(int\
    \ a, int b, T lower_bound, T upper_bound) {\n        assert(lower_bound <= upper_bound);\n\
    \        add_lower_bound(a, b, lower_bound);\n        add_upper_bound(a, b, upper_bound);\n\
    \    }\n\n    void add_equality(int a, int b, T difference) {\n        add_bounds(a,\
    \ b, difference, difference);\n    }\n\n    CowGameSolution<T> solve() const {\n\
    \        if (_solution_cached) return _cached_solution;\n\n        _cached_solution.feasible\
    \ = true;\n        _cached_solution.value.assign(_n, T());\n        if (_has_negative_upper_bound)\
    \ {\n            auto result = check_feasibility();\n            _cached_solution.feasible\
    \ = !result.has_negative_cycle;\n            if (!_cached_solution.feasible) {\n\
    \                _cached_solution.value.clear();\n            } else {\n     \
    \           for (int v = 0; v < _n; ++v) {\n                    _cached_solution.value[v]\
    \ = checked_bound(result.dist[v]);\n                }\n            }\n       \
    \ }\n        _solution_cached = true;\n        return _cached_solution;\n    }\n\
    \n    bool is_feasible() const {\n        if (!_solution_cached) (void)solve();\n\
    \        return _cached_solution.feasible;\n    }\n\n    CowGameUpperBounds<T>\
    \ tightest_upper_bounds(int source) const {\n        assert_variable(source);\n\
    \        T inf = std::numeric_limits<T>::max() / T(4);\n        CowGameUpperBounds<T>\
    \ result;\n        result.feasible = is_feasible();\n        result.inf = inf;\n\
    \        result.upper_bound.assign(_n, inf);\n        result.reached.assign(_n,\
    \ false);\n        if (result.feasible) shortest_paths(source, result);\n    \
    \    return result;\n    }\n\n    CowGameDifferenceBounds<T> difference_bounds(int\
    \ a, int b) const {\n        assert_variable(a);\n        assert_variable(b);\n\
    \        CowGameDifferenceBounds<T> result;\n        result.feasible = is_feasible();\n\
    \        if (!result.feasible) return result;\n\n        const auto upper = tightest_upper_bounds(b);\n\
    \        if (upper.bounded(a)) result.upper_bound = upper.upper_bound[a];\n\n\
    \        const auto lower = tightest_upper_bounds(a);\n        if (lower.bounded(b))\
    \ result.lower_bound = negate(lower.upper_bound[b]);\n        return result;\n\
    \    }\n};\n\ntemplate <class T>\nusing DifferenceConstraints = CowGame<T>;\n\n\
    }  // namespace graph\n}  // namespace m1une\n\n\n#line 1 \"graph/dag_shortest_path.hpp\"\
    \n\n\n\n#line 9 \"graph/dag_shortest_path.hpp\"\n\n#line 1 \"graph/topological_sort.hpp\"\
    \n\n\n\n#line 7 \"graph/topological_sort.hpp\"\n\n#line 9 \"graph/topological_sort.hpp\"\
    \n\nnamespace m1une {\nnamespace graph {\n\ntemplate <class T>\nstd::optional<std::vector<int>>\
    \ topological_sort(const Graph<T>& g) {\n    int n = g.size();\n    std::vector<int>\
    \ indeg(n, 0);\n    for (int v = 0; v < n; v++) {\n        for (const auto& e\
    \ : g[v]) {\n            if (!e.alive) continue;\n            indeg[e.to]++;\n\
    \        }\n    }\n\n    std::queue<int> que;\n    for (int v = 0; v < n; v++)\
    \ {\n        if (indeg[v] == 0) que.push(v);\n    }\n\n    std::vector<int> order;\n\
    \    order.reserve(n);\n    while (!que.empty()) {\n        int v = que.front();\n\
    \        que.pop();\n        order.push_back(v);\n        for (const auto& e :\
    \ g[v]) {\n            if (!e.alive) continue;\n            indeg[e.to]--;\n \
    \           if (indeg[e.to] == 0) que.push(e.to);\n        }\n    }\n\n    if\
    \ (int(order.size()) != n) return std::nullopt;\n    return order;\n}\n\ntemplate\
    \ <class T>\nbool is_dag(const Graph<T>& g) {\n    return topological_sort(g).has_value();\n\
    }\n\n}  // namespace graph\n}  // namespace m1une\n\n\n#line 12 \"graph/dag_shortest_path.hpp\"\
    \n\nnamespace m1une {\nnamespace graph {\n\ntemplate <class T>\nstruct DagShortestPathResult\
    \ {\n    std::vector<T> dist;\n    std::vector<int> parent;\n    std::vector<int>\
    \ parent_edge;\n    std::vector<int> topological_order;\n    T inf;\n\n    std::vector<bool>\
    \ reached;\n\n    bool reachable(int v) const {\n        assert(0 <= v && v <\
    \ int(dist.size()));\n        return reached[v];\n    }\n\n    std::vector<int>\
    \ path(int t) const {\n        assert(reachable(t));\n        std::vector<int>\
    \ result;\n        for (int v = t; v != -1; v = parent[v]) result.push_back(v);\n\
    \        std::reverse(result.begin(), result.end());\n        return result;\n\
    \    }\n};\n\ntemplate <class T>\nstd::optional<DagShortestPathResult<T>> dag_shortest_path(\n\
    \    const Graph<T>& g, const std::vector<int>& sources, T inf = std::numeric_limits<T>::max()\
    \ / T(4)) {\n    int n = g.size();\n    auto order = topological_sort(g);\n  \
    \  if (!order) return std::nullopt;\n\n    DagShortestPathResult<T> result;\n\
    \    result.dist.assign(n, inf);\n    result.reached.assign(n, false);\n    result.parent.assign(n,\
    \ -1);\n    result.parent_edge.assign(n, -1);\n    result.topological_order =\
    \ *order;\n    result.inf = inf;\n\n    for (int s : sources) {\n        assert(0\
    \ <= s && s < n);\n        result.reached[s] = true;\n        result.dist[s] =\
    \ T(0);\n    }\n\n    for (int v : *order) {\n        if (!result.reached[v])\
    \ continue;\n        for (const auto& e : g[v]) {\n            if (!e.alive) continue;\n\
    \            T nd = result.dist[v] + e.cost;\n            if (result.reached[e.to]\
    \ && result.dist[e.to] <= nd) continue;\n            result.reached[e.to] = true;\n\
    \            result.dist[e.to] = nd;\n            result.parent[e.to] = v;\n \
    \           result.parent_edge[e.to] = e.id;\n        }\n    }\n\n    return result;\n\
    }\n\ntemplate <class T>\nstd::optional<DagShortestPathResult<T>> dag_shortest_path(\n\
    \    const Graph<T>& g, int s, T inf = std::numeric_limits<T>::max() / T(4)) {\n\
    \    return dag_shortest_path(g, std::vector<int>{s}, inf);\n}\n\n}  // namespace\
    \ graph\n}  // namespace m1une\n\n\n#line 1 \"graph/implicit_shortest_path.hpp\"\
    \n\n\n\n#line 6 \"graph/implicit_shortest_path.hpp\"\n#include <cstdint>\n#include\
    \ <deque>\n#line 9 \"graph/implicit_shortest_path.hpp\"\n#include <map>\n#line\
    \ 14 \"graph/implicit_shortest_path.hpp\"\n\n#line 16 \"graph/implicit_shortest_path.hpp\"\
    \n\nnamespace m1une::graph {\n\nnamespace implicit_detail {\n\n// Only the current\
    \ and next layer are needed. A target query never allocates\n// an all-vertices\
    \ distance table.\ntemplate <bool Target, class Expand, class Start>\nauto layers(int\
    \ n, const std::vector<int>& sources, int target, Expand& expand,\n          \
    \  int limit, Start allowed) {\n    assert(n >= 0 && limit >= 0);\n    if constexpr\
    \ (Target) assert(0 <= target && target < n);\n    std::vector<int> dist, current,\
    \ next;\n    std::vector<std::uint64_t> seen;\n    if constexpr (Target) seen.resize((std::size_t(n)\
    \ + 63) / 64);\n    else dist.assign(n, -1);\n\n    auto visit = [&](int v, int\
    \ d) {\n        assert(0 <= v && v < n);\n        if constexpr (Target) {\n  \
    \          auto& word = seen[v / 64];\n            auto mask = std::uint64_t(1)\
    \ << (v % 64);\n            if (word & mask) return;\n            word |= mask;\n\
    \        } else {\n            if (dist[v] != -1) return;\n            dist[v]\
    \ = d;\n        }\n        if (d < limit) next.push_back(v);\n    };\n    for\
    \ (int s : sources) {\n        assert(0 <= s && s < n);\n        if (!allowed(s))\
    \ continue;\n        visit(s, 0);\n        if constexpr (Target) if (s == target)\
    \ return 0;\n    }\n    for (int d = 0; !next.empty(); ++d) {\n        next.swap(current);\n\
    \        next.clear();\n        for (int v : current) {\n            bool found\
    \ = false;\n            expand(v, [&](int to) {\n                if constexpr\
    \ (Target) if (to == target) found = true;\n                visit(to, d + 1);\n\
    \            });\n            if constexpr (Target) if (found) return d + 1;\n\
    \        }\n    }\n    if constexpr (Target) return -1;\n    else return dist;\n\
    }\n\ntemplate <class T>\nbool can_add(T distance, T cost) {\n    static_assert(std::numeric_limits<T>::is_signed,\
    \ \"use a signed distance type\");\n    assert(cost >= T(0));\n    return cost\
    \ <= std::numeric_limits<T>::max() - distance;\n}\n\n// The deque can contain\
    \ a vertex at two consecutive distances. Keep the\n// queued distance to discard\
    \ the older entry without a separate settled bit.\ntemplate <bool Binary, bool\
    \ Target, class T, class Expand>\nauto weighted(int n, const std::vector<int>&\
    \ sources, int target, Expand& expand,\n              std::vector<int>* path)\
    \ {\n    assert(n >= 0);\n    if constexpr (Target) assert(0 <= target && target\
    \ < n);\n    std::vector<T> dist(n, T(-1));\n    std::vector<int> parent;\n  \
    \  if (path) parent.assign(n, -1);\n    using Queue = std::conditional_t<Binary,\
    \ std::deque<std::pair<int, int>>,\n                                     internal::DijkstraHeap<T>>;\n\
    \    Queue queue = [&]() -> Queue {\n        if constexpr (Binary) return {};\n\
    \        else return Queue(dist, n);\n    }();\n    for (int s : sources) {\n\
    \        assert(0 <= s && s < n);\n        if (dist[s] == 0) continue;\n     \
    \   dist[s] = 0;\n        if constexpr (Binary) queue.emplace_back(s, 0);\n  \
    \      else queue.push_or_decrease(s);\n    }\n    if (path) path->clear();\n\
    \    while (!queue.empty()) {\n        int v;\n        if constexpr (Binary) {\n\
    \            auto [u, d] = queue.front();\n            queue.pop_front();\n  \
    \          if (dist[u] != d) continue;\n            v = u;\n        } else {\n\
    \            v = queue.pop_min();\n        }\n        if constexpr (Target) {\n\
    \            if (v == target) {\n                if (path) {\n               \
    \     for (int u = v; u != -1; u = parent[u]) path->push_back(u);\n          \
    \          std::reverse(path->begin(), path->end());\n                }\n    \
    \            return dist[v];\n            }\n        }\n        expand(v, [&](int\
    \ to, T cost) {\n            assert(0 <= to && to < n);\n            if constexpr\
    \ (Binary) assert(cost == 0 || cost == 1);\n            if (!can_add(dist[v],\
    \ cost)) return;\n            T nd = dist[v] + cost;\n            if (dist[to]\
    \ >= 0 && dist[to] <= nd) return;\n            dist[to] = nd;\n            if\
    \ (path) parent[to] = v;\n            if constexpr (Binary) {\n              \
    \  if (cost == 0) queue.emplace_front(to, nd);\n                else queue.emplace_back(to,\
    \ nd);\n            } else {\n                queue.push_or_decrease(to);\n  \
    \          }\n        });\n    }\n    if constexpr (Target) return T(-1);\n  \
    \  else return dist;\n}\n\nenum class Mode { Unit, Binary, Weighted };\n\n// Keep\
    \ each state only in the ordered map. Iterators remain stable as new\n// states\
    \ are discovered, including during the expansion of the current one.\ntemplate\
    \ <Mode Kind, bool Target, class T, class State, class Expand>\nauto sparse(const\
    \ std::vector<State>& sources, const State* target, Expand& expand) {\n    using\
    \ Table = std::map<State, T>;\n    using Entry = std::pair<T, typename Table::iterator>;\n\
    \    auto later = [](const Entry& a, const Entry& b) { return a.first > b.first;\
    \ };\n    using Heap = std::priority_queue<Entry, std::vector<Entry>, decltype(later)>;\n\
    \    std::conditional_t<Kind == Mode::Weighted, Heap, std::deque<Entry>> queue;\n\
    \    Table dist;\n    auto relax = [&](const State& to, T nd, T cost) {\n    \
    \    auto [it, inserted] = dist.try_emplace(to, nd);\n        if (!inserted &&\
    \ it->second <= nd) return;\n        it->second = nd;\n        if constexpr (Kind\
    \ == Mode::Weighted) queue.emplace(nd, it);\n        else if (cost == 0) queue.emplace_front(nd,\
    \ it);\n        else queue.emplace_back(nd, it);\n    };\n    for (const auto&\
    \ s : sources) relax(s, T(0), T(1));\n    while (!queue.empty()) {\n        auto\
    \ [d, it] = [&]() -> Entry {\n            if constexpr (Kind == Mode::Weighted)\
    \ {\n                Entry e = queue.top();\n                queue.pop();\n  \
    \              return e;\n            } else {\n                Entry e = queue.front();\n\
    \                queue.pop_front();\n                return e;\n            }\n\
    \        }();\n        if (it->second != d) continue;\n        const State& v\
    \ = it->first;\n        if constexpr (Target) {\n            auto less = dist.key_comp();\n\
    \            if (!less(v, *target) && !less(*target, v)) return d;\n        }\n\
    \        if constexpr (Kind == Mode::Unit) {\n            expand(v, [&](const\
    \ State& to) {\n                if (d < std::numeric_limits<T>::max()) relax(to,\
    \ d + 1, 1);\n            });\n        } else {\n            expand(v, [&](const\
    \ State& to, T cost) {\n                if constexpr (Kind == Mode::Binary) assert(cost\
    \ == 0 || cost == 1);\n                if (can_add(d, cost)) relax(to, d + cost,\
    \ cost);\n            });\n        }\n    }\n    if constexpr (Target) return\
    \ T(-1);\n    else return dist;\n}\n\n}  // namespace implicit_detail\n\ntemplate\
    \ <class Expand>\nstd::vector<int> implicit_bfs(int n, const std::vector<int>&\
    \ sources, Expand expand,\n                              int max_distance = std::numeric_limits<int>::max())\
    \ {\n    return implicit_detail::layers<false>(n, sources, -1, expand, max_distance,\n\
    \                                           [](int) { return true; });\n}\n\n\
    template <class Expand>\nint implicit_bfs_to(int n, const std::vector<int>& sources,\
    \ int target, Expand expand,\n                    int max_distance = std::numeric_limits<int>::max())\
    \ {\n    return implicit_detail::layers<true>(n, sources, target, expand, max_distance,\n\
    \                                           [](int) { return true; });\n}\n\n\
    template <class Expand>\nstd::vector<int> implicit_zero_one_bfs(int n, const std::vector<int>&\
    \ sources, Expand expand) {\n    return implicit_detail::weighted<true, false,\
    \ int>(n, sources, -1, expand, nullptr);\n}\n\ntemplate <class Expand>\nint implicit_zero_one_bfs_to(int\
    \ n, const std::vector<int>& sources, int target,\n                          \
    \   Expand expand, std::vector<int>* path = nullptr) {\n    return implicit_detail::weighted<true,\
    \ true, int>(n, sources, target, expand, path);\n}\n\ntemplate <class T = long\
    \ long, class Expand>\nstd::vector<T> implicit_dijkstra(int n, const std::vector<int>&\
    \ sources, Expand expand) {\n    return implicit_detail::weighted<false, false,\
    \ T>(n, sources, -1, expand, nullptr);\n}\n\ntemplate <class T = long long, class\
    \ Expand>\nT implicit_dijkstra_to(int n, const std::vector<int>& sources, int\
    \ target,\n                       Expand expand, std::vector<int>* path = nullptr)\
    \ {\n    return implicit_detail::weighted<false, true, T>(n, sources, target,\
    \ expand, path);\n}\n\ntemplate <class State, class Expand>\nstd::map<State, int>\
    \ sparse_bfs(const std::vector<State>& sources, Expand expand) {\n    return implicit_detail::sparse<implicit_detail::Mode::Unit,\
    \ false, int, State>(\n        sources, nullptr, expand);\n}\n\ntemplate <class\
    \ State, class Expand>\nint sparse_bfs_to(const std::vector<State>& sources, const\
    \ State& target, Expand expand) {\n    return implicit_detail::sparse<implicit_detail::Mode::Unit,\
    \ true, int>(\n        sources, &target, expand);\n}\n\ntemplate <class State,\
    \ class Expand>\nstd::map<State, int> sparse_zero_one_bfs(const std::vector<State>&\
    \ sources, Expand expand) {\n    return implicit_detail::sparse<implicit_detail::Mode::Binary,\
    \ false, int, State>(\n        sources, nullptr, expand);\n}\n\ntemplate <class\
    \ State, class Expand>\nint sparse_zero_one_bfs_to(const std::vector<State>& sources,\
    \ const State& target, Expand expand) {\n    return implicit_detail::sparse<implicit_detail::Mode::Binary,\
    \ true, int>(\n        sources, &target, expand);\n}\n\ntemplate <class State,\
    \ class T = long long, class Expand>\nstd::map<State, T> sparse_dijkstra(const\
    \ std::vector<State>& sources, Expand expand) {\n    return implicit_detail::sparse<implicit_detail::Mode::Weighted,\
    \ false, T, State>(\n        sources, nullptr, expand);\n}\n\ntemplate <class\
    \ State, class T = long long, class Expand>\nT sparse_dijkstra_to(const std::vector<State>&\
    \ sources, const State& target, Expand expand) {\n    return implicit_detail::sparse<implicit_detail::Mode::Weighted,\
    \ true, T>(\n        sources, &target, expand);\n}\n\n}  // namespace m1une::graph\n\
    \n\n#line 1 \"graph/k_shortest_walk.hpp\"\n\n\n\n#line 10 \"graph/k_shortest_walk.hpp\"\
    \n\n#line 12 \"graph/k_shortest_walk.hpp\"\n\nnamespace m1une {\nnamespace graph\
    \ {\n\nnamespace internal {\n\ntemplate <class T>\nclass KShortestWalkHeap {\n\
    \    struct Node {\n        T key;\n        int to;\n        int left;\n     \
    \   int right;\n        int rank;\n    };\n\n    std::vector<Node> _nodes;\n\n\
    \    int rank(int root) const {\n        return root == -1 ? 0 : _nodes[root].rank;\n\
    \    }\n\n   public:\n    int make_node(T key, int to) {\n        int result =\
    \ int(_nodes.size());\n        _nodes.push_back(Node{key, to, -1, -1, 1});\n \
    \       return result;\n    }\n\n    int meld_mutable(int first, int second) {\n\
    \        if (first == -1) return second;\n        if (second == -1) return first;\n\
    \        if (_nodes[second].key < _nodes[first].key) std::swap(first, second);\n\
    \        _nodes[first].right = meld_mutable(_nodes[first].right, second);\n  \
    \      if (rank(_nodes[first].left) < rank(_nodes[first].right)) {\n         \
    \   std::swap(_nodes[first].left, _nodes[first].right);\n        }\n        _nodes[first].rank\
    \ = rank(_nodes[first].right) + 1;\n        return first;\n    }\n\n    int meld_persistent(int\
    \ first, int second) {\n        if (first == -1) return second;\n        if (second\
    \ == -1) return first;\n        if (_nodes[second].key < _nodes[first].key) std::swap(first,\
    \ second);\n        int result = int(_nodes.size());\n        _nodes.push_back(_nodes[first]);\n\
    \        _nodes[result].right = meld_persistent(_nodes[result].right, second);\n\
    \        if (rank(_nodes[result].left) < rank(_nodes[result].right)) {\n     \
    \       std::swap(_nodes[result].left, _nodes[result].right);\n        }\n   \
    \     _nodes[result].rank = rank(_nodes[result].right) + 1;\n        return result;\n\
    \    }\n\n    const Node& operator[](int index) const {\n        return _nodes[index];\n\
    \    }\n};\n\n}  // namespace internal\n\ntemplate <class T>\nstd::vector<T> k_shortest_walk(\n\
    \    const Graph<T>& g,\n    int s,\n    int t,\n    int k,\n    T inf = std::numeric_limits<T>::max()\
    \ / T(4)\n) {\n    int n = g.size();\n    assert(0 <= s && s < n);\n    assert(0\
    \ <= t && t < n);\n    assert(0 <= k);\n    if (k == 0) return {};\n\n    struct\
    \ ReverseEdge {\n        int from;\n        int index;\n        T cost;\n    };\n\
    \    std::vector<std::vector<ReverseEdge>> reverse_graph(n);\n    for (int from\
    \ = 0; from < n; from++) {\n        for (int index = 0; index < int(g[from].size());\
    \ index++) {\n            const auto& edge = g[from][index];\n            if (!edge.alive)\
    \ continue;\n            assert(T(0) <= edge.cost);\n            reverse_graph[edge.to].push_back(ReverseEdge{from,\
    \ index, edge.cost});\n        }\n    }\n\n    std::vector<T> dist(n, inf);\n\
    \    std::vector<int> tree_edge(n, -1);\n    std::vector<int> order;\n    order.reserve(n);\n\
    \    using QueueEntry = std::pair<T, int>;\n    std::priority_queue<QueueEntry,\
    \ std::vector<QueueEntry>, std::greater<QueueEntry>> queue;\n    dist[t] = T(0);\n\
    \    queue.emplace(T(0), t);\n    while (!queue.empty()) {\n        auto [current_dist,\
    \ vertex] = queue.top();\n        queue.pop();\n        if (dist[vertex] != current_dist)\
    \ continue;\n        order.push_back(vertex);\n        for (const auto& edge :\
    \ reverse_graph[vertex]) {\n            T next_dist = current_dist + edge.cost;\n\
    \            if (dist[edge.from] <= next_dist) continue;\n            dist[edge.from]\
    \ = next_dist;\n            tree_edge[edge.from] = edge.index;\n            queue.emplace(next_dist,\
    \ edge.from);\n        }\n    }\n    if (dist[s] == inf) return {};\n\n    internal::KShortestWalkHeap<T>\
    \ heap_pool;\n    std::vector<int> local_heap(n, -1);\n    for (int vertex : order)\
    \ {\n        for (int index = 0; index < int(g[vertex].size()); index++) {\n \
    \           const auto& edge = g[vertex][index];\n            if (!edge.alive\
    \ || dist[edge.to] == inf || index == tree_edge[vertex]) continue;\n         \
    \   T extra = edge.cost + dist[edge.to] - dist[vertex];\n            assert(T(0)\
    \ <= extra);\n            int node = heap_pool.make_node(extra, edge.to);\n  \
    \          local_heap[vertex] = heap_pool.meld_mutable(local_heap[vertex], node);\n\
    \        }\n    }\n\n    std::vector<int> path_heap(n, -1);\n    for (int vertex\
    \ : order) {\n        int inherited = -1;\n        if (tree_edge[vertex] != -1)\
    \ inherited = path_heap[g[vertex][tree_edge[vertex]].to];\n        path_heap[vertex]\
    \ = heap_pool.meld_persistent(inherited, local_heap[vertex]);\n    }\n\n    std::vector<T>\
    \ result;\n    result.reserve(k);\n    result.push_back(dist[s]);\n    std::priority_queue<QueueEntry,\
    \ std::vector<QueueEntry>, std::greater<QueueEntry>> candidates;\n    if (path_heap[s]\
    \ != -1) {\n        candidates.emplace(dist[s] + heap_pool[path_heap[s]].key,\
    \ path_heap[s]);\n    }\n    while (int(result.size()) < k && !candidates.empty())\
    \ {\n        auto [cost, node_index] = candidates.top();\n        candidates.pop();\n\
    \        result.push_back(cost);\n        const auto& node = heap_pool[node_index];\n\
    \        if (node.left != -1) {\n            candidates.emplace(cost - node.key\
    \ + heap_pool[node.left].key, node.left);\n        }\n        if (node.right !=\
    \ -1) {\n            candidates.emplace(cost - node.key + heap_pool[node.right].key,\
    \ node.right);\n        }\n        int next_heap = path_heap[node.to];\n     \
    \   if (next_heap != -1) {\n            candidates.emplace(cost + heap_pool[next_heap].key,\
    \ next_heap);\n        }\n    }\n    return result;\n}\n\n}  // namespace graph\n\
    }  // namespace m1une\n\n\n#line 1 \"graph/labeled_bfs.hpp\"\n\n\n\n#line 8 \"\
    graph/labeled_bfs.hpp\"\n\n#line 10 \"graph/labeled_bfs.hpp\"\n\nnamespace m1une::graph\
    \ {\n\ntemplate <class T>\nstruct LexicographicBfsResult : BfsResult {\n    std::vector<int>\
    \ order, rank;\n    std::vector<T> last_label;\n};\n\ntemplate <class T>\nLexicographicBfsResult<T>\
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
    \ m1une::graph\n\n\n#line 1 \"graph/warshall_floyd.hpp\"\n\n\n\n#line 8 \"graph/warshall_floyd.hpp\"\
    \n\n#line 10 \"graph/warshall_floyd.hpp\"\n\nnamespace m1une {\nnamespace graph\
    \ {\n\ntemplate <class T>\nstd::vector<std::vector<T>> warshall_floyd(std::vector<std::vector<T>>\
    \ dist,\n                                           T inf = std::numeric_limits<T>::max()\
    \ / T(4)) {\n    int n = int(dist.size());\n    for (int k = 0; k < n; k++) {\n\
    \        for (int i = 0; i < n; i++) {\n            if (dist[i][k] == inf) continue;\n\
    \            for (int j = 0; j < n; j++) {\n                if (dist[k][j] ==\
    \ inf) continue;\n                T nd = dist[i][k] + dist[k][j];\n          \
    \      if (dist[i][j] == inf || nd < dist[i][j]) dist[i][j] = nd;\n          \
    \  }\n        }\n    }\n    return dist;\n}\n\ntemplate <class T>\nstd::vector<std::vector<T>>\
    \ warshall_floyd(const Graph<T>& g, T inf = std::numeric_limits<T>::max() / T(4))\
    \ {\n    int n = g.size();\n    std::vector<std::vector<T>> dist(n, std::vector<T>(n,\
    \ inf));\n    for (int i = 0; i < n; i++) dist[i][i] = T(0);\n    for (int v =\
    \ 0; v < n; v++) {\n        for (const auto& e : g[v]) {\n            if (!e.alive)\
    \ continue;\n            if (dist[e.from][e.to] == inf || e.cost < dist[e.from][e.to])\
    \ {\n                dist[e.from][e.to] = e.cost;\n            }\n        }\n\
    \    }\n    return warshall_floyd(std::move(dist), inf);\n}\n\ntemplate <class\
    \ T>\nbool warshall_floyd_add_directed_edge(std::vector<std::vector<T>>& dist,\
    \ int from, int to, T cost,\n                                      T inf = std::numeric_limits<T>::max()\
    \ / T(4)) {\n    int n = int(dist.size());\n    assert(0 <= from && from < n);\n\
    \    assert(0 <= to && to < n);\n\n    std::vector<T> to_from(n), from_to(n);\n\
    \    for (int i = 0; i < n; i++) {\n        to_from[i] = dist[i][from];\n    \
    \    from_to[i] = dist[to][i];\n    }\n\n    bool updated = false;\n    for (int\
    \ i = 0; i < n; i++) {\n        if (to_from[i] == inf) continue;\n        for\
    \ (int j = 0; j < n; j++) {\n            if (from_to[j] == inf) continue;\n  \
    \          T nd = to_from[i] + cost + from_to[j];\n            if (dist[i][j]\
    \ == inf || nd < dist[i][j]) {\n                dist[i][j] = nd;\n           \
    \     updated = true;\n            }\n        }\n    }\n    return updated;\n\
    }\n\ntemplate <class T>\nbool warshall_floyd_add_undirected_edge(std::vector<std::vector<T>>&\
    \ dist, int u, int v, T cost,\n                                        T inf =\
    \ std::numeric_limits<T>::max() / T(4)) {\n    int n = int(dist.size());\n   \
    \ assert(0 <= u && u < n);\n    assert(0 <= v && v < n);\n\n    std::vector<T>\
    \ to_u(n), from_u(n), to_v(n), from_v(n);\n    for (int i = 0; i < n; i++) {\n\
    \        to_u[i] = dist[i][u];\n        from_u[i] = dist[u][i];\n        to_v[i]\
    \ = dist[i][v];\n        from_v[i] = dist[v][i];\n    }\n\n    bool updated =\
    \ false;\n    for (int i = 0; i < n; i++) {\n        for (int j = 0; j < n; j++)\
    \ {\n            if (to_u[i] != inf && from_v[j] != inf) {\n                T\
    \ nd = to_u[i] + cost + from_v[j];\n                if (dist[i][j] == inf || nd\
    \ < dist[i][j]) {\n                    dist[i][j] = nd;\n                    updated\
    \ = true;\n                }\n            }\n            if (to_v[i] != inf &&\
    \ from_u[j] != inf) {\n                T nd = to_v[i] + cost + from_u[j];\n  \
    \              if (dist[i][j] == inf || nd < dist[i][j]) {\n                 \
    \   dist[i][j] = nd;\n                    updated = true;\n                }\n\
    \            }\n        }\n    }\n    return updated;\n}\n\ntemplate <class T>\n\
    bool has_negative_cycle(const std::vector<std::vector<T>>& dist) {\n    int n\
    \ = int(dist.size());\n    for (int i = 0; i < n; i++) {\n        if (dist[i][i]\
    \ < T(0)) return true;\n    }\n    return false;\n}\n\n}  // namespace graph\n\
    }  // namespace m1une\n\n\n#line 1 \"graph/zero_one_bfs.hpp\"\n\n\n\n#line 9 \"\
    graph/zero_one_bfs.hpp\"\n\n#line 11 \"graph/zero_one_bfs.hpp\"\n\nnamespace m1une\
    \ {\nnamespace graph {\n\nstruct ZeroOneBfsResult {\n    std::vector<int> dist;\n\
    \    std::vector<int> parent;\n    std::vector<int> parent_edge;\n    int inf;\n\
    \    std::vector<char> reached;\n\n    bool reachable(int v) const {\n       \
    \ assert(0 <= v && v < int(dist.size()));\n        return reached[v];\n    }\n\
    \n    std::vector<int> path(int t) const {\n        assert(reachable(t));\n  \
    \      std::vector<int> result;\n        for (int v = t; v != -1; v = parent[v])\
    \ result.push_back(v);\n        std::reverse(result.begin(), result.end());\n\
    \        return result;\n    }\n};\n\ntemplate <class T>\nZeroOneBfsResult zero_one_bfs(const\
    \ Graph<T>& g, const std::vector<int>& sources,\n                            \
    \  int inf = std::numeric_limits<int>::max() / 2) {\n    int n = g.size();\n \
    \   ZeroOneBfsResult result;\n    result.dist.assign(n, inf);\n    result.parent.assign(n,\
    \ -1);\n    result.parent_edge.assign(n, -1);\n    result.inf = inf;\n    result.reached.assign(n,\
    \ false);\n\n    std::deque<int> deq;\n    for (int s : sources) {\n        assert(0\
    \ <= s && s < n);\n        if (result.reached[s]) continue;\n        result.reached[s]\
    \ = true;\n        result.dist[s] = 0;\n        deq.push_back(s);\n    }\n\n \
    \   while (!deq.empty()) {\n        int v = deq.front();\n        deq.pop_front();\n\
    \        for (const auto& e : g[v]) {\n            if (!e.alive) continue;\n \
    \           int w;\n            if (e.cost == T(0)) {\n                w = 0;\n\
    \            } else {\n                assert(e.cost == T(1));\n             \
    \   w = 1;\n            }\n            int nd = result.dist[v] + w;\n        \
    \    if (result.reached[e.to] && result.dist[e.to] <= nd) continue;\n        \
    \    result.reached[e.to] = true;\n            result.dist[e.to] = nd;\n     \
    \       result.parent[e.to] = v;\n            result.parent_edge[e.to] = e.id;\n\
    \            if (w == 0) {\n                deq.push_front(e.to);\n          \
    \  } else {\n                deq.push_back(e.to);\n            }\n        }\n\
    \    }\n\n    return result;\n}\n\ntemplate <class T>\nZeroOneBfsResult zero_one_bfs(const\
    \ Graph<T>& g, int s, int inf = std::numeric_limits<int>::max() / 2) {\n    return\
    \ zero_one_bfs(g, std::vector<int>{s}, inf);\n}\n\n}  // namespace graph\n}  //\
    \ namespace m1une\n\n\n#line 15 \"graph/shortest_path.hpp\"\n\n\n"
  code: '#ifndef M1UNE_GRAPH_SHORTEST_PATH_HPP

    #define M1UNE_GRAPH_SHORTEST_PATH_HPP 1


    #include "bellman_ford.hpp"

    #include "bfs.hpp"

    #include "colored_dijkstra.hpp"

    #include "cow_game.hpp"

    #include "dag_shortest_path.hpp"

    #include "dijkstra.hpp"

    #include "implicit_shortest_path.hpp"

    #include "k_shortest_walk.hpp"

    #include "labeled_bfs.hpp"

    #include "warshall_floyd.hpp"

    #include "zero_one_bfs.hpp"


    #endif  // M1UNE_GRAPH_SHORTEST_PATH_HPP

    '
  dependsOn:
  - graph/bellman_ford.hpp
  - graph/graph.hpp
  - graph/bfs.hpp
  - graph/colored_dijkstra.hpp
  - algo/sequence/two_best_by_color.hpp
  - graph/dijkstra.hpp
  - graph/cow_game.hpp
  - graph/dag_shortest_path.hpp
  - graph/topological_sort.hpp
  - graph/implicit_shortest_path.hpp
  - graph/k_shortest_walk.hpp
  - graph/labeled_bfs.hpp
  - graph/warshall_floyd.hpp
  - graph/zero_one_bfs.hpp
  isVerificationFile: false
  path: graph/shortest_path.hpp
  requiredBy:
  - graph/undirected.hpp
  - graph/all.hpp
  - graph/directed.hpp
  timestamp: '2026-12-24 23:54:53+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/graph_algorithms.test.cpp
documentation_of: graph/shortest_path.hpp
layout: document
title: Shortest Path
---

## Overview

`graph/shortest_path.hpp` includes shortest-path algorithms for `Graph<T>`
and a solver for systems of difference constraints.

Most of these algorithms are direction-respecting and can be used on directed
graphs as written or on undirected graphs built with `add_edge`. The exception
is `dag_shortest_path`, which is specifically for directed acyclic graphs.

## Choosing a Shortest Path Algorithm

Let $N$ count vertices and $M$ count stored edges, including inactive ones.
For distances from one source or the nearest of several sources, use the
first matching row. The bounds assume at most $N$ source entries.

| What do you know? | Call | Time |
| --- | --- | --- |
| The answer is the number of edges. | [`bfs`](https://m1une.github.io/m1une_library/graph/bfs.hpp) | $O(N+M)$ |
| Every active edge costs $0$ or $1$. | [`zero_one_bfs`](https://m1une.github.io/m1une_library/graph/zero_one_bfs.hpp) | $O(N+M)$ |
| The graph is a directed acyclic graph. Costs may be negative. | [`dag_shortest_path`](https://m1une.github.io/m1une_library/graph/dag_shortest_path.hpp) | $O(N+M)$ |
| Each start has its own initial distance and edges are nonnegative. | [`dijkstra_with_initial_distances`](https://m1une.github.io/m1une_library/graph/dijkstra.hpp#different-starting-costs) | $O((N+M)\log N)$ |
| All active edge costs are nonnegative. | [`dijkstra`](https://m1une.github.io/m1une_library/graph/dijkstra.hpp) | $O((N+M)\log N)$ |
| Negative edges are possible and cycles are allowed. | [`bellman_ford`](https://m1une.github.io/m1une_library/graph/bellman_ford.hpp) | $O(N(N+M))$ |

All the calls in this table accept a vector of sources. One call gives the minimum distance
over the sources at each vertex. To keep separate distances for each source,
run once per distinct source.

### Many source-target queries

For $S$ distinct sources and nonnegative costs, compare $S$ Dijkstra runs
with [`warshall_floyd(g)`](https://m1une.github.io/m1une_library/graph/warshall_floyd.hpp).
The latter takes $O(N^3+M)$ time and $O(N^2)$ space, then answers each pair
in $O(1)$. It also accepts negative edges. If all queries are known in advance,
grouping by source lets you discard each Dijkstra result after answering its
queries.

### Generating moves during a search

Use [implicit shortest paths](https://m1une.github.io/m1une_library/graph/implicit_shortest_path.hpp) for transitions computed on demand.
With integer IDs, call `implicit_bfs(n, sources, expand)`. For states like
`std::pair<int, int>`, `sparse_bfs<State>(sources, expand)` returns a map of
visited positions. The `_to` variants stop at one target. For a board,
[Grid](https://m1une.github.io/m1une_library/graph/grid.hpp) handles four or eight directions directly.

### Reading the result

* Use `reachable(v)` before reading `dist[v]`. The default Dijkstra overload
  leaves unreachable distances at `T()`, which can also be a valid distance.
* `dag_shortest_path` returns `std::nullopt` for a cycle anywhere in the
  active graph, even outside the source component.
* For Bellman-Ford, also check `affected_by_negative_cycle(v)` before using
  the distance or restoring a path. A reachable negative cycle affects only
  vertices reachable from it. For an all-pairs matrix, `has_negative_cycle(dist)`
  detects a negative cycle anywhere in the graph.

### Special queries

* For the nearest source after excluding one source color at each destination,
  use [`dijkstra_by_color`](https://m1une.github.io/m1une_library/graph/colored_dijkstra.hpp).
* For the smallest label sequence among minimum-hop paths or a ban on
  consecutive equal edge colors, use [labeled BFS](https://m1une.github.io/m1une_library/graph/labeled_bfs.hpp).
* [`k_shortest_walk`](https://m1une.github.io/m1une_library/graph/k_shortest_walk.hpp) lists walk lengths with
  nonnegative costs. Vertices and edges may repeat, and ties count separately.
* [`CowGame`](https://m1une.github.io/m1une_library/graph/cow_game.hpp) solves difference constraints such as
  $x_a-x_b\le c$ and checks feasibility across all components.
* For a fixed shortest path in an undirected graph with strictly positive
  costs, use [replacement paths](https://m1une.github.io/m1une_library/graph/replacement_paths.hpp) to evaluate
  one failed path edge or vertex at a time. Include
  `graph/replacement_paths.hpp` separately.

## Included Headers

| Header | Graph orientation | Contents |
| --- | --- | --- |
| [`graph/implicit_shortest_path.hpp`](https://m1une.github.io/m1une_library/graph/implicit_shortest_path.hpp) | Generated directed edges | Distance-only BFS, 0-1 BFS and Dijkstra for integer IDs or sparse states, with early exit for target queries. |
| [`graph/bfs.hpp`](https://m1une.github.io/m1une_library/graph/bfs.hpp) | Direction-respecting | Shortest paths by number of edges. |
| [`graph/zero_one_bfs.hpp`](https://m1une.github.io/m1une_library/graph/zero_one_bfs.hpp) | Direction-respecting | Shortest paths with edge costs `0` or `1`. |
| [`graph/dag_shortest_path.hpp`](https://m1une.github.io/m1une_library/graph/dag_shortest_path.hpp) | Directed DAG only | Shortest paths in a DAG, including negative edge costs. |
| [`graph/dijkstra.hpp`](https://m1une.github.io/m1une_library/graph/dijkstra.hpp) | Direction-respecting | Non-negative weighted shortest paths. |
| [`graph/k_shortest_walk.hpp`](https://m1une.github.io/m1une_library/graph/k_shortest_walk.hpp) | Direction-respecting | The first `k` walk lengths with non-negative edge costs. |
| [`graph/bellman_ford.hpp`](https://m1une.github.io/m1une_library/graph/bellman_ford.hpp) | Direction-respecting | Shortest paths with negative edges. |
| [`graph/colored_dijkstra.hpp`](https://m1une.github.io/m1une_library/graph/colored_dijkstra.hpp) | Direction-respecting | Nearest source with one forbidden source color. |
| [`graph/cow_game.hpp`](https://m1une.github.io/m1une_library/graph/cow_game.hpp) | Difference constraints | Feasibility, assignments, and tight bounds for difference inequalities. |
| [`graph/labeled_bfs.hpp`](https://m1une.github.io/m1une_library/graph/labeled_bfs.hpp) | Direction-respecting | Minimum hops with lexicographic labels or different consecutive colors. |
| [`graph/warshall_floyd.hpp`](https://m1une.github.io/m1une_library/graph/warshall_floyd.hpp) | Direction-respecting | All-pairs shortest paths. |

## Complexity

This header is an include bundle and provides no runtime operation by itself.
See the included algorithm pages for public interfaces and complexities.
