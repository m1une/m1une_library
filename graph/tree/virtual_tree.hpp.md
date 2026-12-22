---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/range_query/sparse_table.hpp
    title: Sparse Table
  - icon: ':heavy_check_mark:'
    path: graph/graph.hpp
    title: Graph
  - icon: ':heavy_check_mark:'
    path: graph/graph.hpp
    title: Graph
  - icon: ':heavy_check_mark:'
    path: graph/tree/detail/euler_lca.hpp
    title: graph/tree/detail/euler_lca.hpp
  - icon: ':heavy_check_mark:'
    path: graph/tree/detail/path_sum.hpp
    title: graph/tree/detail/path_sum.hpp
  - icon: ':heavy_check_mark:'
    path: graph/tree/sparse_table_lca.hpp
    title: Sparse Table LCA
  - icon: ':heavy_check_mark:'
    path: monoid/concept.hpp
    title: Monoid Concept
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: graph/all.hpp
    title: Graph All
  - icon: ':heavy_check_mark:'
    path: graph/tree/all.hpp
    title: Tree All
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/graph/cow_game.test.cpp
    title: verify/graph/cow_game.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/graph_algorithms.test.cpp
    title: verify/graph/graph_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/range_edge_graph.test.cpp
    title: verify/graph/range_edge_graph.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/linear_lca.test.cpp
    title: verify/graph/tree/linear_lca.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/tree_algorithms.test.cpp
    title: verify/graph/tree/tree_algorithms.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"graph/tree/virtual_tree.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <cassert>\n#include <utility>\n#include <vector>\n\n#line 1 \"graph/graph.hpp\"\
    \n\n\n\n#line 5 \"graph/graph.hpp\"\n#include <array>\n#line 9 \"graph/graph.hpp\"\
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
    \      assert(0 <= to && to < _n);\n        int id = _edge_count++;\n        int\
    \ idx = int(_g[from].size());\n        _g[from].push_back(edge_type(from, to,\
    \ cost, id));\n        _edge_positions.emplace_back();\n        _edge_positions.back().push_back({from,\
    \ idx});\n        return id;\n    }\n\n    int add_edge(int u, int v, T cost =\
    \ T(1)) {\n        assert(0 <= u && u < _n);\n        assert(0 <= v && v < _n);\n\
    \        int id = _edge_count++;\n        int u_idx = int(_g[u].size());\n   \
    \     _g[u].push_back(edge_type(u, v, cost, id));\n        int v_idx = int(_g[v].size());\n\
    \        _g[v].push_back(edge_type(v, u, cost, id));\n        _edge_positions.emplace_back();\n\
    \        _edge_positions.back().push_back({u, u_idx});\n        _edge_positions.back().push_back({v,\
    \ v_idx});\n        return id;\n    }\n\n    // Rebuild the edge-id index after\
    \ sorting, including both arcs of a loop.\n    template <class Compare>\n    void\
    \ sort_adjacency(Compare comp) {\n        for (auto& arcs : _g) std::sort(arcs.begin(),\
    \ arcs.end(), comp);\n        for (auto& positions : _edge_positions) positions.size\
    \ = 0;\n        for (int v = 0; v < _n; ++v) {\n            for (int i = 0; i\
    \ < int(_g[v].size()); ++i) {\n                _edge_positions[_g[v][i].id].push_back({v,\
    \ i});\n            }\n        }\n    }\n\n    void set_edge_alive(int id, bool\
    \ alive) {\n        assert(0 <= id && id < _edge_count);\n        for (int i =\
    \ 0; i < _edge_positions[id].size; ++i) {\n            auto [v, idx] = _edge_positions[id].value[i];\n\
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
    \ namespace graph\n}  // namespace m1une\n\n\n#line 1 \"graph/tree/sparse_table_lca.hpp\"\
    \n\n\n\n#include <limits>\n#line 7 \"graph/tree/sparse_table_lca.hpp\"\n\n#line\
    \ 1 \"ds/range_query/sparse_table.hpp\"\n\n\n\n#include <bit>\n#line 6 \"ds/range_query/sparse_table.hpp\"\
    \n#include <concepts>\n#line 9 \"ds/range_query/sparse_table.hpp\"\n\n#line 1\
    \ \"monoid/concept.hpp\"\n\n\n\n#line 5 \"monoid/concept.hpp\"\n\nnamespace m1une\
    \ {\nnamespace monoid {\n\n// Concept to check if a type satisfies the requirements\
    \ of a Monoid.\n// A Monoid must have a `value_type`, an identity element `id()`,\
    \ and an associative binary operation `op()`.\ntemplate <typename M>\nconcept\
    \ IsMonoid = requires(typename M::value_type a, typename M::value_type b) {\n\
    \    // 1. Must define `value_type`\n    typename M::value_type;\n\n    // 2.\
    \ Must have a static method `id()` returning `value_type`\n    { M::id() } ->\
    \ std::same_as<typename M::value_type>;\n\n    // 3. Must have a static method\
    \ `op(a, b)` returning `value_type`\n    { M::op(a, b) } -> std::same_as<typename\
    \ M::value_type>;\n};\n\n// Concept for groups. A type satisfying this concept\
    \ must also obey the group\n// laws; concepts can check the interface but not\
    \ the algebraic properties.\ntemplate <typename M>\nconcept IsGroup = IsMonoid<M>\
    \ && requires(typename M::value_type a) {\n    { M::inv(a) } -> std::same_as<typename\
    \ M::value_type>;\n};\n\n// Concept for commutative groups. Commutativity is a\
    \ semantic requirement and\n// cannot be checked by a C++ concept.\ntemplate <typename\
    \ M>\nconcept IsCommutativeGroup = IsGroup<M>;\n\n}  // namespace monoid\n}  //\
    \ namespace m1une\n\n\n#line 11 \"ds/range_query/sparse_table.hpp\"\n\nnamespace\
    \ m1une {\nnamespace ds {\n\n// A Sparse Table utilizing C++20 Concepts for type\
    \ safety.\n// It requires a Monoid struct that satisfies `m1une::monoid::IsMonoid`.\n\
    // [IMPORTANT] For O(1) range queries to work correctly, the monoid operation\
    \ MUST be idempotent.\n// i.e., Monoid::op(x, x) == x must hold (e.g., Min, Max,\
    \ GCD, Bitwise AND/OR).\ntemplate <m1une::monoid::IsMonoid Monoid>\nstruct SparseTable\
    \ {\n    using T = typename Monoid::value_type;\n\n   private:\n    int _n;\n\
    \    std::vector<std::vector<T>> _st;\n\n    void build(std::vector<T> leaves)\
    \ {\n        if (_n == 0) return;\n        const int levels = std::bit_width(unsigned(_n));\n\
    \        _st.reserve(levels);\n        _st.push_back(std::move(leaves));\n   \
    \     for (int k = 1; k < levels; ++k) {\n            const int half = 1 << (k\
    \ - 1);\n            const int count = _n - (1 << k) + 1;\n            const auto&\
    \ prev = _st[k - 1];\n            auto& row = _st.emplace_back();\n          \
    \  row.reserve(count);\n            for (int i = 0; i < count; ++i) {\n      \
    \          row.push_back(Monoid::op(prev[i], prev[i + half]));\n            }\n\
    \        }\n    }\n\n   public:\n    SparseTable() : _n(0) {}\n\n    explicit\
    \ SparseTable(const std::vector<T>& v) : _n(int(v.size())) {\n        build(v);\n\
    \    }\n\n    explicit SparseTable(std::vector<T>&& v) : _n(int(v.size())) {\n\
    \        build(std::move(v));\n    }\n\n    // Constructs a sparse table from\
    \ a vector of a different type U.\n    // It automatically adapts to the Monoid's\
    \ initialization requirements:\n    // 1. Monoid::make(val) if it exists.\n  \
    \  // 2. Monoid::make(val, index) if the monoid requires global indices.\n   \
    \ // 3. static_cast<T>(val) as a fallback for simple monoids.\n    template <typename\
    \ U>\n    requires (!std::same_as<U, T>) && (\n        requires(U x) { Monoid::make(x);\
    \ } ||\n        requires(U x, int i) { Monoid::make(x, i); } ||\n        std::convertible_to<U,\
    \ T>\n    )\n    explicit SparseTable(const std::vector<U>& v) : _n(int(v.size()))\
    \ {\n        std::vector<T> leaves;\n        leaves.reserve(_n);\n        for\
    \ (int i = 0; i < _n; i++) {\n            if constexpr (requires(U x) { Monoid::make(x);\
    \ }) {\n                leaves.push_back(Monoid::make(v[i]));\n            } else\
    \ if constexpr (requires(U x, int idx) { Monoid::make(x, idx); }) {\n        \
    \        leaves.push_back(Monoid::make(v[i], i));\n            } else {\n    \
    \            leaves.emplace_back(v[i]);\n            }\n        }\n        build(std::move(leaves));\n\
    \    }\n\n    // Returns the product (result of the monoid operation) in the range\
    \ [l, r) in O(1) time.\n    // Requires the monoid operation to be idempotent.\n\
    \    T prod(int l, int r) const {\n        assert(0 <= l && l <= r && r <= _n);\n\
    \        if (l == r) return Monoid::id();\n\n        // Calculate the largest\
    \ power of 2 less than or equal to the interval length\n        int k = std::bit_width((unsigned\
    \ int)(r - l)) - 1;\n        return Monoid::op(_st[k][l], _st[k][r - (1 << k)]);\n\
    \    }\n};\n\n}  // namespace ds\n}  // namespace m1une\n\n\n#line 1 \"graph/tree/detail/euler_lca.hpp\"\
    \n\n\n\n#line 9 \"graph/tree/detail/euler_lca.hpp\"\n\n#line 1 \"graph/tree/detail/path_sum.hpp\"\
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
    \n\n#line 12 \"graph/tree/detail/euler_lca.hpp\"\n\nnamespace m1une {\nnamespace\
    \ tree {\nnamespace internal {\n\ntemplate <class T, class Index>\nstruct EulerLca\
    \ {\n    using cost_type = T;\n    using edge_type = m1une::graph::Edge<T>;\n\n\
    \    int root;\n    std::vector<int> parent;\n    std::vector<int> parent_edge;\n\
    \    std::vector<int> depth;\n    std::vector<T> dist;\n    std::vector<int> subtree_size;\n\
    \    std::vector<int> tin;\n    std::vector<int> tout;\n    std::vector<int> order;\n\
    \    std::vector<int> first;\n    std::vector<int> euler;\n\n   private:\n   \
    \ int _n;\n    Index _index;\n\n    void check_vertex(int v) const {\n       \
    \ assert(0 <= v && v < _n);\n        assert(first[v] != -1);\n    }\n\n   public:\n\
    \    EulerLca() : root(-1), _n(0) {}\n    explicit EulerLca(const m1une::graph::Graph<T>&\
    \ g, int root_ = 0) {\n        build(g, root_);\n    }\n\n    void build(const\
    \ m1une::graph::Graph<T>& g, int root_ = 0) {\n        _n = g.size();\n      \
    \  root = _n == 0 ? -1 : root_;\n        parent.assign(_n, -2);\n        parent_edge.assign(_n,\
    \ -1);\n        depth.assign(_n, 0);\n        dist.assign(_n, T(0));\n       \
    \ subtree_size.assign(_n, 0);\n        tin.assign(_n, -1);\n        tout.assign(_n,\
    \ -1);\n        order.clear();\n        order.reserve(_n);\n        first.assign(_n,\
    \ -1);\n        euler.clear();\n        assert(_n <= std::numeric_limits<int>::max()\
    \ / 2);\n        euler.reserve(std::max(0, 2 * _n - 1));\n        _index = Index();\n\
    \n        if (_n == 0) return;\n        assert(0 <= root && root < _n);\n\n  \
    \      std::vector<int> it(_n, 0);\n        std::vector<int> stack = {root};\n\
    \        parent[root] = -1;\n\n        int timer = 0;\n        tin[root] = timer++;\n\
    \        order.push_back(root);\n        first[root] = 0;\n        euler.push_back(root);\n\
    \n        while (!stack.empty()) {\n            int v = stack.back();\n      \
    \      if (it[v] < int(g[v].size())) {\n                const auto& e = g[v][it[v]++];\n\
    \                if (!e.alive) continue;\n                if (parent[e.to] !=\
    \ -2) continue;\n                parent[e.to] = v;\n                parent_edge[e.to]\
    \ = e.id;\n                depth[e.to] = depth[v] + 1;\n                dist[e.to]\
    \ = dist[v] + e.cost;\n                tin[e.to] = timer++;\n                order.push_back(e.to);\n\
    \                first[e.to] = int(euler.size());\n                euler.push_back(e.to);\n\
    \                stack.push_back(e.to);\n            } else {\n              \
    \  subtree_size[v]++;\n                if (parent[v] != -1) subtree_size[parent[v]]\
    \ += subtree_size[v];\n                tout[v] = timer;\n                stack.pop_back();\n\
    \                if (!stack.empty()) euler.push_back(stack.back());\n        \
    \    }\n        }\n\n        _index.build(euler, depth);\n    }\n\n    int size()\
    \ const {\n        return _n;\n    }\n\n    bool empty() const {\n        return\
    \ _n == 0;\n    }\n\n    bool is_ancestor(int u, int v) const {\n        check_vertex(u);\n\
    \        check_vertex(v);\n        return tin[u] <= tin[v] && tout[v] <= tout[u];\n\
    \    }\n\n    bool in_subtree(int v, int u) const {\n        return is_ancestor(u,\
    \ v);\n    }\n\n    int lca(int u, int v) const {\n        check_vertex(u);\n\
    \        check_vertex(v);\n        int l = first[u], r = first[v];\n        if\
    \ (l > r) std::swap(l, r);\n        return _index.query(euler, l, r + 1);\n  \
    \  }\n\n    int dist_edges(int u, int v) const {\n        int w = lca(u, v);\n\
    \        return depth[u] + depth[v] - 2 * depth[w];\n    }\n\n    T dist_cost(int\
    \ u, int v) const {\n        int w = lca(u, v);\n        return internal::path_sum(dist[u],\
    \ dist[v], dist[w], dist[w]);\n    }\n\n    std::pair<int, int> subtree_range(int\
    \ v) const {\n        check_vertex(v);\n        return {tin[v], tout[v]};\n  \
    \  }\n};\n\n}  // namespace internal\n}  // namespace tree\n}  // namespace m1une\n\
    \n\n#line 10 \"graph/tree/sparse_table_lca.hpp\"\n\nnamespace m1une::tree {\n\n\
    namespace internal {\n\nstruct SparseEulerIndex {\n    struct RmqNode {\n    \
    \    int depth;\n        int vertex;\n    };\n\n    struct RmqMonoid {\n     \
    \   using value_type = RmqNode;\n\n        static value_type id() {\n        \
    \    return {std::numeric_limits<int>::max(), -1};\n        }\n\n        static\
    \ value_type op(const value_type& a, const value_type& b) {\n            if (a.depth\
    \ != b.depth) return a.depth < b.depth ? a : b;\n            return a.vertex <\
    \ b.vertex ? a : b;\n        }\n    };\n\n    m1une::ds::SparseTable<RmqMonoid>\
    \ table;\n\n    void build(const std::vector<int>& euler, const std::vector<int>&\
    \ depth) {\n        std::vector<RmqNode> rmq;\n        rmq.reserve(euler.size());\n\
    \        for (int v : euler) rmq.push_back({depth[v], v});\n        table = m1une::ds::SparseTable<RmqMonoid>(std::move(rmq));\n\
    \    }\n\n    int query(const std::vector<int>&, int l, int r) const {\n     \
    \   return table.prod(l, r).vertex;\n    }\n};\n\n}  // namespace internal\n\n\
    template <class T = int>\nstruct SparseTableLca : internal::EulerLca<T, internal::SparseEulerIndex>\
    \ {\n    SparseTableLca() = default;\n    explicit SparseTableLca(const m1une::graph::Graph<T>&\
    \ g, int root_ = 0)\n        : internal::EulerLca<T, internal::SparseEulerIndex>(g,\
    \ root_) {}\n};\n\n}  // namespace m1une::tree\n\n\n#line 11 \"graph/tree/virtual_tree.hpp\"\
    \n\nnamespace m1une {\nnamespace tree {\n\ntemplate <class T = int>\nstruct VirtualTreeResult\
    \ {\n    std::vector<int> vertex;\n    std::vector<int> parent;\n    std::vector<int>\
    \ parent_edge_count;\n    std::vector<T> parent_cost;\n    std::vector<std::vector<int>>\
    \ children;\n    std::vector<bool> is_key;\n\n    int size() const {\n       \
    \ return int(vertex.size());\n    }\n\n    bool empty() const {\n        return\
    \ vertex.empty();\n    }\n\n    int edge_count() const {\n        return vertex.empty()\
    \ ? 0 : int(vertex.size()) - 1;\n    }\n\n    int root() const {\n        return\
    \ vertex.empty() ? -1 : 0;\n    }\n\n    int root_vertex() const {\n        return\
    \ vertex.empty() ? -1 : vertex[0];\n    }\n};\n\ntemplate <class T = int, class\
    \ Lca = SparseTableLca<T>>\nstruct VirtualTree {\n    using cost_type = T;\n \
    \   using result_type = VirtualTreeResult<T>;\n\n   private:\n    Lca _lca;\n\
    \    std::vector<int> _key;\n    std::vector<int> _vertices;\n    std::vector<int>\
    \ _stack;\n\n   public:\n    VirtualTree() = default;\n\n    explicit VirtualTree(const\
    \ m1une::graph::Graph<T>& graph, int root = 0) : _lca(graph, root) {}\n\n    void\
    \ build_lca(const m1une::graph::Graph<T>& graph, int root = 0) {\n        _lca.build(graph,\
    \ root);\n    }\n\n    int original_size() const {\n        return _lca.size();\n\
    \    }\n\n    const Lca& lca_data() const {\n        return _lca;\n    }\n\n \
    \   result_type build(std::vector<int> key_vertices) {\n        result_type result;\n\
    \        if (key_vertices.empty()) return result;\n\n        auto by_tin = [&](int\
    \ u, int v) { return _lca.tin[u] < _lca.tin[v]; };\n        for (int v : key_vertices)\
    \ {\n            assert(0 <= v && v < _lca.size());\n            assert(_lca.tin[v]\
    \ != -1);\n        }\n        std::sort(key_vertices.begin(), key_vertices.end(),\
    \ by_tin);\n        key_vertices.erase(std::unique(key_vertices.begin(), key_vertices.end()),\
    \ key_vertices.end());\n\n        _key = key_vertices;\n        _vertices = key_vertices;\n\
    \        _vertices.reserve(2 * _key.size());\n        for (int i = 1; i < int(_key.size());\
    \ i++) {\n            _vertices.push_back(_lca.lca(_key[i - 1], _key[i]));\n \
    \       }\n        std::sort(_vertices.begin(), _vertices.end(), by_tin);\n  \
    \      _vertices.erase(std::unique(_vertices.begin(), _vertices.end()), _vertices.end());\n\
    \n        int n = int(_vertices.size());\n        result.vertex = _vertices;\n\
    \        result.parent.assign(n, -1);\n        result.parent_edge_count.assign(n,\
    \ 0);\n        result.parent_cost.assign(n, T(0));\n        result.children.assign(n,\
    \ {});\n        result.is_key.assign(n, false);\n\n        int key_index = 0;\n\
    \        for (int i = 0; i < n; i++) {\n            while (key_index < int(_key.size())\
    \ && _lca.tin[_key[key_index]] < _lca.tin[_vertices[i]]) {\n                key_index++;\n\
    \            }\n            if (key_index < int(_key.size()) && _key[key_index]\
    \ == _vertices[i]) result.is_key[i] = true;\n        }\n\n        _stack.clear();\n\
    \        _stack.reserve(n);\n        for (int i = 0; i < n; i++) {\n         \
    \   while (!_stack.empty() && !_lca.is_ancestor(_vertices[_stack.back()], _vertices[i]))\
    \ {\n                _stack.pop_back();\n            }\n            if (!_stack.empty())\
    \ {\n                int p = _stack.back();\n                result.parent[i]\
    \ = p;\n                result.parent_edge_count[i] = _lca.depth[_vertices[i]]\
    \ - _lca.depth[_vertices[p]];\n                result.parent_cost[i] = _lca.dist[_vertices[i]]\
    \ - _lca.dist[_vertices[p]];\n                result.children[p].push_back(i);\n\
    \            }\n            _stack.push_back(i);\n        }\n        return result;\n\
    \    }\n};\n\n}  // namespace tree\n}  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_TREE_VIRTUAL_TREE_HPP\n#define M1UNE_TREE_VIRTUAL_TREE_HPP\
    \ 1\n\n#include <algorithm>\n#include <cassert>\n#include <utility>\n#include\
    \ <vector>\n\n#include \"../graph.hpp\"\n#include \"sparse_table_lca.hpp\"\n\n\
    namespace m1une {\nnamespace tree {\n\ntemplate <class T = int>\nstruct VirtualTreeResult\
    \ {\n    std::vector<int> vertex;\n    std::vector<int> parent;\n    std::vector<int>\
    \ parent_edge_count;\n    std::vector<T> parent_cost;\n    std::vector<std::vector<int>>\
    \ children;\n    std::vector<bool> is_key;\n\n    int size() const {\n       \
    \ return int(vertex.size());\n    }\n\n    bool empty() const {\n        return\
    \ vertex.empty();\n    }\n\n    int edge_count() const {\n        return vertex.empty()\
    \ ? 0 : int(vertex.size()) - 1;\n    }\n\n    int root() const {\n        return\
    \ vertex.empty() ? -1 : 0;\n    }\n\n    int root_vertex() const {\n        return\
    \ vertex.empty() ? -1 : vertex[0];\n    }\n};\n\ntemplate <class T = int, class\
    \ Lca = SparseTableLca<T>>\nstruct VirtualTree {\n    using cost_type = T;\n \
    \   using result_type = VirtualTreeResult<T>;\n\n   private:\n    Lca _lca;\n\
    \    std::vector<int> _key;\n    std::vector<int> _vertices;\n    std::vector<int>\
    \ _stack;\n\n   public:\n    VirtualTree() = default;\n\n    explicit VirtualTree(const\
    \ m1une::graph::Graph<T>& graph, int root = 0) : _lca(graph, root) {}\n\n    void\
    \ build_lca(const m1une::graph::Graph<T>& graph, int root = 0) {\n        _lca.build(graph,\
    \ root);\n    }\n\n    int original_size() const {\n        return _lca.size();\n\
    \    }\n\n    const Lca& lca_data() const {\n        return _lca;\n    }\n\n \
    \   result_type build(std::vector<int> key_vertices) {\n        result_type result;\n\
    \        if (key_vertices.empty()) return result;\n\n        auto by_tin = [&](int\
    \ u, int v) { return _lca.tin[u] < _lca.tin[v]; };\n        for (int v : key_vertices)\
    \ {\n            assert(0 <= v && v < _lca.size());\n            assert(_lca.tin[v]\
    \ != -1);\n        }\n        std::sort(key_vertices.begin(), key_vertices.end(),\
    \ by_tin);\n        key_vertices.erase(std::unique(key_vertices.begin(), key_vertices.end()),\
    \ key_vertices.end());\n\n        _key = key_vertices;\n        _vertices = key_vertices;\n\
    \        _vertices.reserve(2 * _key.size());\n        for (int i = 1; i < int(_key.size());\
    \ i++) {\n            _vertices.push_back(_lca.lca(_key[i - 1], _key[i]));\n \
    \       }\n        std::sort(_vertices.begin(), _vertices.end(), by_tin);\n  \
    \      _vertices.erase(std::unique(_vertices.begin(), _vertices.end()), _vertices.end());\n\
    \n        int n = int(_vertices.size());\n        result.vertex = _vertices;\n\
    \        result.parent.assign(n, -1);\n        result.parent_edge_count.assign(n,\
    \ 0);\n        result.parent_cost.assign(n, T(0));\n        result.children.assign(n,\
    \ {});\n        result.is_key.assign(n, false);\n\n        int key_index = 0;\n\
    \        for (int i = 0; i < n; i++) {\n            while (key_index < int(_key.size())\
    \ && _lca.tin[_key[key_index]] < _lca.tin[_vertices[i]]) {\n                key_index++;\n\
    \            }\n            if (key_index < int(_key.size()) && _key[key_index]\
    \ == _vertices[i]) result.is_key[i] = true;\n        }\n\n        _stack.clear();\n\
    \        _stack.reserve(n);\n        for (int i = 0; i < n; i++) {\n         \
    \   while (!_stack.empty() && !_lca.is_ancestor(_vertices[_stack.back()], _vertices[i]))\
    \ {\n                _stack.pop_back();\n            }\n            if (!_stack.empty())\
    \ {\n                int p = _stack.back();\n                result.parent[i]\
    \ = p;\n                result.parent_edge_count[i] = _lca.depth[_vertices[i]]\
    \ - _lca.depth[_vertices[p]];\n                result.parent_cost[i] = _lca.dist[_vertices[i]]\
    \ - _lca.dist[_vertices[p]];\n                result.children[p].push_back(i);\n\
    \            }\n            _stack.push_back(i);\n        }\n        return result;\n\
    \    }\n};\n\n}  // namespace tree\n}  // namespace m1une\n\n#endif  // M1UNE_TREE_VIRTUAL_TREE_HPP\n"
  dependsOn:
  - graph/graph.hpp
  - graph/tree/sparse_table_lca.hpp
  - ds/range_query/sparse_table.hpp
  - monoid/concept.hpp
  - graph/tree/detail/euler_lca.hpp
  - graph/graph.hpp
  - graph/tree/detail/path_sum.hpp
  isVerificationFile: false
  path: graph/tree/virtual_tree.hpp
  requiredBy:
  - graph/tree/all.hpp
  - graph/all.hpp
  timestamp: '2026-12-22 21:01:00+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/cow_game.test.cpp
  - verify/graph/tree/tree_algorithms.test.cpp
  - verify/graph/tree/linear_lca.test.cpp
  - verify/graph/graph_algorithms.test.cpp
documentation_of: graph/tree/virtual_tree.hpp
layout: document
title: Virtual Tree
---

## Overview

`VirtualTree<T, Lca>` preprocesses a rooted weighted tree and repeatedly builds the
minimal rooted tree containing a selected set of key vertices and all LCAs
needed to connect them.

If there are $K$ distinct key vertices, the result contains at most $2K - 1$
vertices. Construction takes $O(K \log K)$ time for sorting; LCA queries are
$O(1)$ with either supported index. The default `Lca` is `SparseTableLca<T>`
for compatibility. Include [LinearLca](https://m1une.github.io/m1une_library/graph/tree/linear_lca.hpp)
and use `VirtualTree<int, LinearLca<int>>` for linear preprocessing time
and space. Both templates are in `m1une::tree` and `T` defaults to `int`.

This is useful for tree DP when each query mentions only a small subset of the
original vertices.

## Result Representation

`build(keys)` returns `VirtualTreeResult<T>`. Every result array is indexed by a
compressed virtual-tree index.

| Field | Meaning |
| --- | --- |
| `vertex[i]` | Original-tree vertex represented by compressed index `i`. |
| `parent[i]` | Compressed parent index, or `-1` for the virtual root. |
| `parent_edge_count[i]` | Number of original edges from `parent[i]` to `i`. |
| `parent_cost[i]` | Original weighted path cost from `parent[i]` to `i`. |
| `children[i]` | Compressed child indices. |
| `is_key[i]` | Whether this original vertex appeared in the input key set. |

Vertices are stored in original-tree preorder. Therefore every parent appears
before its children, and the root has compressed index zero for a nonempty
result.

Duplicate keys are removed. An empty key set produces an empty result.

`result.size()` and `result.edge_count()` return the compressed vertex and edge
counts. `result.root()` returns compressed index zero, while
`result.root_vertex()` returns its original-tree vertex id. Both root methods
return `-1` for an empty result.

## Methods

| Method | Description | Complexity |
| --- | --- | --- |
| `VirtualTree()` | Creates an uninitialized builder. | $O(1)$ |
| `explicit VirtualTree(const m1une::graph::Graph<T>& graph, int root = 0)` | Preprocesses the original tree. | $O(N \log N)$ by default, $O(N)$ with `LinearLca` |
| `void build_lca(const m1une::graph::Graph<T>& graph, int root = 0)` | Replaces the original tree and preprocesses it. | $O(N \log N)$ by default, $O(N)$ with `LinearLca` |
| `int original_size() const` | Returns the original number of vertices. | $O(1)$ |
| `const Lca& lca_data() const` | Exposes original rooted-tree metadata. | $O(1)$ |
| `result_type build(std::vector<int> key_vertices)` | Builds a virtual tree for the selected vertices. | $O(K \log K)$ |

All selected vertices must belong to the component reached from the
preprocessing root.

## Example

```cpp
#include "graph/graph.hpp"
#include "graph/tree/virtual_tree.hpp"
#include <iostream>
#include <vector>

int main() {
    m1une::graph::Graph<long long> graph(5);
    graph.add_edge(0, 1, 3);
    graph.add_edge(0, 2, 4);
    graph.add_edge(1, 3, 5);
    graph.add_edge(1, 4, 2);

    m1une::tree::VirtualTree<long long> builder(graph, 0);
    auto tree = builder.build(std::vector<int>{2, 3, 4});

    for (int i = 0; i < tree.size(); i++) {
        std::cout << tree.vertex[i] << ' ' << tree.parent[i] << ' '
                  << tree.parent_cost[i] << '\n';
    }
}
```
