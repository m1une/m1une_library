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
    PROBLEM: https://judge.yosupo.jp/problem/shortest_path
    links:
    - https://judge.yosupo.jp/problem/shortest_path
  bundledCode: "#line 1 \"verify/graph/implicit_shortest_path.test.cpp\"\n#define\
    \ PROBLEM \"https://judge.yosupo.jp/problem/shortest_path\"\n\n#line 1 \"graph/implicit_shortest_path.hpp\"\
    \n\n\n\n#include <algorithm>\n#include <cassert>\n#include <cstdint>\n#include\
    \ <deque>\n#include <limits>\n#include <map>\n#include <queue>\n#include <type_traits>\n\
    #include <utility>\n#include <vector>\n\n#line 1 \"graph/dijkstra.hpp\"\n\n\n\n\
    #line 8 \"graph/dijkstra.hpp\"\n\n#line 1 \"graph/graph.hpp\"\n\n\n\n#line 5 \"\
    graph/graph.hpp\"\n#include <array>\n#line 10 \"graph/graph.hpp\"\n\nnamespace\
    \ m1une {\nnamespace graph {\n\ntemplate <class T = int>\nstruct Edge {\n    using\
    \ cost_type = T;\n\n    int from;\n    int to;\n    T cost;\n    int id;\n   \
    \ bool alive;\n\n    Edge() : from(-1), to(-1), cost(T()), id(-1), alive(true)\
    \ {}\n    Edge(int from_, int to_, T cost_ = T(1), int id_ = -1, bool alive_ =\
    \ true)\n        : from(from_), to(to_), cost(cost_), id(id_), alive(alive_) {}\n\
    \n    int other(int v) const {\n        assert(v == from || v == to);\n      \
    \  return from ^ to ^ v;\n    }\n};\n\ntemplate <class T = int>\nstruct Graph\
    \ {\n    using edge_type = Edge<T>;\n    using cost_type = T;\n\n   private:\n\
    \    struct EdgePositions {\n        std::array<std::pair<int, int>, 2> value{};\n\
    \        int size = 0;\n\n        void push_back(std::pair<int, int> position)\
    \ {\n            assert(size < 2);\n            value[size++] = position;\n  \
    \      }\n    };\n\n    int _n;\n    int _edge_count;\n    std::vector<std::vector<edge_type>>\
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
    \n\n#line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line 6 \"utilities/fast_io.hpp\"\
    \n#include <cerrno>\n#include <charconv>\n#include <cstddef>\n#include <cstdio>\n\
    #include <cstdlib>\n#line 12 \"utilities/fast_io.hpp\"\n#include <cstring>\n#include\
    \ <iterator>\n#include <string>\n#include <sys/stat.h>\n#line 18 \"utilities/fast_io.hpp\"\
    \n#include <unistd.h>\n#line 20 \"utilities/fast_io.hpp\"\n\nnamespace m1une {\n\
    namespace utilities {\n\nstruct FastOutput;\n\nnamespace internal {\n\n// Shared\
    \ with the convenience helpers in template.hpp.\ninline FastOutput* standard_output_instance\
    \ = nullptr;\n\n// Detect std::begin(x), std::end(x).\ntemplate <class T, class\
    \ = void>\nstruct is_range : std::false_type {};\n\ntemplate <class T>\nstruct\
    \ is_range<T, std::void_t<\n    decltype(std::begin(std::declval<T&>())),\n  \
    \  decltype(std::end(std::declval<T&>()))\n>> : std::true_type {};\n\ntemplate\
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
    \ m1une\n\n\n#line 5 \"verify/graph/implicit_shortest_path.test.cpp\"\n\n#line\
    \ 8 \"verify/graph/implicit_shortest_path.test.cpp\"\n#include <random>\n#include\
    \ <tuple>\n#line 12 \"verify/graph/implicit_shortest_path.test.cpp\"\n\nnamespace\
    \ {\n\nusing namespace m1une::graph;\nusing State = std::pair<int, int>;\n\nvoid\
    \ test_limits() {\n    int calls = 0;\n    auto next = [&](int v, auto add) {\n\
    \        ++calls;\n        if (v < 99) add(v + 1);\n    };\n    assert(implicit_bfs(0,\
    \ {}, next).empty());\n    assert(implicit_bfs_to(100, {0}, 0, next) == 0 && calls\
    \ == 0);\n    assert(implicit_bfs_to(100, {0}, 1, next) == 1 && calls == 1);\n\
    \    assert(implicit_bfs_to(100, {0}, 5, next, 4) == -1);\n    const long long\
    \ hi = std::numeric_limits<long long>::max();\n    auto edges = [&](int v, auto\
    \ add) {\n        if (v == 0) add(1, hi);\n        if (v == 1) {\n           \
    \ add(2, 1);\n            add(3, 0);\n        }\n    };\n    auto d = implicit_dijkstra(4,\
    \ {0}, edges);\n    assert(d[1] == hi && d[2] == -1 && d[3] == hi);\n    using\
    \ Key = std::tuple<int, int, int>;\n    auto step = [](Key s, auto add) {\n  \
    \      auto [i, j, k] = s;\n        add({i + 1, j, k}, 1);\n    };\n    assert(sparse_dijkstra_to<Key>({Key(1,\
    \ 2, 3)}, {5, 2, 3}, step) == 4);\n}\n\nvoid test_random() {\n    std::mt19937\
    \ rng(179);\n    for (int trial = 0; trial < 180; ++trial) {\n        int n =\
    \ 1 + rng() % 15, t = rng() % n;\n        std::vector<std::vector<std::pair<int,\
    \ int>>> edges(n);\n        for (int i = rng() % 70; i > 0; --i) {\n         \
    \   edges[rng() % n].emplace_back(rng() % n, rng() % 20);\n        }\n       \
    \ std::vector<int> sources;\n        std::vector<State> starts;\n        for (int\
    \ i = trial % 6; i > 0; --i) {\n            sources.push_back(rng() % n);\n  \
    \          starts.emplace_back(sources.back(), -1);\n        }\n        for (int\
    \ kind = 0; kind < 3; ++kind) {\n            auto weight = [&](int w) { return\
    \ kind == 0 ? 1 : kind == 1 ? w % 2 : w; };\n            std::vector<int> ref(n,\
    \ -1);\n            for (int s : sources) ref[s] = 0;\n            for (int r\
    \ = 0; r < n; ++r) {\n                for (int v = 0; v < n; ++v) if (ref[v] >=\
    \ 0) {\n                    for (auto [u, w] : edges[v]) {\n                 \
    \       int nd = ref[v] + weight(w);\n                        if (ref[u] < 0 ||\
    \ nd < ref[u]) ref[u] = nd;\n                    }\n                }\n      \
    \      }\n            auto unit = [&](int v, auto add) {\n                for\
    \ (auto e : edges[v]) add(e.first);\n            };\n            auto weighted\
    \ = [&](int v, auto add) {\n                for (auto [u, w] : edges[v]) add(u,\
    \ weight(w));\n            };\n            auto sparse_unit = [&](State s, auto\
    \ add) {\n                for (auto e : edges[s.first]) add({e.first, -1});\n\
    \            };\n            auto sparse_weighted = [&](State s, auto add) {\n\
    \                for (auto [u, w] : edges[s.first]) add({u, -1}, weight(w));\n\
    \            };\n            std::vector<int> path{42};\n            State target(t,\
    \ -1);\n            std::map<State, int> table;\n            if (kind == 0) {\n\
    \                assert(implicit_bfs(n, sources, unit) == ref);\n            \
    \    assert(implicit_bfs_to(n, sources, t, unit) == ref[t]);\n               \
    \ table = sparse_bfs(starts, sparse_unit);\n                assert(sparse_bfs_to(starts,\
    \ target, sparse_unit) == ref[t]);\n            } else if (kind == 1) {\n    \
    \            assert(implicit_zero_one_bfs(n, sources, weighted) == ref);\n   \
    \             assert(implicit_zero_one_bfs_to(n, sources, t, weighted, &path)\
    \ == ref[t]);\n                table = sparse_zero_one_bfs(starts, sparse_weighted);\n\
    \                assert(sparse_zero_one_bfs_to(starts, target, sparse_weighted)\
    \ == ref[t]);\n            } else {\n                assert(implicit_dijkstra<int>(n,\
    \ sources, weighted) == ref);\n                assert(implicit_dijkstra_to<int>(n,\
    \ sources, t, weighted, &path) == ref[t]);\n                table = sparse_dijkstra<State,\
    \ int>(starts, sparse_weighted);\n                assert(sparse_dijkstra_to(starts,\
    \ target, sparse_weighted) == ref[t]);\n            }\n            for (int i\
    \ = 0; i < n; ++i) {\n                auto it = table.find({i, -1});\n       \
    \         assert((it == table.end() ? -1 : it->second) == ref[i]);\n         \
    \   }\n            if (kind == 0) continue;\n            assert(path.empty() ==\
    \ (ref[t] < 0));\n            if (path.empty()) continue;\n            assert(path.back()\
    \ == t && int(path.size()) <= n);\n            assert(std::find(sources.begin(),\
    \ sources.end(), path.front()) != sources.end());\n            for (int i = 1;\
    \ i < int(path.size()); ++i) {\n                int v = path[i - 1];\n       \
    \         bool ok = false;\n                for (auto [u, w] : edges[v]) {\n \
    \                   if (u == path[i] && ref[v] + weight(w) == ref[u]) ok = true;\n\
    \                }\n                assert(ok);\n            }\n        }\n  \
    \  }\n}\n\n}  // namespace\n\nint main() {\n    test_limits();\n    test_random();\n\
    \    m1une::utilities::FastInput in;\n    m1une::utilities::FastOutput out;\n\
    \    int n, m, s, t;\n    in >> n >> m >> s >> t;\n    std::vector<std::vector<std::pair<int,\
    \ int>>> edges(n);\n    while (m--) {\n        int u, v, w;\n        in >> u >>\
    \ v >> w;\n        edges[u].emplace_back(v, w);\n    }\n    std::vector<int> path;\n\
    \    auto dist = m1une::graph::implicit_dijkstra_to(n, {s}, t, [&](int v, auto\
    \ add) {\n        for (auto [u, w] : edges[v]) add(u, w);\n    }, &path);\n  \
    \  if (dist < 0) {\n        out.println(-1);\n        return 0;\n    }\n    out.println(dist,\
    \ int(path.size()) - 1);\n    for (int i = 1; i < int(path.size()); ++i) out.println(path[i\
    \ - 1], path[i]);\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/shortest_path\"\n\n#include\
    \ \"../../graph/implicit_shortest_path.hpp\"\n#include \"../../utilities/fast_io.hpp\"\
    \n\n#include <cassert>\n#include <limits>\n#include <random>\n#include <tuple>\n\
    #include <utility>\n#include <vector>\n\nnamespace {\n\nusing namespace m1une::graph;\n\
    using State = std::pair<int, int>;\n\nvoid test_limits() {\n    int calls = 0;\n\
    \    auto next = [&](int v, auto add) {\n        ++calls;\n        if (v < 99)\
    \ add(v + 1);\n    };\n    assert(implicit_bfs(0, {}, next).empty());\n    assert(implicit_bfs_to(100,\
    \ {0}, 0, next) == 0 && calls == 0);\n    assert(implicit_bfs_to(100, {0}, 1,\
    \ next) == 1 && calls == 1);\n    assert(implicit_bfs_to(100, {0}, 5, next, 4)\
    \ == -1);\n    const long long hi = std::numeric_limits<long long>::max();\n \
    \   auto edges = [&](int v, auto add) {\n        if (v == 0) add(1, hi);\n   \
    \     if (v == 1) {\n            add(2, 1);\n            add(3, 0);\n        }\n\
    \    };\n    auto d = implicit_dijkstra(4, {0}, edges);\n    assert(d[1] == hi\
    \ && d[2] == -1 && d[3] == hi);\n    using Key = std::tuple<int, int, int>;\n\
    \    auto step = [](Key s, auto add) {\n        auto [i, j, k] = s;\n        add({i\
    \ + 1, j, k}, 1);\n    };\n    assert(sparse_dijkstra_to<Key>({Key(1, 2, 3)},\
    \ {5, 2, 3}, step) == 4);\n}\n\nvoid test_random() {\n    std::mt19937 rng(179);\n\
    \    for (int trial = 0; trial < 180; ++trial) {\n        int n = 1 + rng() %\
    \ 15, t = rng() % n;\n        std::vector<std::vector<std::pair<int, int>>> edges(n);\n\
    \        for (int i = rng() % 70; i > 0; --i) {\n            edges[rng() % n].emplace_back(rng()\
    \ % n, rng() % 20);\n        }\n        std::vector<int> sources;\n        std::vector<State>\
    \ starts;\n        for (int i = trial % 6; i > 0; --i) {\n            sources.push_back(rng()\
    \ % n);\n            starts.emplace_back(sources.back(), -1);\n        }\n   \
    \     for (int kind = 0; kind < 3; ++kind) {\n            auto weight = [&](int\
    \ w) { return kind == 0 ? 1 : kind == 1 ? w % 2 : w; };\n            std::vector<int>\
    \ ref(n, -1);\n            for (int s : sources) ref[s] = 0;\n            for\
    \ (int r = 0; r < n; ++r) {\n                for (int v = 0; v < n; ++v) if (ref[v]\
    \ >= 0) {\n                    for (auto [u, w] : edges[v]) {\n              \
    \          int nd = ref[v] + weight(w);\n                        if (ref[u] <\
    \ 0 || nd < ref[u]) ref[u] = nd;\n                    }\n                }\n \
    \           }\n            auto unit = [&](int v, auto add) {\n              \
    \  for (auto e : edges[v]) add(e.first);\n            };\n            auto weighted\
    \ = [&](int v, auto add) {\n                for (auto [u, w] : edges[v]) add(u,\
    \ weight(w));\n            };\n            auto sparse_unit = [&](State s, auto\
    \ add) {\n                for (auto e : edges[s.first]) add({e.first, -1});\n\
    \            };\n            auto sparse_weighted = [&](State s, auto add) {\n\
    \                for (auto [u, w] : edges[s.first]) add({u, -1}, weight(w));\n\
    \            };\n            std::vector<int> path{42};\n            State target(t,\
    \ -1);\n            std::map<State, int> table;\n            if (kind == 0) {\n\
    \                assert(implicit_bfs(n, sources, unit) == ref);\n            \
    \    assert(implicit_bfs_to(n, sources, t, unit) == ref[t]);\n               \
    \ table = sparse_bfs(starts, sparse_unit);\n                assert(sparse_bfs_to(starts,\
    \ target, sparse_unit) == ref[t]);\n            } else if (kind == 1) {\n    \
    \            assert(implicit_zero_one_bfs(n, sources, weighted) == ref);\n   \
    \             assert(implicit_zero_one_bfs_to(n, sources, t, weighted, &path)\
    \ == ref[t]);\n                table = sparse_zero_one_bfs(starts, sparse_weighted);\n\
    \                assert(sparse_zero_one_bfs_to(starts, target, sparse_weighted)\
    \ == ref[t]);\n            } else {\n                assert(implicit_dijkstra<int>(n,\
    \ sources, weighted) == ref);\n                assert(implicit_dijkstra_to<int>(n,\
    \ sources, t, weighted, &path) == ref[t]);\n                table = sparse_dijkstra<State,\
    \ int>(starts, sparse_weighted);\n                assert(sparse_dijkstra_to(starts,\
    \ target, sparse_weighted) == ref[t]);\n            }\n            for (int i\
    \ = 0; i < n; ++i) {\n                auto it = table.find({i, -1});\n       \
    \         assert((it == table.end() ? -1 : it->second) == ref[i]);\n         \
    \   }\n            if (kind == 0) continue;\n            assert(path.empty() ==\
    \ (ref[t] < 0));\n            if (path.empty()) continue;\n            assert(path.back()\
    \ == t && int(path.size()) <= n);\n            assert(std::find(sources.begin(),\
    \ sources.end(), path.front()) != sources.end());\n            for (int i = 1;\
    \ i < int(path.size()); ++i) {\n                int v = path[i - 1];\n       \
    \         bool ok = false;\n                for (auto [u, w] : edges[v]) {\n \
    \                   if (u == path[i] && ref[v] + weight(w) == ref[u]) ok = true;\n\
    \                }\n                assert(ok);\n            }\n        }\n  \
    \  }\n}\n\n}  // namespace\n\nint main() {\n    test_limits();\n    test_random();\n\
    \    m1une::utilities::FastInput in;\n    m1une::utilities::FastOutput out;\n\
    \    int n, m, s, t;\n    in >> n >> m >> s >> t;\n    std::vector<std::vector<std::pair<int,\
    \ int>>> edges(n);\n    while (m--) {\n        int u, v, w;\n        in >> u >>\
    \ v >> w;\n        edges[u].emplace_back(v, w);\n    }\n    std::vector<int> path;\n\
    \    auto dist = m1une::graph::implicit_dijkstra_to(n, {s}, t, [&](int v, auto\
    \ add) {\n        for (auto [u, w] : edges[v]) add(u, w);\n    }, &path);\n  \
    \  if (dist < 0) {\n        out.println(-1);\n        return 0;\n    }\n    out.println(dist,\
    \ int(path.size()) - 1);\n    for (int i = 1; i < int(path.size()); ++i) out.println(path[i\
    \ - 1], path[i]);\n}\n"
  dependsOn:
  - graph/implicit_shortest_path.hpp
  - graph/dijkstra.hpp
  - graph/graph.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/graph/implicit_shortest_path.test.cpp
  requiredBy: []
  timestamp: '2026-12-24 23:54:53+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/graph/implicit_shortest_path.test.cpp
layout: document
redirect_from:
- /verify/verify/graph/implicit_shortest_path.test.cpp
- /verify/verify/graph/implicit_shortest_path.test.cpp.html
title: verify/graph/implicit_shortest_path.test.cpp
---
