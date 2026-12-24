---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/detail/persistent_point_index.hpp
    title: ds/detail/persistent_point_index.hpp
  - icon: ':heavy_check_mark:'
    path: ds/range_query/linear_rmq.hpp
    title: Linear RMQ
  - icon: ':heavy_check_mark:'
    path: ds/segtree/dynamic_segtree_common.hpp
    title: ds/segtree/dynamic_segtree_common.hpp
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
    path: verify/graph/tree/path_order_statistics.test.cpp
    title: verify/graph/tree/path_order_statistics.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/tree_algorithms.test.cpp
    title: verify/graph/tree/tree_algorithms.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"graph/tree/path_order_statistics.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <array>\n#include <cassert>\n#include <optional>\n#include <vector>\n\
    \n#line 1 \"ds/detail/persistent_point_index.hpp\"\n\n\n\n#line 5 \"ds/detail/persistent_point_index.hpp\"\
    \n#include <limits>\n\n#line 1 \"ds/segtree/dynamic_segtree_common.hpp\"\n\n\n\
    \n#line 5 \"ds/segtree/dynamic_segtree_common.hpp\"\n#include <bit>\n#line 7 \"\
    ds/segtree/dynamic_segtree_common.hpp\"\n#include <cstddef>\n#include <concepts>\n\
    #line 10 \"ds/segtree/dynamic_segtree_common.hpp\"\n#include <numeric>\n#include\
    \ <type_traits>\n#include <utility>\n#line 14 \"ds/segtree/dynamic_segtree_common.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\nnamespace detail {\n\n// Keep integer node\
    \ ids while growing without copying the whole tree.\n// The first block grows\
    \ on demand so even tiny trees stay inexpensive.\ntemplate <class Node>\nclass\
    \ DynamicNodeStorage {\n    static constexpr std::size_t block_size =\n      \
    \  std::max<std::size_t>(1, std::bit_floor(128 * 1024 / sizeof(Node)));\n    std::vector<std::vector<Node>>\
    \ blocks;\n    std::size_t count = 0;\n\n   public:\n    std::size_t size() const\
    \ { return count; }\n\n    Node& operator[](std::size_t id) {\n        return\
    \ blocks[id / block_size][id % block_size];\n    }\n\n    const Node& operator[](std::size_t\
    \ id) const {\n        return blocks[id / block_size][id % block_size];\n    }\n\
    \n    template <class... Args>\n    void emplace_back(Args&&... args) {\n    \
    \    std::size_t i = count / block_size;\n        if (i == blocks.size()) {\n\
    \            blocks.emplace_back();\n            if (i) blocks.back().reserve(block_size);\n\
    \        }\n        blocks[i].emplace_back(std::forward<Args>(args)...);\n   \
    \     ++count;\n    }\n\n    void reserve(std::size_t n) {\n        if (n <= count)\
    \ return;\n        std::size_t total = 1 + (n - 1) / block_size;\n        if (blocks.size()\
    \ < total) blocks.resize(total);\n        for (std::size_t i = count / block_size;\
    \ i < total; ++i) {\n            blocks[i].reserve(i == 0 && n < block_size ?\
    \ n : block_size);\n        }\n    }\n\n    // Keep the sentinel at index zero\
    \ and reuse allocated blocks.\n    void clear_nodes() {\n        for (std::size_t\
    \ i = (count - 1) / block_size; i > 0; --i) blocks[i].clear();\n        blocks[0].erase(blocks[0].begin()\
    \ + 1, blocks[0].end());\n        count = 1;\n    }\n};\n\ntemplate <std::integral\
    \ Index>\nusing dynamic_size_type = std::make_unsigned_t<Index>;\n\ntemplate <std::integral\
    \ Index>\nconstexpr dynamic_size_type<Index> dynamic_distance(Index left, Index\
    \ right) {\n    return static_cast<dynamic_size_type<Index>>(right) - static_cast<dynamic_size_type<Index>>(left);\n\
    }\n\ntemplate <class Monoid, class Size>\ntypename Monoid::value_type monoid_repeat(typename\
    \ Monoid::value_type value, Size count) {\n    typename Monoid::value_type result\
    \ = Monoid::id();\n    while (count != 0) {\n        if (count & 1) result = Monoid::op(result,\
    \ value);\n        count >>= 1;\n        if (count != 0) value = Monoid::op(value,\
    \ value);\n    }\n    return result;\n}\n\ntemplate <class ActedMonoid>\ntypename\
    \ ActedMonoid::value_type dynamic_mapping(\n    const typename ActedMonoid::operator_type&\
    \ f,\n    const typename ActedMonoid::value_type& value\n) {\n    using F = typename\
    \ ActedMonoid::operator_type;\n    using T = typename ActedMonoid::value_type;\n\
    \    if constexpr (requires(F g, T x, long long ord) { ActedMonoid::mapping(g,\
    \ x, ord); }) {\n        return ActedMonoid::mapping(f, value, 0);\n    } else\
    \ {\n        return ActedMonoid::mapping(f, value);\n    }\n}\n\ntemplate <class\
    \ ActedMonoid, class Size>\ntypename ActedMonoid::operator_type dynamic_shift(\n\
    \    const typename ActedMonoid::operator_type& f,\n    Size offset\n) {\n   \
    \ using F = typename ActedMonoid::operator_type;\n    if constexpr (requires(F\
    \ g, long long ord) { ActedMonoid::op_shift(g, ord); }) {\n        assert(offset\
    \ <= static_cast<Size>(std::numeric_limits<long long>::max()));\n        return\
    \ ActedMonoid::op_shift(f, static_cast<long long>(offset));\n    } else {\n  \
    \      return f;\n    }\n}\n\ntemplate <class Monoid, std::integral Index>\nclass\
    \ UniformMonoidDomain {\n   public:\n    using T = typename Monoid::value_type;\n\
    \    using size_type = dynamic_size_type<Index>;\n\n   private:\n    struct Level\
    \ {\n        size_type small_length;\n        T small_value;\n        T large_value;\n\
    \    };\n\n    Index _left;\n    Index _right;\n    T _initial_value;\n    std::vector<Level>\
    \ _levels;\n\n   public:\n    UniformMonoidDomain(Index left, Index right, T initial_value)\n\
    \        : _left(left), _right(right), _initial_value(std::move(initial_value))\
    \ {\n        assert(left <= right);\n        size_type n = size();\n        constexpr\
    \ int digits = std::numeric_limits<size_type>::digits;\n        _levels.reserve(digits\
    \ + 1);\n        for (int depth = 0; depth <= digits; depth++) {\n           \
    \ size_type small = depth == digits ? 0 : n >> depth;\n            size_type large\
    \ = small;\n            if (depth != 0) {\n                bool has_remainder;\n\
    \                if (depth == digits) {\n                    has_remainder = n\
    \ != 0;\n                } else {\n                    size_type mask = (size_type(1)\
    \ << depth) - 1;\n                    has_remainder = (n & mask) != 0;\n     \
    \           }\n                if (has_remainder) large++;\n            }\n  \
    \          _levels.push_back(Level{\n                small,\n                monoid_repeat<Monoid>(_initial_value,\
    \ small),\n                monoid_repeat<Monoid>(_initial_value, large),\n   \
    \         });\n        }\n    }\n\n    Index left_bound() const {\n        return\
    \ _left;\n    }\n\n    Index right_bound() const {\n        return _right;\n \
    \   }\n\n    size_type size() const {\n        return dynamic_distance(_left,\
    \ _right);\n    }\n\n    bool empty() const {\n        return _left == _right;\n\
    \    }\n\n    const T& initial_value() const {\n        return _initial_value;\n\
    \    }\n\n    const T& default_product(int depth, Index left, Index right) const\
    \ {\n        assert(0 <= depth && depth < int(_levels.size()));\n        const\
    \ Level& level = _levels[depth];\n        size_type length = dynamic_distance(left,\
    \ right);\n        if (length == level.small_length) return level.small_value;\n\
    \        assert(length == level.small_length + 1);\n        return level.large_value;\n\
    \    }\n};\n\n}  // namespace detail\n}  // namespace ds\n}  // namespace m1une\n\
    \n\n#line 8 \"ds/detail/persistent_point_index.hpp\"\n\nnamespace m1une::ds::detail\
    \ {\n\n// Append-only path copying. Node 0 represents an untouched interval of\
    \ zeros.\nclass PersistentPointIndex {\n    struct Node {\n        int left =\
    \ 0, right = 0, value = 0;\n    };\n    DynamicNodeStorage<Node> nodes;\n\n  \
    \ public:\n    PersistentPointIndex() { nodes.emplace_back(); }\n\n    const Node&\
    \ operator[](int id) const { return nodes[id]; }\n\n    template <class Update,\
    \ class Merge>\n    int update(int root, int l, int r, int pos, Update leaf, Merge\
    \ merge) {\n        Node node = nodes[root];\n        if (r - l == 1) {\n    \
    \        node.value = leaf(node.value);\n        } else {\n            const int\
    \ mid = l + (r - l) / 2;\n            if (pos < mid) node.left = update(node.left,\
    \ l, mid, pos, leaf, merge);\n            else node.right = update(node.right,\
    \ mid, r, pos, leaf, merge);\n            node.value = merge(nodes[node.left].value,\
    \ nodes[node.right].value);\n        }\n        assert(nodes.size() < std::numeric_limits<int>::max());\n\
    \        nodes.emplace_back(node);\n        return int(nodes.size()) - 1;\n  \
    \  }\n};\n\n}  // namespace m1une::ds::detail\n\n\n#line 1 \"graph/tree/lca.hpp\"\
    \n\n\n\n#line 11 \"graph/tree/lca.hpp\"\n\n#line 1 \"ds/range_query/linear_rmq.hpp\"\
    \n\n\n\n#line 9 \"ds/range_query/linear_rmq.hpp\"\n\nnamespace m1une::ds {\n\n\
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
    \  }\n};\n\n}  // namespace tree\n}  // namespace m1une\n\n\n#line 12 \"graph/tree/path_order_statistics.hpp\"\
    \n\nnamespace m1une::tree {\n\n// A histogram for each root-to-vertex path. Four\
    \ roots describe any path.\ntemplate <class T, class EdgeCost = int>\nclass TreePathOrderStatistics\
    \ {\n    using Roots = std::array<int, 4>;\n    Lca<EdgeCost> _lca;\n    std::vector<T>\
    \ _keys;\n    std::vector<int> _roots;\n    m1une::ds::detail::PersistentPointIndex\
    \ _tree;\n\n    int rank(const T& x) const {\n        return int(std::lower_bound(_keys.begin(),\
    \ _keys.end(), x) - _keys.begin());\n    }\n\n    Roots path(int u, int v) const\
    \ {\n        int w = _lca.lca(u, v), p = _lca.parent[w];\n        return {_roots[u],\
    \ _roots[v], _roots[w], p == -1 ? 0 : _roots[p]};\n    }\n\n    int count(const\
    \ Roots& r) const {\n        return (_tree[r[0]].value - _tree[r[2]].value) +\n\
    \               (_tree[r[1]].value - _tree[r[3]].value);\n    }\n\n    Roots left(Roots\
    \ r) const {\n        for (int& id : r) id = _tree[id].left;\n        return r;\n\
    \    }\n\n    void right(Roots& r) const {\n        for (int& id : r) id = _tree[id].right;\n\
    \    }\n\n    int prefix(Roots r, int end) const {\n        int l = 0, h = int(_keys.size()),\
    \ result = 0;\n        while (l < end) {\n            if (h <= end) return result\
    \ + count(r);\n            int mid = l + (h - l) / 2;\n            if (end <=\
    \ mid) {\n                r = left(r);\n                h = mid;\n           \
    \ } else {\n                result += count(left(r));\n                right(r);\n\
    \                l = mid;\n            }\n        }\n        return result;\n\
    \    }\n\n    T select(Roots r, int k) const {\n        assert(0 <= k && k < count(r));\n\
    \        int l = 0, h = int(_keys.size());\n        while (h - l > 1) {\n    \
    \        int mid = l + (h - l) / 2;\n            Roots a = left(r);\n        \
    \    int c = count(a);\n            if (k < c) {\n                h = mid;\n \
    \               r = a;\n            } else {\n                l = mid;\n     \
    \           k -= c;\n                right(r);\n            }\n        }\n   \
    \     return _keys[l];\n    }\n\n   public:\n    explicit TreePathOrderStatistics(const\
    \ m1une::graph::Graph<EdgeCost>& graph,\n                                    \
    \ const std::vector<T>& values, int root = 0)\n        : _lca(graph, root), _keys(values),\
    \ _roots(graph.size()) {\n        assert(graph.edge_count() == (size() ? size()\
    \ - 1 : 0));\n        assert(int(values.size()) == size() && int(_lca.order.size())\
    \ == size());\n        std::sort(_keys.begin(), _keys.end());\n        _keys.erase(std::unique(_keys.begin(),\
    \ _keys.end(), [](const T& a, const T& b) {\n            return !(a < b) && !(b\
    \ < a);\n        }), _keys.end());\n        for (int v : _lca.order) {\n     \
    \       int p = _lca.parent[v];\n            _roots[v] = _tree.update(p == -1\
    \ ? 0 : _roots[p], 0, int(_keys.size()),\n                                   \
    \  rank(values[v]), [](int x) { return x + 1; },\n                           \
    \          [](int x, int y) { return x + y; });\n        }\n    }\n\n    int size()\
    \ const { return _lca.size(); }\n    const Lca<EdgeCost>& lca_data() const { return\
    \ _lca; }\n\n    T kth_smallest(int u, int v, int k) const { return select(path(u,\
    \ v), k); }\n    T kth_largest(int u, int v, int k) const {\n        Roots r =\
    \ path(u, v);\n        assert(0 <= k && k < count(r));\n        return select(r,\
    \ count(r) - 1 - k);\n    }\n\n    int range_freq(int u, int v, const T& upper)\
    \ const {\n        return prefix(path(u, v), rank(upper));\n    }\n    int range_freq(int\
    \ u, int v, const T& lower, const T& upper) const {\n        assert(!(upper <\
    \ lower));\n        Roots r = path(u, v);\n        return prefix(r, rank(upper))\
    \ - prefix(r, rank(lower));\n    }\n\n    std::optional<T> prev_value(int u, int\
    \ v, const T& upper) const {\n        Roots r = path(u, v);\n        int k = prefix(r,\
    \ rank(upper));\n        if (!k) return std::nullopt;\n        return select(r,\
    \ k - 1);\n    }\n    std::optional<T> next_value(int u, int v, const T& lower)\
    \ const {\n        Roots r = path(u, v);\n        int k = prefix(r, rank(lower));\n\
    \        if (k == count(r)) return std::nullopt;\n        return select(r, k);\n\
    \    }\n};\n\n}  // namespace m1une::tree\n\n\n"
  code: "#ifndef M1UNE_GRAPH_TREE_PATH_ORDER_STATISTICS_HPP\n#define M1UNE_GRAPH_TREE_PATH_ORDER_STATISTICS_HPP\
    \ 1\n\n#include <algorithm>\n#include <array>\n#include <cassert>\n#include <optional>\n\
    #include <vector>\n\n#include \"../../ds/detail/persistent_point_index.hpp\"\n\
    #include \"lca.hpp\"\n\nnamespace m1une::tree {\n\n// A histogram for each root-to-vertex\
    \ path. Four roots describe any path.\ntemplate <class T, class EdgeCost = int>\n\
    class TreePathOrderStatistics {\n    using Roots = std::array<int, 4>;\n    Lca<EdgeCost>\
    \ _lca;\n    std::vector<T> _keys;\n    std::vector<int> _roots;\n    m1une::ds::detail::PersistentPointIndex\
    \ _tree;\n\n    int rank(const T& x) const {\n        return int(std::lower_bound(_keys.begin(),\
    \ _keys.end(), x) - _keys.begin());\n    }\n\n    Roots path(int u, int v) const\
    \ {\n        int w = _lca.lca(u, v), p = _lca.parent[w];\n        return {_roots[u],\
    \ _roots[v], _roots[w], p == -1 ? 0 : _roots[p]};\n    }\n\n    int count(const\
    \ Roots& r) const {\n        return (_tree[r[0]].value - _tree[r[2]].value) +\n\
    \               (_tree[r[1]].value - _tree[r[3]].value);\n    }\n\n    Roots left(Roots\
    \ r) const {\n        for (int& id : r) id = _tree[id].left;\n        return r;\n\
    \    }\n\n    void right(Roots& r) const {\n        for (int& id : r) id = _tree[id].right;\n\
    \    }\n\n    int prefix(Roots r, int end) const {\n        int l = 0, h = int(_keys.size()),\
    \ result = 0;\n        while (l < end) {\n            if (h <= end) return result\
    \ + count(r);\n            int mid = l + (h - l) / 2;\n            if (end <=\
    \ mid) {\n                r = left(r);\n                h = mid;\n           \
    \ } else {\n                result += count(left(r));\n                right(r);\n\
    \                l = mid;\n            }\n        }\n        return result;\n\
    \    }\n\n    T select(Roots r, int k) const {\n        assert(0 <= k && k < count(r));\n\
    \        int l = 0, h = int(_keys.size());\n        while (h - l > 1) {\n    \
    \        int mid = l + (h - l) / 2;\n            Roots a = left(r);\n        \
    \    int c = count(a);\n            if (k < c) {\n                h = mid;\n \
    \               r = a;\n            } else {\n                l = mid;\n     \
    \           k -= c;\n                right(r);\n            }\n        }\n   \
    \     return _keys[l];\n    }\n\n   public:\n    explicit TreePathOrderStatistics(const\
    \ m1une::graph::Graph<EdgeCost>& graph,\n                                    \
    \ const std::vector<T>& values, int root = 0)\n        : _lca(graph, root), _keys(values),\
    \ _roots(graph.size()) {\n        assert(graph.edge_count() == (size() ? size()\
    \ - 1 : 0));\n        assert(int(values.size()) == size() && int(_lca.order.size())\
    \ == size());\n        std::sort(_keys.begin(), _keys.end());\n        _keys.erase(std::unique(_keys.begin(),\
    \ _keys.end(), [](const T& a, const T& b) {\n            return !(a < b) && !(b\
    \ < a);\n        }), _keys.end());\n        for (int v : _lca.order) {\n     \
    \       int p = _lca.parent[v];\n            _roots[v] = _tree.update(p == -1\
    \ ? 0 : _roots[p], 0, int(_keys.size()),\n                                   \
    \  rank(values[v]), [](int x) { return x + 1; },\n                           \
    \          [](int x, int y) { return x + y; });\n        }\n    }\n\n    int size()\
    \ const { return _lca.size(); }\n    const Lca<EdgeCost>& lca_data() const { return\
    \ _lca; }\n\n    T kth_smallest(int u, int v, int k) const { return select(path(u,\
    \ v), k); }\n    T kth_largest(int u, int v, int k) const {\n        Roots r =\
    \ path(u, v);\n        assert(0 <= k && k < count(r));\n        return select(r,\
    \ count(r) - 1 - k);\n    }\n\n    int range_freq(int u, int v, const T& upper)\
    \ const {\n        return prefix(path(u, v), rank(upper));\n    }\n    int range_freq(int\
    \ u, int v, const T& lower, const T& upper) const {\n        assert(!(upper <\
    \ lower));\n        Roots r = path(u, v);\n        return prefix(r, rank(upper))\
    \ - prefix(r, rank(lower));\n    }\n\n    std::optional<T> prev_value(int u, int\
    \ v, const T& upper) const {\n        Roots r = path(u, v);\n        int k = prefix(r,\
    \ rank(upper));\n        if (!k) return std::nullopt;\n        return select(r,\
    \ k - 1);\n    }\n    std::optional<T> next_value(int u, int v, const T& lower)\
    \ const {\n        Roots r = path(u, v);\n        int k = prefix(r, rank(lower));\n\
    \        if (k == count(r)) return std::nullopt;\n        return select(r, k);\n\
    \    }\n};\n\n}  // namespace m1une::tree\n\n#endif  // M1UNE_GRAPH_TREE_PATH_ORDER_STATISTICS_HPP\n"
  dependsOn:
  - ds/detail/persistent_point_index.hpp
  - ds/segtree/dynamic_segtree_common.hpp
  - graph/tree/lca.hpp
  - ds/range_query/linear_rmq.hpp
  - graph/graph.hpp
  - graph/tree/detail/path_sum.hpp
  isVerificationFile: false
  path: graph/tree/path_order_statistics.hpp
  requiredBy:
  - graph/tree/all.hpp
  - graph/all.hpp
  timestamp: '2026-12-24 15:15:53+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/tree/tree_algorithms.test.cpp
  - verify/graph/tree/path_order_statistics.test.cpp
  - verify/graph/graph_algorithms.test.cpp
documentation_of: graph/tree/path_order_statistics.hpp
layout: document
title: Tree Path Order Statistics
---

## Overview

`m1une::tree::TreePathOrderStatistics<T, EdgeCost>` indexes a static
vertex array on a connected undirected tree. Include both endpoints.
Ranks are zero-based and duplicates count separately. For each vertex v a
persistent frequency tree stores the root path R(v). If w is the LCA, use
`R(u) + R(v) - R(w) - R(parent(w))` with an empty version above the root.

The input has no inactive edges. Empty construction is allowed. Keys must
be copyable and sortable by `<`. `EdgeCost` defaults to `int` and must
hold root distances. For D distinct keys the index uses $O(N\log(D+1))$
space. Node IDs must fit in `int`. Queries allocate no new nodes.

## Methods

| Signature | Behavior | Time |
| --- | --- | --- |
| `explicit TreePathOrderStatistics(const m1une::graph::Graph<EdgeCost>& graph, const std::vector<T>& values, int root = 0)` | Compress keys and build the index. | $O(N\log N)$ |
| `int size() const` | Number of vertices. | $O(1)$ |
| `const Lca<EdgeCost>& lca_data() const` | Borrow the rooted metadata. | $O(1)$ |
| `T kth_smallest(int u, int v, int k) const` | Element at rank k in ascending order. Requires a valid rank. | $O(\log(D+1))$ |
| `T kth_largest(int u, int v, int k) const` | Element at rank k in descending order. Requires a valid rank. | $O(\log(D+1))$ |
| `int range_freq(int u, int v, const T& upper) const` | Count values below upper. | $O(\log(D+1))$ |
| `int range_freq(int u, int v, const T& lower, const T& upper) const` | Count values in `[lower, upper)`. | $O(\log(D+1))$ |
| `std::optional<T> prev_value(int u, int v, const T& upper) const` | Largest value below upper, or `std::nullopt`. | $O(\log(D+1))$ |
| `std::optional<T> next_value(int u, int v, const T& lower) const` | Smallest value at least lower, or `std::nullopt`. | $O(\log(D+1))$ |

## Example

<!-- verify-run -->
```cpp
#include "graph/tree/path_order_statistics.hpp"
#include <cassert>
int main() {
    m1une::graph::Graph<> g(4);
    g.add_edge(0, 1);
    g.add_edge(0, 2);
    g.add_edge(2, 3);
    m1une::tree::TreePathOrderStatistics<int> t(g, {3, -1, 3, 9});
    assert(t.kth_smallest(1, 3, 1) == 3);
    assert(t.range_freq(1, 3, 3, 9) == 2);
    assert(!t.prev_value(1, 2, -1));
}
```
