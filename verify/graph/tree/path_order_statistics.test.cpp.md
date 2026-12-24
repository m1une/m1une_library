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
    path: graph/tree/detail/level_ancestor.hpp
    title: graph/tree/detail/level_ancestor.hpp
  - icon: ':heavy_check_mark:'
    path: graph/tree/detail/path_sum.hpp
    title: graph/tree/detail/path_sum.hpp
  - icon: ':heavy_check_mark:'
    path: graph/tree/lca.hpp
    title: Lowest Common Ancestor (LCA)
  - icon: ':heavy_check_mark:'
    path: graph/tree/path_order_statistics.hpp
    title: Tree Path Order Statistics
  - icon: ':heavy_check_mark:'
    path: graph/tree/rooted_tree.hpp
    title: Rooted Tree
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
    PROBLEM: https://judge.yosupo.jp/problem/range_kth_smallest
    links:
    - https://judge.yosupo.jp/problem/range_kth_smallest
  bundledCode: "#line 1 \"verify/graph/tree/path_order_statistics.test.cpp\"\n#define\
    \ PROBLEM \"https://judge.yosupo.jp/problem/range_kth_smallest\"\n\n#line 1 \"\
    graph/tree/path_order_statistics.hpp\"\n\n\n\n#include <algorithm>\n#include <array>\n\
    #include <cassert>\n#include <optional>\n#include <vector>\n\n#line 1 \"ds/detail/persistent_point_index.hpp\"\
    \n\n\n\n#line 5 \"ds/detail/persistent_point_index.hpp\"\n#include <limits>\n\n\
    #line 1 \"ds/segtree/dynamic_segtree_common.hpp\"\n\n\n\n#line 5 \"ds/segtree/dynamic_segtree_common.hpp\"\
    \n#include <bit>\n#line 7 \"ds/segtree/dynamic_segtree_common.hpp\"\n#include\
    \ <cstddef>\n#include <concepts>\n#line 10 \"ds/segtree/dynamic_segtree_common.hpp\"\
    \n#include <numeric>\n#include <type_traits>\n#include <utility>\n#line 14 \"\
    ds/segtree/dynamic_segtree_common.hpp\"\n\nnamespace m1une {\nnamespace ds {\n\
    namespace detail {\n\n// Keep integer node ids while growing without copying the\
    \ whole tree.\n// The first block grows on demand so even tiny trees stay inexpensive.\n\
    template <class Node>\nclass DynamicNodeStorage {\n    static constexpr std::size_t\
    \ block_size =\n        std::max<std::size_t>(1, std::bit_floor(128 * 1024 / sizeof(Node)));\n\
    \    std::vector<std::vector<Node>> blocks;\n    std::size_t count = 0;\n\n  \
    \ public:\n    std::size_t size() const { return count; }\n\n    Node& operator[](std::size_t\
    \ id) {\n        return blocks[id / block_size][id % block_size];\n    }\n\n \
    \   const Node& operator[](std::size_t id) const {\n        return blocks[id /\
    \ block_size][id % block_size];\n    }\n\n    template <class... Args>\n    void\
    \ emplace_back(Args&&... args) {\n        std::size_t i = count / block_size;\n\
    \        if (i == blocks.size()) {\n            blocks.emplace_back();\n     \
    \       if (i) blocks.back().reserve(block_size);\n        }\n        blocks[i].emplace_back(std::forward<Args>(args)...);\n\
    \        ++count;\n    }\n\n    void reserve(std::size_t n) {\n        if (n <=\
    \ count) return;\n        std::size_t total = 1 + (n - 1) / block_size;\n    \
    \    if (blocks.size() < total) blocks.resize(total);\n        for (std::size_t\
    \ i = count / block_size; i < total; ++i) {\n            blocks[i].reserve(i ==\
    \ 0 && n < block_size ? n : block_size);\n        }\n    }\n\n    // Keep the\
    \ sentinel at index zero and reuse allocated blocks.\n    void clear_nodes() {\n\
    \        for (std::size_t i = (count - 1) / block_size; i > 0; --i) blocks[i].clear();\n\
    \        blocks[0].erase(blocks[0].begin() + 1, blocks[0].end());\n        count\
    \ = 1;\n    }\n};\n\ntemplate <std::integral Index>\nusing dynamic_size_type =\
    \ std::make_unsigned_t<Index>;\n\ntemplate <std::integral Index>\nconstexpr dynamic_size_type<Index>\
    \ dynamic_distance(Index left, Index right) {\n    return static_cast<dynamic_size_type<Index>>(right)\
    \ - static_cast<dynamic_size_type<Index>>(left);\n}\n\ntemplate <class Monoid,\
    \ class Size>\ntypename Monoid::value_type monoid_repeat(typename Monoid::value_type\
    \ value, Size count) {\n    typename Monoid::value_type result = Monoid::id();\n\
    \    while (count != 0) {\n        if (count & 1) result = Monoid::op(result,\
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
    \    }\n};\n\n}  // namespace m1une::tree\n\n\n#line 1 \"graph/tree/rooted_tree.hpp\"\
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
    \    }\n};\n\n}  // namespace tree\n}  // namespace m1une\n\n\n#line 1 \"utilities/fast_io.hpp\"\
    \n\n\n\n#line 6 \"utilities/fast_io.hpp\"\n#include <cerrno>\n#include <charconv>\n\
    #line 9 \"utilities/fast_io.hpp\"\n#include <cstdio>\n#include <cstdlib>\n#include\
    \ <cstdint>\n#include <cstring>\n#include <iterator>\n#include <string>\n#include\
    \ <sys/stat.h>\n#line 18 \"utilities/fast_io.hpp\"\n#include <unistd.h>\n#line\
    \ 20 \"utilities/fast_io.hpp\"\n\nnamespace m1une {\nnamespace utilities {\n\n\
    struct FastOutput;\n\nnamespace internal {\n\n// Shared with the convenience helpers\
    \ in template.hpp.\ninline FastOutput* standard_output_instance = nullptr;\n\n\
    // Detect std::begin(x), std::end(x).\ntemplate <class T, class = void>\nstruct\
    \ is_range : std::false_type {};\n\ntemplate <class T>\nstruct is_range<T, std::void_t<\n\
    \    decltype(std::begin(std::declval<T&>())),\n    decltype(std::end(std::declval<T&>()))\n\
    >> : std::true_type {};\n\ntemplate <class T>\ninline constexpr bool is_range_v\
    \ = is_range<T>::value;\n\ntemplate <class T>\nusing range_reference_t = decltype(*std::begin(std::declval<T&>()));\n\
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
    \ m1une\n\n\n#line 6 \"verify/graph/tree/path_order_statistics.test.cpp\"\n#include\
    \ <random>\n\nusing namespace m1une;\n\nvoid check() {\n    std::mt19937 rng(149);\n\
    \    for (int n = 1; n < 60; ++n) {\n        graph::Graph<> g(n);\n        for\
    \ (int i = 1; i < n; ++i) g.add_edge(rng() % i, i);\n        std::vector<int>\
    \ a(n);\n        for (int& x : a) x = int(rng() % (1 + n % 12)) - 5;\n       \
    \ tree::RootedTree ref(g);\n        tree::TreePathOrderStatistics idx(g, a, rng()\
    \ % n);\n        for (int j = 0; j < 150; ++j) {\n            int u = rng() %\
    \ n, v = rng() % n;\n            std::vector<int> b;\n            for (int x :\
    \ ref.path(u, v)) b.push_back(a[x]);\n            std::sort(b.begin(), b.end());\n\
    \            int k = int(b.size());\n            for (int i = 0; i < k; ++i) {\n\
    \                assert(idx.kth_smallest(u, v, i) == b[i]);\n                assert(idx.kth_largest(v,\
    \ u, i) == b[k - i - 1]);\n            }\n            int x = int(rng() % 17)\
    \ - 9, y = x + rng() % 9;\n            auto l = std::lower_bound(b.begin(), b.end(),\
    \ x);\n            auto r = std::lower_bound(b.begin(), b.end(), y);\n       \
    \     assert(idx.range_freq(u, v, x, y) == r - l);\n            assert(idx.range_freq(u,\
    \ v, x) == l - b.begin());\n            auto p = idx.prev_value(u, v, x), q =\
    \ idx.next_value(u, v, x);\n            assert(l == b.begin() ? !p : p == *(l\
    \ - 1));\n            assert(l == b.end() ? !q : q == *l);\n        }\n    }\n\
    }\n\nint main() {\n    check();\n    utilities::FastInput in;\n    utilities::FastOutput\
    \ out;\n    int n, q;\n    in >> n >> q;\n    std::vector<int> a(n);\n    in.read(a);\n\
    \    graph::Graph<> g(n);\n    for (int i = 1; i < n; ++i) g.add_edge(i - 1, i);\n\
    \    tree::TreePathOrderStatistics idx(g, a);\n    while (q--) {\n        int\
    \ l, r, k;\n        in >> l >> r >> k;\n        out << idx.kth_smallest(l, r -\
    \ 1, k) << '\\n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/range_kth_smallest\"\n\n\
    #include \"../../../graph/tree/path_order_statistics.hpp\"\n#include \"../../../graph/tree/rooted_tree.hpp\"\
    \n#include \"../../../utilities/fast_io.hpp\"\n#include <random>\n\nusing namespace\
    \ m1une;\n\nvoid check() {\n    std::mt19937 rng(149);\n    for (int n = 1; n\
    \ < 60; ++n) {\n        graph::Graph<> g(n);\n        for (int i = 1; i < n; ++i)\
    \ g.add_edge(rng() % i, i);\n        std::vector<int> a(n);\n        for (int&\
    \ x : a) x = int(rng() % (1 + n % 12)) - 5;\n        tree::RootedTree ref(g);\n\
    \        tree::TreePathOrderStatistics idx(g, a, rng() % n);\n        for (int\
    \ j = 0; j < 150; ++j) {\n            int u = rng() % n, v = rng() % n;\n    \
    \        std::vector<int> b;\n            for (int x : ref.path(u, v)) b.push_back(a[x]);\n\
    \            std::sort(b.begin(), b.end());\n            int k = int(b.size());\n\
    \            for (int i = 0; i < k; ++i) {\n                assert(idx.kth_smallest(u,\
    \ v, i) == b[i]);\n                assert(idx.kth_largest(v, u, i) == b[k - i\
    \ - 1]);\n            }\n            int x = int(rng() % 17) - 9, y = x + rng()\
    \ % 9;\n            auto l = std::lower_bound(b.begin(), b.end(), x);\n      \
    \      auto r = std::lower_bound(b.begin(), b.end(), y);\n            assert(idx.range_freq(u,\
    \ v, x, y) == r - l);\n            assert(idx.range_freq(u, v, x) == l - b.begin());\n\
    \            auto p = idx.prev_value(u, v, x), q = idx.next_value(u, v, x);\n\
    \            assert(l == b.begin() ? !p : p == *(l - 1));\n            assert(l\
    \ == b.end() ? !q : q == *l);\n        }\n    }\n}\n\nint main() {\n    check();\n\
    \    utilities::FastInput in;\n    utilities::FastOutput out;\n    int n, q;\n\
    \    in >> n >> q;\n    std::vector<int> a(n);\n    in.read(a);\n    graph::Graph<>\
    \ g(n);\n    for (int i = 1; i < n; ++i) g.add_edge(i - 1, i);\n    tree::TreePathOrderStatistics\
    \ idx(g, a);\n    while (q--) {\n        int l, r, k;\n        in >> l >> r >>\
    \ k;\n        out << idx.kth_smallest(l, r - 1, k) << '\\n';\n    }\n}\n"
  dependsOn:
  - graph/tree/path_order_statistics.hpp
  - ds/detail/persistent_point_index.hpp
  - ds/segtree/dynamic_segtree_common.hpp
  - graph/tree/lca.hpp
  - ds/range_query/linear_rmq.hpp
  - graph/graph.hpp
  - graph/tree/detail/path_sum.hpp
  - graph/tree/rooted_tree.hpp
  - graph/tree/detail/level_ancestor.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/graph/tree/path_order_statistics.test.cpp
  requiredBy: []
  timestamp: '2026-12-25 01:10:31+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/graph/tree/path_order_statistics.test.cpp
layout: document
redirect_from:
- /verify/verify/graph/tree/path_order_statistics.test.cpp
- /verify/verify/graph/tree/path_order_statistics.test.cpp.html
title: verify/graph/tree/path_order_statistics.test.cpp
---
