---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: graph/graph.hpp
    title: Graph
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: graph/all.hpp
    title: Graph All
  - icon: ':heavy_check_mark:'
    path: graph/tree/active_vertices.hpp
    title: Active Vertices on a Tree
  - icon: ':heavy_check_mark:'
    path: graph/tree/all.hpp
    title: Tree All
  - icon: ':heavy_check_mark:'
    path: graph/tree/distance_frequency.hpp
    title: Tree Distance Frequency
  - icon: ':heavy_check_mark:'
    path: graph/tree/range_contour_query.hpp
    title: Range Contour Query on Tree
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
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/vertex_add_range_contour_sum_on_tree.test.cpp
    title: verify/graph/tree/vertex_add_range_contour_sum_on_tree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/vertex_get_range_contour_add_on_tree.test.cpp
    title: verify/graph/tree/vertex_get_range_contour_add_on_tree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/vertex_ranking.test.cpp
    title: verify/graph/tree/vertex_ranking.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"graph/tree/vertex_ranking.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <bit>\n#include <cassert>\n#include <limits>\n#include <utility>\n#include\
    \ <vector>\n\n#line 1 \"graph/graph.hpp\"\n\n\n\n#line 5 \"graph/graph.hpp\"\n\
    #include <array>\n#line 10 \"graph/graph.hpp\"\n\nnamespace m1une {\nnamespace\
    \ graph {\n\ntemplate <class T = int>\nstruct Edge {\n    using cost_type = T;\n\
    \n    int from;\n    int to;\n    T cost;\n    int id;\n    bool alive;\n\n  \
    \  Edge() : from(-1), to(-1), cost(T()), id(-1), alive(true) {}\n    Edge(int\
    \ from_, int to_, T cost_ = T(1), int id_ = -1, bool alive_ = true)\n        :\
    \ from(from_), to(to_), cost(cost_), id(id_), alive(alive_) {}\n\n    int other(int\
    \ v) const {\n        assert(v == from || v == to);\n        return from ^ to\
    \ ^ v;\n    }\n};\n\ntemplate <class T = int>\nstruct Graph {\n    using edge_type\
    \ = Edge<T>;\n    using cost_type = T;\n\n   private:\n    struct EdgePositions\
    \ {\n        std::array<std::pair<int, int>, 2> value{};\n        int size = 0;\n\
    \n        void push_back(std::pair<int, int> position) {\n            assert(size\
    \ < 2);\n            value[size++] = position;\n        }\n    };\n\n    int _n;\n\
    \    int _edge_count;\n    std::vector<std::vector<edge_type>> _g;\n    std::vector<EdgePositions>\
    \ _edge_positions;\n\n   public:\n    Graph() : _n(0), _edge_count(0) {}\n   \
    \ explicit Graph(int n) : _n(n), _edge_count(0), _g(n) {\n        assert(0 <=\
    \ n);\n    }\n\n    int size() const {\n        return _n;\n    }\n\n    bool\
    \ empty() const {\n        return _n == 0;\n    }\n\n    int edge_count() const\
    \ {\n        return _edge_count;\n    }\n\n    int add_vertex() {\n        _g.emplace_back();\n\
    \        return _n++;\n    }\n\n    int add_directed_edge(int from, int to, T\
    \ cost = T(1)) {\n        assert(0 <= from && from < _n);\n        assert(0 <=\
    \ to && to < _n);\n        assert(_edge_count < std::numeric_limits<int>::max());\n\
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
    \ namespace graph\n}  // namespace m1une\n\n\n#line 12 \"graph/tree/vertex_ranking.hpp\"\
    \n\nnamespace m1une::tree {\n\ntemplate <class T> struct Lca;\n\nnamespace vertex_ranking_detail\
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
    \ + 1);\n        }\n    }\n};\n\n}  // namespace m1une::tree\n\n\n"
  code: "#ifndef M1UNE_TREE_VERTEX_RANKING_HPP\n#define M1UNE_TREE_VERTEX_RANKING_HPP\
    \ 1\n\n#include <algorithm>\n#include <bit>\n#include <cassert>\n#include <limits>\n\
    #include <utility>\n#include <vector>\n\n#include \"../graph.hpp\"\n\nnamespace\
    \ m1une::tree {\n\ntemplate <class T> struct Lca;\n\nnamespace vertex_ranking_detail\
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
    \ + 1);\n        }\n    }\n};\n\n}  // namespace m1une::tree\n\n#endif  // M1UNE_TREE_VERTEX_RANKING_HPP\n"
  dependsOn:
  - graph/graph.hpp
  isVerificationFile: false
  path: graph/tree/vertex_ranking.hpp
  requiredBy:
  - graph/tree/all.hpp
  - graph/tree/active_vertices.hpp
  - graph/tree/distance_frequency.hpp
  - graph/tree/range_contour_query.hpp
  - graph/all.hpp
  timestamp: '2026-12-30 19:10:54+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/tree/vertex_ranking.test.cpp
  - verify/graph/tree/tree_algorithms.test.cpp
  - verify/graph/tree/vertex_get_range_contour_add_on_tree.test.cpp
  - verify/graph/tree/distance_frequency.test.cpp
  - verify/graph/tree/vertex_add_range_contour_sum_on_tree.test.cpp
  - verify/graph/tree/active_vertices.test.cpp
  - verify/graph/graph_algorithms.test.cpp
documentation_of: graph/tree/vertex_ranking.hpp
layout: document
title: Vertex Ranking and Linear-Time Tree Decomposition
---

## Overview

`m1une::tree::VertexRanking` assigns each vertex an integer rank. Every
nonempty connected set has exactly one vertex of maximum rank. Choose that
vertex as the root, remove it, and recursively attach the remaining components.
The resulting decomposition has at most $\lfloor\log_2 N\rfloor+1$ levels for
$N>0$. The LCA of two vertices in this decomposition is the unique maximum
on their original path.

* Use `subtree_xor_labels(g)` alone to count paths independently at each center.
* Use `VertexRanking(g)` for parent chains, for example in
  [active vertex queries](https://m1une.github.io/m1une_library/graph/tree/active_vertices.hpp).
* Use `VertexRanking(g, VertexRanking::Mode::MinimumHeight)` to minimize the
  number of levels over all recursive choices of a single vertex to remove.
* Use [CentroidDecomposition](https://m1une.github.io/m1une_library/graph/tree/centroid_decomposition.hpp)
  when every remaining piece must have at most half the current size. Either
  ranking mode can leave a larger piece.

## Methods

Supply an undirected forest built with `add_edge`. Edge costs and disabled
edges are ignored. The input traversal starts at the smallest vertex of each
component. Let $N$ be the vertex count and $M$ the number of stored edges,
including disabled edges. Construction uses $O(N)$ working space.

| Function in `m1une::tree` | Behavior | Time |
| --- | --- | --- |
| `template <class T> std::vector<int> subtree_xor_labels(const graph::Graph<T>& g)` | Return the positive XOR labels in vertex order. | $O(N+M)$ |

| Method | Behavior | Time |
| --- | --- | --- |
| `VertexRanking()` | Start with an empty forest. | $O(1)$ |
| `template <class T> explicit VertexRanking(const graph::Graph<T>& g, Mode mode = Mode::SubtreeXor)` | Build the ranks and decomposition. | $O(N+M)$ |
| `template <class T> explicit VertexRanking(const Lca<T>& tree)` | Reuse a complete [Lca](https://m1une.github.io/m1une_library/graph/tree/lca.hpp) traversal and its root for XOR ranking. | $O(N)$ |
| `template <class T> void build(const graph::Graph<T>& g, Mode mode = Mode::SubtreeXor)` | Replace the ranks and decomposition. | $O(N+M)$ |
| `int size() const` | Number of vertices. | $O(1)$ |
| `bool empty() const` | Whether the forest is empty. | $O(1)$ |
| `int root() const` | First decomposition root, or `-1` if empty. | $O(1)$ |
| `int height() const` | Maximum number of vertices on a decomposition root path, or zero if empty. | $O(1)$ |

The public arrays have type `std::vector<int>`. Treat them as read-only.

| Member | Meaning |
| --- | --- |
| `rank[v]` | Zero-based rank. It increases strictly toward a decomposition root and can skip levels. |
| `parent[v]` | Decomposition parent, or `-1` for a root. |
| `depth[v]` | Number of decomposition edges to the root. |
| `order` | Vertices in nonincreasing rank, with parents before children. Subtrees can be interleaved. |
| `roots` | One root per component, in the order they appear in `order`. |

## Example

For a center `c`, traverse the original tree while skipping the previous vertex
and only entering vertices with `rank[v] < rank[c]`. Compare with the **same
center** at every step. Each vertex is visited once per decomposition ancestor,
including itself. For path counting, combine endpoints in different branches
or pair one endpoint with `c`. This assigns each path to its unique maximum.
The raw XOR labels work with the same comparison.

<!-- verify-run -->
```cpp
#include "graph/tree/vertex_ranking.hpp"
#include <cassert>

int main() {
    using m1une::tree::VertexRanking;
    m1une::graph::Graph<> g(8);
    for (int v = 1; v < 8; ++v) g.add_edge(v - 1, v);

    VertexRanking d(g);
    assert(d.root() == 0 && d.parent[4] == 0);
    int levels = 0;
    for (int c = 7; c != -1; c = d.parent[c]) ++levels;
    assert(levels == d.depth[7] + 1);

    d.build(g, VertexRanking::Mode::MinimumHeight);
    assert(d.height() == 4);
}
```

## Construction

For subtree sizes $s_v$, the XOR label is
$a_v=s_v\oplus\bigoplus_{u\text{ child of }v}s_u$. The rank is the highest
set bit of $a_v$. On the example path the labels are `15, 1, 3, 1, 7, 1, 3, 1`.
The [original derivation](https://www.luogu.com.cn/article/2mnmg3kj) and
[5ab's discussion](https://qoj.ac/blog/5ab/blog/9431) explain the carry
argument for uniqueness.

The minimum-height mode implements [Schäffer's vertex ranking algorithm](https://www.sciencedirect.com/science/article/pii/0020019089901610).
A child reports the ranks visible on paths from above, stopping visibility of
a rank at any higher vertex. Pick the smallest unused rank strictly above
every rank reported by two or more children. Hide smaller ranks and report
the chosen rank along with the remaining higher ranks. One bit mask holds
each set.

To build parents, add original edges bottom up. Each edge merges the two
endpoint-to-root chains in increasing rank order. A merge costs at most a
constant times one plus the smaller of the two maximum ranks. This is the
drop in the sum of `1 + maximum rank` over current components, so total work
is bounded by the sum of `1 + rank[v]` over vertices. This sum is linear.
For XOR ranking, at most $\lfloor N/2^i\rfloor$ vertices have rank $i$.
For minimum-height ranking, give each visible bit $i$ weight $i+2$. Creating
a rank $h\ge 2$ consumes two copies of rank $h-1$ or at least one copy of
each of $h-1$ and $h-2$, decreasing total weight by at least $h-1$.
Smaller ranks increase it by at most two per vertex. Only the chain merge
recurses, with $O(\log(N+1))$ stack depth.
