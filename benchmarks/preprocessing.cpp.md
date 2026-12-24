---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/range_query/disjoint_sparse_table.hpp
    title: Disjoint Sparse Table
  - icon: ':heavy_check_mark:'
    path: ds/range_query/linear_rmq.hpp
    title: Linear RMQ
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
  - icon: ':heavy_check_mark:'
    path: monoid/add.hpp
    title: Add Monoid
  - icon: ':heavy_check_mark:'
    path: monoid/concept.hpp
    title: Monoid Concept
  - icon: ':heavy_check_mark:'
    path: string/detail/symbols.hpp
    title: string/detail/symbols.hpp
  - icon: ':heavy_check_mark:'
    path: string/longest_common_extension.hpp
    title: Longest Common Extension
  - icon: ':heavy_check_mark:'
    path: string/suffix_array.hpp
    title: Suffix Array and LCP Array
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"benchmarks/preprocessing.cpp\"\n// Compile with -I pointing\
    \ to the revision under test. Run one mode per process.\n#include <algorithm>\n\
    #include <chrono>\n#include <cstdio>\n#include <random>\n#include <string>\n#include\
    \ <string_view>\n#include <utility>\n#include <vector>\n\n#if defined(__APPLE__)\
    \ || defined(__linux__)\n#include <sys/resource.h>\n#endif\n\n#line 1 \"ds/range_query/disjoint_sparse_table.hpp\"\
    \n\n\n\n#line 5 \"ds/range_query/disjoint_sparse_table.hpp\"\n#include <bit>\n\
    #include <cassert>\n#include <concepts>\n#line 10 \"ds/range_query/disjoint_sparse_table.hpp\"\
    \n\n#line 1 \"monoid/concept.hpp\"\n\n\n\n#line 5 \"monoid/concept.hpp\"\n\nnamespace\
    \ m1une {\nnamespace monoid {\n\n// Concept to check if a type satisfies the requirements\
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
    \ namespace m1une\n\n\n#line 12 \"ds/range_query/disjoint_sparse_table.hpp\"\n\
    \nnamespace m1une {\nnamespace ds {\n\n// A Disjoint Sparse Table for static range\
    \ queries.\n// It supports any associative monoid, including non-idempotent and\
    \ non-commutative ones.\ntemplate <m1une::monoid::IsMonoid Monoid>\nstruct DisjointSparseTable\
    \ {\n    using T = typename Monoid::value_type;\n\n   private:\n    int _n;\n\
    \    std::vector<std::vector<T>> _st;\n\n    void build(std::vector<T> leaves)\
    \ {\n        if (_n == 0) return;\n        const int levels = std::bit_width(unsigned(_n\
    \ - 1));\n        _st.reserve(std::max(1, levels));\n        _st.push_back(std::move(leaves));\n\
    \        // Level zero already holds the products of length one.\n        for\
    \ (int k = 1; k < levels; ++k) {\n            const int half = 1 << k;\n     \
    \       const auto& values = _st[0];\n            // A trailing unpaired half\
    \ has no query crossing its midpoint.\n            const int tail = unsigned(_n)\
    \ % (2u * half);\n            const int used = tail <= half ? _n - tail : _n;\n\
    \            auto& row = _st.emplace_back(values.begin(), values.begin() + used);\n\
    \            for (int start = 0; start < used; ) {\n                const int\
    \ mid = start + half;\n                const int end = mid + std::min(half, used\
    \ - mid);\n                for (int i = mid - 2; i >= start; --i) {\n        \
    \            row[i] = Monoid::op(values[i], row[i + 1]);\n                }\n\
    \                for (int i = mid + 1; i < end; ++i) {\n                    row[i]\
    \ = Monoid::op(row[i - 1], values[i]);\n                }\n                start\
    \ = end;\n            }\n        }\n    }\n\n   public:\n    DisjointSparseTable()\
    \ : _n(0) {}\n\n    explicit DisjointSparseTable(const std::vector<T>& v) : _n(int(v.size()))\
    \ {\n        build(v);\n    }\n\n    explicit DisjointSparseTable(std::vector<T>&&\
    \ v) : _n(int(v.size())) {\n        build(std::move(v));\n    }\n\n    // Constructs\
    \ a disjoint sparse table from a vector of a different type U.\n    // It automatically\
    \ adapts to the Monoid's initialization requirements:\n    // 1. Monoid::make(val)\
    \ if it exists.\n    // 2. Monoid::make(val, index) if the monoid requires global\
    \ indices.\n    // 3. static_cast<T>(val) as a fallback for simple monoids.\n\
    \    template <typename U>\n    requires (!std::same_as<U, T>) && (\n        requires(U\
    \ x) { Monoid::make(x); } ||\n        requires(U x, int i) { Monoid::make(x, i);\
    \ } ||\n        std::convertible_to<U, T>\n    )\n    explicit DisjointSparseTable(const\
    \ std::vector<U>& v) : _n(int(v.size())) {\n        std::vector<T> leaves;\n \
    \       leaves.reserve(_n);\n        for (int i = 0; i < _n; i++) {\n        \
    \    if constexpr (requires(U x) { Monoid::make(x); }) {\n                leaves.push_back(Monoid::make(v[i]));\n\
    \            } else if constexpr (requires(U x, int idx) { Monoid::make(x, idx);\
    \ }) {\n                leaves.push_back(Monoid::make(v[i], i));\n           \
    \ } else {\n                leaves.emplace_back(v[i]);\n            }\n      \
    \  }\n        build(std::move(leaves));\n    }\n\n    const std::vector<std::vector<T>>&\
    \ table() const {\n        return _st;\n    }\n\n    // Returns the product (result\
    \ of the monoid operation) in the range [l, r) in O(1) time.\n    T prod(int l,\
    \ int r) const {\n        assert(0 <= l && l <= r && r <= _n);\n        if (l\
    \ == r) return Monoid::id();\n\n        r--;\n        if (l == r) return _st[0][l];\n\
    \n        int k = std::bit_width((unsigned int)(l ^ r)) - 1;\n        return Monoid::op(_st[k][l],\
    \ _st[k][r]);\n    }\n};\n\n}  // namespace ds\n}  // namespace m1une\n\n\n#line\
    \ 1 \"graph/tree/lca.hpp\"\n\n\n\n#line 5 \"graph/tree/lca.hpp\"\n#include <array>\n\
    #line 7 \"graph/tree/lca.hpp\"\n#include <limits>\n#include <optional>\n#line\
    \ 11 \"graph/tree/lca.hpp\"\n\n#line 1 \"ds/range_query/linear_rmq.hpp\"\n\n\n\
    \n#line 9 \"ds/range_query/linear_rmq.hpp\"\n\nnamespace m1une::ds {\n\ntemplate\
    \ <class T>\nclass LinearRMQ {\n    std::vector<T> _values;\n    std::vector<unsigned>\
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
    \  }\n};\n\n}  // namespace tree\n}  // namespace m1une\n\n\n#line 1 \"monoid/add.hpp\"\
    \n\n\n\nnamespace m1une {\nnamespace monoid {\n\n// Monoid for addition (Range\
    \ Sum).\ntemplate <typename T>\nstruct Add {\n    using value_type = T;\n    static\
    \ constexpr bool commutative = true;\n\n    // Returns the identity element for\
    \ addition, which is 0.\n    static constexpr T id() {\n        return T(0);\n\
    \    }\n\n    // Returns the sum of a and b.\n    static constexpr T op(const\
    \ T& a, const T& b) {\n        return a + b;\n    }\n\n    static constexpr T\
    \ inv(const T& x) {\n        return -x;\n    }\n};\n\n}  // namespace monoid\n\
    }  // namespace m1une\n\n\n#line 1 \"string/longest_common_extension.hpp\"\n\n\
    \n\n#line 10 \"string/longest_common_extension.hpp\"\n\n#line 1 \"string/suffix_array.hpp\"\
    \n\n\n\n#line 7 \"string/suffix_array.hpp\"\n#include <numeric>\n#line 13 \"string/suffix_array.hpp\"\
    \n\n#line 1 \"string/detail/symbols.hpp\"\n\n\n\n#include <cstddef>\n#line 8 \"\
    string/detail/symbols.hpp\"\n\nnamespace m1une::string::detail {\n\ntemplate <class\
    \ Sequence>\nconstexpr const Sequence& symbols(const Sequence& sequence) {\n \
    \   return sequence;\n}\n\n// A literal includes a trailing null in its array\
    \ extent. Keep embedded nulls\n// and all characters in non-terminated buffers.\n\
    template <std::size_t N>\nconstexpr std::string_view symbols(const char (&text)[N])\
    \ {\n    return {text, N - (text[N - 1] == '\\0')};\n}\n\ntemplate <int FirstCharacter,\
    \ class Symbol>\nconstexpr int symbol_code(const Symbol& symbol) {\n    if constexpr\
    \ (FirstCharacter >= 0 && std::is_same_v<Symbol, char>) {\n        return static_cast<unsigned\
    \ char>(symbol);\n    } else {\n        return int(symbol);\n    }\n}\n\ntemplate\
    \ <class Sequence>\ninline constexpr bool is_byte_string = std::is_same_v<Sequence,\
    \ std::string> ||\n                                       std::is_same_v<Sequence,\
    \ std::string_view>;\n\n// Match std::string and suffix_array for byte strings.\
    \ Generic sequences\n// retain their element ordering, including vectors of signed\
    \ characters.\ntemplate <class Sequence>\nconstexpr bool symbol_less(const Sequence&\
    \ text, std::size_t i, std::size_t j) {\n    if constexpr (is_byte_string<Sequence>)\
    \ {\n        return static_cast<unsigned char>(text[i]) < static_cast<unsigned\
    \ char>(text[j]);\n    } else {\n        return text[i] < text[j];\n    }\n}\n\
    \n}  // namespace m1une::string::detail\n\n\n#line 15 \"string/suffix_array.hpp\"\
    \n\nnamespace m1une {\nnamespace string {\nnamespace detail {\n\n// Input ends\
    \ in a unique 0. All other symbols lie in [1, alphabet).\ninline std::vector<int>\
    \ induced_suffix_array(const std::vector<int>& s, int alphabet) {\n    assert(s.size()\
    \ <= std::numeric_limits<int>::max());\n    const int n = int(s.size());\n   \
    \ std::vector<int> sa(n);\n    if (n <= 40) {\n        std::iota(sa.begin(), sa.end(),\
    \ 0);\n        if (n <= 10) {\n            std::sort(sa.begin(), sa.end(), [&](int\
    \ a, int b) {\n                if (a == b) return false;\n                while\
    \ (s[a] == s[b]) ++a, ++b;\n                return s[a] < s[b];\n            });\n\
    \            return sa;\n        }\n        std::vector<int> rank = s, next(n);\n\
    \        for (int width = 1; width < n; width *= 2) {\n            auto key =\
    \ [&](int i) {\n                return std::pair(rank[i], i + width < n ? rank[i\
    \ + width] : -1);\n            };\n            std::sort(sa.begin(), sa.end(),\
    \ [&](int a, int b) { return key(a) < key(b); });\n            next[sa[0]] = 0;\n\
    \            for (int i = 1; i < n; ++i) {\n                next[sa[i]] = next[sa[i\
    \ - 1]] + (key(sa[i]) != key(sa[i - 1]));\n            }\n            rank.swap(next);\n\
    \            if (rank[sa.back()] == n - 1) break;\n        }\n        return sa;\n\
    \    }\n\n    std::vector<unsigned char> small(n);\n    small.back() = 1;\n  \
    \  for (int i = n - 2; i >= 0; --i) {\n        small[i] = s[i] == s[i + 1] ? small[i\
    \ + 1] : s[i] < s[i + 1];\n    }\n    auto is_lms = [&](int i) { return i > 0\
    \ && small[i] && !small[i - 1]; };\n    std::vector<int> lms;\n    lms.reserve(n\
    \ / 2);\n    for (int i = 1; i < n; ++i) {\n        if (is_lms(i)) lms.push_back(i);\n\
    \    }\n    std::vector<int> end(alphabet), cursor(alphabet);\n    for (int c\
    \ : s) ++end[c];\n    std::partial_sum(end.begin(), end.end(), end.begin());\n\
    \    auto induce = [&](const std::vector<int>& seeds) {\n        std::fill(sa.begin(),\
    \ sa.end(), -1);\n        cursor = end;\n        for (auto it = seeds.rbegin();\
    \ it != seeds.rend(); ++it) {\n            sa[--cursor[s[*it]]] = *it;\n     \
    \   }\n        // Induce L predecessors at bucket heads and S predecessors at\
    \ tails.\n        cursor[0] = 0;\n        std::copy(end.begin(), end.end() - 1,\
    \ cursor.begin() + 1);\n        for (int i = 0; i < n; ++i) {\n            int\
    \ j = sa[i] - 1;\n            if (j >= 0 && !small[j]) sa[cursor[s[j]]++] = j;\n\
    \        }\n        cursor = end;\n        for (int i = n - 1; i >= 0; --i) {\n\
    \            int j = sa[i] - 1;\n            if (j >= 0 && small[j]) sa[--cursor[s[j]]]\
    \ = j;\n        }\n    };\n    induce(lms);\n\n    // Each LMS substring includes\
    \ the next LMS position. Adjacent comparisons\n    // scan each substring at most\
    \ twice. LMS positions are never adjacent.\n    const int m = int(lms.size());\n\
    \    std::vector<int> sorted;\n    sorted.reserve(m);\n    for (int i : sa) {\n\
    \        if (is_lms(i)) sorted.push_back(i);\n    }\n    auto equal = [&](int\
    \ a, int b) {\n        for (int k = 0; ; ++k) {\n            if (s[a + k] != s[b\
    \ + k] || small[a + k] != small[b + k]) return false;\n            if (k && (is_lms(a\
    \ + k) || is_lms(b + k))) return is_lms(a + k) && is_lms(b + k);\n        }\n\
    \    };\n    std::vector<int> name(n / 2);\n    int classes = 1;\n    for (int\
    \ i = 0; i < m; ++i) {\n        if (i && !equal(sorted[i - 1], sorted[i])) ++classes;\n\
    \        name[(sorted[i] - 1) / 2] = classes - 1;\n    }\n    if (classes < m)\
    \ {\n        std::vector<int> reduced(m);\n        for (int i = 0; i < m; ++i)\
    \ reduced[i] = name[(lms[i] - 1) / 2];\n        auto order = induced_suffix_array(reduced,\
    \ classes);\n        for (int i = 0; i < m; ++i) sorted[i] = lms[order[i]];\n\
    \    }\n    induce(sorted);\n    return sa;\n}\n\ninline std::vector<int> suffixes_without_sentinel(const\
    \ std::vector<int>& keys, int alphabet) {\n    auto sa = induced_suffix_array(keys,\
    \ alphabet);\n    sa.erase(sa.begin());\n    return sa;\n}\n\n}  // namespace\
    \ detail\n\n// Dense integer alphabet [0, upper], with no coordinate compression.\n\
    inline std::vector<int> suffix_array(const std::vector<int>& sequence, int upper)\
    \ {\n    assert(0 <= upper && upper <= std::numeric_limits<int>::max() - 2);\n\
    \    std::vector<int> keys(sequence.size() + 1);\n    for (std::size_t i = 0;\
    \ i < sequence.size(); ++i) {\n        assert(0 <= sequence[i] && sequence[i]\
    \ <= upper);\n        keys[i] = sequence[i] + 1;\n    }\n    return detail::suffixes_without_sentinel(keys,\
    \ upper + 2);\n}\n\ntemplate <class Sequence>\nstd::vector<int> suffix_array(const\
    \ Sequence& sequence) {\n    using Value = std::remove_cvref_t<decltype(sequence[0])>;\n\
    \    std::vector<Value> sorted(sequence.begin(), sequence.end());\n    std::sort(sorted.begin(),\
    \ sorted.end());\n    sorted.erase(std::unique(sorted.begin(), sorted.end()),\
    \ sorted.end());\n    std::vector<int> keys(sequence.size() + 1);\n    for (std::size_t\
    \ i = 0; i < sequence.size(); ++i) {\n        auto it = std::lower_bound(sorted.begin(),\
    \ sorted.end(), sequence[i]);\n        keys[i] = int(it - sorted.begin()) + 1;\n\
    \    }\n    return detail::suffixes_without_sentinel(keys, int(sorted.size())\
    \ + 1);\n}\n\ninline std::vector<int> suffix_array(std::string_view text) {\n\
    \    std::vector<int> keys(text.size() + 1);\n    for (std::size_t i = 0; i <\
    \ text.size(); ++i) keys[i] = static_cast<unsigned char>(text[i]) + 1;\n    return\
    \ detail::suffixes_without_sentinel(keys, 257);\n}\n\ninline std::vector<int>\
    \ suffix_array(const std::string& text) {\n    return suffix_array(std::string_view(text));\n\
    }\n\ntemplate <std::size_t N>\nstd::vector<int> suffix_array(const char (&text)[N])\
    \ {\n    return suffix_array(detail::symbols(text));\n}\n\ntemplate <class Sequence>\n\
    std::vector<int> lcp_array(const Sequence& sequence, const std::vector<int>& suffixes)\
    \ {\n    int n = int(detail::symbols(sequence).size());\n    assert(int(suffixes.size())\
    \ == n);\n    if (n == 0) return {};\n\n    std::vector<int> rank(n);\n    for\
    \ (int i = 0; i < n; i++) {\n        assert(0 <= suffixes[i] && suffixes[i] <\
    \ n);\n        rank[suffixes[i]] = i;\n    }\n\n    std::vector<int> lcp(n - 1);\n\
    \    int common = 0;\n    for (int i = 0; i < n; i++) {\n        int position\
    \ = rank[i];\n        if (position == n - 1) {\n            common = 0;\n    \
    \        continue;\n        }\n        int j = suffixes[position + 1];\n     \
    \   while (\n            i + common < n &&\n            j + common < n &&\n  \
    \          sequence[i + common] == sequence[j + common]\n        ) {\n       \
    \     common++;\n        }\n        lcp[position] = common;\n        if (common\
    \ > 0) common--;\n    }\n    return lcp;\n}\n\n}  // namespace string\n}  // namespace\
    \ m1une\n\n\n#line 13 \"string/longest_common_extension.hpp\"\n\nnamespace m1une\
    \ {\nnamespace string {\n\ntemplate <class Sequence = std::string>\nstruct LongestCommonExtension\
    \ {\n   private:\n    Sequence _sequence;\n    std::vector<int> _suffix_array;\n\
    \    std::vector<int> _rank;\n    m1une::ds::LinearRMQ<int> _lcp;\n\n    void\
    \ build() {\n        int n = int(_sequence.size());\n        _suffix_array = m1une::string::suffix_array(_sequence);\n\
    \        _rank.assign(n, 0);\n        for (int i = 0; i < n; i++) {\n        \
    \    _rank[_suffix_array[i]] = i;\n        }\n\n        _lcp = m1une::ds::LinearRMQ<int>(m1une::string::lcp_array(_sequence,\
    \ _suffix_array));\n    }\n\n   public:\n    LongestCommonExtension() = default;\n\
    \n    explicit LongestCommonExtension(const Sequence& sequence) : _sequence(sequence)\
    \ {\n        build();\n    }\n\n    explicit LongestCommonExtension(Sequence&&\
    \ sequence) : _sequence(std::move(sequence)) {\n        build();\n    }\n\n  \
    \  int size() const {\n        return int(_sequence.size());\n    }\n\n    bool\
    \ empty() const {\n        return _sequence.empty();\n    }\n\n    const Sequence&\
    \ sequence() const {\n        return _sequence;\n    }\n\n    const std::vector<int>&\
    \ suffix_array() const {\n        return _suffix_array;\n    }\n\n    const std::vector<int>&\
    \ rank() const {\n        return _rank;\n    }\n\n    const std::vector<int>&\
    \ lcp_array() const {\n        return _lcp.values();\n    }\n\n    int longest_common_extension(int\
    \ i, int j) const {\n        int n = size();\n        assert(0 <= i && i <= n);\n\
    \        assert(0 <= j && j <= n);\n        if (i == j) return n - i;\n      \
    \  if (i == n || j == n) return 0;\n\n        int left = _rank[i];\n        int\
    \ right = _rank[j];\n        if (left > right) std::swap(left, right);\n     \
    \   return _lcp.prod(left, right);\n    }\n\n    int longest_common_extension(int\
    \ i, int j, int limit) const {\n        assert(0 <= limit);\n        return std::min(longest_common_extension(i,\
    \ j), limit);\n    }\n\n    int lcp(int i, int j) const {\n        return longest_common_extension(i,\
    \ j);\n    }\n\n    int operator()(int i, int j) const {\n        return longest_common_extension(i,\
    \ j);\n    }\n\n    // Suffix-array ranks whose suffix starts with pattern. Reuse\
    \ the best\n    // match so that at most |pattern| successful symbol comparisons\
    \ are made.\n    template <class Pattern>\n    std::pair<int, int> equal_range(const\
    \ Pattern& pattern) const {\n        const auto& key = detail::symbols(pattern);\n\
    \        const int m = int(key.size()), n = size();\n        if (m == 0) return\
    \ {0, n};\n        // Both equality and insertion order use the suffix array's\
    \ alphabet.\n        // Keep wider numeric patterns intact, including out-of-range\
    \ keys.\n        auto symbol = [](const auto& s, int i) -> decltype(auto) {\n\
    \            using T = std::remove_cvref_t<decltype(s[i])>;\n            if constexpr\
    \ (detail::is_byte_string<Sequence> && std::is_same_v<T, char>) {\n          \
    \      return static_cast<unsigned char>(s[i]);\n            } else {\n      \
    \          return s[i];\n            }\n        };\n        int l = 0, r = n,\
    \ best = -1, matched = 0;\n        while (l < r) {\n            const int mid\
    \ = l + (r - l) / 2;\n            const int pos = _suffix_array[mid];\n      \
    \      if (matched && lcp(pos, _suffix_array[best]) < matched) {\n           \
    \     // The suffixes differ before the best match ends. Hence the\n         \
    \       // order of these suffixes also orders mid relative to key.\n        \
    \        if (mid < best) l = mid + 1;\n                else r = mid;\n       \
    \         continue;\n            }\n            while (matched < m && matched\
    \ < n - pos &&\n                   symbol(_sequence, pos + matched) == symbol(key,\
    \ matched)) {\n                ++matched;\n            }\n            best = mid;\n\
    \            if (matched == m) {\n                // Expand to the whole LCP interval\
    \ without reading key again.\n                int hi = mid;\n                while\
    \ (l < hi) {\n                    const int k = l + (hi - l) / 2;\n          \
    \          if (lcp(pos, _suffix_array[k]) >= m) hi = k;\n                    else\
    \ l = k + 1;\n                }\n                int lo = mid + 1;\n         \
    \       while (lo < r) {\n                    const int k = lo + (r - lo) / 2;\n\
    \                    if (lcp(pos, _suffix_array[k]) >= m) lo = k + 1;\n      \
    \              else r = k;\n                }\n                return {l, r};\n\
    \            }\n            if (matched == n - pos || symbol(_sequence, pos +\
    \ matched) < symbol(key, matched)) l = mid + 1;\n            else r = mid;\n \
    \       }\n        return {l, l};\n    }\n\n    template <class Pattern>\n   \
    \ int count_occurrences(const Pattern& pattern) const {\n        if (detail::symbols(pattern).size()\
    \ == 0) return size() + 1;\n        auto [l, r] = equal_range(pattern);\n    \
    \    return r - l;\n    }\n\n    int compare_suffix(int i, int j) const {\n  \
    \      int n = size();\n        assert(0 <= i && i <= n);\n        assert(0 <=\
    \ j && j <= n);\n        if (i == j) return 0;\n        if (i == n) return -1;\n\
    \        if (j == n) return 1;\n        return _rank[i] < _rank[j] ? -1 : 1;\n\
    \    }\n\n    int compare(int l1, int r1, int l2, int r2) const {\n        int\
    \ n = size();\n        assert(0 <= l1 && l1 <= r1 && r1 <= n);\n        assert(0\
    \ <= l2 && l2 <= r2 && r2 <= n);\n        int len1 = r1 - l1;\n        int len2\
    \ = r2 - l2;\n        int common = longest_common_extension(l1, l2, std::min(len1,\
    \ len2));\n        if (common == len1 && common == len2) return 0;\n        if\
    \ (common == len1) return -1;\n        if (common == len2) return 1;\n       \
    \ // A mismatch inside both ranges has the same order as the full suffixes.\n\
    \        return _rank[l1] < _rank[l2] ? -1 : 1;\n    }\n};\n\n}  // namespace\
    \ string\n}  // namespace m1une\n\n\n#line 19 \"benchmarks/preprocessing.cpp\"\
    \n\nusing Clock = std::chrono::steady_clock;\nusing Time = Clock::time_point;\n\
    using Hash = unsigned long long;\n\nvoid report(Time start, Time built, Hash checksum)\
    \ {\n    auto end = Clock::now();\n    double peak = -1;\n#if defined(__APPLE__)\
    \ || defined(__linux__)\n    rusage usage{};\n    if (getrusage(RUSAGE_SELF, &usage)\
    \ == 0) {\n        peak = usage.ru_maxrss / 1024.0;\n#ifdef __APPLE__\n      \
    \  peak /= 1024;\n#endif\n    }\n#endif\n    std::printf(\"build=%.2f queries=%.2f\
    \ peak_MiB=%.2f checksum=%llu\\n\",\n                std::chrono::duration<double,\
    \ std::milli>(built - start).count(),\n                std::chrono::duration<double,\
    \ std::milli>(end - built).count(), peak, checksum);\n}\n\nint main(int argc,\
    \ char** argv) {\n    if (argc != 2) return 1;\n    std::string_view mode = argv[1];\n\
    \    const int n = mode == \"dst\" ? 1 << 19 : 500000;\n    std::mt19937 rng(42);\n\
    \    std::vector<std::pair<int, int>> queries(500000);\n    for (auto& [l, r]\
    \ : queries) {\n        l = rng() % n;\n        r = rng() % n;\n    }\n    Hash\
    \ hash = 0;\n    auto take = [&](int x) { hash = hash * 1000003 + x; };\n    if\
    \ (mode == \"lca\") {\n        m1une::graph::Graph<> graph(n);\n        for (int\
    \ i = 1; i < n; ++i) graph.add_edge(i, rng() % i);\n        auto start = Clock::now();\n\
    \        m1une::tree::Lca index(graph);\n        auto built = Clock::now();\n\
    \        for (auto [u, v] : queries) take(index.lca(u, v));\n        report(start,\
    \ built, hash);\n    } else if (mode == \"dst\") {\n        std::vector<int> a(n);\n\
    \        for (int& x : a) x = rng() % 100;\n        auto start = Clock::now();\n\
    \        m1une::ds::DisjointSparseTable<m1une::monoid::Add<int>> index(a);\n \
    \       auto built = Clock::now();\n        for (auto [l, r] : queries) take(index.prod(std::min(l,\
    \ r), std::max(l, r) + 1));\n        report(start, built, hash);\n    } else if\
    \ (mode == \"sa\" || mode == \"lce\") {\n        std::string s(n, 'a');\n    \
    \    for (char& c : s) c += rng() % 4;\n        auto start = Clock::now();\n \
    \       if (mode == \"sa\") {\n            auto sa = m1une::string::suffix_array(s);\n\
    \            auto built = Clock::now();\n            for (int x : sa) take(x);\n\
    \            report(start, built, hash);\n        } else {\n            m1une::string::LongestCommonExtension<>\
    \ index(s);\n            auto built = Clock::now();\n            for (auto [l,\
    \ r] : queries) take(index.lcp(l, r));\n            report(start, built, hash);\n\
    \        }\n    } else return 1;\n}\n"
  code: "// Compile with -I pointing to the revision under test. Run one mode per\
    \ process.\n#include <algorithm>\n#include <chrono>\n#include <cstdio>\n#include\
    \ <random>\n#include <string>\n#include <string_view>\n#include <utility>\n#include\
    \ <vector>\n\n#if defined(__APPLE__) || defined(__linux__)\n#include <sys/resource.h>\n\
    #endif\n\n#include \"ds/range_query/disjoint_sparse_table.hpp\"\n#include \"graph/tree/lca.hpp\"\
    \n#include \"monoid/add.hpp\"\n#include \"string/longest_common_extension.hpp\"\
    \n\nusing Clock = std::chrono::steady_clock;\nusing Time = Clock::time_point;\n\
    using Hash = unsigned long long;\n\nvoid report(Time start, Time built, Hash checksum)\
    \ {\n    auto end = Clock::now();\n    double peak = -1;\n#if defined(__APPLE__)\
    \ || defined(__linux__)\n    rusage usage{};\n    if (getrusage(RUSAGE_SELF, &usage)\
    \ == 0) {\n        peak = usage.ru_maxrss / 1024.0;\n#ifdef __APPLE__\n      \
    \  peak /= 1024;\n#endif\n    }\n#endif\n    std::printf(\"build=%.2f queries=%.2f\
    \ peak_MiB=%.2f checksum=%llu\\n\",\n                std::chrono::duration<double,\
    \ std::milli>(built - start).count(),\n                std::chrono::duration<double,\
    \ std::milli>(end - built).count(), peak, checksum);\n}\n\nint main(int argc,\
    \ char** argv) {\n    if (argc != 2) return 1;\n    std::string_view mode = argv[1];\n\
    \    const int n = mode == \"dst\" ? 1 << 19 : 500000;\n    std::mt19937 rng(42);\n\
    \    std::vector<std::pair<int, int>> queries(500000);\n    for (auto& [l, r]\
    \ : queries) {\n        l = rng() % n;\n        r = rng() % n;\n    }\n    Hash\
    \ hash = 0;\n    auto take = [&](int x) { hash = hash * 1000003 + x; };\n    if\
    \ (mode == \"lca\") {\n        m1une::graph::Graph<> graph(n);\n        for (int\
    \ i = 1; i < n; ++i) graph.add_edge(i, rng() % i);\n        auto start = Clock::now();\n\
    \        m1une::tree::Lca index(graph);\n        auto built = Clock::now();\n\
    \        for (auto [u, v] : queries) take(index.lca(u, v));\n        report(start,\
    \ built, hash);\n    } else if (mode == \"dst\") {\n        std::vector<int> a(n);\n\
    \        for (int& x : a) x = rng() % 100;\n        auto start = Clock::now();\n\
    \        m1une::ds::DisjointSparseTable<m1une::monoid::Add<int>> index(a);\n \
    \       auto built = Clock::now();\n        for (auto [l, r] : queries) take(index.prod(std::min(l,\
    \ r), std::max(l, r) + 1));\n        report(start, built, hash);\n    } else if\
    \ (mode == \"sa\" || mode == \"lce\") {\n        std::string s(n, 'a');\n    \
    \    for (char& c : s) c += rng() % 4;\n        auto start = Clock::now();\n \
    \       if (mode == \"sa\") {\n            auto sa = m1une::string::suffix_array(s);\n\
    \            auto built = Clock::now();\n            for (int x : sa) take(x);\n\
    \            report(start, built, hash);\n        } else {\n            m1une::string::LongestCommonExtension<>\
    \ index(s);\n            auto built = Clock::now();\n            for (auto [l,\
    \ r] : queries) take(index.lcp(l, r));\n            report(start, built, hash);\n\
    \        }\n    } else return 1;\n}\n"
  dependsOn:
  - ds/range_query/disjoint_sparse_table.hpp
  - monoid/concept.hpp
  - graph/tree/lca.hpp
  - ds/range_query/linear_rmq.hpp
  - graph/graph.hpp
  - graph/tree/detail/path_sum.hpp
  - monoid/add.hpp
  - string/longest_common_extension.hpp
  - ds/range_query/linear_rmq.hpp
  - string/suffix_array.hpp
  - string/detail/symbols.hpp
  isVerificationFile: false
  path: benchmarks/preprocessing.cpp
  requiredBy: []
  timestamp: '2026-12-24 16:05:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/preprocessing.cpp
layout: document
redirect_from:
- /library/benchmarks/preprocessing.cpp
- /library/benchmarks/preprocessing.cpp.html
title: benchmarks/preprocessing.cpp
---
