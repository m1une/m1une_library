---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/detail/fenwick_value.hpp
    title: ds/detail/fenwick_value.hpp
  - icon: ':heavy_check_mark:'
    path: ds/range_query/linear_rmq.hpp
    title: Linear RMQ
  - icon: ':heavy_check_mark:'
    path: graph/graph.hpp
    title: Graph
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
    path: verify/graph/tree/path_add.test.cpp
    title: verify/graph/tree/path_add.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/tree_algorithms.test.cpp
    title: verify/graph/tree/tree_algorithms.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"graph/tree/path_add.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <cassert>\n#include <vector>\n\n#line 1 \"ds/detail/fenwick_value.hpp\"\
    \n\n\n\n#include <type_traits>\n\nnamespace m1une::ds::detail {\n\n// Signed Fenwick\
    \ cells and partial sums can exceed T before cancellation.\n// Compute modulo\
    \ 2^w and convert back to T only at the public boundary.\ntemplate <class T, bool\
    \ = std::is_integral_v<T> && std::is_signed_v<T>>\nstruct FenwickValue {\n   \
    \ using type = T;\n};\n\ntemplate <class T>\nstruct FenwickValue<T, true> {\n\
    \    using type = std::make_unsigned_t<T>;\n};\n\n}  // namespace m1une::ds::detail\n\
    \n\n#line 1 \"graph/tree/lca.hpp\"\n\n\n\n#line 5 \"graph/tree/lca.hpp\"\n#include\
    \ <array>\n#line 7 \"graph/tree/lca.hpp\"\n#include <limits>\n#include <optional>\n\
    #include <utility>\n#line 11 \"graph/tree/lca.hpp\"\n\n#line 1 \"ds/range_query/linear_rmq.hpp\"\
    \n\n\n\n#include <bit>\n#line 9 \"ds/range_query/linear_rmq.hpp\"\n\nnamespace\
    \ m1une::ds {\n\ntemplate <class T>\nclass LinearRMQ {\n    std::vector<T> _values;\n\
    \    std::vector<unsigned> _mask;\n    std::vector<std::vector<int>> _table;\n\
    \    int _width = 1;\n\n    // Candidates are passed in interval order. Keep the\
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
    \n\n\n\n#line 7 \"graph/tree/detail/path_sum.hpp\"\n\nnamespace m1une::tree::internal\
    \ {\n\n// Cancel each branch's shared prefix before adding the two contributions.\n\
    // With signed weights even a single branch may exceed T before cancellation.\n\
    template <class T>\nT path_sum(const T& first, const T& second, const T& above_first,\
    \ const T& above_second) {\n    if constexpr (std::numeric_limits<T>::is_integer\
    \ && sizeof(T) <= 8) {\n        using Wide = std::conditional_t<(sizeof(T) <=\
    \ 4), long long, __int128_t>;\n        const Wide sum = (Wide(first) - above_first)\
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
    \  }\n};\n\n}  // namespace tree\n}  // namespace m1une\n\n\n#line 10 \"graph/tree/path_add.hpp\"\
    \n\nnamespace m1une::tree {\n\n// Path updates are constant time. Collect all\
    \ results in one bottom-up pass.\ntemplate <class T, class EdgeCost = int, bool\
    \ EdgeValues = false>\nclass TreePathAdd {\n    using Cell = typename m1une::ds::detail::FenwickValue<T>::type;\n\
    \    Lca<EdgeCost> _lca;\n    std::vector<Cell> _diff;\n\n   public:\n    explicit\
    \ TreePathAdd(const m1une::graph::Graph<EdgeCost>& graph, int root = 0)\n    \
    \    : _lca(graph, root), _diff(graph.size()) {\n        assert(graph.edge_count()\
    \ == (size() ? size() - 1 : 0));\n        assert(int(_lca.order.size()) == size());\n\
    \    }\n\n    int size() const { return _lca.size(); }\n    const Lca<EdgeCost>&\
    \ lca_data() const { return _lca; }\n\n    void add_path(int u, int v, const T&\
    \ delta) {\n        int w = _lca.lca(u, v);\n        _diff[u] += Cell(delta);\n\
    \        _diff[v] += Cell(delta);\n        _diff[w] -= Cell(delta);\n        if\
    \ constexpr (EdgeValues) _diff[w] -= Cell(delta);\n        else if (_lca.parent[w]\
    \ != -1) _diff[_lca.parent[w]] -= Cell(delta);\n    }\n\n    std::vector<T> values()\
    \ const {\n        auto d = _diff;\n        std::vector<T> result(size() - int(EdgeValues\
    \ && size() != 0));\n        for (auto it = _lca.order.rbegin(); it != _lca.order.rend();\
    \ ++it) {\n            int v = *it, p = _lca.parent[v];\n            if (p !=\
    \ -1) d[p] += d[v];\n            if constexpr (EdgeValues) {\n               \
    \ if (p != -1) result[_lca.parent_edge[v]] = T(d[v]);\n            } else {\n\
    \                result[v] = T(d[v]);\n            }\n        }\n        return\
    \ result;\n    }\n\n    void clear() { std::fill(_diff.begin(), _diff.end(), Cell{});\
    \ }\n};\n\ntemplate <class T, class EdgeCost = int>\nusing TreeEdgePathAdd = TreePathAdd<T,\
    \ EdgeCost, true>;\n\n}  // namespace m1une::tree\n\n\n"
  code: "#ifndef M1UNE_GRAPH_TREE_PATH_ADD_HPP\n#define M1UNE_GRAPH_TREE_PATH_ADD_HPP\
    \ 1\n\n#include <algorithm>\n#include <cassert>\n#include <vector>\n\n#include\
    \ \"../../ds/detail/fenwick_value.hpp\"\n#include \"lca.hpp\"\n\nnamespace m1une::tree\
    \ {\n\n// Path updates are constant time. Collect all results in one bottom-up\
    \ pass.\ntemplate <class T, class EdgeCost = int, bool EdgeValues = false>\nclass\
    \ TreePathAdd {\n    using Cell = typename m1une::ds::detail::FenwickValue<T>::type;\n\
    \    Lca<EdgeCost> _lca;\n    std::vector<Cell> _diff;\n\n   public:\n    explicit\
    \ TreePathAdd(const m1une::graph::Graph<EdgeCost>& graph, int root = 0)\n    \
    \    : _lca(graph, root), _diff(graph.size()) {\n        assert(graph.edge_count()\
    \ == (size() ? size() - 1 : 0));\n        assert(int(_lca.order.size()) == size());\n\
    \    }\n\n    int size() const { return _lca.size(); }\n    const Lca<EdgeCost>&\
    \ lca_data() const { return _lca; }\n\n    void add_path(int u, int v, const T&\
    \ delta) {\n        int w = _lca.lca(u, v);\n        _diff[u] += Cell(delta);\n\
    \        _diff[v] += Cell(delta);\n        _diff[w] -= Cell(delta);\n        if\
    \ constexpr (EdgeValues) _diff[w] -= Cell(delta);\n        else if (_lca.parent[w]\
    \ != -1) _diff[_lca.parent[w]] -= Cell(delta);\n    }\n\n    std::vector<T> values()\
    \ const {\n        auto d = _diff;\n        std::vector<T> result(size() - int(EdgeValues\
    \ && size() != 0));\n        for (auto it = _lca.order.rbegin(); it != _lca.order.rend();\
    \ ++it) {\n            int v = *it, p = _lca.parent[v];\n            if (p !=\
    \ -1) d[p] += d[v];\n            if constexpr (EdgeValues) {\n               \
    \ if (p != -1) result[_lca.parent_edge[v]] = T(d[v]);\n            } else {\n\
    \                result[v] = T(d[v]);\n            }\n        }\n        return\
    \ result;\n    }\n\n    void clear() { std::fill(_diff.begin(), _diff.end(), Cell{});\
    \ }\n};\n\ntemplate <class T, class EdgeCost = int>\nusing TreeEdgePathAdd = TreePathAdd<T,\
    \ EdgeCost, true>;\n\n}  // namespace m1une::tree\n\n#endif  // M1UNE_GRAPH_TREE_PATH_ADD_HPP\n"
  dependsOn:
  - ds/detail/fenwick_value.hpp
  - graph/tree/lca.hpp
  - ds/range_query/linear_rmq.hpp
  - graph/graph.hpp
  - graph/tree/detail/path_sum.hpp
  isVerificationFile: false
  path: graph/tree/path_add.hpp
  requiredBy:
  - graph/tree/all.hpp
  - graph/all.hpp
  timestamp: '2026-12-24 15:15:53+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/tree/tree_algorithms.test.cpp
  - verify/graph/tree/path_add.test.cpp
  - verify/graph/graph_algorithms.test.cpp
documentation_of: graph/tree/path_add.hpp
layout: document
title: Offline Tree Path Additions
---

## Overview

`m1une::tree::TreePathAdd<T, EdgeCost>` adds to both endpoints and every
vertex between them. `TreeEdgePathAdd<T, EdgeCost>` adds only to the
traversed edges. A batch of Q additions and one call to `values()` takes
$O(N+Q)$ time and $O(N)$ space. No list of updates is stored.

Use a connected undirected tree with no inactive edges, or an empty graph.
`EdgeCost` defaults to `int` and must hold root distances. `T` is an
additive group with `T{}`, `+=` and `-=`. For signed integers up to 64 bits,
only the final totals must fit. The differences are accumulated in reverse
preorder. The LCA is subtracted twice in edge mode. In vertex mode subtract
once at the LCA and once at its parent if present.

## Methods

| Signature | Behavior | Time |
| --- | --- | --- |
| `explicit TreePathAdd(const m1une::graph::Graph<EdgeCost>& graph, int root = 0)` | Initialize all vertex totals to zero. | $O(N)$ |
| `explicit TreeEdgePathAdd(const m1une::graph::Graph<EdgeCost>& graph, int root = 0)` | Initialize all edge totals to zero. | $O(N)$ |
| `int size() const` | Number of vertices in either mode. | $O(1)$ |
| `const Lca<EdgeCost>& lca_data() const` | Borrow the tree metadata. | $O(1)$ |
| `void add_path(int u, int v, const T& delta)` | Add in place. For `u == v` the edge path is empty. | $O(1)$ |
| `std::vector<T> values() const` | Return a fresh snapshot in vertex or edge ID order. More updates can follow. | $O(N)$ |
| `void clear()` | Reset totals while keeping the rooted tree. | $O(N)$ |

## Example

<!-- verify-run -->
```cpp
#include "graph/tree/path_add.hpp"
#include <cassert>
int main() {
    m1une::graph::Graph<> g(3);
    g.add_edge(0, 1);
    g.add_edge(0, 2);
    m1une::tree::TreePathAdd<int> add(g);
    add.add_path(1, 2, 3);
    add.add_path(0, 1, -1);
    assert((add.values() == std::vector<int>{2, 2, 3}));
}
```
