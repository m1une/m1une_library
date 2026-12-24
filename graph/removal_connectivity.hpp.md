---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/range_query/linear_rmq.hpp
    title: Linear RMQ
  - icon: ':heavy_check_mark:'
    path: graph/biconnected_components.hpp
    title: Biconnected Components
  - icon: ':heavy_check_mark:'
    path: graph/block_cut_tree.hpp
    title: Block-Cut Tree
  - icon: ':heavy_check_mark:'
    path: graph/graph.hpp
    title: Graph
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
    path: graph/two_edge_connected_components.hpp
    title: Two-Edge-Connected Components
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: graph/all.hpp
    title: Graph All
  - icon: ':heavy_check_mark:'
    path: graph/undirected.hpp
    title: Undirected Graph Algorithms
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/graph/biconnected_components.test.cpp
    title: verify/graph/biconnected_components.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/graph_algorithms.test.cpp
    title: verify/graph/graph_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/range_edge_graph.test.cpp
    title: verify/graph/range_edge_graph.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/two_edge_connected_components.test.cpp
    title: verify/graph/two_edge_connected_components.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"graph/removal_connectivity.hpp\"\n\n\n\n#include <cassert>\n\
    #include <utility>\n#include <vector>\n\n#line 1 \"graph/block_cut_tree.hpp\"\n\
    \n\n\n#line 6 \"graph/block_cut_tree.hpp\"\n\n#line 1 \"graph/biconnected_components.hpp\"\
    \n\n\n\n#line 6 \"graph/biconnected_components.hpp\"\n\n#line 1 \"graph/graph.hpp\"\
    \n\n\n\n#include <algorithm>\n#include <array>\n#line 7 \"graph/graph.hpp\"\n\
    #include <limits>\n#line 10 \"graph/graph.hpp\"\n\nnamespace m1une {\nnamespace\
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
    \ namespace graph\n}  // namespace m1une\n\n\n#line 8 \"graph/biconnected_components.hpp\"\
    \n\nnamespace m1une {\nnamespace graph {\n\nstruct BiconnectedComponentsResult\
    \ {\n    std::vector<std::vector<int>> components;\n    std::vector<std::vector<int>>\
    \ edge_components;\n    std::vector<int> component_of_edge;\n    std::vector<std::vector<int>>\
    \ vertex_components;\n    std::vector<int> articulation;\n    std::vector<int>\
    \ ord;\n    std::vector<int> low;\n\n    int component_count() const {\n     \
    \   return int(components.size());\n    }\n\n    bool is_articulation(int vertex)\
    \ const {\n        assert(0 <= vertex && vertex < int(vertex_components.size()));\n\
    \        return vertex_components[vertex].size() >= 2;\n    }\n};\n\n// Decomposes\
    \ an undirected graph into maximal vertex-biconnected blocks.\n// Every active\
    \ edge belongs to exactly one block. Isolated vertices form\n// singleton blocks,\
    \ and articulation vertices occur in multiple blocks.\ntemplate <class T>\nBiconnectedComponentsResult\
    \ biconnected_components(const Graph<T>& graph) {\n    const int n = graph.size();\n\
    \    const int edge_count = graph.edge_count();\n\n    BiconnectedComponentsResult\
    \ result;\n    result.component_of_edge.assign(edge_count, -1);\n    result.vertex_components.assign(n,\
    \ {});\n    result.ord.assign(n, -1);\n    result.low.assign(n, -1);\n\n    std::vector<int>\
    \ edge_from(edge_count, -1);\n    std::vector<int> edge_to(edge_count, -1);\n\
    \    std::vector<int> incidence_count(edge_count, 0);\n    std::vector<int> alive_degree(n,\
    \ 0);\n    for (int vertex = 0; vertex < n; vertex++) {\n        for (const Edge<T>&\
    \ edge : graph[vertex]) {\n            if (!edge.alive) continue;\n          \
    \  assert(0 <= edge.id && edge.id < edge_count);\n            alive_degree[vertex]++;\n\
    \            if (incidence_count[edge.id] == 0) {\n                edge_from[edge.id]\
    \ = edge.from;\n                edge_to[edge.id] = edge.to;\n            }\n \
    \           incidence_count[edge.id]++;\n        }\n    }\n#ifndef NDEBUG\n  \
    \  for (int edge_id = 0; edge_id < edge_count; edge_id++) {\n        if (incidence_count[edge_id]\
    \ == 0) continue;\n        assert(incidence_count[edge_id] == 2);\n        assert(edge_from[edge_id]\
    \ != edge_to[edge_id]);\n    }\n#endif\n\n    std::vector<int> parent(n, -1);\n\
    \    std::vector<int> parent_edge(n, -1);\n    std::vector<int> next_edge(n, 0);\n\
    \    std::vector<int> dfs_stack;\n    std::vector<int> edge_stack;\n    std::vector<int>\
    \ vertex_mark(n, -1);\n    int timer = 0;\n\n    auto add_singleton = [&](int\
    \ vertex) {\n        const int component = result.component_count();\n       \
    \ result.components.push_back(std::vector<int>(1, vertex));\n        result.edge_components.emplace_back();\n\
    \        result.vertex_components[vertex].push_back(component);\n    };\n\n  \
    \  auto extract_component = [&](int stopping_edge) {\n        const int component\
    \ = result.component_count();\n        result.components.emplace_back();\n   \
    \     result.edge_components.emplace_back();\n        std::vector<int>& vertices\
    \ = result.components.back();\n        std::vector<int>& edges = result.edge_components.back();\n\
    \n        while (true) {\n            assert(!edge_stack.empty());\n         \
    \   const int edge_id = edge_stack.back();\n            edge_stack.pop_back();\n\
    \            edges.push_back(edge_id);\n            result.component_of_edge[edge_id]\
    \ = component;\n\n            const int endpoints[2] = {edge_from[edge_id], edge_to[edge_id]};\n\
    \            for (int vertex : endpoints) {\n                if (vertex_mark[vertex]\
    \ == component) continue;\n                vertex_mark[vertex] = component;\n\
    \                vertices.push_back(vertex);\n            }\n            if (edge_id\
    \ == stopping_edge) break;\n        }\n        for (int vertex : vertices) {\n\
    \            result.vertex_components[vertex].push_back(component);\n        }\n\
    \    };\n\n    for (int root = 0; root < n; root++) {\n        if (result.ord[root]\
    \ != -1) continue;\n        if (alive_degree[root] == 0) {\n            result.ord[root]\
    \ = result.low[root] = timer++;\n            add_singleton(root);\n          \
    \  continue;\n        }\n\n        result.ord[root] = result.low[root] = timer++;\n\
    \        dfs_stack.push_back(root);\n        while (!dfs_stack.empty()) {\n  \
    \          const int vertex = dfs_stack.back();\n            if (next_edge[vertex]\
    \ < int(graph[vertex].size())) {\n                const Edge<T>& edge = graph[vertex][next_edge[vertex]++];\n\
    \                if (!edge.alive || edge.id == parent_edge[vertex]) continue;\n\
    \                const int to = edge.to;\n                if (result.ord[to] ==\
    \ -1) {\n                    parent[to] = vertex;\n                    parent_edge[to]\
    \ = edge.id;\n                    edge_stack.push_back(edge.id);\n           \
    \         result.ord[to] = result.low[to] = timer++;\n                    dfs_stack.push_back(to);\n\
    \                } else if (result.ord[to] < result.ord[vertex]) {\n         \
    \           edge_stack.push_back(edge.id);\n                    if (result.ord[to]\
    \ < result.low[vertex]) {\n                        result.low[vertex] = result.ord[to];\n\
    \                    }\n                }\n                continue;\n       \
    \     }\n\n            dfs_stack.pop_back();\n            const int parent_vertex\
    \ = parent[vertex];\n            if (parent_vertex == -1) {\n                assert(edge_stack.empty());\n\
    \                continue;\n            }\n            if (result.low[vertex]\
    \ < result.low[parent_vertex]) {\n                result.low[parent_vertex] =\
    \ result.low[vertex];\n            }\n            if (result.ord[parent_vertex]\
    \ <= result.low[vertex]) {\n                extract_component(parent_edge[vertex]);\n\
    \            }\n        }\n    }\n\n    for (int vertex = 0; vertex < n; vertex++)\
    \ {\n        if (result.is_articulation(vertex)) result.articulation.push_back(vertex);\n\
    \    }\n    return result;\n}\n\n}  // namespace graph\n}  // namespace m1une\n\
    \n\n#line 8 \"graph/block_cut_tree.hpp\"\n\nnamespace m1une {\nnamespace graph\
    \ {\n\nstruct BlockCutTreeResult {\n    std::vector<std::vector<int>> forest;\n\
    \    std::vector<int> node_of_block;\n    std::vector<int> node_of_articulation;\n\
    \    std::vector<int> node_of_vertex;\n    std::vector<int> block_of_node;\n \
    \   std::vector<int> articulation_of_node;\n\n    int node_count() const {\n \
    \       return int(forest.size());\n    }\n\n    int block_count() const {\n \
    \       return int(node_of_block.size());\n    }\n\n    bool is_block_node(int\
    \ node) const {\n        assert(0 <= node && node < node_count());\n        return\
    \ block_of_node[node] != -1;\n    }\n\n    bool is_articulation_node(int node)\
    \ const {\n        assert(0 <= node && node < node_count());\n        return articulation_of_node[node]\
    \ != -1;\n    }\n};\n\n// Builds the block-cut forest of a biconnected-components\
    \ decomposition.\n// Block nodes have IDs [0, block_count); articulation nodes\
    \ follow them.\ninline BlockCutTreeResult block_cut_tree(\n    const BiconnectedComponentsResult&\
    \ biconnected\n) {\n    const int vertex_count = int(biconnected.vertex_components.size());\n\
    \    const int block_count = biconnected.component_count();\n\n    BlockCutTreeResult\
    \ result;\n    result.node_of_block.resize(block_count);\n    result.node_of_articulation.assign(vertex_count,\
    \ -1);\n    result.node_of_vertex.assign(vertex_count, -1);\n    result.forest.resize(block_count);\n\
    \    result.block_of_node.resize(block_count);\n    result.articulation_of_node.assign(block_count,\
    \ -1);\n    for (int block = 0; block < block_count; block++) {\n        result.node_of_block[block]\
    \ = block;\n        result.block_of_node[block] = block;\n    }\n\n    for (int\
    \ vertex = 0; vertex < vertex_count; vertex++) {\n        const std::vector<int>&\
    \ blocks = biconnected.vertex_components[vertex];\n        assert(!blocks.empty());\n\
    \        if (blocks.size() == 1) {\n            assert(0 <= blocks[0] && blocks[0]\
    \ < block_count);\n            result.node_of_vertex[vertex] = result.node_of_block[blocks[0]];\n\
    \            continue;\n        }\n\n        const int node = result.node_count();\n\
    \        result.node_of_articulation[vertex] = node;\n        result.node_of_vertex[vertex]\
    \ = node;\n        result.forest.emplace_back();\n        result.block_of_node.push_back(-1);\n\
    \        result.articulation_of_node.push_back(vertex);\n        for (int block\
    \ : blocks) {\n            assert(0 <= block && block < block_count);\n      \
    \      const int block_node = result.node_of_block[block];\n            result.forest[node].push_back(block_node);\n\
    \            result.forest[block_node].push_back(node);\n        }\n    }\n  \
    \  return result;\n}\n\ntemplate <class T>\nBlockCutTreeResult block_cut_tree(const\
    \ Graph<T>& graph) {\n    return block_cut_tree(biconnected_components(graph));\n\
    }\n\n}  // namespace graph\n}  // namespace m1une\n\n\n#line 1 \"graph/tree/lca.hpp\"\
    \n\n\n\n#line 8 \"graph/tree/lca.hpp\"\n#include <optional>\n#line 11 \"graph/tree/lca.hpp\"\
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
    \  }\n};\n\n}  // namespace tree\n}  // namespace m1une\n\n\n#line 1 \"graph/two_edge_connected_components.hpp\"\
    \n\n\n\n#line 6 \"graph/two_edge_connected_components.hpp\"\n\n#line 8 \"graph/two_edge_connected_components.hpp\"\
    \n\nnamespace m1une {\nnamespace graph {\n\nstruct TwoEdgeConnectedBridge {\n\
    \    int from;\n    int to;\n    int edge_id;\n};\n\nstruct TwoEdgeConnectedComponentsResult\
    \ {\n    std::vector<std::vector<int>> components;\n    std::vector<int> component_of_vertex;\n\
    \    std::vector<int> bridge_ids;\n    std::vector<char> bridge;\n    std::vector<TwoEdgeConnectedBridge>\
    \ bridge_forest_edges;\n    std::vector<int> ord;\n    std::vector<int> low;\n\
    \n    int component_count() const {\n        return int(components.size());\n\
    \    }\n\n    bool same(int first, int second) const {\n        assert(0 <= first\
    \ && first < int(component_of_vertex.size()));\n        assert(0 <= second &&\
    \ second < int(component_of_vertex.size()));\n        return component_of_vertex[first]\
    \ == component_of_vertex[second];\n    }\n\n    bool is_bridge(int edge_id) const\
    \ {\n        assert(0 <= edge_id && edge_id < int(bridge.size()));\n        return\
    \ bridge[edge_id];\n    }\n};\n\n// Removes every active bridge and returns the\
    \ remaining connected components.\n// The first lowlink traversal and the component\
    \ traversal are both iterative.\ntemplate <class T>\nTwoEdgeConnectedComponentsResult\
    \ two_edge_connected_components(\n    const Graph<T>& graph\n) {\n    const int\
    \ n = graph.size();\n    const int edge_count = graph.edge_count();\n\n    TwoEdgeConnectedComponentsResult\
    \ result;\n    result.component_of_vertex.assign(n, -1);\n    result.bridge.assign(edge_count,\
    \ false);\n    result.ord.assign(n, -1);\n    result.low.assign(n, -1);\n\n  \
    \  std::vector<int> edge_from(edge_count, -1);\n    std::vector<int> edge_to(edge_count,\
    \ -1);\n    std::vector<int> incidence_count(edge_count, 0);\n    for (int vertex\
    \ = 0; vertex < n; vertex++) {\n        for (const Edge<T>& edge : graph[vertex])\
    \ {\n            if (!edge.alive) continue;\n            assert(0 <= edge.id &&\
    \ edge.id < edge_count);\n            if (incidence_count[edge.id] == 0) {\n \
    \               edge_from[edge.id] = edge.from;\n                edge_to[edge.id]\
    \ = edge.to;\n            }\n            incidence_count[edge.id]++;\n       \
    \ }\n    }\n#ifndef NDEBUG\n    for (int edge_id = 0; edge_id < edge_count; edge_id++)\
    \ {\n        if (incidence_count[edge_id] != 0) assert(incidence_count[edge_id]\
    \ == 2);\n    }\n#endif\n\n    std::vector<int> parent(n, -1);\n    std::vector<int>\
    \ parent_edge(n, -1);\n    std::vector<int> next_edge(n, 0);\n    std::vector<int>\
    \ stack;\n    int timer = 0;\n\n    for (int root = 0; root < n; root++) {\n \
    \       if (result.ord[root] != -1) continue;\n        result.ord[root] = result.low[root]\
    \ = timer++;\n        stack.push_back(root);\n        while (!stack.empty()) {\n\
    \            const int vertex = stack.back();\n            if (next_edge[vertex]\
    \ < int(graph[vertex].size())) {\n                const Edge<T>& edge = graph[vertex][next_edge[vertex]++];\n\
    \                if (!edge.alive || edge.id == parent_edge[vertex]) continue;\n\
    \                const int to = edge.to;\n                if (result.ord[to] ==\
    \ -1) {\n                    parent[to] = vertex;\n                    parent_edge[to]\
    \ = edge.id;\n                    result.ord[to] = result.low[to] = timer++;\n\
    \                    stack.push_back(to);\n                } else if (result.ord[to]\
    \ < result.low[vertex]) {\n                    result.low[vertex] = result.ord[to];\n\
    \                }\n                continue;\n            }\n\n            stack.pop_back();\n\
    \            const int parent_vertex = parent[vertex];\n            if (parent_vertex\
    \ == -1) continue;\n            if (result.low[vertex] < result.low[parent_vertex])\
    \ {\n                result.low[parent_vertex] = result.low[vertex];\n       \
    \     }\n            if (result.ord[parent_vertex] < result.low[vertex]) {\n \
    \               result.bridge[parent_edge[vertex]] = true;\n            }\n  \
    \      }\n    }\n\n    for (int root = 0; root < n; root++) {\n        if (result.component_of_vertex[root]\
    \ != -1) continue;\n        const int component = result.component_count();\n\
    \        result.components.emplace_back();\n        result.component_of_vertex[root]\
    \ = component;\n        stack.push_back(root);\n        while (!stack.empty())\
    \ {\n            const int vertex = stack.back();\n            stack.pop_back();\n\
    \            result.components.back().push_back(vertex);\n            for (const\
    \ Edge<T>& edge : graph[vertex]) {\n                if (!edge.alive || result.bridge[edge.id])\
    \ continue;\n                if (result.component_of_vertex[edge.to] != -1) continue;\n\
    \                result.component_of_vertex[edge.to] = component;\n          \
    \      stack.push_back(edge.to);\n            }\n        }\n    }\n\n    for (int\
    \ edge_id = 0; edge_id < edge_count; edge_id++) {\n        if (!result.bridge[edge_id])\
    \ continue;\n        result.bridge_ids.push_back(edge_id);\n        const int\
    \ first_component = result.component_of_vertex[edge_from[edge_id]];\n        const\
    \ int second_component = result.component_of_vertex[edge_to[edge_id]];\n     \
    \   assert(first_component != second_component);\n        result.bridge_forest_edges.push_back(\n\
    \            TwoEdgeConnectedBridge{first_component, second_component, edge_id});\n\
    \    }\n    return result;\n}\n\n}  // namespace graph\n}  // namespace m1une\n\
    \n\n#line 11 \"graph/removal_connectivity.hpp\"\n\nnamespace m1une::graph {\n\n\
    class VertexRemovalConnectivity {\n    std::vector<int> node, cut;\n    tree::Lca<>\
    \ index;\n\n    template <class T>\n    static BlockCutTreeResult decompose(const\
    \ Graph<T>& g) {\n        // Only the block-cut decomposition requires a loop-free\
    \ input.\n        for (int u = 0; u < g.size(); ++u) {\n            for (const\
    \ auto& e : g[u]) if (e.alive && e.to == u) {\n                Graph<> simple(g.size());\n\
    \                for (int v = 0; v < g.size(); ++v) {\n                    for\
    \ (const auto& f : g[v]) {\n                        if (f.alive && v < f.to) simple.add_edge(v,\
    \ f.to);\n                    }\n                }\n                return block_cut_tree(simple);\n\
    \            }\n        }\n        return block_cut_tree(g);\n    }\n\npublic:\n\
    \    template <class T>\n    explicit VertexRemovalConnectivity(const Graph<T>&\
    \ g)\n        : VertexRemovalConnectivity(decompose(g)) {}\n\n    explicit VertexRemovalConnectivity(BlockCutTreeResult\
    \ blocks)\n        : node(std::move(blocks.node_of_vertex)), cut(std::move(blocks.node_of_articulation))\
    \ {\n        // Attach one node of each tree to a virtual root. Paths between\n\
    \        // different original components are exactly those with this LCA.\n \
    \       int root = blocks.node_count();\n        Graph<> forest(root + 1);\n \
    \       std::vector<char> seen(root);\n        std::vector<int> stack;\n     \
    \   for (int s = 0; s < root; ++s) {\n            if (seen[s]) continue;\n   \
    \         forest.add_edge(root, s);\n            seen[s] = true;\n           \
    \ stack.push_back(s);\n            while (!stack.empty()) {\n                int\
    \ u = stack.back();\n                stack.pop_back();\n                for (int\
    \ v : blocks.forest[u]) if (!seen[v]) {\n                    seen[v] = true;\n\
    \                    forest.add_edge(u, v);\n                    stack.push_back(v);\n\
    \                }\n            }\n        }\n        blocks = BlockCutTreeResult();\n\
    \        index.build(forest, root);\n    }\n\n    bool connected_without_vertex(int\
    \ u, int v, int x) const {\n        assert(0 <= u && u < int(node.size()));\n\
    \        assert(0 <= v && v < int(node.size()));\n        assert(0 <= x && x <\
    \ int(node.size()));\n        if (u == x || v == x) return false;\n        int\
    \ a = node[u], b = node[v];\n        if (index.lca(a, b) == index.root) return\
    \ false;\n        return cut[x] == -1 || !index.on_path(a, b, cut[x]);\n    }\n\
    };\n\nclass EdgeRemovalConnectivity {\n    std::vector<int> node, child, root,\
    \ tin, tout;\n\n    bool contains(int x, int v) const {\n        return tin[x]\
    \ <= tin[v] && tin[v] < tout[x];\n    }\n\npublic:\n    template <class T>\n \
    \   explicit EdgeRemovalConnectivity(const Graph<T>& g)\n        : EdgeRemovalConnectivity(two_edge_connected_components(g))\
    \ {}\n\n    explicit EdgeRemovalConnectivity(const TwoEdgeConnectedComponentsResult&\
    \ blocks)\n        : node(blocks.component_of_vertex), child(blocks.bridge.size(),\
    \ -1),\n          root(blocks.component_count(), -1), tin(root.size()), tout(root.size())\
    \ {\n        std::vector<std::vector<std::pair<int, int>>> adj(root.size());\n\
    \        for (auto [a, b, id] : blocks.bridge_forest_edges) {\n            adj[a].emplace_back(b,\
    \ id);\n            adj[b].emplace_back(a, id);\n        }\n        std::vector<int>\
    \ stack;\n        int timer = 0;\n        for (int s = 0; s < int(root.size());\
    \ ++s) {\n            if (root[s] != -1) continue;\n            root[s] = s;\n\
    \            stack.push_back(s);\n            while (!stack.empty()) {\n     \
    \           int u = stack.back();\n                stack.pop_back();\n       \
    \         if (u < 0) {\n                    tout[~u] = timer;\n              \
    \      continue;\n                }\n                tin[u] = timer++;\n     \
    \           stack.push_back(~u);\n                for (auto [v, id] : adj[u])\
    \ if (root[v] == -1) {\n                    root[v] = s;\n                   \
    \ child[id] = v;\n                    stack.push_back(v);\n                }\n\
    \            }\n        }\n    }\n\n    bool connected_without_edge(int u, int\
    \ v, int id) const {\n        assert(0 <= u && u < int(node.size()));\n      \
    \  assert(0 <= v && v < int(node.size()));\n        assert(0 <= id && id < int(child.size()));\n\
    \        int a = node[u], b = node[v], x = child[id];\n        if (root[a] !=\
    \ root[b]) return false;\n        return x == -1 || contains(x, a) == contains(x,\
    \ b);\n    }\n};\n\n}  // namespace m1une::graph\n\n\n"
  code: "#ifndef M1UNE_GRAPH_REMOVAL_CONNECTIVITY_HPP\n#define M1UNE_GRAPH_REMOVAL_CONNECTIVITY_HPP\
    \ 1\n\n#include <cassert>\n#include <utility>\n#include <vector>\n\n#include \"\
    block_cut_tree.hpp\"\n#include \"tree/lca.hpp\"\n#include \"two_edge_connected_components.hpp\"\
    \n\nnamespace m1une::graph {\n\nclass VertexRemovalConnectivity {\n    std::vector<int>\
    \ node, cut;\n    tree::Lca<> index;\n\n    template <class T>\n    static BlockCutTreeResult\
    \ decompose(const Graph<T>& g) {\n        // Only the block-cut decomposition\
    \ requires a loop-free input.\n        for (int u = 0; u < g.size(); ++u) {\n\
    \            for (const auto& e : g[u]) if (e.alive && e.to == u) {\n        \
    \        Graph<> simple(g.size());\n                for (int v = 0; v < g.size();\
    \ ++v) {\n                    for (const auto& f : g[v]) {\n                 \
    \       if (f.alive && v < f.to) simple.add_edge(v, f.to);\n                 \
    \   }\n                }\n                return block_cut_tree(simple);\n   \
    \         }\n        }\n        return block_cut_tree(g);\n    }\n\npublic:\n\
    \    template <class T>\n    explicit VertexRemovalConnectivity(const Graph<T>&\
    \ g)\n        : VertexRemovalConnectivity(decompose(g)) {}\n\n    explicit VertexRemovalConnectivity(BlockCutTreeResult\
    \ blocks)\n        : node(std::move(blocks.node_of_vertex)), cut(std::move(blocks.node_of_articulation))\
    \ {\n        // Attach one node of each tree to a virtual root. Paths between\n\
    \        // different original components are exactly those with this LCA.\n \
    \       int root = blocks.node_count();\n        Graph<> forest(root + 1);\n \
    \       std::vector<char> seen(root);\n        std::vector<int> stack;\n     \
    \   for (int s = 0; s < root; ++s) {\n            if (seen[s]) continue;\n   \
    \         forest.add_edge(root, s);\n            seen[s] = true;\n           \
    \ stack.push_back(s);\n            while (!stack.empty()) {\n                int\
    \ u = stack.back();\n                stack.pop_back();\n                for (int\
    \ v : blocks.forest[u]) if (!seen[v]) {\n                    seen[v] = true;\n\
    \                    forest.add_edge(u, v);\n                    stack.push_back(v);\n\
    \                }\n            }\n        }\n        blocks = BlockCutTreeResult();\n\
    \        index.build(forest, root);\n    }\n\n    bool connected_without_vertex(int\
    \ u, int v, int x) const {\n        assert(0 <= u && u < int(node.size()));\n\
    \        assert(0 <= v && v < int(node.size()));\n        assert(0 <= x && x <\
    \ int(node.size()));\n        if (u == x || v == x) return false;\n        int\
    \ a = node[u], b = node[v];\n        if (index.lca(a, b) == index.root) return\
    \ false;\n        return cut[x] == -1 || !index.on_path(a, b, cut[x]);\n    }\n\
    };\n\nclass EdgeRemovalConnectivity {\n    std::vector<int> node, child, root,\
    \ tin, tout;\n\n    bool contains(int x, int v) const {\n        return tin[x]\
    \ <= tin[v] && tin[v] < tout[x];\n    }\n\npublic:\n    template <class T>\n \
    \   explicit EdgeRemovalConnectivity(const Graph<T>& g)\n        : EdgeRemovalConnectivity(two_edge_connected_components(g))\
    \ {}\n\n    explicit EdgeRemovalConnectivity(const TwoEdgeConnectedComponentsResult&\
    \ blocks)\n        : node(blocks.component_of_vertex), child(blocks.bridge.size(),\
    \ -1),\n          root(blocks.component_count(), -1), tin(root.size()), tout(root.size())\
    \ {\n        std::vector<std::vector<std::pair<int, int>>> adj(root.size());\n\
    \        for (auto [a, b, id] : blocks.bridge_forest_edges) {\n            adj[a].emplace_back(b,\
    \ id);\n            adj[b].emplace_back(a, id);\n        }\n        std::vector<int>\
    \ stack;\n        int timer = 0;\n        for (int s = 0; s < int(root.size());\
    \ ++s) {\n            if (root[s] != -1) continue;\n            root[s] = s;\n\
    \            stack.push_back(s);\n            while (!stack.empty()) {\n     \
    \           int u = stack.back();\n                stack.pop_back();\n       \
    \         if (u < 0) {\n                    tout[~u] = timer;\n              \
    \      continue;\n                }\n                tin[u] = timer++;\n     \
    \           stack.push_back(~u);\n                for (auto [v, id] : adj[u])\
    \ if (root[v] == -1) {\n                    root[v] = s;\n                   \
    \ child[id] = v;\n                    stack.push_back(v);\n                }\n\
    \            }\n        }\n    }\n\n    bool connected_without_edge(int u, int\
    \ v, int id) const {\n        assert(0 <= u && u < int(node.size()));\n      \
    \  assert(0 <= v && v < int(node.size()));\n        assert(0 <= id && id < int(child.size()));\n\
    \        int a = node[u], b = node[v], x = child[id];\n        if (root[a] !=\
    \ root[b]) return false;\n        return x == -1 || contains(x, a) == contains(x,\
    \ b);\n    }\n};\n\n}  // namespace m1une::graph\n\n#endif  // M1UNE_GRAPH_REMOVAL_CONNECTIVITY_HPP\n"
  dependsOn:
  - graph/block_cut_tree.hpp
  - graph/biconnected_components.hpp
  - graph/graph.hpp
  - graph/tree/lca.hpp
  - ds/range_query/linear_rmq.hpp
  - graph/graph.hpp
  - graph/tree/detail/path_sum.hpp
  - graph/two_edge_connected_components.hpp
  isVerificationFile: false
  path: graph/removal_connectivity.hpp
  requiredBy:
  - graph/undirected.hpp
  - graph/all.hpp
  timestamp: '2026-12-24 15:15:53+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/graph_algorithms.test.cpp
  - verify/graph/two_edge_connected_components.test.cpp
  - verify/graph/biconnected_components.test.cpp
documentation_of: graph/removal_connectivity.hpp
layout: document
title: Connectivity after a single deletion
---

## Overview

Build either index for an undirected graph with `add_edge`. Every query deletes one item independently in the original graph. The indices own a snapshot and ignore disabled edges. Disconnected graphs, parallel edges and loops are allowed. Construction uses $O(N+M)$ space.

The vertex index locates cut vertices on paths of a [block-cut forest](https://m1une.github.io/m1une_library/graph/block_cut_tree.hpp). The graph constructor removes self-loops before decomposition. The edge index uses subtree intervals of the [bridge forest](https://m1une.github.io/m1une_library/graph/two_edge_connected_components.hpp).

## Methods

| Signature | Behavior | Time |
| --- | --- | --- |
| `explicit VertexRemovalConnectivity(const Graph<T>& g)` | Build the vertex index. | $O(N+M)$ |
| `explicit VertexRemovalConnectivity(BlockCutTreeResult blocks)` | Reuse a block-cut forest. Move it to avoid copying. | $O(N)$ |
| `bool connected_without_vertex(int u, int v, int x) const` | Test connectivity after deleting `x`. False if either endpoint equals `x`. | $O(1)$ |
| `explicit EdgeRemovalConnectivity(const Graph<T>& g)` | Build the edge index. | $O(N+M)$ |
| `explicit EdgeRemovalConnectivity(const TwoEdgeConnectedComponentsResult& blocks)` | Reuse an existing decomposition. | $O(N+M)$ |
| `bool connected_without_edge(int u, int v, int id) const` | Delete exactly the given original edge ID. An inactive edge has no effect. | $O(1)$ |

## Example

<!-- verify-run -->
```cpp
#include "graph/removal_connectivity.hpp"
#include <cassert>
int main() {
    using namespace m1une::graph;
    Graph<> g(4);
    int a = g.add_edge(0, 1);
    g.add_edge(0, 1);
    int b = g.add_edge(1, 2);
    VertexRemovalConnectivity vertices(g);
    EdgeRemovalConnectivity edges(g);
    assert(!vertices.connected_without_vertex(0, 2, 1));
    assert(vertices.connected_without_vertex(0, 2, 3));
    assert(edges.connected_without_edge(0, 2, a));
    assert(!edges.connected_without_edge(0, 2, b));
}
```
