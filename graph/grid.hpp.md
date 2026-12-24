---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: graph/dijkstra.hpp
    title: Dijkstra
  - icon: ':heavy_check_mark:'
    path: graph/graph.hpp
    title: Graph
  - icon: ':heavy_check_mark:'
    path: graph/implicit_shortest_path.hpp
    title: Implicit Shortest Paths
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: graph/all.hpp
    title: Graph All
  - icon: ':heavy_check_mark:'
    path: graph/undirected.hpp
    title: Undirected Graph Algorithms
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/graph/graph_algorithms.test.cpp
    title: verify/graph/graph_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/grid_bfs.test.cpp
    title: verify/graph/grid_bfs.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/range_edge_graph.test.cpp
    title: verify/graph/range_edge_graph.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"graph/grid.hpp\"\n\n\n\n#include <algorithm>\n#include <array>\n\
    #include <cassert>\n#include <limits>\n#include <optional>\n#include <type_traits>\n\
    #include <utility>\n#include <vector>\n\n#line 1 \"graph/graph.hpp\"\n\n\n\n#line\
    \ 10 \"graph/graph.hpp\"\n\nnamespace m1une {\nnamespace graph {\n\ntemplate <class\
    \ T = int>\nstruct Edge {\n    using cost_type = T;\n\n    int from;\n    int\
    \ to;\n    T cost;\n    int id;\n    bool alive;\n\n    Edge() : from(-1), to(-1),\
    \ cost(T()), id(-1), alive(true) {}\n    Edge(int from_, int to_, T cost_ = T(1),\
    \ int id_ = -1, bool alive_ = true)\n        : from(from_), to(to_), cost(cost_),\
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
    \ namespace graph\n}  // namespace m1une\n\n\n#line 1 \"graph/implicit_shortest_path.hpp\"\
    \n\n\n\n#line 6 \"graph/implicit_shortest_path.hpp\"\n#include <cstdint>\n#include\
    \ <deque>\n#line 9 \"graph/implicit_shortest_path.hpp\"\n#include <map>\n#include\
    \ <queue>\n#line 14 \"graph/implicit_shortest_path.hpp\"\n\n#line 1 \"graph/dijkstra.hpp\"\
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
    \n\n#line 15 \"graph/grid.hpp\"\n\nnamespace m1une {\nnamespace graph {\n\nstruct\
    \ GridComponents {\n    int count;\n    std::vector<int> id;\n};\n\nstruct Grid\
    \ {\n   private:\n    int _h;\n    int _w;\n\n    template <bool Eight, class\
    \ F>\n    void neighbors(int v, F f) const {\n        auto [i, j] = pos(v);\n\
    \        auto step = [&](int x, int y) { f(i, j, x, y); };\n        if constexpr\
    \ (Eight) for_each_adj8(i, j, step);\n        else for_each_adj4(i, j, step);\n\
    \    }\n\n    template <bool Eight, bool Target, bool Directed, class F>\n   \
    \ auto search(const std::vector<int>& sources, int target, F& rule, int limit)\
    \ const {\n        auto allowed = [&](int s) {\n            if constexpr (Directed)\
    \ return true;\n            else {\n                auto [i, j] = pos(s);\n  \
    \              return bool(rule(i, j));\n            }\n        };\n        auto\
    \ expand = [&](int v, auto add) {\n            neighbors<Eight>(v, [&](int i,\
    \ int j, int x, int y) {\n                if constexpr (Directed) {\n        \
    \            if (rule(i, j, x, y)) add(id(x, y));\n                } else {\n\
    \                    if (rule(x, y)) add(id(x, y));\n                }\n     \
    \       });\n        };\n        return implicit_detail::layers<Target>(size(),\
    \ sources, target, expand, limit, allowed);\n    }\n\n    template <bool Eight,\
    \ bool Binary, bool Target, class T, class Cost>\n    auto weighted(const std::vector<int>&\
    \ sources, int target, Cost& cost,\n                  std::vector<int>* path)\
    \ const {\n        auto expand = [&](int v, auto add) {\n            neighbors<Eight>(v,\
    \ [&](int i, int j, int x, int y) {\n                std::optional<T> weight =\
    \ cost(i, j, x, y);\n                if (weight) add(id(x, y), *weight);\n   \
    \         });\n        };\n        return implicit_detail::weighted<Binary, Target,\
    \ T>(size(), sources, target, expand, path);\n    }\n\n    template <bool Eight,\
    \ class Passable>\n    GridComponents components(Passable& passable) const {\n\
    \        GridComponents result{0, std::vector<int>(size(), -1)};\n        std::vector<int>\
    \ stack;\n        for (int s = 0; s < size(); ++s) {\n            auto [i, j]\
    \ = pos(s);\n            if (result.id[s] != -1 || !passable(i, j)) continue;\n\
    \            int label = result.count++;\n            result.id[s] = label;\n\
    \            stack.push_back(s);\n            while (!stack.empty()) {\n     \
    \           int v = stack.back();\n                stack.pop_back();\n       \
    \         neighbors<Eight>(v, [&](int, int, int x, int y) {\n                \
    \    int u = id(x, y);\n                    if (result.id[u] != -1 || !passable(x,\
    \ y)) return;\n                    result.id[u] = label;\n                   \
    \ stack.push_back(u);\n                });\n            }\n        }\n       \
    \ return result;\n    }\n\n    struct AllowAll {\n        bool operator()(int,\
    \ int, int, int) const { return true; }\n    };\n\n    // Follow decreasing BFS\
    \ distances, checking directed edges forward.\n    template <bool Eight, class\
    \ CanMove>\n    std::vector<int> restore(const std::vector<int>& dist, int t,\
    \ CanMove& can_move) const {\n        assert(int(dist.size()) == size() && 0 <=\
    \ t && t < size());\n        if (dist[t] < 0) return {};\n        std::vector<int>\
    \ path{t};\n        while (dist[t] > 0) {\n            int prev = -1;\n      \
    \      neighbors<Eight>(t, [&](int i, int j, int x, int y) {\n               \
    \ int u = id(x, y);\n                if (prev == -1 && dist[u] == dist[t] - 1\
    \ && can_move(x, y, i, j)) prev = u;\n            });\n            if (prev ==\
    \ -1) return {};\n            path.push_back(prev);\n            t = prev;\n \
    \       }\n        std::reverse(path.begin(), path.end());\n        return path;\n\
    \    }\n\n   public:\n    static constexpr std::array<int, 4> di4 = {-1, 0, 1,\
    \ 0};\n    static constexpr std::array<int, 4> dj4 = {0, 1, 0, -1};\n    static\
    \ constexpr std::array<int, 8> di8 = {-1, -1, -1, 0, 0, 1, 1, 1};\n    static\
    \ constexpr std::array<int, 8> dj8 = {-1, 0, 1, -1, 1, -1, 0, 1};\n\n    Grid()\
    \ : _h(0), _w(0) {}\n    Grid(int h, int w) : _h(h), _w(w) {\n        assert(0\
    \ <= h);\n        assert(0 <= w);\n        assert(1LL * h * w <= std::numeric_limits<int>::max());\n\
    \    }\n\n    int height() const {\n        return _h;\n    }\n\n    int width()\
    \ const {\n        return _w;\n    }\n\n    int size() const {\n        return\
    \ _h * _w;\n    }\n\n    bool empty() const {\n        return size() == 0;\n \
    \   }\n\n    bool inside(int i, int j) const {\n        return 0 <= i && i < _h\
    \ && 0 <= j && j < _w;\n    }\n\n    int id(int i, int j) const {\n        assert(inside(i,\
    \ j));\n        return i * _w + j;\n    }\n\n    std::pair<int, int> pos(int v)\
    \ const {\n        assert(0 <= v && v < size());\n        return {v / _w, v %\
    \ _w};\n    }\n\n    template <class F>\n    void for_each_adj4(int i, int j,\
    \ F&& f) const {\n        assert(inside(i, j));\n        for (int k = 0; k < 4;\
    \ k++) {\n            int ni = i + di4[k], nj = j + dj4[k];\n            if (inside(ni,\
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
    \ const {\n        return search<false, false, false>(sources, -1, passable, max_distance);\n\
    \    }\n\n    template <class CanMove>\n    std::vector<int> bfs4_if(const std::vector<int>&\
    \ sources, CanMove can_move,\n                             int max_distance =\
    \ std::numeric_limits<int>::max()) const {\n        return search<false, false,\
    \ true>(sources, -1, can_move, max_distance);\n    }\n\n    template <class Rule>\n\
    \    int bfs4_to(const std::vector<int>& sources, int target, Rule rule,\n   \
    \             int max_distance = std::numeric_limits<int>::max()) const {\n  \
    \      constexpr bool directed = std::is_invocable_v<Rule&, int, int, int, int>;\n\
    \        return search<false, true, directed>(sources, target, rule, max_distance);\n\
    \    }\n\n    template <class CanMove = AllowAll>\n    std::vector<int> restore_path4(const\
    \ std::vector<int>& dist, int target,\n                                   CanMove\
    \ can_move = {}) const {\n        return restore<false>(dist, target, can_move);\n\
    \    }\n\n    template <class Passable>\n    GridComponents components4(Passable\
    \ passable) const {\n        return components<false>(passable);\n    }\n\n  \
    \  template <class Cost>\n    std::vector<int> zero_one_bfs4(const std::vector<int>&\
    \ sources, Cost cost) const {\n        return weighted<false, true, false, int>(sources,\
    \ -1, cost, nullptr);\n    }\n\n    template <class Cost>\n    int zero_one_bfs4_to(const\
    \ std::vector<int>& sources, int target, Cost cost,\n                        \
    \ std::vector<int>* path = nullptr) const {\n        return weighted<false, true,\
    \ true, int>(sources, target, cost, path);\n    }\n\n    template <class T = long\
    \ long, class Cost>\n    std::vector<T> dijkstra4(const std::vector<int>& sources,\
    \ Cost cost) const {\n        return weighted<false, false, false, T>(sources,\
    \ -1, cost, nullptr);\n    }\n\n    template <class T = long long, class Cost>\n\
    \    T dijkstra4_to(const std::vector<int>& sources, int target, Cost cost,\n\
    \                         std::vector<int>* path = nullptr) const {\n        return\
    \ weighted<false, false, true, T>(sources, target, cost, path);\n    }\n\n   \
    \ template <class Passable>\n    std::vector<int> bfs8(const std::vector<int>&\
    \ sources, Passable passable,\n                          int max_distance = std::numeric_limits<int>::max())\
    \ const {\n        return search<true, false, false>(sources, -1, passable, max_distance);\n\
    \    }\n\n    template <class CanMove>\n    std::vector<int> bfs8_if(const std::vector<int>&\
    \ sources, CanMove can_move,\n                             int max_distance =\
    \ std::numeric_limits<int>::max()) const {\n        return search<true, false,\
    \ true>(sources, -1, can_move, max_distance);\n    }\n\n    template <class Rule>\n\
    \    int bfs8_to(const std::vector<int>& sources, int target, Rule rule,\n   \
    \             int max_distance = std::numeric_limits<int>::max()) const {\n  \
    \      constexpr bool directed = std::is_invocable_v<Rule&, int, int, int, int>;\n\
    \        return search<true, true, directed>(sources, target, rule, max_distance);\n\
    \    }\n\n    template <class CanMove = AllowAll>\n    std::vector<int> restore_path8(const\
    \ std::vector<int>& dist, int target,\n                                   CanMove\
    \ can_move = {}) const {\n        return restore<true>(dist, target, can_move);\n\
    \    }\n\n    template <class Passable>\n    GridComponents components8(Passable\
    \ passable) const {\n        return components<true>(passable);\n    }\n\n   \
    \ template <class Cost>\n    std::vector<int> zero_one_bfs8(const std::vector<int>&\
    \ sources, Cost cost) const {\n        return weighted<true, true, false, int>(sources,\
    \ -1, cost, nullptr);\n    }\n\n    template <class Cost>\n    int zero_one_bfs8_to(const\
    \ std::vector<int>& sources, int target, Cost cost,\n                        \
    \ std::vector<int>* path = nullptr) const {\n        return weighted<true, true,\
    \ true, int>(sources, target, cost, path);\n    }\n\n    template <class T = long\
    \ long, class Cost>\n    std::vector<T> dijkstra8(const std::vector<int>& sources,\
    \ Cost cost) const {\n        return weighted<true, false, false, T>(sources,\
    \ -1, cost, nullptr);\n    }\n\n    template <class T = long long, class Cost>\n\
    \    T dijkstra8_to(const std::vector<int>& sources, int target, Cost cost,\n\
    \                         std::vector<int>* path = nullptr) const {\n        return\
    \ weighted<true, false, true, T>(sources, target, cost, path);\n    }\n\n    Graph<int>\
    \ graph4() const {\n        return graph4([](int, int) { return true; });\n  \
    \  }\n\n    Graph<int> graph8() const {\n        return graph8([](int, int) {\
    \ return true; });\n    }\n\n    template <class Passable>\n    Graph<int> graph4(Passable\
    \ passable) const {\n        Graph<int> g(size());\n        for (int i = 0; i\
    \ < _h; i++) {\n            for (int j = 0; j < _w; j++) {\n                if\
    \ (!passable(i, j)) continue;\n                int v = id(i, j);\n           \
    \     for_each_adj4(i, j, [&](int ni, int nj) {\n                    if (!passable(ni,\
    \ nj)) return;\n                    int to = id(ni, nj);\n                   \
    \ if (v < to) g.add_edge(v, to);\n                });\n            }\n       \
    \ }\n        return g;\n    }\n\n    template <class Passable>\n    Graph<int>\
    \ graph8(Passable passable) const {\n        Graph<int> g(size());\n        for\
    \ (int i = 0; i < _h; i++) {\n            for (int j = 0; j < _w; j++) {\n   \
    \             if (!passable(i, j)) continue;\n                int v = id(i, j);\n\
    \                for_each_adj8(i, j, [&](int ni, int nj) {\n                 \
    \   if (!passable(ni, nj)) return;\n                    int to = id(ni, nj);\n\
    \                    if (v < to) g.add_edge(v, to);\n                });\n   \
    \         }\n        }\n        return g;\n    }\n};\n\n}  // namespace graph\n\
    }  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_GRAPH_GRID_HPP\n#define M1UNE_GRAPH_GRID_HPP 1\n\n#include\
    \ <algorithm>\n#include <array>\n#include <cassert>\n#include <limits>\n#include\
    \ <optional>\n#include <type_traits>\n#include <utility>\n#include <vector>\n\n\
    #include \"graph.hpp\"\n#include \"implicit_shortest_path.hpp\"\n\nnamespace m1une\
    \ {\nnamespace graph {\n\nstruct GridComponents {\n    int count;\n    std::vector<int>\
    \ id;\n};\n\nstruct Grid {\n   private:\n    int _h;\n    int _w;\n\n    template\
    \ <bool Eight, class F>\n    void neighbors(int v, F f) const {\n        auto\
    \ [i, j] = pos(v);\n        auto step = [&](int x, int y) { f(i, j, x, y); };\n\
    \        if constexpr (Eight) for_each_adj8(i, j, step);\n        else for_each_adj4(i,\
    \ j, step);\n    }\n\n    template <bool Eight, bool Target, bool Directed, class\
    \ F>\n    auto search(const std::vector<int>& sources, int target, F& rule, int\
    \ limit) const {\n        auto allowed = [&](int s) {\n            if constexpr\
    \ (Directed) return true;\n            else {\n                auto [i, j] = pos(s);\n\
    \                return bool(rule(i, j));\n            }\n        };\n       \
    \ auto expand = [&](int v, auto add) {\n            neighbors<Eight>(v, [&](int\
    \ i, int j, int x, int y) {\n                if constexpr (Directed) {\n     \
    \               if (rule(i, j, x, y)) add(id(x, y));\n                } else {\n\
    \                    if (rule(x, y)) add(id(x, y));\n                }\n     \
    \       });\n        };\n        return implicit_detail::layers<Target>(size(),\
    \ sources, target, expand, limit, allowed);\n    }\n\n    template <bool Eight,\
    \ bool Binary, bool Target, class T, class Cost>\n    auto weighted(const std::vector<int>&\
    \ sources, int target, Cost& cost,\n                  std::vector<int>* path)\
    \ const {\n        auto expand = [&](int v, auto add) {\n            neighbors<Eight>(v,\
    \ [&](int i, int j, int x, int y) {\n                std::optional<T> weight =\
    \ cost(i, j, x, y);\n                if (weight) add(id(x, y), *weight);\n   \
    \         });\n        };\n        return implicit_detail::weighted<Binary, Target,\
    \ T>(size(), sources, target, expand, path);\n    }\n\n    template <bool Eight,\
    \ class Passable>\n    GridComponents components(Passable& passable) const {\n\
    \        GridComponents result{0, std::vector<int>(size(), -1)};\n        std::vector<int>\
    \ stack;\n        for (int s = 0; s < size(); ++s) {\n            auto [i, j]\
    \ = pos(s);\n            if (result.id[s] != -1 || !passable(i, j)) continue;\n\
    \            int label = result.count++;\n            result.id[s] = label;\n\
    \            stack.push_back(s);\n            while (!stack.empty()) {\n     \
    \           int v = stack.back();\n                stack.pop_back();\n       \
    \         neighbors<Eight>(v, [&](int, int, int x, int y) {\n                \
    \    int u = id(x, y);\n                    if (result.id[u] != -1 || !passable(x,\
    \ y)) return;\n                    result.id[u] = label;\n                   \
    \ stack.push_back(u);\n                });\n            }\n        }\n       \
    \ return result;\n    }\n\n    struct AllowAll {\n        bool operator()(int,\
    \ int, int, int) const { return true; }\n    };\n\n    // Follow decreasing BFS\
    \ distances, checking directed edges forward.\n    template <bool Eight, class\
    \ CanMove>\n    std::vector<int> restore(const std::vector<int>& dist, int t,\
    \ CanMove& can_move) const {\n        assert(int(dist.size()) == size() && 0 <=\
    \ t && t < size());\n        if (dist[t] < 0) return {};\n        std::vector<int>\
    \ path{t};\n        while (dist[t] > 0) {\n            int prev = -1;\n      \
    \      neighbors<Eight>(t, [&](int i, int j, int x, int y) {\n               \
    \ int u = id(x, y);\n                if (prev == -1 && dist[u] == dist[t] - 1\
    \ && can_move(x, y, i, j)) prev = u;\n            });\n            if (prev ==\
    \ -1) return {};\n            path.push_back(prev);\n            t = prev;\n \
    \       }\n        std::reverse(path.begin(), path.end());\n        return path;\n\
    \    }\n\n   public:\n    static constexpr std::array<int, 4> di4 = {-1, 0, 1,\
    \ 0};\n    static constexpr std::array<int, 4> dj4 = {0, 1, 0, -1};\n    static\
    \ constexpr std::array<int, 8> di8 = {-1, -1, -1, 0, 0, 1, 1, 1};\n    static\
    \ constexpr std::array<int, 8> dj8 = {-1, 0, 1, -1, 1, -1, 0, 1};\n\n    Grid()\
    \ : _h(0), _w(0) {}\n    Grid(int h, int w) : _h(h), _w(w) {\n        assert(0\
    \ <= h);\n        assert(0 <= w);\n        assert(1LL * h * w <= std::numeric_limits<int>::max());\n\
    \    }\n\n    int height() const {\n        return _h;\n    }\n\n    int width()\
    \ const {\n        return _w;\n    }\n\n    int size() const {\n        return\
    \ _h * _w;\n    }\n\n    bool empty() const {\n        return size() == 0;\n \
    \   }\n\n    bool inside(int i, int j) const {\n        return 0 <= i && i < _h\
    \ && 0 <= j && j < _w;\n    }\n\n    int id(int i, int j) const {\n        assert(inside(i,\
    \ j));\n        return i * _w + j;\n    }\n\n    std::pair<int, int> pos(int v)\
    \ const {\n        assert(0 <= v && v < size());\n        return {v / _w, v %\
    \ _w};\n    }\n\n    template <class F>\n    void for_each_adj4(int i, int j,\
    \ F&& f) const {\n        assert(inside(i, j));\n        for (int k = 0; k < 4;\
    \ k++) {\n            int ni = i + di4[k], nj = j + dj4[k];\n            if (inside(ni,\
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
    \ const {\n        return search<false, false, false>(sources, -1, passable, max_distance);\n\
    \    }\n\n    template <class CanMove>\n    std::vector<int> bfs4_if(const std::vector<int>&\
    \ sources, CanMove can_move,\n                             int max_distance =\
    \ std::numeric_limits<int>::max()) const {\n        return search<false, false,\
    \ true>(sources, -1, can_move, max_distance);\n    }\n\n    template <class Rule>\n\
    \    int bfs4_to(const std::vector<int>& sources, int target, Rule rule,\n   \
    \             int max_distance = std::numeric_limits<int>::max()) const {\n  \
    \      constexpr bool directed = std::is_invocable_v<Rule&, int, int, int, int>;\n\
    \        return search<false, true, directed>(sources, target, rule, max_distance);\n\
    \    }\n\n    template <class CanMove = AllowAll>\n    std::vector<int> restore_path4(const\
    \ std::vector<int>& dist, int target,\n                                   CanMove\
    \ can_move = {}) const {\n        return restore<false>(dist, target, can_move);\n\
    \    }\n\n    template <class Passable>\n    GridComponents components4(Passable\
    \ passable) const {\n        return components<false>(passable);\n    }\n\n  \
    \  template <class Cost>\n    std::vector<int> zero_one_bfs4(const std::vector<int>&\
    \ sources, Cost cost) const {\n        return weighted<false, true, false, int>(sources,\
    \ -1, cost, nullptr);\n    }\n\n    template <class Cost>\n    int zero_one_bfs4_to(const\
    \ std::vector<int>& sources, int target, Cost cost,\n                        \
    \ std::vector<int>* path = nullptr) const {\n        return weighted<false, true,\
    \ true, int>(sources, target, cost, path);\n    }\n\n    template <class T = long\
    \ long, class Cost>\n    std::vector<T> dijkstra4(const std::vector<int>& sources,\
    \ Cost cost) const {\n        return weighted<false, false, false, T>(sources,\
    \ -1, cost, nullptr);\n    }\n\n    template <class T = long long, class Cost>\n\
    \    T dijkstra4_to(const std::vector<int>& sources, int target, Cost cost,\n\
    \                         std::vector<int>* path = nullptr) const {\n        return\
    \ weighted<false, false, true, T>(sources, target, cost, path);\n    }\n\n   \
    \ template <class Passable>\n    std::vector<int> bfs8(const std::vector<int>&\
    \ sources, Passable passable,\n                          int max_distance = std::numeric_limits<int>::max())\
    \ const {\n        return search<true, false, false>(sources, -1, passable, max_distance);\n\
    \    }\n\n    template <class CanMove>\n    std::vector<int> bfs8_if(const std::vector<int>&\
    \ sources, CanMove can_move,\n                             int max_distance =\
    \ std::numeric_limits<int>::max()) const {\n        return search<true, false,\
    \ true>(sources, -1, can_move, max_distance);\n    }\n\n    template <class Rule>\n\
    \    int bfs8_to(const std::vector<int>& sources, int target, Rule rule,\n   \
    \             int max_distance = std::numeric_limits<int>::max()) const {\n  \
    \      constexpr bool directed = std::is_invocable_v<Rule&, int, int, int, int>;\n\
    \        return search<true, true, directed>(sources, target, rule, max_distance);\n\
    \    }\n\n    template <class CanMove = AllowAll>\n    std::vector<int> restore_path8(const\
    \ std::vector<int>& dist, int target,\n                                   CanMove\
    \ can_move = {}) const {\n        return restore<true>(dist, target, can_move);\n\
    \    }\n\n    template <class Passable>\n    GridComponents components8(Passable\
    \ passable) const {\n        return components<true>(passable);\n    }\n\n   \
    \ template <class Cost>\n    std::vector<int> zero_one_bfs8(const std::vector<int>&\
    \ sources, Cost cost) const {\n        return weighted<true, true, false, int>(sources,\
    \ -1, cost, nullptr);\n    }\n\n    template <class Cost>\n    int zero_one_bfs8_to(const\
    \ std::vector<int>& sources, int target, Cost cost,\n                        \
    \ std::vector<int>* path = nullptr) const {\n        return weighted<true, true,\
    \ true, int>(sources, target, cost, path);\n    }\n\n    template <class T = long\
    \ long, class Cost>\n    std::vector<T> dijkstra8(const std::vector<int>& sources,\
    \ Cost cost) const {\n        return weighted<true, false, false, T>(sources,\
    \ -1, cost, nullptr);\n    }\n\n    template <class T = long long, class Cost>\n\
    \    T dijkstra8_to(const std::vector<int>& sources, int target, Cost cost,\n\
    \                         std::vector<int>* path = nullptr) const {\n        return\
    \ weighted<true, false, true, T>(sources, target, cost, path);\n    }\n\n    Graph<int>\
    \ graph4() const {\n        return graph4([](int, int) { return true; });\n  \
    \  }\n\n    Graph<int> graph8() const {\n        return graph8([](int, int) {\
    \ return true; });\n    }\n\n    template <class Passable>\n    Graph<int> graph4(Passable\
    \ passable) const {\n        Graph<int> g(size());\n        for (int i = 0; i\
    \ < _h; i++) {\n            for (int j = 0; j < _w; j++) {\n                if\
    \ (!passable(i, j)) continue;\n                int v = id(i, j);\n           \
    \     for_each_adj4(i, j, [&](int ni, int nj) {\n                    if (!passable(ni,\
    \ nj)) return;\n                    int to = id(ni, nj);\n                   \
    \ if (v < to) g.add_edge(v, to);\n                });\n            }\n       \
    \ }\n        return g;\n    }\n\n    template <class Passable>\n    Graph<int>\
    \ graph8(Passable passable) const {\n        Graph<int> g(size());\n        for\
    \ (int i = 0; i < _h; i++) {\n            for (int j = 0; j < _w; j++) {\n   \
    \             if (!passable(i, j)) continue;\n                int v = id(i, j);\n\
    \                for_each_adj8(i, j, [&](int ni, int nj) {\n                 \
    \   if (!passable(ni, nj)) return;\n                    int to = id(ni, nj);\n\
    \                    if (v < to) g.add_edge(v, to);\n                });\n   \
    \         }\n        }\n        return g;\n    }\n};\n\n}  // namespace graph\n\
    }  // namespace m1une\n\n#endif  // M1UNE_GRAPH_GRID_HPP\n"
  dependsOn:
  - graph/graph.hpp
  - graph/implicit_shortest_path.hpp
  - graph/dijkstra.hpp
  isVerificationFile: false
  path: graph/grid.hpp
  requiredBy:
  - graph/undirected.hpp
  - graph/all.hpp
  timestamp: '2026-12-24 23:54:53+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/graph_algorithms.test.cpp
  - verify/graph/grid_bfs.test.cpp
documentation_of: graph/grid.hpp
layout: document
title: Grid
---

## Overview

`Grid` is a helper for treating an `H x W` grid as a graph with `H * W`
vertices. It centralizes the standard conversion:

```cpp
id(i, j) = i * W + j
pos(v) = {v / W, v % W}
```

Use it when a problem gives cells as `(i, j)` but graph algorithms expect a
single vertex id.

Blocked cells are not compressed away by the graph builders. The generated
graph always has `H * W` vertices, so `grid.id(i, j)` remains valid and stable
for every cell. Blocked cells simply become isolated if you use a passable
predicate.

Both dimensions must be nonnegative. The cell count and the number of
edges in a generated graph must each fit in `int`.

## Direct grid BFS

Use `bfs4` or `bfs8` for distances without building edges or parent arrays.
Supply cell IDs and a predicate `passable(row, col)`. Duplicate and blocked
starts are ignored. Index the result by `id(i,j)`. A distance of -1 means
blocked, unreachable or farther than the inclusive nonnegative limit.
Both searches use O(HW) space. K denotes the number of supplied starts.

<!-- verify-run -->
```cpp
#include "graph/grid.hpp"
#include <cassert>
int main() {
    m1une::graph::Grid g(3, 4);
    auto open = [](int i, int j) { return i != 1 || j != 1; };
    auto d = g.bfs4({g.id(0, 0), g.id(2, 3)}, open, 1);
    assert(d[g.id(2, 2)] == 1 && d[g.id(0, 2)] == -1);
}
```

## Choosing a search

Use `bfs4_if` or `bfs8_if` when a step depends on **both** cells.
The callback `can_move(i,j,x,y)` receives the current row and column and
the destination row and column. The starting IDs are accepted as given.
For `bfs4_to` and `bfs8_to` pass either this four-argument rule or a
two-argument passability predicate. The latter filters the starts as well.
These target searches store one visited bit per cell and two BFS layers.

For BFS, `restore_path4` and `restore_path8` walk backwards through distances
that decrease by one. Use the same movement rule for directed searches.
For ordinary passability the distance vector already identifies blocked cells.
The returned IDs run from one of the sources to the target, inclusive.
An unreachable target or missing predecessor yields an empty path.

<!-- verify-run -->
```cpp
#include "graph/grid.hpp"
#include <cassert>

int main() {
    m1une::graph::Grid g(2, 3);
    auto east = [](int, int j, int, int y) { return y > j; };
    auto d = g.bfs4_if({0}, east);
    auto path = g.restore_path4(d, 2, east);
    assert(path == std::vector<int>({0, 1, 2}));
    assert(g.bfs4_to({2}, 0, east) == -1);
    auto [count, id] = g.components4([](int, int j) { return j != 1; });
    assert(count == 2 && id[1] == -1 && id[2] == id[5]);
}
```

## Weighted moves

Use `cost(i,j,x,y)` to return the cost of a directed move. Return a number
when all moves are allowed, or a `std::optional<T>` with `std::nullopt` for
forbidden moves. Starts are accepted as given. Use 0 or 1 for 0-1 BFS and
finite nonnegative weights for Dijkstra. Choose a signed numeric distance
type that can represent all required distances.

All searches generate only in-bounds neighbors. Full searches return a flat
distance vector with -1 for unreachable cells. Target searches stop when
the distance is final and return -1 if unreachable. Weighted target searches
allocate parents only when a path pointer is supplied. This also handles
zero-cost cycles. The output path includes both endpoints and is empty on
failure.

<!-- verify-run -->
```cpp
#include "graph/grid.hpp"
#include <cassert>
#include <optional>

int main() {
    m1une::graph::Grid g(2, 3);
    auto cost = [](int, int, int x, int y) -> std::optional<int> {
        if (x == 0 && y == 1) return std::nullopt;
        return y == 2 ? 1 : 0;
    };
    std::vector<int> path;
    assert(g.zero_one_bfs4_to({0}, 2, cost, &path) == 2);
    assert(path.front() == 0 && path.back() == 2);
    auto dist = g.dijkstra4<long long>({0}, cost);
    assert(dist[1] == -1 && dist[2] == 2);
}
```

## Components

`components4` and `components8` flood-fill passable cells and return
`GridComponents` with fields `int count` and `std::vector<int> id`. Labels
are zero-based in order of the first row-major cell of each component.
Blocked cells have ID -1. No adjacency lists are stored.

## Graph Orientation

The graph builders create undirected grid graphs. Use `graph4` for four-way
movement and `graph8` for eight-way movement.

## How to Use It

Create `Grid grid(H, W)`, then use `id(i, j)` before calling graph algorithms
and `pos(v)` when you need to convert an answer back to grid coordinates.

For local movement without constructing a graph, use `adj4(i, j)` or
`adj8(i, j)`. These return only cells inside the grid.

For graph construction:

* `graph4()` builds an undirected 4-neighbor graph with every cell passable.
* `graph8()` builds an undirected 8-neighbor graph with every cell passable.
* `graph4(passable)` and `graph8(passable)` skip edges incident to blocked
  cells.

The passable predicate must be callable as `bool passable(int i, int j)`.

Use `for_each_adj4` and `for_each_adj8` to visit neighbors without
allocating a temporary vector. They skip out-of-bounds cells and preserve
the offset-array order. The ID variants use the same order.

<!-- verify-run -->
```cpp
#include "graph/grid.hpp"
#include <cassert>

int main() {
    m1une::graph::Grid g(3, 4);
    int count = 0;
    g.for_each_adj4(0, 0, [&](int, int) { ++count; });
    assert(count == 2);
}
```

## Fields and Methods

| Member | Type / Signature | Meaning | Complexity |
| --- | --- | --- | --- |
| `di4` | `static constexpr std::array<int, 4>` | Row offsets for 4-neighbor movement. | $O(1)$ |
| `dj4` | `static constexpr std::array<int, 4>` | Column offsets for 4-neighbor movement. | $O(1)$ |
| `di8` | `static constexpr std::array<int, 8>` | Row offsets for 8-neighbor movement. | $O(1)$ |
| `dj8` | `static constexpr std::array<int, 8>` | Column offsets for 8-neighbor movement. | $O(1)$ |
| Constructor | `Grid()` | Creates an empty grid. | $O(1)$ |
| Constructor | `Grid(int h, int w)` | Creates an `h x w` grid. | $O(1)$ |
| `height` | `int height() const` | Returns `h`. | $O(1)$ |
| `width` | `int width() const` | Returns `w`. | $O(1)$ |
| `size` | `int size() const` | Returns `h * w`. | $O(1)$ |
| `empty` | `bool empty() const` | Returns whether the grid has no cells. | $O(1)$ |
| `inside` | `bool inside(int i, int j) const` | Returns whether `(i, j)` is inside the grid. | $O(1)$ |
| `id` | `int id(int i, int j) const` | Converts cell `(i, j)` to vertex id. | $O(1)$ |
| `pos` | `std::pair<int, int> pos(int v) const` | Converts vertex id `v` to `(i, j)`. | $O(1)$ |
| `for_each_adj4` | `template <class F> void for_each_adj4(int i, int j, F&& f) const` | Calls `f(ni, nj)` for each neighbor. | At most 4 calls |
| `for_each_adj4_id` | `template <class F> void for_each_adj4_id(int v, F&& f) const` | Calls `f(to)` for each neighbor ID. | At most 4 calls |
| `for_each_adj8` | `template <class F> void for_each_adj8(int i, int j, F&& f) const` | Calls `f(ni, nj)` for each neighbor. | At most 8 calls |
| `for_each_adj8_id` | `template <class F> void for_each_adj8_id(int v, F&& f) const` | Calls `f(to)` for each neighbor ID. | At most 8 calls |
| `adj4` | `std::vector<std::pair<int, int>> adj4(int i, int j) const` | Returns inside 4-neighbor cells of `(i, j)`. | $O(1)$ |
| `adj8` | `std::vector<std::pair<int, int>> adj8(int i, int j) const` | Returns inside 8-neighbor cells of `(i, j)`. | $O(1)$ |
| `adj4_ids` | `std::vector<int> adj4_ids(int v) const` | Returns inside 4-neighbor vertex ids of `v`. | $O(1)$ |
| `adj8_ids` | `std::vector<int> adj8_ids(int v) const` | Returns inside 8-neighbor vertex ids of `v`. | $O(1)$ |
| `bfs4` | `template <class Passable> std::vector<int> bfs4(const std::vector<int>& sources, Passable passable, int max_distance = std::numeric_limits<int>::max()) const` | Minimum four-way distances. | $O(HW+K)$ |
| `bfs8` | `template <class Passable> std::vector<int> bfs8(const std::vector<int>& sources, Passable passable, int max_distance = std::numeric_limits<int>::max()) const` | Minimum eight-way distances. | $O(HW+K)$ |
| `bfs4_if` | `template <class CanMove> std::vector<int> bfs4_if(const std::vector<int>& sources, CanMove can_move, int max_distance = std::numeric_limits<int>::max()) const` | Distances with directed moves. | $O(HW+K)$ |
| `bfs4_to` | `template <class Rule> int bfs4_to(const std::vector<int>& sources, int target, Rule rule, int max_distance = std::numeric_limits<int>::max()) const` | Target distance. | $O(HW+K)$ |
| `restore_path4` | `template <class CanMove = AllowAll> std::vector<int> restore_path4(const std::vector<int>& dist, int target, CanMove can_move = {}) const` | Restore a BFS path of length $D$. | $O(D+1)$ |
| `components4` | `template <class Passable> GridComponents components4(Passable passable) const` | Label passable regions. | $O(HW+1)$ |
| `zero_one_bfs4` | `template <class Cost> std::vector<int> zero_one_bfs4(const std::vector<int>& sources, Cost cost) const` | All distances. | $O(HW+K)$ |
| `zero_one_bfs4_to` | `template <class Cost> int zero_one_bfs4_to(const std::vector<int>& sources, int target, Cost cost, std::vector<int>* path = nullptr) const` | Target distance and optional path. | $O(HW+K)$ |
| `dijkstra4` | `template <class T = long long, class Cost> std::vector<T> dijkstra4(const std::vector<int>& sources, Cost cost) const` | All distances. | $O(HW\log(HW+2)+K)$ |
| `dijkstra4_to` | `template <class T = long long, class Cost> T dijkstra4_to(const std::vector<int>& sources, int target, Cost cost, std::vector<int>* path = nullptr) const` | Target distance and optional path. | $O(HW\log(HW+2)+K)$ |
| `bfs8_if` | `template <class CanMove> std::vector<int> bfs8_if(const std::vector<int>& sources, CanMove can_move, int max_distance = std::numeric_limits<int>::max()) const` | Distances with directed moves. | $O(HW+K)$ |
| `bfs8_to` | `template <class Rule> int bfs8_to(const std::vector<int>& sources, int target, Rule rule, int max_distance = std::numeric_limits<int>::max()) const` | Target distance. | $O(HW+K)$ |
| `restore_path8` | `template <class CanMove = AllowAll> std::vector<int> restore_path8(const std::vector<int>& dist, int target, CanMove can_move = {}) const` | Restore a BFS path of length $D$. | $O(D+1)$ |
| `components8` | `template <class Passable> GridComponents components8(Passable passable) const` | Label passable regions. | $O(HW+1)$ |
| `zero_one_bfs8` | `template <class Cost> std::vector<int> zero_one_bfs8(const std::vector<int>& sources, Cost cost) const` | All distances. | $O(HW+K)$ |
| `zero_one_bfs8_to` | `template <class Cost> int zero_one_bfs8_to(const std::vector<int>& sources, int target, Cost cost, std::vector<int>* path = nullptr) const` | Target distance and optional path. | $O(HW+K)$ |
| `dijkstra8` | `template <class T = long long, class Cost> std::vector<T> dijkstra8(const std::vector<int>& sources, Cost cost) const` | All distances. | $O(HW\log(HW+2)+K)$ |
| `dijkstra8_to` | `template <class T = long long, class Cost> T dijkstra8_to(const std::vector<int>& sources, int target, Cost cost, std::vector<int>* path = nullptr) const` | Target distance and optional path. | $O(HW\log(HW+2)+K)$ |
| `graph4` | `Graph<int> graph4() const` | Builds an undirected 4-neighbor graph with all cells passable. | $O(H \cdot W)$ |
| `graph8` | `Graph<int> graph8() const` | Builds an undirected 8-neighbor graph with all cells passable. | $O(H \cdot W)$ |
| `graph4` | `template <class Passable> Graph<int> graph4(Passable passable) const` | Builds an undirected 4-neighbor graph using a passable predicate. | $O(H \cdot W)$ |
| `graph8` | `template <class Passable> Graph<int> graph8(Passable passable) const` | Builds an undirected 8-neighbor graph using a passable predicate. | $O(H \cdot W)$ |

## Example

```cpp
#include "graph/bfs.hpp"
#include "graph/grid.hpp"
#include <iostream>
#include <string>
#include <vector>

int main() {
    int H = 3, W = 4;
    std::vector<std::string> S = {
        "....",
        ".##.",
        "....",
    };

    m1une::graph::Grid grid(H, W);
    auto passable = [&](int i, int j) {
        return S[i][j] != '#';
    };

    auto g = grid.graph4(passable);
    int s = grid.id(0, 0);
    int t = grid.id(2, 3);

    auto res = m1une::graph::bfs(g, s);
    std::cout << res.dist[t] << "\n";

    for (int v : res.path(t)) {
        auto [i, j] = grid.pos(v);
        std::cout << "(" << i << "," << j << ") ";
    }
    std::cout << "\n";
}
```
