---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/dsu/dsu.hpp
    title: DSU (Disjoint Set Union)
  - icon: ':heavy_check_mark:'
    path: ds/range_query/linear_rmq.hpp
    title: Linear RMQ
  - icon: ':heavy_check_mark:'
    path: graph/graph.hpp
    title: Graph
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: graph/all.hpp
    title: Graph All
  - icon: ':heavy_check_mark:'
    path: graph/undirected.hpp
    title: Undirected Graph Algorithms
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/graph/graph_algorithms.test.cpp
    title: verify/graph/graph_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/kruskal_reconstruction_tree.test.cpp
    title: verify/graph/kruskal_reconstruction_tree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/range_edge_graph.test.cpp
    title: verify/graph/range_edge_graph.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"graph/kruskal_reconstruction_tree.hpp\"\n\n\n\n#include\
    \ <algorithm>\n#include <cassert>\n#include <limits>\n#include <numeric>\n#include\
    \ <optional>\n#include <utility>\n#include <vector>\n\n#line 1 \"ds/dsu/dsu.hpp\"\
    \n\n\n\n#line 8 \"ds/dsu/dsu.hpp\"\n\nnamespace m1une {\nnamespace ds {\n\nstruct\
    \ Dsu {\n   private:\n    int _n;\n    // parent_or_size[i] is the parent of i\
    \ if it's >= 0.\n    // If it's < 0, then i is a root and -parent_or_size[i] is\
    \ the size of the group.\n    std::vector<int> parent_or_size;\n\n    // Returns\
    \ {new leader, absorbed leader}. The absorbed leader is -1 when\n    // both vertices\
    \ already belong to the same component.\n    std::pair<int, int> merge_leaders(int\
    \ a, int b) {\n        int x = leader(a), y = leader(b);\n        if (x == y)\
    \ return {x, -1};\n        if (-parent_or_size[x] < -parent_or_size[y]) std::swap(x,\
    \ y);\n        parent_or_size[x] += parent_or_size[y];\n        parent_or_size[y]\
    \ = x;\n        return {x, y};\n    }\n\n   public:\n    Dsu() : _n(0) {}\n  \
    \  explicit Dsu(int n) : _n(n), parent_or_size(n, -1) {}\n\n    // Merges the\
    \ group containing 'a' with the group containing 'b'.\n    // Returns the leader\
    \ of the merged group.\n    int merge(int a, int b) {\n        return merge_leaders(a,\
    \ b).first;\n    }\n\n    // Invokes callback(new_leader, absorbed_leader) after\
    \ an actual merge.\n    // Returns the leader of the merged group.\n    template\
    \ <class Callback>\n    int merge(int a, int b, Callback&& callback) {\n     \
    \   std::pair<int, int> merged = merge_leaders(a, b);\n        if (merged.second\
    \ != -1) callback(merged.first, merged.second);\n        return merged.first;\n\
    \    }\n\n    // Returns true if 'a' and 'b' belong to the same group.\n    bool\
    \ same(int a, int b) {\n        return leader(a) == leader(b);\n    }\n\n    //\
    \ Returns the leader (representative) of the group containing 'a'.\n    int leader(int\
    \ a) {\n        if (parent_or_size[a] < 0) return a;\n        // Path compression\n\
    \        return parent_or_size[a] = leader(parent_or_size[a]);\n    }\n\n    //\
    \ Returns the size of the group containing 'a'.\n    int size(int a) {\n     \
    \   return -parent_or_size[leader(a)];\n    }\n\n    // Returns a list of all\
    \ groups, where each group is a vector of its elements.\n    std::vector<std::vector<int>>\
    \ groups() {\n        std::vector<int> leader_buf(_n), group_size(_n);\n     \
    \   for (int i = 0; i < _n; i++) {\n            leader_buf[i] = leader(i);\n \
    \           group_size[leader_buf[i]]++;\n        }\n        std::vector<std::vector<int>>\
    \ result(_n);\n        for (int i = 0; i < _n; i++) {\n            result[i].reserve(group_size[i]);\n\
    \        }\n        for (int i = 0; i < _n; i++) {\n            result[leader_buf[i]].push_back(i);\n\
    \        }\n        result.erase(std::remove_if(result.begin(), result.end(),\
    \ [&](const std::vector<int>& v) { return v.empty(); }),\n                   \
    \  result.end());\n        return result;\n    }\n};\n\n}  // namespace ds\n}\
    \  // namespace m1une\n\n\n#line 1 \"ds/range_query/linear_rmq.hpp\"\n\n\n\n#include\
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
    \n\n#line 1 \"graph/graph.hpp\"\n\n\n\n#line 5 \"graph/graph.hpp\"\n#include <array>\n\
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
    \ namespace graph\n}  // namespace m1une\n\n\n#line 15 \"graph/kruskal_reconstruction_tree.hpp\"\
    \n\nnamespace m1une::graph {\n\n// Leaves are original vertices. Merge i creates\
    \ node n+i, even on ties.\ntemplate <class T = int>\nclass KruskalReconstructionTree\
    \ {\n   public:\n    struct Merge {\n        int left, right, edge_id;\n     \
    \   T weight;\n    };\n\n   private:\n    std::vector<Merge> _merges;\n    std::vector<int>\
    \ _order, _position;\n    m1une::ds::LinearRMQ<int> _boundaries;\n\n    void build_order(const\
    \ std::vector<int>& roots, const std::vector<int>& sizes) {\n        const int\
    \ n = size();\n        const int nodes = n + int(_merges.size());\n        std::vector<int>\
    \ start(nodes);\n        int next = 0;\n        for (int root : roots) {\n   \
    \         start[root] = next;\n            next += sizes[root];\n        }\n \
    \       // A split between consecutive leaves is labelled by their merge.\n  \
    \      // Negate IDs for range minima. Separate roots have no finite merge.\n\
    \        std::vector<int> boundaries(n ? n - 1 : 0, -nodes);\n        for (int\
    \ i = nodes - 1; i >= n; --i) {\n            const auto& merge = _merges[i - n];\n\
    \            start[merge.left] = start[i];\n            start[merge.right] = start[i]\
    \ + sizes[merge.left];\n            boundaries[start[merge.right] - 1] = -i;\n\
    \        }\n        for (int v = 0; v < n; ++v) {\n            _position[v] =\
    \ start[v];\n            _order[start[v]] = v;\n        }\n        _boundaries\
    \ = m1une::ds::LinearRMQ<int>(std::move(boundaries));\n    }\n\n   public:\n \
    \   explicit KruskalReconstructionTree(const Graph<T>& graph)\n        : _order(graph.size()),\
    \ _position(graph.size()) {\n        const int n = size();\n        assert(n <=\
    \ std::numeric_limits<int>::max() / 2);\n        std::vector<int> sizes(n, 1),\
    \ roots;\n        sizes.reserve(2 * n);\n        {\n            auto edges = graph.edges();\n\
    \            std::sort(edges.begin(), edges.end(), [](const auto& a, const auto&\
    \ b) {\n                return a.cost < b.cost;\n            });\n           \
    \ m1une::ds::Dsu dsu(n);\n            std::vector<int> top(n);\n            std::iota(top.begin(),\
    \ top.end(), 0);\n            _merges.reserve(std::min(n, int(edges.size())));\n\
    \            for (const auto& e : edges) {\n                dsu.merge(e.from,\
    \ e.to, [&](int u, int v) {\n                    _merges.push_back({top[u], top[v],\
    \ e.id, e.cost});\n                    sizes.push_back(sizes[top[u]] + sizes[top[v]]);\n\
    \                    top[u] = int(sizes.size()) - 1;\n                });\n  \
    \          }\n            for (int v = 0; v < n; ++v) {\n                if (dsu.leader(v)\
    \ == v) roots.push_back(top[v]);\n            }\n        }\n        build_order(roots,\
    \ sizes);\n    }\n\n    int size() const { return int(_order.size()); }\n    const\
    \ std::vector<Merge>& merges() const { return _merges; }\n    const std::vector<int>&\
    \ order() const { return _order; }\n\n    int position(int v) const {\n      \
    \  assert(0 <= v && v < size());\n        return _position[v];\n    }\n\n    //\
    \ The latest split between two leaves is their lowest common ancestor.\n    int\
    \ connection_node(int u, int v) const {\n        int l = position(u), r = position(v);\n\
    \        if (l == r) return u;\n        if (l > r) std::swap(l, r);\n        const\
    \ int node = -_boundaries.prod(l, r);\n        return node == size() + int(_merges.size())\
    \ ? -1 : node;\n    }\n\n    std::optional<T> connection_weight(int u, int v)\
    \ const {\n        const int node = connection_node(u, v);\n        if (node <\
    \ size()) return std::nullopt;\n        return _merges[node - size()].weight;\n\
    \    }\n\n    bool connected(int u, int v, const T& limit) const {\n        const\
    \ int node = connection_node(u, v);\n        return node >= 0 && (u == v || !(limit\
    \ < _merges[node - size()].weight));\n    }\n\n    std::pair<int, int> component_range(int\
    \ v, const T& limit) const {\n        const int p = position(v);\n        int\
    \ l = 0, r = p;\n        while (l < r) {\n            const int mid = l + (r -\
    \ l) / 2;\n            if (connected(v, _order[mid], limit)) r = mid;\n      \
    \      else l = mid + 1;\n        }\n        const int first = l;\n        l =\
    \ p + 1;\n        r = size();\n        while (l < r) {\n            const int\
    \ mid = l + (r - l) / 2;\n            if (connected(v, _order[mid], limit)) l\
    \ = mid + 1;\n            else r = mid;\n        }\n        return {first, l};\n\
    \    }\n\n    int component_size(int v, const T& limit) const {\n        auto\
    \ [l, r] = component_range(v, limit);\n        return r - l;\n    }\n};\n\n} \
    \ // namespace m1une::graph\n\n\n"
  code: "#ifndef M1UNE_GRAPH_KRUSKAL_RECONSTRUCTION_TREE_HPP\n#define M1UNE_GRAPH_KRUSKAL_RECONSTRUCTION_TREE_HPP\
    \ 1\n\n#include <algorithm>\n#include <cassert>\n#include <limits>\n#include <numeric>\n\
    #include <optional>\n#include <utility>\n#include <vector>\n\n#include \"../ds/dsu/dsu.hpp\"\
    \n#include \"../ds/range_query/linear_rmq.hpp\"\n#include \"graph.hpp\"\n\nnamespace\
    \ m1une::graph {\n\n// Leaves are original vertices. Merge i creates node n+i,\
    \ even on ties.\ntemplate <class T = int>\nclass KruskalReconstructionTree {\n\
    \   public:\n    struct Merge {\n        int left, right, edge_id;\n        T\
    \ weight;\n    };\n\n   private:\n    std::vector<Merge> _merges;\n    std::vector<int>\
    \ _order, _position;\n    m1une::ds::LinearRMQ<int> _boundaries;\n\n    void build_order(const\
    \ std::vector<int>& roots, const std::vector<int>& sizes) {\n        const int\
    \ n = size();\n        const int nodes = n + int(_merges.size());\n        std::vector<int>\
    \ start(nodes);\n        int next = 0;\n        for (int root : roots) {\n   \
    \         start[root] = next;\n            next += sizes[root];\n        }\n \
    \       // A split between consecutive leaves is labelled by their merge.\n  \
    \      // Negate IDs for range minima. Separate roots have no finite merge.\n\
    \        std::vector<int> boundaries(n ? n - 1 : 0, -nodes);\n        for (int\
    \ i = nodes - 1; i >= n; --i) {\n            const auto& merge = _merges[i - n];\n\
    \            start[merge.left] = start[i];\n            start[merge.right] = start[i]\
    \ + sizes[merge.left];\n            boundaries[start[merge.right] - 1] = -i;\n\
    \        }\n        for (int v = 0; v < n; ++v) {\n            _position[v] =\
    \ start[v];\n            _order[start[v]] = v;\n        }\n        _boundaries\
    \ = m1une::ds::LinearRMQ<int>(std::move(boundaries));\n    }\n\n   public:\n \
    \   explicit KruskalReconstructionTree(const Graph<T>& graph)\n        : _order(graph.size()),\
    \ _position(graph.size()) {\n        const int n = size();\n        assert(n <=\
    \ std::numeric_limits<int>::max() / 2);\n        std::vector<int> sizes(n, 1),\
    \ roots;\n        sizes.reserve(2 * n);\n        {\n            auto edges = graph.edges();\n\
    \            std::sort(edges.begin(), edges.end(), [](const auto& a, const auto&\
    \ b) {\n                return a.cost < b.cost;\n            });\n           \
    \ m1une::ds::Dsu dsu(n);\n            std::vector<int> top(n);\n            std::iota(top.begin(),\
    \ top.end(), 0);\n            _merges.reserve(std::min(n, int(edges.size())));\n\
    \            for (const auto& e : edges) {\n                dsu.merge(e.from,\
    \ e.to, [&](int u, int v) {\n                    _merges.push_back({top[u], top[v],\
    \ e.id, e.cost});\n                    sizes.push_back(sizes[top[u]] + sizes[top[v]]);\n\
    \                    top[u] = int(sizes.size()) - 1;\n                });\n  \
    \          }\n            for (int v = 0; v < n; ++v) {\n                if (dsu.leader(v)\
    \ == v) roots.push_back(top[v]);\n            }\n        }\n        build_order(roots,\
    \ sizes);\n    }\n\n    int size() const { return int(_order.size()); }\n    const\
    \ std::vector<Merge>& merges() const { return _merges; }\n    const std::vector<int>&\
    \ order() const { return _order; }\n\n    int position(int v) const {\n      \
    \  assert(0 <= v && v < size());\n        return _position[v];\n    }\n\n    //\
    \ The latest split between two leaves is their lowest common ancestor.\n    int\
    \ connection_node(int u, int v) const {\n        int l = position(u), r = position(v);\n\
    \        if (l == r) return u;\n        if (l > r) std::swap(l, r);\n        const\
    \ int node = -_boundaries.prod(l, r);\n        return node == size() + int(_merges.size())\
    \ ? -1 : node;\n    }\n\n    std::optional<T> connection_weight(int u, int v)\
    \ const {\n        const int node = connection_node(u, v);\n        if (node <\
    \ size()) return std::nullopt;\n        return _merges[node - size()].weight;\n\
    \    }\n\n    bool connected(int u, int v, const T& limit) const {\n        const\
    \ int node = connection_node(u, v);\n        return node >= 0 && (u == v || !(limit\
    \ < _merges[node - size()].weight));\n    }\n\n    std::pair<int, int> component_range(int\
    \ v, const T& limit) const {\n        const int p = position(v);\n        int\
    \ l = 0, r = p;\n        while (l < r) {\n            const int mid = l + (r -\
    \ l) / 2;\n            if (connected(v, _order[mid], limit)) r = mid;\n      \
    \      else l = mid + 1;\n        }\n        const int first = l;\n        l =\
    \ p + 1;\n        r = size();\n        while (l < r) {\n            const int\
    \ mid = l + (r - l) / 2;\n            if (connected(v, _order[mid], limit)) l\
    \ = mid + 1;\n            else r = mid;\n        }\n        return {first, l};\n\
    \    }\n\n    int component_size(int v, const T& limit) const {\n        auto\
    \ [l, r] = component_range(v, limit);\n        return r - l;\n    }\n};\n\n} \
    \ // namespace m1une::graph\n\n#endif  // M1UNE_GRAPH_KRUSKAL_RECONSTRUCTION_TREE_HPP\n"
  dependsOn:
  - ds/dsu/dsu.hpp
  - ds/range_query/linear_rmq.hpp
  - graph/graph.hpp
  isVerificationFile: false
  path: graph/kruskal_reconstruction_tree.hpp
  requiredBy:
  - graph/undirected.hpp
  - graph/all.hpp
  timestamp: '2026-12-23 16:23:01+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/graph_algorithms.test.cpp
  - verify/graph/kruskal_reconstruction_tree.test.cpp
documentation_of: graph/kruskal_reconstruction_tree.hpp
layout: document
title: Kruskal Reconstruction Tree
---

## Overview

`m1une::graph::KruskalReconstructionTree<T>` answers two questions about
a fixed undirected graph. What is the smallest edge weight threshold that
connects two vertices? Which vertices are reachable from `v` if only edges
of weight at most `limit` may be used?

For an insertion history, use insertion times as edge weights. For ordinary
minimum spanning forests, [Kruskal](https://m1une.github.io/m1une_library/graph/kruskal.hpp)
returns the cost and selected edges directly.

## Requirements and behavior

`T` defaults to `int` and needs a strict weak ordering via `<`. Negative and
repeated weights, parallel edges, self-loops, isolated vertices and disconnected
graphs are allowed. Only active edges participate. The index is a snapshot.

Leaves `0` through `N-1` are the original vertices. Each successful union
creates node `N+i` with record `merges()[i]`. Its fields are `int left` and
`int right` (child node IDs), `int edge_id` (original edge ID) and `T weight`.
Equal-weight unions may appear in any order. Threshold queries include **all**
edges of weight equal to the limit.

## Methods

Let $N$ be the vertex count and $M$ the number of input edges. Construction
uses $O(N+M)$ temporary space and the index stores $O(N)$ values.

| Method | Result | Time |
| --- | --- | --- |
| `explicit KruskalReconstructionTree(const Graph<T>& graph)` | Builds the reconstruction forest and its query index. | $O(N+M\log(M+1))$ |
| `int size() const` | Original vertex count. | $O(1)$ |
| `const std::vector<Merge>& merges() const` | Merge records in construction order. | $O(1)$ |
| `const std::vector<int>& order() const` | Original vertices in leaf order. | $O(1)$ |
| `int position(int v) const` | Index of `v` in `order()`. | $O(1)$ |
| `int connection_node(int u, int v) const` | Lowest common ancestor, `u` if equal, or `-1` if disconnected. | $O(1)$ |
| `std::optional<T> connection_weight(int u, int v) const` | Minimum threshold. Returns `std::nullopt` for disconnected or identical vertices. | $O(1)$ |
| `bool connected(int u, int v, const T& limit) const` | Connectivity at this threshold. A vertex always reaches itself. | $O(1)$ |
| `std::pair<int, int> component_range(int v, const T& limit) const` | Half-open interval in `order()` containing exactly the component of `v`. | $O(\log N)$ |
| `int component_size(int v, const T& limit) const` | Number of original vertices in the component. | $O(\log N)$ |

The split between consecutive leaves is labelled with the ID of their merge.
The largest such ID between two leaves is their lowest common ancestor.
A [linear RMQ](https://m1une.github.io/m1une_library/ds/range_query/linear_rmq.hpp)
on negated IDs finds this merge. Binary search finds both ends of a component.

## Example

<!-- verify-run -->
```cpp
#include "graph/kruskal_reconstruction_tree.hpp"
#include "ds/segtree/segtree.hpp"
#include "monoid/add.hpp"
#include <cassert>

int main() {
    m1une::graph::Graph<> graph(4);
    graph.add_edge(0, 1, 2);
    graph.add_edge(1, 2, 5);
    graph.add_edge(0, 2, 8);
    m1une::graph::KruskalReconstructionTree tree(graph);
    assert(tree.connection_weight(0, 2) == 5);
    assert(!tree.connection_weight(0, 3));
    m1une::ds::Segtree<m1une::monoid::Add<int>> sums(4);
    for (int v = 0; v < 4; ++v) sums.set(tree.position(v), v + 1);
    auto [l, r] = tree.component_range(0, 2);
    assert(sums.prod(l, r) == 3);
    assert(tree.component_size(0, 5) == 3);
}
```
