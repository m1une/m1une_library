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
    path: string/detail/symbols.hpp
    title: string/detail/symbols.hpp
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: string/all.hpp
    title: String Algorithms Bundle
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/string/aho_corasick.test.cpp
    title: verify/string/aho_corasick.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/string/string_algorithms.test.cpp
    title: verify/string/string_algorithms.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"string/aho_corasick_weights.hpp\"\n\n\n\n#include <cassert>\n\
    #include <vector>\n\n#line 1 \"ds/range_query/fenwick_tree.hpp\"\n\n\n\n#include\
    \ <bit>\n#line 6 \"ds/range_query/fenwick_tree.hpp\"\n#include <cstddef>\n#include\
    \ <limits>\n#line 9 \"ds/range_query/fenwick_tree.hpp\"\n\n#line 1 \"ds/detail/fenwick_value.hpp\"\
    \n\n\n\n#include <type_traits>\n\nnamespace m1une::ds::detail {\n\n// Signed Fenwick\
    \ cells and partial sums can exceed T before cancellation.\n// Compute modulo\
    \ 2^w and convert back to T only at the public boundary.\ntemplate <class T, bool\
    \ = std::is_integral_v<T> && std::is_signed_v<T>>\nstruct FenwickValue {\n   \
    \ using type = T;\n};\n\ntemplate <class T>\nstruct FenwickValue<T, true> {\n\
    \    using type = std::make_unsigned_t<T>;\n};\n\n}  // namespace m1une::ds::detail\n\
    \n\n#line 11 \"ds/range_query/fenwick_tree.hpp\"\n\nnamespace m1une {\nnamespace\
    \ ds {\n\ntemplate <typename T>\nstruct FenwickTree {\n   private:\n    using\
    \ Cell = typename detail::FenwickValue<T>::type;\n    // The unsuccessful lower_bound\
    \ result n + 1 must fit in int.\n    static int checked_size(std::size_t n) {\n\
    \        assert(n < std::numeric_limits<int>::max());\n        return int(n);\n\
    \    }\n\n    int _n;\n    int _max_power;\n    std::vector<Cell> _data;\n\n \
    \   Cell prefix_sum(int r) const {\n        Cell result{};\n        const Cell*\
    \ data = _data.data();\n        while (r > 0) {\n            result += data[r];\n\
    \            r -= r & -r;\n        }\n        return result;\n    }\n\n   public:\n\
    \    FenwickTree() : _n(0), _max_power(0) {}\n\n    explicit FenwickTree(int n)\n\
    \        : _n(checked_size(n)), _max_power(std::bit_floor(unsigned(_n))),\n  \
    \        _data(_n + 1, Cell{}) {}\n\n    explicit FenwickTree(const std::vector<T>&\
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
    };\n\n}  // namespace ds\n}  // namespace m1une\n\n\n#line 1 \"string/aho_corasick.hpp\"\
    \n\n\n\n#include <algorithm>\n#include <array>\n#line 8 \"string/aho_corasick.hpp\"\
    \n#include <iterator>\n#line 10 \"string/aho_corasick.hpp\"\n#include <memory>\n\
    #include <span>\n#line 13 \"string/aho_corasick.hpp\"\n\n#line 1 \"string/detail/symbols.hpp\"\
    \n\n\n\n#line 5 \"string/detail/symbols.hpp\"\n#include <string>\n#include <string_view>\n\
    #line 8 \"string/detail/symbols.hpp\"\n\nnamespace m1une::string::detail {\n\n\
    template <class Sequence>\nconstexpr const Sequence& symbols(const Sequence& sequence)\
    \ {\n    return sequence;\n}\n\n// A literal includes a trailing null in its array\
    \ extent. Keep embedded nulls\n// and all characters in non-terminated buffers.\n\
    template <std::size_t N>\nconstexpr std::string_view symbols(const char (&text)[N])\
    \ {\n    return {text, N - (text[N - 1] == '\\0')};\n}\n\ntemplate <int FirstCharacter,\
    \ class Symbol>\nconstexpr int symbol_code(const Symbol& symbol) {\n    if constexpr\
    \ (FirstCharacter >= 0 && std::is_same_v<Symbol, char>) {\n        return static_cast<unsigned\
    \ char>(symbol);\n    } else {\n        return int(symbol);\n    }\n}\n\ntemplate\
    \ <class Sequence>\ninline constexpr bool is_byte_string = std::is_same_v<Sequence,\
    \ std::string> ||\n                                       std::is_same_v<Sequence,\
    \ std::string_view>;\n\n// Match std::string and suffix_array for byte strings.\
    \ Generic sequences\n// retain their element ordering, including vectors of signed\
    \ characters.\ntemplate <class Sequence>\nconstexpr bool symbol_less(const Sequence&\
    \ text, std::size_t i, std::size_t j) {\n    if constexpr (is_byte_string<Sequence>)\
    \ {\n        return static_cast<unsigned char>(text[i]) < static_cast<unsigned\
    \ char>(text[j]);\n    } else {\n        return text[i] < text[j];\n    }\n}\n\
    \n}  // namespace m1une::string::detail\n\n\n#line 15 \"string/aho_corasick.hpp\"\
    \n\nnamespace m1une {\nnamespace string {\n\n// Aho-Corasick automaton for a contiguous\
    \ character alphabet.\ntemplate <int AlphabetSize = 26, int FirstCharacter = 'a'>\n\
    struct AhoCorasick {\n    static_assert(0 < AlphabetSize);\n\n    using node_id\
    \ = int;\n    static constexpr node_id null_node = -1;\n\n    struct Node {\n\
    \        // Completed automaton transitions. Valid after build().\n        std::array<node_id,\
    \ AlphabetSize> next;\n        node_id failure;\n        node_id output_link;\n\
    \        node_id parent;\n        int parent_symbol;\n        int depth;\n   \
    \     // Read-only lists packed into a single allocation by build().\n       \
    \ std::span<const node_id> children;\n        std::span<const node_id> failure_children;\n\
    \        std::span<const int> pattern_ids;\n\n        Node(\n            node_id\
    \ parent_value = null_node,\n            int parent_symbol_value = -1,\n     \
    \       int depth_value = 0\n        ) : failure(0),\n            output_link(null_node),\n\
    \            parent(parent_value),\n            parent_symbol(parent_symbol_value),\n\
    \            depth(depth_value) {\n            next.fill(null_node);\n       \
    \ }\n    };\n\n   private:\n    std::vector<Node> _nodes;\n    std::vector<int>\
    \ _pattern_length;\n    std::vector<node_id> _pattern_node;\n    std::vector<node_id>\
    \ _bfs_order;\n    // Copies of a built automaton share only this immutable backing\
    \ array.\n    std::shared_ptr<int[]> _links;\n    bool _built;\n\n    template\
    \ <class Parent, class Item>\n    void pack_lists(std::span<const int> Node::*field,\
    \ int count,\n                    Parent parent, Item item, std::vector<int>&\
    \ offsets,\n                    int* data) {\n        std::fill(offsets.begin(),\
    \ offsets.end(), 0);\n        for (int i = 0; i < count; ++i) ++offsets[parent(i)];\n\
    \        int offset = 0;\n        for (std::size_t v = 0; v < _nodes.size(); ++v)\
    \ {\n            const int length = offsets[v];\n            _nodes[v].*field\
    \ = std::span<const int>(data + offset, length);\n            offsets[v] = offset;\n\
    \            offset += length;\n        }\n        for (int i = 0; i < count;\
    \ ++i) data[offsets[parent(i)]++] = item(i);\n    }\n\n    template <class Symbol>\n\
    \    static int symbol_index(const Symbol& symbol) {\n        int index = detail::symbol_code<FirstCharacter>(symbol)\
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
    \ string\n}  // namespace m1une\n\n\n#line 9 \"string/aho_corasick_weights.hpp\"\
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
    \n\n"
  code: "#ifndef M1UNE_STRING_AHO_CORASICK_WEIGHTS_HPP\n#define M1UNE_STRING_AHO_CORASICK_WEIGHTS_HPP\
    \ 1\n\n#include <cassert>\n#include <vector>\n\n#include \"../ds/range_query/fenwick_tree.hpp\"\
    \n#include \"aho_corasick.hpp\"\n\nnamespace m1une::string {\n\n// A terminal\
    \ matches exactly the states in its failure-tree subtree.\ntemplate <class T =\
    \ long long>\nclass AhoCorasickWeights {\n    using Cell = typename ds::detail::FenwickValue<T>::type;\n\
    \    std::vector<int> tin, tout, terminal;\n    std::vector<T> weight;\n    ds::FenwickTree<Cell>\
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
    \n#endif  // M1UNE_STRING_AHO_CORASICK_WEIGHTS_HPP\n"
  dependsOn:
  - ds/range_query/fenwick_tree.hpp
  - ds/detail/fenwick_value.hpp
  - string/aho_corasick.hpp
  - string/detail/symbols.hpp
  isVerificationFile: false
  path: string/aho_corasick_weights.hpp
  requiredBy:
  - string/all.hpp
  timestamp: '2026-12-24 15:15:53+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/string/string_algorithms.test.cpp
  - verify/string/aho_corasick.test.cpp
documentation_of: string/aho_corasick_weights.hpp
layout: document
title: Dynamic pattern weights for Aho-Corasick
---

## Overview

Turn individual dictionary entries on or off or give them arbitrary weights. After [AhoCorasick](https://m1une.github.io/m1une_library/string/aho_corasick.hpp) construction, maintain an independent `AhoCorasickWeights<T = long long>` for the same pattern IDs and state numbering. Advance any number of streams with `ac.transition`. Updates affect subsequent queries immediately, even if the matched text began before the update.

All $P$ pattern weights start at zero. Duplicate entries are independent. An empty pattern matches at every state, including the root. A Fenwick tree on the failure tree uses $O(K+P)$ extra space for $K$ states. Weights support additive group operations with `T{}` as zero. Reported sums must fit `T`.

## Methods

| Signature | Behavior | Time |
| --- | --- | --- |
| `explicit AhoCorasickWeights(const AhoCorasick<A, F>& ac)` | Index a built dictionary. | $O(K+P)$ |
| `T get(int id) const` | Read the weight for an insertion ID. | $O(1)$ |
| `void set(int id, T value)` | Replace a weight. Use zero to disable the entry. | $O(\log(K+1))$ |
| `T sum(int state) const` | Sum the weights of all patterns ending at this state. | $O(\log(K+1))$ |

## Example

<!-- verify-run -->
```cpp
#include "string/aho_corasick_weights.hpp"
#include <cassert>
int main() {
    using namespace m1une::string;
    AhoCorasick<> ac;
    int a = ac.insert("a"), ba = ac.insert("ba");
    ac.build();
    AhoCorasickWeights<> active(ac);
    active.set(a, 1);
    active.set(ba, 4);
    int s = ac.transition(ac.root(), 'b');
    s = ac.transition(s, 'a');
    assert(active.sum(s) == 5);
    active.set(ba, 0);
    assert(active.sum(s) == 1);
}
```
