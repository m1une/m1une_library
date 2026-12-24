---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: graph/dijkstra.hpp
    title: Dijkstra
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
    path: graph/grid.hpp
    title: Grid
  - icon: ':heavy_check_mark:'
    path: graph/shortest_path.hpp
    title: Shortest Path
  - icon: ':heavy_check_mark:'
    path: graph/undirected.hpp
    title: Undirected Graph Algorithms
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/graph/bfs.test.cpp
    title: verify/graph/bfs.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/graph_algorithms.test.cpp
    title: verify/graph/graph_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/grid_bfs.test.cpp
    title: verify/graph/grid_bfs.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/implicit_shortest_path.test.cpp
    title: verify/graph/implicit_shortest_path.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/range_edge_graph.test.cpp
    title: verify/graph/range_edge_graph.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"graph/implicit_shortest_path.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <deque>\n#include <limits>\n\
    #include <map>\n#include <queue>\n#include <type_traits>\n#include <utility>\n\
    #include <vector>\n\n#line 1 \"graph/dijkstra.hpp\"\n\n\n\n#line 8 \"graph/dijkstra.hpp\"\
    \n\n#line 1 \"graph/graph.hpp\"\n\n\n\n#line 5 \"graph/graph.hpp\"\n#include <array>\n\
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
    \ namespace graph\n}  // namespace m1une\n\n\n#line 10 \"graph/dijkstra.hpp\"\n\
    \nnamespace m1une {\nnamespace graph {\n\ntemplate <class T>\nstruct DijkstraResult\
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
    }\n\n}  // namespace graph\n}  // namespace m1une\n\n\n#line 16 \"graph/implicit_shortest_path.hpp\"\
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
    \n\n"
  code: "#ifndef M1UNE_GRAPH_IMPLICIT_SHORTEST_PATH_HPP\n#define M1UNE_GRAPH_IMPLICIT_SHORTEST_PATH_HPP\
    \ 1\n\n#include <algorithm>\n#include <cassert>\n#include <cstdint>\n#include\
    \ <deque>\n#include <limits>\n#include <map>\n#include <queue>\n#include <type_traits>\n\
    #include <utility>\n#include <vector>\n\n#include \"dijkstra.hpp\"\n\nnamespace\
    \ m1une::graph {\n\nnamespace implicit_detail {\n\n// Only the current and next\
    \ layer are needed. A target query never allocates\n// an all-vertices distance\
    \ table.\ntemplate <bool Target, class Expand, class Start>\nauto layers(int n,\
    \ const std::vector<int>& sources, int target, Expand& expand,\n            int\
    \ limit, Start allowed) {\n    assert(n >= 0 && limit >= 0);\n    if constexpr\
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
    \n#endif  // M1UNE_GRAPH_IMPLICIT_SHORTEST_PATH_HPP\n"
  dependsOn:
  - graph/dijkstra.hpp
  - graph/graph.hpp
  isVerificationFile: false
  path: graph/implicit_shortest_path.hpp
  requiredBy:
  - graph/undirected.hpp
  - graph/shortest_path.hpp
  - graph/all.hpp
  - graph/grid.hpp
  - graph/directed.hpp
  timestamp: '2026-12-24 23:54:53+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/graph_algorithms.test.cpp
  - verify/graph/implicit_shortest_path.test.cpp
  - verify/graph/bfs.test.cpp
  - verify/graph/grid_bfs.test.cpp
documentation_of: graph/implicit_shortest_path.hpp
layout: document
title: Implicit Shortest Paths
---

## Overview

Generate outgoing edges as the search visits each state. Use the
`implicit_*` functions for integer IDs in `[0,n)` and the `sparse_*`
functions for ordered keys such as pairs or tuples. For regular grids the
[Grid helpers](https://m1une.github.io/m1une_library/graph/grid.hpp)
also handle boundaries, obstacles and path recovery.

All functions are in `m1une::graph`. Each calls `expand(v, add)`. Call
`add(to)` for unit edges or `add(to, cost)` for weighted edges. Use `add`
only inside this callback. Parallel edges, self-loops and duplicate starts
are supported. All sources start at distance zero.

* BFS minimizes the number of edges. The optional dense limit is inclusive
  and must be nonnegative.
* 0-1 BFS accepts costs 0 and 1. Dijkstra accepts finite nonnegative costs
  representable in a signed numeric type `T` with a specialized
  `std::numeric_limits`. Choose `T` wide enough for the distances you need.
  Relaxations that exceed its maximum are skipped.
* Dense searches return a distance vector with -1 for unreachable vertices.
  Sparse searches return a map containing only reached states. Keys must be
  copyable with a strict weak ordering under `std::less<State>`.
* A `_to` call stops when the target distance is final and returns that distance,
  or -1 if unreachable. The search must terminate. In particular, unrestricted
  searches require a finite reachable set.

## Generating transitions

Find the minimum number of increments or doublings. The target query uses
a visited bit per ID and two BFS layers.

<!-- verify-run -->
```cpp
#include "graph/implicit_shortest_path.hpp"
#include <cassert>

int main() {
    int n = 30;
    auto step = [&](int v, auto add) {
        if (v + 1 < n) add(v + 1);
        if (v * 2 < n) add(v * 2);
    };
    assert(m1une::graph::implicit_bfs_to(n, {1}, 10, step) == 4);
    auto dist = m1une::graph::implicit_bfs(n, {1}, step, 2);
    assert(dist[4] == 2 && dist[10] == -1);
}
```

With a pair as state, there is no need to encode positions and remaining
coupons into integer IDs. Each step costs five unless a coupon is spent.

<!-- verify-run -->
```cpp
#include "graph/implicit_shortest_path.hpp"
#include <cassert>
#include <utility>

int main() {
    using State = std::pair<int, int>;
    auto move = [](State s, auto add) {
        auto [x, coupons] = s;
        if (x == 3) return;
        add({x + 1, coupons}, 5);
        if (coupons) add({x + 1, coupons - 1}, 0);
    };
    auto d = m1une::graph::sparse_dijkstra<State>({State{0, 1}}, move);
    assert(d.at({3, 0}) == 10);
}
```

## Dense IDs

Let $K$ count source entries and $M$ count generated edges. The bounds assume
constant work per vertex and edge in the callback. All searches use $O(n)$
extra space. Dijkstra keeps at most one heap entry per vertex. Only a non-null
`path` argument allocates a parent array. It receives one shortest vertex path
including both endpoints, or an empty vector if no path exists.

| Signature | Result | Time |
| --- | --- | --- |
| `template <class Expand> std::vector<int> implicit_bfs(int n, const std::vector<int>& sources, Expand expand, int max_distance = std::numeric_limits<int>::max())` | Distance vector. | $O(n+M+K)$ |
| `template <class Expand> int implicit_bfs_to(int n, const std::vector<int>& sources, int target, Expand expand, int max_distance = std::numeric_limits<int>::max())` | Target distance. | $O(n+M+K)$ |
| `template <class Expand> std::vector<int> implicit_zero_one_bfs(int n, const std::vector<int>& sources, Expand expand)` | Distance vector. | $O(n+M+K)$ |
| `template <class Expand> int implicit_zero_one_bfs_to(int n, const std::vector<int>& sources, int target, Expand expand, std::vector<int>* path = nullptr)` | Target distance and optional path. | $O(n+M+K)$ |
| `template <class T = long long, class Expand> std::vector<T> implicit_dijkstra(int n, const std::vector<int>& sources, Expand expand)` | Distance vector. | $O((n+M)\log(n+2)+K)$ |
| `template <class T = long long, class Expand> T implicit_dijkstra_to(int n, const std::vector<int>& sources, int target, Expand expand, std::vector<int>* path = nullptr)` | Target distance and optional path. | $O((n+M)\log(n+2)+K)$ |

## Sparse states

Let $V$ be the number of discovered states, $L=\log(V+2)$ and
$P=\log(M+K+2)$. The times assume constant-cost key comparisons and copies.
BFS and 0-1 BFS use $O(V)$ extra space. Dijkstra stores the keys once in
the map and may queue multiple tentative distances, using $O(V+M)$ space.

| Signature | Result | Time |
| --- | --- | --- |
| `template <class State, class Expand> std::map<State, int> sparse_bfs(const std::vector<State>& sources, Expand expand)` | Reached states. | $O((K+M)L)$ |
| `template <class State, class Expand> int sparse_bfs_to(const std::vector<State>& sources, const State& target, Expand expand)` | Target distance. | $O((K+M)L)$ |
| `template <class State, class Expand> std::map<State, int> sparse_zero_one_bfs(const std::vector<State>& sources, Expand expand)` | Reached states. | $O((K+M)L)$ |
| `template <class State, class Expand> int sparse_zero_one_bfs_to(const std::vector<State>& sources, const State& target, Expand expand)` | Target distance. | $O((K+M)L)$ |
| `template <class State, class T = long long, class Expand> std::map<State, T> sparse_dijkstra(const std::vector<State>& sources, Expand expand)` | Reached states. | $O((K+M)P)$ |
| `template <class State, class T = long long, class Expand> T sparse_dijkstra_to(const std::vector<State>& sources, const State& target, Expand expand)` | Target distance. | $O((K+M)P)$ |
