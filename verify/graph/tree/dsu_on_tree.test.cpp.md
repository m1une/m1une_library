---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/detail/fenwick_value.hpp
    title: ds/detail/fenwick_value.hpp
  - icon: ':heavy_check_mark:'
    path: ds/range_query/fenwick_tree.hpp
    title: Fenwick Tree (Binary Indexed Tree)
  - icon: ':heavy_check_mark:'
    path: graph/graph.hpp
    title: Graph
  - icon: ':heavy_check_mark:'
    path: graph/graph.hpp
    title: Graph
  - icon: ':heavy_check_mark:'
    path: graph/tree/dsu_on_tree.hpp
    title: DSU on Tree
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
    PROBLEM: https://judge.yosupo.jp/problem/vertex_add_subtree_sum
    links:
    - https://judge.yosupo.jp/problem/vertex_add_subtree_sum
  bundledCode: "#line 1 \"verify/graph/tree/dsu_on_tree.test.cpp\"\n#define PROBLEM\
    \ \"https://judge.yosupo.jp/problem/vertex_add_subtree_sum\"\n\n#include <algorithm>\n\
    #include <bit>\n#include <cassert>\n#include <cstdint>\n#include <set>\n#include\
    \ <vector>\n\n#line 1 \"ds/range_query/fenwick_tree.hpp\"\n\n\n\n#line 6 \"ds/range_query/fenwick_tree.hpp\"\
    \n#include <cstddef>\n#include <limits>\n#line 9 \"ds/range_query/fenwick_tree.hpp\"\
    \n\n#line 1 \"ds/detail/fenwick_value.hpp\"\n\n\n\n#include <type_traits>\n\n\
    namespace m1une::ds::detail {\n\n// Signed Fenwick cells and partial sums can\
    \ exceed T before cancellation.\n// Compute modulo 2^w and convert back to T only\
    \ at the public boundary.\ntemplate <class T, bool = std::is_integral_v<T> &&\
    \ std::is_signed_v<T>>\nstruct FenwickValue {\n    using type = T;\n};\n\ntemplate\
    \ <class T>\nstruct FenwickValue<T, true> {\n    using type = std::make_unsigned_t<T>;\n\
    };\n\n}  // namespace m1une::ds::detail\n\n\n#line 11 \"ds/range_query/fenwick_tree.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\n\ntemplate <typename T>\nstruct FenwickTree\
    \ {\n   private:\n    using Cell = typename detail::FenwickValue<T>::type;\n \
    \   // The unsuccessful lower_bound result n + 1 must fit in int.\n    static\
    \ int checked_size(std::size_t n) {\n        assert(n < std::numeric_limits<int>::max());\n\
    \        return int(n);\n    }\n\n    int _n;\n    int _max_power;\n    std::vector<Cell>\
    \ _data;\n\n    Cell prefix_sum(int r) const {\n        Cell result{};\n     \
    \   const Cell* data = _data.data();\n        while (r > 0) {\n            result\
    \ += data[r];\n            r -= r & -r;\n        }\n        return result;\n \
    \   }\n\n   public:\n    FenwickTree() : _n(0), _max_power(0) {}\n\n    explicit\
    \ FenwickTree(int n)\n        : _n(checked_size(n)), _max_power(std::bit_floor(unsigned(_n))),\n\
    \          _data(_n + 1, Cell{}) {}\n\n    explicit FenwickTree(const std::vector<T>&\
    \ a)\n        : _n(checked_size(a.size())),\n          _max_power(std::bit_floor(unsigned(_n))),\n\
    \          _data(a.size() + 1, Cell{}) {\n        for (unsigned i = 1; i <= unsigned(_n);\
    \ ++i) {\n            _data[i] += a[i - 1];\n            const unsigned p = i\
    \ + (i & -i);\n            if (p <= unsigned(_n)) {\n                _data[p]\
    \ += _data[i];\n            }\n        }\n    }\n\n    int size() const {\n  \
    \      return _n;\n    }\n\n    bool empty() const {\n        return _n == 0;\n\
    \    }\n\n    // Adds `x` to the element at zero-based index `p`.\n    void add(int\
    \ p, const T& x) {\n        assert(0 <= p && p < _n);\n        unsigned i = unsigned(p)\
    \ + 1;\n        Cell* data = _data.data();\n        while (i <= unsigned(_n))\
    \ {\n            data[i] += x;\n            i += i & -i;\n        }\n    }\n\n\
    \    // Returns the sum of elements in the range [0, r).\n    T sum(int r) const\
    \ {\n        assert(0 <= r && r <= _n);\n        return prefix_sum(r);\n    }\n\
    \n    // Returns the sum of elements in the range [l, r).\n    T sum(int l, int\
    \ r) const {\n        assert(0 <= l && l <= r && r <= _n);\n        return prefix_sum(r)\
    \ - prefix_sum(l);\n    }\n\n    // Returns the minimum index `r` such that the\
    \ sum of [0, r) >= w.\n    // Requires all elements in the tree to be non-negative.\n\
    \    int lower_bound(T w) const {\n        if (w <= 0) return 0;\n        Cell\
    \ target = w;\n        int x = 0;\n        const Cell* data = _data.data();\n\
    \        for (int k = _max_power; k > 0; k >>= 1) {\n            if (x + k <=\
    \ _n && data[x + k] < target) {\n                target -= data[x + k];\n    \
    \            x += k;\n            }\n        }\n        return x + 1;\n    }\n\
    };\n\n}  // namespace ds\n}  // namespace m1une\n\n\n#line 1 \"graph/graph.hpp\"\
    \n\n\n\n#line 5 \"graph/graph.hpp\"\n#include <array>\n#line 7 \"graph/graph.hpp\"\
    \n#include <utility>\n#line 9 \"graph/graph.hpp\"\n\nnamespace m1une {\nnamespace\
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
    \ to && to < _n);\n        int id = _edge_count++;\n        int idx = int(_g[from].size());\n\
    \        _g[from].push_back(edge_type(from, to, cost, id));\n        _edge_positions.emplace_back();\n\
    \        _edge_positions.back().push_back({from, idx});\n        return id;\n\
    \    }\n\n    int add_edge(int u, int v, T cost = T(1)) {\n        assert(0 <=\
    \ u && u < _n);\n        assert(0 <= v && v < _n);\n        int id = _edge_count++;\n\
    \        int u_idx = int(_g[u].size());\n        _g[u].push_back(edge_type(u,\
    \ v, cost, id));\n        int v_idx = int(_g[v].size());\n        _g[v].push_back(edge_type(v,\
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
    \ namespace graph\n}  // namespace m1une\n\n\n#line 1 \"graph/tree/dsu_on_tree.hpp\"\
    \n\n\n\n#line 5 \"graph/tree/dsu_on_tree.hpp\"\n#include <concepts>\n#line 8 \"\
    graph/tree/dsu_on_tree.hpp\"\n\n#line 10 \"graph/tree/dsu_on_tree.hpp\"\n\nnamespace\
    \ m1une {\nnamespace tree {\n\ntemplate <class T = int>\nstruct DsuOnTree {\n\
    \    int n;\n    int root;\n    std::vector<int> parent;\n    std::vector<int>\
    \ parent_edge;\n    std::vector<int> depth;\n    std::vector<int> subtree_size;\n\
    \    std::vector<int> heavy_child;\n    std::vector<int> tin;\n    std::vector<int>\
    \ tout;\n    std::vector<int> order;\n    std::vector<std::vector<int>> children;\n\
    \n    DsuOnTree() : n(0), root(-1) {}\n\n    explicit DsuOnTree(\n        const\
    \ m1une::graph::Graph<T>& graph,\n        int root_vertex = 0\n    ) {\n     \
    \   build(graph, root_vertex);\n    }\n\n    void build(\n        const m1une::graph::Graph<T>&\
    \ graph,\n        int root_vertex = 0\n    ) {\n        n = graph.size();\n  \
    \      root = n == 0 ? -1 : root_vertex;\n        parent.assign(n, -2);\n    \
    \    parent_edge.assign(n, -1);\n        depth.assign(n, 0);\n        subtree_size.assign(n,\
    \ 1);\n        heavy_child.assign(n, -1);\n        tin.assign(n, -1);\n      \
    \  tout.assign(n, -1);\n        order.clear();\n        order.reserve(n);\n  \
    \      children.assign(n, {});\n        if (n == 0) return;\n\n        assert(0\
    \ <= root && root < n);\n        std::vector<int> stack;\n        stack.push_back(root);\n\
    \        parent[root] = -1;\n        while (!stack.empty()) {\n            int\
    \ vertex = stack.back();\n            stack.pop_back();\n            tin[vertex]\
    \ = int(order.size());\n            order.push_back(vertex);\n\n            for\
    \ (const auto& edge : graph[vertex]) {\n                if (!edge.alive || parent[edge.to]\
    \ != -2) continue;\n                parent[edge.to] = vertex;\n              \
    \  parent_edge[edge.to] = edge.id;\n                depth[edge.to] = depth[vertex]\
    \ + 1;\n                children[vertex].push_back(edge.to);\n               \
    \ stack.push_back(edge.to);\n            }\n        }\n        assert(int(order.size())\
    \ == n);\n\n        for (int index = n - 1; index >= 0; --index) {\n         \
    \   int vertex = order[index];\n            for (int child : children[vertex])\
    \ {\n                subtree_size[vertex] += subtree_size[child];\n          \
    \      if (\n                    heavy_child[vertex] == -1 ||\n              \
    \      subtree_size[heavy_child[vertex]] < subtree_size[child]\n             \
    \   ) {\n                    heavy_child[vertex] = child;\n                }\n\
    \            }\n            tout[vertex] = tin[vertex] + subtree_size[vertex];\n\
    \        }\n    }\n\n    int size() const {\n        return n;\n    }\n\n    bool\
    \ empty() const {\n        return n == 0;\n    }\n\n    std::pair<int, int> subtree_range(int\
    \ vertex) const {\n        assert(0 <= vertex && vertex < n);\n        return\
    \ {tin[vertex], tout[vertex]};\n    }\n\n    // Start empty. At answer(v) the\
    \ state is exactly subtree(v).\n    // Discard a light subtree with remove(v)\
    \ per vertex or one clear().\n    // Prefer the original per-vertex form if both\
    \ calls are valid.\n    template <class Add, class Reset, class Answer>\n    void\
    \ run(Add add, Reset reset, Answer answer) const {\n        if (n == 0) return;\n\
    \n        enum ActionType {\n            Process,\n            AddSubtree,\n \
    \           AddVertex,\n            AnswerVertex,\n            DiscardSubtree,\n\
    \        };\n        struct Action {\n            ActionType type;\n         \
    \   int vertex;\n            bool keep;\n        };\n\n        std::vector<Action>\
    \ actions;\n        actions.reserve(3 * std::size_t(n));\n        actions.push_back(Action{Process,\
    \ root, true});\n\n        while (!actions.empty()) {\n            Action action\
    \ = actions.back();\n            actions.pop_back();\n            int vertex =\
    \ action.vertex;\n\n            if (action.type == AddSubtree) {\n           \
    \     for (int index = tin[vertex]; index < tout[vertex]; ++index) {\n       \
    \             add(order[index]);\n                }\n            } else if (action.type\
    \ == AddVertex) {\n                add(vertex);\n            } else if (action.type\
    \ == AnswerVertex) {\n                answer(vertex);\n            } else if (action.type\
    \ == DiscardSubtree) {\n                if constexpr (std::invocable<Reset&, const\
    \ int&>) {\n                    for (int index = tin[vertex]; index < tout[vertex];\
    \ ++index) {\n                        reset(order[index]);\n                 \
    \   }\n                } else {\n                    reset();\n              \
    \  }\n            } else {\n                if (!action.keep) {\n            \
    \        actions.push_back(Action{\n                        DiscardSubtree,\n\
    \                        vertex,\n                        false,\n           \
    \         });\n                }\n                actions.push_back(Action{AnswerVertex,\
    \ vertex, false});\n                actions.push_back(Action{AddVertex, vertex,\
    \ false});\n\n                for (int child : children[vertex]) {\n         \
    \           if (child != heavy_child[vertex]) {\n                        actions.push_back(Action{\n\
    \                            AddSubtree,\n                            child,\n\
    \                            false,\n                        });\n           \
    \         }\n                }\n                if (heavy_child[vertex] != -1)\
    \ {\n                    actions.push_back(Action{\n                        Process,\n\
    \                        heavy_child[vertex],\n                        true,\n\
    \                    });\n                }\n                for (int child :\
    \ children[vertex]) {\n                    if (child != heavy_child[vertex]) {\n\
    \                        actions.push_back(Action{Process, child, false});\n \
    \                   }\n                }\n            }\n        }\n    }\n};\n\
    \n}  // namespace tree\n}  // namespace m1une\n\n\n#line 1 \"utilities/fast_io.hpp\"\
    \n\n\n\n#line 6 \"utilities/fast_io.hpp\"\n#include <cerrno>\n#include <charconv>\n\
    #line 9 \"utilities/fast_io.hpp\"\n#include <cstdio>\n#include <cstdlib>\n#line\
    \ 12 \"utilities/fast_io.hpp\"\n#include <cstring>\n#include <iterator>\n#include\
    \ <string>\n#include <sys/stat.h>\n#line 18 \"utilities/fast_io.hpp\"\n#include\
    \ <unistd.h>\n#line 20 \"utilities/fast_io.hpp\"\n\nnamespace m1une {\nnamespace\
    \ utilities {\n\nstruct FastOutput;\n\nnamespace internal {\n\n// Shared with\
    \ the convenience helpers in template.hpp.\ninline FastOutput* standard_output_instance\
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
    \        }\n        return _length != 0;\n    }\n\n    template <class T>\n  \
    \  bool read_integer_from_stream(T& value) {\n        if (!skip_spaces()) return\
    \ false;\n        int c = read_char_raw();\n\n        bool negative = false;\n\
    \        if (c == '-') {\n            negative = true;\n            c = read_char_raw();\n\
    \        }\n\n        if constexpr (internal::is_signed_v<T>) {\n            T\
    \ result = 0;\n            while ('0' <= c && c <= '9') {\n                result\
    \ = negative ? result * 10 - (c - '0')\n                                  : result\
    \ * 10 + (c - '0');\n                c = read_char_raw();\n            }\n   \
    \         value = result;\n        } else {\n            T result = 0;\n     \
    \       while ('0' <= c && c <= '9') {\n                result = result * 10 +\
    \ T(c - '0');\n                c = read_char_raw();\n            }\n         \
    \   value = negative ? T(0) - result : result;\n        }\n        return true;\n\
    \    }\n\n    bool prepare_number() {\n        if (_length - _position >= 64)\
    \ return true;\n        const int remaining = _length - _position;\n        if\
    \ (remaining > 0) std::memmove(_buffer, _buffer + _position, remaining);\n   \
    \     const int added = int(std::fread(_buffer + remaining, 1, buffer_size - remaining,\
    \ _stream));\n        _position = 0;\n        _length = remaining + added;\n \
    \       if (_length < buffer_size) _buffer[_length] = '\\0';\n        return _length\
    \ != 0;\n    }\n\n   public:\n    explicit FastInput(std::FILE* stream = stdin)\n\
    \        : _stream(stream),\n          _position(0),\n          _length(0),\n\
    \          _file_descriptor(::fileno(stream)),\n          _streaming([&] {\n \
    \             struct stat status;\n              return _file_descriptor >= 0\n\
    \                     && ::fstat(_file_descriptor, &status) == 0\n           \
    \          && !S_ISREG(status.st_mode);\n          }()) {}\n\n    FastInput(const\
    \ FastInput&) = delete;\n    FastInput& operator=(const FastInput&) = delete;\n\
    \n    int read_char_raw() {\n        if (_position == _length && !refill()) return\
    \ EOF;\n        return _buffer[_position++];\n    }\n\n    bool skip_spaces()\
    \ {\n        int c = read_char_raw();\n        while (c != EOF && c <= ' ') c\
    \ = read_char_raw();\n        if (c == EOF) return false;\n        --_position;\n\
    \        return true;\n    }\n\n    bool read(char& value) {\n        if (!skip_spaces())\
    \ return false;\n        value = char(read_char_raw());\n        return true;\n\
    \    }\n\n    bool read(std::string& value) {\n        if (!skip_spaces()) return\
    \ false;\n        value.clear();\n        while (true) {\n            const int\
    \ begin = _position;\n            while (_position < _length &&\n            \
    \       static_cast<unsigned char>(_buffer[_position]) > ' ') {\n            \
    \    ++_position;\n            }\n            value.append(_buffer + begin, _position\
    \ - begin);\n            if (_position < _length) {\n                ++_position;\n\
    \                return true;\n            }\n            if (!refill()) return\
    \ true;\n        }\n    }\n\n    bool read(bool& value) {\n        int x;\n  \
    \      if (!read(x)) return false;\n        value = x != 0;\n        return true;\n\
    \    }\n\n    template <class T>\n    std::enable_if_t<\n        internal::is_integral_v<T>\n\
    \            && !std::is_same_v<std::remove_cv_t<T>, bool>\n            && !std::is_same_v<std::remove_cv_t<T>,\
    \ char>,\n        bool\n    >\n    read(T& value) {\n        if (_streaming) return\
    \ read_integer_from_stream(value);\n        if (!prepare_number()) return false;\n\
    \        int c = static_cast<unsigned char>(_buffer[_position++]);\n        while\
    \ (c <= ' ') c = static_cast<unsigned char>(_buffer[_position++]);\n\n       \
    \ bool negative = false;\n        if (c == '-') {\n            negative = true;\n\
    \            c = static_cast<unsigned char>(_buffer[_position++]);\n        }\n\
    \n        if constexpr (internal::is_signed_v<T>) {\n            T result = 0;\n\
    \            while ('0' <= c && c <= '9') {\n                const int first =\
    \ c - '0';\n                const int second = static_cast<unsigned char>(_buffer[_position])\
    \ - '0';\n                if (0 <= second && second <= 9) {\n                \
    \    result = negative ? result * 100 - (first * 10 + second)\n              \
    \                        : result * 100 + (first * 10 + second);\n           \
    \         ++_position;\n                } else {\n                    result =\
    \ negative ? result * 10 - first : result * 10 + first;\n                }\n \
    \               c = static_cast<unsigned char>(_buffer[_position++]);\n      \
    \      }\n            value = result;\n        } else {\n            T result\
    \ = 0;\n            while ('0' <= c && c <= '9') {\n                const unsigned\
    \ first = unsigned(c - '0');\n                const int second = static_cast<unsigned\
    \ char>(_buffer[_position]) - '0';\n                if (0 <= second && second\
    \ <= 9) {\n                    result = result * 100 + T(first * 10 + unsigned(second));\n\
    \                    ++_position;\n                } else {\n                \
    \    result = result * 10 + T(first);\n                }\n                c =\
    \ static_cast<unsigned char>(_buffer[_position++]);\n            }\n         \
    \   value = negative ? T(0) - result : result;\n        }\n        if (_position\
    \ > _length) _position = _length;\n        return true;\n    }\n\n    template\
    \ <class T>\n    std::enable_if_t<std::is_floating_point_v<T>, bool>\n    read(T&\
    \ value) {\n        if (!skip_spaces()) return false;\n        int c = read_char_raw();\n\
    \        bool negative = false;\n        if (c == '-' || c == '+') {\n       \
    \     negative = c == '-';\n            c = read_char_raw();\n        }\n\n  \
    \      long double result = 0;\n        while ('0' <= c && c <= '9') {\n     \
    \       result = result * 10 + (c - '0');\n            c = read_char_raw();\n\
    \        }\n        if (c == '.') {\n            long double place = 0.1L;\n \
    \           c = read_char_raw();\n            while ('0' <= c && c <= '9') {\n\
    \                result += (c - '0') * place;\n                place *= 0.1L;\n\
    \                c = read_char_raw();\n            }\n        }\n        if (c\
    \ == 'e' || c == 'E') {\n            c = read_char_raw();\n            bool exponent_negative\
    \ = false;\n            if (c == '-' || c == '+') {\n                exponent_negative\
    \ = c == '-';\n                c = read_char_raw();\n            }\n         \
    \   int exponent = 0;\n            while ('0' <= c && c <= '9') {\n          \
    \      exponent = exponent * 10 + (c - '0');\n                c = read_char_raw();\n\
    \            }\n            long double scale = 1;\n            long double power\
    \ = 10;\n            while (exponent > 0) {\n                if (exponent & 1)\
    \ scale *= power;\n                power *= power;\n                exponent >>=\
    \ 1;\n            }\n            result = exponent_negative ? result / scale :\
    \ result * scale;\n        }\n        value = static_cast<T>(negative ? -result\
    \ : result);\n        return true;\n    }\n\n    template <class T>\n    std::enable_if_t<\n\
    \        internal::has_val_method_v<T>\n            && !internal::is_integral_v<T>\n\
    \            && !internal::is_range_v<T>,\n        bool\n    >\n    read(T& value)\
    \ {\n        long long x;\n        if (!read(x)) return false;\n        if constexpr\
    \ (internal::has_static_mod_raw_v<T>) {\n            if (x >= 0 && uint64_t(x)\
    \ < uint64_t(T::mod())) {\n                value = T::raw(uint32_t(x));\n    \
    \        } else {\n                value = T(x);\n            }\n        } else\
    \ {\n            value = T(x);\n        }\n        return true;\n    }\n\n   \
    \ template <class First, class Second>\n    bool read(std::pair<First, Second>&\
    \ value) {\n        if (!read(value.first)) return false;\n        return read(value.second);\n\
    \    }\n\n    template <class Range>\n    std::enable_if_t<\n        internal::is_range_v<Range>\n\
    \            && !internal::is_string_like_v<Range>,\n        bool\n    >\n   \
    \ read(Range& range) {\n        using StoredValue = internal::range_stored_value_t<Range>;\n\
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
    \    );\n        if (error != std::errc()) std::abort();\n        for (const char*\
    \ pointer = digits; pointer != end; pointer++) {\n            write_char(*pointer);\n\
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
    \ m1une\n\n\n#line 14 \"verify/graph/tree/dsu_on_tree.test.cpp\"\n\nnamespace\
    \ {\n\nvoid check(\n    const m1une::graph::Graph<int>& graph,\n    const std::vector<int>&\
    \ color,\n    int root\n) {\n    int n = graph.size();\n    m1une::tree::DsuOnTree<int>\
    \ dsu(graph, root);\n    assert(dsu.size() == n);\n    assert(dsu.root == root);\n\
    \n    std::vector<int> frequency(12, 0);\n    std::vector<int> answer(n, 0);\n\
    \    std::vector<int> active(n, 0);\n    int distinct = 0;\n\n    dsu.run(\n \
    \       [&](int vertex) {\n            assert(active[vertex] == 0);\n        \
    \    active[vertex] = 1;\n            if (frequency[color[vertex]]++ == 0) distinct++;\n\
    \        },\n        [&](int vertex) {\n            assert(active[vertex] == 1);\n\
    \            active[vertex] = 0;\n            if (--frequency[color[vertex]] ==\
    \ 0) distinct--;\n        },\n        [&](int vertex) {\n            answer[vertex]\
    \ = distinct;\n            for (int index = 0; index < n; ++index) {\n       \
    \         [[maybe_unused]] bool in_subtree =\n                    dsu.tin[vertex]\
    \ <= dsu.tin[index]\n                    && dsu.tin[index] < dsu.tout[vertex];\n\
    \                assert(bool(active[index]) == in_subtree);\n            }\n \
    \       }\n    );\n\n    assert(std::count(active.begin(), active.end(), 1) ==\
    \ n);\n\n    // A bit per color supports insertion and a whole-state reset without\n\
    \    // tracking how many vertices contributed each bit.\n    unsigned mask =\
    \ 0;\n    int clears = 0, size = 0, answers = 0;\n    dsu.run(\n        [&](int\
    \ v) {\n            mask |= 1u << color[v];\n            ++size;\n        },\n\
    \        [&]() {\n            assert(size > 0);\n            mask = 0;\n     \
    \       size = 0;\n            ++clears;\n        },\n        [&](int v) {\n \
    \           assert(size == dsu.subtree_size[v]);\n            assert(std::popcount(mask)\
    \ == answer[v]);\n            ++answers;\n        }\n    );\n    assert(size ==\
    \ n && answers == n && std::popcount(mask) == distinct);\n    int light_edges\
    \ = 0;\n    for (int vertex = 0; vertex < n; ++vertex) {\n        if (vertex !=\
    \ root && dsu.heavy_child[dsu.parent[vertex]] != vertex) ++light_edges;\n    \
    \    std::set<int> expected;\n        for (\n            int index = dsu.tin[vertex];\n\
    \            index < dsu.tout[vertex];\n            ++index\n        ) {\n   \
    \         expected.insert(color[dsu.order[index]]);\n        }\n        assert(answer[vertex]\
    \ == int(expected.size()));\n        assert(dsu.tout[vertex] - dsu.tin[vertex]\
    \ == dsu.subtree_size[vertex]);\n        if (dsu.heavy_child[vertex] != -1) {\n\
    \            for ([[maybe_unused]] int child : dsu.children[vertex]) {\n     \
    \           assert(\n                    dsu.subtree_size[child]\n           \
    \         <= dsu.subtree_size[dsu.heavy_child[vertex]]\n                );\n \
    \           }\n        }\n    }\n    assert(clears == light_edges);\n}\n\nvoid\
    \ test_empty() {\n    m1une::graph::Graph<int> graph(0);\n    m1une::tree::DsuOnTree<int>\
    \ dsu(graph);\n    assert(dsu.empty());\n    dsu.run(\n        [](int) { assert(false);\
    \ },\n        [](int) { assert(false); },\n        [](int) { assert(false); }\n\
    \    );\n    dsu.run(\n        [](int) { assert(false); },\n        []() { assert(false);\
    \ },\n        [](int) { assert(false); }\n    );\n}\n\nvoid test_ambiguous_reset()\
    \ {\n    m1une::graph::Graph<int> graph(3);\n    graph.add_edge(0, 1);\n    graph.add_edge(0,\
    \ 2);\n    m1une::tree::DsuOnTree dsu(graph);\n    int removed = -1;\n    dsu.run([](int)\
    \ {}, [&](int v = -1) { removed = v; }, [](int) {});\n    assert(removed == 2);\n\
    }\n\nvoid test_randomized() {\n    std::uint64_t state = 401;\n    auto random\
    \ = [&state]() {\n        state ^= state << 7;\n        state ^= state >> 9;\n\
    \        return state;\n    };\n\n    for (int trial = 0; trial < 2500; ++trial)\
    \ {\n        int n = 1 + int(random() % 60);\n        m1une::graph::Graph<int>\
    \ graph(n);\n        for (int vertex = 1; vertex < n; ++vertex) {\n          \
    \  graph.add_edge(vertex, int(random() % vertex));\n        }\n        std::vector<int>\
    \ color(n);\n        for (int& value : color) value = int(random() % 12);\n  \
    \      check(graph, color, int(random() % n));\n    }\n}\n\nvoid test_long_path()\
    \ {\n    constexpr int n = 200000;\n    m1une::graph::Graph<int> graph(n);\n \
    \   for (int vertex = 1; vertex < n; ++vertex) {\n        graph.add_edge(vertex\
    \ - 1, vertex);\n    }\n\n    m1une::tree::DsuOnTree<int> dsu(graph);\n    int\
    \ count = 0;\n    std::vector<int> answer(n);\n    dsu.run(\n        [&](int)\
    \ { count++; },\n        [&](int) { count--; },\n        [&](int vertex) { answer[vertex]\
    \ = count; }\n    );\n    assert(answer[0] == n);\n    assert(answer[n - 1] ==\
    \ 1);\n    count = 0;\n    dsu.run(\n        [&](int) { ++count; },\n        []()\
    \ { assert(false); },  // A path rooted at one end has no light edges.\n     \
    \   [&](int v) { assert(answer[v] == count); }\n    );\n    assert(count == n);\n\
    }\n\n}  // namespace\n\nint main() {\n    m1une::utilities::FastInput fast_input;\n\
    \    m1une::utilities::FastOutput fast_output;\n\n    test_empty();\n    test_ambiguous_reset();\n\
    \    test_randomized();\n    test_long_path();\n\n    int n, q;\n    fast_input\
    \ >> n >> q;\n    std::vector<long long> value(n), initial_sum(n);\n    for (auto&\
    \ x : value) fast_input >> x;\n    m1une::graph::Graph<int> graph(n);\n    for\
    \ (int v = 1; v < n; ++v) {\n        int parent;\n        fast_input >> parent;\n\
    \        graph.add_edge(parent, v);\n    }\n\n    // Compute the initial sums\
    \ with DSU on tree. Keep later increments\n    // separately in Euler order so\
    \ that queries can be answered online.\n    m1une::tree::DsuOnTree dsu(graph);\n\
    \    long long sum = 0;\n    dsu.run(\n        [&](int v) { sum += value[v]; },\n\
    \        [&]() { sum = 0; },\n        [&](int v) { initial_sum[v] = sum; }\n \
    \   );\n    m1une::ds::FenwickTree<long long> increments(n);\n    while (q--)\
    \ {\n        int type, v;\n        fast_input >> type >> v;\n        if (type\
    \ == 0) {\n            long long x;\n            fast_input >> x;\n          \
    \  increments.add(dsu.tin[v], x);\n        } else {\n            auto [left, right]\
    \ = dsu.subtree_range(v);\n            fast_output << initial_sum[v] + increments.sum(left,\
    \ right) << '\\n';\n        }\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/vertex_add_subtree_sum\"\
    \n\n#include <algorithm>\n#include <bit>\n#include <cassert>\n#include <cstdint>\n\
    #include <set>\n#include <vector>\n\n#include \"../../../ds/range_query/fenwick_tree.hpp\"\
    \n#include \"../../../graph/graph.hpp\"\n#include \"../../../graph/tree/dsu_on_tree.hpp\"\
    \n#include \"../../../utilities/fast_io.hpp\"\n\nnamespace {\n\nvoid check(\n\
    \    const m1une::graph::Graph<int>& graph,\n    const std::vector<int>& color,\n\
    \    int root\n) {\n    int n = graph.size();\n    m1une::tree::DsuOnTree<int>\
    \ dsu(graph, root);\n    assert(dsu.size() == n);\n    assert(dsu.root == root);\n\
    \n    std::vector<int> frequency(12, 0);\n    std::vector<int> answer(n, 0);\n\
    \    std::vector<int> active(n, 0);\n    int distinct = 0;\n\n    dsu.run(\n \
    \       [&](int vertex) {\n            assert(active[vertex] == 0);\n        \
    \    active[vertex] = 1;\n            if (frequency[color[vertex]]++ == 0) distinct++;\n\
    \        },\n        [&](int vertex) {\n            assert(active[vertex] == 1);\n\
    \            active[vertex] = 0;\n            if (--frequency[color[vertex]] ==\
    \ 0) distinct--;\n        },\n        [&](int vertex) {\n            answer[vertex]\
    \ = distinct;\n            for (int index = 0; index < n; ++index) {\n       \
    \         [[maybe_unused]] bool in_subtree =\n                    dsu.tin[vertex]\
    \ <= dsu.tin[index]\n                    && dsu.tin[index] < dsu.tout[vertex];\n\
    \                assert(bool(active[index]) == in_subtree);\n            }\n \
    \       }\n    );\n\n    assert(std::count(active.begin(), active.end(), 1) ==\
    \ n);\n\n    // A bit per color supports insertion and a whole-state reset without\n\
    \    // tracking how many vertices contributed each bit.\n    unsigned mask =\
    \ 0;\n    int clears = 0, size = 0, answers = 0;\n    dsu.run(\n        [&](int\
    \ v) {\n            mask |= 1u << color[v];\n            ++size;\n        },\n\
    \        [&]() {\n            assert(size > 0);\n            mask = 0;\n     \
    \       size = 0;\n            ++clears;\n        },\n        [&](int v) {\n \
    \           assert(size == dsu.subtree_size[v]);\n            assert(std::popcount(mask)\
    \ == answer[v]);\n            ++answers;\n        }\n    );\n    assert(size ==\
    \ n && answers == n && std::popcount(mask) == distinct);\n    int light_edges\
    \ = 0;\n    for (int vertex = 0; vertex < n; ++vertex) {\n        if (vertex !=\
    \ root && dsu.heavy_child[dsu.parent[vertex]] != vertex) ++light_edges;\n    \
    \    std::set<int> expected;\n        for (\n            int index = dsu.tin[vertex];\n\
    \            index < dsu.tout[vertex];\n            ++index\n        ) {\n   \
    \         expected.insert(color[dsu.order[index]]);\n        }\n        assert(answer[vertex]\
    \ == int(expected.size()));\n        assert(dsu.tout[vertex] - dsu.tin[vertex]\
    \ == dsu.subtree_size[vertex]);\n        if (dsu.heavy_child[vertex] != -1) {\n\
    \            for ([[maybe_unused]] int child : dsu.children[vertex]) {\n     \
    \           assert(\n                    dsu.subtree_size[child]\n           \
    \         <= dsu.subtree_size[dsu.heavy_child[vertex]]\n                );\n \
    \           }\n        }\n    }\n    assert(clears == light_edges);\n}\n\nvoid\
    \ test_empty() {\n    m1une::graph::Graph<int> graph(0);\n    m1une::tree::DsuOnTree<int>\
    \ dsu(graph);\n    assert(dsu.empty());\n    dsu.run(\n        [](int) { assert(false);\
    \ },\n        [](int) { assert(false); },\n        [](int) { assert(false); }\n\
    \    );\n    dsu.run(\n        [](int) { assert(false); },\n        []() { assert(false);\
    \ },\n        [](int) { assert(false); }\n    );\n}\n\nvoid test_ambiguous_reset()\
    \ {\n    m1une::graph::Graph<int> graph(3);\n    graph.add_edge(0, 1);\n    graph.add_edge(0,\
    \ 2);\n    m1une::tree::DsuOnTree dsu(graph);\n    int removed = -1;\n    dsu.run([](int)\
    \ {}, [&](int v = -1) { removed = v; }, [](int) {});\n    assert(removed == 2);\n\
    }\n\nvoid test_randomized() {\n    std::uint64_t state = 401;\n    auto random\
    \ = [&state]() {\n        state ^= state << 7;\n        state ^= state >> 9;\n\
    \        return state;\n    };\n\n    for (int trial = 0; trial < 2500; ++trial)\
    \ {\n        int n = 1 + int(random() % 60);\n        m1une::graph::Graph<int>\
    \ graph(n);\n        for (int vertex = 1; vertex < n; ++vertex) {\n          \
    \  graph.add_edge(vertex, int(random() % vertex));\n        }\n        std::vector<int>\
    \ color(n);\n        for (int& value : color) value = int(random() % 12);\n  \
    \      check(graph, color, int(random() % n));\n    }\n}\n\nvoid test_long_path()\
    \ {\n    constexpr int n = 200000;\n    m1une::graph::Graph<int> graph(n);\n \
    \   for (int vertex = 1; vertex < n; ++vertex) {\n        graph.add_edge(vertex\
    \ - 1, vertex);\n    }\n\n    m1une::tree::DsuOnTree<int> dsu(graph);\n    int\
    \ count = 0;\n    std::vector<int> answer(n);\n    dsu.run(\n        [&](int)\
    \ { count++; },\n        [&](int) { count--; },\n        [&](int vertex) { answer[vertex]\
    \ = count; }\n    );\n    assert(answer[0] == n);\n    assert(answer[n - 1] ==\
    \ 1);\n    count = 0;\n    dsu.run(\n        [&](int) { ++count; },\n        []()\
    \ { assert(false); },  // A path rooted at one end has no light edges.\n     \
    \   [&](int v) { assert(answer[v] == count); }\n    );\n    assert(count == n);\n\
    }\n\n}  // namespace\n\nint main() {\n    m1une::utilities::FastInput fast_input;\n\
    \    m1une::utilities::FastOutput fast_output;\n\n    test_empty();\n    test_ambiguous_reset();\n\
    \    test_randomized();\n    test_long_path();\n\n    int n, q;\n    fast_input\
    \ >> n >> q;\n    std::vector<long long> value(n), initial_sum(n);\n    for (auto&\
    \ x : value) fast_input >> x;\n    m1une::graph::Graph<int> graph(n);\n    for\
    \ (int v = 1; v < n; ++v) {\n        int parent;\n        fast_input >> parent;\n\
    \        graph.add_edge(parent, v);\n    }\n\n    // Compute the initial sums\
    \ with DSU on tree. Keep later increments\n    // separately in Euler order so\
    \ that queries can be answered online.\n    m1une::tree::DsuOnTree dsu(graph);\n\
    \    long long sum = 0;\n    dsu.run(\n        [&](int v) { sum += value[v]; },\n\
    \        [&]() { sum = 0; },\n        [&](int v) { initial_sum[v] = sum; }\n \
    \   );\n    m1une::ds::FenwickTree<long long> increments(n);\n    while (q--)\
    \ {\n        int type, v;\n        fast_input >> type >> v;\n        if (type\
    \ == 0) {\n            long long x;\n            fast_input >> x;\n          \
    \  increments.add(dsu.tin[v], x);\n        } else {\n            auto [left, right]\
    \ = dsu.subtree_range(v);\n            fast_output << initial_sum[v] + increments.sum(left,\
    \ right) << '\\n';\n        }\n    }\n}\n"
  dependsOn:
  - ds/range_query/fenwick_tree.hpp
  - ds/detail/fenwick_value.hpp
  - graph/graph.hpp
  - graph/tree/dsu_on_tree.hpp
  - graph/graph.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/graph/tree/dsu_on_tree.test.cpp
  requiredBy: []
  timestamp: '2026-12-22 22:26:03+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/graph/tree/dsu_on_tree.test.cpp
layout: document
redirect_from:
- /verify/verify/graph/tree/dsu_on_tree.test.cpp
- /verify/verify/graph/tree/dsu_on_tree.test.cpp.html
title: verify/graph/tree/dsu_on_tree.test.cpp
---
