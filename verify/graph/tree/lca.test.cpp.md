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
    path: graph/tree/detail/level_ancestor.hpp
    title: graph/tree/detail/level_ancestor.hpp
  - icon: ':heavy_check_mark:'
    path: graph/tree/detail/path_sum.hpp
    title: graph/tree/detail/path_sum.hpp
  - icon: ':heavy_check_mark:'
    path: graph/tree/heavy_light_decomposition.hpp
    title: Heavy Light Decomposition
  - icon: ':heavy_check_mark:'
    path: graph/tree/lca.hpp
    title: Lowest Common Ancestor (LCA)
  - icon: ':heavy_check_mark:'
    path: graph/tree/lca.hpp
    title: Lowest Common Ancestor (LCA)
  - icon: ':heavy_check_mark:'
    path: graph/tree/rooted_tree.hpp
    title: Rooted Tree
  - icon: ':heavy_check_mark:'
    path: graph/tree/virtual_tree.hpp
    title: Virtual Tree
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
    PROBLEM: https://judge.yosupo.jp/problem/lca
    links:
    - https://judge.yosupo.jp/problem/lca
  bundledCode: "#line 1 \"verify/graph/tree/lca.test.cpp\"\n#define PROBLEM \"https://judge.yosupo.jp/problem/lca\"\
    \n\n#line 1 \"graph/tree/lca.hpp\"\n\n\n\n#include <algorithm>\n#include <array>\n\
    #include <cassert>\n#include <limits>\n#include <optional>\n#include <utility>\n\
    #include <vector>\n\n#line 1 \"ds/range_query/linear_rmq.hpp\"\n\n\n\n#include\
    \ <bit>\n#line 9 \"ds/range_query/linear_rmq.hpp\"\n\nnamespace m1une::ds {\n\n\
    template <class T>\nclass LinearRMQ {\n    std::vector<T> _values;\n    std::vector<unsigned>\
    \ _mask;\n    std::vector<std::vector<int>> _table;\n    int _width = 1;\n\n \
    \   // Candidates are passed in interval order. Keep the first on ties.\n    int\
    \ better(int a, int b) const {\n        return _values[b] < _values[a] ? b : a;\n\
    \    }\n\n    // The stack at r contains exactly the suffix minima of its block\
    \ up to r.\n    int within(int base, int l, int r) const {\n        return base\
    \ + std::countr_zero(_mask[r] & (~0u << (l - base)));\n    }\n\n   public:\n \
    \   LinearRMQ() = default;\n\n    explicit LinearRMQ(std::vector<T> values) :\
    \ _values(std::move(values)) {\n        assert(_values.size() <= std::numeric_limits<int>::max());\n\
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
    \n\n#line 1 \"graph/graph.hpp\"\n\n\n\n#line 10 \"graph/graph.hpp\"\n\nnamespace\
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
    \ namespace graph\n}  // namespace m1une\n\n\n#line 1 \"graph/tree/detail/path_sum.hpp\"\
    \n\n\n\n#line 6 \"graph/tree/detail/path_sum.hpp\"\n#include <type_traits>\n\n\
    namespace m1une::tree::internal {\n\n// Cancel each branch's shared prefix before\
    \ adding the two contributions.\n// With signed weights even a single branch may\
    \ exceed T before cancellation.\ntemplate <class T>\nT path_sum(const T& first,\
    \ const T& second, const T& above_first, const T& above_second) {\n    if constexpr\
    \ (std::numeric_limits<T>::is_integer && sizeof(T) <= 8) {\n        using Wide\
    \ = std::conditional_t<(sizeof(T) <= 4), long long, __int128_t>;\n        const\
    \ Wide sum = (Wide(first) - above_first) + (Wide(second) - above_second);\n  \
    \      assert(std::numeric_limits<T>::lowest() <= sum && sum <= std::numeric_limits<T>::max());\n\
    \        return T(sum);\n    } else {\n        return (first - above_first) +\
    \ (second - above_second);\n    }\n}\n\n}  // namespace m1une::tree::internal\n\
    \n\n#line 15 \"graph/tree/lca.hpp\"\n\nnamespace m1une {\nnamespace tree {\n\n\
    template <class T = int>\nstruct Lca {\n    using cost_type = T;\n    using edge_type\
    \ = m1une::graph::Edge<T>;\n\n    int root;\n    std::vector<int> parent;\n  \
    \  std::vector<int> parent_edge;\n    std::vector<int> depth;\n    std::vector<T>\
    \ dist;\n    std::vector<int> subtree_size;\n    std::vector<int> tin;\n    std::vector<int>\
    \ tout;\n    std::vector<int> order;\n    std::vector<int> first;\n    std::vector<int>\
    \ euler;\n\n   private:\n    int _n;\n    m1une::ds::LinearRMQ<int> _rmq;\n\n\
    \    void check_vertex(int v) const {\n        assert(0 <= v && v < _n);\n   \
    \     assert(first[v] != -1);\n    }\n\n    void build_tour(const m1une::graph::Graph<T>&\
    \ g) {\n        std::vector<int> it(_n, 0);\n        std::vector<int> stack =\
    \ {root};\n        parent[root] = -1;\n\n        int timer = 0;\n        tin[root]\
    \ = timer++;\n        order.push_back(root);\n        first[root] = 0;\n     \
    \   euler.push_back(root);\n\n        while (!stack.empty()) {\n            int\
    \ v = stack.back();\n            if (it[v] < int(g[v].size())) {\n           \
    \     const auto& e = g[v][it[v]++];\n                if (!e.alive) continue;\n\
    \                if (parent[e.to] != -2) continue;\n                parent[e.to]\
    \ = v;\n                parent_edge[e.to] = e.id;\n                depth[e.to]\
    \ = depth[v] + 1;\n                dist[e.to] = dist[v] + e.cost;\n          \
    \      tin[e.to] = timer++;\n                order.push_back(e.to);\n        \
    \        first[e.to] = int(euler.size());\n                euler.push_back(e.to);\n\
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
    \  }\n};\n\n}  // namespace tree\n}  // namespace m1une\n\n\n#line 1 \"graph/tree/heavy_light_decomposition.hpp\"\
    \n\n\n\n#line 10 \"graph/tree/heavy_light_decomposition.hpp\"\n\n#line 13 \"graph/tree/heavy_light_decomposition.hpp\"\
    \n\nnamespace m1une {\nnamespace tree {\n\nstruct HldPathSegment {\n    int l;\n\
    \    int r;\n    bool reversed;\n};\n\ntemplate <class T = int>\nstruct HeavyLightDecomposition\
    \ {\n    using cost_type = T;\n    using edge_type = m1une::graph::Edge<T>;\n\n\
    \    int root;\n    std::vector<int> parent;\n    std::vector<int> parent_edge;\n\
    \    std::vector<int> depth;\n    std::vector<T> dist;\n    std::vector<int> subtree_size;\n\
    \    std::vector<int> heavy;\n    std::vector<int> head;\n    std::vector<int>\
    \ tin;\n    std::vector<int> tout;\n    std::vector<int> order;\n\n   private:\n\
    \    int _n;\n\n    void check_vertex(int v) const {\n        assert(0 <= v &&\
    \ v < _n);\n        assert(tin[v] != -1);\n    }\n\n   public:\n    HeavyLightDecomposition()\
    \ : root(-1), _n(0) {}\n    explicit HeavyLightDecomposition(const m1une::graph::Graph<T>&\
    \ g, int root_ = 0) {\n        build(g, root_);\n    }\n\n    void build(const\
    \ m1une::graph::Graph<T>& g, int root_ = 0) {\n        _n = g.size();\n      \
    \  root = _n == 0 ? -1 : root_;\n        parent.assign(_n, -2);\n        parent_edge.assign(_n,\
    \ -1);\n        depth.assign(_n, 0);\n        dist.assign(_n, T(0));\n       \
    \ subtree_size.assign(_n, 1);\n        heavy.assign(_n, -1);\n        head.assign(_n,\
    \ -1);\n        tin.assign(_n, -1);\n        tout.assign(_n, -1);\n        order.clear();\n\
    \        order.reserve(_n);\n        if (_n == 0) return;\n        assert(0 <=\
    \ root && root < _n);\n\n        std::vector<int> dfs_order;\n        dfs_order.reserve(_n);\n\
    \        std::vector<int> stack = {root};\n        parent[root] = -1;\n      \
    \  while (!stack.empty()) {\n            int v = stack.back();\n            stack.pop_back();\n\
    \            dfs_order.push_back(v);\n            for (const auto& e : g[v]) {\n\
    \                if (!e.alive) continue;\n                if (parent[e.to] !=\
    \ -2) continue;\n                parent[e.to] = v;\n                parent_edge[e.to]\
    \ = e.id;\n                depth[e.to] = depth[v] + 1;\n                dist[e.to]\
    \ = dist[v] + e.cost;\n                stack.push_back(e.to);\n            }\n\
    \        }\n\n        for (int i = int(dfs_order.size()) - 1; i >= 0; i--) {\n\
    \            int v = dfs_order[i];\n            if (parent[v] == -1) continue;\n\
    \            int p = parent[v];\n            subtree_size[p] += subtree_size[v];\n\
    \            if (heavy[p] == -1 || subtree_size[heavy[p]] < subtree_size[v]) heavy[p]\
    \ = v;\n        }\n\n        order.assign(dfs_order.size(), -1);\n        int\
    \ timer = 0;\n        std::vector<std::pair<int, int>> starts = {std::pair<int,\
    \ int>{root, root}};\n        while (!starts.empty()) {\n            auto [start,\
    \ h] = starts.back();\n            starts.pop_back();\n            for (int v\
    \ = start; v != -1; v = heavy[v]) {\n                head[v] = h;\n          \
    \      tin[v] = timer;\n                order[timer++] = v;\n                for\
    \ (auto it = g[v].rbegin(); it != g[v].rend(); ++it) {\n                    if\
    \ (!it->alive) continue;\n                    int to = it->to;\n             \
    \       if (parent[to] != v || to == heavy[v]) continue;\n                   \
    \ starts.push_back({to, to});\n                }\n            }\n        }\n \
    \       for (int i = int(dfs_order.size()) - 1; i >= 0; i--) {\n            int\
    \ v = dfs_order[i];\n            tout[v] = tin[v] + subtree_size[v];\n       \
    \ }\n    }\n\n    int size() const {\n        return _n;\n    }\n\n    bool empty()\
    \ const {\n        return _n == 0;\n    }\n\n    bool is_ancestor(int u, int v)\
    \ const {\n        check_vertex(u);\n        check_vertex(v);\n        return\
    \ tin[u] <= tin[v] && tout[v] <= tout[u];\n    }\n\n    int lca(int u, int v)\
    \ const {\n        check_vertex(u);\n        check_vertex(v);\n        while (head[u]\
    \ != head[v]) {\n            if (depth[head[u]] < depth[head[v]]) std::swap(u,\
    \ v);\n            u = parent[head[u]];\n        }\n        return depth[u] <\
    \ depth[v] ? u : v;\n    }\n\n    int lca(int u, int v, int r) const {\n     \
    \   const int x = lca(u, v);\n        if (!is_ancestor(x, r)) return x;\n    \
    \    const int y = lca(u, r);\n        return x == y ? lca(v, r) : y;\n    }\n\
    \n    int parent_with_root(int v, int r) const {\n        if (!is_ancestor(v,\
    \ r)) return parent[v];\n        if (v == r) return -1;\n        return kth_ancestor(r,\
    \ depth[r] - depth[v] - 1);\n    }\n\n    int subtree_size_with_root(int v, int\
    \ r) const {\n        const int p = parent_with_root(v, r);\n        if (p ==\
    \ -1) return int(order.size());\n        if (p == parent[v]) return subtree_size[v];\n\
    \        return int(order.size()) - subtree_size[p];\n    }\n\n    int dist_edges(int\
    \ u, int v) const {\n        int w = lca(u, v);\n        return depth[u] + depth[v]\
    \ - 2 * depth[w];\n    }\n\n    T dist_cost(int u, int v) const {\n        int\
    \ w = lca(u, v);\n        return internal::path_sum(dist[u], dist[v], dist[w],\
    \ dist[w]);\n    }\n\n    int kth_ancestor(int v, int k) const {\n        check_vertex(v);\n\
    \        assert(0 <= k);\n        while (v != -1) {\n            int h = head[v];\n\
    \            int len = depth[v] - depth[h];\n            if (k <= len) return\
    \ order[tin[v] - k];\n            k -= len + 1;\n            v = parent[h];\n\
    \        }\n        return -1;\n    }\n\n    int jump(int from, int to, int k)\
    \ const {\n        check_vertex(from);\n        check_vertex(to);\n        assert(0\
    \ <= k);\n        int w = lca(from, to);\n        int up_len = depth[from] - depth[w];\n\
    \        int down_len = depth[to] - depth[w];\n        if (up_len + down_len <\
    \ k) return -1;\n        if (k <= up_len) return kth_ancestor(from, k);\n    \
    \    return kth_ancestor(to, down_len - (k - up_len));\n    }\n\n    std::pair<int,\
    \ int> subtree_range(int v, bool edge = false) const {\n        check_vertex(v);\n\
    \        return {tin[v] + (edge ? 1 : 0), tout[v]};\n    }\n\n    std::array<std::pair<int,\
    \ int>, 2> subtree_ranges(int v, int r, bool edge = false) const {\n        const\
    \ int p = parent_with_root(v, r);\n        const int n = int(order.size());\n\
    \        if (p == -1) return {std::pair{int(edge), n}, std::pair{n, n}};\n   \
    \     if (p == parent[v]) return {subtree_range(v, edge), std::pair{n, n}};\n\
    \        // In edge mode position 0 is unused and tin[p] is the boundary edge.\n\
    \        return {std::pair{int(edge), tin[p]}, std::pair{tout[p], n}};\n    }\n\
    \n    template <class F>\n    void for_each_path(int u, int v, F f, bool edge\
    \ = false) const {\n        check_vertex(u);\n        check_vertex(v);\n     \
    \   // Every light edge at least doubles the subtree size on the way up.\n   \
    \     std::array<HldPathSegment, std::numeric_limits<unsigned>::digits> down;\n\
    \        int count = 0;\n        while (head[u] != head[v]) {\n            if\
    \ (depth[head[u]] >= depth[head[v]]) {\n                f(tin[head[u]], tin[u]\
    \ + 1, true);\n                u = parent[head[u]];\n            } else {\n  \
    \              down[count++] = {tin[head[v]], tin[v] + 1, false};\n          \
    \      v = parent[head[v]];\n            }\n        }\n\n        if (depth[u]\
    \ >= depth[v]) {\n            if (!edge || u != v) f(tin[v] + int(edge), tin[u]\
    \ + 1, true);\n        } else {\n            f(tin[u] + int(edge), tin[v] + 1,\
    \ false);\n        }\n        while (count > 0) {\n            const auto& segment\
    \ = down[--count];\n            f(segment.l, segment.r, segment.reversed);\n \
    \       }\n    }\n\n    std::vector<HldPathSegment> path_segments(int u, int v,\
    \ bool edge = false) const {\n        std::vector<HldPathSegment> result;\n  \
    \      for_each_path(u, v, [&](int l, int r, bool reversed) {\n            result.push_back({l,\
    \ r, reversed});\n        }, edge);\n        return result;\n    }\n};\n\n}  //\
    \ namespace tree\n}  // namespace m1une\n\n\n#line 1 \"graph/tree/rooted_tree.hpp\"\
    \n\n\n\n#line 7 \"graph/tree/rooted_tree.hpp\"\n\n#line 1 \"graph/tree/detail/level_ancestor.hpp\"\
    \n\n\n\n#line 6 \"graph/tree/detail/level_ancestor.hpp\"\n\nnamespace m1une::tree::internal\
    \ {\n\n// A longest-child decomposition with each chain extended upward by its\n\
    // own length. Roots have depth zero, even when their parent is on a cycle.\n\
    class AncestorLadders {\n    std::vector<int> position, ladder;\n\n   public:\n\
    \    // Parents precede their children in order.\n    void build(const std::vector<int>&\
    \ order, const std::vector<int>& parent,\n               const std::vector<int>&\
    \ depth) {\n        position.assign(parent.size(), 0);\n        ladder.clear();\n\
    \        ladder.reserve(2 * order.size());\n        std::vector<int> child(parent.size(),\
    \ -1);\n        // Reuse position for the height until all longest children are\
    \ known.\n        for (auto it = order.rbegin(); it != order.rend(); ++it) {\n\
    \            int v = *it;\n            if (depth[v] == 0) continue;\n        \
    \    int p = parent[v];\n            if (position[p] <= position[v]) {\n     \
    \           position[p] = position[v] + 1;\n                child[p] = v;\n  \
    \          }\n        }\n        for (int leaf : order) {\n            if (child[leaf]\
    \ != -1) continue;\n            int v = leaf;\n            while (true) {\n  \
    \              position[v] = int(ladder.size());\n                ladder.push_back(v);\n\
    \                if (!depth[v] || child[parent[v]] != v) break;\n            \
    \    v = parent[v];\n            }\n            int length = depth[leaf] - depth[v]\
    \ + 1;\n            while (length-- && depth[v]) {\n                v = parent[v];\n\
    \                ladder.push_back(v);\n            }\n        }\n    }\n\n   \
    \ // Requires 0 <= k <= depth[v]. The first jump lands at a vertex\n    // of\
    \ height >= 2^bit, so its ladder covers the whole remainder.\n    int ancestor(const\
    \ std::vector<std::vector<int>>& up, int v, int k) const {\n        if (!k) return\
    \ v;\n        int bit = std::bit_width(unsigned(k)) - 1;\n        int u = up[bit][v];\n\
    \        return ladder[position[u] + (k - (1 << bit))];\n    }\n};\n\n}  // namespace\
    \ m1une::tree::internal\n\n\n#line 11 \"graph/tree/rooted_tree.hpp\"\n\nnamespace\
    \ m1une {\nnamespace tree {\n\ntemplate <class T = int>\nstruct RootedTree {\n\
    \    using cost_type = T;\n    using edge_type = m1une::graph::Edge<T>;\n\n  \
    \  int root;\n    std::vector<int> parent;\n    std::vector<int> parent_edge;\n\
    \    std::vector<int> depth;\n    std::vector<T> dist;\n    std::vector<int> subtree_size;\n\
    \    std::vector<int> tin;\n    std::vector<int> tout;\n    std::vector<int> order;\n\
    \    std::vector<std::vector<int>> up;\n\n   private:\n    int _n;\n    int _log;\n\
    \    internal::AncestorLadders _ladders;\n\n    void check_vertex(int v) const\
    \ {\n        assert(0 <= v && v < _n);\n        assert(tin[v] != -1);\n    }\n\
    \n   public:\n    RootedTree() : root(-1), _n(0), _log(0) {}\n    explicit RootedTree(const\
    \ m1une::graph::Graph<T>& g, int root_ = 0) {\n        build(g, root_);\n    }\n\
    \n    void build(const m1une::graph::Graph<T>& g, int root_ = 0) {\n        _n\
    \ = g.size();\n        root = _n == 0 ? -1 : root_;\n        _log = 1;\n     \
    \   while ((1U << _log) <= (unsigned int)(std::max(1, _n))) _log++;\n\n      \
    \  parent.assign(_n, -1);\n        parent_edge.assign(_n, -1);\n        depth.assign(_n,\
    \ 0);\n        dist.assign(_n, T(0));\n        subtree_size.assign(_n, 0);\n \
    \       tin.assign(_n, -1);\n        tout.assign(_n, -1);\n        order.clear();\n\
    \        order.reserve(_n);\n        up.assign(_log, std::vector<int>(_n, -1));\n\
    \n        if (_n == 0) {\n            _ladders = {};\n            return;\n  \
    \      }\n        assert(0 <= root && root < _n);\n\n        struct Frame {\n\
    \            int v;\n            int state;\n        };\n\n        std::vector<char>\
    \ visited(_n, false);\n        std::vector<Frame> stack;\n        stack.push_back({root,\
    \ 0});\n        visited[root] = true;\n        int timer = 0;\n\n        while\
    \ (!stack.empty()) {\n            Frame frame = stack.back();\n            stack.pop_back();\n\
    \            int v = frame.v;\n            if (frame.state == 0) {\n         \
    \       tin[v] = timer++;\n                order.push_back(v);\n             \
    \   up[0][v] = parent[v];\n                for (int k = 1; k < _log; k++) {\n\
    \                    int p = up[k - 1][v];\n                    up[k][v] = p ==\
    \ -1 ? -1 : up[k - 1][p];\n                }\n\n                stack.push_back({v,\
    \ 1});\n                const auto& adj = g[v];\n                for (int i =\
    \ int(adj.size()) - 1; i >= 0; i--) {\n                    const auto& e = adj[i];\n\
    \                    if (!e.alive) continue;\n                    if (visited[e.to])\
    \ continue;\n                    visited[e.to] = true;\n                    parent[e.to]\
    \ = v;\n                    parent_edge[e.to] = e.id;\n                    depth[e.to]\
    \ = depth[v] + 1;\n                    dist[e.to] = dist[v] + e.cost;\n      \
    \              stack.push_back({e.to, 0});\n                }\n            } else\
    \ {\n                subtree_size[v]++;\n                if (parent[v] != -1)\
    \ subtree_size[parent[v]] += subtree_size[v];\n                tout[v] = timer;\n\
    \            }\n        }\n        _ladders.build(order, parent, depth);\n   \
    \ }\n\n    int size() const {\n        return _n;\n    }\n\n    bool empty() const\
    \ {\n        return _n == 0;\n    }\n\n    int log() const {\n        return _log;\n\
    \    }\n\n    bool is_ancestor(int u, int v) const {\n        check_vertex(u);\n\
    \        check_vertex(v);\n        return tin[u] <= tin[v] && tout[v] <= tout[u];\n\
    \    }\n\n    bool in_subtree(int v, int u) const {\n        return is_ancestor(u,\
    \ v);\n    }\n\n    int kth_ancestor(int v, int k) const {\n        check_vertex(v);\n\
    \        assert(0 <= k);\n        if (k > depth[v]) return -1;\n        return\
    \ _ladders.ancestor(up, v, k);\n    }\n\n    int lca(int u, int v) const {\n \
    \       check_vertex(u);\n        check_vertex(v);\n        if (depth[u] < depth[v])\
    \ std::swap(u, v);\n        u = kth_ancestor(u, depth[u] - depth[v]);\n      \
    \  if (u == v) return u;\n        for (int k = _log - 1; k >= 0; k--) {\n    \
    \        if (up[k][u] != up[k][v]) {\n                u = up[k][u];\n        \
    \        v = up[k][v];\n            }\n        }\n        return parent[u];\n\
    \    }\n\n    int dist_edges(int u, int v) const {\n        int w = lca(u, v);\n\
    \        return depth[u] + depth[v] - 2 * depth[w];\n    }\n\n    T dist_cost(int\
    \ u, int v) const {\n        int w = lca(u, v);\n        return internal::path_sum(dist[u],\
    \ dist[v], dist[w], dist[w]);\n    }\n\n    int jump(int from, int to, int k)\
    \ const {\n        check_vertex(from);\n        check_vertex(to);\n        assert(0\
    \ <= k);\n        int w = lca(from, to);\n        int up_len = depth[from] - depth[w];\n\
    \        int down_len = depth[to] - depth[w];\n        if (up_len + down_len <\
    \ k) return -1;\n        if (k <= up_len) return kth_ancestor(from, k);\n    \
    \    return kth_ancestor(to, down_len - (k - up_len));\n    }\n\n    std::vector<int>\
    \ path(int u, int v) const {\n        check_vertex(u);\n        check_vertex(v);\n\
    \        int w = lca(u, v);\n        std::vector<int> a, b;\n        for (int\
    \ x = u; x != w; x = parent[x]) a.push_back(x);\n        a.push_back(w);\n   \
    \     for (int x = v; x != w; x = parent[x]) b.push_back(x);\n        std::reverse(b.begin(),\
    \ b.end());\n        a.insert(a.end(), b.begin(), b.end());\n        return a;\n\
    \    }\n\n    std::vector<int> path_edges(int u, int v) const {\n        check_vertex(u);\n\
    \        check_vertex(v);\n        int w = lca(u, v);\n        std::vector<int>\
    \ a, b;\n        for (int x = u; x != w; x = parent[x]) a.push_back(parent_edge[x]);\n\
    \        for (int x = v; x != w; x = parent[x]) b.push_back(parent_edge[x]);\n\
    \        std::reverse(b.begin(), b.end());\n        a.insert(a.end(), b.begin(),\
    \ b.end());\n        return a;\n    }\n\n    std::pair<int, int> subtree_range(int\
    \ v) const {\n        check_vertex(v);\n        return {tin[v], tout[v]};\n  \
    \  }\n\n    std::vector<int> subtree_vertices(int v) const {\n        check_vertex(v);\n\
    \        return std::vector<int>(order.begin() + tin[v], order.begin() + tout[v]);\n\
    \    }\n};\n\n}  // namespace tree\n}  // namespace m1une\n\n\n#line 1 \"graph/tree/virtual_tree.hpp\"\
    \n\n\n\n#line 8 \"graph/tree/virtual_tree.hpp\"\n\n#line 11 \"graph/tree/virtual_tree.hpp\"\
    \n\nnamespace m1une {\nnamespace tree {\n\ntemplate <class T = int>\nstruct VirtualTreeResult\
    \ {\n    std::vector<int> vertex;\n    std::vector<int> parent;\n    std::vector<int>\
    \ parent_edge_count;\n    std::vector<T> parent_cost;\n    std::vector<std::vector<int>>\
    \ children;\n    std::vector<bool> is_key;\n\n    int size() const {\n       \
    \ return int(vertex.size());\n    }\n\n    bool empty() const {\n        return\
    \ vertex.empty();\n    }\n\n    int edge_count() const {\n        return vertex.empty()\
    \ ? 0 : int(vertex.size()) - 1;\n    }\n\n    int root() const {\n        return\
    \ vertex.empty() ? -1 : 0;\n    }\n\n    int root_vertex() const {\n        return\
    \ vertex.empty() ? -1 : vertex[0];\n    }\n};\n\ntemplate <class T = int>\nstruct\
    \ VirtualTree {\n    using cost_type = T;\n    using result_type = VirtualTreeResult<T>;\n\
    \n   private:\n    Lca<T> _lca;\n    std::vector<int> _key;\n    std::vector<int>\
    \ _vertices;\n    std::vector<int> _stack;\n\n   public:\n    VirtualTree() =\
    \ default;\n\n    explicit VirtualTree(const m1une::graph::Graph<T>& graph, int\
    \ root = 0) : _lca(graph, root) {}\n\n    void build_lca(const m1une::graph::Graph<T>&\
    \ graph, int root = 0) {\n        _lca.build(graph, root);\n    }\n\n    int original_size()\
    \ const {\n        return _lca.size();\n    }\n\n    const Lca<T>& lca_data()\
    \ const {\n        return _lca;\n    }\n\n    result_type build(std::vector<int>\
    \ key_vertices) {\n        result_type result;\n        if (key_vertices.empty())\
    \ return result;\n\n        auto by_tin = [&](int u, int v) { return _lca.tin[u]\
    \ < _lca.tin[v]; };\n        for (int v : key_vertices) {\n            assert(0\
    \ <= v && v < _lca.size());\n            assert(_lca.tin[v] != -1);\n        }\n\
    \        std::sort(key_vertices.begin(), key_vertices.end(), by_tin);\n      \
    \  key_vertices.erase(std::unique(key_vertices.begin(), key_vertices.end()), key_vertices.end());\n\
    \n        _key = key_vertices;\n        _vertices = key_vertices;\n        _vertices.reserve(2\
    \ * _key.size());\n        for (int i = 1; i < int(_key.size()); i++) {\n    \
    \        _vertices.push_back(_lca.lca(_key[i - 1], _key[i]));\n        }\n   \
    \     std::sort(_vertices.begin(), _vertices.end(), by_tin);\n        _vertices.erase(std::unique(_vertices.begin(),\
    \ _vertices.end()), _vertices.end());\n\n        int n = int(_vertices.size());\n\
    \        result.vertex = _vertices;\n        result.parent.assign(n, -1);\n  \
    \      result.parent_edge_count.assign(n, 0);\n        result.parent_cost.assign(n,\
    \ T(0));\n        result.children.assign(n, {});\n        result.is_key.assign(n,\
    \ false);\n\n        int key_index = 0;\n        for (int i = 0; i < n; i++) {\n\
    \            while (key_index < int(_key.size()) && _lca.tin[_key[key_index]]\
    \ < _lca.tin[_vertices[i]]) {\n                key_index++;\n            }\n \
    \           if (key_index < int(_key.size()) && _key[key_index] == _vertices[i])\
    \ result.is_key[i] = true;\n        }\n\n        _stack.clear();\n        _stack.reserve(n);\n\
    \        for (int i = 0; i < n; i++) {\n            while (!_stack.empty() &&\
    \ !_lca.is_ancestor(_vertices[_stack.back()], _vertices[i])) {\n             \
    \   _stack.pop_back();\n            }\n            if (!_stack.empty()) {\n  \
    \              int p = _stack.back();\n                result.parent[i] = p;\n\
    \                result.parent_edge_count[i] = _lca.depth[_vertices[i]] - _lca.depth[_vertices[p]];\n\
    \                result.parent_cost[i] = _lca.dist[_vertices[i]] - _lca.dist[_vertices[p]];\n\
    \                result.children[p].push_back(i);\n            }\n           \
    \ _stack.push_back(i);\n        }\n        return result;\n    }\n};\n\n}  //\
    \ namespace tree\n}  // namespace m1une\n\n\n#line 1 \"utilities/fast_io.hpp\"\
    \n\n\n\n#line 6 \"utilities/fast_io.hpp\"\n#include <cerrno>\n#include <charconv>\n\
    #include <cstddef>\n#include <cstdio>\n#include <cstdlib>\n#include <cstdint>\n\
    #include <cstring>\n#include <iterator>\n#include <string>\n#include <sys/stat.h>\n\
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
    \ m1une\n\n\n#line 8 \"verify/graph/tree/lca.test.cpp\"\n\n#line 10 \"verify/graph/tree/lca.test.cpp\"\
    \n#include <random>\n#line 12 \"verify/graph/tree/lca.test.cpp\"\n\nusing m1une::tree::Lca;\n\
    \nvoid check_reroot(const m1une::graph::Graph<>& g, const Lca<>& index) {\n  \
    \  const int n = int(index.order.size());\n    const m1une::tree::HeavyLightDecomposition\
    \ hld(g, index.root);\n    for (int r : index.order) {\n        std::vector<int>\
    \ parent(g.size(), -1), depth(g.size()), size(g.size(), 1);\n        std::vector<int>\
    \ queue = {r};\n        for (int i = 0; i < int(queue.size()); ++i) {\n      \
    \      int v = queue[i];\n            for (const auto& e : g[v]) {\n         \
    \       if (!e.alive || e.to == parent[v]) continue;\n                parent[e.to]\
    \ = v;\n                depth[e.to] = depth[v] + 1;\n                queue.push_back(e.to);\n\
    \            }\n        }\n        assert(int(queue.size()) == n);\n        for\
    \ (int i = n - 1; i > 0; --i) size[parent[queue[i]]] += size[queue[i]];\n    \
    \    for (int v : queue) {\n            assert(index.parent_with_root(v, r) ==\
    \ parent[v]);\n            assert(hld.parent_with_root(v, r) == parent[v]);\n\
    \            assert(hld.subtree_size_with_root(v, r) == size[v]);\n          \
    \  for (bool edge : {false, true}) {\n                int last = int(edge), count\
    \ = 0;\n                for (auto [l, end] : hld.subtree_ranges(v, r, edge)) {\n\
    \                    assert(last <= l && l <= end && end <= n);\n            \
    \        count += end - l;\n                    last = end;\n                }\n\
    \                assert(count == size[v] - int(edge));\n            }\n      \
    \      assert(index.subtree_size_with_root(v, r) == size[v]);\n            const\
    \ auto [left, right] = index.subtree_ranges(v, r);\n            const auto [l1,\
    \ r1] = left;\n            const auto [l2, r2] = right;\n            assert(0\
    \ <= l1 && l1 <= r1 && r1 <= l2 && l2 <= r2 && r2 <= n);\n            assert(r1\
    \ - l1 + r2 - l2 == size[v]);\n            std::vector<int> inside(g.size());\n\
    \            for (int u : queue) inside[u] = u == v || (u != r && inside[parent[u]]);\n\
    \            for (int u : queue) {\n                int a = u, b = v;\n      \
    \          while (a != b) {\n                    if (depth[a] >= depth[b]) a =\
    \ parent[a];\n                    else b = parent[b];\n                }\n   \
    \             assert(index.lca(u, v, r) == a);\n                assert(hld.lca(u,\
    \ v, r) == a);\n                for (bool edge : {false, true}) {\n          \
    \          bool found = false;\n                    for (auto [l, end] : hld.subtree_ranges(v,\
    \ r, edge)) {\n                        found |= l <= hld.tin[u] && hld.tin[u]\
    \ < end;\n                    }\n                    const bool internal = u !=\
    \ index.root && inside[hld.parent[u]];\n                    assert(found == (inside[u]\
    \ && (!edge || internal)));\n                }\n                assert(index.is_ancestor(v,\
    \ u, r) == (a == v));\n                assert(index.in_subtree(u, v, r) == (a\
    \ == v));\n                const int t = index.tin[u];\n                assert(((l1\
    \ <= t && t < r1) || (l2 <= t && t < r2)) == (a == v));\n            }\n     \
    \   }\n    }\n}\n\nvoid check_paths(const m1une::graph::Graph<>& g, const Lca<>&\
    \ index) {\n    const m1une::tree::RootedTree ref(g, index.root);\n    const int\
    \ n = g.size();\n    for (int a = 0; a < n; ++a) for (int b = 0; b < n; ++b) {\n\
    \        const auto path = ref.path(a, b);\n        for (int c = 0; c < n; ++c)\
    \ {\n            int best = n, closest = -1;\n            for (int x : path) {\n\
    \                int dist = ref.dist_edges(c, x);\n                if (dist <\
    \ best) best = dist, closest = x;\n            }\n            assert(index.median(a,\
    \ b, c) == closest);\n            assert(index.project(a, b, c) == closest);\n\
    \            assert(index.on_path(a, b, c) == (best == 0));\n            assert(index.dist_to_path(a,\
    \ b, c) == best);\n            for (int d = 0; d < n; ++d) {\n               \
    \ std::vector<int> inside(n), common;\n                for (int x : ref.path(c,\
    \ d)) inside[x] = 1;\n                for (int x : path) if (inside[x]) common.push_back(x);\n\
    \                const auto segment = index.path_intersection(a, b, c, d);\n \
    \               assert(bool(segment) == !common.empty());\n                if\
    \ (segment) assert(ref.path(segment->first, segment->second) == common);\n   \
    \         }\n        }\n    }\n}\n\nvoid check() {\n    // Unbalanced branches\
    \ and a disconnected vertex.\n    m1une::graph::Graph<> forest(1032);\n    for\
    \ (int v = 1; v <= 1030; ++v) forest.add_edge(v < 800 ? v - 1 : v / 2, v);\n \
    \   m1une::tree::RootedTree rooted(forest);\n    for (int v : rooted.order) {\n\
    \        int p = v;\n        for (int k = 0; k <= rooted.depth[v]; ++k) {\n  \
    \          assert(rooted.kth_ancestor(v, k) == p);\n            p = rooted.parent[p];\n\
    \        }\n        assert(rooted.kth_ancestor(v, rooted.depth[v] + 1) == -1);\n\
    \        assert(rooted.kth_ancestor(v, 1 << 30) == -1);\n    }\n    std::mt19937\
    \ rng(42);\n    Lca<> index;\n    assert(index.empty());\n    for (int n = 1;\
    \ n <= 50; ++n) {\n        m1une::graph::Graph<> g(n);\n        for (int i = 1;\
    \ i < n; ++i) g.add_edge(i, rng() % i, int(rng() % 31) - 15);\n        int root\
    \ = rng() % n;\n        index.build(g, root);\n        if (n <= 18) check_reroot(g,\
    \ index);\n        if (n <= 9) check_paths(g, index);\n        std::vector<int>\
    \ parent(n, -1), cost(n), depth(n), queue = {root};\n        for (int i = 0; i\
    \ < n; ++i) {\n            int v = queue[i];\n            for (const auto& edge\
    \ : g[v]) {\n                if (edge.to == parent[v]) continue;\n           \
    \     parent[edge.to] = v;\n                cost[edge.to] = cost[v] + edge.cost;\n\
    \                depth[edge.to] = depth[v] + 1;\n                queue.push_back(edge.to);\n\
    \            }\n        }\n        assert(index.parent == parent && index.dist\
    \ == cost);\n        std::vector<int> keys;\n        std::vector<bool> is_key(n),\
    \ keep(n);\n        for (int i = 0; i < n; ++i) {\n            keys.push_back(rng()\
    \ % n);\n            is_key[keys.back()] = true;\n        }\n        for (int\
    \ u = 0; u < n; ++u) {\n            for (int v = 0; v < n; ++v) {\n          \
    \      int a = u, b = v;\n                while (a != b) {\n                 \
    \   if (depth[a] >= depth[b]) a = parent[a];\n                    else b = parent[b];\n\
    \                }\n                assert(index.lca(u, v) == a);\n          \
    \      if (is_key[u] && is_key[v]) keep[a] = true;\n                assert(index.is_ancestor(u,\
    \ v) == (a == u));\n                assert(index.dist_edges(u, v) == depth[u]\
    \ + depth[v] - 2 * depth[a]);\n                assert(index.dist_cost(u, v) ==\
    \ cost[u] + cost[v] - 2 * cost[a]);\n            }\n        }\n        // The\
    \ virtual tree contains the keys and all their pairwise LCAs.\n        m1une::tree::VirtualTree<>\
    \ builder(g, root);\n        auto tree = builder.build(keys);\n        std::vector<int>\
    \ expected;\n        for (int v : index.order) {\n            if (keep[v]) expected.push_back(v);\n\
    \        }\n        assert(tree.vertex == expected);\n        for (int i = 0;\
    \ i < tree.size(); ++i) {\n            int v = tree.vertex[i], p = parent[v];\n\
    \            while (p != -1 && !keep[p]) p = parent[p];\n            assert(tree.is_key[i]\
    \ == is_key[v]);\n            if (p == -1) {\n                assert(tree.parent[i]\
    \ == -1);\n            } else {\n                assert(0 <= tree.parent[i] &&\
    \ tree.parent[i] < i);\n                assert(tree.vertex[tree.parent[i]] ==\
    \ p);\n                assert(tree.parent_cost[i] == cost[v] - cost[p]);\n   \
    \             assert(tree.parent_edge_count[i] == depth[v] - depth[p]);\n    \
    \        }\n        }\n    }\n    for (bool star : {false, true}) {\n        m1une::graph::Graph<>\
    \ g(32);\n        for (int i = 1; i < 31; ++i) g.add_edge(star ? 0 : i - 1, i);\n\
    \        g.erase_edge(g.add_edge(0, 31));\n        index.build(g, 0);\n      \
    \  check_reroot(g, index);\n    }\n    index.build(m1une::graph::Graph<>(0));\n\
    \    assert(index.empty() && index.root == -1 && index.euler.empty());\n}\n\n\
    int main() {\n    check();\n    m1une::utilities::FastInput input;\n    m1une::utilities::FastOutput\
    \ output;\n    int n, q;\n    if (!input.read(n, q)) return 0;\n    m1une::graph::Graph<>\
    \ g(n);\n    for (int i = 1; i < n; ++i) {\n        int p;\n        input >> p;\n\
    \        g.add_edge(p, i);\n    }\n    // Library Checker roots the tree at 0.\
    \ Preprocess at another vertex.\n    Lca index(g, n - 1);\n    while (q--) {\n\
    \        int u, v;\n        input >> u >> v;\n        output.println(index.lca(u,\
    \ v, 0));\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/lca\"\n\n#include \"../../../graph/tree/lca.hpp\"\
    \n#include \"../../../graph/tree/heavy_light_decomposition.hpp\"\n#include \"\
    ../../../graph/tree/rooted_tree.hpp\"\n#include \"../../../graph/tree/virtual_tree.hpp\"\
    \n#include \"../../../utilities/fast_io.hpp\"\n\n#include <cassert>\n#include\
    \ <random>\n#include <vector>\n\nusing m1une::tree::Lca;\n\nvoid check_reroot(const\
    \ m1une::graph::Graph<>& g, const Lca<>& index) {\n    const int n = int(index.order.size());\n\
    \    const m1une::tree::HeavyLightDecomposition hld(g, index.root);\n    for (int\
    \ r : index.order) {\n        std::vector<int> parent(g.size(), -1), depth(g.size()),\
    \ size(g.size(), 1);\n        std::vector<int> queue = {r};\n        for (int\
    \ i = 0; i < int(queue.size()); ++i) {\n            int v = queue[i];\n      \
    \      for (const auto& e : g[v]) {\n                if (!e.alive || e.to == parent[v])\
    \ continue;\n                parent[e.to] = v;\n                depth[e.to] =\
    \ depth[v] + 1;\n                queue.push_back(e.to);\n            }\n     \
    \   }\n        assert(int(queue.size()) == n);\n        for (int i = n - 1; i\
    \ > 0; --i) size[parent[queue[i]]] += size[queue[i]];\n        for (int v : queue)\
    \ {\n            assert(index.parent_with_root(v, r) == parent[v]);\n        \
    \    assert(hld.parent_with_root(v, r) == parent[v]);\n            assert(hld.subtree_size_with_root(v,\
    \ r) == size[v]);\n            for (bool edge : {false, true}) {\n           \
    \     int last = int(edge), count = 0;\n                for (auto [l, end] : hld.subtree_ranges(v,\
    \ r, edge)) {\n                    assert(last <= l && l <= end && end <= n);\n\
    \                    count += end - l;\n                    last = end;\n    \
    \            }\n                assert(count == size[v] - int(edge));\n      \
    \      }\n            assert(index.subtree_size_with_root(v, r) == size[v]);\n\
    \            const auto [left, right] = index.subtree_ranges(v, r);\n        \
    \    const auto [l1, r1] = left;\n            const auto [l2, r2] = right;\n \
    \           assert(0 <= l1 && l1 <= r1 && r1 <= l2 && l2 <= r2 && r2 <= n);\n\
    \            assert(r1 - l1 + r2 - l2 == size[v]);\n            std::vector<int>\
    \ inside(g.size());\n            for (int u : queue) inside[u] = u == v || (u\
    \ != r && inside[parent[u]]);\n            for (int u : queue) {\n           \
    \     int a = u, b = v;\n                while (a != b) {\n                  \
    \  if (depth[a] >= depth[b]) a = parent[a];\n                    else b = parent[b];\n\
    \                }\n                assert(index.lca(u, v, r) == a);\n       \
    \         assert(hld.lca(u, v, r) == a);\n                for (bool edge : {false,\
    \ true}) {\n                    bool found = false;\n                    for (auto\
    \ [l, end] : hld.subtree_ranges(v, r, edge)) {\n                        found\
    \ |= l <= hld.tin[u] && hld.tin[u] < end;\n                    }\n           \
    \         const bool internal = u != index.root && inside[hld.parent[u]];\n  \
    \                  assert(found == (inside[u] && (!edge || internal)));\n    \
    \            }\n                assert(index.is_ancestor(v, u, r) == (a == v));\n\
    \                assert(index.in_subtree(u, v, r) == (a == v));\n            \
    \    const int t = index.tin[u];\n                assert(((l1 <= t && t < r1)\
    \ || (l2 <= t && t < r2)) == (a == v));\n            }\n        }\n    }\n}\n\n\
    void check_paths(const m1une::graph::Graph<>& g, const Lca<>& index) {\n    const\
    \ m1une::tree::RootedTree ref(g, index.root);\n    const int n = g.size();\n \
    \   for (int a = 0; a < n; ++a) for (int b = 0; b < n; ++b) {\n        const auto\
    \ path = ref.path(a, b);\n        for (int c = 0; c < n; ++c) {\n            int\
    \ best = n, closest = -1;\n            for (int x : path) {\n                int\
    \ dist = ref.dist_edges(c, x);\n                if (dist < best) best = dist,\
    \ closest = x;\n            }\n            assert(index.median(a, b, c) == closest);\n\
    \            assert(index.project(a, b, c) == closest);\n            assert(index.on_path(a,\
    \ b, c) == (best == 0));\n            assert(index.dist_to_path(a, b, c) == best);\n\
    \            for (int d = 0; d < n; ++d) {\n                std::vector<int> inside(n),\
    \ common;\n                for (int x : ref.path(c, d)) inside[x] = 1;\n     \
    \           for (int x : path) if (inside[x]) common.push_back(x);\n         \
    \       const auto segment = index.path_intersection(a, b, c, d);\n          \
    \      assert(bool(segment) == !common.empty());\n                if (segment)\
    \ assert(ref.path(segment->first, segment->second) == common);\n            }\n\
    \        }\n    }\n}\n\nvoid check() {\n    // Unbalanced branches and a disconnected\
    \ vertex.\n    m1une::graph::Graph<> forest(1032);\n    for (int v = 1; v <= 1030;\
    \ ++v) forest.add_edge(v < 800 ? v - 1 : v / 2, v);\n    m1une::tree::RootedTree\
    \ rooted(forest);\n    for (int v : rooted.order) {\n        int p = v;\n    \
    \    for (int k = 0; k <= rooted.depth[v]; ++k) {\n            assert(rooted.kth_ancestor(v,\
    \ k) == p);\n            p = rooted.parent[p];\n        }\n        assert(rooted.kth_ancestor(v,\
    \ rooted.depth[v] + 1) == -1);\n        assert(rooted.kth_ancestor(v, 1 << 30)\
    \ == -1);\n    }\n    std::mt19937 rng(42);\n    Lca<> index;\n    assert(index.empty());\n\
    \    for (int n = 1; n <= 50; ++n) {\n        m1une::graph::Graph<> g(n);\n  \
    \      for (int i = 1; i < n; ++i) g.add_edge(i, rng() % i, int(rng() % 31) -\
    \ 15);\n        int root = rng() % n;\n        index.build(g, root);\n       \
    \ if (n <= 18) check_reroot(g, index);\n        if (n <= 9) check_paths(g, index);\n\
    \        std::vector<int> parent(n, -1), cost(n), depth(n), queue = {root};\n\
    \        for (int i = 0; i < n; ++i) {\n            int v = queue[i];\n      \
    \      for (const auto& edge : g[v]) {\n                if (edge.to == parent[v])\
    \ continue;\n                parent[edge.to] = v;\n                cost[edge.to]\
    \ = cost[v] + edge.cost;\n                depth[edge.to] = depth[v] + 1;\n   \
    \             queue.push_back(edge.to);\n            }\n        }\n        assert(index.parent\
    \ == parent && index.dist == cost);\n        std::vector<int> keys;\n        std::vector<bool>\
    \ is_key(n), keep(n);\n        for (int i = 0; i < n; ++i) {\n            keys.push_back(rng()\
    \ % n);\n            is_key[keys.back()] = true;\n        }\n        for (int\
    \ u = 0; u < n; ++u) {\n            for (int v = 0; v < n; ++v) {\n          \
    \      int a = u, b = v;\n                while (a != b) {\n                 \
    \   if (depth[a] >= depth[b]) a = parent[a];\n                    else b = parent[b];\n\
    \                }\n                assert(index.lca(u, v) == a);\n          \
    \      if (is_key[u] && is_key[v]) keep[a] = true;\n                assert(index.is_ancestor(u,\
    \ v) == (a == u));\n                assert(index.dist_edges(u, v) == depth[u]\
    \ + depth[v] - 2 * depth[a]);\n                assert(index.dist_cost(u, v) ==\
    \ cost[u] + cost[v] - 2 * cost[a]);\n            }\n        }\n        // The\
    \ virtual tree contains the keys and all their pairwise LCAs.\n        m1une::tree::VirtualTree<>\
    \ builder(g, root);\n        auto tree = builder.build(keys);\n        std::vector<int>\
    \ expected;\n        for (int v : index.order) {\n            if (keep[v]) expected.push_back(v);\n\
    \        }\n        assert(tree.vertex == expected);\n        for (int i = 0;\
    \ i < tree.size(); ++i) {\n            int v = tree.vertex[i], p = parent[v];\n\
    \            while (p != -1 && !keep[p]) p = parent[p];\n            assert(tree.is_key[i]\
    \ == is_key[v]);\n            if (p == -1) {\n                assert(tree.parent[i]\
    \ == -1);\n            } else {\n                assert(0 <= tree.parent[i] &&\
    \ tree.parent[i] < i);\n                assert(tree.vertex[tree.parent[i]] ==\
    \ p);\n                assert(tree.parent_cost[i] == cost[v] - cost[p]);\n   \
    \             assert(tree.parent_edge_count[i] == depth[v] - depth[p]);\n    \
    \        }\n        }\n    }\n    for (bool star : {false, true}) {\n        m1une::graph::Graph<>\
    \ g(32);\n        for (int i = 1; i < 31; ++i) g.add_edge(star ? 0 : i - 1, i);\n\
    \        g.erase_edge(g.add_edge(0, 31));\n        index.build(g, 0);\n      \
    \  check_reroot(g, index);\n    }\n    index.build(m1une::graph::Graph<>(0));\n\
    \    assert(index.empty() && index.root == -1 && index.euler.empty());\n}\n\n\
    int main() {\n    check();\n    m1une::utilities::FastInput input;\n    m1une::utilities::FastOutput\
    \ output;\n    int n, q;\n    if (!input.read(n, q)) return 0;\n    m1une::graph::Graph<>\
    \ g(n);\n    for (int i = 1; i < n; ++i) {\n        int p;\n        input >> p;\n\
    \        g.add_edge(p, i);\n    }\n    // Library Checker roots the tree at 0.\
    \ Preprocess at another vertex.\n    Lca index(g, n - 1);\n    while (q--) {\n\
    \        int u, v;\n        input >> u >> v;\n        output.println(index.lca(u,\
    \ v, 0));\n    }\n}\n"
  dependsOn:
  - graph/tree/lca.hpp
  - ds/range_query/linear_rmq.hpp
  - graph/graph.hpp
  - graph/tree/detail/path_sum.hpp
  - graph/tree/heavy_light_decomposition.hpp
  - graph/tree/rooted_tree.hpp
  - graph/tree/detail/level_ancestor.hpp
  - graph/tree/virtual_tree.hpp
  - graph/tree/lca.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/graph/tree/lca.test.cpp
  requiredBy: []
  timestamp: '2026-12-25 01:10:31+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/graph/tree/lca.test.cpp
layout: document
redirect_from:
- /verify/verify/graph/tree/lca.test.cpp
- /verify/verify/graph/tree/lca.test.cpp.html
title: verify/graph/tree/lca.test.cpp
---
