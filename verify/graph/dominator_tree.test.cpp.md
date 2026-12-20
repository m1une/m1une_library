---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: graph/dominator_tree.hpp
    title: Dominator Tree
  - icon: ':heavy_check_mark:'
    path: graph/graph.hpp
    title: Graph
  - icon: ':heavy_check_mark:'
    path: graph/graph.hpp
    title: Graph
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
    PROBLEM: https://judge.yosupo.jp/problem/dominatortree
    links:
    - https://judge.yosupo.jp/problem/dominatortree
  bundledCode: "#line 1 \"verify/graph/dominator_tree.test.cpp\"\n#define PROBLEM\
    \ \"https://judge.yosupo.jp/problem/dominatortree\"\n\n#line 1 \"graph/dominator_tree.hpp\"\
    \n\n\n\n#include <cassert>\n#include <utility>\n#include <vector>\n\n#line 1 \"\
    graph/graph.hpp\"\n\n\n\n#include <algorithm>\n#include <array>\n#line 9 \"graph/graph.hpp\"\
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
    \      assert(0 <= to && to < _n);\n        int id = _edge_count++;\n        int\
    \ idx = int(_g[from].size());\n        _g[from].push_back(edge_type(from, to,\
    \ cost, id));\n        _edge_positions.emplace_back();\n        _edge_positions.back().push_back({from,\
    \ idx});\n        return id;\n    }\n\n    int add_edge(int u, int v, T cost =\
    \ T(1)) {\n        assert(0 <= u && u < _n);\n        assert(0 <= v && v < _n);\n\
    \        int id = _edge_count++;\n        int u_idx = int(_g[u].size());\n   \
    \     _g[u].push_back(edge_type(u, v, cost, id));\n        int v_idx = int(_g[v].size());\n\
    \        _g[v].push_back(edge_type(v, u, cost, id));\n        _edge_positions.emplace_back();\n\
    \        _edge_positions.back().push_back({u, u_idx});\n        _edge_positions.back().push_back({v,\
    \ v_idx});\n        return id;\n    }\n\n    // Rebuild the edge-id index after\
    \ sorting, including both arcs of a loop.\n    template <class Compare>\n    void\
    \ sort_adjacency(Compare comp) {\n        for (auto& arcs : _g) std::sort(arcs.begin(),\
    \ arcs.end(), comp);\n        for (auto& positions : _edge_positions) positions.size\
    \ = 0;\n        for (int v = 0; v < _n; ++v) {\n            for (int i = 0; i\
    \ < int(_g[v].size()); ++i) {\n                _edge_positions[_g[v][i].id].push_back({v,\
    \ i});\n            }\n        }\n    }\n\n    void set_edge_alive(int id, bool\
    \ alive) {\n        assert(0 <= id && id < _edge_count);\n        for (int i =\
    \ 0; i < _edge_positions[id].size; ++i) {\n            auto [v, idx] = _edge_positions[id].value[i];\n\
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
    \ namespace graph\n}  // namespace m1une\n\n\n#line 9 \"graph/dominator_tree.hpp\"\
    \n\nnamespace m1une {\nnamespace graph {\n\nstruct DominatorTree {\n    int root;\n\
    \    std::vector<int> immediate_dominator;\n    std::vector<std::vector<int>>\
    \ children;\n    std::vector<int> dfs_order;\n    std::vector<int> tin;\n    std::vector<int>\
    \ tout;\n\n    int size() const {\n        return int(immediate_dominator.size());\n\
    \    }\n\n    bool reachable(int vertex) const {\n        assert(0 <= vertex &&\
    \ vertex < size());\n        return immediate_dominator[vertex] != -1;\n    }\n\
    \n    bool dominates(int ancestor, int vertex) const {\n        assert(0 <= ancestor\
    \ && ancestor < size());\n        assert(0 <= vertex && vertex < size());\n  \
    \      return\n            reachable(ancestor) &&\n            reachable(vertex)\
    \ &&\n            tin[ancestor] <= tin[vertex] &&\n            tin[vertex] < tout[ancestor];\n\
    \    }\n};\n\n// Lengauer-Tarjan immediate dominators from one start vertex.\n\
    template <class T>\nDominatorTree dominator_tree(const Graph<T>& graph, int root)\
    \ {\n    int n = graph.size();\n    assert(0 <= root && root < n);\n\n    std::vector<int>\
    \ dfs_index(n, -1);\n    std::vector<int> vertex;\n    std::vector<int> parent_vertex(n,\
    \ -1);\n    std::vector<std::pair<int, int>> stack;\n    dfs_index[root] = 0;\n\
    \    vertex.push_back(root);\n    stack.emplace_back(root, 0);\n\n    while (!stack.empty())\
    \ {\n        int current = stack.back().first;\n        int& edge_index = stack.back().second;\n\
    \        if (edge_index == int(graph[current].size())) {\n            stack.pop_back();\n\
    \            continue;\n        }\n        const auto& edge = graph[current][edge_index++];\n\
    \        if (!edge.alive || dfs_index[edge.to] != -1) continue;\n        parent_vertex[edge.to]\
    \ = current;\n        dfs_index[edge.to] = int(vertex.size());\n        vertex.push_back(edge.to);\n\
    \        stack.emplace_back(edge.to, 0);\n    }\n\n    int reachable_count = int(vertex.size());\n\
    \    std::vector<std::vector<int>> predecessor(reachable_count);\n    for (int\
    \ from : vertex) {\n        for (const auto& edge : graph[from]) {\n         \
    \   if (!edge.alive || dfs_index[edge.to] == -1) continue;\n            predecessor[dfs_index[edge.to]].push_back(dfs_index[from]);\n\
    \        }\n    }\n\n    std::vector<int> parent(reachable_count, -1);\n    for\
    \ (int index = 1; index < reachable_count; ++index) {\n        parent[index] =\
    \ dfs_index[parent_vertex[vertex[index]]];\n    }\n\n    std::vector<int> semi(reachable_count);\n\
    \    std::vector<int> idom(reachable_count, -1);\n    std::vector<int> ancestor(reachable_count,\
    \ -1);\n    std::vector<int> label(reachable_count);\n    std::vector<std::vector<int>>\
    \ bucket(reachable_count);\n    for (int index = 0; index < reachable_count; ++index)\
    \ {\n        semi[index] = index;\n        label[index] = index;\n    }\n\n  \
    \  auto compress = [&](int start) {\n        std::vector<int> path;\n        int\
    \ current = start;\n        while (\n            ancestor[current] != -1 &&\n\
    \            ancestor[ancestor[current]] != -1\n        ) {\n            path.push_back(current);\n\
    \            current = ancestor[current];\n        }\n        for (int index =\
    \ int(path.size()) - 1; index >= 0; --index) {\n            int node = path[index];\n\
    \            int parent_node = ancestor[node];\n            if (semi[label[parent_node]]\
    \ < semi[label[node]]) {\n                label[node] = label[parent_node];\n\
    \            }\n            ancestor[node] = ancestor[parent_node];\n        }\n\
    \    };\n\n    auto eval = [&](int node) {\n        if (ancestor[node] == -1)\
    \ return label[node];\n        compress(node);\n        int parent_node = ancestor[node];\n\
    \        if (semi[label[parent_node]] < semi[label[node]]) {\n            return\
    \ label[parent_node];\n        }\n        return label[node];\n    };\n\n    for\
    \ (int current = reachable_count - 1; current >= 1; --current) {\n        for\
    \ (int previous : predecessor[current]) {\n            semi[current] = std::min(semi[current],\
    \ semi[eval(previous)]);\n        }\n        bucket[semi[current]].push_back(current);\n\
    \        ancestor[current] = parent[current];\n\n        int parent_node = parent[current];\n\
    \        for (int node : bucket[parent_node]) {\n            int best = eval(node);\n\
    \            idom[node] =\n                semi[best] < semi[node] ? best : parent_node;\n\
    \        }\n        bucket[parent_node].clear();\n    }\n\n    for (int current\
    \ = 1; current < reachable_count; ++current) {\n        if (idom[current] != semi[current])\
    \ {\n            idom[current] = idom[idom[current]];\n        }\n    }\n    idom[0]\
    \ = 0;\n\n    DominatorTree result;\n    result.root = root;\n    result.immediate_dominator.assign(n,\
    \ -1);\n    result.children.assign(n, {});\n    result.dfs_order = vertex;\n \
    \   for (int index = 0; index < reachable_count; ++index) {\n        int current\
    \ = vertex[index];\n        int dominator = vertex[idom[index]];\n        result.immediate_dominator[current]\
    \ = dominator;\n        if (current != root) result.children[dominator].push_back(current);\n\
    \    }\n\n    result.tin.assign(n, -1);\n    result.tout.assign(n, -1);\n    int\
    \ timer = 0;\n    std::vector<std::pair<int, int>> tree_stack;\n    tree_stack.emplace_back(root,\
    \ 0);\n    result.tin[root] = timer++;\n    while (!tree_stack.empty()) {\n  \
    \      int current = tree_stack.back().first;\n        int& child_index = tree_stack.back().second;\n\
    \        if (child_index == int(result.children[current].size())) {\n        \
    \    result.tout[current] = timer;\n            tree_stack.pop_back();\n     \
    \       continue;\n        }\n        int child = result.children[current][child_index++];\n\
    \        result.tin[child] = timer++;\n        tree_stack.emplace_back(child,\
    \ 0);\n    }\n    return result;\n}\n\n}  // namespace graph\n}  // namespace\
    \ m1une\n\n\n#line 4 \"verify/graph/dominator_tree.test.cpp\"\n\n#line 6 \"verify/graph/dominator_tree.test.cpp\"\
    \n#include <cstdint>\n#line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line 6 \"utilities/fast_io.hpp\"\
    \n#include <cerrno>\n#include <charconv>\n#include <cstddef>\n#include <cstdio>\n\
    #include <cstdlib>\n#line 12 \"utilities/fast_io.hpp\"\n#include <cstring>\n#include\
    \ <iterator>\n#include <string>\n#include <sys/stat.h>\n#include <type_traits>\n\
    #line 18 \"utilities/fast_io.hpp\"\n#include <unistd.h>\n#line 20 \"utilities/fast_io.hpp\"\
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
    \ m1une\n\n\n#line 9 \"verify/graph/dominator_tree.test.cpp\"\n\n#line 11 \"verify/graph/dominator_tree.test.cpp\"\
    \n\nnamespace {\n\nstd::vector<int> brute_idom(\n    const m1une::graph::Graph<>&\
    \ graph,\n    int root\n) {\n    int n = graph.size();\n    std::vector<char>\
    \ reachable(n, false);\n    std::vector<int> stack = {root};\n    reachable[root]\
    \ = true;\n    while (!stack.empty()) {\n        int current = stack.back();\n\
    \        stack.pop_back();\n        for (const auto& edge : graph[current]) {\n\
    \            if (!edge.alive || reachable[edge.to]) continue;\n            reachable[edge.to]\
    \ = true;\n            stack.push_back(edge.to);\n        }\n    }\n\n    std::vector<std::vector<char>>\
    \ dominator(\n        n,\n        std::vector<char>(n, false)\n    );\n    for\
    \ (int vertex = 0; vertex < n; ++vertex) {\n        if (!reachable[vertex]) continue;\n\
    \        if (vertex == root) {\n            dominator[vertex][root] = true;\n\
    \        } else {\n            for (int candidate = 0; candidate < n; ++candidate)\
    \ {\n                dominator[vertex][candidate] = reachable[candidate];\n  \
    \          }\n        }\n    }\n\n    bool changed = true;\n    while (changed)\
    \ {\n        changed = false;\n        for (int vertex = 0; vertex < n; ++vertex)\
    \ {\n            if (!reachable[vertex] || vertex == root) continue;\n       \
    \     std::vector<char> next(n, true);\n            bool has_predecessor = false;\n\
    \            for (int from = 0; from < n; ++from) {\n                for (const\
    \ auto& edge : graph[from]) {\n                    if (\n                    \
    \    edge.alive &&\n                        edge.to == vertex &&\n           \
    \             reachable[from]\n                    ) {\n                     \
    \   if (!has_predecessor) {\n                            next = dominator[from];\n\
    \                            has_predecessor = true;\n                       \
    \ } else {\n                            for (int candidate = 0; candidate < n;\
    \ ++candidate) {\n                                next[candidate] =\n        \
    \                            next[candidate]\n                               \
    \     && dominator[from][candidate];\n                            }\n        \
    \                }\n                    }\n                }\n            }\n\
    \            next[vertex] = true;\n            if (next != dominator[vertex])\
    \ {\n                dominator[vertex] = std::move(next);\n                changed\
    \ = true;\n            }\n        }\n    }\n\n    std::vector<int> result(n, -1);\n\
    \    result[root] = root;\n    for (int vertex = 0; vertex < n; ++vertex) {\n\
    \        if (!reachable[vertex] || vertex == root) continue;\n        for (int\
    \ candidate = 0; candidate < n; ++candidate) {\n            if (\n           \
    \     candidate == vertex ||\n                !dominator[vertex][candidate]\n\
    \            ) {\n                continue;\n            }\n            bool immediate\
    \ = true;\n            for (int other = 0; other < n; ++other) {\n           \
    \     if (\n                    other == vertex ||\n                    other\
    \ == candidate ||\n                    !dominator[vertex][other]\n           \
    \     ) {\n                    continue;\n                }\n                if\
    \ (dominator[other][candidate]) {\n                    immediate = false;\n  \
    \                  break;\n                }\n            }\n            if (immediate)\
    \ {\n                result[vertex] = candidate;\n                break;\n   \
    \         }\n        }\n    }\n    return result;\n}\n\nvoid test_randomized()\
    \ {\n    std::uint64_t state = 1601;\n    auto random = [&state]() {\n       \
    \ state ^= state << 7;\n        state ^= state >> 9;\n        return state;\n\
    \    };\n\n    for (int trial = 0; trial < 5000; ++trial) {\n        int n = 1\
    \ + int(random() % 12);\n        m1une::graph::Graph<> graph(n);\n        for\
    \ (int from = 0; from < n; ++from) {\n            for (int to = 0; to < n; ++to)\
    \ {\n                if (random() % 5 == 0) {\n                    graph.add_directed_edge(from,\
    \ to);\n                }\n            }\n        }\n        int root = int(random()\
    \ % n);\n        auto actual = m1une::graph::dominator_tree(graph, root);\n  \
    \      auto expected = brute_idom(graph, root);\n        assert(actual.immediate_dominator\
    \ == expected);\n\n        for (int vertex = 0; vertex < n; ++vertex) {\n    \
    \        assert(actual.reachable(vertex) == (expected[vertex] != -1));\n     \
    \       for (int ancestor = 0; ancestor < n; ++ancestor) {\n                [[maybe_unused]]\
    \ bool dominates = false;\n                if (expected[vertex] != -1) {\n   \
    \                 for (\n                        int current = vertex;\n     \
    \                   current != -1;\n                        current = current\
    \ == root\n                            ? -1\n                            : expected[current]\n\
    \                    ) {\n                        if (current == ancestor) dominates\
    \ = true;\n                    }\n                }\n                assert(actual.dominates(ancestor,\
    \ vertex) == dominates);\n            }\n        }\n    }\n}\n\nvoid test_long_path()\
    \ {\n    constexpr int n = 200000;\n    m1une::graph::Graph<> graph(n);\n    for\
    \ (int vertex = 1; vertex < n; ++vertex) {\n        graph.add_directed_edge(vertex\
    \ - 1, vertex);\n    }\n    auto result = m1une::graph::dominator_tree(graph,\
    \ 0);\n    assert(result.immediate_dominator[n - 1] == n - 2);\n    assert(result.dominates(0,\
    \ n - 1));\n}\n\n}  // namespace\n\nint main() {\n    m1une::utilities::FastInput\
    \ fast_input;\n    m1une::utilities::FastOutput fast_output;\n\n    test_randomized();\n\
    \    test_long_path();\n\n    int n, m, root;\n    fast_input >> n >> m >> root;\n\
    \    m1une::graph::Graph<> graph(n);\n    while (m--) {\n        int from, to;\n\
    \        fast_input >> from >> to;\n        graph.add_directed_edge(from, to);\n\
    \    }\n    auto result = m1une::graph::dominator_tree(graph, root);\n    for\
    \ (int vertex = 0; vertex < n; ++vertex) {\n        if (vertex) fast_output <<\
    \ ' ';\n        fast_output << result.immediate_dominator[vertex];\n    }\n  \
    \  fast_output << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/dominatortree\"\n\n#include\
    \ \"../../graph/dominator_tree.hpp\"\n\n#include <cassert>\n#include <cstdint>\n\
    #include \"../../utilities/fast_io.hpp\"\n#include <vector>\n\n#include \"../../graph/graph.hpp\"\
    \n\nnamespace {\n\nstd::vector<int> brute_idom(\n    const m1une::graph::Graph<>&\
    \ graph,\n    int root\n) {\n    int n = graph.size();\n    std::vector<char>\
    \ reachable(n, false);\n    std::vector<int> stack = {root};\n    reachable[root]\
    \ = true;\n    while (!stack.empty()) {\n        int current = stack.back();\n\
    \        stack.pop_back();\n        for (const auto& edge : graph[current]) {\n\
    \            if (!edge.alive || reachable[edge.to]) continue;\n            reachable[edge.to]\
    \ = true;\n            stack.push_back(edge.to);\n        }\n    }\n\n    std::vector<std::vector<char>>\
    \ dominator(\n        n,\n        std::vector<char>(n, false)\n    );\n    for\
    \ (int vertex = 0; vertex < n; ++vertex) {\n        if (!reachable[vertex]) continue;\n\
    \        if (vertex == root) {\n            dominator[vertex][root] = true;\n\
    \        } else {\n            for (int candidate = 0; candidate < n; ++candidate)\
    \ {\n                dominator[vertex][candidate] = reachable[candidate];\n  \
    \          }\n        }\n    }\n\n    bool changed = true;\n    while (changed)\
    \ {\n        changed = false;\n        for (int vertex = 0; vertex < n; ++vertex)\
    \ {\n            if (!reachable[vertex] || vertex == root) continue;\n       \
    \     std::vector<char> next(n, true);\n            bool has_predecessor = false;\n\
    \            for (int from = 0; from < n; ++from) {\n                for (const\
    \ auto& edge : graph[from]) {\n                    if (\n                    \
    \    edge.alive &&\n                        edge.to == vertex &&\n           \
    \             reachable[from]\n                    ) {\n                     \
    \   if (!has_predecessor) {\n                            next = dominator[from];\n\
    \                            has_predecessor = true;\n                       \
    \ } else {\n                            for (int candidate = 0; candidate < n;\
    \ ++candidate) {\n                                next[candidate] =\n        \
    \                            next[candidate]\n                               \
    \     && dominator[from][candidate];\n                            }\n        \
    \                }\n                    }\n                }\n            }\n\
    \            next[vertex] = true;\n            if (next != dominator[vertex])\
    \ {\n                dominator[vertex] = std::move(next);\n                changed\
    \ = true;\n            }\n        }\n    }\n\n    std::vector<int> result(n, -1);\n\
    \    result[root] = root;\n    for (int vertex = 0; vertex < n; ++vertex) {\n\
    \        if (!reachable[vertex] || vertex == root) continue;\n        for (int\
    \ candidate = 0; candidate < n; ++candidate) {\n            if (\n           \
    \     candidate == vertex ||\n                !dominator[vertex][candidate]\n\
    \            ) {\n                continue;\n            }\n            bool immediate\
    \ = true;\n            for (int other = 0; other < n; ++other) {\n           \
    \     if (\n                    other == vertex ||\n                    other\
    \ == candidate ||\n                    !dominator[vertex][other]\n           \
    \     ) {\n                    continue;\n                }\n                if\
    \ (dominator[other][candidate]) {\n                    immediate = false;\n  \
    \                  break;\n                }\n            }\n            if (immediate)\
    \ {\n                result[vertex] = candidate;\n                break;\n   \
    \         }\n        }\n    }\n    return result;\n}\n\nvoid test_randomized()\
    \ {\n    std::uint64_t state = 1601;\n    auto random = [&state]() {\n       \
    \ state ^= state << 7;\n        state ^= state >> 9;\n        return state;\n\
    \    };\n\n    for (int trial = 0; trial < 5000; ++trial) {\n        int n = 1\
    \ + int(random() % 12);\n        m1une::graph::Graph<> graph(n);\n        for\
    \ (int from = 0; from < n; ++from) {\n            for (int to = 0; to < n; ++to)\
    \ {\n                if (random() % 5 == 0) {\n                    graph.add_directed_edge(from,\
    \ to);\n                }\n            }\n        }\n        int root = int(random()\
    \ % n);\n        auto actual = m1une::graph::dominator_tree(graph, root);\n  \
    \      auto expected = brute_idom(graph, root);\n        assert(actual.immediate_dominator\
    \ == expected);\n\n        for (int vertex = 0; vertex < n; ++vertex) {\n    \
    \        assert(actual.reachable(vertex) == (expected[vertex] != -1));\n     \
    \       for (int ancestor = 0; ancestor < n; ++ancestor) {\n                [[maybe_unused]]\
    \ bool dominates = false;\n                if (expected[vertex] != -1) {\n   \
    \                 for (\n                        int current = vertex;\n     \
    \                   current != -1;\n                        current = current\
    \ == root\n                            ? -1\n                            : expected[current]\n\
    \                    ) {\n                        if (current == ancestor) dominates\
    \ = true;\n                    }\n                }\n                assert(actual.dominates(ancestor,\
    \ vertex) == dominates);\n            }\n        }\n    }\n}\n\nvoid test_long_path()\
    \ {\n    constexpr int n = 200000;\n    m1une::graph::Graph<> graph(n);\n    for\
    \ (int vertex = 1; vertex < n; ++vertex) {\n        graph.add_directed_edge(vertex\
    \ - 1, vertex);\n    }\n    auto result = m1une::graph::dominator_tree(graph,\
    \ 0);\n    assert(result.immediate_dominator[n - 1] == n - 2);\n    assert(result.dominates(0,\
    \ n - 1));\n}\n\n}  // namespace\n\nint main() {\n    m1une::utilities::FastInput\
    \ fast_input;\n    m1une::utilities::FastOutput fast_output;\n\n    test_randomized();\n\
    \    test_long_path();\n\n    int n, m, root;\n    fast_input >> n >> m >> root;\n\
    \    m1une::graph::Graph<> graph(n);\n    while (m--) {\n        int from, to;\n\
    \        fast_input >> from >> to;\n        graph.add_directed_edge(from, to);\n\
    \    }\n    auto result = m1une::graph::dominator_tree(graph, root);\n    for\
    \ (int vertex = 0; vertex < n; ++vertex) {\n        if (vertex) fast_output <<\
    \ ' ';\n        fast_output << result.immediate_dominator[vertex];\n    }\n  \
    \  fast_output << '\\n';\n}\n"
  dependsOn:
  - graph/dominator_tree.hpp
  - graph/graph.hpp
  - utilities/fast_io.hpp
  - graph/graph.hpp
  isVerificationFile: true
  path: verify/graph/dominator_tree.test.cpp
  requiredBy: []
  timestamp: '2026-12-20 13:42:25+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/graph/dominator_tree.test.cpp
layout: document
redirect_from:
- /verify/verify/graph/dominator_tree.test.cpp
- /verify/verify/graph/dominator_tree.test.cpp.html
title: verify/graph/dominator_tree.test.cpp
---
