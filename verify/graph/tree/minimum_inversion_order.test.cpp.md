---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: graph/graph.hpp
    title: Graph
  - icon: ':heavy_check_mark:'
    path: graph/tree/minimum_inversion_order.hpp
    title: Minimum Weighted Inversions on a Rooted Tree
  - icon: ':heavy_check_mark:'
    path: graph/tree/minimum_inversion_order.hpp
    title: Minimum Weighted Inversions on a Rooted Tree
  - icon: ':heavy_check_mark:'
    path: graph/tree/zero_one_on_tree.hpp
    title: 01 on Tree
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
    PROBLEM: https://judge.yosupo.jp/problem/rooted_tree_topological_order_with_minimum_inversions
    links:
    - https://judge.yosupo.jp/problem/rooted_tree_topological_order_with_minimum_inversions
  bundledCode: "#line 1 \"verify/graph/tree/minimum_inversion_order.test.cpp\"\n#define\
    \ PROBLEM \"https://judge.yosupo.jp/problem/rooted_tree_topological_order_with_minimum_inversions\"\
    \n\n#line 1 \"graph/tree/minimum_inversion_order.hpp\"\n\n\n\n#include <cassert>\n\
    #include <cstdint>\n#include <limits>\n#include <numeric>\n#include <set>\n#include\
    \ <utility>\n#include <vector>\n\n#line 1 \"graph/graph.hpp\"\n\n\n\n#include\
    \ <algorithm>\n#include <array>\n#line 10 \"graph/graph.hpp\"\n\nnamespace m1une\
    \ {\nnamespace graph {\n\ntemplate <class T = int>\nstruct Edge {\n    using cost_type\
    \ = T;\n\n    int from;\n    int to;\n    T cost;\n    int id;\n    bool alive;\n\
    \n    Edge() : from(-1), to(-1), cost(T()), id(-1), alive(true) {}\n    Edge(int\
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
    \ namespace graph\n}  // namespace m1une\n\n\n#line 13 \"graph/tree/minimum_inversion_order.hpp\"\
    \n\nnamespace m1une::tree {\n\nstruct MinimumInversionOrder {\n    __int128_t\
    \ cost = 0;\n    std::vector<int> order;\n};\n\nnamespace internal {\n\n// Only\
    \ the parent relation matters here. Do not accumulate edge costs.\ntemplate <class\
    \ T>\nstd::vector<int> inversion_parents(const m1une::graph::Graph<T>& graph,\
    \ int root) {\n    const int n = graph.size();\n    if (n == 0) return {};\n \
    \   assert(0 <= root && root < n);\n    assert(int(graph.edges().size()) == n\
    \ - 1);\n    std::vector<int> parent(n, -2), stack = {root};\n    parent[root]\
    \ = -1;\n    while (!stack.empty()) {\n        const int v = stack.back();\n \
    \       stack.pop_back();\n        for (const auto& e : graph[v]) {\n        \
    \    if (!e.alive || parent[e.to] != -2) continue;\n            parent[e.to] =\
    \ v;\n            stack.push_back(e.to);\n        }\n    }\n    return parent;\n\
    }\n\ntemplate <bool Restore, class Weights>\nMinimumInversionOrder merge_inversion_groups(const\
    \ std::vector<int>& parent, Weights weights) {\n    assert(parent.size() <= std::numeric_limits<int>::max());\n\
    \    const int n = int(parent.size());\n    if (n == 0) return {};\n    int root\
    \ = -1;\n    std::vector<long long> c(n), d(n);\n    std::vector<int> leader(n),\
    \ tail, next;\n    std::iota(leader.begin(), leader.end(), 0);\n    if constexpr\
    \ (Restore) {\n        tail = leader;\n        next.assign(n, -1);\n    }\n\n\
    \    // Put larger c/d first. All d=0 groups can go first, including (0,0).\n\
    \    // Treating (0,0) as tied with every ratio would break strict ordering.\n\
    \    auto before = [&](int u, int v) {\n        if ((d[u] == 0) != (d[v] == 0))\
    \ return d[u] == 0;\n        const __int128_t lhs = __int128_t(c[u]) * d[v];\n\
    \        const __int128_t rhs = __int128_t(c[v]) * d[u];\n        return lhs !=\
    \ rhs ? lhs > rhs : u < v;\n    };\n    std::set<int, decltype(before)> groups(before);\n\
    \    for (int v = 0; v < n; ++v) {\n        const auto [cv, dv] = weights(v);\n\
    \        assert(0 <= cv && 0 <= dv);\n        assert(cv <= std::numeric_limits<long\
    \ long>::max());\n        assert(dv <= std::numeric_limits<long long>::max());\n\
    \        c[v] = cv;\n        d[v] = dv;\n        if (parent[v] == -1) {\n    \
    \        assert(root == -1);\n            root = v;\n        } else {\n      \
    \      assert(0 <= parent[v] && parent[v] < n && parent[v] != v);\n          \
    \  groups.insert(v);\n        }\n    }\n    assert(root != -1);\n\n    auto find\
    \ = [&](int v) {\n        while (leader[v] != v) {\n            leader[v] = leader[leader[v]];\n\
    \            v = leader[v];\n        }\n        return v;\n    };\n    MinimumInversionOrder\
    \ result;\n    while (!groups.empty()) {\n        const int v = *groups.begin();\n\
    \        groups.erase(groups.begin());\n        const int p = find(parent[v]);\n\
    \        assert(p != v);\n        // Remove p before changing the ratio used by\
    \ the set comparator.\n        if (p != root) groups.erase(p);\n        result.cost\
    \ += __int128_t(d[p]) * c[v];\n        assert(c[p] <= std::numeric_limits<long\
    \ long>::max() - c[v]);\n        assert(d[p] <= std::numeric_limits<long long>::max()\
    \ - d[v]);\n        c[p] += c[v];\n        d[p] += d[v];\n        leader[v] =\
    \ p;\n        if constexpr (Restore) {\n            next[tail[p]] = v;\n     \
    \       tail[p] = tail[v];\n        }\n        if (p != root) groups.insert(p);\n\
    \    }\n    if constexpr (Restore) {\n        result.order.reserve(n);\n     \
    \   for (int v = root; v != -1; v = next[v]) result.order.push_back(v);\n    }\n\
    \    return result;\n}\n\n}  // namespace internal\n\n// Minimize sum_{i<j} d[order[i]]\
    \ * c[order[j]] with parents before children.\ntemplate <class Weight = long long>\n\
    MinimumInversionOrder minimum_inversion_order(\n    const std::vector<int>& parent,\
    \ const std::vector<Weight>& c, const std::vector<Weight>& d\n) {\n    static_assert(std::numeric_limits<Weight>::is_integer);\n\
    \    assert(c.size() == parent.size() && d.size() == parent.size());\n    return\
    \ internal::merge_inversion_groups<true>(parent, [&](int v) {\n        return\
    \ std::pair<Weight, Weight>{c[v], d[v]};\n    });\n}\n\ntemplate <class T, class\
    \ Weight = long long>\nMinimumInversionOrder minimum_inversion_order(\n    const\
    \ m1une::graph::Graph<T>& graph, const std::vector<Weight>& c,\n    const std::vector<Weight>&\
    \ d, int root = 0\n) {\n    return minimum_inversion_order(internal::inversion_parents(graph,\
    \ root), c, d);\n}\n\n}  // namespace m1une::tree\n\n\n#line 1 \"graph/tree/zero_one_on_tree.hpp\"\
    \n\n\n\n#line 7 \"graph/tree/zero_one_on_tree.hpp\"\n\n#line 9 \"graph/tree/zero_one_on_tree.hpp\"\
    \n\nnamespace m1une::tree {\n\ninline long long zero_one_on_tree(const std::vector<int>&\
    \ parent,\n                                  const std::vector<int>& value) {\n\
    \    assert(value.size() == parent.size());\n    auto result = internal::merge_inversion_groups<false>(parent,\
    \ [&](int v) {\n        assert(value[v] == 0 || value[v] == 1);\n        return\
    \ std::pair<int, int>{1 - value[v], value[v]};\n    });\n    return static_cast<long\
    \ long>(result.cost);\n}\n\ntemplate <class T>\nlong long zero_one_on_tree(const\
    \ m1une::graph::Graph<T>& graph,\n                           const std::vector<int>&\
    \ value, int root = 0) {\n    return zero_one_on_tree(internal::inversion_parents(graph,\
    \ root), value);\n}\n\n}  // namespace m1une::tree\n\n\n#line 1 \"utilities/fast_io.hpp\"\
    \n\n\n\n#line 6 \"utilities/fast_io.hpp\"\n#include <cerrno>\n#include <charconv>\n\
    #include <cstddef>\n#include <cstdio>\n#include <cstdlib>\n#line 12 \"utilities/fast_io.hpp\"\
    \n#include <cstring>\n#include <iterator>\n#include <string>\n#include <sys/stat.h>\n\
    #include <type_traits>\n#line 18 \"utilities/fast_io.hpp\"\n#include <unistd.h>\n\
    #line 20 \"utilities/fast_io.hpp\"\n\nnamespace m1une {\nnamespace utilities {\n\
    \nstruct FastOutput;\n\nnamespace internal {\n\n// Shared with the convenience\
    \ helpers in template.hpp.\ninline FastOutput* standard_output_instance = nullptr;\n\
    \n// Detect std::begin(x), std::end(x).\ntemplate <class T, class = void>\nstruct\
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
    \ m1une\n\n\n#line 6 \"verify/graph/tree/minimum_inversion_order.test.cpp\"\n\n\
    #line 9 \"verify/graph/tree/minimum_inversion_order.test.cpp\"\n#include <climits>\n\
    #include <random>\n#line 12 \"verify/graph/tree/minimum_inversion_order.test.cpp\"\
    \n\nusing m1une::tree::minimum_inversion_order;\n\nlong long brute_force(const\
    \ std::vector<int>& parent, const std::vector<int>& c,\n                     \
    \ const std::vector<int>& d) {\n    const int n = int(parent.size());\n    std::vector<long\
    \ long> dp(1 << n, LLONG_MAX);\n    dp[0] = 0;\n    for (int mask = 0; mask <\
    \ (1 << n); ++mask) {\n        if (dp[mask] == LLONG_MAX) continue;\n        long\
    \ long previous = 0;\n        for (int v = 0; v < n; ++v) {\n            if (mask\
    \ >> v & 1) previous += d[v];\n        }\n        for (int v = 0; v < n; ++v)\
    \ {\n            if (mask >> v & 1) continue;\n            if (parent[v] != -1\
    \ && !(mask >> parent[v] & 1)) continue;\n            const int next = mask |\
    \ (1 << v);\n            dp[next] = std::min(dp[next], dp[mask] + previous * c[v]);\n\
    \        }\n    }\n    return dp.back();\n}\n\nvoid check_order(const std::vector<int>&\
    \ parent, const std::vector<int>& c,\n                 const std::vector<int>&\
    \ d, const m1une::tree::MinimumInversionOrder& result) {\n    const int n = int(parent.size());\n\
    \    assert(int(result.order.size()) == n);\n    std::vector<bool> seen(n);\n\
    \    long long previous = 0, cost = 0;\n    for (int v : result.order) {\n   \
    \     assert(0 <= v && v < n && !seen[v]);\n        assert(parent[v] == -1 ||\
    \ seen[parent[v]]);\n        seen[v] = true;\n        cost += previous * c[v];\n\
    \        previous += d[v];\n    }\n    assert(cost == result.cost && cost == brute_force(parent,\
    \ c, d));\n}\n\nvoid randomized_test() {\n    auto empty = minimum_inversion_order(std::vector<int>{},\
    \ {}, {});\n    assert(empty.cost == 0 && empty.order.empty());\n    const long\
    \ long x = LLONG_MAX;\n    auto wide = minimum_inversion_order({-1, 0, 0}, {0LL,\
    \ x - 1, 1LL}, {x - 2, 1LL, 1LL});\n    assert(wide.cost == __int128_t(x - 2)\
    \ * x + 1);\n    assert(wide.order == std::vector<int>({0, 1, 2}));\n    const\
    \ std::vector<int> parent = {-1, 0, 0, 2, 2};\n    const std::vector<int> zeros(5);\n\
    \    check_order(parent, zeros, zeros, minimum_inversion_order(parent, zeros,\
    \ zeros));\n    std::mt19937 random(712367);\n    for (int iteration = 0; iteration\
    \ < 500; iteration++) {\n        const int n = 1 + int(random() % 9);\n      \
    \  std::vector<int> permutation(n);\n        for (int v = 0; v < n; v++) permutation[v]\
    \ = v;\n        std::shuffle(permutation.begin(), permutation.end(), random);\n\
    \n        std::vector<int> parent(n, -2);\n        const int root = permutation[0];\n\
    \        parent[root] = -1;\n        m1une::graph::Graph<int> graph(n);\n    \
    \    for (int i = 1; i < n; i++) {\n            const int v = permutation[i];\n\
    \            const int p = permutation[random() % i];\n            parent[v] =\
    \ p;\n            graph.add_edge(p, v);\n        }\n\n        std::vector<int>\
    \ c(n), d(n);\n        for (int i = 0; i < n; ++i) {\n            c[i] = random()\
    \ % 4;\n            d[i] = random() % 4;\n        }\n        check_order(parent,\
    \ c, d, minimum_inversion_order(parent, c, d));\n        check_order(parent, c,\
    \ d, minimum_inversion_order(graph, c, d, root));\n        for (int i = 0; i <\
    \ n; ++i) {\n            d[i] = random() % 2;\n            c[i] = 1 - d[i];\n\
    \        }\n        const long long expected = brute_force(parent, c, d);\n  \
    \      assert(m1une::tree::zero_one_on_tree(parent, d) == expected);\n       \
    \ assert(m1une::tree::zero_one_on_tree(graph, d, root) == expected);\n    }\n\
    }\n\nint main() {\n    randomized_test();\n    m1une::utilities::FastInput in;\n\
    \    m1une::utilities::FastOutput out;\n    int n;\n    in >> n;\n    std::vector<int>\
    \ parent(n, -1), c(n), d(n);\n    for (int v = 1; v < n; ++v) in >> parent[v];\n\
    \    in.read(c);\n    in.read(d);\n    auto [cost, order] = minimum_inversion_order(parent,\
    \ c, d);\n    out << cost << '\\n';\n    for (int i = 0; i < n; ++i) out << order[i]\
    \ << (i + 1 == n ? '\\n' : ' ');\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/rooted_tree_topological_order_with_minimum_inversions\"\
    \n\n#include \"../../../graph/tree/minimum_inversion_order.hpp\"\n#include \"\
    ../../../graph/tree/zero_one_on_tree.hpp\"\n#include \"../../../utilities/fast_io.hpp\"\
    \n\n#include <algorithm>\n#include <cassert>\n#include <climits>\n#include <random>\n\
    #include <vector>\n\nusing m1une::tree::minimum_inversion_order;\n\nlong long\
    \ brute_force(const std::vector<int>& parent, const std::vector<int>& c,\n   \
    \                   const std::vector<int>& d) {\n    const int n = int(parent.size());\n\
    \    std::vector<long long> dp(1 << n, LLONG_MAX);\n    dp[0] = 0;\n    for (int\
    \ mask = 0; mask < (1 << n); ++mask) {\n        if (dp[mask] == LLONG_MAX) continue;\n\
    \        long long previous = 0;\n        for (int v = 0; v < n; ++v) {\n    \
    \        if (mask >> v & 1) previous += d[v];\n        }\n        for (int v =\
    \ 0; v < n; ++v) {\n            if (mask >> v & 1) continue;\n            if (parent[v]\
    \ != -1 && !(mask >> parent[v] & 1)) continue;\n            const int next = mask\
    \ | (1 << v);\n            dp[next] = std::min(dp[next], dp[mask] + previous *\
    \ c[v]);\n        }\n    }\n    return dp.back();\n}\n\nvoid check_order(const\
    \ std::vector<int>& parent, const std::vector<int>& c,\n                 const\
    \ std::vector<int>& d, const m1une::tree::MinimumInversionOrder& result) {\n \
    \   const int n = int(parent.size());\n    assert(int(result.order.size()) ==\
    \ n);\n    std::vector<bool> seen(n);\n    long long previous = 0, cost = 0;\n\
    \    for (int v : result.order) {\n        assert(0 <= v && v < n && !seen[v]);\n\
    \        assert(parent[v] == -1 || seen[parent[v]]);\n        seen[v] = true;\n\
    \        cost += previous * c[v];\n        previous += d[v];\n    }\n    assert(cost\
    \ == result.cost && cost == brute_force(parent, c, d));\n}\n\nvoid randomized_test()\
    \ {\n    auto empty = minimum_inversion_order(std::vector<int>{}, {}, {});\n \
    \   assert(empty.cost == 0 && empty.order.empty());\n    const long long x = LLONG_MAX;\n\
    \    auto wide = minimum_inversion_order({-1, 0, 0}, {0LL, x - 1, 1LL}, {x - 2,\
    \ 1LL, 1LL});\n    assert(wide.cost == __int128_t(x - 2) * x + 1);\n    assert(wide.order\
    \ == std::vector<int>({0, 1, 2}));\n    const std::vector<int> parent = {-1, 0,\
    \ 0, 2, 2};\n    const std::vector<int> zeros(5);\n    check_order(parent, zeros,\
    \ zeros, minimum_inversion_order(parent, zeros, zeros));\n    std::mt19937 random(712367);\n\
    \    for (int iteration = 0; iteration < 500; iteration++) {\n        const int\
    \ n = 1 + int(random() % 9);\n        std::vector<int> permutation(n);\n     \
    \   for (int v = 0; v < n; v++) permutation[v] = v;\n        std::shuffle(permutation.begin(),\
    \ permutation.end(), random);\n\n        std::vector<int> parent(n, -2);\n   \
    \     const int root = permutation[0];\n        parent[root] = -1;\n        m1une::graph::Graph<int>\
    \ graph(n);\n        for (int i = 1; i < n; i++) {\n            const int v =\
    \ permutation[i];\n            const int p = permutation[random() % i];\n    \
    \        parent[v] = p;\n            graph.add_edge(p, v);\n        }\n\n    \
    \    std::vector<int> c(n), d(n);\n        for (int i = 0; i < n; ++i) {\n   \
    \         c[i] = random() % 4;\n            d[i] = random() % 4;\n        }\n\
    \        check_order(parent, c, d, minimum_inversion_order(parent, c, d));\n \
    \       check_order(parent, c, d, minimum_inversion_order(graph, c, d, root));\n\
    \        for (int i = 0; i < n; ++i) {\n            d[i] = random() % 2;\n   \
    \         c[i] = 1 - d[i];\n        }\n        const long long expected = brute_force(parent,\
    \ c, d);\n        assert(m1une::tree::zero_one_on_tree(parent, d) == expected);\n\
    \        assert(m1une::tree::zero_one_on_tree(graph, d, root) == expected);\n\
    \    }\n}\n\nint main() {\n    randomized_test();\n    m1une::utilities::FastInput\
    \ in;\n    m1une::utilities::FastOutput out;\n    int n;\n    in >> n;\n    std::vector<int>\
    \ parent(n, -1), c(n), d(n);\n    for (int v = 1; v < n; ++v) in >> parent[v];\n\
    \    in.read(c);\n    in.read(d);\n    auto [cost, order] = minimum_inversion_order(parent,\
    \ c, d);\n    out << cost << '\\n';\n    for (int i = 0; i < n; ++i) out << order[i]\
    \ << (i + 1 == n ? '\\n' : ' ');\n}\n"
  dependsOn:
  - graph/tree/minimum_inversion_order.hpp
  - graph/graph.hpp
  - graph/tree/zero_one_on_tree.hpp
  - graph/tree/minimum_inversion_order.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/graph/tree/minimum_inversion_order.test.cpp
  requiredBy: []
  timestamp: '2026-12-24 16:05:29+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/graph/tree/minimum_inversion_order.test.cpp
layout: document
redirect_from:
- /verify/verify/graph/tree/minimum_inversion_order.test.cpp
- /verify/verify/graph/tree/minimum_inversion_order.test.cpp.html
title: verify/graph/tree/minimum_inversion_order.test.cpp
---
