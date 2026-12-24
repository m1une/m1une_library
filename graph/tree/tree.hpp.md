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
    path: graph/tree/cumulative_sum.hpp
    title: Tree Cumulative Sum
  - icon: ':heavy_check_mark:'
    path: graph/tree/detail/level_ancestor.hpp
    title: graph/tree/detail/level_ancestor.hpp
  - icon: ':heavy_check_mark:'
    path: graph/tree/detail/path_sum.hpp
    title: graph/tree/detail/path_sum.hpp
  - icon: ':heavy_check_mark:'
    path: graph/tree/diameter.hpp
    title: Tree Diameter
  - icon: ':heavy_check_mark:'
    path: graph/tree/euler_tour.hpp
    title: Euler Tour
  - icon: ':heavy_check_mark:'
    path: graph/tree/lca.hpp
    title: Lowest Common Ancestor (LCA)
  - icon: ':heavy_check_mark:'
    path: graph/tree/rooted_tree.hpp
    title: Rooted Tree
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
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"graph/tree/tree.hpp\"\n\n\n\n#line 1 \"graph/tree/cumulative_sum.hpp\"\
    \n\n\n\n#include <algorithm>\n#include <cassert>\n#include <type_traits>\n#include\
    \ <utility>\n#include <vector>\n\n#line 1 \"monoid/add.hpp\"\n\n\n\nnamespace\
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
    \n#include <array>\n#line 7 \"graph/graph.hpp\"\n#include <limits>\n#line 10 \"\
    graph/graph.hpp\"\n\nnamespace m1une {\nnamespace graph {\n\ntemplate <class T\
    \ = int>\nstruct Edge {\n    using cost_type = T;\n\n    int from;\n    int to;\n\
    \    T cost;\n    int id;\n    bool alive;\n\n    Edge() : from(-1), to(-1), cost(T()),\
    \ id(-1), alive(true) {}\n    Edge(int from_, int to_, T cost_ = T(1), int id_\
    \ = -1, bool alive_ = true)\n        : from(from_), to(to_), cost(cost_), id(id_),\
    \ alive(alive_) {}\n\n    int other(int v) const {\n        assert(v == from ||\
    \ v == to);\n        return from ^ to ^ v;\n    }\n};\n\ntemplate <class T = int>\n\
    struct Graph {\n    using edge_type = Edge<T>;\n    using cost_type = T;\n\n \
    \  private:\n    struct EdgePositions {\n        std::array<std::pair<int, int>,\
    \ 2> value{};\n        int size = 0;\n\n        void push_back(std::pair<int,\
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
    \    }\n}\n\n}  // namespace m1une::tree::internal\n\n\n#line 14 \"graph/tree/cumulative_sum.hpp\"\
    \n\nnamespace m1une {\nnamespace tree {\n\n// Static cumulative products on root\
    \ paths. Values are attached to vertices by\n// default; set EdgeValues to true\
    \ to index them by graph edge id instead.\ntemplate <m1une::monoid::IsCommutativeGroup\
    \ Group, bool EdgeValues = false>\nclass TreeCumulativeProduct {\n   public:\n\
    \    using value_type = typename Group::value_type;\n\n   private:\n    int _n\
    \ = 0;\n    int _root = -1;\n    std::vector<int> _parent;\n    std::vector<int>\
    \ _depth;\n    std::vector<int> _head;\n    std::vector<value_type> _prefix;\n\
    \n    void check_vertex(int vertex) const {\n        assert(0 <= vertex && vertex\
    \ < _n);\n    }\n\n   public:\n    TreeCumulativeProduct() = default;\n\n    template\
    \ <class EdgeCost>\n    explicit TreeCumulativeProduct(\n        const m1une::graph::Graph<EdgeCost>&\
    \ graph,\n        const std::vector<value_type>& values,\n        int root = 0\n\
    \    ) {\n        build(graph, values, root);\n    }\n\n    template <class EdgeCost>\n\
    \    void build(\n        const m1une::graph::Graph<EdgeCost>& graph,\n      \
    \  const std::vector<value_type>& values,\n        int root = 0\n    ) {\n   \
    \     _n = graph.size();\n        _root = _n == 0 ? -1 : root;\n        assert(\n\
    \            int(values.size())\n            == (EdgeValues ? graph.edge_count()\
    \ : graph.size())\n        );\n\n        _parent.assign(_n, -2);\n        _depth.assign(_n,\
    \ 0);\n        _head.assign(_n, -1);\n        _prefix.assign(_n, Group::id());\n\
    \        if (_n == 0) return;\n        assert(0 <= root && root < _n);\n\n   \
    \     std::vector<int> parent_edge(_n, -1);\n        std::vector<int> order;\n\
    \        order.reserve(_n);\n        std::vector<int> stack = {root};\n      \
    \  _parent[root] = -1;\n        while (!stack.empty()) {\n            int vertex\
    \ = stack.back();\n            stack.pop_back();\n            order.push_back(vertex);\n\
    \            for (const auto& edge : graph[vertex]) {\n                if (!edge.alive\
    \ || _parent[edge.to] != -2) continue;\n                _parent[edge.to] = vertex;\n\
    \                parent_edge[edge.to] = edge.id;\n                _depth[edge.to]\
    \ = _depth[vertex] + 1;\n                stack.push_back(edge.to);\n         \
    \   }\n        }\n        assert(int(order.size()) == _n);\n\n        std::vector<int>\
    \ subtree_size(_n, 1);\n        std::vector<int> heavy(_n, -1);\n        for (int\
    \ index = _n - 1; index > 0; index--) {\n            int vertex = order[index];\n\
    \            int parent = _parent[vertex];\n            subtree_size[parent] +=\
    \ subtree_size[vertex];\n            if (\n                heavy[parent] == -1\n\
    \                || subtree_size[heavy[parent]] < subtree_size[vertex]\n     \
    \       ) {\n                heavy[parent] = vertex;\n            }\n        }\n\
    \n        std::vector<std::pair<int, int>> starts;\n        starts.emplace_back(root,\
    \ root);\n        while (!starts.empty()) {\n            auto [start, head] =\
    \ starts.back();\n            starts.pop_back();\n            for (\n        \
    \        int vertex = start;\n                vertex != -1;\n                vertex\
    \ = heavy[vertex]\n            ) {\n                _head[vertex] = head;\n  \
    \              for (const auto& edge : graph[vertex]) {\n                    if\
    \ (\n                        edge.alive && _parent[edge.to] == vertex\n      \
    \                  && edge.to != heavy[vertex]\n                    ) {\n    \
    \                    starts.emplace_back(edge.to, edge.to);\n                \
    \    }\n                }\n            }\n        }\n\n        if constexpr (!EdgeValues)\
    \ _prefix[root] = values[root];\n        for (int vertex : order) {\n        \
    \    if (vertex == root) continue;\n            if constexpr (EdgeValues) {\n\
    \                assert(0 <= parent_edge[vertex]);\n                _prefix[vertex]\
    \ = Group::op(\n                    _prefix[_parent[vertex]],\n              \
    \      values[parent_edge[vertex]]\n                );\n            } else {\n\
    \                _prefix[vertex] = Group::op(\n                    _prefix[_parent[vertex]],\n\
    \                    values[vertex]\n                );\n            }\n     \
    \   }\n    }\n\n    int size() const {\n        return _n;\n    }\n\n    bool\
    \ empty() const {\n        return _n == 0;\n    }\n\n    int root() const {\n\
    \        return _root;\n    }\n\n    int lca(int first, int second) const {\n\
    \        check_vertex(first);\n        check_vertex(second);\n        while (_head[first]\
    \ != _head[second]) {\n            if (_depth[_head[first]] < _depth[_head[second]])\
    \ {\n                std::swap(first, second);\n            }\n            first\
    \ = _parent[_head[first]];\n        }\n        return _depth[first] < _depth[second]\
    \ ? first : second;\n    }\n\n    // Product on the root-to-vertex path. The root\
    \ vertex is included for\n    // vertex values; no edge lies above it in edge-value\
    \ mode.\n    value_type prod(int vertex) const {\n        check_vertex(vertex);\n\
    \        return _prefix[vertex];\n    }\n\n    // Product on the simple path from\
    \ first to second. Both endpoints are\n    // included for vertex values.\n  \
    \  value_type prod(int first, int second) const {\n        int ancestor = lca(first,\
    \ second);\n        // For vertex sums the second branch includes the ancestor\
    \ itself.\n        const int above = EdgeValues ? ancestor : _parent[ancestor];\n\
    \        if constexpr (std::is_same_v<Group, m1une::monoid::Add<value_type>> &&\n\
    \                      std::is_arithmetic_v<value_type>) {\n            return\
    \ internal::path_sum(_prefix[first], _prefix[second], _prefix[ancestor],\n   \
    \                                   above == -1 ? Group::id() : _prefix[above]);\n\
    \        } else {\n            auto left = Group::op(_prefix[first], Group::inv(_prefix[ancestor]));\n\
    \            if (above == -1) return Group::op(left, _prefix[second]);\n     \
    \       auto right = Group::op(_prefix[second], Group::inv(_prefix[above]));\n\
    \            return Group::op(left, right);\n        }\n    }\n};\n\ntemplate\
    \ <m1une::monoid::IsCommutativeGroup Group>\nusing TreeEdgeCumulativeProduct =\
    \ TreeCumulativeProduct<Group, true>;\n\ntemplate <class T, bool EdgeValues =\
    \ false>\nclass TreeCumulativeSum\n    : public TreeCumulativeProduct<m1une::monoid::Add<T>,\
    \ EdgeValues> {\n   private:\n    using Base =\n        TreeCumulativeProduct<m1une::monoid::Add<T>,\
    \ EdgeValues>;\n\n   public:\n    using Base::Base;\n\n    T sum(int vertex) const\
    \ {\n        return Base::prod(vertex);\n    }\n\n    T sum(int first, int second)\
    \ const {\n        return Base::prod(first, second);\n    }\n};\n\ntemplate <class\
    \ T>\nusing TreeEdgeCumulativeSum = TreeCumulativeSum<T, true>;\n\n}  // namespace\
    \ tree\n}  // namespace m1une\n\n\n#line 1 \"graph/tree/diameter.hpp\"\n\n\n\n\
    #line 8 \"graph/tree/diameter.hpp\"\n\n#line 10 \"graph/tree/diameter.hpp\"\n\n\
    namespace m1une {\nnamespace tree {\n\ntemplate <class T = int>\nstruct TreeDiameter\
    \ {\n    T cost;\n    int edge_count;\n    int from;\n    int to;\n    std::vector<int>\
    \ vertices;\n    std::vector<int> edge_ids;\n\n    bool empty() const {\n    \
    \    return vertices.empty();\n    }\n};\n\ntemplate <class T>\nTreeDiameter<T>\
    \ tree_diameter(const m1une::graph::Graph<T>& g) {\n    int n = g.size();\n  \
    \  TreeDiameter<T> best;\n    best.cost = T(0);\n    best.edge_count = 0;\n  \
    \  best.from = -1;\n    best.to = -1;\n    if (n == 0) return best;\n\n    //\
    \ Each component gets two sweeps. Reuse the same storage across components.\n\
    \    std::vector<char> seen(n, 0);\n    std::vector<T> dist(n, T(0));\n    std::vector<int>\
    \ parent(n), parent_edge(n), stack;\n    auto farthest = [&](int source, char\
    \ sweep) {\n        int far = source;\n        stack.push_back(source);\n    \
    \    seen[source] = sweep;\n        dist[source] = T(0);\n        parent[source]\
    \ = -1;\n        while (!stack.empty()) {\n            int v = stack.back();\n\
    \            stack.pop_back();\n            if (dist[far] < dist[v]) far = v;\n\
    \            for (const auto& e : g[v]) {\n                if (!e.alive || seen[e.to]\
    \ == sweep) continue;\n                seen[e.to] = sweep;\n                dist[e.to]\
    \ = dist[v] + e.cost;\n                parent[e.to] = v;\n                parent_edge[e.to]\
    \ = e.id;\n                stack.push_back(e.to);\n            }\n        }\n\
    \        return far;\n    };\n    for (int start = 0; start < n; start++) {\n\
    \        if (seen[start]) continue;\n        int a = farthest(start, 1);\n   \
    \     int b = farthest(a, 2);\n        T cost = dist[b];\n        if (best.from\
    \ != -1 && !(best.cost < cost)) continue;\n\n        best.cost = cost;\n     \
    \   best.from = a;\n        best.to = b;\n        best.vertices.clear();\n   \
    \     best.edge_ids.clear();\n        for (int v = b; v != -1; v = parent[v])\
    \ {\n            best.vertices.push_back(v);\n            if (v != a) best.edge_ids.push_back(parent_edge[v]);\n\
    \        }\n        std::reverse(best.vertices.begin(), best.vertices.end());\n\
    \        std::reverse(best.edge_ids.begin(), best.edge_ids.end());\n        best.edge_count\
    \ = int(best.edge_ids.size());\n    }\n\n    return best;\n}\n\n// For a connected\
    \ tree with nonnegative integral weights, two distinct\n// vertices form a diameter\
    \ exactly when they belong to different groups.\ntemplate <class T>\nstd::vector<std::vector<int>>\
    \ tree_diameter_groups(const m1une::graph::Graph<T>& g) {\n    std::vector<std::vector<int>>\
    \ groups;\n    if (g.empty()) return groups;\n    const auto d = tree_diameter(g);\n\
    \    if (d.cost == T(0)) {\n        for (int v = 0; v < g.size(); ++v) groups.emplace_back(1,\
    \ v);\n        return groups;\n    }\n\n    // Collect the vertices at the specified\
    \ distance in one branch.\n    struct State {\n        int v, parent;\n      \
    \  T remaining;\n    };\n    std::vector<State> stack;\n    auto collect = [&](int\
    \ start, int parent, T distance) {\n        std::vector<int> ends;\n        stack.push_back({start,\
    \ parent, distance});\n        while (!stack.empty()) {\n            auto [v,\
    \ p, rem] = stack.back();\n            stack.pop_back();\n            if (rem\
    \ == T(0)) ends.push_back(v);\n            for (const auto& e : g[v]) {\n    \
    \            if (!e.alive || e.to == p || rem < e.cost) continue;\n          \
    \      stack.push_back({e.to, v, T(rem - e.cost)});\n            }\n        }\n\
    \        if (!ends.empty()) groups.push_back(std::move(ends));\n    };\n\n   \
    \ // Compare the two remaining lengths without doubling any distance.\n    T left\
    \ = T(0);\n    for (int i = 0; i < d.edge_count; ++i) {\n        const int v =\
    \ d.vertices[i];\n        if (left == d.cost - left) {\n            // Zero-weight\
    \ edges can join multiple vertices at the center.\n            std::vector<std::pair<int,\
    \ int>> center;\n            center.emplace_back(v, -1);\n            while (!center.empty())\
    \ {\n                auto [u, p] = center.back();\n                center.pop_back();\n\
    \                for (const auto& e : g[u]) {\n                    if (!e.alive\
    \ || e.to == p) continue;\n                    if (e.cost == T(0)) center.emplace_back(e.to,\
    \ u);\n                    else if (e.cost <= left) collect(e.to, u, left - e.cost);\n\
    \                }\n            }\n            return groups;\n        }\n   \
    \     for (const auto& e : g[v]) {\n            if (e.id != d.edge_ids[i]) continue;\n\
    \            T next = left + e.cost;\n            if (d.cost - next < next) {\n\
    \                // The midpoint lies strictly inside this edge.\n           \
    \     collect(v, e.to, left);\n                collect(e.to, v, d.cost - next);\n\
    \                return groups;\n            }\n            left = next;\n   \
    \         break;\n        }\n    }\n    assert(false);\n    return groups;\n}\n\
    \n}  // namespace tree\n}  // namespace m1une\n\n\n#line 1 \"graph/tree/euler_tour.hpp\"\
    \n\n\n\n#line 8 \"graph/tree/euler_tour.hpp\"\n\n#line 10 \"graph/tree/euler_tour.hpp\"\
    \n\nnamespace m1une {\nnamespace tree {\n\ntemplate <class T = int>\nstruct EulerTour\
    \ {\n    using cost_type = T;\n    using edge_type = m1une::graph::Edge<T>;\n\n\
    \    int root;\n    std::vector<int> parent;\n    std::vector<int> parent_edge;\n\
    \    std::vector<int> depth;\n    std::vector<T> dist;\n    std::vector<int> subtree_size;\n\
    \    std::vector<int> tin;\n    std::vector<int> tout;\n    std::vector<int> order;\n\
    \    std::vector<std::vector<int>> children;\n\n   private:\n    int _n;\n\n \
    \   void check_vertex(int v) const {\n        assert(0 <= v && v < _n);\n    \
    \    assert(tin[v] != -1);\n    }\n\n   public:\n    EulerTour() : root(-1), _n(0)\
    \ {}\n    explicit EulerTour(const m1une::graph::Graph<T>& g, int root_ = 0) {\n\
    \        build(g, root_);\n    }\n\n    void build(const m1une::graph::Graph<T>&\
    \ g, int root_ = 0) {\n        _n = g.size();\n        root = _n == 0 ? -1 : root_;\n\
    \        parent.assign(_n, -2);\n        parent_edge.assign(_n, -1);\n       \
    \ depth.assign(_n, 0);\n        dist.assign(_n, T(0));\n        subtree_size.assign(_n,\
    \ 0);\n        tin.assign(_n, -1);\n        tout.assign(_n, -1);\n        order.clear();\n\
    \        order.reserve(_n);\n        children.assign(_n, {});\n\n        if (_n\
    \ == 0) return;\n        assert(0 <= root && root < _n);\n\n        struct Frame\
    \ {\n            int v;\n            int state;\n        };\n\n        std::vector<Frame>\
    \ stack;\n        stack.push_back({root, 0});\n        parent[root] = -1;\n\n\
    \        while (!stack.empty()) {\n            Frame frame = stack.back();\n \
    \           stack.pop_back();\n            int v = frame.v;\n            if (frame.state\
    \ == 0) {\n                tin[v] = int(order.size());\n                order.push_back(v);\n\
    \                stack.push_back({v, 1});\n                const auto& adj = g[v];\n\
    \                for (int i = int(adj.size()) - 1; i >= 0; --i) {\n          \
    \          const auto& e = adj[i];\n                    if (!e.alive) continue;\n\
    \                    if (parent[e.to] != -2) continue;\n                    parent[e.to]\
    \ = v;\n                    parent_edge[e.to] = e.id;\n                    depth[e.to]\
    \ = depth[v] + 1;\n                    dist[e.to] = dist[v] + e.cost;\n      \
    \              children[v].push_back(e.to);\n                    stack.push_back({e.to,\
    \ 0});\n                }\n                std::reverse(children[v].begin(), children[v].end());\n\
    \            } else {\n                subtree_size[v] = 1;\n                for\
    \ (int child : children[v]) subtree_size[v] += subtree_size[child];\n        \
    \        tout[v] = int(order.size());\n            }\n        }\n    }\n\n   \
    \ int size() const {\n        return _n;\n    }\n\n    int visited_size() const\
    \ {\n        return int(order.size());\n    }\n\n    bool empty() const {\n  \
    \      return _n == 0;\n    }\n\n    bool is_ancestor(int u, int v) const {\n\
    \        check_vertex(u);\n        check_vertex(v);\n        return tin[u] <=\
    \ tin[v] && tout[v] <= tout[u];\n    }\n\n    bool in_subtree(int v, int u) const\
    \ {\n        return is_ancestor(u, v);\n    }\n\n    std::pair<int, int> subtree_range(int\
    \ v, bool edge = false) const {\n        check_vertex(v);\n        return {tin[v]\
    \ + (edge ? 1 : 0), tout[v]};\n    }\n\n    std::vector<int> subtree_vertices(int\
    \ v) const {\n        check_vertex(v);\n        return std::vector<int>(order.begin()\
    \ + tin[v], order.begin() + tout[v]);\n    }\n\n    template <class F>\n    void\
    \ for_each_subtree(int v, F f) const {\n        auto [l, r] = subtree_range(v);\n\
    \        for (int i = l; i < r; ++i) f(order[i]);\n    }\n};\n\n}  // namespace\
    \ tree\n}  // namespace m1une\n\n\n#line 1 \"graph/tree/lca.hpp\"\n\n\n\n#line\
    \ 8 \"graph/tree/lca.hpp\"\n#include <optional>\n#line 11 \"graph/tree/lca.hpp\"\
    \n\n#line 1 \"ds/range_query/linear_rmq.hpp\"\n\n\n\n#include <bit>\n#line 9 \"\
    ds/range_query/linear_rmq.hpp\"\n\nnamespace m1une::ds {\n\ntemplate <class T>\n\
    class LinearRMQ {\n    std::vector<T> _values;\n    std::vector<unsigned> _mask;\n\
    \    std::vector<std::vector<int>> _table;\n    int _width = 1;\n\n    // Candidates\
    \ are passed in interval order. Keep the first on ties.\n    int better(int a,\
    \ int b) const {\n        return _values[b] < _values[a] ? b : a;\n    }\n\n \
    \   // The stack at r contains exactly the suffix minima of its block up to r.\n\
    \    int within(int base, int l, int r) const {\n        return base + std::countr_zero(_mask[r]\
    \ & (~0u << (l - base)));\n    }\n\n   public:\n    LinearRMQ() = default;\n\n\
    \    explicit LinearRMQ(std::vector<T> values) : _values(std::move(values)) {\n\
    \        assert(_values.size() <= std::numeric_limits<int>::max());\n        if\
    \ (empty()) return;\n        const int n = size();\n        _width = std::bit_width(unsigned(n));\n\
    \        _mask.resize(n);\n        const int blocks = (n - 1) / _width + 1;\n\
    \        const int levels = std::bit_width(unsigned(blocks));\n        _table.reserve(levels);\n\
    \        auto& minima = _table.emplace_back();\n        minima.reserve(blocks);\n\
    \        for (int base = 0; base < n; ) {\n            unsigned stack = 0;\n \
    \           int i = base;\n            for (; i < n && i - base < _width; ++i)\
    \ {\n                while (stack) {\n                    const int top = int(std::bit_width(stack))\
    \ - 1;\n                    if (!(_values[i] < _values[base + top])) break;\n\
    \                    stack ^= 1u << top;\n                }\n                stack\
    \ |= 1u << (i - base);\n                _mask[i] = stack;\n            }\n   \
    \         minima.push_back(base + std::countr_zero(stack));\n            base\
    \ = i;\n        }\n        // A sparse table over O(n / log n) block minima takes\
    \ O(n) words.\n        for (int k = 1; k < levels; ++k) {\n            const int\
    \ half = 1 << (k - 1);\n            const int count = blocks - (1 << k) + 1;\n\
    \            const auto& prev = _table[k - 1];\n            auto& row = _table.emplace_back();\n\
    \            row.reserve(count);\n            for (int i = 0; i < count; ++i)\
    \ {\n                row.push_back(better(prev[i], prev[i + half]));\n       \
    \     }\n        }\n    }\n\n    int size() const { return int(_values.size());\
    \ }\n    bool empty() const { return _values.empty(); }\n\n    const std::vector<T>&\
    \ values() const { return _values; }\n\n    int argmin(int l, int r) const {\n\
    \        assert(0 <= l && l < r && r <= size());\n        const int a = l / _width,\
    \ b = (r - 1) / _width;\n        if (a == b) return within(a * _width, l, r -\
    \ 1);\n        int best = within(a * _width, l, (a + 1) * _width - 1);\n     \
    \   if (a + 1 < b) {\n            const int k = int(std::bit_width(unsigned(b\
    \ - a - 1))) - 1;\n            const auto& row = _table[k];\n            best\
    \ = better(best, better(row[a + 1], row[b - (1 << k)]));\n        }\n        return\
    \ better(best, within(b * _width, b * _width, r - 1));\n    }\n\n    T prod(int\
    \ l, int r) const { return _values[argmin(l, r)]; }\n};\n\n}  // namespace m1une::ds\n\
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
    \  }\n};\n\n}  // namespace tree\n}  // namespace m1une\n\n\n#line 1 \"graph/tree/rooted_tree.hpp\"\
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
    \    }\n};\n\n}  // namespace tree\n}  // namespace m1une\n\n\n#line 9 \"graph/tree/tree.hpp\"\
    \n\n\n"
  code: '#ifndef M1UNE_TREE_TREE_HPP

    #define M1UNE_TREE_TREE_HPP 1


    #include "cumulative_sum.hpp"

    #include "diameter.hpp"

    #include "euler_tour.hpp"

    #include "lca.hpp"

    #include "rooted_tree.hpp"


    #endif  // M1UNE_TREE_TREE_HPP

    '
  dependsOn:
  - graph/tree/cumulative_sum.hpp
  - monoid/add.hpp
  - monoid/concept.hpp
  - graph/graph.hpp
  - graph/tree/detail/path_sum.hpp
  - graph/tree/diameter.hpp
  - graph/tree/euler_tour.hpp
  - graph/tree/lca.hpp
  - ds/range_query/linear_rmq.hpp
  - graph/tree/rooted_tree.hpp
  - graph/tree/detail/level_ancestor.hpp
  isVerificationFile: false
  path: graph/tree/tree.hpp
  requiredBy:
  - graph/tree/all.hpp
  - graph/all.hpp
  timestamp: '2026-12-25 01:10:31+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/tree/tree_algorithms.test.cpp
  - verify/graph/graph_algorithms.test.cpp
documentation_of: graph/tree/tree.hpp
layout: document
title: Tree
---

## Overview

`graph/tree/tree.hpp` is a small tree bundle containing the core rooted-tree
helpers, cumulative path sums, LCA, and the diameter routine.

For the full tree toolbox, include `graph/tree/all.hpp`.

## Included Headers

| Header | Contents |
| --- | --- |
| [`graph/tree/cumulative_sum.hpp`](https://m1une.github.io/m1une_library/graph/tree/cumulative_sum.hpp) | Static commutative-group products and additive sums on vertex- or edge-weighted paths. |
| [`graph/tree/euler_tour.hpp`](https://m1une.github.io/m1une_library/graph/tree/euler_tour.hpp) | Lightweight rooted-tree preorder, subtree ranges, and parent/depth metadata. |
| [`graph/tree/rooted_tree.hpp`](https://m1une.github.io/m1une_library/graph/tree/rooted_tree.hpp) | Rooted metadata, Euler intervals, LCA, jumps, paths, and distances. |
| [`graph/tree/lca.hpp`](https://m1une.github.io/m1une_library/graph/tree/lca.hpp) | Euler-tour LCA with linear construction and constant-time queries. |
| [`graph/tree/diameter.hpp`](https://m1une.github.io/m1une_library/graph/tree/diameter.hpp) | Weighted tree/forest diameter path. |

## Complexity

This header is an include bundle and provides no runtime operation by itself.
See the included helper pages for public interfaces and complexities.

## Example

```cpp
#include "graph/graph.hpp"
#include "graph/tree/tree.hpp"
#include <iostream>

int main() {
    m1une::graph::Graph<int> g(3);
    g.add_edge(0, 1);
    g.add_edge(1, 2);

    m1une::tree::Lca tree(g, 0);
    std::cout << tree.lca(0, 2) << "\n";
}
```
