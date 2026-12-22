---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/range_query/linear_rmq.hpp
    title: Linear RMQ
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
    path: graph/tree/linear_lca.hpp
    title: Linear LCA
  - icon: ':heavy_check_mark:'
    path: graph/tree/sparse_table_lca.hpp
    title: Sparse Table LCA
  - icon: ':heavy_check_mark:'
    path: graph/tree/virtual_tree.hpp
    title: Virtual Tree
  - icon: ':heavy_check_mark:'
    path: monoid/concept.hpp
    title: Monoid Concept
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
  bundledCode: "#line 1 \"verify/graph/tree/linear_lca.test.cpp\"\n#define PROBLEM\
    \ \"https://judge.yosupo.jp/problem/lca\"\n\n#line 1 \"graph/tree/linear_lca.hpp\"\
    \n\n\n\n#include <utility>\n#include <vector>\n\n#line 1 \"ds/range_query/linear_rmq.hpp\"\
    \n\n\n\n#include <bit>\n#include <cassert>\n#include <limits>\n#line 9 \"ds/range_query/linear_rmq.hpp\"\
    \n\nnamespace m1une::ds {\n\ntemplate <class T>\nclass LinearRMQ {\n    std::vector<T>\
    \ _values;\n    std::vector<unsigned> _mask;\n    std::vector<std::vector<int>>\
    \ _table;\n    int _width = 1;\n\n    // Candidates are passed in interval order.\
    \ Keep the first on ties.\n    int better(int a, int b) const {\n        return\
    \ _values[b] < _values[a] ? b : a;\n    }\n\n    // The stack at r contains exactly\
    \ the suffix minima of its block up to r.\n    int within(int base, int l, int\
    \ r) const {\n        return base + std::countr_zero(_mask[r] & (~0u << (l - base)));\n\
    \    }\n\n   public:\n    LinearRMQ() = default;\n\n    explicit LinearRMQ(std::vector<T>\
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
    \n\n#line 1 \"graph/tree/detail/euler_lca.hpp\"\n\n\n\n#include <algorithm>\n\
    #line 9 \"graph/tree/detail/euler_lca.hpp\"\n\n#line 1 \"graph/graph.hpp\"\n\n\
    \n\n#line 5 \"graph/graph.hpp\"\n#include <array>\n#line 9 \"graph/graph.hpp\"\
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
    \n\n#line 9 \"graph/tree/linear_lca.hpp\"\n\nnamespace m1une::tree {\n\nnamespace\
    \ internal {\n\nstruct LinearEulerIndex {\n    m1une::ds::LinearRMQ<int> table;\n\
    \n    void build(const std::vector<int>& euler, const std::vector<int>& depth)\
    \ {\n        std::vector<int> depths;\n        depths.reserve(euler.size());\n\
    \        for (int v : euler) depths.push_back(depth[v]);\n        table = m1une::ds::LinearRMQ<int>(std::move(depths));\n\
    \    }\n\n    int query(const std::vector<int>& euler, int l, int r) const {\n\
    \        return euler[table.argmin(l, r)];\n    }\n};\n\n}  // namespace internal\n\
    \ntemplate <class T = int>\nstruct LinearLca : internal::EulerLca<T, internal::LinearEulerIndex>\
    \ {\n    LinearLca() = default;\n    explicit LinearLca(const m1une::graph::Graph<T>&\
    \ g, int root_ = 0)\n        : internal::EulerLca<T, internal::LinearEulerIndex>(g,\
    \ root_) {}\n};\n\n}  // namespace m1une::tree\n\n\n#line 1 \"graph/tree/virtual_tree.hpp\"\
    \n\n\n\n#line 8 \"graph/tree/virtual_tree.hpp\"\n\n#line 1 \"graph/tree/sparse_table_lca.hpp\"\
    \n\n\n\n#line 7 \"graph/tree/sparse_table_lca.hpp\"\n\n#line 1 \"ds/range_query/sparse_table.hpp\"\
    \n\n\n\n#line 6 \"ds/range_query/sparse_table.hpp\"\n#include <concepts>\n#line\
    \ 9 \"ds/range_query/sparse_table.hpp\"\n\n#line 1 \"monoid/concept.hpp\"\n\n\n\
    \n#line 5 \"monoid/concept.hpp\"\n\nnamespace m1une {\nnamespace monoid {\n\n\
    // Concept to check if a type satisfies the requirements of a Monoid.\n// A Monoid\
    \ must have a `value_type`, an identity element `id()`, and an associative binary\
    \ operation `op()`.\ntemplate <typename M>\nconcept IsMonoid = requires(typename\
    \ M::value_type a, typename M::value_type b) {\n    // 1. Must define `value_type`\n\
    \    typename M::value_type;\n\n    // 2. Must have a static method `id()` returning\
    \ `value_type`\n    { M::id() } -> std::same_as<typename M::value_type>;\n\n \
    \   // 3. Must have a static method `op(a, b)` returning `value_type`\n    { M::op(a,\
    \ b) } -> std::same_as<typename M::value_type>;\n};\n\n// Concept for groups.\
    \ A type satisfying this concept must also obey the group\n// laws; concepts can\
    \ check the interface but not the algebraic properties.\ntemplate <typename M>\n\
    concept IsGroup = IsMonoid<M> && requires(typename M::value_type a) {\n    { M::inv(a)\
    \ } -> std::same_as<typename M::value_type>;\n};\n\n// Concept for commutative\
    \ groups. Commutativity is a semantic requirement and\n// cannot be checked by\
    \ a C++ concept.\ntemplate <typename M>\nconcept IsCommutativeGroup = IsGroup<M>;\n\
    \n}  // namespace monoid\n}  // namespace m1une\n\n\n#line 11 \"ds/range_query/sparse_table.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\n\n// A Sparse Table utilizing C++20 Concepts\
    \ for type safety.\n// It requires a Monoid struct that satisfies `m1une::monoid::IsMonoid`.\n\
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
    \    }\n};\n\n}  // namespace ds\n}  // namespace m1une\n\n\n#line 10 \"graph/tree/sparse_table_lca.hpp\"\
    \n\nnamespace m1une::tree {\n\nnamespace internal {\n\nstruct SparseEulerIndex\
    \ {\n    struct RmqNode {\n        int depth;\n        int vertex;\n    };\n\n\
    \    struct RmqMonoid {\n        using value_type = RmqNode;\n\n        static\
    \ value_type id() {\n            return {std::numeric_limits<int>::max(), -1};\n\
    \        }\n\n        static value_type op(const value_type& a, const value_type&\
    \ b) {\n            if (a.depth != b.depth) return a.depth < b.depth ? a : b;\n\
    \            return a.vertex < b.vertex ? a : b;\n        }\n    };\n\n    m1une::ds::SparseTable<RmqMonoid>\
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
    \    }\n};\n\n}  // namespace tree\n}  // namespace m1une\n\n\n#line 1 \"utilities/fast_io.hpp\"\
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
    \        }\n        return _length != 0;\n    }\n\n    template <class T>\n  \
    \  bool read_integer_from_stream(T& value) {\n        if (!skip_spaces()) return\
    \ false;\n        int c = read_char_raw();\n\n        bool negative = false;\n\
    \        if (c == '-') {\n            negative = true;\n            c = read_char_raw();\n\
    \        }\n\n        if constexpr (internal::is_signed_v<T>) {\n            T\
    \ result = 0;\n            while ('0' <= c && c <= '9') {\n                result\
    \ = negative ? result * 10 - (c - '0')\n                                  : result\
    \ * 10 + (c - '0');\n                c = read_char_raw();\n            }\n   \
    \         value = result;\n        } else {\n            T result = 0;\n     \
    \       while ('0' <= c && c <= '9') {\n                result = result * 10 +\
    \ T(c - '0');\n                c = read_char_raw();\n            }\n         \
    \   value = negative ? T(0) - result : result;\n        }\n        return true;\n\
    \    }\n\n    bool prepare_number() {\n        if (_length - _position >= 64)\
    \ return true;\n        const int remaining = _length - _position;\n        if\
    \ (remaining > 0) std::memmove(_buffer, _buffer + _position, remaining);\n   \
    \     const int added = int(std::fread(_buffer + remaining, 1, buffer_size - remaining,\
    \ _stream));\n        _position = 0;\n        _length = remaining + added;\n \
    \       if (_length < buffer_size) _buffer[_length] = '\\0';\n        return _length\
    \ != 0;\n    }\n\n   public:\n    explicit FastInput(std::FILE* stream = stdin)\n\
    \        : _stream(stream),\n          _position(0),\n          _length(0),\n\
    \          _file_descriptor(::fileno(stream)),\n          _streaming([&] {\n \
    \             struct stat status;\n              return _file_descriptor >= 0\n\
    \                     && ::fstat(_file_descriptor, &status) == 0\n           \
    \          && !S_ISREG(status.st_mode);\n          }()) {}\n\n    FastInput(const\
    \ FastInput&) = delete;\n    FastInput& operator=(const FastInput&) = delete;\n\
    \n    int read_char_raw() {\n        if (_position == _length && !refill()) return\
    \ EOF;\n        return _buffer[_position++];\n    }\n\n    bool skip_spaces()\
    \ {\n        int c = read_char_raw();\n        while (c != EOF && c <= ' ') c\
    \ = read_char_raw();\n        if (c == EOF) return false;\n        --_position;\n\
    \        return true;\n    }\n\n    bool read(char& value) {\n        if (!skip_spaces())\
    \ return false;\n        value = char(read_char_raw());\n        return true;\n\
    \    }\n\n    bool read(std::string& value) {\n        if (!skip_spaces()) return\
    \ false;\n        value.clear();\n        while (true) {\n            const int\
    \ begin = _position;\n            while (_position < _length &&\n            \
    \       static_cast<unsigned char>(_buffer[_position]) > ' ') {\n            \
    \    ++_position;\n            }\n            value.append(_buffer + begin, _position\
    \ - begin);\n            if (_position < _length) {\n                ++_position;\n\
    \                return true;\n            }\n            if (!refill()) return\
    \ true;\n        }\n    }\n\n    bool read(bool& value) {\n        int x;\n  \
    \      if (!read(x)) return false;\n        value = x != 0;\n        return true;\n\
    \    }\n\n    template <class T>\n    std::enable_if_t<\n        internal::is_integral_v<T>\n\
    \            && !std::is_same_v<std::remove_cv_t<T>, bool>\n            && !std::is_same_v<std::remove_cv_t<T>,\
    \ char>,\n        bool\n    >\n    read(T& value) {\n        if (_streaming) return\
    \ read_integer_from_stream(value);\n        if (!prepare_number()) return false;\n\
    \        int c = static_cast<unsigned char>(_buffer[_position++]);\n        while\
    \ (c <= ' ') c = static_cast<unsigned char>(_buffer[_position++]);\n\n       \
    \ bool negative = false;\n        if (c == '-') {\n            negative = true;\n\
    \            c = static_cast<unsigned char>(_buffer[_position++]);\n        }\n\
    \n        if constexpr (internal::is_signed_v<T>) {\n            T result = 0;\n\
    \            while ('0' <= c && c <= '9') {\n                const int first =\
    \ c - '0';\n                const int second = static_cast<unsigned char>(_buffer[_position])\
    \ - '0';\n                if (0 <= second && second <= 9) {\n                \
    \    result = negative ? result * 100 - (first * 10 + second)\n              \
    \                        : result * 100 + (first * 10 + second);\n           \
    \         ++_position;\n                } else {\n                    result =\
    \ negative ? result * 10 - first : result * 10 + first;\n                }\n \
    \               c = static_cast<unsigned char>(_buffer[_position++]);\n      \
    \      }\n            value = result;\n        } else {\n            T result\
    \ = 0;\n            while ('0' <= c && c <= '9') {\n                const unsigned\
    \ first = unsigned(c - '0');\n                const int second = static_cast<unsigned\
    \ char>(_buffer[_position]) - '0';\n                if (0 <= second && second\
    \ <= 9) {\n                    result = result * 100 + T(first * 10 + unsigned(second));\n\
    \                    ++_position;\n                } else {\n                \
    \    result = result * 10 + T(first);\n                }\n                c =\
    \ static_cast<unsigned char>(_buffer[_position++]);\n            }\n         \
    \   value = negative ? T(0) - result : result;\n        }\n        if (_position\
    \ > _length) _position = _length;\n        return true;\n    }\n\n    template\
    \ <class T>\n    std::enable_if_t<std::is_floating_point_v<T>, bool>\n    read(T&\
    \ value) {\n        if (!skip_spaces()) return false;\n        int c = read_char_raw();\n\
    \        bool negative = false;\n        if (c == '-' || c == '+') {\n       \
    \     negative = c == '-';\n            c = read_char_raw();\n        }\n\n  \
    \      long double result = 0;\n        while ('0' <= c && c <= '9') {\n     \
    \       result = result * 10 + (c - '0');\n            c = read_char_raw();\n\
    \        }\n        if (c == '.') {\n            long double place = 0.1L;\n \
    \           c = read_char_raw();\n            while ('0' <= c && c <= '9') {\n\
    \                result += (c - '0') * place;\n                place *= 0.1L;\n\
    \                c = read_char_raw();\n            }\n        }\n        if (c\
    \ == 'e' || c == 'E') {\n            c = read_char_raw();\n            bool exponent_negative\
    \ = false;\n            if (c == '-' || c == '+') {\n                exponent_negative\
    \ = c == '-';\n                c = read_char_raw();\n            }\n         \
    \   int exponent = 0;\n            while ('0' <= c && c <= '9') {\n          \
    \      exponent = exponent * 10 + (c - '0');\n                c = read_char_raw();\n\
    \            }\n            long double scale = 1;\n            long double power\
    \ = 10;\n            while (exponent > 0) {\n                if (exponent & 1)\
    \ scale *= power;\n                power *= power;\n                exponent >>=\
    \ 1;\n            }\n            result = exponent_negative ? result / scale :\
    \ result * scale;\n        }\n        value = static_cast<T>(negative ? -result\
    \ : result);\n        return true;\n    }\n\n    template <class T>\n    std::enable_if_t<\n\
    \        internal::has_val_method_v<T>\n            && !internal::is_integral_v<T>\n\
    \            && !internal::is_range_v<T>,\n        bool\n    >\n    read(T& value)\
    \ {\n        long long x;\n        if (!read(x)) return false;\n        if constexpr\
    \ (internal::has_static_mod_raw_v<T>) {\n            if (x >= 0 && uint64_t(x)\
    \ < uint64_t(T::mod())) {\n                value = T::raw(uint32_t(x));\n    \
    \        } else {\n                value = T(x);\n            }\n        } else\
    \ {\n            value = T(x);\n        }\n        return true;\n    }\n\n   \
    \ template <class First, class Second>\n    bool read(std::pair<First, Second>&\
    \ value) {\n        if (!read(value.first)) return false;\n        return read(value.second);\n\
    \    }\n\n    template <class Range>\n    std::enable_if_t<\n        internal::is_range_v<Range>\n\
    \            && !internal::is_string_like_v<Range>,\n        bool\n    >\n   \
    \ read(Range& range) {\n        using StoredValue = internal::range_stored_value_t<Range>;\n\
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
    \    );\n        if (error != std::errc()) std::abort();\n        for (const char*\
    \ pointer = digits; pointer != end; pointer++) {\n            write_char(*pointer);\n\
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
    \ m1une\n\n\n#line 6 \"verify/graph/tree/linear_lca.test.cpp\"\n\n#line 8 \"verify/graph/tree/linear_lca.test.cpp\"\
    \n#include <random>\n#line 10 \"verify/graph/tree/linear_lca.test.cpp\"\n\nusing\
    \ Lca = m1une::tree::LinearLca<int>;\n\nvoid check() {\n    std::mt19937 rng(42);\n\
    \    Lca index;\n    assert(index.empty());\n    for (int n = 1; n <= 50; ++n)\
    \ {\n        m1une::graph::Graph<> g(n);\n        for (int i = 1; i < n; ++i)\
    \ g.add_edge(i, rng() % i, int(rng() % 31) - 15);\n        int root = rng() %\
    \ n;\n        index.build(g, root);\n        std::vector<int> parent(n, -1), cost(n),\
    \ depth(n), queue = {root};\n        for (int i = 0; i < n; ++i) {\n         \
    \   int v = queue[i];\n            for (const auto& edge : g[v]) {\n         \
    \       if (edge.to == parent[v]) continue;\n                parent[edge.to] =\
    \ v;\n                cost[edge.to] = cost[v] + edge.cost;\n                depth[edge.to]\
    \ = depth[v] + 1;\n                queue.push_back(edge.to);\n            }\n\
    \        }\n        assert(index.parent == parent && index.dist == cost);\n  \
    \      for (int u = 0; u < n; ++u) {\n            for (int v = 0; v < n; ++v)\
    \ {\n                int a = u, b = v;\n                while (a != b) {\n   \
    \                 if (depth[a] >= depth[b]) a = parent[a];\n                 \
    \   else b = parent[b];\n                }\n                assert(index.lca(u,\
    \ v) == a);\n                assert(index.is_ancestor(u, v) == (a == u));\n  \
    \              assert(index.dist_edges(u, v) == depth[u] + depth[v] - 2 * depth[a]);\n\
    \                assert(index.dist_cost(u, v) == cost[u] + cost[v] - 2 * cost[a]);\n\
    \            }\n        }\n        m1une::tree::VirtualTree<int, Lca> linear(g,\
    \ root);\n        m1une::tree::VirtualTree<> sparse(g, root);\n        std::vector<int>\
    \ keys;\n        for (int i = 0; i < n; ++i) keys.push_back(rng() % n);\n    \
    \    auto x = linear.build(keys), y = sparse.build(keys);\n        assert(x.vertex\
    \ == y.vertex && x.parent == y.parent && x.parent_cost == y.parent_cost);\n  \
    \  }\n    index.build(m1une::graph::Graph<>(0));\n    assert(index.empty() &&\
    \ index.root == -1 && index.euler.empty());\n}\n\nint main() {\n    check();\n\
    \    m1une::utilities::FastInput input;\n    m1une::utilities::FastOutput output;\n\
    \    int n, q;\n    if (!input.read(n, q)) return 0;\n    m1une::graph::Graph<>\
    \ g(n);\n    for (int i = 1; i < n; ++i) {\n        int p;\n        input >> p;\n\
    \        g.add_edge(p, i);\n    }\n    Lca index(g);\n    while (q--) {\n    \
    \    int u, v;\n        input >> u >> v;\n        output.println(index.lca(u,\
    \ v));\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/lca\"\n\n#include \"../../../graph/tree/linear_lca.hpp\"\
    \n#include \"../../../graph/tree/virtual_tree.hpp\"\n#include \"../../../utilities/fast_io.hpp\"\
    \n\n#include <cassert>\n#include <random>\n#include <vector>\n\nusing Lca = m1une::tree::LinearLca<int>;\n\
    \nvoid check() {\n    std::mt19937 rng(42);\n    Lca index;\n    assert(index.empty());\n\
    \    for (int n = 1; n <= 50; ++n) {\n        m1une::graph::Graph<> g(n);\n  \
    \      for (int i = 1; i < n; ++i) g.add_edge(i, rng() % i, int(rng() % 31) -\
    \ 15);\n        int root = rng() % n;\n        index.build(g, root);\n       \
    \ std::vector<int> parent(n, -1), cost(n), depth(n), queue = {root};\n       \
    \ for (int i = 0; i < n; ++i) {\n            int v = queue[i];\n            for\
    \ (const auto& edge : g[v]) {\n                if (edge.to == parent[v]) continue;\n\
    \                parent[edge.to] = v;\n                cost[edge.to] = cost[v]\
    \ + edge.cost;\n                depth[edge.to] = depth[v] + 1;\n             \
    \   queue.push_back(edge.to);\n            }\n        }\n        assert(index.parent\
    \ == parent && index.dist == cost);\n        for (int u = 0; u < n; ++u) {\n \
    \           for (int v = 0; v < n; ++v) {\n                int a = u, b = v;\n\
    \                while (a != b) {\n                    if (depth[a] >= depth[b])\
    \ a = parent[a];\n                    else b = parent[b];\n                }\n\
    \                assert(index.lca(u, v) == a);\n                assert(index.is_ancestor(u,\
    \ v) == (a == u));\n                assert(index.dist_edges(u, v) == depth[u]\
    \ + depth[v] - 2 * depth[a]);\n                assert(index.dist_cost(u, v) ==\
    \ cost[u] + cost[v] - 2 * cost[a]);\n            }\n        }\n        m1une::tree::VirtualTree<int,\
    \ Lca> linear(g, root);\n        m1une::tree::VirtualTree<> sparse(g, root);\n\
    \        std::vector<int> keys;\n        for (int i = 0; i < n; ++i) keys.push_back(rng()\
    \ % n);\n        auto x = linear.build(keys), y = sparse.build(keys);\n      \
    \  assert(x.vertex == y.vertex && x.parent == y.parent && x.parent_cost == y.parent_cost);\n\
    \    }\n    index.build(m1une::graph::Graph<>(0));\n    assert(index.empty() &&\
    \ index.root == -1 && index.euler.empty());\n}\n\nint main() {\n    check();\n\
    \    m1une::utilities::FastInput input;\n    m1une::utilities::FastOutput output;\n\
    \    int n, q;\n    if (!input.read(n, q)) return 0;\n    m1une::graph::Graph<>\
    \ g(n);\n    for (int i = 1; i < n; ++i) {\n        int p;\n        input >> p;\n\
    \        g.add_edge(p, i);\n    }\n    Lca index(g);\n    while (q--) {\n    \
    \    int u, v;\n        input >> u >> v;\n        output.println(index.lca(u,\
    \ v));\n    }\n}\n"
  dependsOn:
  - graph/tree/linear_lca.hpp
  - ds/range_query/linear_rmq.hpp
  - graph/tree/detail/euler_lca.hpp
  - graph/graph.hpp
  - graph/tree/detail/path_sum.hpp
  - graph/tree/virtual_tree.hpp
  - graph/graph.hpp
  - graph/tree/sparse_table_lca.hpp
  - ds/range_query/sparse_table.hpp
  - monoid/concept.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/graph/tree/linear_lca.test.cpp
  requiredBy: []
  timestamp: '2026-12-22 21:01:00+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/graph/tree/linear_lca.test.cpp
layout: document
redirect_from:
- /verify/verify/graph/tree/linear_lca.test.cpp
- /verify/verify/graph/tree/linear_lca.test.cpp.html
title: verify/graph/tree/linear_lca.test.cpp
---
