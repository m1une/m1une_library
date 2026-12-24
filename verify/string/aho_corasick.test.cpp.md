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
    path: string/aho_corasick.hpp
    title: Aho-Corasick
  - icon: ':heavy_check_mark:'
    path: string/aho_corasick.hpp
    title: Aho-Corasick
  - icon: ':heavy_check_mark:'
    path: string/aho_corasick_weights.hpp
    title: Dynamic pattern weights for Aho-Corasick
  - icon: ':heavy_check_mark:'
    path: string/detail/symbols.hpp
    title: string/detail/symbols.hpp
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
    PROBLEM: https://judge.yosupo.jp/problem/aho_corasick
    links:
    - https://judge.yosupo.jp/problem/aho_corasick
  bundledCode: "#line 1 \"verify/string/aho_corasick.test.cpp\"\n#define PROBLEM \"\
    https://judge.yosupo.jp/problem/aho_corasick\"\n\n#line 1 \"string/aho_corasick.hpp\"\
    \n\n\n\n#include <algorithm>\n#include <array>\n#include <cassert>\n#include <cstddef>\n\
    #include <iterator>\n#include <limits>\n#include <memory>\n#include <span>\n#include\
    \ <vector>\n\n#line 1 \"string/detail/symbols.hpp\"\n\n\n\n#line 5 \"string/detail/symbols.hpp\"\
    \n#include <string>\n#include <string_view>\n#include <type_traits>\n\nnamespace\
    \ m1une::string::detail {\n\ntemplate <class Sequence>\nconstexpr const Sequence&\
    \ symbols(const Sequence& sequence) {\n    return sequence;\n}\n\n// A literal\
    \ includes a trailing null in its array extent. Keep embedded nulls\n// and all\
    \ characters in non-terminated buffers.\ntemplate <std::size_t N>\nconstexpr std::string_view\
    \ symbols(const char (&text)[N]) {\n    return {text, N - (text[N - 1] == '\\\
    0')};\n}\n\ntemplate <int FirstCharacter, class Symbol>\nconstexpr int symbol_code(const\
    \ Symbol& symbol) {\n    if constexpr (FirstCharacter >= 0 && std::is_same_v<Symbol,\
    \ char>) {\n        return static_cast<unsigned char>(symbol);\n    } else {\n\
    \        return int(symbol);\n    }\n}\n\ntemplate <class Sequence>\ninline constexpr\
    \ bool is_byte_string = std::is_same_v<Sequence, std::string> ||\n           \
    \                            std::is_same_v<Sequence, std::string_view>;\n\n//\
    \ Match std::string and suffix_array for byte strings. Generic sequences\n// retain\
    \ their element ordering, including vectors of signed characters.\ntemplate <class\
    \ Sequence>\nconstexpr bool symbol_less(const Sequence& text, std::size_t i, std::size_t\
    \ j) {\n    if constexpr (is_byte_string<Sequence>) {\n        return static_cast<unsigned\
    \ char>(text[i]) < static_cast<unsigned char>(text[j]);\n    } else {\n      \
    \  return text[i] < text[j];\n    }\n}\n\n}  // namespace m1une::string::detail\n\
    \n\n#line 15 \"string/aho_corasick.hpp\"\n\nnamespace m1une {\nnamespace string\
    \ {\n\n// Aho-Corasick automaton for a contiguous character alphabet.\ntemplate\
    \ <int AlphabetSize = 26, int FirstCharacter = 'a'>\nstruct AhoCorasick {\n  \
    \  static_assert(0 < AlphabetSize);\n\n    using node_id = int;\n    static constexpr\
    \ node_id null_node = -1;\n\n    struct Node {\n        // Completed automaton\
    \ transitions. Valid after build().\n        std::array<node_id, AlphabetSize>\
    \ next;\n        node_id failure;\n        node_id output_link;\n        node_id\
    \ parent;\n        int parent_symbol;\n        int depth;\n        // Read-only\
    \ lists packed into a single allocation by build().\n        std::span<const node_id>\
    \ children;\n        std::span<const node_id> failure_children;\n        std::span<const\
    \ int> pattern_ids;\n\n        Node(\n            node_id parent_value = null_node,\n\
    \            int parent_symbol_value = -1,\n            int depth_value = 0\n\
    \        ) : failure(0),\n            output_link(null_node),\n            parent(parent_value),\n\
    \            parent_symbol(parent_symbol_value),\n            depth(depth_value)\
    \ {\n            next.fill(null_node);\n        }\n    };\n\n   private:\n   \
    \ std::vector<Node> _nodes;\n    std::vector<int> _pattern_length;\n    std::vector<node_id>\
    \ _pattern_node;\n    std::vector<node_id> _bfs_order;\n    // Copies of a built\
    \ automaton share only this immutable backing array.\n    std::shared_ptr<int[]>\
    \ _links;\n    bool _built;\n\n    template <class Parent, class Item>\n    void\
    \ pack_lists(std::span<const int> Node::*field, int count,\n                 \
    \   Parent parent, Item item, std::vector<int>& offsets,\n                   \
    \ int* data) {\n        std::fill(offsets.begin(), offsets.end(), 0);\n      \
    \  for (int i = 0; i < count; ++i) ++offsets[parent(i)];\n        int offset =\
    \ 0;\n        for (std::size_t v = 0; v < _nodes.size(); ++v) {\n            const\
    \ int length = offsets[v];\n            _nodes[v].*field = std::span<const int>(data\
    \ + offset, length);\n            offsets[v] = offset;\n            offset +=\
    \ length;\n        }\n        for (int i = 0; i < count; ++i) data[offsets[parent(i)]++]\
    \ = item(i);\n    }\n\n    template <class Symbol>\n    static int symbol_index(const\
    \ Symbol& symbol) {\n        int index = detail::symbol_code<FirstCharacter>(symbol)\
    \ - FirstCharacter;\n        assert(0 <= index && index < AlphabetSize);\n   \
    \     return index;\n    }\n\n    node_id new_node(node_id parent, int parent_symbol)\
    \ {\n        assert(_nodes.size() < std::size_t(std::numeric_limits<int>::max()));\n\
    \        assert(_nodes[parent].depth < std::numeric_limits<int>::max());\n   \
    \     _nodes.emplace_back(parent, parent_symbol, _nodes[parent].depth + 1);\n\
    \        return int(_nodes.size()) - 1;\n    }\n\n   public:\n    AhoCorasick()\
    \ : _nodes(1), _built(false) {}\n\n    node_id root() const {\n        return\
    \ 0;\n    }\n\n    bool built() const {\n        return _built;\n    }\n\n   \
    \ int pattern_count() const {\n        return int(_pattern_length.size());\n \
    \   }\n\n    int pattern_length(int pattern_id) const {\n        assert(0 <= pattern_id\
    \ && pattern_id < pattern_count());\n        return _pattern_length[pattern_id];\n\
    \    }\n\n    node_id pattern_node(int pattern_id) const {\n        assert(0 <=\
    \ pattern_id && pattern_id < pattern_count());\n        return _pattern_node[pattern_id];\n\
    \    }\n\n    std::size_t node_count() const {\n        return _nodes.size();\n\
    \    }\n\n    const std::vector<Node>& nodes() const {\n        return _nodes;\n\
    \    }\n\n    const Node& node(node_id id) const {\n        assert(0 <= id &&\
    \ std::size_t(id) < _nodes.size());\n        return _nodes[id];\n    }\n\n   \
    \ // Returns nodes in failure-link BFS order, beginning with the root.\n    const\
    \ std::vector<node_id>& bfs_order() const {\n        assert(_built);\n       \
    \ return _bfs_order;\n    }\n\n    void reserve(std::size_t node_capacity) {\n\
    \        assert(!_built);\n        _nodes.reserve(node_capacity);\n    }\n\n \
    \   void clear() {\n        _nodes.clear();\n        _nodes.emplace_back();\n\
    \        _pattern_length.clear();\n        _pattern_node.clear();\n        _bfs_order.clear();\n\
    \        _links.reset();\n        _built = false;\n    }\n\n    // Inserts a pattern\
    \ and returns its insertion-order ID.\n    template <class Sequence>\n    int\
    \ insert(const Sequence& pattern) {\n        assert(!_built);\n        int pattern_id\
    \ = pattern_count();\n        int length = 0;\n        node_id state = root();\n\
    \        const auto& input = detail::symbols(pattern);\n        for (const auto&\
    \ symbol : input) {\n            assert(length < std::numeric_limits<int>::max());\n\
    \            int index = symbol_index(symbol);\n            if (_nodes[state].next[index]\
    \ == null_node) {\n                // After the first missing transition, the\
    \ entire suffix is new.\n                if constexpr (requires { std::size(input);\
    \ }) {\n                    if (_nodes.size() == _nodes.capacity()) {\n      \
    \                  const auto required = _nodes.size() + std::size(input) - length;\n\
    \                        if (required > 2 * _nodes.capacity()) _nodes.reserve(required);\n\
    \                    }\n                }\n                node_id child = new_node(state,\
    \ index);\n                _nodes[state].next[index] = child;\n            }\n\
    \            state = _nodes[state].next[index];\n            length++;\n     \
    \   }\n        _pattern_length.push_back(length);\n        _pattern_node.push_back(state);\n\
    \        return pattern_id;\n    }\n\n    // Builds failure links and completes\
    \ every automaton transition.\n    void build() {\n        assert(!_built);\n\
    \        const int edges = int(_nodes.size()) - 1;\n        _links = std::make_shared_for_overwrite<int[]>(2\
    \ * std::size_t(edges) + _pattern_node.size());\n        std::vector<int> offsets(_nodes.size());\n\
    \        pack_lists(&Node::pattern_ids, pattern_count(),\n                   [&](int\
    \ i) { return _pattern_node[i]; },\n                   [](int i) { return i; },\
    \ offsets, _links.get());\n        int* children = _links.get() + pattern_count();\n\
    \        pack_lists(&Node::children, edges,\n                   [&](int i) { return\
    \ _nodes[i + 1].parent; },\n                   [](int i) { return i + 1; }, offsets,\
    \ children);\n\n        // The traversal order also serves as the BFS queue.\n\
    \        _bfs_order.clear();\n        _bfs_order.reserve(_nodes.size());\n   \
    \     _bfs_order.push_back(root());\n\n        for (int symbol = 0; symbol < AlphabetSize;\
    \ ++symbol) {\n            node_id child = _nodes[root()].next[symbol];\n    \
    \        if (child == null_node) {\n                _nodes[root()].next[symbol]\
    \ = root();\n            } else {\n                _nodes[root()].next[symbol]\
    \ = child;\n                _nodes[child].failure = root();\n                _nodes[child].output_link\
    \ =\n                    _nodes[root()].pattern_ids.empty() ? null_node : root();\n\
    \                _bfs_order.push_back(child);\n            }\n        }\n\n  \
    \      for (std::size_t i = 1; i < _bfs_order.size(); ++i) {\n            node_id\
    \ state = _bfs_order[i];\n\n            for (int symbol = 0; symbol < AlphabetSize;\
    \ ++symbol) {\n                node_id child = _nodes[state].next[symbol];\n \
    \               if (child == null_node) {\n                    _nodes[state].next[symbol]\
    \ =\n                        _nodes[_nodes[state].failure].next[symbol];\n   \
    \                 continue;\n                }\n\n                _nodes[state].next[symbol]\
    \ = child;\n                node_id failure =\n                    _nodes[_nodes[state].failure].next[symbol];\n\
    \                _nodes[child].failure = failure;\n                _nodes[child].output_link\
    \ =\n                    _nodes[failure].pattern_ids.empty()\n               \
    \         ? _nodes[failure].output_link\n                        : failure;\n\
    \                _bfs_order.push_back(child);\n            }\n        }\n    \
    \    pack_lists(&Node::failure_children, edges,\n                   [&](int i)\
    \ { return _nodes[_bfs_order[i + 1]].failure; },\n                   [&](int i)\
    \ { return _bfs_order[i + 1]; }, offsets, children + edges);\n        _built =\
    \ true;\n    }\n\n    template <class Symbol>\n    node_id transition(node_id\
    \ state, const Symbol& symbol) const {\n        assert(_built);\n        assert(0\
    \ <= state && std::size_t(state) < _nodes.size());\n        return _nodes[state].next[symbol_index(symbol)];\n\
    \    }\n\n    // Calls callback(pattern_id) for every pattern ending at `state`.\n\
    \    template <class Callback>\n    void for_each_output(node_id state, Callback\
    \ callback) const {\n        assert(_built);\n        assert(0 <= state && std::size_t(state)\
    \ < _nodes.size());\n        while (state != null_node) {\n            for (int\
    \ pattern_id : _nodes[state].pattern_ids) {\n                callback(pattern_id);\n\
    \            }\n            state = _nodes[state].output_link;\n        }\n  \
    \  }\n\n    // Calls callback(end, pattern_id) for every occurrence. `end` is\
    \ the\n    // exclusive end position. Empty patterns occur at every text boundary.\n\
    \    template <class Sequence, class Callback>\n    void match(const Sequence&\
    \ text, Callback callback) const {\n        assert(_built);\n        node_id state\
    \ = root();\n        for_each_output(state, [&callback](int pattern_id) {\n  \
    \          callback(0, pattern_id);\n        });\n\n        int end = 0;\n   \
    \     for (const auto& symbol : detail::symbols(text)) {\n            state =\
    \ transition(state, symbol);\n            end++;\n            for_each_output(state,\
    \ [&callback, end](int pattern_id) {\n                callback(end, pattern_id);\n\
    \            });\n        }\n    }\n\n    // Counts occurrences of every inserted\
    \ pattern in linear time.\n    template <class Sequence>\n    std::vector<long\
    \ long> count_occurrences(const Sequence& text) const {\n        assert(_built);\n\
    \        std::vector<long long> visits(_nodes.size(), 0);\n        node_id state\
    \ = root();\n        visits[root()]++;\n        for (const auto& symbol : detail::symbols(text))\
    \ {\n            state = transition(state, symbol);\n            visits[state]++;\n\
    \        }\n\n        for (std::size_t index = _bfs_order.size(); index-- > 1;)\
    \ {\n            node_id current = _bfs_order[index];\n            visits[_nodes[current].failure]\
    \ += visits[current];\n        }\n\n        std::vector<long long> result(pattern_count(),\
    \ 0);\n        for (node_id current : _bfs_order) {\n            for (int pattern_id\
    \ : _nodes[current].pattern_ids) {\n                result[pattern_id] = visits[current];\n\
    \            }\n        }\n        return result;\n    }\n};\n\n}  // namespace\
    \ string\n}  // namespace m1une\n\n\n#line 1 \"string/aho_corasick_weights.hpp\"\
    \n\n\n\n#line 6 \"string/aho_corasick_weights.hpp\"\n\n#line 1 \"ds/range_query/fenwick_tree.hpp\"\
    \n\n\n\n#include <bit>\n#line 9 \"ds/range_query/fenwick_tree.hpp\"\n\n#line 1\
    \ \"ds/detail/fenwick_value.hpp\"\n\n\n\n#line 5 \"ds/detail/fenwick_value.hpp\"\
    \n\nnamespace m1une::ds::detail {\n\n// Signed Fenwick cells and partial sums\
    \ can exceed T before cancellation.\n// Compute modulo 2^w and convert back to\
    \ T only at the public boundary.\ntemplate <class T, bool = std::is_integral_v<T>\
    \ && std::is_signed_v<T>>\nstruct FenwickValue {\n    using type = T;\n};\n\n\
    template <class T>\nstruct FenwickValue<T, true> {\n    using type = std::make_unsigned_t<T>;\n\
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
    };\n\n}  // namespace ds\n}  // namespace m1une\n\n\n#line 9 \"string/aho_corasick_weights.hpp\"\
    \n\nnamespace m1une::string {\n\n// A terminal matches exactly the states in its\
    \ failure-tree subtree.\ntemplate <class T = long long>\nclass AhoCorasickWeights\
    \ {\n    using Cell = typename ds::detail::FenwickValue<T>::type;\n    std::vector<int>\
    \ tin, tout, terminal;\n    std::vector<T> weight;\n    ds::FenwickTree<Cell>\
    \ bit;\n\npublic:\n    template <int A, int F>\n    explicit AhoCorasickWeights(const\
    \ AhoCorasick<A, F>& ac)\n        : tin(ac.node_count()), tout(ac.node_count()),\
    \ terminal(ac.pattern_count()),\n          weight(ac.pattern_count()), bit(int(ac.node_count()))\
    \ {\n        assert(ac.built());\n        for (int id = 0; id < ac.pattern_count();\
    \ ++id) terminal[id] = ac.pattern_node(id);\n        std::vector<int> stack =\
    \ {ac.root()};\n        int timer = 0;\n        while (!stack.empty()) {\n   \
    \         int v = stack.back();\n            stack.pop_back();\n            if\
    \ (v < 0) {\n                tout[~v] = timer;\n            } else {\n       \
    \         tin[v] = timer++;\n                stack.push_back(~v);\n          \
    \      for (int u : ac.node(v).failure_children) stack.push_back(u);\n       \
    \     }\n        }\n    }\n\n    T get(int id) const {\n        assert(0 <= id\
    \ && id < int(weight.size()));\n        return weight[id];\n    }\n\n    void\
    \ set(int id, T value) {\n        Cell delta = Cell(value) - Cell(get(id));\n\
    \        weight[id] = value;\n        int v = terminal[id];\n        bit.add(tin[v],\
    \ delta);\n        if (tout[v] < bit.size()) bit.add(tout[v], Cell{} - delta);\n\
    \    }\n\n    T sum(int state) const {\n        assert(0 <= state && state < bit.size());\n\
    \        return T(bit.sum(tin[state] + 1));\n    }\n};\n\n}  // namespace m1une::string\n\
    \n\n#line 6 \"verify/string/aho_corasick.test.cpp\"\n\n#line 9 \"verify/string/aho_corasick.test.cpp\"\
    \n#include <cstdint>\n#line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line 6 \"utilities/fast_io.hpp\"\
    \n#include <cerrno>\n#include <charconv>\n#line 9 \"utilities/fast_io.hpp\"\n\
    #include <cstdio>\n#include <cstdlib>\n#line 12 \"utilities/fast_io.hpp\"\n#include\
    \ <cstring>\n#line 15 \"utilities/fast_io.hpp\"\n#include <sys/stat.h>\n#line\
    \ 17 \"utilities/fast_io.hpp\"\n#include <utility>\n#include <unistd.h>\n#line\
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
    \ m1une\n\n\n#line 12 \"verify/string/aho_corasick.test.cpp\"\n#include <tuple>\n\
    #line 14 \"verify/string/aho_corasick.test.cpp\"\n\nnamespace {\n\nvoid check(\n\
    \    const std::vector<std::string>& patterns,\n    const std::string& text\n\
    ) {\n    m1une::string::AhoCorasick<4, 'a'> automaton;\n    std::size_t total_length\
    \ = 1;\n    for (const std::string& pattern : patterns) {\n        total_length\
    \ += pattern.size();\n    }\n    automaton.reserve(total_length);\n    for (int\
    \ id = 0; id < int(patterns.size()); ++id) {\n        [[maybe_unused]] int inserted\
    \ = automaton.insert(patterns[id]);\n        assert(inserted == id);\n       \
    \ assert(automaton.pattern_length(id) == int(patterns[id].size()));\n    }\n \
    \   automaton.build();\n    assert(automaton.built());\n    m1une::string::AhoCorasickWeights<>\
    \ weights(automaton);\n    std::vector<long long> value(patterns.size());\n  \
    \  int state = automaton.root();\n    for (int i = 0; i <= int(text.size()); ++i)\
    \ {\n        if (i) state = automaton.transition(state, text[i - 1]);\n      \
    \  if (!patterns.empty()) {\n            int id = (3 * i + i / 2) % int(patterns.size());\n\
    \            assert(weights.get(id) == value[id]);\n            value[id] = (i\
    \ % 4 == 0 ? 0 : i % 11 - 5);\n            weights.set(id, value[id]);\n     \
    \   }\n        long long sum = 0;\n        for (int id = 0; id < int(patterns.size());\
    \ ++id) {\n            int len = int(patterns[id].size());\n            if (i\
    \ >= len && text.compare(i - len, len, patterns[id]) == 0) sum += value[id];\n\
    \        }\n        assert(weights.sum(state) == sum);\n    }\n    assert(automaton.pattern_count()\
    \ == int(patterns.size()));\n    assert(automaton.nodes().size() == automaton.node_count());\n\
    \    assert(automaton.bfs_order().size() == automaton.node_count());\n    assert(automaton.bfs_order().front()\
    \ == automaton.root());\n\n    std::vector<int> failure_parent_count(automaton.node_count(),\
    \ 0);\n    for (const auto& node : automaton.nodes()) {\n        for (int child\
    \ : node.failure_children) {\n            failure_parent_count[child]++;\n   \
    \     }\n    }\n    for (int node = 1; node < int(automaton.node_count()); ++node)\
    \ {\n        assert(failure_parent_count[node] == 1);\n        assert(\n     \
    \       automaton.node(automaton.node(node).failure).depth\n            < automaton.node(node).depth\n\
    \        );\n        assert(\n            std::find(\n                automaton.node(automaton.node(node).parent).children.begin(),\n\
    \                automaton.node(automaton.node(node).parent).children.end(),\n\
    \                node\n            ) != automaton.node(automaton.node(node).parent).children.end()\n\
    \        );\n        assert(\n            automaton.node(automaton.node(node).parent)\n\
    \                .next[automaton.node(node).parent_symbol]\n            == node\n\
    \        );\n    }\n    for (int id = 0; id < int(patterns.size()); ++id) {\n\
    \        [[maybe_unused]] int terminal = automaton.pattern_node(id);\n       \
    \ assert(automaton.node(terminal).depth == int(patterns[id].size()));\n      \
    \  assert(\n            std::find(\n                automaton.node(terminal).pattern_ids.begin(),\n\
    \                automaton.node(terminal).pattern_ids.end(),\n               \
    \ id\n            ) != automaton.node(terminal).pattern_ids.end()\n        );\n\
    \    }\n\n    std::vector<std::tuple<int, int>> actual;\n    automaton.match(text,\
    \ [&actual](int end, int pattern_id) {\n        actual.emplace_back(end, pattern_id);\n\
    \    });\n    std::sort(actual.begin(), actual.end());\n\n    std::vector<std::tuple<int,\
    \ int>> expected;\n    std::vector<long long> expected_count(patterns.size(),\
    \ 0);\n    for (int end = 0; end <= int(text.size()); ++end) {\n        for (int\
    \ id = 0; id < int(patterns.size()); ++id) {\n            int length = int(patterns[id].size());\n\
    \            if (\n                length <= end &&\n                text.compare(end\
    \ - length, length, patterns[id]) == 0\n            ) {\n                expected.emplace_back(end,\
    \ id);\n                expected_count[id]++;\n            }\n        }\n    }\n\
    \    std::sort(expected.begin(), expected.end());\n    assert(actual == expected);\n\
    \    assert(automaton.count_occurrences(text) == expected_count);\n}\n\nvoid test_fixed()\
    \ {\n    m1une::string::AhoCorasick<> original;\n    original.insert(\"\");\n\
    \    original.insert(\"ab\");\n    original.insert(\"ab\");\n    original.build();\n\
    \    auto copy = original;\n    original.clear();\n    original.build();\n   \
    \ assert(original.count_occurrences(\"ab\").empty());\n    assert(copy.count_occurrences(\"\
    abab\") == std::vector<long long>({5, 2, 2}));\n    const auto ids = copy.node(copy.pattern_node(1)).pattern_ids;\n\
    \    assert(ids.size() == 2 && ids[0] == 1 && ids[1] == 2);\n    assert(copy.node(copy.root()).children.size()\
    \ == 1);\n\n    check({}, \"abacaba\");\n    check({\"\"}, \"\");\n    check({\"\
    \", \"\", \"a\", \"a\", \"aa\", \"ba\"}, \"aaaaba\");\n\n    m1une::string::AhoCorasick<10,\
    \ '0'> digits;\n    [[maybe_unused]] int first = digits.insert(std::string(\"\
    12\"));\n    [[maybe_unused]] int second = digits.insert(std::string(\"2\"));\n\
    \    digits.build();\n    auto count = digits.count_occurrences(std::string(\"\
    1212\"));\n    assert(count[first] == 2);\n    assert(count[second] == 2);\n\n\
    \    digits.clear();\n    assert(!digits.built());\n    assert(digits.pattern_count()\
    \ == 0);\n    assert(digits.node_count() == 1);\n}\n\nvoid test_randomized() {\n\
    \    std::uint64_t state = 313;\n    auto random = [&state]() {\n        state\
    \ ^= state << 7;\n        state ^= state >> 9;\n        return state;\n    };\n\
    \n    for (int trial = 0; trial < 4000; ++trial) {\n        int pattern_count\
    \ = int(random() % 15);\n        std::vector<std::string> patterns;\n        for\
    \ (int id = 0; id < pattern_count; ++id) {\n            int length = int(random()\
    \ % 8);\n            std::string pattern(length, 'a');\n            for (char&\
    \ symbol : pattern) {\n                symbol = char('a' + random() % 4);\n  \
    \          }\n            patterns.push_back(std::move(pattern));\n        }\n\
    \n        int text_length = int(random() % 35);\n        std::string text(text_length,\
    \ 'a');\n        for (char& symbol : text) {\n            symbol = char('a' +\
    \ random() % 4);\n        }\n        check(patterns, text);\n    }\n}\n\n}  //\
    \ namespace\n\nint main() {\n    m1une::utilities::FastInput fast_input;\n   \
    \ m1une::utilities::FastOutput fast_output;\n\n    test_fixed();\n    test_randomized();\n\
    \    int n;\n    fast_input >> n;\n    m1une::string::AhoCorasick<> automaton;\n\
    \    for (int i = 0; i < n; i++) {\n        std::string pattern;\n        fast_input\
    \ >> pattern;\n        automaton.insert(pattern);\n    }\n    automaton.build();\n\
    \n#ifndef NDEBUG\n    m1une::string::AhoCorasickWeights<> active(automaton);\n\
    \    if (n) {\n        active.set(0, std::numeric_limits<long long>::min());\n\
    \        assert(active.sum(automaton.pattern_node(0)) == std::numeric_limits<long\
    \ long>::min());\n    }\n    for (int i = 0; i < n; ++i) active.set(i, 1);\n \
    \   std::vector<int> expected(automaton.node_count());\n    for (int v : automaton.bfs_order())\
    \ {\n        const auto& node = automaton.node(v);\n        expected[v] = expected[node.failure]\
    \ + int(node.pattern_ids.size());\n        assert(active.sum(v) == expected[v]);\n\
    \    }\n#endif\n    int node_count = int(automaton.node_count());\n    fast_output\
    \ << node_count << '\\n';\n    for (int id = 1; id < node_count; id++) {\n   \
    \     const auto& node = automaton.node(id);\n        fast_output << node.parent\
    \ << ' ' << node.failure << '\\n';\n    }\n    for (int i = 0; i < n; i++) {\n\
    \        if (i) fast_output << ' ';\n        fast_output << automaton.pattern_node(i);\n\
    \    }\n    fast_output << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/aho_corasick\"\n\n#include\
    \ \"../../string/aho_corasick.hpp\"\n#include \"../../string/aho_corasick_weights.hpp\"\
    \n#include <limits>\n\n#include <algorithm>\n#include <cassert>\n#include <cstdint>\n\
    #include \"../../utilities/fast_io.hpp\"\n#include <string>\n#include <tuple>\n\
    #include <vector>\n\nnamespace {\n\nvoid check(\n    const std::vector<std::string>&\
    \ patterns,\n    const std::string& text\n) {\n    m1une::string::AhoCorasick<4,\
    \ 'a'> automaton;\n    std::size_t total_length = 1;\n    for (const std::string&\
    \ pattern : patterns) {\n        total_length += pattern.size();\n    }\n    automaton.reserve(total_length);\n\
    \    for (int id = 0; id < int(patterns.size()); ++id) {\n        [[maybe_unused]]\
    \ int inserted = automaton.insert(patterns[id]);\n        assert(inserted == id);\n\
    \        assert(automaton.pattern_length(id) == int(patterns[id].size()));\n \
    \   }\n    automaton.build();\n    assert(automaton.built());\n    m1une::string::AhoCorasickWeights<>\
    \ weights(automaton);\n    std::vector<long long> value(patterns.size());\n  \
    \  int state = automaton.root();\n    for (int i = 0; i <= int(text.size()); ++i)\
    \ {\n        if (i) state = automaton.transition(state, text[i - 1]);\n      \
    \  if (!patterns.empty()) {\n            int id = (3 * i + i / 2) % int(patterns.size());\n\
    \            assert(weights.get(id) == value[id]);\n            value[id] = (i\
    \ % 4 == 0 ? 0 : i % 11 - 5);\n            weights.set(id, value[id]);\n     \
    \   }\n        long long sum = 0;\n        for (int id = 0; id < int(patterns.size());\
    \ ++id) {\n            int len = int(patterns[id].size());\n            if (i\
    \ >= len && text.compare(i - len, len, patterns[id]) == 0) sum += value[id];\n\
    \        }\n        assert(weights.sum(state) == sum);\n    }\n    assert(automaton.pattern_count()\
    \ == int(patterns.size()));\n    assert(automaton.nodes().size() == automaton.node_count());\n\
    \    assert(automaton.bfs_order().size() == automaton.node_count());\n    assert(automaton.bfs_order().front()\
    \ == automaton.root());\n\n    std::vector<int> failure_parent_count(automaton.node_count(),\
    \ 0);\n    for (const auto& node : automaton.nodes()) {\n        for (int child\
    \ : node.failure_children) {\n            failure_parent_count[child]++;\n   \
    \     }\n    }\n    for (int node = 1; node < int(automaton.node_count()); ++node)\
    \ {\n        assert(failure_parent_count[node] == 1);\n        assert(\n     \
    \       automaton.node(automaton.node(node).failure).depth\n            < automaton.node(node).depth\n\
    \        );\n        assert(\n            std::find(\n                automaton.node(automaton.node(node).parent).children.begin(),\n\
    \                automaton.node(automaton.node(node).parent).children.end(),\n\
    \                node\n            ) != automaton.node(automaton.node(node).parent).children.end()\n\
    \        );\n        assert(\n            automaton.node(automaton.node(node).parent)\n\
    \                .next[automaton.node(node).parent_symbol]\n            == node\n\
    \        );\n    }\n    for (int id = 0; id < int(patterns.size()); ++id) {\n\
    \        [[maybe_unused]] int terminal = automaton.pattern_node(id);\n       \
    \ assert(automaton.node(terminal).depth == int(patterns[id].size()));\n      \
    \  assert(\n            std::find(\n                automaton.node(terminal).pattern_ids.begin(),\n\
    \                automaton.node(terminal).pattern_ids.end(),\n               \
    \ id\n            ) != automaton.node(terminal).pattern_ids.end()\n        );\n\
    \    }\n\n    std::vector<std::tuple<int, int>> actual;\n    automaton.match(text,\
    \ [&actual](int end, int pattern_id) {\n        actual.emplace_back(end, pattern_id);\n\
    \    });\n    std::sort(actual.begin(), actual.end());\n\n    std::vector<std::tuple<int,\
    \ int>> expected;\n    std::vector<long long> expected_count(patterns.size(),\
    \ 0);\n    for (int end = 0; end <= int(text.size()); ++end) {\n        for (int\
    \ id = 0; id < int(patterns.size()); ++id) {\n            int length = int(patterns[id].size());\n\
    \            if (\n                length <= end &&\n                text.compare(end\
    \ - length, length, patterns[id]) == 0\n            ) {\n                expected.emplace_back(end,\
    \ id);\n                expected_count[id]++;\n            }\n        }\n    }\n\
    \    std::sort(expected.begin(), expected.end());\n    assert(actual == expected);\n\
    \    assert(automaton.count_occurrences(text) == expected_count);\n}\n\nvoid test_fixed()\
    \ {\n    m1une::string::AhoCorasick<> original;\n    original.insert(\"\");\n\
    \    original.insert(\"ab\");\n    original.insert(\"ab\");\n    original.build();\n\
    \    auto copy = original;\n    original.clear();\n    original.build();\n   \
    \ assert(original.count_occurrences(\"ab\").empty());\n    assert(copy.count_occurrences(\"\
    abab\") == std::vector<long long>({5, 2, 2}));\n    const auto ids = copy.node(copy.pattern_node(1)).pattern_ids;\n\
    \    assert(ids.size() == 2 && ids[0] == 1 && ids[1] == 2);\n    assert(copy.node(copy.root()).children.size()\
    \ == 1);\n\n    check({}, \"abacaba\");\n    check({\"\"}, \"\");\n    check({\"\
    \", \"\", \"a\", \"a\", \"aa\", \"ba\"}, \"aaaaba\");\n\n    m1une::string::AhoCorasick<10,\
    \ '0'> digits;\n    [[maybe_unused]] int first = digits.insert(std::string(\"\
    12\"));\n    [[maybe_unused]] int second = digits.insert(std::string(\"2\"));\n\
    \    digits.build();\n    auto count = digits.count_occurrences(std::string(\"\
    1212\"));\n    assert(count[first] == 2);\n    assert(count[second] == 2);\n\n\
    \    digits.clear();\n    assert(!digits.built());\n    assert(digits.pattern_count()\
    \ == 0);\n    assert(digits.node_count() == 1);\n}\n\nvoid test_randomized() {\n\
    \    std::uint64_t state = 313;\n    auto random = [&state]() {\n        state\
    \ ^= state << 7;\n        state ^= state >> 9;\n        return state;\n    };\n\
    \n    for (int trial = 0; trial < 4000; ++trial) {\n        int pattern_count\
    \ = int(random() % 15);\n        std::vector<std::string> patterns;\n        for\
    \ (int id = 0; id < pattern_count; ++id) {\n            int length = int(random()\
    \ % 8);\n            std::string pattern(length, 'a');\n            for (char&\
    \ symbol : pattern) {\n                symbol = char('a' + random() % 4);\n  \
    \          }\n            patterns.push_back(std::move(pattern));\n        }\n\
    \n        int text_length = int(random() % 35);\n        std::string text(text_length,\
    \ 'a');\n        for (char& symbol : text) {\n            symbol = char('a' +\
    \ random() % 4);\n        }\n        check(patterns, text);\n    }\n}\n\n}  //\
    \ namespace\n\nint main() {\n    m1une::utilities::FastInput fast_input;\n   \
    \ m1une::utilities::FastOutput fast_output;\n\n    test_fixed();\n    test_randomized();\n\
    \    int n;\n    fast_input >> n;\n    m1une::string::AhoCorasick<> automaton;\n\
    \    for (int i = 0; i < n; i++) {\n        std::string pattern;\n        fast_input\
    \ >> pattern;\n        automaton.insert(pattern);\n    }\n    automaton.build();\n\
    \n#ifndef NDEBUG\n    m1une::string::AhoCorasickWeights<> active(automaton);\n\
    \    if (n) {\n        active.set(0, std::numeric_limits<long long>::min());\n\
    \        assert(active.sum(automaton.pattern_node(0)) == std::numeric_limits<long\
    \ long>::min());\n    }\n    for (int i = 0; i < n; ++i) active.set(i, 1);\n \
    \   std::vector<int> expected(automaton.node_count());\n    for (int v : automaton.bfs_order())\
    \ {\n        const auto& node = automaton.node(v);\n        expected[v] = expected[node.failure]\
    \ + int(node.pattern_ids.size());\n        assert(active.sum(v) == expected[v]);\n\
    \    }\n#endif\n    int node_count = int(automaton.node_count());\n    fast_output\
    \ << node_count << '\\n';\n    for (int id = 1; id < node_count; id++) {\n   \
    \     const auto& node = automaton.node(id);\n        fast_output << node.parent\
    \ << ' ' << node.failure << '\\n';\n    }\n    for (int i = 0; i < n; i++) {\n\
    \        if (i) fast_output << ' ';\n        fast_output << automaton.pattern_node(i);\n\
    \    }\n    fast_output << '\\n';\n}\n"
  dependsOn:
  - string/aho_corasick.hpp
  - string/detail/symbols.hpp
  - string/aho_corasick_weights.hpp
  - ds/range_query/fenwick_tree.hpp
  - ds/detail/fenwick_value.hpp
  - string/aho_corasick.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/string/aho_corasick.test.cpp
  requiredBy: []
  timestamp: '2026-12-24 16:05:29+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/string/aho_corasick.test.cpp
layout: document
redirect_from:
- /verify/verify/string/aho_corasick.test.cpp
- /verify/verify/string/aho_corasick.test.cpp.html
title: verify/string/aho_corasick.test.cpp
---
