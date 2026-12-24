---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: graph/graph.hpp
    title: Graph
  - icon: ':heavy_check_mark:'
    path: graph/tree/centroid_decomposition.hpp
    title: Centroid Decomposition
  - icon: ':heavy_check_mark:'
    path: graph/tree/detail/level_ancestor.hpp
    title: graph/tree/detail/level_ancestor.hpp
  - icon: ':heavy_check_mark:'
    path: graph/tree/detail/path_sum.hpp
    title: graph/tree/detail/path_sum.hpp
  - icon: ':heavy_check_mark:'
    path: graph/tree/range_contour_query.hpp
    title: Range Contour Query on Tree
  - icon: ':heavy_check_mark:'
    path: graph/tree/rooted_tree.hpp
    title: Rooted Tree
  - icon: ':heavy_check_mark:'
    path: monoid/add.hpp
    title: Add Monoid
  - icon: ':heavy_check_mark:'
    path: monoid/concept.hpp
    title: Monoid Concept
  - icon: ':heavy_check_mark:'
    path: monoid/xor.hpp
    title: Bitwise XOR Monoid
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
    PROBLEM: https://judge.yosupo.jp/problem/vertex_get_range_contour_add_on_tree
    links:
    - https://judge.yosupo.jp/problem/vertex_get_range_contour_add_on_tree
  bundledCode: "#line 1 \"verify/graph/tree/vertex_get_range_contour_add_on_tree.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/vertex_get_range_contour_add_on_tree\"\
    \n\n#line 1 \"graph/tree/range_contour_query.hpp\"\n\n\n\n#include <algorithm>\n\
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
    \ namespace graph\n}  // namespace m1une\n\n\n#line 1 \"graph/tree/centroid_decomposition.hpp\"\
    \n\n\n\n#line 6 \"graph/tree/centroid_decomposition.hpp\"\n\n#line 8 \"graph/tree/centroid_decomposition.hpp\"\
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
    \ tree\n}  // namespace m1une\n\n\n#line 1 \"graph/tree/rooted_tree.hpp\"\n\n\n\
    \n#line 7 \"graph/tree/rooted_tree.hpp\"\n\n#line 1 \"graph/tree/detail/level_ancestor.hpp\"\
    \n\n\n\n#include <bit>\n#line 6 \"graph/tree/detail/level_ancestor.hpp\"\n\nnamespace\
    \ m1une::tree::internal {\n\n// A longest-child decomposition with each chain\
    \ extended upward by its\n// own length. Roots have depth zero, even when their\
    \ parent is on a cycle.\nclass AncestorLadders {\n    std::vector<int> position,\
    \ ladder;\n\n   public:\n    // Parents precede their children in order.\n   \
    \ void build(const std::vector<int>& order, const std::vector<int>& parent,\n\
    \               const std::vector<int>& depth) {\n        position.assign(parent.size(),\
    \ 0);\n        ladder.clear();\n        ladder.reserve(2 * order.size());\n  \
    \      std::vector<int> child(parent.size(), -1);\n        // Reuse position for\
    \ the height until all longest children are known.\n        for (auto it = order.rbegin();\
    \ it != order.rend(); ++it) {\n            int v = *it;\n            if (depth[v]\
    \ == 0) continue;\n            int p = parent[v];\n            if (position[p]\
    \ <= position[v]) {\n                position[p] = position[v] + 1;\n        \
    \        child[p] = v;\n            }\n        }\n        for (int leaf : order)\
    \ {\n            if (child[leaf] != -1) continue;\n            int v = leaf;\n\
    \            while (true) {\n                position[v] = int(ladder.size());\n\
    \                ladder.push_back(v);\n                if (!depth[v] || child[parent[v]]\
    \ != v) break;\n                v = parent[v];\n            }\n            int\
    \ length = depth[leaf] - depth[v] + 1;\n            while (length-- && depth[v])\
    \ {\n                v = parent[v];\n                ladder.push_back(v);\n  \
    \          }\n        }\n    }\n\n    // Requires 0 <= k <= depth[v]. The first\
    \ jump lands at a vertex\n    // of height >= 2^bit, so its ladder covers the\
    \ whole remainder.\n    int ancestor(const std::vector<std::vector<int>>& up,\
    \ int v, int k) const {\n        if (!k) return v;\n        int bit = std::bit_width(unsigned(k))\
    \ - 1;\n        int u = up[bit][v];\n        return ladder[position[u] + (k -\
    \ (1 << bit))];\n    }\n};\n\n}  // namespace m1une::tree::internal\n\n\n#line\
    \ 1 \"graph/tree/detail/path_sum.hpp\"\n\n\n\n#line 6 \"graph/tree/detail/path_sum.hpp\"\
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
    \    }\n}\n\n}  // namespace m1une::tree::internal\n\n\n#line 11 \"graph/tree/rooted_tree.hpp\"\
    \n\nnamespace m1une {\nnamespace tree {\n\ntemplate <class T = int>\nstruct RootedTree\
    \ {\n    using cost_type = T;\n    using edge_type = m1une::graph::Edge<T>;\n\n\
    \    int root;\n    std::vector<int> parent;\n    std::vector<int> parent_edge;\n\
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
    \    }\n};\n\n}  // namespace tree\n}  // namespace m1une\n\n\n#line 13 \"graph/tree/range_contour_query.hpp\"\
    \n\nnamespace m1une {\nnamespace tree {\n\nnamespace internal {\n\nstruct RangeContourPathEntry\
    \ {\n    int centroid;\n    int distance;\n    int subtree;\n};\n\nstruct RangeContourLayout\
    \ {\n    int n = 0;\n    std::vector<std::vector<RangeContourPathEntry>> path;\n\
    \    std::vector<int> all_size;\n    std::vector<int> subtree_size;\n\n    template\
    \ <class EdgeCost>\n    void build(const m1une::graph::Graph<EdgeCost>& graph)\
    \ {\n        n = graph.size();\n        path.assign(n, {});\n        all_size.assign(n,\
    \ 0);\n        subtree_size.assign(n, 0);\n        if (n == 0) return;\n\n#ifndef\
    \ NDEBUG\n        std::vector<int> incidence(graph.edge_count(), 0);\n       \
    \ for (int vertex = 0; vertex < n; vertex++) {\n            for (const auto& edge\
    \ : graph[vertex]) {\n                if (!edge.alive) continue;\n           \
    \     assert(0 <= edge.id && edge.id < graph.edge_count());\n                incidence[edge.id]++;\n\
    \            }\n        }\n        int active_edges = 0;\n        for (int count\
    \ : incidence) {\n            if (count == 0) continue;\n            assert(count\
    \ == 2);\n            active_edges++;\n        }\n        assert(active_edges\
    \ == n - 1);\n#endif\n\n        RootedTree<EdgeCost> rooted(graph, 0);\n     \
    \   assert(int(rooted.order.size()) == n);\n        CentroidDecomposition<EdgeCost>\
    \ decomposition(graph);\n\n        for (int vertex = 0; vertex < n; vertex++)\
    \ {\n            int previous = -1;\n            for (\n                int centroid\
    \ = vertex;\n                centroid != -1;\n                centroid = decomposition.parent[centroid]\n\
    \            ) {\n                int distance = rooted.dist_edges(vertex, centroid);\n\
    \                path[vertex].push_back(\n                    RangeContourPathEntry{centroid,\
    \ distance, previous}\n                );\n                all_size[centroid]\
    \ = std::max(\n                    all_size[centroid],\n                    distance\
    \ + 1\n                );\n                if (previous != -1) {\n           \
    \         subtree_size[previous] = std::max(\n                        subtree_size[previous],\n\
    \                        distance + 1\n                    );\n              \
    \  }\n                previous = centroid;\n            }\n        }\n    }\n\
    };\n\ntemplate <m1une::monoid::IsCommutativeGroup Group>\nclass RangeContourFenwick\
    \ {\n   public:\n    using T = typename Group::value_type;\n\n   private:\n  \
    \  int _n = 0;\n    std::vector<T> _data;\n\n    T prefix_product(int right) const\
    \ {\n        T result = Group::id();\n        while (right > 0) {\n          \
    \  result = Group::op(result, _data[right]);\n            right -= right & -right;\n\
    \        }\n        return result;\n    }\n\n   public:\n    RangeContourFenwick()\
    \ : _data(1, Group::id()) {}\n\n    explicit RangeContourFenwick(int n)\n    \
    \    : _n(n), _data(n + 1, Group::id()) {\n        assert(0 <= n);\n    }\n\n\
    \    int size() const {\n        return _n;\n    }\n\n    void apply(int index,\
    \ const T& value) {\n        assert(0 <= index && index < _n);\n        for (index++;\
    \ index <= _n; index += index & -index) {\n            _data[index] = Group::op(_data[index],\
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
    \      const int n = _layout.n;\n        _value.assign(n, Group::id());\n    \
    \    _all.assign(n, internal::RangeContourFenwick<Group>());\n        _subtree.assign(n,\
    \ internal::RangeContourFenwick<Group>());\n        for (int index = 0; index\
    \ < n; index++) {\n            _all[index] =\n                internal::RangeContourFenwick<Group>(_layout.all_size[index]);\n\
    \            _subtree[index] =\n                internal::RangeContourFenwick<Group>(\n\
    \                    _layout.subtree_size[index]\n                );\n       \
    \ }\n        if (!initial.empty()) {\n            for (int vertex = 0; vertex\
    \ < n; vertex++) {\n                apply(vertex, initial[vertex]);\n        \
    \    }\n        }\n    }\n\n    int size() const {\n        return _layout.n;\n\
    \    }\n\n    bool empty() const {\n        return size() == 0;\n    }\n\n   \
    \ T get(int vertex) const {\n        check_vertex(vertex);\n        return _value[vertex];\n\
    \    }\n\n    void apply(int vertex, const T& value) {\n        check_vertex(vertex);\n\
    \        _value[vertex] = Group::op(_value[vertex], value);\n        for (const\
    \ auto& entry : _layout.path[vertex]) {\n            _all[entry.centroid].apply(entry.distance,\
    \ value);\n            if (entry.subtree != -1) {\n                _subtree[entry.subtree].apply(entry.distance,\
    \ value);\n            }\n        }\n    }\n\n    void set(int vertex, const T&\
    \ value) {\n        check_vertex(vertex);\n        apply(vertex, Group::op(Group::inv(_value[vertex]),\
    \ value));\n    }\n\n    T prod(int vertex, int left_distance, int right_distance)\
    \ const {\n        check_vertex(vertex);\n        assert(0 <= left_distance &&\
    \ left_distance <= right_distance);\n        T result = Group::id();\n       \
    \ for (const auto& entry : _layout.path[vertex]) {\n            int left = left_distance\
    \ - entry.distance;\n            int right = right_distance - entry.distance;\n\
    \            result = Group::op(\n                result,\n                _all[entry.centroid].product(left,\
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
    \ = Group::op(\n                result,\n                _all[entry.centroid].get(entry.distance)\n\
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
    \ = right_distance - entry.distance;\n            _all[entry.centroid].range_apply(left,\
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
    \ namespace m1une\n\n\n#line 1 \"monoid/xor.hpp\"\n\n\n\nnamespace m1une {\nnamespace\
    \ monoid {\n\n// Monoid for bitwise XOR (Range XOR).\ntemplate <typename T>\n\
    struct Xor {\n    using value_type = T;\n    static constexpr bool commutative\
    \ = true;\n\n    // Returns the identity element for bitwise XOR, which is 0.\n\
    \    static constexpr T id() {\n        return T(0);\n    }\n\n    // Returns\
    \ the bitwise XOR of a and b.\n    static constexpr T op(const T& a, const T&\
    \ b) {\n        return a ^ b;\n    }\n\n    static constexpr T inv(const T& x)\
    \ {\n        return x;\n    }\n};\n\n}  // namespace monoid\n}  // namespace m1une\n\
    \n\n#line 5 \"verify/graph/tree/vertex_get_range_contour_add_on_tree.test.cpp\"\
    \n\n#line 7 \"verify/graph/tree/vertex_get_range_contour_add_on_tree.test.cpp\"\
    \n#include <cstdint>\n#line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line 6 \"utilities/fast_io.hpp\"\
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
    \ m1une\n\n\n#line 9 \"verify/graph/tree/vertex_get_range_contour_add_on_tree.test.cpp\"\
    \n#include <queue>\n#line 11 \"verify/graph/tree/vertex_get_range_contour_add_on_tree.test.cpp\"\
    \n\nnamespace {\n\nstd::vector<std::vector<int>> distances(\n    const m1une::graph::Graph<>&\
    \ graph\n) {\n    const int n = graph.size();\n    std::vector<std::vector<int>>\
    \ result(n, std::vector<int>(n, -1));\n    for (int start = 0; start < n; start++)\
    \ {\n        std::queue<int> queue;\n        result[start][start] = 0;\n     \
    \   queue.push(start);\n        while (!queue.empty()) {\n            int vertex\
    \ = queue.front();\n            queue.pop();\n            for (const auto& edge\
    \ : graph[vertex]) {\n                if (result[start][edge.to] != -1) continue;\n\
    \                result[start][edge.to] = result[start][vertex] + 1;\n       \
    \         queue.push(edge.to);\n            }\n        }\n    }\n    return result;\n\
    }\n\nvoid randomized_test() {\n    std::uint64_t state = 457;\n    auto random\
    \ = [&state]() {\n        state ^= state << 7;\n        state ^= state >> 9;\n\
    \        return state;\n    };\n\n    for (int trial = 0; trial < 250; trial++)\
    \ {\n        int n = int(random() % 20) + 1;\n        m1une::graph::Graph<> graph(n);\n\
    \        for (int vertex = 1; vertex < n; vertex++) {\n            graph.add_edge(vertex,\
    \ int(random() % std::uint64_t(vertex)));\n        }\n        auto distance =\
    \ distances(graph);\n        std::vector<long long> value(n);\n        for (long\
    \ long& element : value) {\n            element = static_cast<long long>(random()\
    \ % 21) - 10;\n        }\n\n        m1une::tree::VertexGetRangeContourAdd<long\
    \ long> contour(graph, value);\n        assert(contour.size() == n);\n       \
    \ assert(!contour.empty());\n        for (int query = 0; query < 250; query++)\
    \ {\n            int vertex = int(random() % std::uint64_t(n));\n            int\
    \ type = int(random() % 4);\n            if (type == 0) {\n                int\
    \ left = int(random() % std::uint64_t(n + 3));\n                int right = int(random()\
    \ % std::uint64_t(n + 3));\n                if (right < left) std::swap(left,\
    \ right);\n                long long delta = static_cast<long long>(random() %\
    \ 21) - 10;\n                contour.apply(vertex, left, right, delta);\n    \
    \            for (int other = 0; other < n; other++) {\n                    if\
    \ (left <= distance[vertex][other] &&\n                        distance[vertex][other]\
    \ < right) {\n                        value[other] += delta;\n               \
    \     }\n                }\n            } else if (type == 1) {\n            \
    \    long long delta = static_cast<long long>(random() % 21) - 10;\n         \
    \       contour.add(vertex, delta);\n                value[vertex] += delta;\n\
    \            } else if (type == 2) {\n                long long replacement =\n\
    \                    static_cast<long long>(random() % 21) - 10;\n           \
    \     contour.set(vertex, replacement);\n                value[vertex] = replacement;\n\
    \            } else {\n                assert(contour.get(vertex) == value[vertex]);\n\
    \            }\n        }\n        for (int vertex = 0; vertex < n; vertex++)\
    \ {\n            assert(contour.get(vertex) == value[vertex]);\n        }\n  \
    \  }\n\n    m1une::graph::Graph<> empty_graph;\n    m1une::tree::VertexGetRangeContourAdd<long\
    \ long> empty(empty_graph);\n    assert(empty.empty());\n}\n\nvoid xor_group_test()\
    \ {\n    std::uint64_t state = 811;\n    auto random = [&state]() {\n        state\
    \ ^= state << 7;\n        state ^= state >> 9;\n        return state;\n    };\n\
    \n    using Group = m1une::monoid::Xor<std::uint64_t>;\n    for (int trial = 0;\
    \ trial < 120; trial++) {\n        int n = int(random() % 20) + 1;\n        m1une::graph::Graph<>\
    \ graph(n);\n        for (int vertex = 1; vertex < n; vertex++) {\n          \
    \  graph.add_edge(vertex, int(random() % std::uint64_t(vertex)));\n        }\n\
    \        auto distance = distances(graph);\n        std::vector<std::uint64_t>\
    \ value(n);\n        for (auto& element : value) element = random();\n\n     \
    \   m1une::tree::VertexGetRangeContourApply<Group> contour(graph, value);\n  \
    \      for (int query = 0; query < 150; query++) {\n            int vertex = int(random()\
    \ % std::uint64_t(n));\n            if (random() & 1) {\n                int left\
    \ = int(random() % std::uint64_t(n + 3));\n                int right = int(random()\
    \ % std::uint64_t(n + 3));\n                if (right < left) std::swap(left,\
    \ right);\n                std::uint64_t update = random();\n                contour.apply(vertex,\
    \ left, right, update);\n                for (int other = 0; other < n; other++)\
    \ {\n                    if (left <= distance[vertex][other] &&\n            \
    \            distance[vertex][other] < right) {\n                        value[other]\
    \ ^= update;\n                    }\n                }\n            } else {\n\
    \                assert(contour.get(vertex) == value[vertex]);\n            }\n\
    \        }\n        for (int vertex = 0; vertex < n; vertex++) {\n           \
    \ assert(contour.get(vertex) == value[vertex]);\n        }\n    }\n}\n\n}  //\
    \ namespace\n\nint main() {\n    m1une::utilities::FastInput fast_input;\n   \
    \ m1une::utilities::FastOutput fast_output;\n\n    randomized_test();\n    xor_group_test();\n\
    \    int n, query_count;\n    fast_input >> n >> query_count;\n    std::vector<long\
    \ long> initial(n);\n    for (long long& value : initial) fast_input >> value;\n\
    \n    m1une::graph::Graph<> graph(n);\n    for (int index = 0; index + 1 < n;\
    \ index++) {\n        int first, second;\n        fast_input >> first >> second;\n\
    \        graph.add_edge(first, second);\n    }\n    m1une::tree::VertexGetRangeContourAdd<long\
    \ long> contour(graph, initial);\n\n    while (query_count--) {\n        int type,\
    \ vertex;\n        fast_input >> type >> vertex;\n        if (type == 0) {\n \
    \           int left, right;\n            long long delta;\n            fast_input\
    \ >> left >> right >> delta;\n            contour.apply(vertex, left, right, delta);\n\
    \        } else {\n            fast_output << contour.get(vertex) << '\\n';\n\
    \        }\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/vertex_get_range_contour_add_on_tree\"\
    \n\n#include \"../../../graph/tree/range_contour_query.hpp\"\n#include \"../../../monoid/xor.hpp\"\
    \n\n#include <cassert>\n#include <cstdint>\n#include \"../../../utilities/fast_io.hpp\"\
    \n#include <queue>\n#include <vector>\n\nnamespace {\n\nstd::vector<std::vector<int>>\
    \ distances(\n    const m1une::graph::Graph<>& graph\n) {\n    const int n = graph.size();\n\
    \    std::vector<std::vector<int>> result(n, std::vector<int>(n, -1));\n    for\
    \ (int start = 0; start < n; start++) {\n        std::queue<int> queue;\n    \
    \    result[start][start] = 0;\n        queue.push(start);\n        while (!queue.empty())\
    \ {\n            int vertex = queue.front();\n            queue.pop();\n     \
    \       for (const auto& edge : graph[vertex]) {\n                if (result[start][edge.to]\
    \ != -1) continue;\n                result[start][edge.to] = result[start][vertex]\
    \ + 1;\n                queue.push(edge.to);\n            }\n        }\n    }\n\
    \    return result;\n}\n\nvoid randomized_test() {\n    std::uint64_t state =\
    \ 457;\n    auto random = [&state]() {\n        state ^= state << 7;\n       \
    \ state ^= state >> 9;\n        return state;\n    };\n\n    for (int trial =\
    \ 0; trial < 250; trial++) {\n        int n = int(random() % 20) + 1;\n      \
    \  m1une::graph::Graph<> graph(n);\n        for (int vertex = 1; vertex < n; vertex++)\
    \ {\n            graph.add_edge(vertex, int(random() % std::uint64_t(vertex)));\n\
    \        }\n        auto distance = distances(graph);\n        std::vector<long\
    \ long> value(n);\n        for (long long& element : value) {\n            element\
    \ = static_cast<long long>(random() % 21) - 10;\n        }\n\n        m1une::tree::VertexGetRangeContourAdd<long\
    \ long> contour(graph, value);\n        assert(contour.size() == n);\n       \
    \ assert(!contour.empty());\n        for (int query = 0; query < 250; query++)\
    \ {\n            int vertex = int(random() % std::uint64_t(n));\n            int\
    \ type = int(random() % 4);\n            if (type == 0) {\n                int\
    \ left = int(random() % std::uint64_t(n + 3));\n                int right = int(random()\
    \ % std::uint64_t(n + 3));\n                if (right < left) std::swap(left,\
    \ right);\n                long long delta = static_cast<long long>(random() %\
    \ 21) - 10;\n                contour.apply(vertex, left, right, delta);\n    \
    \            for (int other = 0; other < n; other++) {\n                    if\
    \ (left <= distance[vertex][other] &&\n                        distance[vertex][other]\
    \ < right) {\n                        value[other] += delta;\n               \
    \     }\n                }\n            } else if (type == 1) {\n            \
    \    long long delta = static_cast<long long>(random() % 21) - 10;\n         \
    \       contour.add(vertex, delta);\n                value[vertex] += delta;\n\
    \            } else if (type == 2) {\n                long long replacement =\n\
    \                    static_cast<long long>(random() % 21) - 10;\n           \
    \     contour.set(vertex, replacement);\n                value[vertex] = replacement;\n\
    \            } else {\n                assert(contour.get(vertex) == value[vertex]);\n\
    \            }\n        }\n        for (int vertex = 0; vertex < n; vertex++)\
    \ {\n            assert(contour.get(vertex) == value[vertex]);\n        }\n  \
    \  }\n\n    m1une::graph::Graph<> empty_graph;\n    m1une::tree::VertexGetRangeContourAdd<long\
    \ long> empty(empty_graph);\n    assert(empty.empty());\n}\n\nvoid xor_group_test()\
    \ {\n    std::uint64_t state = 811;\n    auto random = [&state]() {\n        state\
    \ ^= state << 7;\n        state ^= state >> 9;\n        return state;\n    };\n\
    \n    using Group = m1une::monoid::Xor<std::uint64_t>;\n    for (int trial = 0;\
    \ trial < 120; trial++) {\n        int n = int(random() % 20) + 1;\n        m1une::graph::Graph<>\
    \ graph(n);\n        for (int vertex = 1; vertex < n; vertex++) {\n          \
    \  graph.add_edge(vertex, int(random() % std::uint64_t(vertex)));\n        }\n\
    \        auto distance = distances(graph);\n        std::vector<std::uint64_t>\
    \ value(n);\n        for (auto& element : value) element = random();\n\n     \
    \   m1une::tree::VertexGetRangeContourApply<Group> contour(graph, value);\n  \
    \      for (int query = 0; query < 150; query++) {\n            int vertex = int(random()\
    \ % std::uint64_t(n));\n            if (random() & 1) {\n                int left\
    \ = int(random() % std::uint64_t(n + 3));\n                int right = int(random()\
    \ % std::uint64_t(n + 3));\n                if (right < left) std::swap(left,\
    \ right);\n                std::uint64_t update = random();\n                contour.apply(vertex,\
    \ left, right, update);\n                for (int other = 0; other < n; other++)\
    \ {\n                    if (left <= distance[vertex][other] &&\n            \
    \            distance[vertex][other] < right) {\n                        value[other]\
    \ ^= update;\n                    }\n                }\n            } else {\n\
    \                assert(contour.get(vertex) == value[vertex]);\n            }\n\
    \        }\n        for (int vertex = 0; vertex < n; vertex++) {\n           \
    \ assert(contour.get(vertex) == value[vertex]);\n        }\n    }\n}\n\n}  //\
    \ namespace\n\nint main() {\n    m1une::utilities::FastInput fast_input;\n   \
    \ m1une::utilities::FastOutput fast_output;\n\n    randomized_test();\n    xor_group_test();\n\
    \    int n, query_count;\n    fast_input >> n >> query_count;\n    std::vector<long\
    \ long> initial(n);\n    for (long long& value : initial) fast_input >> value;\n\
    \n    m1une::graph::Graph<> graph(n);\n    for (int index = 0; index + 1 < n;\
    \ index++) {\n        int first, second;\n        fast_input >> first >> second;\n\
    \        graph.add_edge(first, second);\n    }\n    m1une::tree::VertexGetRangeContourAdd<long\
    \ long> contour(graph, initial);\n\n    while (query_count--) {\n        int type,\
    \ vertex;\n        fast_input >> type >> vertex;\n        if (type == 0) {\n \
    \           int left, right;\n            long long delta;\n            fast_input\
    \ >> left >> right >> delta;\n            contour.apply(vertex, left, right, delta);\n\
    \        } else {\n            fast_output << contour.get(vertex) << '\\n';\n\
    \        }\n    }\n}\n"
  dependsOn:
  - graph/tree/range_contour_query.hpp
  - monoid/add.hpp
  - monoid/concept.hpp
  - graph/graph.hpp
  - graph/tree/centroid_decomposition.hpp
  - graph/tree/rooted_tree.hpp
  - graph/tree/detail/level_ancestor.hpp
  - graph/tree/detail/path_sum.hpp
  - monoid/xor.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/graph/tree/vertex_get_range_contour_add_on_tree.test.cpp
  requiredBy: []
  timestamp: '2026-12-25 01:10:31+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/graph/tree/vertex_get_range_contour_add_on_tree.test.cpp
layout: document
redirect_from:
- /verify/verify/graph/tree/vertex_get_range_contour_add_on_tree.test.cpp
- /verify/verify/graph/tree/vertex_get_range_contour_add_on_tree.test.cpp.html
title: verify/graph/tree/vertex_get_range_contour_add_on_tree.test.cpp
---
