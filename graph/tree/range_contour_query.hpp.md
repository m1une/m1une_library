---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: graph/graph.hpp
    title: Graph
  - icon: ':heavy_check_mark:'
    path: graph/tree/vertex_ranking.hpp
    title: Vertex Ranking and Linear-Time Tree Decomposition
  - icon: ':heavy_check_mark:'
    path: monoid/add.hpp
    title: Add Monoid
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
    path: verify/graph/graph_algorithms.test.cpp
    title: verify/graph/graph_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/range_edge_graph.test.cpp
    title: verify/graph/range_edge_graph.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/tree_algorithms.test.cpp
    title: verify/graph/tree/tree_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/vertex_add_range_contour_sum_on_tree.test.cpp
    title: verify/graph/tree/vertex_add_range_contour_sum_on_tree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/vertex_get_range_contour_add_on_tree.test.cpp
    title: verify/graph/tree/vertex_get_range_contour_add_on_tree.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"graph/tree/range_contour_query.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <cassert>\n#include <vector>\n\n#line 1 \"monoid/add.hpp\"\n\n\n\nnamespace\
    \ m1une {\nnamespace monoid {\n\n// Monoid for addition (Range Sum).\ntemplate\
    \ <typename T>\nstruct Add {\n    using value_type = T;\n    static constexpr\
    \ bool commutative = true;\n\n    // Returns the identity element for addition,\
    \ which is 0.\n    static constexpr T id() {\n        return T(0);\n    }\n\n\
    \    // Returns the sum of a and b.\n    static constexpr T op(const T& a, const\
    \ T& b) {\n        return a + b;\n    }\n\n    static constexpr T inv(const T&\
    \ x) {\n        return -x;\n    }\n};\n\n}  // namespace monoid\n}  // namespace\
    \ m1une\n\n\n#line 1 \"monoid/concept.hpp\"\n\n\n\n#include <concepts>\n\nnamespace\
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
    \ namespace m1une\n\n\n#line 1 \"graph/graph.hpp\"\n\n\n\n#line 5 \"graph/graph.hpp\"\
    \n#include <array>\n#line 7 \"graph/graph.hpp\"\n#include <limits>\n#include <utility>\n\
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
    \ namespace graph\n}  // namespace m1une\n\n\n#line 1 \"graph/tree/vertex_ranking.hpp\"\
    \n\n\n\n#line 5 \"graph/tree/vertex_ranking.hpp\"\n#include <bit>\n#line 10 \"\
    graph/tree/vertex_ranking.hpp\"\n\n#line 12 \"graph/tree/vertex_ranking.hpp\"\n\
    \nnamespace m1une::tree {\n\ntemplate <class T> struct Lca;\n\nnamespace vertex_ranking_detail\
    \ {\n\n// Root each component at its smallest vertex. Only a parent-before-child\n\
    // order is needed. In particular no recursion on the input tree is needed.\n\
    struct Forest {\n    std::vector<int> parent, order;\n\n    template <class T>\n\
    \    explicit Forest(const graph::Graph<T>& g) : parent(g.size(), -2) {\n    \
    \    order.reserve(g.size());\n        for (int root = 0; root < g.size(); ++root)\
    \ {\n            if (parent[root] != -2) continue;\n            parent[root] =\
    \ -1;\n            int start = int(order.size());\n            order.push_back(root);\n\
    \            for (int i = start; i < int(order.size()); ++i) {\n             \
    \   int u = order[i];\n                for (const auto& e : g[u]) {\n        \
    \            if (!e.alive || e.to == parent[u]) continue;\n                  \
    \  if (parent[e.to] != -2) {\n                        assert(false && \"expected\
    \ an undirected forest\");\n                        continue;\n              \
    \      }\n                    parent[e.to] = u;\n                    order.push_back(e.to);\n\
    \                }\n            }\n        }\n    }\n\n    std::vector<int> sizes()\
    \ const {\n        std::vector<int> size(parent.size(), 1);\n        for (auto\
    \ it = order.rbegin(); it != order.rend(); ++it) {\n            if (parent[*it]\
    \ >= 0) size[parent[*it]] += size[*it];\n        }\n        return size;\n   \
    \ }\n};\n\ninline std::vector<int> xor_labels(const std::vector<int>& parent,\
    \ const std::vector<int>& sizes) {\n    auto label = sizes;\n    for (int v =\
    \ 0; v < int(parent.size()); ++v) {\n        if (parent[v] >= 0) label[parent[v]]\
    \ ^= sizes[v];\n    }\n    return label;\n}\n\n// A set bit is a rank visible\
    \ from above this subtree. A duplicate in\n// different branches forces a higher\
    \ rank. Pick the first unused rank\n// above every duplicate, hiding all smaller\
    \ ranks from the parent.\ninline std::vector<int> minimum_ranks(const Forest&\
    \ forest) {\n    int n = int(forest.parent.size());\n    std::vector<unsigned>\
    \ seen(n), repeated(n);\n    std::vector<int> rank(n);\n    for (auto it = forest.order.rbegin();\
    \ it != forest.order.rend(); ++it) {\n        int u = *it, p = forest.parent[u];\n\
    \        unsigned low = (1u << std::bit_width(repeated[u])) - 1;\n        unsigned\
    \ visible = (seen[u] | low) + 1;\n        rank[u] = std::countr_zero(visible);\n\
    \        if (p >= 0) {\n            repeated[p] |= seen[p] & visible;\n      \
    \      seen[p] |= visible;\n        }\n    }\n    return rank;\n}\n\n}  // namespace\
    \ vertex_ranking_detail\n\n// For independent path counting, start at c and only\
    \ enter vertices\n// with label[v] < label[c]. Compare with c throughout the traversal.\n\
    template <class T>\nstd::vector<int> subtree_xor_labels(const graph::Graph<T>&\
    \ g) {\n    vertex_ranking_detail::Forest forest(g);\n    return vertex_ranking_detail::xor_labels(forest.parent,\
    \ forest.sizes());\n}\n\n// Every connected set has a unique maximum rank. Removing\
    \ that vertex\n// recursively gives a logarithmic-height forest, without a balance\
    \ guarantee.\nstruct VertexRanking {\n    enum class Mode { SubtreeXor, MinimumHeight\
    \ };\n\n    std::vector<int> rank, parent, depth, order, roots;\n\n    VertexRanking()\
    \ = default;\n\n    template <class T>\n    explicit VertexRanking(const graph::Graph<T>&\
    \ g, Mode mode = Mode::SubtreeXor) {\n        build(g, mode);\n    }\n\n    //\
    \ Reuse a complete traversal, e.g. in an active vertex index.\n    template <class\
    \ T>\n    explicit VertexRanking(const Lca<T>& tree) {\n        assert(int(tree.order.size())\
    \ == tree.size());\n        build_xor(tree.parent, tree.order, tree.subtree_size);\n\
    \    }\n\n    template <class T>\n    void build(const graph::Graph<T>& g, Mode\
    \ mode = Mode::SubtreeXor) {\n        vertex_ranking_detail::Forest forest(g);\n\
    \        if (mode == Mode::MinimumHeight) {\n            rank = vertex_ranking_detail::minimum_ranks(forest);\n\
    \            link(forest.parent, forest.order);\n        } else {\n          \
    \  build_xor(forest.parent, forest.order, forest.sizes());\n        }\n    }\n\
    \n    int size() const { return int(rank.size()); }\n    bool empty() const {\
    \ return rank.empty(); }\n    int root() const { return roots.empty() ? -1 : roots.front();\
    \ }\n    int height() const { return _height; }\n\n   private:\n    int _height\
    \ = 0;\n\n    void build_xor(const std::vector<int>& p, const std::vector<int>&\
    \ traversal,\n                   const std::vector<int>& sizes) {\n        rank\
    \ = vertex_ranking_detail::xor_labels(p, sizes);\n        for (int& x : rank)\
    \ x = int(std::bit_width(unsigned(x))) - 1;\n        link(p, traversal);\n   \
    \ }\n\n    // Only the two endpoint-to-root chains change when an edge is added.\n\
    \    // Their ranks strictly increase, so recursion is logarithmic. Each\n   \
    \ // comparison consumes a level of the smaller component maximum.\n    int meld(int\
    \ u, int v) {\n        if (u < 0) return v;\n        if (v < 0) return u;\n  \
    \      if (rank[u] > rank[v]) std::swap(u, v);\n        assert(rank[u] < rank[v]);\n\
    \        parent[u] = meld(parent[u], v);\n        return u;\n    }\n\n    void\
    \ link(const std::vector<int>& p, const std::vector<int>& traversal) {\n     \
    \   parent.assign(size(), -1);\n        for (auto it = traversal.rbegin(); it\
    \ != traversal.rend(); ++it) {\n            int u = *it;\n            if (p[u]\
    \ >= 0) meld(p[u], u);\n        }\n        // Ranks can skip levels. Recover actual\
    \ depths in descending rank order.\n        constexpr int bits = std::numeric_limits<unsigned>::digits;\n\
    \        int offset[bits] = {};\n        for (int r : rank) ++offset[r];\n   \
    \     int start = 0;\n        for (int r = bits - 1; r >= 0; --r) {\n        \
    \    int count = offset[r];\n            offset[r] = start;\n            start\
    \ += count;\n        }\n        order.resize(size());\n        for (int v = 0;\
    \ v < size(); ++v) order[offset[rank[v]]++] = v;\n        depth.resize(size());\n\
    \        roots.clear();\n        _height = 0;\n        for (int v : order) {\n\
    \            if (parent[v] < 0) roots.push_back(v);\n            depth[v] = parent[v]\
    \ < 0 ? 0 : depth[parent[v]] + 1;\n            _height = std::max(_height, depth[v]\
    \ + 1);\n        }\n    }\n};\n\n}  // namespace m1une::tree\n\n\n#line 12 \"\
    graph/tree/range_contour_query.hpp\"\n\nnamespace m1une {\nnamespace tree {\n\n\
    namespace internal {\n\nstruct RangeContourPathEntry {\n    int center;\n    int\
    \ distance;\n    int subtree;\n};\n\nstruct RangeContourLayout {\n    int n =\
    \ 0;\n    std::vector<std::vector<RangeContourPathEntry>> path;\n    std::vector<int>\
    \ all_size;\n    std::vector<int> subtree_size;\n\n    template <class EdgeCost>\n\
    \    void build(const m1une::graph::Graph<EdgeCost>& graph) {\n        n = graph.size();\n\
    \        path.assign(n, {});\n        all_size.assign(n, 0);\n        subtree_size.assign(n,\
    \ 0);\n        if (n == 0) return;\n\n#ifndef NDEBUG\n        std::vector<int>\
    \ incidence(graph.edge_count(), 0);\n        for (int vertex = 0; vertex < n;\
    \ vertex++) {\n            for (const auto& edge : graph[vertex]) {\n        \
    \        if (!edge.alive) continue;\n                assert(0 <= edge.id && edge.id\
    \ < graph.edge_count());\n                incidence[edge.id]++;\n            }\n\
    \        }\n        int active_edges = 0;\n        for (int count : incidence)\
    \ {\n            if (count == 0) continue;\n            assert(count == 2);\n\
    \            active_edges++;\n        }\n        assert(active_edges == n - 1);\n\
    #endif\n\n        VertexRanking ranking(graph);\n        assert(ranking.roots.size()\
    \ == 1);\n        for (int v = 0; v < n; ++v) path[v].reserve(ranking.depth[v]\
    \ + 1);\n\n        // Visit smaller ranks first. At each vertex the previous entry\
    \ is\n        // the branch to exclude when aggregating through the new center.\n\
    \        struct Visit { int v, parent, distance; };\n        std::vector<Visit>\
    \ stack;\n        for (auto it = ranking.order.rbegin(); it != ranking.order.rend();\
    \ ++it) {\n            int center = *it;\n            stack.push_back({center,\
    \ -1, 0});\n            while (!stack.empty()) {\n                auto [v, parent,\
    \ d] = stack.back();\n                stack.pop_back();\n                int child\
    \ = path[v].empty() ? -1 : path[v].back().center;\n                path[v].push_back({center,\
    \ d, child});\n                all_size[center] = std::max(all_size[center], d\
    \ + 1);\n                if (child != -1) subtree_size[child] = std::max(subtree_size[child],\
    \ d + 1);\n                for (const auto& e : graph[v]) {\n                \
    \    if (!e.alive || e.to == parent || ranking.rank[e.to] >= ranking.rank[center])\
    \ continue;\n                    stack.push_back({e.to, v, d + 1});\n        \
    \        }\n            }\n        }\n    }\n};\n\ntemplate <m1une::monoid::IsCommutativeGroup\
    \ Group>\nclass RangeContourFenwick {\n   public:\n    using T = typename Group::value_type;\n\
    \n   private:\n    int _n = 0;\n    std::vector<T> _data;\n\n    T prefix_product(int\
    \ right) const {\n        T result = Group::id();\n        while (right > 0) {\n\
    \            result = Group::op(result, _data[right]);\n            right -= right\
    \ & -right;\n        }\n        return result;\n    }\n\n   public:\n    RangeContourFenwick()\
    \ : _data(1, Group::id()) {}\n\n    explicit RangeContourFenwick(int n)\n    \
    \    : _n(n), _data(n + 1, Group::id()) {\n        assert(0 <= n);\n    }\n\n\
    \    int size() const {\n        return _n;\n    }\n\n    // Accumulate raw buckets\
    \ before the linear Fenwick build.\n    void seed(int index, const T& value) {\n\
    \        _data[index + 1] = Group::op(_data[index + 1], value);\n    }\n\n   \
    \ void finish_build() {\n        for (int i = 1; i <= _n; ++i) {\n           \
    \ int j = i + (i & -i);\n            if (j <= _n) _data[j] = Group::op(_data[j],\
    \ _data[i]);\n        }\n    }\n\n    void apply(int index, const T& value) {\n\
    \        assert(0 <= index && index < _n);\n        for (index++; index <= _n;\
    \ index += index & -index) {\n            _data[index] = Group::op(_data[index],\
    \ value);\n        }\n    }\n\n    T product(int left, int right) const {\n  \
    \      left = std::max(left, 0);\n        right = std::min(right, _n);\n     \
    \   if (right <= left) return Group::id();\n        return Group::op(\n      \
    \      Group::inv(prefix_product(left)),\n            prefix_product(right)\n\
    \        );\n    }\n\n    void range_apply(int left, int right, const T& value)\
    \ {\n        left = std::max(left, 0);\n        right = std::min(right, _n);\n\
    \        if (right <= left) return;\n        apply(left, value);\n        if (right\
    \ < _n) apply(right, Group::inv(value));\n    }\n\n    T get(int index) const\
    \ {\n        assert(0 <= index && index < _n);\n        return prefix_product(index\
    \ + 1);\n    }\n};\n\n}  // namespace internal\n\ntemplate <m1une::monoid::IsCommutativeGroup\
    \ Group>\nclass VertexApplyRangeContourProduct {\n   public:\n    using T = typename\
    \ Group::value_type;\n\n   private:\n    internal::RangeContourLayout _layout;\n\
    \    std::vector<T> _value;\n    std::vector<internal::RangeContourFenwick<Group>>\
    \ _all;\n    std::vector<internal::RangeContourFenwick<Group>> _subtree;\n\n \
    \   void check_vertex(int vertex) const {\n        assert(0 <= vertex && vertex\
    \ < size());\n    }\n\n   public:\n    VertexApplyRangeContourProduct() = default;\n\
    \n    template <class EdgeCost>\n    explicit VertexApplyRangeContourProduct(\n\
    \        const m1une::graph::Graph<EdgeCost>& graph,\n        const std::vector<T>&\
    \ initial = {}\n    ) {\n        build(graph, initial);\n    }\n\n    template\
    \ <class EdgeCost>\n    void build(\n        const m1une::graph::Graph<EdgeCost>&\
    \ graph,\n        const std::vector<T>& initial = {}\n    ) {\n        assert(initial.empty()\
    \ || int(initial.size()) == graph.size());\n        _layout.build(graph);\n  \
    \      const int n = _layout.n;\n        _value = initial.empty() ? std::vector<T>(n,\
    \ Group::id()) : initial;\n        _all.assign(n, internal::RangeContourFenwick<Group>());\n\
    \        _subtree.assign(n, internal::RangeContourFenwick<Group>());\n       \
    \ for (int index = 0; index < n; index++) {\n            _all[index] =\n     \
    \           internal::RangeContourFenwick<Group>(_layout.all_size[index]);\n \
    \           _subtree[index] =\n                internal::RangeContourFenwick<Group>(\n\
    \                    _layout.subtree_size[index]\n                );\n       \
    \ }\n        if (!initial.empty()) {\n            for (int vertex = 0; vertex\
    \ < n; vertex++) {\n                for (const auto& entry : _layout.path[vertex])\
    \ {\n                    _all[entry.center].seed(entry.distance, initial[vertex]);\n\
    \                    if (entry.subtree != -1) {\n                        _subtree[entry.subtree].seed(entry.distance,\
    \ initial[vertex]);\n                    }\n                }\n            }\n\
    \            for (auto& bit : _all) bit.finish_build();\n            for (auto&\
    \ bit : _subtree) bit.finish_build();\n        }\n    }\n\n    int size() const\
    \ {\n        return _layout.n;\n    }\n\n    bool empty() const {\n        return\
    \ size() == 0;\n    }\n\n    T get(int vertex) const {\n        check_vertex(vertex);\n\
    \        return _value[vertex];\n    }\n\n    void apply(int vertex, const T&\
    \ value) {\n        check_vertex(vertex);\n        _value[vertex] = Group::op(_value[vertex],\
    \ value);\n        for (const auto& entry : _layout.path[vertex]) {\n        \
    \    _all[entry.center].apply(entry.distance, value);\n            if (entry.subtree\
    \ != -1) {\n                _subtree[entry.subtree].apply(entry.distance, value);\n\
    \            }\n        }\n    }\n\n    void set(int vertex, const T& value) {\n\
    \        check_vertex(vertex);\n        apply(vertex, Group::op(Group::inv(_value[vertex]),\
    \ value));\n    }\n\n    T prod(int vertex, int left_distance, int right_distance)\
    \ const {\n        check_vertex(vertex);\n        assert(0 <= left_distance &&\
    \ left_distance <= right_distance);\n        T result = Group::id();\n       \
    \ for (const auto& entry : _layout.path[vertex]) {\n            int left = left_distance\
    \ - entry.distance;\n            int right = right_distance - entry.distance;\n\
    \            result = Group::op(\n                result,\n                _all[entry.center].product(left,\
    \ right)\n            );\n            if (entry.subtree != -1) {\n           \
    \     result = Group::op(\n                    result,\n                    Group::inv(\n\
    \                        _subtree[entry.subtree].product(left, right)\n      \
    \              )\n                );\n            }\n        }\n        return\
    \ result;\n    }\n};\n\ntemplate <m1une::monoid::IsCommutativeGroup Group>\nclass\
    \ VertexGetRangeContourApply {\n   public:\n    using T = typename Group::value_type;\n\
    \n   private:\n    internal::RangeContourLayout _layout;\n    std::vector<T> _base;\n\
    \    std::vector<internal::RangeContourFenwick<Group>> _all;\n    std::vector<internal::RangeContourFenwick<Group>>\
    \ _subtree;\n\n    void check_vertex(int vertex) const {\n        assert(0 <=\
    \ vertex && vertex < size());\n    }\n\n   public:\n    VertexGetRangeContourApply()\
    \ = default;\n\n    template <class EdgeCost>\n    explicit VertexGetRangeContourApply(\n\
    \        const m1une::graph::Graph<EdgeCost>& graph,\n        const std::vector<T>&\
    \ initial = {}\n    ) {\n        build(graph, initial);\n    }\n\n    template\
    \ <class EdgeCost>\n    void build(\n        const m1une::graph::Graph<EdgeCost>&\
    \ graph,\n        const std::vector<T>& initial = {}\n    ) {\n        assert(initial.empty()\
    \ || int(initial.size()) == graph.size());\n        _layout.build(graph);\n  \
    \      const int n = _layout.n;\n        _base = initial.empty() ? std::vector<T>(n,\
    \ Group::id()) : initial;\n        _all.assign(n, internal::RangeContourFenwick<Group>());\n\
    \        _subtree.assign(n, internal::RangeContourFenwick<Group>());\n       \
    \ for (int index = 0; index < n; index++) {\n            _all[index] =\n     \
    \           internal::RangeContourFenwick<Group>(_layout.all_size[index]);\n \
    \           _subtree[index] =\n                internal::RangeContourFenwick<Group>(\n\
    \                    _layout.subtree_size[index]\n                );\n       \
    \ }\n    }\n\n    int size() const {\n        return _layout.n;\n    }\n\n   \
    \ bool empty() const {\n        return size() == 0;\n    }\n\n    T get(int vertex)\
    \ const {\n        check_vertex(vertex);\n        T result = _base[vertex];\n\
    \        for (const auto& entry : _layout.path[vertex]) {\n            result\
    \ = Group::op(\n                result,\n                _all[entry.center].get(entry.distance)\n\
    \            );\n            if (entry.subtree != -1) {\n                result\
    \ = Group::op(\n                    result,\n                    Group::inv(\n\
    \                        _subtree[entry.subtree].get(entry.distance)\n       \
    \             )\n                );\n            }\n        }\n        return\
    \ result;\n    }\n\n    void point_apply(int vertex, const T& value) {\n     \
    \   check_vertex(vertex);\n        _base[vertex] = Group::op(_base[vertex], value);\n\
    \    }\n\n    void set(int vertex, const T& value) {\n        check_vertex(vertex);\n\
    \        _base[vertex] = Group::op(\n            _base[vertex],\n            Group::op(Group::inv(get(vertex)),\
    \ value)\n        );\n    }\n\n    void apply(\n        int vertex,\n        int\
    \ left_distance,\n        int right_distance,\n        const T& value\n    ) {\n\
    \        check_vertex(vertex);\n        assert(0 <= left_distance && left_distance\
    \ <= right_distance);\n        for (const auto& entry : _layout.path[vertex])\
    \ {\n            int left = left_distance - entry.distance;\n            int right\
    \ = right_distance - entry.distance;\n            _all[entry.center].range_apply(left,\
    \ right, value);\n            if (entry.subtree != -1) {\n                _subtree[entry.subtree].range_apply(left,\
    \ right, value);\n            }\n        }\n    }\n};\n\ntemplate <class T>\n\
    class VertexAddRangeContourSum\n    : public VertexApplyRangeContourProduct<m1une::monoid::Add<T>>\
    \ {\n   private:\n    using Base = VertexApplyRangeContourProduct<m1une::monoid::Add<T>>;\n\
    \n   public:\n    using Base::Base;\n\n    void add(int vertex, const T& delta)\
    \ {\n        Base::apply(vertex, delta);\n    }\n\n    T sum(int vertex, int left_distance,\
    \ int right_distance) const {\n        return Base::prod(vertex, left_distance,\
    \ right_distance);\n    }\n};\n\ntemplate <class T>\nclass VertexGetRangeContourAdd\n\
    \    : public VertexGetRangeContourApply<m1une::monoid::Add<T>> {\n   private:\n\
    \    using Base = VertexGetRangeContourApply<m1une::monoid::Add<T>>;\n\n   public:\n\
    \    using Base::Base;\n\n    void add(int vertex, const T& delta) {\n       \
    \ Base::point_apply(vertex, delta);\n    }\n};\n\n}  // namespace tree\n}  //\
    \ namespace m1une\n\n\n"
  code: "#ifndef M1UNE_TREE_RANGE_CONTOUR_QUERY_HPP\n#define M1UNE_TREE_RANGE_CONTOUR_QUERY_HPP\
    \ 1\n\n#include <algorithm>\n#include <cassert>\n#include <vector>\n\n#include\
    \ \"../../monoid/add.hpp\"\n#include \"../../monoid/concept.hpp\"\n#include \"\
    ../graph.hpp\"\n#include \"vertex_ranking.hpp\"\n\nnamespace m1une {\nnamespace\
    \ tree {\n\nnamespace internal {\n\nstruct RangeContourPathEntry {\n    int center;\n\
    \    int distance;\n    int subtree;\n};\n\nstruct RangeContourLayout {\n    int\
    \ n = 0;\n    std::vector<std::vector<RangeContourPathEntry>> path;\n    std::vector<int>\
    \ all_size;\n    std::vector<int> subtree_size;\n\n    template <class EdgeCost>\n\
    \    void build(const m1une::graph::Graph<EdgeCost>& graph) {\n        n = graph.size();\n\
    \        path.assign(n, {});\n        all_size.assign(n, 0);\n        subtree_size.assign(n,\
    \ 0);\n        if (n == 0) return;\n\n#ifndef NDEBUG\n        std::vector<int>\
    \ incidence(graph.edge_count(), 0);\n        for (int vertex = 0; vertex < n;\
    \ vertex++) {\n            for (const auto& edge : graph[vertex]) {\n        \
    \        if (!edge.alive) continue;\n                assert(0 <= edge.id && edge.id\
    \ < graph.edge_count());\n                incidence[edge.id]++;\n            }\n\
    \        }\n        int active_edges = 0;\n        for (int count : incidence)\
    \ {\n            if (count == 0) continue;\n            assert(count == 2);\n\
    \            active_edges++;\n        }\n        assert(active_edges == n - 1);\n\
    #endif\n\n        VertexRanking ranking(graph);\n        assert(ranking.roots.size()\
    \ == 1);\n        for (int v = 0; v < n; ++v) path[v].reserve(ranking.depth[v]\
    \ + 1);\n\n        // Visit smaller ranks first. At each vertex the previous entry\
    \ is\n        // the branch to exclude when aggregating through the new center.\n\
    \        struct Visit { int v, parent, distance; };\n        std::vector<Visit>\
    \ stack;\n        for (auto it = ranking.order.rbegin(); it != ranking.order.rend();\
    \ ++it) {\n            int center = *it;\n            stack.push_back({center,\
    \ -1, 0});\n            while (!stack.empty()) {\n                auto [v, parent,\
    \ d] = stack.back();\n                stack.pop_back();\n                int child\
    \ = path[v].empty() ? -1 : path[v].back().center;\n                path[v].push_back({center,\
    \ d, child});\n                all_size[center] = std::max(all_size[center], d\
    \ + 1);\n                if (child != -1) subtree_size[child] = std::max(subtree_size[child],\
    \ d + 1);\n                for (const auto& e : graph[v]) {\n                \
    \    if (!e.alive || e.to == parent || ranking.rank[e.to] >= ranking.rank[center])\
    \ continue;\n                    stack.push_back({e.to, v, d + 1});\n        \
    \        }\n            }\n        }\n    }\n};\n\ntemplate <m1une::monoid::IsCommutativeGroup\
    \ Group>\nclass RangeContourFenwick {\n   public:\n    using T = typename Group::value_type;\n\
    \n   private:\n    int _n = 0;\n    std::vector<T> _data;\n\n    T prefix_product(int\
    \ right) const {\n        T result = Group::id();\n        while (right > 0) {\n\
    \            result = Group::op(result, _data[right]);\n            right -= right\
    \ & -right;\n        }\n        return result;\n    }\n\n   public:\n    RangeContourFenwick()\
    \ : _data(1, Group::id()) {}\n\n    explicit RangeContourFenwick(int n)\n    \
    \    : _n(n), _data(n + 1, Group::id()) {\n        assert(0 <= n);\n    }\n\n\
    \    int size() const {\n        return _n;\n    }\n\n    // Accumulate raw buckets\
    \ before the linear Fenwick build.\n    void seed(int index, const T& value) {\n\
    \        _data[index + 1] = Group::op(_data[index + 1], value);\n    }\n\n   \
    \ void finish_build() {\n        for (int i = 1; i <= _n; ++i) {\n           \
    \ int j = i + (i & -i);\n            if (j <= _n) _data[j] = Group::op(_data[j],\
    \ _data[i]);\n        }\n    }\n\n    void apply(int index, const T& value) {\n\
    \        assert(0 <= index && index < _n);\n        for (index++; index <= _n;\
    \ index += index & -index) {\n            _data[index] = Group::op(_data[index],\
    \ value);\n        }\n    }\n\n    T product(int left, int right) const {\n  \
    \      left = std::max(left, 0);\n        right = std::min(right, _n);\n     \
    \   if (right <= left) return Group::id();\n        return Group::op(\n      \
    \      Group::inv(prefix_product(left)),\n            prefix_product(right)\n\
    \        );\n    }\n\n    void range_apply(int left, int right, const T& value)\
    \ {\n        left = std::max(left, 0);\n        right = std::min(right, _n);\n\
    \        if (right <= left) return;\n        apply(left, value);\n        if (right\
    \ < _n) apply(right, Group::inv(value));\n    }\n\n    T get(int index) const\
    \ {\n        assert(0 <= index && index < _n);\n        return prefix_product(index\
    \ + 1);\n    }\n};\n\n}  // namespace internal\n\ntemplate <m1une::monoid::IsCommutativeGroup\
    \ Group>\nclass VertexApplyRangeContourProduct {\n   public:\n    using T = typename\
    \ Group::value_type;\n\n   private:\n    internal::RangeContourLayout _layout;\n\
    \    std::vector<T> _value;\n    std::vector<internal::RangeContourFenwick<Group>>\
    \ _all;\n    std::vector<internal::RangeContourFenwick<Group>> _subtree;\n\n \
    \   void check_vertex(int vertex) const {\n        assert(0 <= vertex && vertex\
    \ < size());\n    }\n\n   public:\n    VertexApplyRangeContourProduct() = default;\n\
    \n    template <class EdgeCost>\n    explicit VertexApplyRangeContourProduct(\n\
    \        const m1une::graph::Graph<EdgeCost>& graph,\n        const std::vector<T>&\
    \ initial = {}\n    ) {\n        build(graph, initial);\n    }\n\n    template\
    \ <class EdgeCost>\n    void build(\n        const m1une::graph::Graph<EdgeCost>&\
    \ graph,\n        const std::vector<T>& initial = {}\n    ) {\n        assert(initial.empty()\
    \ || int(initial.size()) == graph.size());\n        _layout.build(graph);\n  \
    \      const int n = _layout.n;\n        _value = initial.empty() ? std::vector<T>(n,\
    \ Group::id()) : initial;\n        _all.assign(n, internal::RangeContourFenwick<Group>());\n\
    \        _subtree.assign(n, internal::RangeContourFenwick<Group>());\n       \
    \ for (int index = 0; index < n; index++) {\n            _all[index] =\n     \
    \           internal::RangeContourFenwick<Group>(_layout.all_size[index]);\n \
    \           _subtree[index] =\n                internal::RangeContourFenwick<Group>(\n\
    \                    _layout.subtree_size[index]\n                );\n       \
    \ }\n        if (!initial.empty()) {\n            for (int vertex = 0; vertex\
    \ < n; vertex++) {\n                for (const auto& entry : _layout.path[vertex])\
    \ {\n                    _all[entry.center].seed(entry.distance, initial[vertex]);\n\
    \                    if (entry.subtree != -1) {\n                        _subtree[entry.subtree].seed(entry.distance,\
    \ initial[vertex]);\n                    }\n                }\n            }\n\
    \            for (auto& bit : _all) bit.finish_build();\n            for (auto&\
    \ bit : _subtree) bit.finish_build();\n        }\n    }\n\n    int size() const\
    \ {\n        return _layout.n;\n    }\n\n    bool empty() const {\n        return\
    \ size() == 0;\n    }\n\n    T get(int vertex) const {\n        check_vertex(vertex);\n\
    \        return _value[vertex];\n    }\n\n    void apply(int vertex, const T&\
    \ value) {\n        check_vertex(vertex);\n        _value[vertex] = Group::op(_value[vertex],\
    \ value);\n        for (const auto& entry : _layout.path[vertex]) {\n        \
    \    _all[entry.center].apply(entry.distance, value);\n            if (entry.subtree\
    \ != -1) {\n                _subtree[entry.subtree].apply(entry.distance, value);\n\
    \            }\n        }\n    }\n\n    void set(int vertex, const T& value) {\n\
    \        check_vertex(vertex);\n        apply(vertex, Group::op(Group::inv(_value[vertex]),\
    \ value));\n    }\n\n    T prod(int vertex, int left_distance, int right_distance)\
    \ const {\n        check_vertex(vertex);\n        assert(0 <= left_distance &&\
    \ left_distance <= right_distance);\n        T result = Group::id();\n       \
    \ for (const auto& entry : _layout.path[vertex]) {\n            int left = left_distance\
    \ - entry.distance;\n            int right = right_distance - entry.distance;\n\
    \            result = Group::op(\n                result,\n                _all[entry.center].product(left,\
    \ right)\n            );\n            if (entry.subtree != -1) {\n           \
    \     result = Group::op(\n                    result,\n                    Group::inv(\n\
    \                        _subtree[entry.subtree].product(left, right)\n      \
    \              )\n                );\n            }\n        }\n        return\
    \ result;\n    }\n};\n\ntemplate <m1une::monoid::IsCommutativeGroup Group>\nclass\
    \ VertexGetRangeContourApply {\n   public:\n    using T = typename Group::value_type;\n\
    \n   private:\n    internal::RangeContourLayout _layout;\n    std::vector<T> _base;\n\
    \    std::vector<internal::RangeContourFenwick<Group>> _all;\n    std::vector<internal::RangeContourFenwick<Group>>\
    \ _subtree;\n\n    void check_vertex(int vertex) const {\n        assert(0 <=\
    \ vertex && vertex < size());\n    }\n\n   public:\n    VertexGetRangeContourApply()\
    \ = default;\n\n    template <class EdgeCost>\n    explicit VertexGetRangeContourApply(\n\
    \        const m1une::graph::Graph<EdgeCost>& graph,\n        const std::vector<T>&\
    \ initial = {}\n    ) {\n        build(graph, initial);\n    }\n\n    template\
    \ <class EdgeCost>\n    void build(\n        const m1une::graph::Graph<EdgeCost>&\
    \ graph,\n        const std::vector<T>& initial = {}\n    ) {\n        assert(initial.empty()\
    \ || int(initial.size()) == graph.size());\n        _layout.build(graph);\n  \
    \      const int n = _layout.n;\n        _base = initial.empty() ? std::vector<T>(n,\
    \ Group::id()) : initial;\n        _all.assign(n, internal::RangeContourFenwick<Group>());\n\
    \        _subtree.assign(n, internal::RangeContourFenwick<Group>());\n       \
    \ for (int index = 0; index < n; index++) {\n            _all[index] =\n     \
    \           internal::RangeContourFenwick<Group>(_layout.all_size[index]);\n \
    \           _subtree[index] =\n                internal::RangeContourFenwick<Group>(\n\
    \                    _layout.subtree_size[index]\n                );\n       \
    \ }\n    }\n\n    int size() const {\n        return _layout.n;\n    }\n\n   \
    \ bool empty() const {\n        return size() == 0;\n    }\n\n    T get(int vertex)\
    \ const {\n        check_vertex(vertex);\n        T result = _base[vertex];\n\
    \        for (const auto& entry : _layout.path[vertex]) {\n            result\
    \ = Group::op(\n                result,\n                _all[entry.center].get(entry.distance)\n\
    \            );\n            if (entry.subtree != -1) {\n                result\
    \ = Group::op(\n                    result,\n                    Group::inv(\n\
    \                        _subtree[entry.subtree].get(entry.distance)\n       \
    \             )\n                );\n            }\n        }\n        return\
    \ result;\n    }\n\n    void point_apply(int vertex, const T& value) {\n     \
    \   check_vertex(vertex);\n        _base[vertex] = Group::op(_base[vertex], value);\n\
    \    }\n\n    void set(int vertex, const T& value) {\n        check_vertex(vertex);\n\
    \        _base[vertex] = Group::op(\n            _base[vertex],\n            Group::op(Group::inv(get(vertex)),\
    \ value)\n        );\n    }\n\n    void apply(\n        int vertex,\n        int\
    \ left_distance,\n        int right_distance,\n        const T& value\n    ) {\n\
    \        check_vertex(vertex);\n        assert(0 <= left_distance && left_distance\
    \ <= right_distance);\n        for (const auto& entry : _layout.path[vertex])\
    \ {\n            int left = left_distance - entry.distance;\n            int right\
    \ = right_distance - entry.distance;\n            _all[entry.center].range_apply(left,\
    \ right, value);\n            if (entry.subtree != -1) {\n                _subtree[entry.subtree].range_apply(left,\
    \ right, value);\n            }\n        }\n    }\n};\n\ntemplate <class T>\n\
    class VertexAddRangeContourSum\n    : public VertexApplyRangeContourProduct<m1une::monoid::Add<T>>\
    \ {\n   private:\n    using Base = VertexApplyRangeContourProduct<m1une::monoid::Add<T>>;\n\
    \n   public:\n    using Base::Base;\n\n    void add(int vertex, const T& delta)\
    \ {\n        Base::apply(vertex, delta);\n    }\n\n    T sum(int vertex, int left_distance,\
    \ int right_distance) const {\n        return Base::prod(vertex, left_distance,\
    \ right_distance);\n    }\n};\n\ntemplate <class T>\nclass VertexGetRangeContourAdd\n\
    \    : public VertexGetRangeContourApply<m1une::monoid::Add<T>> {\n   private:\n\
    \    using Base = VertexGetRangeContourApply<m1une::monoid::Add<T>>;\n\n   public:\n\
    \    using Base::Base;\n\n    void add(int vertex, const T& delta) {\n       \
    \ Base::point_apply(vertex, delta);\n    }\n};\n\n}  // namespace tree\n}  //\
    \ namespace m1une\n\n#endif  // M1UNE_TREE_RANGE_CONTOUR_QUERY_HPP\n"
  dependsOn:
  - monoid/add.hpp
  - monoid/concept.hpp
  - graph/graph.hpp
  - graph/tree/vertex_ranking.hpp
  isVerificationFile: false
  path: graph/tree/range_contour_query.hpp
  requiredBy:
  - graph/tree/all.hpp
  - graph/all.hpp
  timestamp: '2026-12-30 19:10:54+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/tree/tree_algorithms.test.cpp
  - verify/graph/tree/vertex_get_range_contour_add_on_tree.test.cpp
  - verify/graph/tree/vertex_add_range_contour_sum_on_tree.test.cpp
  - verify/graph/graph_algorithms.test.cpp
documentation_of: graph/tree/range_contour_query.hpp
layout: document
title: Range Contour Query on Tree
---

## Overview

This header supports commutative-group operations selected by an unweighted
distance interval from a vertex. Its generic interfaces are:

* `VertexApplyRangeContourProduct<Group>` applies a group element at one vertex
  and returns the group product over vertices at distances in `[left, right)`.
* `VertexGetRangeContourApply<Group>` applies a group element to every vertex at
  distances in `[left, right)` and retrieves one vertex value.

The additive convenience wrappers preserve the familiar problem-specific API:

* `VertexAddRangeContourSum<T>` supports vertex additions and sums over all
  vertices at distances in `[left, right)`.
* `VertexGetRangeContourAdd<T>` adds to all vertices at distances in
  `[left, right)` and retrieves one vertex value.

Both structures use [vertex ranking](https://m1une.github.io/m1une_library/graph/tree/vertex_ranking.hpp),
inclusion-exclusion, and Fenwick trees. Traversing each separator's component
records distances to all its descendants. The point-update structure groups
initial values by distance and builds each Fenwick tree in linear time.

The input must be a connected undirected tree built with `add_edge`.
Edge costs are ignored; distance means the number of edges. Inactive edges are
ignored when validating and building the tree.

## Requirements

`Group` must satisfy `m1une::monoid::IsCommutativeGroup`:

* `using value_type = T;`
* `static T id();`
* `static T op(const T&, const T&);`
* `static T inv(const T&);`

The operation must be associative and commutative, `id()` must be its identity,
and `inv(x)` must return the group inverse. `m1une::monoid::Add<T>` and
`m1une::monoid::Xor<T>` are ready-made policies. Non-invertible operations such
as minimum, maximum, GCD, AND, and OR are not supported because
inclusion-exclusion requires inverses.

## Interface

```cpp
template <m1une::monoid::IsCommutativeGroup Group>
class VertexApplyRangeContourProduct {
public:
    using T = typename Group::value_type;

    VertexApplyRangeContourProduct();

    template <class EdgeCost>
    explicit VertexApplyRangeContourProduct(
        const Graph<EdgeCost>& graph,
        const std::vector<T>& initial = {}
    );

    template <class EdgeCost>
    void build(
        const Graph<EdgeCost>& graph,
        const std::vector<T>& initial = {}
    );

    int size() const;
    bool empty() const;
    T get(int vertex) const;
    void apply(int vertex, const T& value);
    void set(int vertex, const T& value);
    T prod(int vertex, int left_distance, int right_distance) const;
};

template <m1une::monoid::IsCommutativeGroup Group>
class VertexGetRangeContourApply {
public:
    using T = typename Group::value_type;

    VertexGetRangeContourApply();

    template <class EdgeCost>
    explicit VertexGetRangeContourApply(
        const Graph<EdgeCost>& graph,
        const std::vector<T>& initial = {}
    );

    template <class EdgeCost>
    void build(
        const Graph<EdgeCost>& graph,
        const std::vector<T>& initial = {}
    );

    int size() const;
    bool empty() const;
    T get(int vertex) const;
    void point_apply(int vertex, const T& value);
    void set(int vertex, const T& value);
    void apply(
        int vertex,
        int left_distance,
        int right_distance,
        const T& value
    );
};

template <class T>
class VertexAddRangeContourSum;

template <class T>
class VertexGetRangeContourAdd;
```

`VertexAddRangeContourSum<T>` is the additive wrapper around
`VertexApplyRangeContourProduct<m1une::monoid::Add<T>>`. It adds `add` and `sum`
as names for `apply` and `prod`. `VertexGetRangeContourAdd<T>` wraps
`VertexGetRangeContourApply<m1une::monoid::Add<T>>` and adds the point method
`add` as a name for `point_apply`.

An omitted `initial` vector initializes every value to `Group::id()`. An explicitly
provided vector must have one value per vertex. Empty trees are supported.
Distance bounds must satisfy `0 <= left_distance <= right_distance`; bounds
beyond the tree diameter are allowed and are clipped naturally.

## Operations

| Method | Description | Complexity |
| --- | --- | --- |
| `VertexApplyRangeContourProduct()` / `VertexGetRangeContourApply()` | Constructs an empty generic object. | $O(1)$ |
| `template <class EdgeCost> explicit VertexApplyRangeContourProduct(const Graph<EdgeCost>& graph, const std::vector<T>& initial = {})` | Builds the point-apply/range-product structure. | $O(N\log N)$ |
| `template <class EdgeCost> explicit VertexGetRangeContourApply(const Graph<EdgeCost>& graph, const std::vector<T>& initial = {})` | Builds the range-apply/point-get structure. | $O(N\log N)$ |
| `template <class EdgeCost> void build(const Graph<EdgeCost>& graph, const std::vector<T>& initial = {})` | Replaces the current tree and values in either class. | $O(N\log N)$ |
| `int size() const` | Returns the number of vertices. | $O(1)$ |
| `bool empty() const` | Returns whether the structure has no vertices. | $O(1)$ |
| `T VertexApplyRangeContourProduct::get(int vertex) const` | Returns the current vertex value. | $O(1)$ |
| `void VertexApplyRangeContourProduct::apply(int vertex, const T& value)` | Combines one vertex with `value`. | $O(\log^2 N)$ |
| `void VertexApplyRangeContourProduct::set(int vertex, const T& value)` | Replaces one vertex value. | $O(\log^2 N)$ |
| `T VertexApplyRangeContourProduct::prod(int vertex, int left_distance, int right_distance) const` | Returns the group product at distances in `[left_distance, right_distance)`. | $O(\log^2 N)$ |
| `T VertexGetRangeContourApply::get(int vertex) const` | Returns one current vertex value. | $O(\log^2 N)$ |
| `void VertexGetRangeContourApply::point_apply(int vertex, const T& value)` | Combines one vertex with `value`. | $O(1)$ |
| `void VertexGetRangeContourApply::set(int vertex, const T& value)` | Replaces one current vertex value. | $O(\log^2 N)$ |
| `void VertexGetRangeContourApply::apply(int vertex, int left_distance, int right_distance, const T& value)` | Combines every value at distances in `[left_distance, right_distance)` with `value`. | $O(\log^2 N)$ |
| `void VertexAddRangeContourSum::add(int vertex, const T& delta)` | Additive alias of point `apply`. | $O(\log^2 N)$ |
| `T VertexAddRangeContourSum::sum(int vertex, int left_distance, int right_distance) const` | Additive alias of `prod`. | $O(\log^2 N)$ |
| `void VertexGetRangeContourAdd::add(int vertex, const T& delta)` | Additive alias of `point_apply`. | $O(1)$ |

Both structures use $O(N\log N)$ memory. Build times assume $O(N)$ stored
edges. With $M$ stored edges including disabled ones, building takes
$O((N+M)\log(N+1))$ time. Queries leave the stored values unchanged.

## Example

<!-- verify-run -->
```cpp
#include "graph/graph.hpp"
#include "graph/tree/range_contour_query.hpp"
#include "monoid/xor.hpp"

#include <cassert>
#include <vector>

int main() {
    m1une::graph::Graph<> graph(4);
    graph.add_edge(0, 1);
    graph.add_edge(1, 2);
    graph.add_edge(1, 3);

    std::vector<long long> values = {1, 2, 3, 4};
    m1une::tree::VertexAddRangeContourSum<long long> sums(graph, values);
    assert(sums.sum(0, 1, 3) == 9);
    sums.add(2, 5);
    assert(sums.sum(0, 2, 3) == 12);

    m1une::tree::VertexGetRangeContourAdd<long long> additions(graph, values);
    additions.apply(0, 1, 3, 10);
    assert(additions.get(0) == 1);
    assert(additions.get(3) == 14);

    using Xor = m1une::monoid::Xor<unsigned>;
    m1une::tree::VertexApplyRangeContourProduct<Xor> xor_query(
        graph,
        std::vector<unsigned>{1, 2, 4, 8}
    );
    assert(xor_query.prod(0, 1, 3) == (2U ^ 4U ^ 8U));
}
```
