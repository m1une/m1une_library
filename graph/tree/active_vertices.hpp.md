---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/range_query/linear_rmq.hpp
    title: Linear RMQ
  - icon: ':heavy_check_mark:'
    path: graph/graph.hpp
    title: Graph
  - icon: ':heavy_check_mark:'
    path: graph/tree/centroid_decomposition.hpp
    title: Centroid Decomposition
  - icon: ':heavy_check_mark:'
    path: graph/tree/detail/path_sum.hpp
    title: graph/tree/detail/path_sum.hpp
  - icon: ':heavy_check_mark:'
    path: graph/tree/lca.hpp
    title: Lowest Common Ancestor (LCA)
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: graph/all.hpp
    title: Graph All
  - icon: ':heavy_check_mark:'
    path: graph/tree/all.hpp
    title: Tree All
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/graph/graph_algorithms.test.cpp
    title: verify/graph/graph_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/range_edge_graph.test.cpp
    title: verify/graph/range_edge_graph.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/active_vertices.test.cpp
    title: verify/graph/tree/active_vertices.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/distance_frequency.test.cpp
    title: verify/graph/tree/distance_frequency.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/tree_algorithms.test.cpp
    title: verify/graph/tree/tree_algorithms.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"graph/tree/active_vertices.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <cassert>\n#include <iterator>\n#include <limits>\n#include <optional>\n\
    #include <set>\n#include <utility>\n#include <vector>\n\n#line 1 \"graph/tree/centroid_decomposition.hpp\"\
    \n\n\n\n#line 6 \"graph/tree/centroid_decomposition.hpp\"\n\n#line 1 \"graph/graph.hpp\"\
    \n\n\n\n#line 5 \"graph/graph.hpp\"\n#include <array>\n#line 10 \"graph/graph.hpp\"\
    \n\nnamespace m1une {\nnamespace graph {\n\ntemplate <class T = int>\nstruct Edge\
    \ {\n    using cost_type = T;\n\n    int from;\n    int to;\n    T cost;\n   \
    \ int id;\n    bool alive;\n\n    Edge() : from(-1), to(-1), cost(T()), id(-1),\
    \ alive(true) {}\n    Edge(int from_, int to_, T cost_ = T(1), int id_ = -1, bool\
    \ alive_ = true)\n        : from(from_), to(to_), cost(cost_), id(id_), alive(alive_)\
    \ {}\n\n    int other(int v) const {\n        assert(v == from || v == to);\n\
    \        return from ^ to ^ v;\n    }\n};\n\ntemplate <class T = int>\nstruct\
    \ Graph {\n    using edge_type = Edge<T>;\n    using cost_type = T;\n\n   private:\n\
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
    \ namespace graph\n}  // namespace m1une\n\n\n#line 8 \"graph/tree/centroid_decomposition.hpp\"\
    \n\nnamespace m1une {\nnamespace tree {\n\ntemplate <class T = int>\nstruct CentroidDecomposition\
    \ {\n    int n;\n    std::vector<int> parent;\n    std::vector<int> depth;\n \
    \   std::vector<int> order;\n    std::vector<int> roots;\n    std::vector<std::vector<int>>\
    \ children;\n\n   private:\n    std::vector<int> _subtree_size;\n    std::vector<int>\
    \ _work_parent;\n    std::vector<char> _removed;\n\n    void build_component(const\
    \ m1une::graph::Graph<T>& g, int start, int p, int d) {\n        std::vector<int>\
    \ nodes;\n        std::vector<int> stack = {start};\n        _work_parent[start]\
    \ = -2;\n        while (!stack.empty()) {\n            int v = stack.back();\n\
    \            stack.pop_back();\n            nodes.push_back(v);\n            for\
    \ (const auto& e : g[v]) {\n                if (!e.alive || _removed[e.to]) continue;\n\
    \                if (_work_parent[e.to] != -1) continue;\n                _work_parent[e.to]\
    \ = v;\n                stack.push_back(e.to);\n            }\n        }\n\n \
    \       for (int v : nodes) _subtree_size[v] = 1;\n        for (int i = int(nodes.size())\
    \ - 1; i >= 0; i--) {\n            int v = nodes[i];\n            if (_work_parent[v]\
    \ >= 0) _subtree_size[_work_parent[v]] += _subtree_size[v];\n        }\n\n   \
    \     int total = int(nodes.size());\n        int centroid = start;\n        int\
    \ best = total + 1;\n        for (int v : nodes) {\n            int largest =\
    \ total - _subtree_size[v];\n            for (const auto& e : g[v]) {\n      \
    \          if (!e.alive || _removed[e.to]) continue;\n                if (_work_parent[e.to]\
    \ == v) largest = std::max(largest, _subtree_size[e.to]);\n            }\n   \
    \         if (largest < best) {\n                best = largest;\n           \
    \     centroid = v;\n            }\n        }\n\n        for (int v : nodes) _work_parent[v]\
    \ = -1;\n\n        parent[centroid] = p;\n        depth[centroid] = d;\n     \
    \   order.push_back(centroid);\n        if (p == -1) {\n            roots.push_back(centroid);\n\
    \        } else {\n            children[p].push_back(centroid);\n        }\n \
    \       _removed[centroid] = true;\n\n        for (const auto& e : g[centroid])\
    \ {\n            if (!e.alive || _removed[e.to]) continue;\n            build_component(g,\
    \ e.to, centroid, d + 1);\n        }\n    }\n\n   public:\n    CentroidDecomposition()\
    \ : n(0) {}\n    explicit CentroidDecomposition(const m1une::graph::Graph<T>&\
    \ g) {\n        build(g);\n    }\n\n    void build(const m1une::graph::Graph<T>&\
    \ g) {\n        n = g.size();\n        parent.assign(n, -1);\n        depth.assign(n,\
    \ -1);\n        order.clear();\n        order.reserve(n);\n        roots.clear();\n\
    \        children.assign(n, {});\n        _subtree_size.assign(n, 0);\n      \
    \  _work_parent.assign(n, -1);\n        _removed.assign(n, false);\n\n       \
    \ for (int v = 0; v < n; v++) {\n            if (depth[v] == -1) build_component(g,\
    \ v, -1, 0);\n        }\n    }\n\n    int size() const {\n        return n;\n\
    \    }\n\n    bool empty() const {\n        return n == 0;\n    }\n\n    int root()\
    \ const {\n        return roots.empty() ? -1 : roots[0];\n    }\n};\n\n}  // namespace\
    \ tree\n}  // namespace m1une\n\n\n#line 1 \"graph/tree/lca.hpp\"\n\n\n\n#line\
    \ 11 \"graph/tree/lca.hpp\"\n\n#line 1 \"ds/range_query/linear_rmq.hpp\"\n\n\n\
    \n#include <bit>\n#line 9 \"ds/range_query/linear_rmq.hpp\"\n\nnamespace m1une::ds\
    \ {\n\ntemplate <class T>\nclass LinearRMQ {\n    std::vector<T> _values;\n  \
    \  std::vector<unsigned> _mask;\n    std::vector<std::vector<int>> _table;\n \
    \   int _width = 1;\n\n    // Candidates are passed in interval order. Keep the\
    \ first on ties.\n    int better(int a, int b) const {\n        return _values[b]\
    \ < _values[a] ? b : a;\n    }\n\n    // The stack at r contains exactly the suffix\
    \ minima of its block up to r.\n    int within(int base, int l, int r) const {\n\
    \        return base + std::countr_zero(_mask[r] & (~0u << (l - base)));\n   \
    \ }\n\n   public:\n    LinearRMQ() = default;\n\n    explicit LinearRMQ(std::vector<T>\
    \ values) : _values(std::move(values)) {\n        assert(_values.size() <= std::numeric_limits<int>::max());\n\
    \        if (empty()) return;\n        const int n = size();\n        _width =\
    \ std::bit_width(unsigned(n));\n        _mask.resize(n);\n        const int blocks\
    \ = (n - 1) / _width + 1;\n        const int levels = std::bit_width(unsigned(blocks));\n\
    \        _table.reserve(levels);\n        auto& minima = _table.emplace_back();\n\
    \        minima.reserve(blocks);\n        for (int base = 0; base < n; ) {\n \
    \           unsigned stack = 0;\n            int i = base;\n            for (;\
    \ i < n && i - base < _width; ++i) {\n                while (stack) {\n      \
    \              const int top = int(std::bit_width(stack)) - 1;\n             \
    \       if (!(_values[i] < _values[base + top])) break;\n                    stack\
    \ ^= 1u << top;\n                }\n                stack |= 1u << (i - base);\n\
    \                _mask[i] = stack;\n            }\n            minima.push_back(base\
    \ + std::countr_zero(stack));\n            base = i;\n        }\n        // A\
    \ sparse table over O(n / log n) block minima takes O(n) words.\n        for (int\
    \ k = 1; k < levels; ++k) {\n            const int half = 1 << (k - 1);\n    \
    \        const int count = blocks - (1 << k) + 1;\n            const auto& prev\
    \ = _table[k - 1];\n            auto& row = _table.emplace_back();\n         \
    \   row.reserve(count);\n            for (int i = 0; i < count; ++i) {\n     \
    \           row.push_back(better(prev[i], prev[i + half]));\n            }\n \
    \       }\n    }\n\n    int size() const { return int(_values.size()); }\n   \
    \ bool empty() const { return _values.empty(); }\n\n    const std::vector<T>&\
    \ values() const { return _values; }\n\n    int argmin(int l, int r) const {\n\
    \        assert(0 <= l && l < r && r <= size());\n        const int a = l / _width,\
    \ b = (r - 1) / _width;\n        if (a == b) return within(a * _width, l, r -\
    \ 1);\n        int best = within(a * _width, l, (a + 1) * _width - 1);\n     \
    \   if (a + 1 < b) {\n            const int k = int(std::bit_width(unsigned(b\
    \ - a - 1))) - 1;\n            const auto& row = _table[k];\n            best\
    \ = better(best, better(row[a + 1], row[b - (1 << k)]));\n        }\n        return\
    \ better(best, within(b * _width, b * _width, r - 1));\n    }\n\n    T prod(int\
    \ l, int r) const { return _values[argmin(l, r)]; }\n};\n\n}  // namespace m1une::ds\n\
    \n\n#line 1 \"graph/tree/detail/path_sum.hpp\"\n\n\n\n#line 6 \"graph/tree/detail/path_sum.hpp\"\
    \n#include <type_traits>\n\nnamespace m1une::tree::internal {\n\n// Cancel each\
    \ branch's shared prefix before adding the two contributions.\n// With signed\
    \ weights even a single branch may exceed T before cancellation.\ntemplate <class\
    \ T>\nT path_sum(const T& first, const T& second, const T& above_first, const\
    \ T& above_second) {\n    if constexpr (std::numeric_limits<T>::is_integer &&\
    \ sizeof(T) <= 8) {\n        using Wide = std::conditional_t<(sizeof(T) <= 4),\
    \ long long, __int128_t>;\n        const Wide sum = (Wide(first) - above_first)\
    \ + (Wide(second) - above_second);\n        assert(std::numeric_limits<T>::lowest()\
    \ <= sum && sum <= std::numeric_limits<T>::max());\n        return T(sum);\n \
    \   } else {\n        return (first - above_first) + (second - above_second);\n\
    \    }\n}\n\n}  // namespace m1une::tree::internal\n\n\n#line 15 \"graph/tree/lca.hpp\"\
    \n\nnamespace m1une {\nnamespace tree {\n\ntemplate <class T = int>\nstruct Lca\
    \ {\n    using cost_type = T;\n    using edge_type = m1une::graph::Edge<T>;\n\n\
    \    int root;\n    std::vector<int> parent;\n    std::vector<int> parent_edge;\n\
    \    std::vector<int> depth;\n    std::vector<T> dist;\n    std::vector<int> subtree_size;\n\
    \    std::vector<int> tin;\n    std::vector<int> tout;\n    std::vector<int> order;\n\
    \    std::vector<int> first;\n    std::vector<int> euler;\n\n   private:\n   \
    \ int _n;\n    m1une::ds::LinearRMQ<int> _rmq;\n\n    void check_vertex(int v)\
    \ const {\n        assert(0 <= v && v < _n);\n        assert(first[v] != -1);\n\
    \    }\n\n    void build_tour(const m1une::graph::Graph<T>& g) {\n        std::vector<int>\
    \ it(_n, 0);\n        std::vector<int> stack = {root};\n        parent[root] =\
    \ -1;\n\n        int timer = 0;\n        tin[root] = timer++;\n        order.push_back(root);\n\
    \        first[root] = 0;\n        euler.push_back(root);\n\n        while (!stack.empty())\
    \ {\n            int v = stack.back();\n            if (it[v] < int(g[v].size()))\
    \ {\n                const auto& e = g[v][it[v]++];\n                if (!e.alive)\
    \ continue;\n                if (parent[e.to] != -2) continue;\n             \
    \   parent[e.to] = v;\n                parent_edge[e.to] = e.id;\n           \
    \     depth[e.to] = depth[v] + 1;\n                dist[e.to] = dist[v] + e.cost;\n\
    \                tin[e.to] = timer++;\n                order.push_back(e.to);\n\
    \                first[e.to] = int(euler.size());\n                euler.push_back(e.to);\n\
    \                stack.push_back(e.to);\n            } else {\n              \
    \  subtree_size[v]++;\n                if (parent[v] != -1) subtree_size[parent[v]]\
    \ += subtree_size[v];\n                tout[v] = timer;\n                stack.pop_back();\n\
    \                if (!stack.empty()) euler.push_back(stack.back());\n        \
    \    }\n        }\n    }\n\n   public:\n    Lca() : root(-1), _n(0) {}\n    explicit\
    \ Lca(const m1une::graph::Graph<T>& g, int root_ = 0) {\n        build(g, root_);\n\
    \    }\n\n    void build(const m1une::graph::Graph<T>& g, int root_ = 0) {\n \
    \       _n = g.size();\n        root = _n == 0 ? -1 : root_;\n        parent.assign(_n,\
    \ -2);\n        parent_edge.assign(_n, -1);\n        depth.assign(_n, 0);\n  \
    \      dist.assign(_n, T(0));\n        subtree_size.assign(_n, 0);\n        tin.assign(_n,\
    \ -1);\n        tout.assign(_n, -1);\n        order.clear();\n        order.reserve(_n);\n\
    \        first.assign(_n, -1);\n        euler.clear();\n        assert(_n <= std::numeric_limits<int>::max()\
    \ / 2);\n        euler.reserve(std::max(0, 2 * _n - 1));\n        _rmq = {};\n\
    \n        if (_n == 0) return;\n        assert(0 <= root && root < _n);\n\n  \
    \      build_tour(g);\n        std::vector<int> depths;\n        depths.reserve(euler.size());\n\
    \        for (int v : euler) depths.push_back(depth[v]);\n        _rmq = m1une::ds::LinearRMQ<int>(std::move(depths));\n\
    \    }\n\n    int size() const {\n        return _n;\n    }\n\n    bool empty()\
    \ const {\n        return _n == 0;\n    }\n\n    bool is_ancestor(int u, int v)\
    \ const {\n        check_vertex(u);\n        check_vertex(v);\n        return\
    \ tin[u] <= tin[v] && tout[v] <= tout[u];\n    }\n\n    bool in_subtree(int v,\
    \ int u) const {\n        return is_ancestor(u, v);\n    }\n\n    int lca(int\
    \ u, int v) const {\n        check_vertex(u);\n        check_vertex(v);\n    \
    \    int l = first[u], r = first[v];\n        if (l > r) std::swap(l, r);\n  \
    \      return euler[_rmq.argmin(l, r + 1)];\n    }\n\n    int lca(int u, int v,\
    \ int r) const {\n        const int x = lca(u, v);\n        if (!is_ancestor(x,\
    \ r)) return x;\n        // Two pairwise LCAs coincide. The third is the median\
    \ of u, v, r.\n        const int y = lca(u, r);\n        return x == y ? lca(v,\
    \ r) : y;\n    }\n\n    // Unique vertex common to the three pairwise paths.\n\
    \    int median(int u, int v, int w) const {\n        return lca(u, v, w);\n \
    \   }\n\n    int project(int u, int v, int x) const {\n        return median(u,\
    \ v, x);\n    }\n\n    bool on_path(int u, int v, int x) const {\n        return\
    \ project(u, v, x) == x;\n    }\n\n    int dist_to_path(int u, int v, int x) const\
    \ {\n        return dist_edges(x, project(u, v, x));\n    }\n\n    // Project\
    \ the first path onto the second, in traversal order from a.\n    std::optional<std::pair<int,\
    \ int>> path_intersection(int a, int b, int c, int d) const {\n        const int\
    \ u = project(c, d, a), v = project(c, d, b);\n        if (u == v && !on_path(a,\
    \ b, u)) return std::nullopt;\n        return std::pair{u, v};\n    }\n\n    bool\
    \ is_ancestor(int u, int v, int r) const {\n        return lca(u, v, r) == u;\n\
    \    }\n\n    bool in_subtree(int v, int u, int r) const {\n        return is_ancestor(u,\
    \ v, r);\n    }\n\n    int parent_with_root(int v, int r) const {\n        if\
    \ (!is_ancestor(v, r)) return parent[v];\n        if (v == r) return -1;\n   \
    \     // The first minimum is the first return to v after entering r.\n      \
    \  // Its predecessor is the child of v on the path to r.\n        const int last\
    \ = first[v] + 2 * (subtree_size[v] - 1);\n        return euler[_rmq.argmin(first[r],\
    \ last + 1) - 1];\n    }\n\n    int subtree_size_with_root(int v, int r) const\
    \ {\n        const int p = parent_with_root(v, r);\n        if (p == -1) return\
    \ int(order.size());\n        if (p == parent[v]) return subtree_size[v];\n  \
    \      return int(order.size()) - subtree_size[p];\n    }\n\n    std::array<std::pair<int,\
    \ int>, 2> subtree_ranges(int v, int r) const {\n        const int p = parent_with_root(v,\
    \ r);\n        const int n = int(order.size());\n        if (p == -1) return {std::pair{0,\
    \ n}, std::pair{n, n}};\n        if (p == parent[v]) return {subtree_range(v),\
    \ std::pair{n, n}};\n        return {std::pair{0, tin[p]}, std::pair{tout[p],\
    \ n}};\n    }\n\n    int dist_edges(int u, int v) const {\n        int w = lca(u,\
    \ v);\n        return depth[u] + depth[v] - 2 * depth[w];\n    }\n\n    T dist_cost(int\
    \ u, int v) const {\n        int w = lca(u, v);\n        return internal::path_sum(dist[u],\
    \ dist[v], dist[w], dist[w]);\n    }\n\n    std::pair<int, int> subtree_range(int\
    \ v) const {\n        check_vertex(v);\n        return {tin[v], tout[v]};\n  \
    \  }\n};\n\n}  // namespace tree\n}  // namespace m1une\n\n\n#line 15 \"graph/tree/active_vertices.hpp\"\
    \n\nnamespace m1une::tree {\n\nnamespace detail {\ntemplate <class T>\nvoid check_active_tree(const\
    \ m1une::graph::Graph<T>& g, const Lca<T>& lca) {\n    assert(g.edge_count() ==\
    \ (g.size() ? g.size() - 1 : 0));\n    assert(int(lca.order.size()) == g.size());\n\
    \    (void)g;\n    (void)lca;\n}\n}  // namespace detail\n\n// The diameter of\
    \ a union is attained by two of the four input endpoints.\ntemplate <class T =\
    \ int>\nclass ActiveTreeDiameter {\n   public:\n    struct Diameter {\n      \
    \  int from = -1, to = -1;\n        T cost{};\n    };\n\n   private:\n    Lca<T>\
    \ _lca;\n    std::vector<Diameter> _seg;\n    int _count = 0;\n\n    Diameter\
    \ merge(const Diameter& a, const Diameter& b) const {\n        if (a.from == -1)\
    \ return b;\n        if (b.from == -1) return a;\n        Diameter best = a.cost\
    \ < b.cost ? b : a;\n        for (int u : {a.from, a.to}) {\n            for (int\
    \ v : {b.from, b.to}) {\n                T d = _lca.dist_cost(u, v);\n       \
    \         if (best.cost < d || best.from == best.to) best = {u, v, d};\n     \
    \           if (b.from == b.to) break;\n            }\n            if (a.from\
    \ == a.to) break;\n        }\n        return best;\n    }\n\n    bool set_active(int\
    \ v, bool active) {\n        if (contains(v) == active) return false;\n      \
    \  _count += active ? 1 : -1;\n        int i = _lca.size() + v;\n        _seg[i]\
    \ = active ? Diameter{v, v, T{}} : Diameter{};\n        while ((i >>= 1) > 0)\
    \ _seg[i] = merge(_seg[i * 2], _seg[i * 2 + 1]);\n        return true;\n    }\n\
    \n   public:\n    explicit ActiveTreeDiameter(const m1une::graph::Graph<T>& g)\n\
    \        : _lca(g), _seg(2 * g.size()) {\n        detail::check_active_tree(g,\
    \ _lca);\n    }\n\n    int size() const { return _count; }\n    bool contains(int\
    \ v) const {\n        assert(0 <= v && v < _lca.size());\n        return _seg[_lca.size()\
    \ + v].from != -1;\n    }\n    bool insert(int v) { return set_active(v, true);\
    \ }\n    bool erase(int v) { return set_active(v, false); }\n\n    std::optional<Diameter>\
    \ diameter() const {\n        if (!_count) return std::nullopt;\n        return\
    \ _seg[1];\n    }\n\n    std::optional<std::pair<T, int>> farthest(int v) const\
    \ {\n        assert(0 <= v && v < _lca.size());\n        if (!_count) return std::nullopt;\n\
    \        const auto& d = _seg[1];\n        T x = _lca.dist_cost(v, d.from), y\
    \ = _lca.dist_cost(v, d.to);\n        if (x < y) return std::pair{y, d.to};\n\
    \        return std::pair{x, d.from};\n    }\n};\n\n// Each centroid has a min-heap\
    \ for its decomposition subtree. An active\n// vertex records one heap position\
    \ for each ancestor, indexed by depth.\ntemplate <class T = int>\nclass NearestActiveVertex\
    \ {\n    using Entry = std::pair<T, int>;\n    Lca<T> _lca;\n    std::vector<int>\
    \ _parent, _depth;\n    std::vector<std::vector<Entry>> _heap;\n    std::vector<std::vector<int>>\
    \ _position;\n    int _count = 0;\n\n    void place(int c, int i, const Entry&\
    \ x) {\n        _heap[c][i] = x;\n        _position[x.second][_depth[c]] = i;\n\
    \    }\n\n    void repair(int c, int i, const Entry& x) {\n        auto& heap\
    \ = _heap[c];\n        if (i && x < heap[(i - 1) / 2]) {\n            do {\n \
    \               int p = (i - 1) / 2;\n                place(c, i, heap[p]);\n\
    \                i = p;\n            } while (i && x < heap[(i - 1) / 2]);\n \
    \       } else {\n            while (i < int(heap.size()) / 2) {\n           \
    \     int child = 2 * i + 1;\n                if (child + 1 < int(heap.size())\
    \ && heap[child + 1] < heap[child]) ++child;\n                if (!(heap[child]\
    \ < x)) break;\n                place(c, i, heap[child]);\n                i =\
    \ child;\n            }\n        }\n        place(c, i, x);\n    }\n\n   public:\n\
    \    explicit NearestActiveVertex(const m1une::graph::Graph<T>& g)\n        :\
    \ _lca(g), _heap(g.size()), _position(g.size()) {\n        detail::check_active_tree(g,\
    \ _lca);\n        CentroidDecomposition<T> cd(g);\n        _parent = std::move(cd.parent);\n\
    \        _depth = std::move(cd.depth);\n    }\n\n    int size() const { return\
    \ _count; }\n    bool contains(int v) const {\n        assert(0 <= v && v < _lca.size());\n\
    \        return !_position[v].empty();\n    }\n\n    bool insert(int v) {\n  \
    \      if (contains(v)) return false;\n        _position[v].resize(_depth[v] +\
    \ 1);\n        ++_count;\n        for (int c = v; c != -1; c = _parent[c]) {\n\
    \            auto& heap = _heap[c];\n            heap.emplace_back();\n      \
    \      repair(c, int(heap.size()) - 1, Entry{_lca.dist_cost(c, v), v});\n    \
    \    }\n        return true;\n    }\n\n    bool erase(int v) {\n        if (!contains(v))\
    \ return false;\n        for (int c = v; c != -1; c = _parent[c]) {\n        \
    \    int i = _position[v][_depth[c]];\n            auto& heap = _heap[c];\n  \
    \          Entry last = heap.back();\n            heap.pop_back();\n         \
    \   if (i < int(heap.size())) repair(c, i, last);\n        }\n        _position[v].clear();\n\
    \        --_count;\n        return true;\n    }\n\n    std::optional<std::pair<T,\
    \ int>> nearest(int v) const {\n        assert(0 <= v && v < _lca.size());\n \
    \       std::optional<Entry> best;\n        for (int c = v; c != -1; c = _parent[c])\
    \ {\n            if (_heap[c].empty()) continue;\n            // A detour via\
    \ c may overflow. Use the actual distance instead.\n            int u = _heap[c].front().second;\n\
    \            Entry candidate{_lca.dist_cost(u, v), u};\n            if (!best\
    \ || candidate < *best) best = candidate;\n        }\n        return best;\n \
    \   }\n};\n\n// Sum distances to marked vertices. Each query counts a vertex at\
    \ the first\n// shared centroid, subtracting the branch containing the query vertex.\n\
    template <class T = int, class Sum = long long>\nclass ActiveTreeDistanceSum {\n\
    \    Lca<T> _lca;\n    std::vector<int> _parent, _count;\n    std::vector<Sum>\
    \ _sum, _to_parent;\n    std::vector<char> _active;\n    Sum _pairs{};\n    int\
    \ _size = 0;\n\n    bool set_active(int v, bool active) {\n        if (contains(v)\
    \ == active) return false;\n        int delta = active ? 1 : -1;\n        _active[v]\
    \ = active;\n        _size += delta;\n        int skip = 0;\n        Sum excluded{};\n\
    \        for (int c = v, child = -1; c != -1; child = c, c = _parent[c]) {\n \
    \           Sum d = _lca.dist_cost(c, v);\n            Sum contribution = (_sum[c]\
    \ - excluded) + d * (_count[c] - skip);\n            if (active) _pairs += contribution;\n\
    \            else _pairs -= contribution;\n            if (child != -1) {\n  \
    \              if (active) _to_parent[child] += d;\n                else _to_parent[child]\
    \ -= d;\n            }\n            // Carry the pre-update totals to the next\
    \ ancestor.\n            skip = _count[c];\n            excluded = _to_parent[c];\n\
    \            _count[c] += delta;\n            if (active) _sum[c] += d;\n    \
    \        else _sum[c] -= d;\n        }\n        return true;\n    }\n\n   public:\n\
    \    explicit ActiveTreeDistanceSum(const m1une::graph::Graph<T>& g)\n       \
    \ : _lca(g), _parent(CentroidDecomposition<T>(g).parent), _count(g.size()),\n\
    \          _sum(g.size()), _to_parent(g.size()), _active(g.size()) {\n       \
    \ detail::check_active_tree(g, _lca);\n    }\n\n    int size() const { return\
    \ _size; }\n    bool contains(int v) const {\n        assert(0 <= v && v < _lca.size());\n\
    \        return _active[v];\n    }\n    bool insert(int v) { return set_active(v,\
    \ true); }\n    bool erase(int v) { return set_active(v, false); }\n    Sum pair_sum()\
    \ const { return _pairs; }\n\n    Sum sum(int v) const {\n        assert(0 <=\
    \ v && v < _lca.size());\n        Sum result{};\n        for (int c = v, child\
    \ = -1; c != -1; child = c, c = _parent[c]) {\n            int k = _count[c] -\
    \ (child == -1 ? 0 : _count[child]);\n            result += _sum[c] - (child ==\
    \ -1 ? Sum{} : _to_parent[child]);\n            result += Sum(_lca.dist_cost(c,\
    \ v)) * k;\n        }\n        return result;\n    }\n};\n\n// In cyclic preorder,\
    \ the path between the two neighbors contains the\n// attachment point of the\
    \ new vertex to the old spanning subtree.\ntemplate <class T = int>\nclass ActiveSteinerTree\
    \ {\n    Lca<T> _lca;\n    std::set<int> _order;\n    T _weight{};\n\n    T extra(int\
    \ v, std::set<int>::const_iterator next) const {\n        if (_order.empty())\
    \ return T{};\n        if (next == _order.end()) next = _order.begin();\n    \
    \    auto prev = std::prev(next == _order.begin() ? _order.end() : next);\n  \
    \      int x = _lca.project(_lca.order[*prev], _lca.order[*next], v);\n      \
    \  return _lca.dist_cost(v, x);\n    }\n\n   public:\n    explicit ActiveSteinerTree(const\
    \ m1une::graph::Graph<T>& g) : _lca(g) {\n        detail::check_active_tree(g,\
    \ _lca);\n    }\n\n    int size() const { return int(_order.size()); }\n    T\
    \ weight() const { return _weight; }\n    bool contains(int v) const {\n     \
    \   assert(0 <= v && v < _lca.size());\n        return _order.contains(_lca.tin[v]);\n\
    \    }\n\n    bool insert(int v) {\n        assert(0 <= v && v < _lca.size());\n\
    \        int i = _lca.tin[v];\n        auto it = _order.lower_bound(i);\n    \
    \    if (it != _order.end() && *it == i) return false;\n        _weight += extra(v,\
    \ it);\n        _order.insert(it, i);\n        return true;\n    }\n\n    bool\
    \ erase(int v) {\n        assert(0 <= v && v < _lca.size());\n        auto it\
    \ = _order.find(_lca.tin[v]);\n        if (it == _order.end()) return false;\n\
    \        _weight -= extra(v, _order.erase(it));\n        return true;\n    }\n\
    };\n\n}  // namespace m1une::tree\n\n\n"
  code: "#ifndef M1UNE_GRAPH_TREE_ACTIVE_VERTICES_HPP\n#define M1UNE_GRAPH_TREE_ACTIVE_VERTICES_HPP\
    \ 1\n\n#include <algorithm>\n#include <cassert>\n#include <iterator>\n#include\
    \ <limits>\n#include <optional>\n#include <set>\n#include <utility>\n#include\
    \ <vector>\n\n#include \"centroid_decomposition.hpp\"\n#include \"lca.hpp\"\n\n\
    namespace m1une::tree {\n\nnamespace detail {\ntemplate <class T>\nvoid check_active_tree(const\
    \ m1une::graph::Graph<T>& g, const Lca<T>& lca) {\n    assert(g.edge_count() ==\
    \ (g.size() ? g.size() - 1 : 0));\n    assert(int(lca.order.size()) == g.size());\n\
    \    (void)g;\n    (void)lca;\n}\n}  // namespace detail\n\n// The diameter of\
    \ a union is attained by two of the four input endpoints.\ntemplate <class T =\
    \ int>\nclass ActiveTreeDiameter {\n   public:\n    struct Diameter {\n      \
    \  int from = -1, to = -1;\n        T cost{};\n    };\n\n   private:\n    Lca<T>\
    \ _lca;\n    std::vector<Diameter> _seg;\n    int _count = 0;\n\n    Diameter\
    \ merge(const Diameter& a, const Diameter& b) const {\n        if (a.from == -1)\
    \ return b;\n        if (b.from == -1) return a;\n        Diameter best = a.cost\
    \ < b.cost ? b : a;\n        for (int u : {a.from, a.to}) {\n            for (int\
    \ v : {b.from, b.to}) {\n                T d = _lca.dist_cost(u, v);\n       \
    \         if (best.cost < d || best.from == best.to) best = {u, v, d};\n     \
    \           if (b.from == b.to) break;\n            }\n            if (a.from\
    \ == a.to) break;\n        }\n        return best;\n    }\n\n    bool set_active(int\
    \ v, bool active) {\n        if (contains(v) == active) return false;\n      \
    \  _count += active ? 1 : -1;\n        int i = _lca.size() + v;\n        _seg[i]\
    \ = active ? Diameter{v, v, T{}} : Diameter{};\n        while ((i >>= 1) > 0)\
    \ _seg[i] = merge(_seg[i * 2], _seg[i * 2 + 1]);\n        return true;\n    }\n\
    \n   public:\n    explicit ActiveTreeDiameter(const m1une::graph::Graph<T>& g)\n\
    \        : _lca(g), _seg(2 * g.size()) {\n        detail::check_active_tree(g,\
    \ _lca);\n    }\n\n    int size() const { return _count; }\n    bool contains(int\
    \ v) const {\n        assert(0 <= v && v < _lca.size());\n        return _seg[_lca.size()\
    \ + v].from != -1;\n    }\n    bool insert(int v) { return set_active(v, true);\
    \ }\n    bool erase(int v) { return set_active(v, false); }\n\n    std::optional<Diameter>\
    \ diameter() const {\n        if (!_count) return std::nullopt;\n        return\
    \ _seg[1];\n    }\n\n    std::optional<std::pair<T, int>> farthest(int v) const\
    \ {\n        assert(0 <= v && v < _lca.size());\n        if (!_count) return std::nullopt;\n\
    \        const auto& d = _seg[1];\n        T x = _lca.dist_cost(v, d.from), y\
    \ = _lca.dist_cost(v, d.to);\n        if (x < y) return std::pair{y, d.to};\n\
    \        return std::pair{x, d.from};\n    }\n};\n\n// Each centroid has a min-heap\
    \ for its decomposition subtree. An active\n// vertex records one heap position\
    \ for each ancestor, indexed by depth.\ntemplate <class T = int>\nclass NearestActiveVertex\
    \ {\n    using Entry = std::pair<T, int>;\n    Lca<T> _lca;\n    std::vector<int>\
    \ _parent, _depth;\n    std::vector<std::vector<Entry>> _heap;\n    std::vector<std::vector<int>>\
    \ _position;\n    int _count = 0;\n\n    void place(int c, int i, const Entry&\
    \ x) {\n        _heap[c][i] = x;\n        _position[x.second][_depth[c]] = i;\n\
    \    }\n\n    void repair(int c, int i, const Entry& x) {\n        auto& heap\
    \ = _heap[c];\n        if (i && x < heap[(i - 1) / 2]) {\n            do {\n \
    \               int p = (i - 1) / 2;\n                place(c, i, heap[p]);\n\
    \                i = p;\n            } while (i && x < heap[(i - 1) / 2]);\n \
    \       } else {\n            while (i < int(heap.size()) / 2) {\n           \
    \     int child = 2 * i + 1;\n                if (child + 1 < int(heap.size())\
    \ && heap[child + 1] < heap[child]) ++child;\n                if (!(heap[child]\
    \ < x)) break;\n                place(c, i, heap[child]);\n                i =\
    \ child;\n            }\n        }\n        place(c, i, x);\n    }\n\n   public:\n\
    \    explicit NearestActiveVertex(const m1une::graph::Graph<T>& g)\n        :\
    \ _lca(g), _heap(g.size()), _position(g.size()) {\n        detail::check_active_tree(g,\
    \ _lca);\n        CentroidDecomposition<T> cd(g);\n        _parent = std::move(cd.parent);\n\
    \        _depth = std::move(cd.depth);\n    }\n\n    int size() const { return\
    \ _count; }\n    bool contains(int v) const {\n        assert(0 <= v && v < _lca.size());\n\
    \        return !_position[v].empty();\n    }\n\n    bool insert(int v) {\n  \
    \      if (contains(v)) return false;\n        _position[v].resize(_depth[v] +\
    \ 1);\n        ++_count;\n        for (int c = v; c != -1; c = _parent[c]) {\n\
    \            auto& heap = _heap[c];\n            heap.emplace_back();\n      \
    \      repair(c, int(heap.size()) - 1, Entry{_lca.dist_cost(c, v), v});\n    \
    \    }\n        return true;\n    }\n\n    bool erase(int v) {\n        if (!contains(v))\
    \ return false;\n        for (int c = v; c != -1; c = _parent[c]) {\n        \
    \    int i = _position[v][_depth[c]];\n            auto& heap = _heap[c];\n  \
    \          Entry last = heap.back();\n            heap.pop_back();\n         \
    \   if (i < int(heap.size())) repair(c, i, last);\n        }\n        _position[v].clear();\n\
    \        --_count;\n        return true;\n    }\n\n    std::optional<std::pair<T,\
    \ int>> nearest(int v) const {\n        assert(0 <= v && v < _lca.size());\n \
    \       std::optional<Entry> best;\n        for (int c = v; c != -1; c = _parent[c])\
    \ {\n            if (_heap[c].empty()) continue;\n            // A detour via\
    \ c may overflow. Use the actual distance instead.\n            int u = _heap[c].front().second;\n\
    \            Entry candidate{_lca.dist_cost(u, v), u};\n            if (!best\
    \ || candidate < *best) best = candidate;\n        }\n        return best;\n \
    \   }\n};\n\n// Sum distances to marked vertices. Each query counts a vertex at\
    \ the first\n// shared centroid, subtracting the branch containing the query vertex.\n\
    template <class T = int, class Sum = long long>\nclass ActiveTreeDistanceSum {\n\
    \    Lca<T> _lca;\n    std::vector<int> _parent, _count;\n    std::vector<Sum>\
    \ _sum, _to_parent;\n    std::vector<char> _active;\n    Sum _pairs{};\n    int\
    \ _size = 0;\n\n    bool set_active(int v, bool active) {\n        if (contains(v)\
    \ == active) return false;\n        int delta = active ? 1 : -1;\n        _active[v]\
    \ = active;\n        _size += delta;\n        int skip = 0;\n        Sum excluded{};\n\
    \        for (int c = v, child = -1; c != -1; child = c, c = _parent[c]) {\n \
    \           Sum d = _lca.dist_cost(c, v);\n            Sum contribution = (_sum[c]\
    \ - excluded) + d * (_count[c] - skip);\n            if (active) _pairs += contribution;\n\
    \            else _pairs -= contribution;\n            if (child != -1) {\n  \
    \              if (active) _to_parent[child] += d;\n                else _to_parent[child]\
    \ -= d;\n            }\n            // Carry the pre-update totals to the next\
    \ ancestor.\n            skip = _count[c];\n            excluded = _to_parent[c];\n\
    \            _count[c] += delta;\n            if (active) _sum[c] += d;\n    \
    \        else _sum[c] -= d;\n        }\n        return true;\n    }\n\n   public:\n\
    \    explicit ActiveTreeDistanceSum(const m1une::graph::Graph<T>& g)\n       \
    \ : _lca(g), _parent(CentroidDecomposition<T>(g).parent), _count(g.size()),\n\
    \          _sum(g.size()), _to_parent(g.size()), _active(g.size()) {\n       \
    \ detail::check_active_tree(g, _lca);\n    }\n\n    int size() const { return\
    \ _size; }\n    bool contains(int v) const {\n        assert(0 <= v && v < _lca.size());\n\
    \        return _active[v];\n    }\n    bool insert(int v) { return set_active(v,\
    \ true); }\n    bool erase(int v) { return set_active(v, false); }\n    Sum pair_sum()\
    \ const { return _pairs; }\n\n    Sum sum(int v) const {\n        assert(0 <=\
    \ v && v < _lca.size());\n        Sum result{};\n        for (int c = v, child\
    \ = -1; c != -1; child = c, c = _parent[c]) {\n            int k = _count[c] -\
    \ (child == -1 ? 0 : _count[child]);\n            result += _sum[c] - (child ==\
    \ -1 ? Sum{} : _to_parent[child]);\n            result += Sum(_lca.dist_cost(c,\
    \ v)) * k;\n        }\n        return result;\n    }\n};\n\n// In cyclic preorder,\
    \ the path between the two neighbors contains the\n// attachment point of the\
    \ new vertex to the old spanning subtree.\ntemplate <class T = int>\nclass ActiveSteinerTree\
    \ {\n    Lca<T> _lca;\n    std::set<int> _order;\n    T _weight{};\n\n    T extra(int\
    \ v, std::set<int>::const_iterator next) const {\n        if (_order.empty())\
    \ return T{};\n        if (next == _order.end()) next = _order.begin();\n    \
    \    auto prev = std::prev(next == _order.begin() ? _order.end() : next);\n  \
    \      int x = _lca.project(_lca.order[*prev], _lca.order[*next], v);\n      \
    \  return _lca.dist_cost(v, x);\n    }\n\n   public:\n    explicit ActiveSteinerTree(const\
    \ m1une::graph::Graph<T>& g) : _lca(g) {\n        detail::check_active_tree(g,\
    \ _lca);\n    }\n\n    int size() const { return int(_order.size()); }\n    T\
    \ weight() const { return _weight; }\n    bool contains(int v) const {\n     \
    \   assert(0 <= v && v < _lca.size());\n        return _order.contains(_lca.tin[v]);\n\
    \    }\n\n    bool insert(int v) {\n        assert(0 <= v && v < _lca.size());\n\
    \        int i = _lca.tin[v];\n        auto it = _order.lower_bound(i);\n    \
    \    if (it != _order.end() && *it == i) return false;\n        _weight += extra(v,\
    \ it);\n        _order.insert(it, i);\n        return true;\n    }\n\n    bool\
    \ erase(int v) {\n        assert(0 <= v && v < _lca.size());\n        auto it\
    \ = _order.find(_lca.tin[v]);\n        if (it == _order.end()) return false;\n\
    \        _weight -= extra(v, _order.erase(it));\n        return true;\n    }\n\
    };\n\n}  // namespace m1une::tree\n\n#endif  // M1UNE_GRAPH_TREE_ACTIVE_VERTICES_HPP\n"
  dependsOn:
  - graph/tree/centroid_decomposition.hpp
  - graph/graph.hpp
  - graph/tree/lca.hpp
  - ds/range_query/linear_rmq.hpp
  - graph/tree/detail/path_sum.hpp
  isVerificationFile: false
  path: graph/tree/active_vertices.hpp
  requiredBy:
  - graph/tree/all.hpp
  - graph/all.hpp
  timestamp: '2026-12-24 15:15:53+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/tree/tree_algorithms.test.cpp
  - verify/graph/tree/distance_frequency.test.cpp
  - verify/graph/tree/active_vertices.test.cpp
  - verify/graph/graph_algorithms.test.cpp
documentation_of: graph/tree/active_vertices.hpp
layout: document
title: Active Vertices on a Tree
---

## Overview

Mark or unmark vertices on a fixed connected undirected tree using
four independent indexes in `m1une::tree`. All start empty. Supply a tree
with no disabled edges, or an empty graph. Use nonnegative integer weights
of type `T` (default `int`) with every path cost and requested total in range.

`ActiveTreeDiameter` merges endpoint pairs in a segment tree. A farthest
vertex is always among those endpoints. `NearestActiveVertex` uses the
[centroid tree](https://m1une.github.io/m1une_library/graph/tree/centroid_decomposition.hpp).
At the centroid separating a query from its nearest vertex, the path passes
through the centroid, so checking the minimum from each ancestor suffices.
`ActiveTreeDistanceSum<T, Sum = long long>` keeps both counts and sums of
distances at each centroid. A query excludes the child branch containing
the query vertex to count every marked vertex exactly once. Choose `Sum`
large enough for the sum from any vertex and the total over all unordered
pairs, for example `__int128_t` on a large weighted tree.
`ActiveSteinerTree` tracks Euler-order neighbors and adds or removes just
the branch from the changed vertex to their connecting path.

For $N$ vertices the diameter, distance sum and Steiner indexes each use
$O(N)$ space. The nearest index stores a min-heap at each centroid. Each
active vertex keeps its positions in the ancestor heaps so erasing a vertex
removes its entries immediately. Vector capacities are reused. If $K$ distinct
vertices have ever been inserted, space is $O(N+K\log(N+1))$. Repeated
updates to the same set of vertices cannot grow storage without bound.
Queries never mutate the indexes.

## Methods

| Signature | Behavior | Time |
| --- | --- | --- |
| `explicit ActiveTreeDiameter(const m1une::graph::Graph<T>& g)` | Build the diameter index. | $O(N)$ |
| `explicit NearestActiveVertex(const m1une::graph::Graph<T>& g)` | Build the nearest index. | $O(N\log N)$ |
| `explicit ActiveTreeDistanceSum(const m1une::graph::Graph<T>& g)` | Build the distance sum index. | $O(N\log N)$ |
| `explicit ActiveSteinerTree(const m1une::graph::Graph<T>& g)` | Build the subtree weight index. | $O(N)$ |
| `int size() const` | Active count in any index. | $O(1)$ |
| `bool contains(int v) const` | Is v active? | $O(\log N)$ for Steiner, $O(1)$ otherwise |
| `bool insert(int v)` | Activate v. Return true exactly when the set changed. | Amortized $O(\log^2 N)$ for nearest, $O(\log N)$ otherwise |
| `bool erase(int v)` | Deactivate v with the same return convention. | $O(\log^2 N)$ for nearest, $O(\log N)$ otherwise |
| `std::optional<Diameter> diameter() const` | Diameter index. Fields `int from, to` and `T cost`. Equal endpoints for a singleton. | $O(1)$ |
| `std::optional<std::pair<T, int>> farthest(int v) const` | Diameter index. Distance and any maximizing active vertex. | $O(1)$ |
| `std::optional<std::pair<T, int>> nearest(int v) const` | Nearest index. Distance and smallest minimizing vertex ID. | $O(\log N)$ |
| `Sum sum(int v) const` | Sum of distances from v to the active set. | $O(\log N)$ |
| `Sum pair_sum() const` | Sum over unordered pairs in the active set. | $O(1)$ |
| `T weight() const` | Steiner index. Weight of the minimal connecting subtree. Zero for at most one vertex. | $O(1)$ |

The three optional queries return `std::nullopt` when the active set is empty.

## Example

<!-- verify-run -->
```cpp
#include "graph/tree/active_vertices.hpp"
#include <cassert>
int main() {
    m1une::graph::Graph<> g(4);
    for (int v = 1; v < 4; ++v) g.add_edge(0, v);
    m1une::tree::ActiveTreeDiameter d(g);
    m1une::tree::NearestActiveVertex q(g);
    m1une::tree::ActiveSteinerTree s(g);
    m1une::tree::ActiveTreeDistanceSum sums(g);
    for (int v : {1, 2, 3}) {
        d.insert(v);
        q.insert(v);
        s.insert(v);
        sums.insert(v);
    }
    assert(d.diameter()->cost == 2 && d.farthest(1)->first == 2);
    assert(sums.sum(0) == 3 && sums.pair_sum() == 6);
    q.erase(1);
    assert(q.nearest(1)->second == 2 && s.weight() == 3);
}
```
