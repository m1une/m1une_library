---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: graph/cycle_detection.hpp
    title: Cycle Detection
  - icon: ':heavy_check_mark:'
    path: graph/graph.hpp
    title: Graph
  - icon: ':heavy_check_mark:'
    path: graph/order_constraints.hpp
    title: Strict and Non-strict Order Constraints
  - icon: ':heavy_check_mark:'
    path: graph/scc.hpp
    title: Strongly Connected Components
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
    PROBLEM: https://judge.yosupo.jp/problem/cycle_detection
    links:
    - https://judge.yosupo.jp/problem/cycle_detection
  bundledCode: "#line 1 \"verify/graph/order_constraints.test.cpp\"\n#define PROBLEM\
    \ \"https://judge.yosupo.jp/problem/cycle_detection\"\n\n#line 1 \"graph/cycle_detection.hpp\"\
    \n\n\n\n#include <algorithm>\n#include <cstddef>\n#include <vector>\n\n#line 1\
    \ \"graph/graph.hpp\"\n\n\n\n#line 5 \"graph/graph.hpp\"\n#include <array>\n#include\
    \ <cassert>\n#include <limits>\n#include <utility>\n#line 10 \"graph/graph.hpp\"\
    \n\nnamespace m1une {\nnamespace graph {\n\ntemplate <class T = int>\nstruct Edge\
    \ {\n    using cost_type = T;\n\n    int from;\n    int to;\n    T cost;\n   \
    \ int id;\n    bool alive;\n\n    Edge() : from(-1), to(-1), cost(T()), id(-1),\
    \ alive(true) {}\n    Edge(int from_, int to_, T cost_ = T(1), int id_ = -1, bool\
    \ alive_ = true)\n        : from(from_), to(to_), cost(cost_), id(id_), alive(alive_)\
    \ {}\n\n    int other(int v) const {\n        assert(v == from || v == to);\n\
    \        return from ^ to ^ v;\n    }\n};\n\ntemplate <class T = int>\nstruct\
    \ Graph {\n    using edge_type = Edge<T>;\n    using cost_type = T;\n\n   private:\n\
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
    \ namespace graph\n}  // namespace m1une\n\n\n#line 9 \"graph/cycle_detection.hpp\"\
    \n\nnamespace m1une {\nnamespace graph {\n\nstruct Cycle {\n    std::vector<int>\
    \ vertices;\n    std::vector<int> edge_ids;\n\n    bool empty() const {\n    \
    \    return vertices.empty();\n    }\n};\n\ninline Cycle restore_cycle(int from,\
    \ int to, int closing_edge, const std::vector<int>& parent,\n                \
    \           const std::vector<int>& parent_edge) {\n    Cycle result;\n    result.vertices.push_back(to);\n\
    \n    std::vector<int> middle_vertices;\n    std::vector<int> middle_edges;\n\
    \    for (int v = from; v != to; v = parent[v]) {\n        middle_vertices.push_back(v);\n\
    \        middle_edges.push_back(parent_edge[v]);\n    }\n    std::reverse(middle_vertices.begin(),\
    \ middle_vertices.end());\n    std::reverse(middle_edges.begin(), middle_edges.end());\n\
    \n    result.vertices.insert(result.vertices.end(), middle_vertices.begin(), middle_vertices.end());\n\
    \    result.vertices.push_back(to);\n    result.edge_ids.insert(result.edge_ids.end(),\
    \ middle_edges.begin(), middle_edges.end());\n    result.edge_ids.push_back(closing_edge);\n\
    \    return result;\n}\n\ntemplate <class T>\nCycle find_directed_cycle(const\
    \ Graph<T>& g) {\n    int n = g.size();\n    std::vector<int> color(n, 0), parent(n,\
    \ -1), parent_edge(n, -1);\n    struct Frame {\n        int vertex;\n        std::size_t\
    \ next_edge;\n    };\n\n    std::vector<Frame> stack;\n    stack.reserve(n);\n\
    \    for (int start = 0; start < n; start++) {\n        if (color[start] != 0)\
    \ continue;\n        color[start] = 1;\n        stack.push_back(Frame{start, 0});\n\
    \        while (!stack.empty()) {\n            Frame& frame = stack.back();\n\
    \            const int vertex = frame.vertex;\n            const auto& adjacency\
    \ = g[vertex];\n            while (\n                frame.next_edge < adjacency.size()\
    \ &&\n                !adjacency[frame.next_edge].alive\n            ) {\n   \
    \             frame.next_edge++;\n            }\n            if (frame.next_edge\
    \ == adjacency.size()) {\n                color[vertex] = 2;\n               \
    \ stack.pop_back();\n                continue;\n            }\n\n            const\
    \ auto& edge = adjacency[frame.next_edge++];\n            const int to = edge.to;\n\
    \            const int edge_id = edge.id;\n            if (color[to] == 0) {\n\
    \                parent[to] = vertex;\n                parent_edge[to] = edge_id;\n\
    \                color[to] = 1;\n                stack.push_back(Frame{to, 0});\n\
    \            } else if (color[to] == 1) {\n                return restore_cycle(vertex,\
    \ to, edge_id, parent, parent_edge);\n            }\n        }\n    }\n    return\
    \ Cycle();\n}\n\ntemplate <class T>\nCycle find_undirected_cycle(const Graph<T>&\
    \ g) {\n    int n = g.size();\n    std::vector<int> color(n, 0), parent(n, -1),\
    \ parent_edge(n, -1);\n    struct Frame {\n        int vertex;\n        std::size_t\
    \ next_edge;\n    };\n\n    std::vector<Frame> stack;\n    stack.reserve(n);\n\
    \    for (int start = 0; start < n; start++) {\n        if (color[start] != 0)\
    \ continue;\n        color[start] = 1;\n        stack.push_back(Frame{start, 0});\n\
    \        while (!stack.empty()) {\n            Frame& frame = stack.back();\n\
    \            const int vertex = frame.vertex;\n            const auto& adjacency\
    \ = g[vertex];\n            while (\n                frame.next_edge < adjacency.size()\
    \ &&\n                (\n                    !adjacency[frame.next_edge].alive\
    \ ||\n                    adjacency[frame.next_edge].id == parent_edge[vertex]\n\
    \                )\n            ) {\n                frame.next_edge++;\n    \
    \        }\n            if (frame.next_edge == adjacency.size()) {\n         \
    \       color[vertex] = 2;\n                stack.pop_back();\n              \
    \  continue;\n            }\n\n            const auto& edge = adjacency[frame.next_edge++];\n\
    \            const int to = edge.to;\n            const int edge_id = edge.id;\n\
    \            if (color[to] == 0) {\n                parent[to] = vertex;\n   \
    \             parent_edge[to] = edge_id;\n                color[to] = 1;\n   \
    \             stack.push_back(Frame{to, 0});\n            } else if (color[to]\
    \ == 1) {\n                return restore_cycle(vertex, to, edge_id, parent, parent_edge);\n\
    \            }\n        }\n    }\n    return Cycle();\n}\n\n}  // namespace graph\n\
    }  // namespace m1une\n\n\n#line 1 \"graph/order_constraints.hpp\"\n\n\n\n#line\
    \ 6 \"graph/order_constraints.hpp\"\n#include <optional>\n#line 8 \"graph/order_constraints.hpp\"\
    \n\n#line 1 \"graph/scc.hpp\"\n\n\n\n#line 9 \"graph/scc.hpp\"\n\n#line 11 \"\
    graph/scc.hpp\"\n\nnamespace m1une {\nnamespace graph {\n\nstruct SccResult {\n\
    \    int count;\n    std::vector<int> comp;\n    std::vector<std::vector<int>>\
    \ groups;\n\n    bool same(int u, int v) const {\n        assert(0 <= u && u <\
    \ int(comp.size()));\n        assert(0 <= v && v < int(comp.size()));\n      \
    \  return comp[u] == comp[v];\n    }\n\n    template <class T>\n    Graph<int>\
    \ dag(const Graph<T>& g) const {\n        assert(int(comp.size()) == g.size());\n\
    \        // Deduplicate while scanning each component. Store only distinct edges.\n\
    \        std::vector<int> last(count, -1), offset(count + 1), to;\n        bool\
    \ sorted = true;\n        for (int a = 0; a < count; ++a) {\n            int previous\
    \ = -1;\n            for (int v : groups[a]) {\n                for (const auto&\
    \ e : g[v]) {\n                    if (!e.alive) continue;\n                 \
    \   int b = comp[e.to];\n                    if (a == b || last[b] == a) continue;\n\
    \                    last[b] = a;\n                    if (previous > b) sorted\
    \ = false;\n                    previous = b;\n                    to.push_back(b);\n\
    \                }\n            }\n            offset[a + 1] = int(to.size());\n\
    \        }\n\n        if (!sorted) {\n            // Group sources by destination,\
    \ then scatter in increasing\n            // destination order to retain lexicographic\
    \ edge IDs.\n            std::fill(last.begin(), last.end(), 0);\n           \
    \ for (int b : to) ++last[b];\n            for (int b = 1; b < count; ++b) last[b]\
    \ += last[b - 1];\n            std::vector<int> from(to.size());\n           \
    \ for (int a = 0; a < count; ++a) {\n                for (int i = offset[a]; i\
    \ < offset[a + 1]; ++i) from[--last[to[i]]] = a;\n            }\n            auto\
    \ cursor = offset;\n            for (int b = 0; b < count; ++b) {\n          \
    \      int end = b + 1 < count ? last[b + 1] : int(to.size());\n             \
    \   for (int i = last[b]; i < end; ++i) to[cursor[from[i]]++] = b;\n         \
    \   }\n        }\n        Graph<int> result(count);\n        for (int a = 0; a\
    \ < count; ++a) {\n            for (int i = offset[a]; i < offset[a + 1]; ++i)\
    \ result.add_directed_edge(a, to[i]);\n        }\n        return result;\n   \
    \ }\n};\n\ntemplate <class T>\nSccResult strongly_connected_components(const Graph<T>&\
    \ g) {\n    const int n = g.size();\n    std::vector<std::vector<int>> reverse_graph(n);\n\
    \    for (int vertex = 0; vertex < n; vertex++) {\n        for (const auto& edge\
    \ : g[vertex]) {\n            if (edge.alive) reverse_graph[edge.to].push_back(vertex);\n\
    \        }\n    }\n\n    std::vector<char> seen(n, false);\n    std::vector<int>\
    \ order;\n    order.reserve(n);\n    std::vector<std::pair<int, std::size_t>>\
    \ dfs_stack;\n    for (int start = 0; start < n; start++) {\n        if (seen[start])\
    \ continue;\n        seen[start] = true;\n        dfs_stack.emplace_back(start,\
    \ 0);\n        while (!dfs_stack.empty()) {\n            int vertex = dfs_stack.back().first;\n\
    \            std::size_t& edge_index = dfs_stack.back().second;\n            while\
    \ (edge_index < g[vertex].size() &&\n                   !g[vertex][edge_index].alive)\
    \ {\n                edge_index++;\n            }\n            if (edge_index\
    \ == g[vertex].size()) {\n                order.push_back(vertex);\n         \
    \       dfs_stack.pop_back();\n                continue;\n            }\n    \
    \        const int to = g[vertex][edge_index++].to;\n            if (!seen[to])\
    \ {\n                seen[to] = true;\n                dfs_stack.emplace_back(to,\
    \ 0);\n            }\n        }\n    }\n\n    std::vector<int> comp(n, -1);\n\
    \    std::vector<std::vector<int>> groups;\n    std::vector<int> stack;\n    for\
    \ (auto iterator = order.rbegin(); iterator != order.rend(); ++iterator) {\n \
    \       const int start = *iterator;\n        if (comp[start] != -1) continue;\n\
    \        const int component = int(groups.size());\n        groups.emplace_back();\n\
    \        comp[start] = component;\n        stack.push_back(start);\n        while\
    \ (!stack.empty()) {\n            const int vertex = stack.back();\n         \
    \   stack.pop_back();\n            groups.back().push_back(vertex);\n        \
    \    for (int to : reverse_graph[vertex]) {\n                if (comp[to] != -1)\
    \ continue;\n                comp[to] = component;\n                stack.push_back(to);\n\
    \            }\n        }\n    }\n\n    return SccResult{int(groups.size()), std::move(comp),\
    \ std::move(groups)};\n}\n\n}  // namespace graph\n}  // namespace m1une\n\n\n\
    #line 10 \"graph/order_constraints.hpp\"\n\nnamespace m1une::graph {\n\n// Each\
    \ active edge u -> v encodes x[u] + cost <= x[v], with cost 0 or 1.\n// Return\
    \ the componentwise least nonnegative integer solution, if it exists.\ninline\
    \ std::optional<std::vector<int>> solve_order_constraints(const Graph<int>& g)\
    \ {\n    const auto scc = strongly_connected_components(g);\n    std::vector<int>\
    \ lower(scc.count), answer(g.size());\n    // Components are already topologically\
    \ ordered. No condensed graph needed.\n    for (int c = 0; c < scc.count; ++c)\
    \ {\n        for (int u : scc.groups[c]) {\n            answer[u] = lower[c];\n\
    \            for (const auto& e : g[u]) {\n                if (!e.alive) continue;\n\
    \                assert(e.cost == 0 || e.cost == 1);\n                const int\
    \ d = scc.comp[e.to];\n                if (c == d) {\n                    if (e.cost\
    \ == 1) return std::nullopt;\n                } else {\n                    lower[d]\
    \ = std::max(lower[d], lower[c] + e.cost);\n                }\n            }\n\
    \        }\n    }\n    return answer;\n}\n\n}  // namespace m1une::graph\n\n\n\
    #line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line 6 \"utilities/fast_io.hpp\"\n#include\
    \ <cerrno>\n#include <charconv>\n#line 9 \"utilities/fast_io.hpp\"\n#include <cstdio>\n\
    #include <cstdlib>\n#include <cstdint>\n#include <cstring>\n#include <iterator>\n\
    #include <string>\n#include <sys/stat.h>\n#include <type_traits>\n#line 18 \"\
    utilities/fast_io.hpp\"\n#include <unistd.h>\n#line 20 \"utilities/fast_io.hpp\"\
    \n\nnamespace m1une {\nnamespace utilities {\n\nstruct FastOutput;\n\nnamespace\
    \ internal {\n\n// Shared with the convenience helpers in template.hpp.\ninline\
    \ FastOutput* standard_output_instance = nullptr;\n\n// Detect std::begin(x),\
    \ std::end(x).\ntemplate <class T, class = void>\nstruct is_range : std::false_type\
    \ {};\n\ntemplate <class T>\nstruct is_range<T, std::void_t<\n    decltype(std::begin(std::declval<T&>())),\n\
    \    decltype(std::end(std::declval<T&>()))\n>> : std::true_type {};\n\ntemplate\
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
    \ m1une\n\n\n#line 6 \"verify/graph/order_constraints.test.cpp\"\n\n#line 9 \"\
    verify/graph/order_constraints.test.cpp\"\n#include <random>\n#line 12 \"verify/graph/order_constraints.test.cpp\"\
    \n\nusing namespace m1une::graph;\n\n// Relax all inequalities from zero. A change\
    \ in round n implies a positive cycle.\nstd::optional<std::vector<int>> naive(const\
    \ Graph<>& g) {\n    std::vector<int> x(g.size());\n    for (int i = 0; i < g.size();\
    \ ++i) {\n        bool changed = false;\n        for (int u = 0; u < g.size();\
    \ ++u) {\n            for (const auto& e : g[u]) {\n                if (!e.alive\
    \ || x[e.to] >= x[u] + e.cost) continue;\n                x[e.to] = x[u] + e.cost;\n\
    \                changed = true;\n            }\n        }\n        if (!changed)\
    \ break;\n        if (i + 1 == g.size()) return std::nullopt;\n    }\n    return\
    \ x;\n}\n\nvoid check_constraints() {\n    Graph<> equal(3);\n    equal.add_directed_edge(0,\
    \ 1, 0);\n    equal.add_directed_edge(1, 0, 0);\n    equal.add_directed_edge(2,\
    \ 1, 1);\n    const std::vector<int> expected{1, 1, 0};\n    assert(solve_order_constraints(equal)\
    \ == expected);\n    int id = equal.add_directed_edge(0, 1, 1);\n    assert(!solve_order_constraints(equal));\n\
    \    equal.set_edge_alive(id, false);\n    assert(solve_order_constraints(equal)\
    \ == expected);\n    std::mt19937 rng(291);\n    for (int t = 0; t < 1000; ++t)\
    \ {\n        int n = rng() % 18, m = n ? rng() % 50 : 0;\n        Graph<> g(n);\n\
    \        for (int i = 0; i < m; ++i) {\n            int u = rng() % n, v = rng()\
    \ % n;\n            if (t % 2 && u > v) std::swap(u, v);\n            int edge\
    \ = g.add_directed_edge(u, v, rng() % 2);\n            if (rng() % 4 == 0) g.set_edge_alive(edge,\
    \ false);\n        }\n        assert(solve_order_constraints(g) == naive(g));\n\
    \    }\n}\n\nint main() {\n    check_constraints();\n    m1une::utilities::FastInput\
    \ in;\n    m1une::utilities::FastOutput out;\n    int n, m;\n    in >> n >> m;\n\
    \    Graph<> g(n);\n    while (m--) {\n        int u, v;\n        in >> u >> v;\n\
    \        g.add_directed_edge(u, v, 1);\n    }\n    if (auto x = solve_order_constraints(g))\
    \ {\n        for (int u = 0; u < n; ++u) {\n            for (const auto& e : g[u])\
    \ assert((*x)[u] < (*x)[e.to]);\n        }\n        out.println(-1);\n    } else\
    \ {\n        auto cycle = find_directed_cycle(g);\n        assert(!cycle.empty());\n\
    \        out.println(cycle.edge_ids.size());\n        for (int id : cycle.edge_ids)\
    \ out.println(id);\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/cycle_detection\"\n\n#include\
    \ \"../../graph/cycle_detection.hpp\"\n#include \"../../graph/order_constraints.hpp\"\
    \n#include \"../../utilities/fast_io.hpp\"\n\n#include <cassert>\n#include <optional>\n\
    #include <random>\n#include <utility>\n#include <vector>\n\nusing namespace m1une::graph;\n\
    \n// Relax all inequalities from zero. A change in round n implies a positive\
    \ cycle.\nstd::optional<std::vector<int>> naive(const Graph<>& g) {\n    std::vector<int>\
    \ x(g.size());\n    for (int i = 0; i < g.size(); ++i) {\n        bool changed\
    \ = false;\n        for (int u = 0; u < g.size(); ++u) {\n            for (const\
    \ auto& e : g[u]) {\n                if (!e.alive || x[e.to] >= x[u] + e.cost)\
    \ continue;\n                x[e.to] = x[u] + e.cost;\n                changed\
    \ = true;\n            }\n        }\n        if (!changed) break;\n        if\
    \ (i + 1 == g.size()) return std::nullopt;\n    }\n    return x;\n}\n\nvoid check_constraints()\
    \ {\n    Graph<> equal(3);\n    equal.add_directed_edge(0, 1, 0);\n    equal.add_directed_edge(1,\
    \ 0, 0);\n    equal.add_directed_edge(2, 1, 1);\n    const std::vector<int> expected{1,\
    \ 1, 0};\n    assert(solve_order_constraints(equal) == expected);\n    int id\
    \ = equal.add_directed_edge(0, 1, 1);\n    assert(!solve_order_constraints(equal));\n\
    \    equal.set_edge_alive(id, false);\n    assert(solve_order_constraints(equal)\
    \ == expected);\n    std::mt19937 rng(291);\n    for (int t = 0; t < 1000; ++t)\
    \ {\n        int n = rng() % 18, m = n ? rng() % 50 : 0;\n        Graph<> g(n);\n\
    \        for (int i = 0; i < m; ++i) {\n            int u = rng() % n, v = rng()\
    \ % n;\n            if (t % 2 && u > v) std::swap(u, v);\n            int edge\
    \ = g.add_directed_edge(u, v, rng() % 2);\n            if (rng() % 4 == 0) g.set_edge_alive(edge,\
    \ false);\n        }\n        assert(solve_order_constraints(g) == naive(g));\n\
    \    }\n}\n\nint main() {\n    check_constraints();\n    m1une::utilities::FastInput\
    \ in;\n    m1une::utilities::FastOutput out;\n    int n, m;\n    in >> n >> m;\n\
    \    Graph<> g(n);\n    while (m--) {\n        int u, v;\n        in >> u >> v;\n\
    \        g.add_directed_edge(u, v, 1);\n    }\n    if (auto x = solve_order_constraints(g))\
    \ {\n        for (int u = 0; u < n; ++u) {\n            for (const auto& e : g[u])\
    \ assert((*x)[u] < (*x)[e.to]);\n        }\n        out.println(-1);\n    } else\
    \ {\n        auto cycle = find_directed_cycle(g);\n        assert(!cycle.empty());\n\
    \        out.println(cycle.edge_ids.size());\n        for (int id : cycle.edge_ids)\
    \ out.println(id);\n    }\n}\n"
  dependsOn:
  - graph/cycle_detection.hpp
  - graph/graph.hpp
  - graph/order_constraints.hpp
  - graph/scc.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/graph/order_constraints.test.cpp
  requiredBy: []
  timestamp: '2026-12-24 16:05:29+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/graph/order_constraints.test.cpp
layout: document
redirect_from:
- /verify/verify/graph/order_constraints.test.cpp
- /verify/verify/graph/order_constraints.test.cpp.html
title: verify/graph/order_constraints.test.cpp
---
