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
  - icon: ':heavy_check_mark:'
    path: graph/kruskal_reconstruction_tree.hpp
    title: Kruskal Reconstruction Tree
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
    PROBLEM: https://judge.yosupo.jp/problem/minimum_spanning_tree
    links:
    - https://judge.yosupo.jp/problem/minimum_spanning_tree
  bundledCode: "#line 1 \"verify/graph/kruskal_reconstruction_tree.test.cpp\"\n#define\
    \ PROBLEM \"https://judge.yosupo.jp/problem/minimum_spanning_tree\"\n\n#line 1\
    \ \"graph/kruskal_reconstruction_tree.hpp\"\n\n\n\n#include <algorithm>\n#include\
    \ <cassert>\n#include <limits>\n#include <numeric>\n#include <optional>\n#include\
    \ <utility>\n#include <vector>\n\n#line 1 \"ds/dsu/dsu.hpp\"\n\n\n\n#line 8 \"\
    ds/dsu/dsu.hpp\"\n\nnamespace m1une {\nnamespace ds {\n\nstruct Dsu {\n   private:\n\
    \    int _n;\n    // parent_or_size[i] is the parent of i if it's >= 0.\n    //\
    \ If it's < 0, then i is a root and -parent_or_size[i] is the size of the group.\n\
    \    std::vector<int> parent_or_size;\n\n    // Returns {new leader, absorbed\
    \ leader}. The absorbed leader is -1 when\n    // both vertices already belong\
    \ to the same component.\n    std::pair<int, int> merge_leaders(int a, int b)\
    \ {\n        int x = leader(a), y = leader(b);\n        if (x == y) return {x,\
    \ -1};\n        if (-parent_or_size[x] < -parent_or_size[y]) std::swap(x, y);\n\
    \        parent_or_size[x] += parent_or_size[y];\n        parent_or_size[y] =\
    \ x;\n        return {x, y};\n    }\n\n   public:\n    Dsu() : _n(0) {}\n    explicit\
    \ Dsu(int n) : _n(n), parent_or_size(n, -1) {}\n\n    // Merges the group containing\
    \ 'a' with the group containing 'b'.\n    // Returns the leader of the merged\
    \ group.\n    int merge(int a, int b) {\n        return merge_leaders(a, b).first;\n\
    \    }\n\n    // Invokes callback(new_leader, absorbed_leader) after an actual\
    \ merge.\n    // Returns the leader of the merged group.\n    template <class\
    \ Callback>\n    int merge(int a, int b, Callback&& callback) {\n        std::pair<int,\
    \ int> merged = merge_leaders(a, b);\n        if (merged.second != -1) callback(merged.first,\
    \ merged.second);\n        return merged.first;\n    }\n\n    // Returns true\
    \ if 'a' and 'b' belong to the same group.\n    bool same(int a, int b) {\n  \
    \      return leader(a) == leader(b);\n    }\n\n    // Returns the leader (representative)\
    \ of the group containing 'a'.\n    int leader(int a) {\n        if (parent_or_size[a]\
    \ < 0) return a;\n        // Path compression\n        return parent_or_size[a]\
    \ = leader(parent_or_size[a]);\n    }\n\n    // Returns the size of the group\
    \ containing 'a'.\n    int size(int a) {\n        return -parent_or_size[leader(a)];\n\
    \    }\n\n    // Returns a list of all groups, where each group is a vector of\
    \ its elements.\n    std::vector<std::vector<int>> groups() {\n        std::vector<int>\
    \ leader_buf(_n), group_size(_n);\n        for (int i = 0; i < _n; i++) {\n  \
    \          leader_buf[i] = leader(i);\n            group_size[leader_buf[i]]++;\n\
    \        }\n        std::vector<std::vector<int>> result(_n);\n        for (int\
    \ i = 0; i < _n; i++) {\n            result[i].reserve(group_size[i]);\n     \
    \   }\n        for (int i = 0; i < _n; i++) {\n            result[leader_buf[i]].push_back(i);\n\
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
    \ // namespace m1une::graph\n\n\n#line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line\
    \ 6 \"utilities/fast_io.hpp\"\n#include <cerrno>\n#include <charconv>\n#include\
    \ <cstddef>\n#include <cstdio>\n#include <cstdlib>\n#include <cstdint>\n#include\
    \ <cstring>\n#include <iterator>\n#include <string>\n#include <sys/stat.h>\n#include\
    \ <type_traits>\n#line 18 \"utilities/fast_io.hpp\"\n#include <unistd.h>\n#line\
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
    \ m1une\n\n\n#line 5 \"verify/graph/kruskal_reconstruction_tree.test.cpp\"\n\n\
    #line 8 \"verify/graph/kruskal_reconstruction_tree.test.cpp\"\n#include <random>\n\
    #line 10 \"verify/graph/kruskal_reconstruction_tree.test.cpp\"\n\nusing namespace\
    \ m1une::graph;\n\nvoid check_components() {\n    std::mt19937 rng(572);\n   \
    \ for (int t = 0; t < 200; ++t) {\n        const int n = t % 18;\n        Graph<>\
    \ g(n);\n        if (n) {\n            const int m = rng() % (3 * n + 1);\n  \
    \          for (int i = 0; i < m; ++i) {\n                int id = g.add_edge(rng()\
    \ % n, rng() % n, int(rng() % 7) - 3);\n                if (rng() % 5 == 0) g.erase_edge(id);\n\
    \            }\n        }\n        KruskalReconstructionTree tree(g);\n      \
    \  assert(tree.size() == n);\n        std::vector<std::vector<std::optional<int>>>\
    \ when(n, std::vector<std::optional<int>>(n));\n        for (int limit = -4; limit\
    \ <= 4; ++limit) {\n            std::vector<int> label(n);\n            for (int\
    \ v = 0; v < n; ++v) label[v] = v;\n            for (auto e : g.edges()) if (e.cost\
    \ <= limit) {\n                const int from = label[e.from], to = label[e.to];\n\
    \                for (int& x : label) if (x == from) x = to;\n            }\n\
    \            for (int v = 0; v < n; ++v) {\n                auto [l, r] = tree.component_range(v,\
    \ limit);\n                assert(0 <= l && l < r && r <= n);\n              \
    \  assert(tree.component_size(v, limit) == r - l);\n                for (int u\
    \ = 0; u < n; ++u) {\n                    const bool same = label[v] == label[u];\n\
    \                    const int p = tree.position(u);\n                    assert(tree.order()[p]\
    \ == u);\n                    assert(same == (l <= p && p < r));\n           \
    \         assert(tree.connected(u, v, limit) == same);\n                    if\
    \ (same && u != v && !when[u][v]) when[u][v] = limit;\n                }\n   \
    \         }\n        }\n        for (int u = 0; u < n; ++u) for (int v = 0; v\
    \ < n; ++v) {\n            assert(tree.connection_weight(u, v) == when[u][v]);\n\
    \            const int node = tree.connection_node(u, v);\n            if (!when[u][v])\
    \ assert(node == (u == v ? u : -1));\n            else assert(tree.merges()[node\
    \ - n].weight == *when[u][v]);\n        }\n    }\n}\n\nint main() {\n    check_components();\n\
    \    m1une::utilities::FastInput in;\n    m1une::utilities::FastOutput out;\n\
    \    int n, m;\n    in >> n >> m;\n    Graph<long long> graph(n);\n    while (m--)\
    \ {\n        int u, v;\n        long long w;\n        in >> u >> v >> w;\n   \
    \     graph.add_edge(u, v, w);\n    }\n    KruskalReconstructionTree tree(graph);\n\
    \    long long cost = 0;\n    for (const auto& merge : tree.merges()) cost +=\
    \ merge.weight;\n    out << cost << '\\n';\n    for (int i = 0; i < int(tree.merges().size());\
    \ ++i) {\n        if (i) out << ' ';\n        out << tree.merges()[i].edge_id;\n\
    \    }\n    out << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/minimum_spanning_tree\"\
    \n\n#include \"../../graph/kruskal_reconstruction_tree.hpp\"\n#include \"../../utilities/fast_io.hpp\"\
    \n\n#include <cassert>\n#include <optional>\n#include <random>\n#include <vector>\n\
    \nusing namespace m1une::graph;\n\nvoid check_components() {\n    std::mt19937\
    \ rng(572);\n    for (int t = 0; t < 200; ++t) {\n        const int n = t % 18;\n\
    \        Graph<> g(n);\n        if (n) {\n            const int m = rng() % (3\
    \ * n + 1);\n            for (int i = 0; i < m; ++i) {\n                int id\
    \ = g.add_edge(rng() % n, rng() % n, int(rng() % 7) - 3);\n                if\
    \ (rng() % 5 == 0) g.erase_edge(id);\n            }\n        }\n        KruskalReconstructionTree\
    \ tree(g);\n        assert(tree.size() == n);\n        std::vector<std::vector<std::optional<int>>>\
    \ when(n, std::vector<std::optional<int>>(n));\n        for (int limit = -4; limit\
    \ <= 4; ++limit) {\n            std::vector<int> label(n);\n            for (int\
    \ v = 0; v < n; ++v) label[v] = v;\n            for (auto e : g.edges()) if (e.cost\
    \ <= limit) {\n                const int from = label[e.from], to = label[e.to];\n\
    \                for (int& x : label) if (x == from) x = to;\n            }\n\
    \            for (int v = 0; v < n; ++v) {\n                auto [l, r] = tree.component_range(v,\
    \ limit);\n                assert(0 <= l && l < r && r <= n);\n              \
    \  assert(tree.component_size(v, limit) == r - l);\n                for (int u\
    \ = 0; u < n; ++u) {\n                    const bool same = label[v] == label[u];\n\
    \                    const int p = tree.position(u);\n                    assert(tree.order()[p]\
    \ == u);\n                    assert(same == (l <= p && p < r));\n           \
    \         assert(tree.connected(u, v, limit) == same);\n                    if\
    \ (same && u != v && !when[u][v]) when[u][v] = limit;\n                }\n   \
    \         }\n        }\n        for (int u = 0; u < n; ++u) for (int v = 0; v\
    \ < n; ++v) {\n            assert(tree.connection_weight(u, v) == when[u][v]);\n\
    \            const int node = tree.connection_node(u, v);\n            if (!when[u][v])\
    \ assert(node == (u == v ? u : -1));\n            else assert(tree.merges()[node\
    \ - n].weight == *when[u][v]);\n        }\n    }\n}\n\nint main() {\n    check_components();\n\
    \    m1une::utilities::FastInput in;\n    m1une::utilities::FastOutput out;\n\
    \    int n, m;\n    in >> n >> m;\n    Graph<long long> graph(n);\n    while (m--)\
    \ {\n        int u, v;\n        long long w;\n        in >> u >> v >> w;\n   \
    \     graph.add_edge(u, v, w);\n    }\n    KruskalReconstructionTree tree(graph);\n\
    \    long long cost = 0;\n    for (const auto& merge : tree.merges()) cost +=\
    \ merge.weight;\n    out << cost << '\\n';\n    for (int i = 0; i < int(tree.merges().size());\
    \ ++i) {\n        if (i) out << ' ';\n        out << tree.merges()[i].edge_id;\n\
    \    }\n    out << '\\n';\n}\n"
  dependsOn:
  - graph/kruskal_reconstruction_tree.hpp
  - ds/dsu/dsu.hpp
  - ds/range_query/linear_rmq.hpp
  - graph/graph.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/graph/kruskal_reconstruction_tree.test.cpp
  requiredBy: []
  timestamp: '2026-12-24 16:05:29+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/graph/kruskal_reconstruction_tree.test.cpp
layout: document
redirect_from:
- /verify/verify/graph/kruskal_reconstruction_tree.test.cpp
- /verify/verify/graph/kruskal_reconstruction_tree.test.cpp.html
title: verify/graph/kruskal_reconstruction_tree.test.cpp
---
