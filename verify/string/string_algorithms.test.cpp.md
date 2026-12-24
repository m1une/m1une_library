---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: algo/sequence/occurrence_index.hpp
    title: Occurrence Index
  - icon: ':heavy_check_mark:'
    path: ds/detail/fenwick_value.hpp
    title: ds/detail/fenwick_value.hpp
  - icon: ':heavy_check_mark:'
    path: ds/detail/wavelet_matrix_bit_vector.hpp
    title: ds/detail/wavelet_matrix_bit_vector.hpp
  - icon: ':heavy_check_mark:'
    path: ds/range_query/fenwick_tree.hpp
    title: Fenwick Tree (Binary Indexed Tree)
  - icon: ':heavy_check_mark:'
    path: ds/range_query/linear_rmq.hpp
    title: Linear RMQ
  - icon: ':heavy_check_mark:'
    path: ds/wavelet_matrix/wavelet_matrix.hpp
    title: Wavelet Matrix
  - icon: ':heavy_check_mark:'
    path: math/fps/convolution.hpp
    title: Convolution
  - icon: ':heavy_check_mark:'
    path: math/fps/internal/ntt998_faster.hpp
    title: math/fps/internal/ntt998_faster.hpp
  - icon: ':heavy_check_mark:'
    path: math/modint.hpp
    title: ModInt
  - icon: ':heavy_check_mark:'
    path: string/aho_corasick.hpp
    title: Aho-Corasick
  - icon: ':heavy_check_mark:'
    path: string/aho_corasick_weights.hpp
    title: Dynamic pattern weights for Aho-Corasick
  - icon: ':heavy_check_mark:'
    path: string/all.hpp
    title: String Algorithms Bundle
  - icon: ':heavy_check_mark:'
    path: string/deque_eertree.hpp
    title: Deque Eertree
  - icon: ':heavy_check_mark:'
    path: string/detail/hirschberg.hpp
    title: string/detail/hirschberg.hpp
  - icon: ':heavy_check_mark:'
    path: string/detail/symbols.hpp
    title: string/detail/symbols.hpp
  - icon: ':heavy_check_mark:'
    path: string/distinct_substring_index.hpp
    title: Distinct substring rank and selection
  - icon: ':heavy_check_mark:'
    path: string/eertree.hpp
    title: Eertree
  - icon: ':heavy_check_mark:'
    path: string/kmp.hpp
    title: Knuth-Morris-Pratt
  - icon: ':heavy_check_mark:'
    path: string/levenshtein_distance.hpp
    title: Levenshtein Distance
  - icon: ':heavy_check_mark:'
    path: string/longest_common_extension.hpp
    title: Longest Common Extension
  - icon: ':heavy_check_mark:'
    path: string/longest_common_subsequence.hpp
    title: Longest Common Subsequence
  - icon: ':heavy_check_mark:'
    path: string/longest_common_substring.hpp
    title: Longest Common Substring
  - icon: ':heavy_check_mark:'
    path: string/lyndon_factorization.hpp
    title: Lyndon Factorization
  - icon: ':heavy_check_mark:'
    path: string/manacher.hpp
    title: Manacher Algorithm
  - icon: ':heavy_check_mark:'
    path: string/map_trie.hpp
    title: Map Trie
  - icon: ':heavy_check_mark:'
    path: string/minimum_rotation.hpp
    title: Minimum Rotation
  - icon: ':heavy_check_mark:'
    path: string/palindrome_lexicographical_order.hpp
    title: Palindrome Lexicographical Order
  - icon: ':heavy_check_mark:'
    path: string/palindrome_partition.hpp
    title: Minimum palindrome partition
  - icon: ':heavy_check_mark:'
    path: string/prefix_substring_lcs.hpp
    title: Prefix-Substring LCS
  - icon: ':heavy_check_mark:'
    path: string/range_longest_palindrome.hpp
    title: Longest palindrome in a range
  - icon: ':heavy_check_mark:'
    path: string/rolling_hash.hpp
    title: Static Rolling Hash
  - icon: ':heavy_check_mark:'
    path: string/runs.hpp
    title: Runs
  - icon: ':heavy_check_mark:'
    path: string/string_hash.hpp
    title: String Hash
  - icon: ':heavy_check_mark:'
    path: string/substring_search.hpp
    title: Substring Search in a Text Interval
  - icon: ':heavy_check_mark:'
    path: string/suffix_array.hpp
    title: Suffix Array and LCP Array
  - icon: ':heavy_check_mark:'
    path: string/suffix_automaton.hpp
    title: Suffix Automaton
  - icon: ':heavy_check_mark:'
    path: string/suffix_tree.hpp
    title: Suffix Tree
  - icon: ':heavy_check_mark:'
    path: string/trie.hpp
    title: Trie
  - icon: ':heavy_check_mark:'
    path: string/wildcard_pattern_matching.hpp
    title: Wildcard Pattern Matching
  - icon: ':heavy_check_mark:'
    path: string/z_algorithm.hpp
    title: Z Algorithm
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
    PROBLEM: https://judge.yosupo.jp/problem/aplusb
    links:
    - https://judge.yosupo.jp/problem/aplusb
  bundledCode: "#line 1 \"verify/string/string_algorithms.test.cpp\"\n#define PROBLEM\
    \ \"https://judge.yosupo.jp/problem/aplusb\"\n\n#line 1 \"string/all.hpp\"\n\n\
    \n\n#line 1 \"string/aho_corasick.hpp\"\n\n\n\n#include <algorithm>\n#include\
    \ <array>\n#include <cassert>\n#include <cstddef>\n#include <iterator>\n#include\
    \ <limits>\n#include <memory>\n#include <span>\n#include <vector>\n\n#line 1 \"\
    string/detail/symbols.hpp\"\n\n\n\n#line 5 \"string/detail/symbols.hpp\"\n#include\
    \ <string>\n#include <string_view>\n#include <type_traits>\n\nnamespace m1une::string::detail\
    \ {\n\ntemplate <class Sequence>\nconstexpr const Sequence& symbols(const Sequence&\
    \ sequence) {\n    return sequence;\n}\n\n// A literal includes a trailing null\
    \ in its array extent. Keep embedded nulls\n// and all characters in non-terminated\
    \ buffers.\ntemplate <std::size_t N>\nconstexpr std::string_view symbols(const\
    \ char (&text)[N]) {\n    return {text, N - (text[N - 1] == '\\0')};\n}\n\ntemplate\
    \ <int FirstCharacter, class Symbol>\nconstexpr int symbol_code(const Symbol&\
    \ symbol) {\n    if constexpr (FirstCharacter >= 0 && std::is_same_v<Symbol, char>)\
    \ {\n        return static_cast<unsigned char>(symbol);\n    } else {\n      \
    \  return int(symbol);\n    }\n}\n\ntemplate <class Sequence>\ninline constexpr\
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
    \n\n#line 1 \"string/deque_eertree.hpp\"\n\n\n\n#line 7 \"string/deque_eertree.hpp\"\
    \n#include <deque>\n#line 10 \"string/deque_eertree.hpp\"\n\n#line 12 \"string/deque_eertree.hpp\"\
    \n\nnamespace m1une {\nnamespace string {\n\ntemplate <int AlphabetSize = 26,\
    \ int FirstCharacter = 'a'>\nstruct DequeEertree {\n    static_assert(0 < AlphabetSize);\n\
    \n    using node_id = int;\n    static constexpr node_id odd_root = 0;\n    static\
    \ constexpr node_id even_root = 1;\n    static constexpr node_id null_node = -1;\n\
    \n   private:\n    struct Node {\n        std::array<node_id, AlphabetSize> next;\n\
    \        node_id parent;\n        node_id suffix_link;\n        node_id quick_link;\n\
    \        int length;\n        int surface_count;\n        int suffix_link_children;\n\
    \        bool active;\n\n        Node(\n            int length_value = 0,\n  \
    \          node_id parent_value = null_node,\n            node_id suffix_link_value\
    \ = null_node,\n            node_id quick_link_value = null_node\n        )\n\
    \            : parent(parent_value),\n              suffix_link(suffix_link_value),\n\
    \              quick_link(quick_link_value),\n              length(length_value),\n\
    \              surface_count(0),\n              suffix_link_children(0),\n   \
    \           active(true) {\n            next.fill(null_node);\n        }\n   \
    \ };\n\n    struct Position {\n        int symbol;\n        node_id prefix_surface;\n\
    \        node_id suffix_surface;\n    };\n\n    std::vector<Node> _nodes;\n  \
    \  std::deque<Position> _text;\n    int _distinct_palindromes;\n\n    template\
    \ <class Symbol>\n    static int symbol_index(const Symbol& value) {\n       \
    \ int symbol = detail::symbol_code<FirstCharacter>(value) - FirstCharacter;\n\
    \        assert(0 <= symbol && symbol < AlphabetSize);\n        return symbol;\n\
    \    }\n\n    node_id new_node(node_id parent, node_id suffix_link, int length,\
    \ int symbol) {\n        assert(_nodes.size() < std::size_t(std::numeric_limits<int>::max()));\n\
    \        node_id id = int(_nodes.size());\n        _nodes.emplace_back(length,\
    \ parent, suffix_link, odd_root);\n        _nodes[parent].next[symbol] = id;\n\
    \        _nodes[suffix_link].suffix_link_children++;\n        _distinct_palindromes++;\n\
    \        return id;\n    }\n\n    void remove_node(node_id id, int symbol) {\n\
    \        Node& removed = _nodes[id];\n        assert(removed.active);\n      \
    \  assert(removed.surface_count == 0);\n        assert(removed.suffix_link_children\
    \ == 0);\n        assert(_nodes[removed.parent].next[symbol] == id);\n       \
    \ _nodes[removed.parent].next[symbol] = null_node;\n        _nodes[removed.suffix_link].suffix_link_children--;\n\
    \        removed.active = false;\n        _distinct_palindromes--;\n    }\n\n\
    \    node_id back_appendable(int symbol, node_id node) const {\n        int n\
    \ = int(_text.size());\n        while (true) {\n            int length = _nodes[node].length;\n\
    \            if (length == -1 || (length < n && _text[n - length - 1].symbol ==\
    \ symbol)) {\n                return node;\n            }\n            node_id\
    \ suffix = _nodes[node].suffix_link;\n            int suffix_length = _nodes[suffix].length;\n\
    \            if (suffix_length == -1 || _text[n - suffix_length - 1].symbol ==\
    \ symbol) {\n                return suffix;\n            }\n            node =\
    \ _nodes[node].quick_link;\n        }\n    }\n\n    node_id front_appendable(int\
    \ symbol, node_id node) const {\n        int n = int(_text.size());\n        while\
    \ (true) {\n            int length = _nodes[node].length;\n            if (length\
    \ == -1 || (length < n && _text[length].symbol == symbol)) {\n               \
    \ return node;\n            }\n            node_id suffix = _nodes[node].suffix_link;\n\
    \            int suffix_length = _nodes[suffix].length;\n            if (suffix_length\
    \ == -1 || _text[suffix_length].symbol == symbol) {\n                return suffix;\n\
    \            }\n            node = _nodes[node].quick_link;\n        }\n    }\n\
    \n    node_id prefix_node() const {\n        return _text.empty() ? even_root\
    \ : _text.front().prefix_surface;\n    }\n\n    node_id suffix_node() const {\n\
    \        return _text.empty() ? even_root : _text.back().suffix_surface;\n   \
    \ }\n\n    void initialize_roots() {\n        _nodes.clear();\n        _nodes.emplace_back(-1,\
    \ odd_root, odd_root, odd_root);\n        _nodes.emplace_back(0, odd_root, odd_root,\
    \ odd_root);\n        _distinct_palindromes = 0;\n    }\n\n   public:\n    DequeEertree()\
    \ {\n        initialize_roots();\n    }\n\n    template <class Sequence>\n   \
    \ explicit DequeEertree(const Sequence& sequence) {\n        initialize_roots();\n\
    \        build(sequence);\n    }\n\n    int size() const {\n        return _distinct_palindromes;\n\
    \    }\n\n    int text_length() const {\n        return int(_text.size());\n \
    \   }\n\n    bool empty() const {\n        return _text.empty();\n    }\n\n  \
    \  int distinct_palindrome_count() const {\n        return _distinct_palindromes;\n\
    \    }\n\n    int longest_prefix_length() const {\n        return _nodes[prefix_node()].length;\n\
    \    }\n\n    int longest_suffix_length() const {\n        return _nodes[suffix_node()].length;\n\
    \    }\n\n    void reserve(std::size_t operation_capacity) {\n        _nodes.reserve(operation_capacity\
    \ + 2);\n    }\n\n    void clear() {\n        _text.clear();\n        initialize_roots();\n\
    \    }\n\n    template <class Symbol>\n    void push_back(const Symbol& value)\
    \ {\n        int symbol = symbol_index(value);\n        node_id parent = _text.empty()\
    \ ? odd_root : back_appendable(symbol, suffix_node());\n        node_id palindrome\
    \ = _nodes[parent].next[symbol];\n        node_id suffix = even_root;\n\n    \
    \    if (palindrome == null_node) {\n            if (parent != odd_root) {\n \
    \               node_id suffix_parent = back_appendable(symbol, _nodes[parent].suffix_link);\n\
    \                suffix = _nodes[suffix_parent].next[symbol];\n              \
    \  assert(suffix != null_node);\n            }\n        } else {\n           \
    \ suffix = _nodes[palindrome].suffix_link;\n        }\n\n        _text.push_back(Position{symbol,\
    \ even_root, even_root});\n        int n = int(_text.size());\n        if (palindrome\
    \ == null_node) {\n            palindrome = new_node(parent, suffix, _nodes[parent].length\
    \ + 2, symbol);\n\n            Node& created = _nodes[palindrome];\n         \
    \   if (\n                _nodes[suffix].suffix_link != odd_root &&\n        \
    \        _text[n - _nodes[suffix].length - 1].symbol ==\n                    _text[n\
    \ - _nodes[_nodes[suffix].suffix_link].length - 1].symbol\n            ) {\n \
    \               created.quick_link = _nodes[suffix].quick_link;\n            }\
    \ else {\n                created.quick_link = _nodes[suffix].suffix_link;\n \
    \           }\n        }\n\n        int left = n - _nodes[palindrome].length;\n\
    \        _text.back().suffix_surface = palindrome;\n        _text[left].prefix_surface\
    \ = palindrome;\n        if (\n            _nodes[suffix].length >= 1 &&\n   \
    \         _text[left + _nodes[suffix].length - 1].suffix_surface == suffix\n \
    \       ) {\n            _text[left + _nodes[suffix].length - 1].suffix_surface\
    \ = even_root;\n        }\n        _nodes[palindrome].surface_count++;\n    }\n\
    \n    template <class Symbol>\n    void push_front(const Symbol& value) {\n  \
    \      int symbol = symbol_index(value);\n        node_id parent = _text.empty()\
    \ ? odd_root : front_appendable(symbol, prefix_node());\n        node_id palindrome\
    \ = _nodes[parent].next[symbol];\n        node_id suffix = even_root;\n\n    \
    \    if (palindrome == null_node) {\n            if (parent != odd_root) {\n \
    \               node_id suffix_parent = front_appendable(symbol, _nodes[parent].suffix_link);\n\
    \                suffix = _nodes[suffix_parent].next[symbol];\n              \
    \  assert(suffix != null_node);\n            }\n        } else {\n           \
    \ suffix = _nodes[palindrome].suffix_link;\n        }\n\n        _text.push_front(Position{symbol,\
    \ even_root, even_root});\n        if (palindrome == null_node) {\n          \
    \  palindrome = new_node(parent, suffix, _nodes[parent].length + 2, symbol);\n\
    \n            Node& created = _nodes[palindrome];\n            if (\n        \
    \        _nodes[suffix].suffix_link != odd_root &&\n                _text[_nodes[suffix].length].symbol\
    \ ==\n                    _text[_nodes[_nodes[suffix].suffix_link].length].symbol\n\
    \            ) {\n                created.quick_link = _nodes[suffix].quick_link;\n\
    \            } else {\n                created.quick_link = _nodes[suffix].suffix_link;\n\
    \            }\n        }\n\n        _text.front().prefix_surface = palindrome;\n\
    \        _text[_nodes[palindrome].length - 1].suffix_surface = palindrome;\n \
    \       if (\n            _nodes[suffix].length >= 1 &&\n            _text[_nodes[palindrome].length\
    \ - _nodes[suffix].length].prefix_surface == suffix\n        ) {\n           \
    \ _text[_nodes[palindrome].length - _nodes[suffix].length].prefix_surface = even_root;\n\
    \        }\n        _nodes[palindrome].surface_count++;\n    }\n\n    void pop_back()\
    \ {\n        assert(!_text.empty());\n        node_id palindrome = suffix_node();\n\
    \        node_id suffix = _nodes[palindrome].suffix_link;\n        int left =\
    \ text_length() - _nodes[palindrome].length;\n        int suffix_end = left +\
    \ _nodes[suffix].length - 1;\n\n        if (\n            _nodes[palindrome].length\
    \ >= 2 &&\n            _nodes[_text[suffix_end].suffix_surface].length < _nodes[suffix].length\n\
    \        ) {\n            _text[suffix_end].suffix_surface = suffix;\n       \
    \     _text[left].prefix_surface = suffix;\n        } else {\n            _text[left].prefix_surface\
    \ = even_root;\n        }\n\n        _nodes[palindrome].surface_count--;\n   \
    \     int symbol = _text.back().symbol;\n        if (\n            _nodes[palindrome].surface_count\
    \ == 0 &&\n            _nodes[palindrome].suffix_link_children == 0\n        )\
    \ {\n            remove_node(palindrome, symbol);\n        }\n        _text.pop_back();\n\
    \    }\n\n    void pop_front() {\n        assert(!_text.empty());\n        node_id\
    \ palindrome = prefix_node();\n        node_id suffix = _nodes[palindrome].suffix_link;\n\
    \        int suffix_start = _nodes[palindrome].length - _nodes[suffix].length;\n\
    \n        if (\n            _nodes[palindrome].length >= 2 &&\n            _nodes[_text[suffix_start].prefix_surface].length\
    \ < _nodes[suffix].length\n        ) {\n            _text[suffix_start].prefix_surface\
    \ = suffix;\n            _text[_nodes[palindrome].length - 1].suffix_surface =\
    \ suffix;\n        } else {\n            _text[_nodes[palindrome].length - 1].suffix_surface\
    \ = even_root;\n        }\n\n        _nodes[palindrome].surface_count--;\n   \
    \     int symbol = _text.front().symbol;\n        if (\n            _nodes[palindrome].surface_count\
    \ == 0 &&\n            _nodes[palindrome].suffix_link_children == 0\n        )\
    \ {\n            remove_node(palindrome, symbol);\n        }\n        _text.pop_front();\n\
    \    }\n\n    template <class Sequence>\n    void build(const Sequence& sequence)\
    \ {\n        for (const auto& symbol : detail::symbols(sequence)) push_back(symbol);\n\
    \    }\n};\n\ntemplate <int AlphabetSize = 26, int FirstCharacter = 'a'>\nusing\
    \ DoubleEndedEertree = DequeEertree<AlphabetSize, FirstCharacter>;\n\ntemplate\
    \ <int AlphabetSize = 26, int FirstCharacter = 'a'>\nusing DequePalindromicTree\
    \ = DequeEertree<AlphabetSize, FirstCharacter>;\n\n}  // namespace string\n} \
    \ // namespace m1une\n\n\n#line 1 \"string/distinct_substring_index.hpp\"\n\n\n\
    \n#line 6 \"string/distinct_substring_index.hpp\"\n#include <utility>\n#line 8\
    \ \"string/distinct_substring_index.hpp\"\n\n#line 1 \"ds/range_query/linear_rmq.hpp\"\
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
    \n\n#line 1 \"string/suffix_array.hpp\"\n\n\n\n#line 7 \"string/suffix_array.hpp\"\
    \n#include <numeric>\n#line 13 \"string/suffix_array.hpp\"\n\n#line 15 \"string/suffix_array.hpp\"\
    \n\nnamespace m1une {\nnamespace string {\nnamespace detail {\n\n// Input ends\
    \ in a unique 0. All other symbols lie in [1, alphabet).\ninline std::vector<int>\
    \ induced_suffix_array(const std::vector<int>& s, int alphabet) {\n    assert(s.size()\
    \ <= std::numeric_limits<int>::max());\n    const int n = int(s.size());\n   \
    \ std::vector<int> sa(n);\n    if (n <= 40) {\n        std::iota(sa.begin(), sa.end(),\
    \ 0);\n        if (n <= 10) {\n            std::sort(sa.begin(), sa.end(), [&](int\
    \ a, int b) {\n                if (a == b) return false;\n                while\
    \ (s[a] == s[b]) ++a, ++b;\n                return s[a] < s[b];\n            });\n\
    \            return sa;\n        }\n        std::vector<int> rank = s, next(n);\n\
    \        for (int width = 1; width < n; width *= 2) {\n            auto key =\
    \ [&](int i) {\n                return std::pair(rank[i], i + width < n ? rank[i\
    \ + width] : -1);\n            };\n            std::sort(sa.begin(), sa.end(),\
    \ [&](int a, int b) { return key(a) < key(b); });\n            next[sa[0]] = 0;\n\
    \            for (int i = 1; i < n; ++i) {\n                next[sa[i]] = next[sa[i\
    \ - 1]] + (key(sa[i]) != key(sa[i - 1]));\n            }\n            rank.swap(next);\n\
    \            if (rank[sa.back()] == n - 1) break;\n        }\n        return sa;\n\
    \    }\n\n    std::vector<unsigned char> small(n);\n    small.back() = 1;\n  \
    \  for (int i = n - 2; i >= 0; --i) {\n        small[i] = s[i] == s[i + 1] ? small[i\
    \ + 1] : s[i] < s[i + 1];\n    }\n    auto is_lms = [&](int i) { return i > 0\
    \ && small[i] && !small[i - 1]; };\n    std::vector<int> lms;\n    lms.reserve(n\
    \ / 2);\n    for (int i = 1; i < n; ++i) {\n        if (is_lms(i)) lms.push_back(i);\n\
    \    }\n    std::vector<int> end(alphabet), cursor(alphabet);\n    for (int c\
    \ : s) ++end[c];\n    std::partial_sum(end.begin(), end.end(), end.begin());\n\
    \    auto induce = [&](const std::vector<int>& seeds) {\n        std::fill(sa.begin(),\
    \ sa.end(), -1);\n        cursor = end;\n        for (auto it = seeds.rbegin();\
    \ it != seeds.rend(); ++it) {\n            sa[--cursor[s[*it]]] = *it;\n     \
    \   }\n        // Induce L predecessors at bucket heads and S predecessors at\
    \ tails.\n        cursor[0] = 0;\n        std::copy(end.begin(), end.end() - 1,\
    \ cursor.begin() + 1);\n        for (int i = 0; i < n; ++i) {\n            int\
    \ j = sa[i] - 1;\n            if (j >= 0 && !small[j]) sa[cursor[s[j]]++] = j;\n\
    \        }\n        cursor = end;\n        for (int i = n - 1; i >= 0; --i) {\n\
    \            int j = sa[i] - 1;\n            if (j >= 0 && small[j]) sa[--cursor[s[j]]]\
    \ = j;\n        }\n    };\n    induce(lms);\n\n    // Each LMS substring includes\
    \ the next LMS position. Adjacent comparisons\n    // scan each substring at most\
    \ twice. LMS positions are never adjacent.\n    const int m = int(lms.size());\n\
    \    std::vector<int> sorted;\n    sorted.reserve(m);\n    for (int i : sa) {\n\
    \        if (is_lms(i)) sorted.push_back(i);\n    }\n    auto equal = [&](int\
    \ a, int b) {\n        for (int k = 0; ; ++k) {\n            if (s[a + k] != s[b\
    \ + k] || small[a + k] != small[b + k]) return false;\n            if (k && (is_lms(a\
    \ + k) || is_lms(b + k))) return is_lms(a + k) && is_lms(b + k);\n        }\n\
    \    };\n    std::vector<int> name(n / 2);\n    int classes = 1;\n    for (int\
    \ i = 0; i < m; ++i) {\n        if (i && !equal(sorted[i - 1], sorted[i])) ++classes;\n\
    \        name[(sorted[i] - 1) / 2] = classes - 1;\n    }\n    if (classes < m)\
    \ {\n        std::vector<int> reduced(m);\n        for (int i = 0; i < m; ++i)\
    \ reduced[i] = name[(lms[i] - 1) / 2];\n        auto order = induced_suffix_array(reduced,\
    \ classes);\n        for (int i = 0; i < m; ++i) sorted[i] = lms[order[i]];\n\
    \    }\n    induce(sorted);\n    return sa;\n}\n\ninline std::vector<int> suffixes_without_sentinel(const\
    \ std::vector<int>& keys, int alphabet) {\n    auto sa = induced_suffix_array(keys,\
    \ alphabet);\n    sa.erase(sa.begin());\n    return sa;\n}\n\n}  // namespace\
    \ detail\n\n// Dense integer alphabet [0, upper], with no coordinate compression.\n\
    inline std::vector<int> suffix_array(const std::vector<int>& sequence, int upper)\
    \ {\n    assert(0 <= upper && upper <= std::numeric_limits<int>::max() - 2);\n\
    \    std::vector<int> keys(sequence.size() + 1);\n    for (std::size_t i = 0;\
    \ i < sequence.size(); ++i) {\n        assert(0 <= sequence[i] && sequence[i]\
    \ <= upper);\n        keys[i] = sequence[i] + 1;\n    }\n    return detail::suffixes_without_sentinel(keys,\
    \ upper + 2);\n}\n\ntemplate <class Sequence>\nstd::vector<int> suffix_array(const\
    \ Sequence& sequence) {\n    using Value = std::remove_cvref_t<decltype(sequence[0])>;\n\
    \    std::vector<Value> sorted(sequence.begin(), sequence.end());\n    std::sort(sorted.begin(),\
    \ sorted.end());\n    sorted.erase(std::unique(sorted.begin(), sorted.end()),\
    \ sorted.end());\n    std::vector<int> keys(sequence.size() + 1);\n    for (std::size_t\
    \ i = 0; i < sequence.size(); ++i) {\n        auto it = std::lower_bound(sorted.begin(),\
    \ sorted.end(), sequence[i]);\n        keys[i] = int(it - sorted.begin()) + 1;\n\
    \    }\n    return detail::suffixes_without_sentinel(keys, int(sorted.size())\
    \ + 1);\n}\n\ninline std::vector<int> suffix_array(std::string_view text) {\n\
    \    std::vector<int> keys(text.size() + 1);\n    for (std::size_t i = 0; i <\
    \ text.size(); ++i) keys[i] = static_cast<unsigned char>(text[i]) + 1;\n    return\
    \ detail::suffixes_without_sentinel(keys, 257);\n}\n\ninline std::vector<int>\
    \ suffix_array(const std::string& text) {\n    return suffix_array(std::string_view(text));\n\
    }\n\ntemplate <std::size_t N>\nstd::vector<int> suffix_array(const char (&text)[N])\
    \ {\n    return suffix_array(detail::symbols(text));\n}\n\ntemplate <class Sequence>\n\
    std::vector<int> lcp_array(const Sequence& sequence, const std::vector<int>& suffixes)\
    \ {\n    int n = int(detail::symbols(sequence).size());\n    assert(int(suffixes.size())\
    \ == n);\n    if (n == 0) return {};\n\n    std::vector<int> rank(n);\n    for\
    \ (int i = 0; i < n; i++) {\n        assert(0 <= suffixes[i] && suffixes[i] <\
    \ n);\n        rank[suffixes[i]] = i;\n    }\n\n    std::vector<int> lcp(n - 1);\n\
    \    int common = 0;\n    for (int i = 0; i < n; i++) {\n        int position\
    \ = rank[i];\n        if (position == n - 1) {\n            common = 0;\n    \
    \        continue;\n        }\n        int j = suffixes[position + 1];\n     \
    \   while (\n            i + common < n &&\n            j + common < n &&\n  \
    \          sequence[i + common] == sequence[j + common]\n        ) {\n       \
    \     common++;\n        }\n        lcp[position] = common;\n        if (common\
    \ > 0) common--;\n    }\n    return lcp;\n}\n\n}  // namespace string\n}  // namespace\
    \ m1une\n\n\n#line 11 \"string/distinct_substring_index.hpp\"\n\nnamespace m1une::string\
    \ {\n\nclass DistinctSubstringIndex {\n    std::vector<int> sa, pos;\n    ds::LinearRMQ<int>\
    \ lcp;\n    std::vector<long long> prefix;\n\n    int shared(int i) const { return\
    \ i == 0 ? 0 : lcp.values()[i - 1]; }\n\n    int first(int i, int len) const {\n\
    \        int l = 0, r = i;\n        while (l < r) {\n            int m = l + (r\
    \ - l) / 2;\n            if (lcp.prod(m, i) >= len) r = m;\n            else l\
    \ = m + 1;\n        }\n        return l;\n    }\n\npublic:\n    template <class\
    \ Sequence>\n    explicit DistinctSubstringIndex(const Sequence& text)\n     \
    \   : sa(suffix_array(text)), pos(sa.size()), lcp(lcp_array(text, sa)),\n    \
    \      prefix(sa.size() + 1) {\n        const int n = int(sa.size());\n      \
    \  for (int i = 0; i < n; ++i) {\n            pos[sa[i]] = i;\n            //\
    \ Shorter prefixes have already occurred on a previous suffix.\n            prefix[i\
    \ + 1] = prefix[i] + (n - sa[i] - shared(i));\n        }\n    }\n\n    long long\
    \ size() const { return prefix.back(); }\n\n    std::pair<int, int> kth(long long\
    \ k) const {\n        assert(0 <= k && k < size());\n        int i = int(std::upper_bound(prefix.begin(),\
    \ prefix.end(), k) - prefix.begin()) - 1;\n        return {sa[i], sa[i] + shared(i)\
    \ + int(k - prefix[i]) + 1};\n    }\n\n    long long rank(int l, int r) const\
    \ {\n        assert(0 <= l && l < r && r <= int(sa.size()));\n        int i =\
    \ first(pos[l], r - l);\n        return prefix[i] + (r - l - shared(i) - 1);\n\
    \    }\n\n    int count_occurrences(int l, int r) const {\n        assert(0 <=\
    \ l && l < r && r <= int(sa.size()));\n        int i = pos[l], lo = i, hi = int(sa.size());\n\
    \        while (hi - lo > 1) {\n            int m = lo + (hi - lo) / 2;\n    \
    \        if (lcp.prod(i, m) >= r - l) lo = m;\n            else hi = m;\n    \
    \    }\n        return hi - first(i, r - l);\n    }\n};\n\n}  // namespace m1une::string\n\
    \n\n#line 1 \"string/eertree.hpp\"\n\n\n\n#line 10 \"string/eertree.hpp\"\n\n\
    #line 12 \"string/eertree.hpp\"\n\nnamespace m1une {\nnamespace string {\n\ntemplate\
    \ <int AlphabetSize = 26, int FirstCharacter = 'a'>\nstruct Eertree {\n    static_assert(0\
    \ < AlphabetSize);\n\n    using node_id = int;\n    static constexpr node_id even_root\
    \ = 0;\n    static constexpr node_id odd_root = 1;\n    static constexpr node_id\
    \ null_node = -1;\n\n    struct Node {\n        std::array<node_id, AlphabetSize>\
    \ next;\n        node_id suffix_link;\n        node_id series_link;\n        int\
    \ length;\n        int diff;\n        int suffix_count;\n        int first_end;\n\
    \        long long suffix_occurrences;\n\n        Node(int length_value = 0, node_id\
    \ suffix_link_value = even_root, node_id series_link_value = even_root)\n    \
    \        : suffix_link(suffix_link_value),\n              series_link(series_link_value),\n\
    \              length(length_value),\n              diff(0),\n              suffix_count(0),\n\
    \              first_end(0),\n              suffix_occurrences(0) {\n        \
    \    next.fill(null_node);\n        }\n    };\n\n   private:\n    std::vector<Node>\
    \ _nodes;\n    std::vector<int> _text;\n    std::vector<node_id> _longest_suffix;\n\
    \    node_id _last;\n\n    template <class Symbol>\n    static int symbol_index(const\
    \ Symbol& symbol) {\n        int index = detail::symbol_code<FirstCharacter>(symbol)\
    \ - FirstCharacter;\n        assert(0 <= index && index < AlphabetSize);\n   \
    \     return index;\n    }\n\n    node_id find_extendable(node_id node, int position,\
    \ int symbol) const {\n        while (true) {\n            int length = _nodes[node].length;\n\
    \            int left = position - length - 1;\n            if (0 <= left && _text[left]\
    \ == symbol) return node;\n            node = _nodes[node].suffix_link;\n    \
    \    }\n    }\n\n    node_id new_node(int length) {\n        assert(_nodes.size()\
    \ < std::size_t(std::numeric_limits<int>::max()));\n        _nodes.emplace_back(length);\n\
    \        return int(_nodes.size()) - 1;\n    }\n\n   public:\n    Eertree() {\n\
    \        clear();\n    }\n\n    template <class Sequence>\n    explicit Eertree(const\
    \ Sequence& sequence) {\n        clear();\n        build(sequence);\n    }\n\n\
    \    int size() const {\n        return int(_nodes.size()) - 2;\n    }\n\n   \
    \ bool empty() const {\n        return size() == 0;\n    }\n\n    int node_count()\
    \ const {\n        return int(_nodes.size());\n    }\n\n    int text_length()\
    \ const {\n        return int(_text.size());\n    }\n\n    node_id last() const\
    \ {\n        return _last;\n    }\n\n    int longest_suffix_length() const {\n\
    \        return _nodes[_last].length;\n    }\n\n    const Node& node(node_id id)\
    \ const {\n        assert(0 <= id && id < node_count());\n        return _nodes[id];\n\
    \    }\n\n    const std::vector<Node>& nodes() const {\n        return _nodes;\n\
    \    }\n\n    node_id longest_suffix_node(int prefix_length) const {\n       \
    \ assert(1 <= prefix_length && prefix_length <= text_length());\n        return\
    \ _longest_suffix[prefix_length - 1];\n    }\n\n    const std::vector<node_id>&\
    \ longest_suffix_nodes() const {\n        return _longest_suffix;\n    }\n\n \
    \   template <class Callback>\n    void for_each_suffix(node_id id, Callback callback)\
    \ const {\n        assert(0 <= id && id < node_count());\n        while (id >=\
    \ 2) {\n            callback(id);\n            id = _nodes[id].suffix_link;\n\
    \        }\n    }\n\n    template <class Callback>\n    void for_each_suffix(Callback\
    \ callback) const {\n        for_each_suffix(_last, callback);\n    }\n\n    void\
    \ reserve(std::size_t text_capacity) {\n        _text.reserve(text_capacity);\n\
    \        _longest_suffix.reserve(text_capacity);\n        _nodes.reserve(text_capacity\
    \ + 2);\n    }\n\n    void clear() {\n        _nodes.clear();\n        _nodes.emplace_back(0,\
    \ odd_root, even_root);\n        _nodes.emplace_back(-1, odd_root, odd_root);\n\
    \        _text.clear();\n        _longest_suffix.clear();\n        _last = even_root;\n\
    \    }\n\n    template <class Symbol>\n    node_id add(const Symbol& value) {\n\
    \        int symbol = symbol_index(value);\n        int position = int(_text.size());\n\
    \        _text.push_back(symbol);\n\n        node_id current = find_extendable(_last,\
    \ position, symbol);\n        node_id next = _nodes[current].next[symbol];\n \
    \       if (next == null_node) {\n            int length = _nodes[current].length\
    \ + 2;\n            next = new_node(length);\n            _nodes[current].next[symbol]\
    \ = next;\n\n            node_id suffix_link = even_root;\n            if (length\
    \ != 1) {\n                node_id candidate = find_extendable(_nodes[current].suffix_link,\
    \ position, symbol);\n                suffix_link = _nodes[candidate].next[symbol];\n\
    \                assert(suffix_link != null_node);\n            }\n\n        \
    \    Node& created = _nodes[next];\n            created.suffix_link = suffix_link;\n\
    \            created.diff = created.length - _nodes[suffix_link].length;\n   \
    \         created.series_link =\n                created.diff == _nodes[suffix_link].diff\
    \ ? _nodes[suffix_link].series_link : suffix_link;\n            created.suffix_count\
    \ = _nodes[suffix_link].suffix_count + 1;\n            created.first_end = position\
    \ + 1;\n        }\n\n        _last = next;\n        _nodes[_last].suffix_occurrences++;\n\
    \        _longest_suffix.push_back(_last);\n        return _last;\n    }\n\n \
    \   template <class Sequence>\n    void build(const Sequence& sequence) {\n  \
    \      for (const auto& symbol : detail::symbols(sequence)) add(symbol);\n   \
    \ }\n\n    std::vector<long long> occurrence_counts() const {\n        std::vector<long\
    \ long> result(_nodes.size(), 0);\n        for (node_id id = 0; id < node_count();\
    \ id++) {\n            result[id] = _nodes[id].suffix_occurrences;\n        }\n\
    \        for (node_id id = node_count() - 1; id >= 2; id--) {\n            result[_nodes[id].suffix_link]\
    \ += result[id];\n        }\n        return result;\n    }\n\n    std::pair<int,\
    \ int> first_occurrence(node_id id) const {\n        assert(2 <= id && id < node_count());\n\
    \        int end = _nodes[id].first_end;\n        return {end - _nodes[id].length,\
    \ end};\n    }\n};\n\ntemplate <int AlphabetSize = 26, int FirstCharacter = 'a'>\n\
    using PalindromicTree = Eertree<AlphabetSize, FirstCharacter>;\n\n}  // namespace\
    \ string\n}  // namespace m1une\n\n\n#line 1 \"string/kmp.hpp\"\n\n\n\n#line 5\
    \ \"string/kmp.hpp\"\n\n#line 7 \"string/kmp.hpp\"\n\nnamespace m1une {\nnamespace\
    \ string {\n\n// Returns the KMP prefix function.\ntemplate <class Sequence>\n\
    std::vector<int> prefix_function(const Sequence& sequence) {\n    int n = int(detail::symbols(sequence).size());\n\
    \    std::vector<int> prefix(n);\n    for (int i = 1; i < n; i++) {\n        int\
    \ j = prefix[i - 1];\n        while (j > 0 && sequence[i] != sequence[j]) {\n\
    \            j = prefix[j - 1];\n        }\n        if (sequence[i] == sequence[j])\
    \ j++;\n        prefix[i] = j;\n    }\n    return prefix;\n}\n\n// Returns every\
    \ starting position where pattern occurs in text.\n// An empty pattern occurs\
    \ at every position from 0 through text.size().\ntemplate <class Text, class Pattern>\n\
    std::vector<int> kmp_search(const Text& input, const Pattern& needle) {\n    const\
    \ auto& text = detail::symbols(input);\n    const auto& pattern = detail::symbols(needle);\n\
    \    int n = int(text.size());\n    int m = int(pattern.size());\n    if (m ==\
    \ 0) {\n        std::vector<int> occurrences(n + 1);\n        for (int i = 0;\
    \ i <= n; i++) occurrences[i] = i;\n        return occurrences;\n    }\n\n   \
    \ std::vector<int> prefix = prefix_function(pattern);\n    std::vector<int> occurrences;\n\
    \    int matched = 0;\n    for (int i = 0; i < n; i++) {\n        while (matched\
    \ > 0 && text[i] != pattern[matched]) {\n            matched = prefix[matched\
    \ - 1];\n        }\n        if (text[i] == pattern[matched]) matched++;\n    \
    \    if (matched == m) {\n            occurrences.push_back(i - m + 1);\n    \
    \        matched = prefix[matched - 1];\n        }\n    }\n    return occurrences;\n\
    }\n\n}  // namespace string\n}  // namespace m1une\n\n\n#line 1 \"string/levenshtein_distance.hpp\"\
    \n\n\n\n#line 6 \"string/levenshtein_distance.hpp\"\n#include <cstdint>\n#line\
    \ 9 \"string/levenshtein_distance.hpp\"\n\n#line 1 \"string/detail/hirschberg.hpp\"\
    \n\n\n\n#line 8 \"string/detail/hirschberg.hpp\"\n\nnamespace m1une::string::detail\
    \ {\n\n// Compute just the final row, overwriting a reusable buffer.\ntemplate\
    \ <bool Edit, class Equal>\nvoid alignment_row(std::vector<int>& dp, int h, int\
    \ w, Equal equal) {\n    for (int j = 0; j <= w; ++j) dp[j] = Edit ? j : 0;\n\
    \    for (int i = 0; i < h; ++i) {\n        int diag = dp[0];\n        if constexpr\
    \ (Edit) ++dp[0];\n        for (int j = 0; j < w; ++j) {\n            int up =\
    \ dp[j + 1];\n            if (equal(i, j)) dp[j + 1] = diag + !Edit;\n       \
    \     else if constexpr (Edit) dp[j + 1] = 1 + std::min({diag, up, dp[j]});\n\
    \            else dp[j + 1] = std::max(up, dp[j]);\n            diag = up;\n \
    \       }\n    }\n}\n\n// Enumerate diagonal steps of one optimal alignment in\
    \ increasing order.\n// Reuse both rows throughout the recursion, including on\
    \ unbalanced splits.\ntemplate <bool Edit, class Equal, class Emit, class FastRow\
    \ = std::nullptr_t>\nvoid hirschberg(int n, int m, Equal equal, Emit emit, FastRow\
    \ fast_row = nullptr) {\n    const bool flip = n < m;\n    if (flip) std::swap(n,\
    \ m);\n    if (!m) return;\n    auto same = [&](int i, int j) { return flip ?\
    \ equal(j, i) : equal(i, j); };\n    auto diagonal = [&](int i, int j) {\n   \
    \     if (flip) emit(j, i);\n        else emit(i, j);\n    };\n    std::vector<int>\
    \ front(m + 1), back(m + 1);\n    auto row = [&](std::vector<int>& dp, int i0,\
    \ int j0, int h, int w, int step) {\n        if constexpr (!std::is_same_v<FastRow,\
    \ std::nullptr_t>) {\n            if (fast_row(dp, i0, j0, h, w, step)) return;\n\
    \        }\n        alignment_row<Edit>(dp, h, w, [&](int i, int j) {\n      \
    \      return same(i0 + i * step, j0 + j * step);\n        });\n    };\n    auto\
    \ solve = [&](auto& self, int i, int r, int j, int t) -> void {\n        while\
    \ (i < r && j < t && same(i, j)) diagonal(i++, j++);\n        if (i == r || j\
    \ == t) return;\n        if (r - i == 1 || t - j == 1) {\n            for (int\
    \ x = i; x < r; ++x) {\n                for (int y = j; y < t; ++y) if (same(x,\
    \ y)) {\n                    diagonal(x, y);\n                    return;\n  \
    \              }\n            }\n            if constexpr (Edit) diagonal(i, j);\n\
    \            return;\n        }\n        int mid = i + (r - i) / 2, w = t - j;\n\
    \        row(front, i, j, mid - i, w, 1);\n        row(back, r - 1, t - 1, r -\
    \ mid, w, -1);\n        int cut = 0;\n        for (int k = 1; k <= w; ++k) {\n\
    \            int a = front[k] + back[w - k], b = front[cut] + back[w - cut];\n\
    \            if (Edit ? a < b : a > b) cut = k;\n        }\n        self(self,\
    \ i, mid, j, j + cut);\n        self(self, mid, r, j + cut, t);\n    };\n    solve(solve,\
    \ 0, n, 0, m);\n}\n\n}  // namespace m1une::string::detail\n\n\n#line 12 \"string/levenshtein_distance.hpp\"\
    \n\nnamespace m1une {\nnamespace string {\n\nnamespace levenshtein_distance_detail\
    \ {\n\ntemplate <class RowSequence, class ColumnSequence>\nint solve(const RowSequence&\
    \ rows, const ColumnSequence& columns) {\n    int row_count = int(rows.size());\n\
    \    int column_count = int(columns.size());\n    std::vector<int> distance(column_count\
    \ + 1);\n    for (int column = 0; column <= column_count; column++) distance[column]\
    \ = column;\n\n    for (int row = 1; row <= row_count; row++) {\n        int diagonal\
    \ = distance[0];\n        distance[0] = row;\n        for (int column = 1; column\
    \ <= column_count; column++) {\n            int above = distance[column];\n  \
    \          int substitution = diagonal + (rows[row - 1] == columns[column - 1]\
    \ ? 0 : 1);\n            distance[column] =\n                std::min({above +\
    \ 1, distance[column - 1] + 1, substitution});\n            diagonal = above;\n\
    \        }\n    }\n    return distance[column_count];\n}\n\ntemplate <class RowSequence,\
    \ class ColumnSequence>\nint solve_bounded(const RowSequence& rows, const ColumnSequence&\
    \ columns,\n                  int max_distance) {\n    int row_count = int(rows.size());\n\
    \    int column_count = int(columns.size());\n    assert(column_count <= row_count);\n\
    \    if (row_count - column_count > max_distance) return max_distance + 1;\n \
    \   if (max_distance >= row_count) return solve(rows, columns);\n\n    int infinity\
    \ = max_distance + 1;\n    int previous_left = 0;\n    int previous_right = std::min(column_count,\
    \ max_distance);\n    std::vector<int> previous(previous_right + 1);\n    for\
    \ (int column = 0; column <= previous_right; column++) previous[column] = column;\n\
    \    std::vector<int> current;\n\n    for (int row = 1; row <= row_count; row++)\
    \ {\n        int current_left = std::max(0, row - max_distance);\n        int\
    \ current_right = int(std::min<long long>(column_count,\n                    \
    \                                static_cast<long long>(row) + max_distance));\n\
    \        current.assign(current_right - current_left + 1, infinity);\n\n     \
    \   for (int column = current_left; column <= current_right; column++) {\n   \
    \         int best = infinity;\n            if (previous_left <= column && column\
    \ <= previous_right) {\n                best = std::min(best, previous[column\
    \ - previous_left] + 1);\n            }\n            if (current_left < column)\
    \ {\n                best = std::min(best, current[column - current_left - 1]\
    \ + 1);\n            }\n            if (0 < column && previous_left <= column\
    \ - 1 && column - 1 <= previous_right) {\n                int substitution = previous[column\
    \ - 1 - previous_left] +\n                                   (rows[row - 1] ==\
    \ columns[column - 1] ? 0 : 1);\n                best = std::min(best, substitution);\n\
    \            }\n            current[column - current_left] = std::min(best, infinity);\n\
    \        }\n\n        previous.swap(current);\n        previous_left = current_left;\n\
    \        previous_right = current_right;\n    }\n    return previous[column_count\
    \ - previous_left];\n}\n\n// Myers' bit-vector DP. Each bit stores the sign of\
    \ a vertical\n// difference. The horizontal difference at a word boundary is the\n\
    // incoming carry of the next word, including carries of -1.\ntemplate <class\
    \ Text, class Pattern>\nint byte_distance(const Text& text, const Pattern& pattern)\
    \ {\n    using Word = std::uint64_t;\n    const int m = int(pattern.size());\n\
    \    if (!m) return int(text.size());\n    const int words = 1 + (m - 1) / 64;\n\
    \    int row[256] = {};\n    int rows = 1;  // Absent symbols share the all-zero\
    \ mask.\n    for (int i = 0; i < m; ++i) {\n        int& index = row[static_cast<unsigned\
    \ char>(pattern[i])];\n        if (!index) index = rows++;\n    }\n    std::vector<Word>\
    \ masks(std::size_t(rows) * words), positive(words, ~Word(0)), negative(words);\n\
    \    for (int i = 0; i < m; ++i) {\n        int index = row[static_cast<unsigned\
    \ char>(pattern[i])];\n        masks[std::size_t(index) * words + i / 64] |= Word(1)\
    \ << (i % 64);\n    }\n    int score = m;\n    for (int i = 0; i < int(text.size());\
    \ ++i) {\n        int index = row[static_cast<unsigned char>(text[i])];\n    \
    \    const Word* mask = masks.data() + std::size_t(index) * words;\n        int\
    \ carry = 1;\n        for (int j = 0; j < words; ++j) {\n            Word p =\
    \ positive[j], n = negative[j];\n            Word vertical = mask[j] | n;\n  \
    \          Word eq = mask[j] | Word(carry < 0);\n            Word horizontal =\
    \ (((eq & p) + p) ^ p) | eq;\n            Word plus = n | ~(horizontal | p), minus\
    \ = p & horizontal;\n            int high = j + 1 == words ? (m - 1) % 64 : 63;\n\
    \            int next = int((plus >> high) & 1) - int((minus >> high) & 1);\n\
    \            plus = (plus << 1) | Word(carry > 0);\n            minus = (minus\
    \ << 1) | Word(carry < 0);\n            positive[j] = minus | ~(vertical | plus);\n\
    \            negative[j] = plus & vertical;\n            carry = next;\n     \
    \   }\n        score += carry;\n    }\n    return score;\n}\n\n}  // namespace\
    \ levenshtein_distance_detail\n\n// Entry [i][j] compares the first i symbols\
    \ of a with the first j of b.\ntemplate <class Sequence1, class Sequence2>\nstd::vector<std::vector<int>>\
    \ levenshtein_distance_dp(const Sequence1& a, const Sequence2& b) {\n    const\
    \ auto& first = detail::symbols(a);\n    const auto& second = detail::symbols(b);\n\
    \    const int n = int(first.size()), m = int(second.size());\n    std::vector<std::vector<int>>\
    \ dp(n + 1, std::vector<int>(m + 1));\n    for (int j = 0; j <= m; j++) dp[0][j]\
    \ = j;\n    for (int i = 1; i <= n; i++) {\n        dp[i][0] = i;\n        for\
    \ (int j = 1; j <= m; j++) {\n            const int substitution = dp[i - 1][j\
    \ - 1] + (first[i - 1] == second[j - 1] ? 0 : 1);\n            dp[i][j] = std::min({dp[i\
    \ - 1][j] + 1, dp[i][j - 1] + 1, substitution});\n        }\n    }\n    return\
    \ dp;\n}\n\n// Returns the minimum number of insertions, deletions, and substitutions\n\
    // needed to transform first into second.\ntemplate <class Sequence1, class Sequence2>\n\
    int levenshtein_distance(const Sequence1& a, const Sequence2& b) {\n    const\
    \ auto& first = detail::symbols(a);\n    const auto& second = detail::symbols(b);\n\
    \    using A = std::remove_cvref_t<decltype(first[0])>;\n    using B = std::remove_cvref_t<decltype(second[0])>;\n\
    \    if constexpr (std::is_same_v<A, B> && std::is_integral_v<A> && sizeof(A)\
    \ == 1) {\n        if (first.size() < second.size()) {\n            return levenshtein_distance_detail::byte_distance(second,\
    \ first);\n        }\n        return levenshtein_distance_detail::byte_distance(first,\
    \ second);\n    }\n    if (first.size() < second.size()) {\n        return levenshtein_distance_detail::solve(second,\
    \ first);\n    }\n    return levenshtein_distance_detail::solve(first, second);\n\
    }\n\n// Returns the exact distance when it is at most max_distance, and\n// max_distance\
    \ + 1 otherwise.\ntemplate <class Sequence1, class Sequence2>\nint levenshtein_distance(const\
    \ Sequence1& a, const Sequence2& b,\n                         int max_distance)\
    \ {\n    assert(0 <= max_distance);\n    const auto& first = detail::symbols(a);\n\
    \    const auto& second = detail::symbols(b);\n    if (first.size() < second.size())\
    \ {\n        return levenshtein_distance_detail::solve_bounded(second, first,\
    \ max_distance);\n    }\n    return levenshtein_distance_detail::solve_bounded(first,\
    \ second, max_distance);\n}\n\nstruct LevenshteinEdit {\n    enum class Type {\
    \ Insert, Erase, Replace };\n    Type type;\n    int i, j;  // Prefix lengths\
    \ consumed in the original source and target.\n};\n\ntemplate <class A, class\
    \ B>\nstd::vector<LevenshteinEdit> levenshtein_edit_script(const A& first, const\
    \ B& second) {\n    const auto& a = detail::symbols(first);\n    const auto& b\
    \ = detail::symbols(second);\n    using Type = LevenshteinEdit::Type;\n    std::vector<LevenshteinEdit>\
    \ edits;\n    int i = 0, j = 0;\n    auto gaps = [&](int x, int y) {\n       \
    \ while (i < x) edits.push_back({Type::Erase, i++, j});\n        while (j < y)\
    \ edits.push_back({Type::Insert, i, j++});\n    };\n    detail::hirschberg<true>(int(a.size()),\
    \ int(b.size()),\n        [&](int x, int y) { return a[x] == b[y]; },\n      \
    \  [&](int x, int y) {\n            gaps(x, y);\n            if (!(a[x] == b[y]))\
    \ edits.push_back({Type::Replace, x, y});\n            ++i;\n            ++j;\n\
    \        });\n    gaps(int(a.size()), int(b.size()));\n    return edits;\n}\n\n\
    }  // namespace string\n}  // namespace m1une\n\n\n#line 1 \"string/longest_common_extension.hpp\"\
    \n\n\n\n#line 10 \"string/longest_common_extension.hpp\"\n\n#line 13 \"string/longest_common_extension.hpp\"\
    \n\nnamespace m1une {\nnamespace string {\n\ntemplate <class Sequence = std::string>\n\
    struct LongestCommonExtension {\n   private:\n    Sequence _sequence;\n    std::vector<int>\
    \ _suffix_array;\n    std::vector<int> _rank;\n    m1une::ds::LinearRMQ<int> _lcp;\n\
    \n    void build() {\n        int n = int(_sequence.size());\n        _suffix_array\
    \ = m1une::string::suffix_array(_sequence);\n        _rank.assign(n, 0);\n   \
    \     for (int i = 0; i < n; i++) {\n            _rank[_suffix_array[i]] = i;\n\
    \        }\n\n        _lcp = m1une::ds::LinearRMQ<int>(m1une::string::lcp_array(_sequence,\
    \ _suffix_array));\n    }\n\n   public:\n    LongestCommonExtension() = default;\n\
    \n    explicit LongestCommonExtension(const Sequence& sequence) : _sequence(sequence)\
    \ {\n        build();\n    }\n\n    explicit LongestCommonExtension(Sequence&&\
    \ sequence) : _sequence(std::move(sequence)) {\n        build();\n    }\n\n  \
    \  int size() const {\n        return int(_sequence.size());\n    }\n\n    bool\
    \ empty() const {\n        return _sequence.empty();\n    }\n\n    const Sequence&\
    \ sequence() const {\n        return _sequence;\n    }\n\n    const std::vector<int>&\
    \ suffix_array() const {\n        return _suffix_array;\n    }\n\n    const std::vector<int>&\
    \ rank() const {\n        return _rank;\n    }\n\n    const std::vector<int>&\
    \ lcp_array() const {\n        return _lcp.values();\n    }\n\n    int longest_common_extension(int\
    \ i, int j) const {\n        int n = size();\n        assert(0 <= i && i <= n);\n\
    \        assert(0 <= j && j <= n);\n        if (i == j) return n - i;\n      \
    \  if (i == n || j == n) return 0;\n\n        int left = _rank[i];\n        int\
    \ right = _rank[j];\n        if (left > right) std::swap(left, right);\n     \
    \   return _lcp.prod(left, right);\n    }\n\n    int longest_common_extension(int\
    \ i, int j, int limit) const {\n        assert(0 <= limit);\n        return std::min(longest_common_extension(i,\
    \ j), limit);\n    }\n\n    int lcp(int i, int j) const {\n        return longest_common_extension(i,\
    \ j);\n    }\n\n    int operator()(int i, int j) const {\n        return longest_common_extension(i,\
    \ j);\n    }\n\n    // Suffix-array ranks whose suffix starts with pattern. Reuse\
    \ the best\n    // match so that at most |pattern| successful symbol comparisons\
    \ are made.\n    template <class Pattern>\n    std::pair<int, int> equal_range(const\
    \ Pattern& pattern) const {\n        const auto& key = detail::symbols(pattern);\n\
    \        const int m = int(key.size()), n = size();\n        if (m == 0) return\
    \ {0, n};\n        // Both equality and insertion order use the suffix array's\
    \ alphabet.\n        // Keep wider numeric patterns intact, including out-of-range\
    \ keys.\n        auto symbol = [](const auto& s, int i) -> decltype(auto) {\n\
    \            using T = std::remove_cvref_t<decltype(s[i])>;\n            if constexpr\
    \ (detail::is_byte_string<Sequence> && std::is_same_v<T, char>) {\n          \
    \      return static_cast<unsigned char>(s[i]);\n            } else {\n      \
    \          return s[i];\n            }\n        };\n        int l = 0, r = n,\
    \ best = -1, matched = 0;\n        while (l < r) {\n            const int mid\
    \ = l + (r - l) / 2;\n            const int pos = _suffix_array[mid];\n      \
    \      if (matched && lcp(pos, _suffix_array[best]) < matched) {\n           \
    \     // The suffixes differ before the best match ends. Hence the\n         \
    \       // order of these suffixes also orders mid relative to key.\n        \
    \        if (mid < best) l = mid + 1;\n                else r = mid;\n       \
    \         continue;\n            }\n            while (matched < m && matched\
    \ < n - pos &&\n                   symbol(_sequence, pos + matched) == symbol(key,\
    \ matched)) {\n                ++matched;\n            }\n            best = mid;\n\
    \            if (matched == m) {\n                // Expand to the whole LCP interval\
    \ without reading key again.\n                int hi = mid;\n                while\
    \ (l < hi) {\n                    const int k = l + (hi - l) / 2;\n          \
    \          if (lcp(pos, _suffix_array[k]) >= m) hi = k;\n                    else\
    \ l = k + 1;\n                }\n                int lo = mid + 1;\n         \
    \       while (lo < r) {\n                    const int k = lo + (r - lo) / 2;\n\
    \                    if (lcp(pos, _suffix_array[k]) >= m) lo = k + 1;\n      \
    \              else r = k;\n                }\n                return {l, r};\n\
    \            }\n            if (matched == n - pos || symbol(_sequence, pos +\
    \ matched) < symbol(key, matched)) l = mid + 1;\n            else r = mid;\n \
    \       }\n        return {l, l};\n    }\n\n    template <class Pattern>\n   \
    \ int count_occurrences(const Pattern& pattern) const {\n        if (detail::symbols(pattern).size()\
    \ == 0) return size() + 1;\n        auto [l, r] = equal_range(pattern);\n    \
    \    return r - l;\n    }\n\n    int compare_suffix(int i, int j) const {\n  \
    \      int n = size();\n        assert(0 <= i && i <= n);\n        assert(0 <=\
    \ j && j <= n);\n        if (i == j) return 0;\n        if (i == n) return -1;\n\
    \        if (j == n) return 1;\n        return _rank[i] < _rank[j] ? -1 : 1;\n\
    \    }\n\n    int compare(int l1, int r1, int l2, int r2) const {\n        int\
    \ n = size();\n        assert(0 <= l1 && l1 <= r1 && r1 <= n);\n        assert(0\
    \ <= l2 && l2 <= r2 && r2 <= n);\n        int len1 = r1 - l1;\n        int len2\
    \ = r2 - l2;\n        int common = longest_common_extension(l1, l2, std::min(len1,\
    \ len2));\n        if (common == len1 && common == len2) return 0;\n        if\
    \ (common == len1) return -1;\n        if (common == len2) return 1;\n       \
    \ // A mismatch inside both ranges has the same order as the full suffixes.\n\
    \        return _rank[l1] < _rank[l2] ? -1 : 1;\n    }\n};\n\n}  // namespace\
    \ string\n}  // namespace m1une\n\n\n#line 1 \"string/longest_common_subsequence.hpp\"\
    \n\n\n\n#line 13 \"string/longest_common_subsequence.hpp\"\n\n#line 1 \"algo/sequence/occurrence_index.hpp\"\
    \n\n\n\n#line 10 \"algo/sequence/occurrence_index.hpp\"\n\nnamespace m1une::algo\
    \ {\n\n// Positions are stored contiguously in (value, index) order.\ntemplate\
    \ <class T>\nclass OccurrenceIndex {\n    std::vector<T> _keys;\n    std::vector<int>\
    \ _offset;\n    std::vector<int> _positions;\n\n   public:\n    template <class\
    \ Sequence>\n    explicit OccurrenceIndex(const Sequence& values) {\n        assert(values.size()\
    \ <= std::numeric_limits<int>::max());\n        _positions.resize(values.size());\n\
    \        std::iota(_positions.begin(), _positions.end(), 0);\n        std::sort(_positions.begin(),\
    \ _positions.end(), [&](int i, int j) {\n            if (values[i] < values[j])\
    \ return true;\n            if (values[j] < values[i]) return false;\n       \
    \     return i < j;\n        });\n        for (int i = 0; i < size(); ++i) {\n\
    \            const auto& x = values[_positions[i]];\n            if (_keys.empty()\
    \ || _keys.back() < x) {\n                _keys.push_back(x);\n              \
    \  _offset.push_back(i);\n            }\n        }\n        _offset.push_back(size());\n\
    \    }\n\n    int size() const { return int(_positions.size()); }\n\n    std::span<const\
    \ int> positions(const T& x) const {\n        auto it = std::lower_bound(_keys.begin(),\
    \ _keys.end(), x);\n        if (it == _keys.end() || x < *it) return {};\n   \
    \     int k = int(it - _keys.begin());\n        return std::span<const int>(_positions).subspan(_offset[k],\
    \ _offset[k + 1] - _offset[k]);\n    }\n\n    std::span<const int> positions(int\
    \ l, int r, const T& x) const {\n        assert(0 <= l && l <= r && r <= size());\n\
    \        auto p = positions(x);\n        if (p.empty()) return {};\n        auto\
    \ first = l == 0 ? p.begin() : std::lower_bound(p.begin(), p.end(), l);\n    \
    \    auto last = r == size() ? p.end() : std::lower_bound(first, p.end(), r);\n\
    \        return {first, last};\n    }\n\n    int count(int l, int r, const T&\
    \ x) const {\n        return int(positions(l, r, x).size());\n    }\n\n    int\
    \ next(int l, const T& x) const {\n        auto p = positions(l, size(), x);\n\
    \        return p.empty() ? size() : p.front();\n    }\n\n    int prev(int r,\
    \ const T& x) const {\n        auto p = positions(0, r, x);\n        return p.empty()\
    \ ? -1 : p.back();\n    }\n};\n\ntemplate <class Sequence>\nOccurrenceIndex(const\
    \ Sequence&) -> OccurrenceIndex<typename Sequence::value_type>;\n\n}  // namespace\
    \ m1une::algo\n\n\n#line 17 \"string/longest_common_subsequence.hpp\"\n\nnamespace\
    \ m1une {\nnamespace string {\n\nstruct LongestCommonSubsequence {\n    std::vector<std::pair<int,\
    \ int>> matches;\n\n    int length() const {\n        return int(matches.size());\n\
    \    }\n\n    bool empty() const {\n        return matches.empty();\n    }\n\n\
    \    std::vector<int> first_indices() const {\n        std::vector<int> result;\n\
    \        result.reserve(matches.size());\n        for (auto [i, j] : matches)\
    \ {\n            (void)j;\n            result.push_back(i);\n        }\n     \
    \   return result;\n    }\n\n    std::vector<int> second_indices() const {\n \
    \       std::vector<int> result;\n        result.reserve(matches.size());\n  \
    \      for (auto [i, j] : matches) {\n            (void)i;\n            result.push_back(j);\n\
    \        }\n        return result;\n    }\n\n    template <class Sequence>\n \
    \   std::vector<std::remove_cv_t<std::remove_reference_t<decltype(std::declval<const\
    \ Sequence&>()[0])>>>\n    values_from_first(const Sequence& first) const {\n\
    \        using Value = std::remove_cv_t<std::remove_reference_t<decltype(std::declval<const\
    \ Sequence&>()[0])>>;\n        std::vector<Value> result;\n        result.reserve(matches.size());\n\
    \        for (auto [i, j] : matches) {\n            (void)j;\n            result.push_back(first[i]);\n\
    \        }\n        return result;\n    }\n\n    template <class Sequence>\n \
    \   std::vector<std::remove_cv_t<std::remove_reference_t<decltype(std::declval<const\
    \ Sequence&>()[0])>>>\n    values_from_second(const Sequence& second) const {\n\
    \        using Value = std::remove_cv_t<std::remove_reference_t<decltype(std::declval<const\
    \ Sequence&>()[0])>>;\n        std::vector<Value> result;\n        result.reserve(matches.size());\n\
    \        for (auto [i, j] : matches) {\n            (void)i;\n            result.push_back(second[j]);\n\
    \        }\n        return result;\n    }\n};\n\nnamespace detail {\n\n// Bit\
    \ j records whether extending the column prefix to j + 1 raises the\n// value.\
    \ A step of -1 computes the suffix row without reversing either input.\ninline\
    \ std::vector<std::uint64_t> byte_lcs_bits(\n    const char* rows, int h, const\
    \ char* columns, int w, int step = 1\n) {\n    using Word = std::uint64_t;\n \
    \   const std::size_t words = (std::size_t(w) + 63) / 64;\n    std::array<int,\
    \ 256> row;\n    row.fill(-1);\n    int alphabet = 0;\n    for (int j = 0; j <\
    \ w; ++j) {\n        unsigned char c = columns[j * step];\n        if (row[c]\
    \ == -1) row[c] = alphabet++;\n    }\n    std::vector<Word> matches(alphabet *\
    \ words), dp(words);\n    for (int j = 0; j < w; ++j) {\n        int r = row[static_cast<unsigned\
    \ char>(columns[j * step])];\n        matches[r * words + j / 64] |= Word(1) <<\
    \ (j % 64);\n    }\n    for (int k = 0; k < h; ++k) {\n        unsigned char c\
    \ = rows[k * step];\n        if (row[c] == -1) continue;\n        const Word*\
    \ mask = matches.data() + row[c] * words;\n        // x & ~(x - ((dp << 1) | 1)),\
    \ with carry and borrow across words.\n        Word carry = 1, borrow = 0;\n \
    \       for (std::size_t i = 0; i < words; i++) {\n            const Word x =\
    \ dp[i] | mask[i];\n            const Word y = (dp[i] << 1) | carry;\n       \
    \     carry = dp[i] >> 63;\n            const Word diff = x - y - borrow;\n  \
    \          borrow = x < y || (x == y && borrow);\n            dp[i] = x & ~diff;\n\
    \        }\n    }\n    return dp;\n}\n\ninline void byte_lcs_row(std::vector<int>&\
    \ dp, const char* rows, int h,\n                         const char* columns,\
    \ int w, int step = 1) {\n    const auto bits = byte_lcs_bits(rows, h, columns,\
    \ w, step);\n    dp[0] = 0;\n    for (int j = 0; j < w; ++j) {\n        dp[j +\
    \ 1] = dp[j] + int((bits[j / 64] >> (j % 64)) & 1);\n    }\n}\n\ntemplate <class\
    \ A, class B>\ninline constexpr bool byte_lcs_inputs = is_byte_string<std::remove_cvref_t<A>>\
    \ &&\n                                        is_byte_string<std::remove_cvref_t<B>>;\n\
    \n}  // namespace detail\n\ntemplate <class FirstSequence, class SecondSequence>\n\
    int longest_common_subsequence_length(const FirstSequence& first, const SecondSequence&\
    \ second) {\n    const auto& a = detail::symbols(first);\n    const auto& b =\
    \ detail::symbols(second);\n    const int n = int(a.size());\n    const int m\
    \ = int(b.size());\n    if (n == 0 || m == 0) return 0;\n    if constexpr (detail::byte_lcs_inputs<decltype(a),\
    \ decltype(b)>) {\n        if (std::min(n, m) >= 64) {\n            const auto\
    \ bits = n >= m ? detail::byte_lcs_bits(a.data(), n, b.data(), m)\n          \
    \                           : detail::byte_lcs_bits(b.data(), m, a.data(), n);\n\
    \            int length = 0;\n            for (auto word : bits) length += std::popcount(word);\n\
    \            return length;\n        }\n    }\n    std::vector<int> dp(std::min(n,\
    \ m) + 1);\n    if (m <= n) {\n        detail::alignment_row<false>(dp, n, m,\
    \ [&](int i, int j) { return a[i] == b[j]; });\n    } else {\n        detail::alignment_row<false>(dp,\
    \ m, n, [&](int i, int j) { return a[j] == b[i]; });\n    }\n    return dp.back();\n\
    }\n\n// Entry j is LCS(first, second[0, j)). The column sequence stays fixed.\n\
    template <class A, class B>\nstd::vector<int> longest_common_subsequence_prefix_lengths(const\
    \ A& first, const B& second) {\n    const auto& a = detail::symbols(first);\n\
    \    const auto& b = detail::symbols(second);\n    const int n = int(a.size()),\
    \ m = int(b.size());\n    std::vector<int> dp(m + 1);\n    if (!n || !m) return\
    \ dp;\n    if constexpr (detail::byte_lcs_inputs<decltype(a), decltype(b)>) {\n\
    \        if (m >= 64 && n >= 16) {\n            detail::byte_lcs_row(dp, a.data(),\
    \ n, b.data(), m);\n            return dp;\n        }\n    }\n    detail::alignment_row<false>(dp,\
    \ n, m, [&](int i, int j) { return a[i] == b[j]; });\n    return dp;\n}\n\n//\
    \ dp[i][j] is the LCS length of first[0, i) and second[0, j).\ntemplate <class\
    \ FirstSequence, class SecondSequence>\nstd::vector<std::vector<int>> longest_common_subsequence_dp(\n\
    \    const FirstSequence& first,\n    const SecondSequence& second\n) {\n    int\
    \ n = int(detail::symbols(first).size());\n    int m = int(detail::symbols(second).size());\n\
    \    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(m + 1, 0));\n  \
    \  for (int i = 0; i < n; i++) {\n        for (int j = 0; j < m; j++) {\n    \
    \        if (first[i] == second[j]) {\n                dp[i + 1][j + 1] = dp[i][j]\
    \ + 1;\n            } else {\n                dp[i + 1][j + 1] = std::max(dp[i][j\
    \ + 1], dp[i + 1][j]);\n            }\n        }\n    }\n    return dp;\n}\n\n\
    template <class FirstSequence, class SecondSequence>\nLongestCommonSubsequence\
    \ longest_common_subsequence(\n    const FirstSequence& first,\n    const SecondSequence&\
    \ second\n) {\n    const auto dp = longest_common_subsequence_dp(first, second);\n\
    \    int i = int(dp.size()) - 1;\n    int j = int(dp.front().size()) - 1;\n  \
    \  LongestCommonSubsequence result;\n    result.matches.reserve(dp[i][j]);\n \
    \   while (i > 0 && j > 0) {\n        if (first[i - 1] == second[j - 1]) {\n \
    \           result.matches.emplace_back(i - 1, j - 1);\n            i--;\n   \
    \         j--;\n        } else if (dp[i - 1][j] >= dp[i][j - 1]) {\n         \
    \   i--;\n        } else {\n            j--;\n        }\n    }\n    std::reverse(result.matches.begin(),\
    \ result.matches.end());\n    return result;\n}\n\ntemplate <class A, class B>\n\
    LongestCommonSubsequence longest_common_subsequence_linear_space(const A& first,\
    \ const B& second) {\n    const auto& a = detail::symbols(first);\n    const auto&\
    \ b = detail::symbols(second);\n    LongestCommonSubsequence result;\n    auto\
    \ equal = [&](int i, int j) { return a[i] == b[j]; };\n    auto emit = [&](int\
    \ i, int j) { result.matches.emplace_back(i, j); };\n    if constexpr (detail::byte_lcs_inputs<decltype(a),\
    \ decltype(b)>) {\n        // Match Hirschberg's orientation so the work buffers\
    \ use the shorter side.\n        std::string_view rows = a, columns = b;\n   \
    \     if (rows.size() < columns.size()) std::swap(rows, columns);\n        auto\
    \ fast_row = [&](std::vector<int>& dp, int i, int j, int h, int w, int step) {\n\
    \            if (w < 128 || h < 16) return false;\n            detail::byte_lcs_row(dp,\
    \ rows.data() + i, h, columns.data() + j, w, step);\n            return true;\n\
    \        };\n        detail::hirschberg<false>(int(a.size()), int(b.size()), equal,\
    \ emit, fast_row);\n    } else {\n        detail::hirschberg<false>(int(a.size()),\
    \ int(b.size()), equal, emit);\n    }\n    return result;\n}\n\nnamespace detail\
    \ {\n\ntemplate <bool Restore, class A, class B>\nauto sparse_lcs(const A& a,\
    \ const B& b) {\n    using Key = std::common_type_t<decltype(a[0]), decltype(b[0])>;\n\
    \    auto index = [&] {\n        if constexpr (std::is_same_v<Key, std::remove_cvref_t<decltype(b[0])>>)\
    \ {\n            return algo::OccurrenceIndex<Key>(b);\n        } else {\n   \
    \         return algo::OccurrenceIndex<Key>(std::vector<Key>(b.begin(), b.end()));\n\
    \        }\n    }();\n    struct Match {\n        int i, j;\n        std::size_t\
    \ previous;\n    };\n    std::vector<Match> history;\n    std::vector<std::size_t>\
    \ head;\n    std::vector<int> tails;\n    for (int i = 0; i < int(a.size()); ++i)\
    \ {\n        auto positions = index.positions(a[i]);\n        // Descending order\
    \ prevents using a[i] twice in one subsequence.\n        for (auto it = positions.rbegin();\
    \ it != positions.rend(); ++it) {\n            int j = *it;\n            auto\
    \ at = std::lower_bound(tails.begin(), tails.end(), j);\n            if (at !=\
    \ tails.end() && *at == j) continue;\n            std::size_t k = at - tails.begin();\n\
    \            if (at == tails.end()) tails.push_back(j);\n            else *at\
    \ = j;\n            if constexpr (Restore) {\n                history.push_back({i,\
    \ j, k ? head[k - 1] : 0});\n                if (k == head.size()) head.push_back(0);\n\
    \                head[k] = history.size() - 1;\n            }\n        }\n   \
    \ }\n    if constexpr (Restore) {\n        LongestCommonSubsequence result;\n\
    \        result.matches.resize(tails.size());\n        std::size_t at = head.empty()\
    \ ? 0 : head.back();\n        for (std::size_t k = tails.size(); k > 0; --k) {\n\
    \            const auto& match = history[at];\n            result.matches[k -\
    \ 1] = {match.i, match.j};\n            at = match.previous;\n        }\n    \
    \    return result;\n    } else {\n        return int(tails.size());\n    }\n\
    }\n\n}  // namespace detail\n\ntemplate <class A, class B>\nint sparse_longest_common_subsequence_length(const\
    \ A& first, const B& second) {\n    return detail::sparse_lcs<false>(detail::symbols(first),\
    \ detail::symbols(second));\n}\n\ntemplate <class A, class B>\nLongestCommonSubsequence\
    \ sparse_longest_common_subsequence(const A& first, const B& second) {\n    return\
    \ detail::sparse_lcs<true>(detail::symbols(first), detail::symbols(second));\n\
    }\n\n}  // namespace string\n}  // namespace m1une\n\n\n#line 1 \"string/longest_common_substring.hpp\"\
    \n\n\n\n#line 9 \"string/longest_common_substring.hpp\"\n\n#line 11 \"string/longest_common_substring.hpp\"\
    \n\n#line 13 \"string/longest_common_substring.hpp\"\n\nnamespace m1une {\nnamespace\
    \ string {\n\nstruct LongestCommonSubstring {\n    int first_left = 0;\n    int\
    \ first_right = 0;\n    int second_left = 0;\n    int second_right = 0;\n\n  \
    \  int length() const {\n        assert(first_right - first_left == second_right\
    \ - second_left);\n        return first_right - first_left;\n    }\n\n    bool\
    \ empty() const {\n        return length() == 0;\n    }\n\n    std::pair<int,\
    \ int> first_interval() const {\n        return {first_left, first_right};\n \
    \   }\n\n    std::pair<int, int> second_interval() const {\n        return {second_left,\
    \ second_right};\n    }\n};\n\nnamespace detail {\n\ntemplate <class First, class\
    \ Second>\nstd::vector<int> compressed_join_with_separator(const First& first,\
    \ const Second& second) {\n    using Value = std::remove_cv_t<std::remove_reference_t<decltype(first[0])>>;\n\
    \n    static_assert(std::is_same_v<Value, std::remove_cvref_t<decltype(second[0])>>);\n\
    \    std::vector<Value> values;\n    values.reserve(first.size() + second.size());\n\
    \    for (const auto& value : first) values.push_back(value);\n    for (const\
    \ auto& value : second) values.push_back(value);\n    std::sort(values.begin(),\
    \ values.end());\n    values.erase(std::unique(values.begin(), values.end()),\
    \ values.end());\n\n    std::vector<int> joined;\n    joined.reserve(first.size()\
    \ + second.size() + 1);\n    for (const auto& value : first) {\n        joined.push_back(int(std::lower_bound(values.begin(),\
    \ values.end(), value) - values.begin()) + 2);\n    }\n    joined.push_back(1);\n\
    \    for (const auto& value : second) {\n        joined.push_back(int(std::lower_bound(values.begin(),\
    \ values.end(), value) - values.begin()) + 2);\n    }\n    return joined;\n}\n\
    \n}  // namespace detail\n\ntemplate <class First, class Second>\nLongestCommonSubstring\
    \ longest_common_substring(const First& a, const Second& b) {\n    const auto&\
    \ first = detail::symbols(a);\n    const auto& second = detail::symbols(b);\n\
    \    int n = int(first.size());\n    int m = int(second.size());\n    std::vector<int>\
    \ joined;\n    int upper;\n    if constexpr (detail::is_byte_string<std::remove_cvref_t<decltype(first)>>\
    \ &&\n                  detail::is_byte_string<std::remove_cvref_t<decltype(second)>>)\
    \ {\n        joined.reserve(first.size() + second.size() + 1);\n        for (unsigned\
    \ char c : first) joined.push_back(c + 1);\n        joined.push_back(0);\n   \
    \     for (unsigned char c : second) joined.push_back(c + 1);\n        upper =\
    \ 256;\n    } else {\n        joined = detail::compressed_join_with_separator(first,\
    \ second);\n        upper = int(joined.size());\n    }\n    std::vector<int> suffixes\
    \ = suffix_array(joined, upper);\n    std::vector<int> lcp = lcp_array(joined,\
    \ suffixes);\n\n    LongestCommonSubstring result;\n    for (int i = 0; i + 1\
    \ < int(suffixes.size()); i++) {\n        int a = suffixes[i];\n        int b\
    \ = suffixes[i + 1];\n        if (a == n || b == n) continue;\n\n        bool\
    \ a_first = a < n;\n        bool b_first = b < n;\n        if (a_first == b_first)\
    \ continue;\n\n        int first_left = a_first ? a : b;\n        int second_left\
    \ = a_first ? b - n - 1 : a - n - 1;\n        int length = lcp[i];\n        length\
    \ = std::min(length, n - first_left);\n        length = std::min(length, m - second_left);\n\
    \        if (length > result.length()) {\n            result.first_left = first_left;\n\
    \            result.first_right = first_left + length;\n            result.second_left\
    \ = second_left;\n            result.second_right = second_left + length;\n  \
    \      }\n    }\n    return result;\n}\n\n}  // namespace string\n}  // namespace\
    \ m1une\n\n\n#line 1 \"string/lyndon_factorization.hpp\"\n\n\n\n#line 6 \"string/lyndon_factorization.hpp\"\
    \n\n#line 1 \"string/minimum_rotation.hpp\"\n\n\n\n#line 5 \"string/minimum_rotation.hpp\"\
    \n\nnamespace m1une {\nnamespace string {\n\n// Returns the smallest starting\
    \ index of a lexicographically minimum cyclic shift.\ntemplate <class Sequence>\n\
    int minimum_cyclic_shift(const Sequence& sequence) {\n    const auto& text = detail::symbols(sequence);\n\
    \    const std::size_t size = text.size();\n    if (size == 0) return 0;\n\n \
    \   auto less = [&](std::size_t left, std::size_t right) {\n        return detail::symbol_less(text,\
    \ left < size ? left : left - size,\n                                   right\
    \ < size ? right : right - size);\n    };\n\n    std::size_t answer = 0;\n   \
    \ std::size_t start = 0;\n    while (start < size) {\n        answer = start;\n\
    \        std::size_t scan = start + 1;\n        std::size_t matched = start;\n\
    \        while (scan < 2 * size && !less(scan, matched)) {\n            if (less(matched,\
    \ scan)) {\n                matched = start;\n            } else {\n         \
    \       matched++;\n            }\n            scan++;\n        }\n\n        const\
    \ std::size_t period = scan - matched;\n        while (start <= matched) start\
    \ += period;\n    }\n    return int(answer);\n}\n\n}  // namespace string\n} \
    \ // namespace m1une\n\n\n#line 8 \"string/lyndon_factorization.hpp\"\n\n#line\
    \ 10 \"string/lyndon_factorization.hpp\"\n\nnamespace m1une {\nnamespace string\
    \ {\n\n// Returns boundaries 0 = a[0] < a[1] < ... < a[k] = sequence.size()\n\
    // of the Lyndon factorization.\ntemplate <class Sequence>\nstd::vector<int> lyndon_factor_boundaries(const\
    \ Sequence& sequence) {\n    const auto& text = detail::symbols(sequence);\n \
    \   const int n = int(text.size());\n    std::vector<int> boundaries;\n    boundaries.push_back(0);\n\
    \n    int i = 0;\n    while (i < n) {\n        int j = i + 1;\n        int k =\
    \ i;\n        while (j < n && !detail::symbol_less(text, j, k)) {\n          \
    \  if (detail::symbol_less(text, k, j)) {\n                k = i;\n          \
    \  } else {\n                k++;\n            }\n            j++;\n        }\n\
    \n        int length = j - k;\n        while (i <= k) {\n            i += length;\n\
    \            boundaries.push_back(i);\n        }\n    }\n    return boundaries;\n\
    }\n\n// Returns half-open intervals [left, right) of the Lyndon factorization.\n\
    template <class Sequence>\nstd::vector<std::pair<int, int>> lyndon_factorization(const\
    \ Sequence& sequence) {\n    std::vector<int> boundaries = lyndon_factor_boundaries(sequence);\n\
    \    std::vector<std::pair<int, int>> factors;\n    factors.reserve(boundaries.size()\
    \ - 1);\n    for (int i = 0; i + 1 < int(boundaries.size()); i++) {\n        factors.emplace_back(boundaries[i],\
    \ boundaries[i + 1]);\n    }\n    return factors;\n}\n\n}  // namespace string\n\
    }  // namespace m1une\n\n\n#line 1 \"string/manacher.hpp\"\n\n\n\n#line 7 \"string/manacher.hpp\"\
    \n\n#line 9 \"string/manacher.hpp\"\n\nnamespace m1une {\nnamespace string {\n\
    \nstruct ManacherResult {\n    // odd[i] is the radius including center i.\n \
    \   // The palindrome is [i - odd[i] + 1, i + odd[i]).\n    std::vector<int> odd;\n\
    \n    // even[i] is the radius centered between i - 1 and i.\n    // The palindrome\
    \ is [i - even[i], i + even[i]).\n    std::vector<int> even;\n\n    int size()\
    \ const {\n        return int(odd.size());\n    }\n\n    bool empty() const {\n\
    \        return odd.empty();\n    }\n\n    bool is_palindrome(int left, int right)\
    \ const {\n        int n = size();\n        assert(0 <= left && left <= right\
    \ && right <= n);\n        int length = right - left;\n        if (length == 0)\
    \ return true;\n        if (length & 1) {\n            int center = (left + right)\
    \ / 2;\n            return length / 2 + 1 <= odd[center];\n        }\n       \
    \ int center = (left + right) / 2;\n        return length / 2 <= even[center];\n\
    \    }\n\n    int longest_length() const {\n        int result = 0;\n        for\
    \ (int radius : odd) result = std::max(result, 2 * radius - 1);\n        for (int\
    \ radius : even) result = std::max(result, 2 * radius);\n        return result;\n\
    \    }\n};\n\ntemplate <class Sequence>\nManacherResult manacher(const Sequence&\
    \ sequence) {\n    int n = int(detail::symbols(sequence).size());\n    ManacherResult\
    \ result;\n    result.odd.assign(n, 0);\n    result.even.assign(n, 0);\n\n   \
    \ int left = 0;\n    int right = -1;\n    for (int i = 0; i < n; i++) {\n    \
    \    int radius = i > right ? 1 : std::min(result.odd[left + right - i], right\
    \ - i + 1);\n        while (\n            0 <= i - radius &&\n            i +\
    \ radius < n &&\n            sequence[i - radius] == sequence[i + radius]\n  \
    \      ) {\n            radius++;\n        }\n        result.odd[i] = radius;\n\
    \        if (right < i + radius - 1) {\n            left = i - radius + 1;\n \
    \           right = i + radius - 1;\n        }\n    }\n\n    left = 0;\n    right\
    \ = -1;\n    for (int i = 0; i < n; i++) {\n        int radius = i > right ? 0\
    \ : std::min(result.even[left + right - i + 1], right - i + 1);\n        while\
    \ (\n            0 <= i - radius - 1 &&\n            i + radius < n &&\n     \
    \       sequence[i - radius - 1] == sequence[i + radius]\n        ) {\n      \
    \      radius++;\n        }\n        result.even[i] = radius;\n        if (right\
    \ < i + radius - 1) {\n            left = i - radius;\n            right = i +\
    \ radius - 1;\n        }\n    }\n    return result;\n}\n\n}  // namespace string\n\
    }  // namespace m1une\n\n\n#line 1 \"string/map_trie.hpp\"\n\n\n\n#line 6 \"string/map_trie.hpp\"\
    \n#include <functional>\n#line 8 \"string/map_trie.hpp\"\n#include <map>\n#line\
    \ 10 \"string/map_trie.hpp\"\n\n#line 12 \"string/map_trie.hpp\"\n\nnamespace\
    \ m1une {\nnamespace string {\n\n// A multiset trie whose outgoing edges are stored\
    \ in ordered maps.\ntemplate <class Symbol, class Compare = std::less<Symbol>,\
    \ bool ReuseNodes = true>\nstruct MapTrie {\n    using node_id = int;\n    static\
    \ constexpr node_id null_node = -1;\n\n    struct Node {\n        std::map<Symbol,\
    \ node_id, Compare> child;\n        int subtree_count = 0;\n        int terminal_count\
    \ = 0;\n    };\n\n   private:\n    std::vector<Node> _nodes;\n    int _distinct_size;\n\
    \    node_id _free_head = null_node;\n\n    node_id new_node() {\n        if constexpr\
    \ (ReuseNodes) {\n            if (_free_head != null_node) {\n               \
    \ const node_id id = _free_head;\n                _free_head = _nodes[id].terminal_count;\n\
    \                _nodes[id].terminal_count = 0;\n                return id;\n\
    \            }\n        }\n        assert(_nodes.size() < std::size_t(std::numeric_limits<int>::max()));\n\
    \        _nodes.emplace_back();\n        return int(_nodes.size()) - 1;\n    }\n\
    \n    template <class Sequence>\n    node_id find_node(const Sequence& sequence)\
    \ const {\n        node_id node = 0;\n        for (const auto& symbol : detail::symbols(sequence))\
    \ {\n            auto iterator = _nodes[node].child.find(symbol);\n          \
    \  if (iterator == _nodes[node].child.end()) return null_node;\n            node\
    \ = iterator->second;\n            if (_nodes[node].subtree_count == 0) return\
    \ null_node;\n        }\n        return node;\n    }\n\n    template <class Sequence>\n\
    \    int erase_impl(const Sequence& sequence, bool all) {\n        const node_id\
    \ end = find_node(sequence);\n        if (end == null_node || _nodes[end].terminal_count\
    \ == 0) return 0;\n        const int removed = all ? _nodes[end].terminal_count\
    \ : 1;\n        _nodes[end].terminal_count -= removed;\n        if (_nodes[end].terminal_count\
    \ == 0) --_distinct_size;\n\n        // Empty nodes form a suffix of this path.\
    \ Detach them in one pass,\n        // using the unused terminal counts as links\
    \ until the next insertion.\n        node_id node = root();\n        _nodes[node].subtree_count\
    \ -= removed;\n        for (const auto& symbol : detail::symbols(sequence)) {\n\
    \            auto it = _nodes[node].child.find(symbol);\n            const node_id\
    \ child = it->second;\n            _nodes[child].subtree_count -= removed;\n \
    \           if constexpr (ReuseNodes) {\n                if (_nodes[child].subtree_count\
    \ == 0) {\n                    _nodes[node].child.erase(it);\n               \
    \     _nodes[child].terminal_count = _free_head;\n                    _free_head\
    \ = child;\n                }\n            }\n            node = child;\n    \
    \    }\n        return removed;\n    }\n\n   public:\n    MapTrie() : _nodes(1),\
    \ _distinct_size(0) {}\n\n    int size() const {\n        return _nodes[0].subtree_count;\n\
    \    }\n\n    int distinct_size() const {\n        return _distinct_size;\n  \
    \  }\n\n    bool empty() const {\n        return size() == 0;\n    }\n\n    node_id\
    \ root() const {\n        return 0;\n    }\n\n    const Node& node(node_id id)\
    \ const {\n        assert(0 <= id && std::size_t(id) < _nodes.size());\n     \
    \   if constexpr (ReuseNodes) assert(id == root() || _nodes[id].subtree_count\
    \ > 0);\n        return _nodes[id];\n    }\n\n    template <class Sequence>\n\
    \    node_id find(const Sequence& sequence) const {\n        return find_node(sequence);\n\
    \    }\n\n    std::size_t node_count() const {\n        return _nodes.size();\n\
    \    }\n\n    void reserve(std::size_t node_capacity) {\n        _nodes.reserve(node_capacity);\n\
    \    }\n\n    void clear() {\n        _nodes.clear();\n        _nodes.emplace_back();\n\
    \        _distinct_size = 0;\n        _free_head = null_node;\n    }\n\n    template\
    \ <class Sequence>\n    node_id insert(const Sequence& sequence, int multiplicity\
    \ = 1) {\n        assert(0 < multiplicity);\n        node_id node = 0;\n     \
    \   _nodes[node].subtree_count += multiplicity;\n        for (const auto& symbol\
    \ : detail::symbols(sequence)) {\n            auto iterator = _nodes[node].child.find(symbol);\n\
    \            node_id child;\n            if (iterator == _nodes[node].child.end())\
    \ {\n                child = new_node();\n                _nodes[node].child.emplace(symbol,\
    \ child);\n            } else {\n                child = iterator->second;\n \
    \           }\n            node = child;\n            _nodes[node].subtree_count\
    \ += multiplicity;\n        }\n        if (_nodes[node].terminal_count == 0) _distinct_size++;\n\
    \        _nodes[node].terminal_count += multiplicity;\n        return node;\n\
    \    }\n\n    template <class Sequence>\n    int count(const Sequence& sequence)\
    \ const {\n        node_id node = find_node(sequence);\n        return node ==\
    \ null_node ? 0 : _nodes[node].terminal_count;\n    }\n\n    template <class Sequence>\n\
    \    bool contains(const Sequence& sequence) const {\n        return count(sequence)\
    \ != 0;\n    }\n\n    // Returns the number of stored sequences beginning with\
    \ prefix.\n    template <class Sequence>\n    int prefix_count(const Sequence&\
    \ prefix) const {\n        node_id node = find_node(prefix);\n        return node\
    \ == null_node ? 0 : _nodes[node].subtree_count;\n    }\n\n    template <class\
    \ Sequence>\n    bool starts_with(const Sequence& prefix) const {\n        return\
    \ prefix_count(prefix) != 0;\n    }\n\n    template <class Sequence>\n    bool\
    \ erase_one(const Sequence& sequence) {\n        return erase_impl(sequence, false)\
    \ != 0;\n    }\n\n    template <class Sequence>\n    bool erase(const Sequence&\
    \ sequence) {\n        return erase_one(sequence);\n    }\n\n    template <class\
    \ Sequence>\n    int erase_all(const Sequence& sequence) {\n        return erase_impl(sequence,\
    \ true);\n    }\n\n    // Calls callback(length, multiplicity) for every stored\
    \ prefix.\n    // The empty prefix is reported with length 0 when it is stored.\n\
    \    template <class Sequence, class Callback>\n    void for_each_prefix(const\
    \ Sequence& sequence, Callback callback) const {\n        node_id node = 0;\n\
    \        if (_nodes[node].terminal_count != 0) {\n            callback(0, _nodes[node].terminal_count);\n\
    \        }\n\n        int length = 0;\n        for (const auto& symbol : detail::symbols(sequence))\
    \ {\n            auto iterator = _nodes[node].child.find(symbol);\n          \
    \  if (iterator == _nodes[node].child.end()) return;\n            node = iterator->second;\n\
    \            if (_nodes[node].subtree_count == 0) return;\n            length++;\n\
    \            if (_nodes[node].terminal_count != 0) {\n                callback(length,\
    \ _nodes[node].terminal_count);\n            }\n        }\n    }\n\n    // Returns\
    \ the length of the longest stored sequence that is a prefix.\n    // Returns\
    \ -1 when no stored prefix exists.\n    template <class Sequence>\n    int longest_prefix(const\
    \ Sequence& sequence) const {\n        int result = _nodes[0].terminal_count ==\
    \ 0 ? -1 : 0;\n        for_each_prefix(sequence, [&result](int length, int) {\n\
    \            result = length;\n        });\n        return result;\n    }\n};\n\
    \n}  // namespace string\n}  // namespace m1une\n\n\n#line 1 \"string/palindrome_lexicographical_order.hpp\"\
    \n\n\n\n#line 9 \"string/palindrome_lexicographical_order.hpp\"\n\n#line 13 \"\
    string/palindrome_lexicographical_order.hpp\"\n\nnamespace m1une {\nnamespace\
    \ string {\n\n// Indexes the distinct nonempty palindromic substrings of one sequence.\n\
    template <\n    class Sequence = std::string,\n    int AlphabetSize = 26,\n  \
    \  int FirstCharacter = 'a'\n>\nstruct PalindromeLexicographicalOrder {\n    static_assert(0\
    \ < AlphabetSize);\n\n    using eertree_type = Eertree<AlphabetSize, FirstCharacter>;\n\
    \    using node_id = typename eertree_type::node_id;\n\n   private:\n    Sequence\
    \ _sequence;\n    eertree_type _eertree;\n    std::vector<node_id> _nodes_in_order;\n\
    \    std::vector<int> _order_of_node;\n\n    template <class Symbol>\n    static\
    \ int symbol_index(const Symbol& symbol) {\n        int index = detail::symbol_code<FirstCharacter>(symbol)\
    \ - FirstCharacter;\n        assert(0 <= index && index < AlphabetSize);\n   \
    \     return index;\n    }\n\n    void build_order() {\n        const int node_count\
    \ = _eertree.node_count();\n        std::vector<std::vector<node_id>> suffix_children(node_count);\n\
    \        for (node_id id = 0; id < node_count; id++) {\n            if (id ==\
    \ eertree_type::odd_root) continue;\n            suffix_children[_eertree.node(id).suffix_link].push_back(id);\n\
    \        }\n\n        std::vector<int> enter(node_count);\n        std::vector<int>\
    \ leave(node_count);\n        std::vector<std::pair<node_id, bool>> stack;\n \
    \       stack.reserve(2 * node_count);\n        stack.emplace_back(eertree_type::odd_root,\
    \ false);\n        int timer = 0;\n        while (!stack.empty()) {\n        \
    \    auto [id, exiting] = stack.back();\n            stack.pop_back();\n     \
    \       if (exiting) {\n                leave[id] = timer;\n                continue;\n\
    \            }\n\n            enter[id] = timer++;\n            stack.emplace_back(id,\
    \ true);\n            const auto& children = suffix_children[id];\n          \
    \  for (int i = int(children.size()) - 1; i >= 0; i--) {\n                stack.emplace_back(children[i],\
    \ false);\n            }\n        }\n\n        std::vector<int> suffixes = suffix_array(_sequence);\n\
    \        std::vector<int> suffix_rank(_sequence.size());\n        for (int rank\
    \ = 0; rank < int(suffixes.size()); rank++) {\n            suffix_rank[suffixes[rank]]\
    \ = rank;\n        }\n\n        _nodes_in_order.resize(_eertree.size());\n   \
    \     for (int i = 0; i < _eertree.size(); i++) {\n            _nodes_in_order[i]\
    \ = i + 2;\n        }\n\n        auto is_ancestor = [&](node_id ancestor, node_id\
    \ descendant) {\n            return\n                enter[ancestor] <= enter[descendant]\
    \ &&\n                leave[descendant] <= leave[ancestor];\n        };\n    \
    \    std::sort(\n            _nodes_in_order.begin(),\n            _nodes_in_order.end(),\n\
    \            [&](node_id first, node_id second) {\n                if (first ==\
    \ second) return false;\n\n                // A palindromic prefix is also a palindromic\
    \ suffix, so prefix\n                // cases are exactly the ancestor cases in\
    \ the suffix-link tree.\n                if (is_ancestor(first, second)) return\
    \ true;\n                if (is_ancestor(second, first)) return false;\n\n   \
    \             // Otherwise the first mismatch occurs inside both substrings,\n\
    \                // and the ranks of representative suffixes give their order.\n\
    \                int first_start = _eertree.first_occurrence(first).first;\n \
    \               int second_start = _eertree.first_occurrence(second).first;\n\
    \                return suffix_rank[first_start] < suffix_rank[second_start];\n\
    \            }\n        );\n\n        _order_of_node.assign(node_count, -1);\n\
    \        for (int order = 0; order < size(); order++) {\n            _order_of_node[_nodes_in_order[order]]\
    \ = order;\n        }\n    }\n\n   public:\n    PalindromeLexicographicalOrder()\
    \ : _order_of_node(2, -1) {}\n\n    explicit PalindromeLexicographicalOrder(const\
    \ Sequence& sequence)\n        : _sequence(sequence), _eertree(_sequence) {\n\
    \        build_order();\n    }\n\n    explicit PalindromeLexicographicalOrder(Sequence&&\
    \ sequence)\n        : _sequence(std::move(sequence)), _eertree(_sequence) {\n\
    \        build_order();\n    }\n\n    int size() const {\n        return int(_nodes_in_order.size());\n\
    \    }\n\n    bool empty() const {\n        return _nodes_in_order.empty();\n\
    \    }\n\n    int text_length() const {\n        return int(_sequence.size());\n\
    \    }\n\n    const Sequence& sequence() const {\n        return _sequence;\n\
    \    }\n\n    const eertree_type& eertree() const {\n        return _eertree;\n\
    \    }\n\n    const std::vector<node_id>& nodes_in_order() const {\n        return\
    \ _nodes_in_order;\n    }\n\n    int order_of_node(node_id id) const {\n     \
    \   assert(2 <= id && id < _eertree.node_count());\n        return _order_of_node[id];\n\
    \    }\n\n    node_id node_by_order(int order) const {\n        assert(0 <= order\
    \ && order < size());\n        return _nodes_in_order[order];\n    }\n\n    template\
    \ <class Palindrome>\n    node_id find(const Palindrome& input) const {\n    \
    \    const auto& palindrome = detail::symbols(input);\n        const int length\
    \ = int(palindrome.size());\n        if (length == 0) return eertree_type::null_node;\n\
    \        for (int i = 0; i < length / 2; i++) {\n            if (palindrome[i]\
    \ != palindrome[length - 1 - i]) {\n                return eertree_type::null_node;\n\
    \            }\n        }\n\n        node_id id =\n            length & 1 ? eertree_type::odd_root\
    \ : eertree_type::even_root;\n        for (int i = (length - 1) / 2; i >= 0; i--)\
    \ {\n            int symbol = symbol_index(palindrome[i]);\n            id = _eertree.node(id).next[symbol];\n\
    \            if (id == eertree_type::null_node) return id;\n        }\n      \
    \  return id;\n    }\n\n    template <class Palindrome>\n    bool contains(const\
    \ Palindrome& palindrome) const {\n        return find(palindrome) != eertree_type::null_node;\n\
    \    }\n\n    template <class Palindrome>\n    int order_of_palindrome(const Palindrome&\
    \ palindrome) const {\n        node_id id = find(palindrome);\n        return\
    \ id == eertree_type::null_node ? -1 : order_of_node(id);\n    }\n\n    std::pair<int,\
    \ int> representative_occurrence(int order) const {\n        return _eertree.first_occurrence(node_by_order(order));\n\
    \    }\n\n    Sequence palindrome(int order) const {\n        auto [left, right]\
    \ = representative_occurrence(order);\n        return Sequence(_sequence.begin()\
    \ + left, _sequence.begin() + right);\n    }\n\n    Sequence kth(int order) const\
    \ {\n        return palindrome(order);\n    }\n};\n\n}  // namespace string\n\
    }  // namespace m1une\n\n\n#line 1 \"string/palindrome_partition.hpp\"\n\n\n\n\
    #line 7 \"string/palindrome_partition.hpp\"\n\n#line 9 \"string/palindrome_partition.hpp\"\
    \n\nnamespace m1une::string {\n\nnamespace detail {\n\ntemplate <int A, int F>\n\
    std::vector<int> partition_rows(const Eertree<A, F>& tree, std::vector<int>* previous)\
    \ {\n    const int n = tree.text_length();\n    std::vector<int> dp(n + 1), best(tree.node_count());\n\
    \    if (previous) previous->resize(n + 1);\n    for (int i = 1; i <= n; ++i)\
    \ {\n        dp[i] = i + 1;\n        int v = tree.longest_suffix_node(i);\n  \
    \      while (tree.node(v).length > 0) {\n            const auto& node = tree.node(v);\n\
    \            int next = node.series_link, link = node.suffix_link;\n         \
    \   // The shortest member has length len[next] + diff. The remaining\n      \
    \      // cuts are exactly those cached for link at prefix i - diff.\n       \
    \     int j = i - tree.node(next).length - node.diff;\n            if (node.diff\
    \ == tree.node(link).diff && dp[best[link]] < dp[j]) j = best[link];\n       \
    \     best[v] = j;\n            if (dp[j] + 1 < dp[i]) {\n                dp[i]\
    \ = dp[j] + 1;\n                if (previous) (*previous)[i] = j;\n          \
    \  }\n            v = next;\n        }\n    }\n    return dp;\n}\n\n}  // namespace\
    \ detail\n\ntemplate <int A, int F>\nstd::vector<int> minimum_palindrome_partition_dp(const\
    \ Eertree<A, F>& tree) {\n    return detail::partition_rows(tree, nullptr);\n\
    }\n\ntemplate <int A = 26, int F = 'a', class Sequence>\nstd::vector<int> minimum_palindrome_partition_dp(const\
    \ Sequence& text) {\n    return minimum_palindrome_partition_dp(Eertree<A, F>(text));\n\
    }\n\ntemplate <int A, int F>\nint minimum_palindrome_partition_count(const Eertree<A,\
    \ F>& tree) {\n    return minimum_palindrome_partition_dp(tree).back();\n}\n\n\
    template <int A = 26, int F = 'a', class Sequence>\nint minimum_palindrome_partition_count(const\
    \ Sequence& text) {\n    return minimum_palindrome_partition_dp<A, F>(text).back();\n\
    }\n\ntemplate <int A, int F>\nstd::vector<std::pair<int, int>> minimum_palindrome_partition(const\
    \ Eertree<A, F>& tree) {\n    std::vector<int> previous;\n    detail::partition_rows(tree,\
    \ &previous);\n    std::vector<std::pair<int, int>> parts;\n    for (int i = tree.text_length();\
    \ i > 0; i = previous[i]) parts.emplace_back(previous[i], i);\n    std::reverse(parts.begin(),\
    \ parts.end());\n    return parts;\n}\n\ntemplate <int A = 26, int F = 'a', class\
    \ Sequence>\nstd::vector<std::pair<int, int>> minimum_palindrome_partition(const\
    \ Sequence& text) {\n    return minimum_palindrome_partition(Eertree<A, F>(text));\n\
    }\n\n}  // namespace m1une::string\n\n\n#line 1 \"string/prefix_substring_lcs.hpp\"\
    \n\n\n\n#line 9 \"string/prefix_substring_lcs.hpp\"\n\nnamespace m1une {\nnamespace\
    \ string {\n\n// Answers LCS-length queries between a prefix of the first sequence\
    \ and a\n// substring of the second sequence. Queries are evaluated as one offline\
    \ batch.\ntemplate <class FirstSequence, class SecondSequence>\nclass PrefixSubstringLcs\
    \ {\n   private:\n    struct Query {\n        int first_prefix;\n        int second_left;\n\
    \        int second_right;\n    };\n\n    FirstSequence _first;\n    SecondSequence\
    \ _second;\n    std::vector<Query> _queries;\n\n   public:\n    PrefixSubstringLcs(FirstSequence\
    \ first, SecondSequence second)\n        : _first(std::move(first)), _second(std::move(second))\
    \ {}\n\n    int first_size() const {\n        return int(_first.size());\n   \
    \ }\n\n    int second_size() const {\n        return int(_second.size());\n  \
    \  }\n\n    int query_count() const {\n        return int(_queries.size());\n\
    \    }\n\n    bool empty() const {\n        return _queries.empty();\n    }\n\n\
    \    void reserve(int query_capacity) {\n        assert(0 <= query_capacity);\n\
    \        _queries.reserve(query_capacity);\n    }\n\n    void clear() {\n    \
    \    _queries.clear();\n    }\n\n    // Adds LCS(first[0..first_prefix), second[second_left..second_right))\
    \ and\n    // returns its insertion-order ID.\n    int add_query(int first_prefix,\
    \ int second_left, int second_right) {\n        assert(0 <= first_prefix && first_prefix\
    \ <= first_size());\n        assert(0 <= second_left && second_left <= second_right);\n\
    \        assert(second_right <= second_size());\n        const int id = query_count();\n\
    \        _queries.push_back(Query{first_prefix, second_left, second_right});\n\
    \        return id;\n    }\n\n    std::vector<int> calculate() const {\n     \
    \   const int count = query_count();\n        std::vector<int> answers(count,\
    \ 0);\n        // Translate all nonempty queries to the smallest enclosing window.\n\
    \        int first_length = 0, offset = second_size(), end = 0;\n        for (const\
    \ Query& query : _queries) {\n            if (query.first_prefix == 0 || query.second_left\
    \ == query.second_right) continue;\n            first_length = std::max(first_length,\
    \ query.first_prefix);\n            offset = std::min(offset, query.second_left);\n\
    \            end = std::max(end, query.second_right);\n        }\n        if (first_length\
    \ == 0) return answers;\n        const int second_length = end - offset;\n\n \
    \       std::vector<std::vector<int>> queries_by_prefix(first_length + 1);\n \
    \       for (int id = 0; id < count; id++) {\n            const Query& query =\
    \ _queries[id];\n            if (query.first_prefix > 0 &&\n                query.second_left\
    \ < query.second_right) {\n                queries_by_prefix[query.first_prefix].push_back(id);\n\
    \            }\n        }\n\n        // seaweed[j] is the bottom endpoint of the\
    \ seaweed entering at j for\n        // the current prefix of the first sequence.\
    \ -1 denotes the left edge.\n        std::vector<int> seaweed(second_length);\n\
    \        for (int j = 0; j < second_length; j++) seaweed[j] = j;\n\n        std::vector<int>\
    \ heads(second_length + 1, -1);\n        std::vector<int> next(count, -1);\n \
    \       std::vector<int> fenwick(second_length + 1, 0);\n\n        for (int i\
    \ = 0; i < first_length; i++) {\n            int displaced = -1;\n           \
    \ for (int j = 0; j < second_length; j++) {\n                if (_first[i] ==\
    \ _second[offset + j] || seaweed[j] < displaced) {\n                    std::swap(seaweed[j],\
    \ displaced);\n                }\n            }\n\n            const std::vector<int>&\
    \ prefix_queries = queries_by_prefix[i + 1];\n            if (prefix_queries.empty())\
    \ continue;\n\n            std::fill(heads.begin(), heads.end(), -1);\n      \
    \      for (int id : prefix_queries) {\n                const int right = _queries[id].second_right\
    \ - offset;\n                next[id] = heads[right];\n                heads[right]\
    \ = id;\n            }\n            std::fill(fenwick.begin(), fenwick.end(),\
    \ 0);\n\n            int inserted = 0;\n            for (int right = 1; right\
    \ <= second_length; right++) {\n                const int endpoint = seaweed[right\
    \ - 1];\n                if (endpoint >= 0) {\n                    inserted++;\n\
    \                    for (int position = endpoint + 1;\n                     \
    \    position <= second_length;\n                         position += position\
    \ & -position) {\n                        fenwick[position]++;\n             \
    \       }\n                }\n\n                for (int id = heads[right]; id\
    \ != -1; id = next[id]) {\n                    const int left = _queries[id].second_left\
    \ - offset;\n                    int below_left = 0;\n                    for\
    \ (int position = left; position > 0;\n                         position -= position\
    \ & -position) {\n                        below_left += fenwick[position];\n \
    \                   }\n                    const int crossing = inserted - below_left;\n\
    \                    answers[id] = (right - left) - crossing;\n              \
    \  }\n            }\n        }\n        return answers;\n    }\n};\n\ntemplate\
    \ <class FirstSequence, class SecondSequence>\nPrefixSubstringLcs(FirstSequence&&,\
    \ SecondSequence&&)\n    -> PrefixSubstringLcs<\n        std::decay_t<FirstSequence>,\n\
    \        std::decay_t<SecondSequence>\n    >;\n\n}  // namespace string\n}  //\
    \ namespace m1une\n\n\n#line 1 \"string/range_longest_palindrome.hpp\"\n\n\n\n\
    #line 11 \"string/range_longest_palindrome.hpp\"\n\n#line 14 \"string/range_longest_palindrome.hpp\"\
    \n\nnamespace m1une::string {\n\nclass RangeLongestPalindrome {\n    // Palindromic\
    \ suffix lengths, grouped by equal differences. A group\n    // represents length,\
    \ length-step, ... down to base. At base we\n    // continue in the series at\
    \ next, possibly partway through it.\n    struct Series {\n        int length\
    \ = 0, step = 0, base = 0, next = 0, table = 0;\n    };\n\n    class Suffixes\
    \ {\n        // The step is the least period p. A border of length >= 2p\n   \
    \     // still has least period p, so changing step cuts the length\n        //\
    \ below 2/3 of the old one. Share a directory within a bucket.\n        static\
    \ constexpr int digits = (std::numeric_limits<int>::digits - 1) / 5;\n       \
    \ using Directory = std::array<int, digits>;\n        std::vector<Series> groups;\n\
    \        std::vector<Directory> jumps;\n\n        static int bucket(int length)\
    \ {\n            return length ? (int(std::bit_width(unsigned(length))) - 1) /\
    \ 5 : 0;\n        }\n\n        void set(int id, int length, int step, int base,\
    \ int next) {\n            int table = groups[next].table;\n            int high\
    \ = bucket(base), low = bucket(groups[next].base);\n            if (high > low)\
    \ {\n                Directory row = jumps[table];\n                // Slot j\
    \ skips all bases at or above 32^(j+1).\n                for (int j = low; j <\
    \ high; ++j) row[j] = next;\n                table = int(jumps.size());\n    \
    \            jumps.push_back(row);\n            }\n            groups[id] = {length,\
    \ step, base, next, table};\n        }\n\n        // Find the first base below\
    \ limit. Skip all higher buckets\n        // at once, leaving only a bounded number\
    \ of groups.\n        int locate(int id, int limit) const {\n            int b\
    \ = bucket(limit);\n            if (b < digits) {\n                int jump =\
    \ jumps[groups[id].table][b];\n                if (jump) id = jump;\n        \
    \    }\n            while (groups[id].base >= limit) id = groups[id].next;\n \
    \           return id;\n        }\n\n       public:\n        Suffixes(const std::vector<int>&\
    \ lengths, bool reverse)\n            : groups(lengths.size() / 2 + 1), jumps(1)\
    \ {\n            int n = int(lengths.size() / 2);\n            // Centers are\
    \ doubled. Once a center expires it can never\n            // end a palindrome\
    \ again, so both cursors only move right.\n            int first = 1, second =\
    \ 2;\n            for (int r = 1; r <= n; ++r) {\n                auto expired\
    \ = [&](int c) {\n                    return -lengths[reverse ? 2 * n - c : c]\
    \ < 2 * r - c;\n                };\n                while (expired(first)) ++first;\n\
    \                second = std::max(second, first + 1);\n                while\
    \ (second < 2 * r && expired(second)) ++second;\n                int length =\
    \ 2 * r - first, shorter = 2 * r - second;\n                int step = length\
    \ - shorter;\n                // The second suffix is also a prefix of the longest.\n\
    \                // Reuse its already indexed occurrence ending at r-step.\n \
    \               int id = shorter ? locate(r - step, shorter) : 0;\n          \
    \      const Series& s = groups[id];\n                if (step == s.step) {\n\
    \                    set(r, length, step, s.base, s.next);\n                }\
    \ else {\n                    set(r, length, step, shorter, id);\n           \
    \     }\n            }\n        }\n\n        int longest(int r, int limit) const\
    \ {\n            if (groups[r].length <= limit) return groups[r].length;\n   \
    \         const Series& s = groups[locate(r, limit)];\n            return s.base\
    \ + (limit - s.base) / s.step * s.step;\n        }\n    };\n\n    // At doubled\
    \ center c = left + right, store the negative maximum\n    // length. The leftmost\
    \ minimum gives the tie-breaking rule for free.\n    ds::LinearRMQ<int> centers;\n\
    \    Suffixes suffix, prefix;\n\n    static std::vector<int> lengths(ManacherResult\
    \ radii) {\n        int n = radii.size();\n        assert(n <= std::numeric_limits<int>::max()\
    \ / 2 && int(radii.even.size()) == n);\n        std::vector<int> result(2 * n);\n\
    \        for (int i = 0; i < n; ++i) {\n            result[2 * i] = -2 * radii.even[i];\n\
    \            result[2 * i + 1] = 1 - 2 * radii.odd[i];\n        }\n        return\
    \ result;\n    }\n\n   public:\n    template <class Sequence>\n    explicit RangeLongestPalindrome(const\
    \ Sequence& text)\n        : RangeLongestPalindrome(manacher(text)) {}\n\n   \
    \ explicit RangeLongestPalindrome(ManacherResult radii)\n        : centers(lengths(std::move(radii))),\n\
    \          suffix(centers.values(), false),\n          prefix(centers.values(),\
    \ true) {}\n\n    int size() const { return centers.size() / 2; }\n\n    bool\
    \ is_palindrome(int l, int r) const {\n        assert(0 <= l && l <= r && r <=\
    \ size());\n        return l == r || -centers.values()[l + r] >= r - l;\n    }\n\
    \n    std::pair<int, int> longest(int l, int r) const {\n        assert(0 <= l\
    \ && l <= r && r <= size());\n        if (is_palindrome(l, r)) return {l, r};\n\
    \        int a = prefix.longest(size() - l, r - l), b = suffix.longest(r, r -\
    \ l);\n        // Between these two centers every maximal palindrome fits.\n \
    \       // Extending past either boundary would give a longer prefix/suffix.\n\
    \        int left = 2 * l + a, right = 2 * r - b;\n        if (left + 1 < right)\
    \ {\n            int c = centers.argmin(left + 1, right);\n            int len\
    \ = -centers.values()[c];\n            if (len > a && len >= b) return {(c - len)\
    \ / 2, (c + len) / 2};\n        }\n        return a >= b ? std::pair(l, l + a)\
    \ : std::pair(r - b, r);\n    }\n};\n\n}  // namespace m1une::string\n\n\n#line\
    \ 1 \"string/rolling_hash.hpp\"\n\n\n\n#line 6 \"string/rolling_hash.hpp\"\n#include\
    \ <concepts>\n#line 10 \"string/rolling_hash.hpp\"\n\nnamespace m1une {\nnamespace\
    \ string {\n\n// Standard Rolling Hash for static strings.\n// Precomputes hashes\
    \ to answer substring queries in O(1).\n// Provides advanced operations like LCP,\
    \ lexicographical comparison, and string repetition in O(log N).\ntemplate <long\
    \ long Base = 10007, long long Mod = (1LL << 61) - 1>\nstruct RollingHash {\n\
    \    std::string s;\n    std::vector<long long> hash;\n    std::vector<long long>\
    \ power;\n\n    RollingHash() : RollingHash(std::string()) {}\n\n    // Constructs\
    \ the rolling hash table for the given string.\n    explicit RollingHash(const\
    \ std::string& str) : s(str) {\n        int n = s.size();\n        hash.assign(n\
    \ + 1, 0);\n        power.assign(n + 1, 1);\n        for (int i = 0; i < n; ++i)\
    \ {\n            // Use __int128_t to prevent overflow during multiplication\n\
    \            hash[i + 1] = (static_cast<__int128_t>(hash[i]) * Base + static_cast<unsigned\
    \ char>(s[i])) % Mod;\n            power[i + 1] = (static_cast<__int128_t>(power[i])\
    \ * Base) % Mod;\n        }\n    }\n\n    // Returns the hash of the substring\
    \ S[l..r) in O(1).\n    long long get(int l, int r) const {\n        assert(0\
    \ <= l && l <= r && r <= int(s.size()));\n        long long res = hash[r] - (static_cast<__int128_t>(hash[l])\
    \ * power[r - l]) % Mod;\n        if (res < 0) res += Mod;\n        return res;\n\
    \    }\n\n    // Returns the hash of the concatenated substrings S[l1..r1) and\
    \ S[l2..r2).\n    long long concat(int l1, int r1, int l2, int r2) const {\n \
    \       long long h1 = get(l1, r1);\n        long long h2 = get(l2, r2);\n   \
    \     return combine(h1, h2, power[r2 - l2]);\n    }\n\n    // Calculates the\
    \ Longest Common Prefix (LCP) length of S[l1..r1) and S[l2..r2) in O(log N).\n\
    \    int lcp(int l1, int r1, int l2, int r2) const {\n        int len = std::min(r1\
    \ - l1, r2 - l2);\n        int low = 0, high = len + 1;\n        while (high -\
    \ low > 1) {\n            int mid = low + (high - low) / 2;\n            if (get(l1,\
    \ l1 + mid) == get(l2, l2 + mid)) {\n                low = mid;\n            }\
    \ else {\n                high = mid;\n            }\n        }\n        return\
    \ low;\n    }\n\n    // Lexicographically compares S[l1..r1) and S[l2..r2) in\
    \ O(log N).\n    // Returns -1 if S[l1..r1) < S[l2..r2), 0 if equal, and 1 if\
    \ S[l1..r1) > S[l2..r2).\n    int compare(int l1, int r1, int l2, int r2) const\
    \ {\n        int l = lcp(l1, r1, l2, r2);\n        bool end1 = (l1 + l == r1);\n\
    \        bool end2 = (l2 + l == r2);\n        if (end1 && end2) return 0;\n  \
    \      if (end1) return -1;\n        if (end2) return 1;\n        return std::char_traits<char>::lt(s[l1\
    \ + l], s[l2 + l]) ? -1 : 1;\n    }\n\n    // Returns the hash of the substring\
    \ S[l..r) repeated 'k' times.\n    long long repeat(int l, int r, long long k)\
    \ const {\n        long long h = get(l, r);\n        long long p = power[r - l];\n\
    \        return repeat_hash(h, p, k);\n    }\n\n    // --- Static Helpers for\
    \ dynamic processing and Monoid integration ---\n\n    // Computes the hash of\
    \ a single string in O(N) time and O(1) space.\n    static long long compute_hash(const\
    \ std::string& str) {\n        long long h = 0;\n        for (unsigned char c\
    \ : str) {\n            h = (static_cast<__int128_t>(h) * Base + c) % Mod;\n \
    \       }\n        return h;\n    }\n\n    // Combines two hashes. Equivalent\
    \ to concatenating string 'b' to the right of string 'a'.\n    static constexpr\
    \ long long combine(long long h1, long long h2, long long base_power2) {\n   \
    \     return (static_cast<__int128_t>(h1) * base_power2 + h2) % Mod;\n    }\n\n\
    \    // Returns the hash of a string (with hash 'h' and base_power 'p') repeated\
    \ 'k' times.\n    static constexpr long long repeat_hash(long long h, long long\
    \ p, long long k) {\n        long long res_h = 0;\n        long long res_p = 1;\n\
    \        long long cur_h = h;\n        long long cur_p = p;\n        while (k\
    \ > 0) {\n            if (k & 1) {\n                res_h = combine(res_h, cur_h,\
    \ cur_p);\n                res_p = (static_cast<__int128_t>(res_p) * cur_p) %\
    \ Mod;\n            }\n            cur_h = combine(cur_h, cur_h, cur_p);\n   \
    \         cur_p = (static_cast<__int128_t>(cur_p) * cur_p) % Mod;\n          \
    \  k >>= 1;\n        }\n        return res_h;\n    }\n\n    // Creates the state\
    \ pair {hash_value, base_power} for a single character.\n    static constexpr\
    \ std::pair<long long, long long> make_single(std::same_as<char> auto c) {\n \
    \       return make_single(static_cast<unsigned char>(c));\n    }\n\n    static\
    \ constexpr std::pair<long long, long long> make_single(long long c) {\n     \
    \   return {c % Mod, Base % Mod};\n    }\n};\n\n}  // namespace string\n}  //\
    \ namespace m1une\n\n\n#line 1 \"string/runs.hpp\"\n\n\n\n#line 5 \"string/runs.hpp\"\
    \n#include <set>\n#line 10 \"string/runs.hpp\"\n\n#line 13 \"string/runs.hpp\"\
    \n\nnamespace m1une {\nnamespace string {\n\nstruct Run {\n    int period;\n \
    \   int left;\n    int right;\n\n    bool operator==(const Run&) const = default;\n\
    };\n\nnamespace internal {\n\ninline std::vector<Run> byte_runs(const std::string&\
    \ s) {\n    int n = int(s.size());\n    if (n < 2) return {};\n    LongestCommonExtension\
    \ forward(s), backward(std::string(s.rbegin(), s.rend()));\n    std::vector<Run>\
    \ runs;\n    std::vector<int> stack;\n    for (int pass = 0; pass < 2; ++pass)\
    \ {\n        // Reverse the alphabet, keeping the empty suffix smallest.\n   \
    \     std::vector<int> inverse;\n        if (pass) {\n            std::string\
    \ reversed = s;\n            for (char& c : reversed) c = char(255 - static_cast<unsigned\
    \ char>(c));\n            auto sa = suffix_array(reversed);\n            inverse.resize(n);\n\
    \            for (int i = 0; i < n; ++i) inverse[sa[i]] = i;\n        }\n    \
    \    const auto& rank = pass ? inverse : forward.rank();\n        stack.clear();\n\
    \        for (int i = n - 1; i >= 0; --i) {\n            // The next smaller suffix\
    \ bounds the longest Lyndon word at i.\n            while (!stack.empty() && rank[stack.back()]\
    \ > rank[i]) stack.pop_back();\n            int j = stack.empty() ? n : stack.back();\n\
    \            stack.push_back(i);\n            int period = j - i;\n          \
    \  int left = backward.longest_common_extension(n - i, n - j);\n            if\
    \ (left >= period) continue;  // Already covered one period earlier.\n       \
    \     int right = forward.longest_common_extension(i, j);\n            if (left\
    \ + right >= period) runs.push_back({period, i - left, j + right});\n        }\n\
    \    }\n    // Stable radix sort preserves the public (period, left, right) order.\n\
    \    std::vector<Run> tmp(runs.size());\n    std::vector<int> count(n + 2);\n\
    \    for (auto key : {&Run::right, &Run::left, &Run::period}) {\n        std::fill(count.begin(),\
    \ count.end(), 0);\n        for (const auto& run : runs) ++count[run.*key + 1];\n\
    \        for (int i = 1; i <= n; ++i) count[i] += count[i - 1];\n        for (const\
    \ auto& run : runs) tmp[count[run.*key]++] = run;\n        tmp.swap(runs);\n \
    \   }\n    runs.erase(std::unique(runs.begin(), runs.end()), runs.end());\n  \
    \  return runs;\n}\n\ntemplate <class Sequence>\nclass RunEnumerator {\n   private:\n\
    \    const Sequence& _sequence;\n    int _size;\n    std::vector<std::vector<std::pair<int,\
    \ int>>> _candidates;\n\n    template <class Access>\n    static std::vector<int>\
    \ z_algorithm(int length, Access access) {\n        std::vector<int> z(length\
    \ + 1, 0);\n        if (length == 0) return z;\n        z[0] = length;\n     \
    \   int left = 0;\n        int right = 0;\n        for (int i = 1; i < length;\
    \ i++) {\n            if (i < right) z[i] = std::min(right - i, z[i - left]);\n\
    \            while (\n                i + z[i] < length &&\n                access(z[i])\
    \ == access(i + z[i])\n            ) {\n                z[i]++;\n            }\n\
    \            if (right < i + z[i]) {\n                left = i;\n            \
    \    right = i + z[i];\n            }\n        }\n        return z;\n    }\n\n\
    \    decltype(auto) element(int index, bool reversed) const {\n        int original_index\
    \ = reversed ? _size - 1 - index : index;\n        return _sequence[original_index];\n\
    \    }\n\n    void add_candidate(int period, int left, int right, bool reversed)\
    \ {\n        if (reversed) {\n            left = _size - left;\n            right\
    \ = _size - right;\n            std::swap(left, right);\n        }\n        _candidates[period].emplace_back(left,\
    \ right);\n    }\n\n    void collect(int range_left, int range_right, int phase,\
    \ bool reversed) {\n        if (range_right - range_left <= 1) return;\n     \
    \   int middle = (range_left + range_right + phase) / 2;\n        collect(range_left,\
    \ middle, phase, reversed);\n        collect(middle, range_right, phase, reversed);\n\
    \n        int left_length = middle - range_left;\n        int right_length = range_right\
    \ - middle;\n        std::vector<int> left_z = z_algorithm(left_length, [&](int\
    \ index) -> decltype(auto) {\n            return element(middle - 1 - index, reversed);\n\
    \        });\n\n        int combined_length = right_length + range_right - range_left;\n\
    \        std::vector<int> right_z = z_algorithm(combined_length, [&](int index)\
    \ -> decltype(auto) {\n            if (index < right_length) return element(middle\
    \ + index, reversed);\n            return element(range_left + index - right_length,\
    \ reversed);\n        });\n\n        for (int start = middle - 1; start >= range_left;\
    \ start--) {\n            int period = middle - start;\n            int extend_left\
    \ = std::min(start - range_left, left_z[period]);\n            int extend_right\
    \ = std::min(\n                range_right - middle,\n                right_z[range_right\
    \ - range_left - period]\n            );\n            int left = start - extend_left;\n\
    \            int right = middle + extend_right;\n            if (right - left\
    \ >= 2 * period) {\n                add_candidate(period, left, right, reversed);\n\
    \            }\n        }\n    }\n\n   public:\n    explicit RunEnumerator(const\
    \ Sequence& sequence)\n        : _sequence(sequence),\n          _size(int(sequence.size())),\n\
    \          _candidates(_size / 2 + 1) {}\n\n    std::vector<Run> enumerate() {\n\
    \        collect(0, _size, 0, true);\n        collect(0, _size, 1, false);\n\n\
    \        std::set<std::pair<int, int>> used_intervals;\n        std::vector<Run>\
    \ result;\n        for (int period = 1; period <= _size / 2; period++) {\n   \
    \         std::vector<std::pair<int, int>>& candidates = _candidates[period];\n\
    \            std::sort(\n                candidates.begin(),\n               \
    \ candidates.end(),\n                [](const auto& first, const auto& second)\
    \ {\n                    if (first.first != second.first) {\n                \
    \        return first.first < second.first;\n                    }\n         \
    \           return first.second > second.second;\n                }\n        \
    \    );\n\n            int farthest_right = -1;\n            for (const auto&\
    \ interval : candidates) {\n                if (interval.second <= farthest_right)\
    \ continue;\n                farthest_right = interval.second;\n             \
    \   if (!used_intervals.insert(interval).second) continue;\n                result.push_back(Run{period,\
    \ interval.first, interval.second});\n            }\n        }\n        return\
    \ result;\n    }\n};\n\n}  // namespace internal\n\n// Returns all runs as (minimum\
    \ period, maximal half-open interval),\n// sorted lexicographically by (period,\
    \ left, right).\ntemplate <class Sequence>\nstd::vector<Run> enumerate_runs(const\
    \ Sequence& sequence) {\n    const auto& s = detail::symbols(sequence);\n    using\
    \ T = std::remove_cvref_t<decltype(s[0])>;\n    if constexpr (std::is_integral_v<T>\
    \ && sizeof(T) == 1) {\n        if constexpr (std::is_same_v<std::remove_cvref_t<decltype(s)>,\
    \ std::string>) {\n            return internal::byte_runs(s);\n        } else\
    \ {\n            std::string bytes(s.size(), '\\0');\n            for (int i =\
    \ 0; i < int(s.size()); ++i) bytes[i] = char(s[i]);\n            return internal::byte_runs(bytes);\n\
    \        }\n    } else {\n        return internal::RunEnumerator(s).enumerate();\n\
    \    }\n}\n\n}  // namespace string\n}  // namespace m1une\n\n\n#line 1 \"string/string_hash.hpp\"\
    \n\n\n\n#line 8 \"string/string_hash.hpp\"\n\nnamespace m1une {\nnamespace string\
    \ {\n\nstruct StringHash {\n    std::uint32_t first;\n    std::uint32_t second;\n\
    \    std::uint32_t first_power;\n    std::uint32_t second_power;\n    std::size_t\
    \ length;\n\n    friend constexpr bool operator==(const StringHash& left, const\
    \ StringHash& right) {\n        return left.length == right.length && left.first\
    \ == right.first && left.second == right.second;\n    }\n};\n\nnamespace string_hash_detail\
    \ {\n\ninline constexpr std::uint64_t first_mod = 1'000'000'007;\ninline constexpr\
    \ std::uint64_t second_mod = 1'000'000'009;\ninline constexpr std::uint64_t base\
    \ = 911'382'323;\n\n}  // namespace string_hash_detail\n\n// Computes a double\
    \ polynomial hash. Bytes are interpreted as unsigned.\nconstexpr StringHash hash_string(std::string_view\
    \ value) {\n    using namespace string_hash_detail;\n    std::uint64_t first =\
    \ 0;\n    std::uint64_t second = 0;\n    std::uint64_t first_power = 1;\n    std::uint64_t\
    \ second_power = 1;\n    for (char character : value) {\n        std::uint64_t\
    \ symbol = static_cast<unsigned char>(character) + std::uint64_t(1);\n       \
    \ first = (first * base + symbol) % first_mod;\n        second = (second * base\
    \ + symbol) % second_mod;\n        first_power = first_power * base % first_mod;\n\
    \        second_power = second_power * base % second_mod;\n    }\n    return StringHash{\n\
    \        static_cast<std::uint32_t>(first),\n        static_cast<std::uint32_t>(second),\n\
    \        static_cast<std::uint32_t>(first_power),\n        static_cast<std::uint32_t>(second_power),\n\
    \        value.size(),\n    };\n}\n\nconstexpr StringHash hash_string(const std::string&\
    \ value) {\n    return hash_string(std::string_view(value));\n}\n\nconstexpr StringHash\
    \ hash_string(const char* value) {\n    return hash_string(std::string_view(value));\n\
    }\n\n// Returns the hash of the concatenation represented by `left` and `right`.\n\
    constexpr StringHash concat_string_hash(const StringHash& left, const StringHash&\
    \ right) {\n    using namespace string_hash_detail;\n    return StringHash{\n\
    \        static_cast<std::uint32_t>((std::uint64_t(left.first) * right.first_power\
    \ + right.first) % first_mod),\n        static_cast<std::uint32_t>((std::uint64_t(left.second)\
    \ * right.second_power + right.second) % second_mod),\n        static_cast<std::uint32_t>(std::uint64_t(left.first_power)\
    \ * right.first_power % first_mod),\n        static_cast<std::uint32_t>(std::uint64_t(left.second_power)\
    \ * right.second_power % second_mod),\n        left.length + right.length,\n \
    \   };\n}\n\n// Hash adapter for std::unordered_map and std::unordered_set.\n\
    struct StringHasher {\n    using is_transparent = void;\n\n    constexpr std::size_t\
    \ operator()(std::string_view value) const {\n        return operator()(hash_string(value));\n\
    \    }\n\n    constexpr std::size_t operator()(const std::string& value) const\
    \ {\n        return operator()(std::string_view(value));\n    }\n\n    constexpr\
    \ std::size_t operator()(const char* value) const {\n        return operator()(std::string_view(value));\n\
    \    }\n\n    constexpr std::size_t operator()(const StringHash& value) const\
    \ {\n        std::uint64_t combined = (std::uint64_t(value.first) << 32) | value.second;\n\
    \        combined ^= std::uint64_t(value.length) + 0x9e3779b97f4a7c15ULL;\n  \
    \      combined ^= combined >> 30;\n        combined *= 0xbf58476d1ce4e5b9ULL;\n\
    \        combined ^= combined >> 27;\n        combined *= 0x94d049bb133111ebULL;\n\
    \        combined ^= combined >> 31;\n        return static_cast<std::size_t>(combined);\n\
    \    }\n};\n\n}  // namespace string\n}  // namespace m1une\n\n\n#line 1 \"string/substring_search.hpp\"\
    \n\n\n\n#line 7 \"string/substring_search.hpp\"\n\n#line 1 \"ds/wavelet_matrix/wavelet_matrix.hpp\"\
    \n\n\n\n#line 10 \"ds/wavelet_matrix/wavelet_matrix.hpp\"\n#include <optional>\n\
    #line 14 \"ds/wavelet_matrix/wavelet_matrix.hpp\"\n\n#line 1 \"ds/detail/wavelet_matrix_bit_vector.hpp\"\
    \n\n\n\n#line 8 \"ds/detail/wavelet_matrix_bit_vector.hpp\"\n\n#if defined(__AVX2__)\
    \ || defined(__BMI2__)\n#include <immintrin.h>\n#endif\n\nnamespace m1une {\n\
    namespace ds {\nnamespace detail {\n\nstruct WaveletMatrixBitVector {\n    std::vector<std::uint64_t>\
    \ bits;\n    std::vector<int> prefix;\n\n    WaveletMatrixBitVector() = default;\n\
    \n    explicit WaveletMatrixBitVector(int n)\n        : bits(((std::size_t(n)\
    \ + 63) >> 6) + 1, 0),\n          prefix(bits.size(), 0) {}\n\n    // Pack one\
    \ bit from each of at most 64 keys, lowest index first.\n    template <class Word>\n\
    \    static std::uint64_t extract_bits(\n        const Word* values,\n       \
    \ int count,\n        int shift\n    ) {\n        std::uint64_t result = 0;\n\
    \        int i = 0;\n#if defined(__AVX2__)\n        if constexpr (sizeof(Word)\
    \ == 8) {\n            __m128i left = _mm_cvtsi32_si128(63 - shift);\n       \
    \     for (; i + 4 <= count; i += 4) {\n                __m256i data = _mm256_loadu_si256(\n\
    \                    reinterpret_cast<const __m256i*>(values + i)\n          \
    \      );\n                data = _mm256_sll_epi64(data, left);\n            \
    \    int mask = _mm256_movemask_pd(_mm256_castsi256_pd(data));\n             \
    \   result |= std::uint64_t(mask) << i;\n            }\n        } else if constexpr\
    \ (sizeof(Word) == 4) {\n            __m128i left = _mm_cvtsi32_si128(31 - shift);\n\
    \            for (; i + 8 <= count; i += 8) {\n                __m256i data =\
    \ _mm256_loadu_si256(\n                    reinterpret_cast<const __m256i*>(values\
    \ + i)\n                );\n                data = _mm256_sll_epi32(data, left);\n\
    \                int mask = _mm256_movemask_ps(_mm256_castsi256_ps(data));\n \
    \               result |= std::uint64_t(mask) << i;\n            }\n        }\n\
    #endif\n        for (; i < count; i++) {\n            result |= std::uint64_t((values[i]\
    \ >> shift) & Word(1))\n                      << i;\n        }\n        return\
    \ result;\n    }\n\n    void build() {\n        for (std::size_t i = 0; i + 1\
    \ < bits.size(); i++) {\n            prefix[i + 1] = prefix[i] + std::popcount(bits[i]);\n\
    \        }\n    }\n\n    bool get(int p) const {\n        return (bits[std::size_t(p)\
    \ >> 6] >> (p & 63)) & 1;\n    }\n\n    int rank1(int r) const {\n        std::size_t\
    \ word = std::size_t(r) >> 6;\n        int offset = r & 63;\n        int result\
    \ = prefix[word];\n#if defined(__BMI2__)\n        result += std::popcount(\n \
    \           _bzhi_u64(bits[word], static_cast<unsigned int>(offset))\n       \
    \ );\n#else\n        if (offset != 0) {\n            result += std::popcount(\n\
    \                bits[word] & ((std::uint64_t(1) << offset) - 1)\n           \
    \ );\n        }\n#endif\n        return result;\n    }\n};\n\n}  // namespace\
    \ detail\n}  // namespace ds\n}  // namespace m1une\n\n\n#line 16 \"ds/wavelet_matrix/wavelet_matrix.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\n\n// A static wavelet matrix for integral\
    \ values.\ntemplate <std::integral T>\nrequires(!std::same_as<std::remove_cv_t<T>,\
    \ bool>)\nstruct WaveletMatrix {\n    using value_type = T;\n    using unsigned_type\
    \ = std::make_unsigned_t<T>;\n\n   private:\n    static constexpr int value_bit_width\
    \ =\n        std::numeric_limits<unsigned_type>::digits;\n    static constexpr\
    \ unsigned_type sign_mask = [] {\n        if constexpr (std::signed_integral<T>)\
    \ {\n            return unsigned_type(1) << (value_bit_width - 1);\n        }\
    \ else {\n            return unsigned_type(0);\n        }\n    }();\n\n    using\
    \ BitVector = detail::WaveletMatrixBitVector;\n\n    int _n;\n    int _log;\n\
    \    unsigned_type _base;\n    unsigned_type _min_key;\n    unsigned_type _max_key;\n\
    \    std::vector<BitVector> _matrix;\n    std::vector<int> _zero_count;\n\n  \
    \  static unsigned_type encode(T value) {\n        unsigned_type bits;\n     \
    \   if constexpr (std::signed_integral<T>) {\n            bits = std::bit_cast<unsigned_type>(value);\n\
    \        } else {\n            bits = value;\n        }\n        return bits ^\
    \ sign_mask;\n    }\n\n    static T decode(unsigned_type key) {\n        unsigned_type\
    \ bits = key ^ sign_mask;\n        if constexpr (std::signed_integral<T>) {\n\
    \            return std::bit_cast<T>(bits);\n        } else {\n            return\
    \ bits;\n        }\n    }\n\n    bool bit(unsigned_type value, int level) const\
    \ {\n        return (value >> (_log - 1 - level)) & unsigned_type(1);\n    }\n\
    \n    int count_less_encoded(int l, int r, unsigned_type upper) const {\n    \
    \    if (_n == 0 || upper <= _min_key) return 0;\n        if (upper > _max_key)\
    \ return r - l;\n        upper -= _base;\n\n        int result = 0;\n        for\
    \ (int level = 0; level < _log; level++) {\n            int l1 = _matrix[level].rank1(l);\n\
    \            int r1 = _matrix[level].rank1(r);\n            if (bit(upper, level))\
    \ {\n                result += (r - l) - (r1 - l1);\n                l = _zero_count[level]\
    \ + l1;\n                r = _zero_count[level] + r1;\n            } else {\n\
    \                l -= l1;\n                r -= r1;\n            }\n        }\n\
    \        return result;\n    }\n\n   public:\n    WaveletMatrix()\n        : _n(0),\n\
    \          _log(0),\n          _base(0),\n          _min_key(0),\n          _max_key(0)\
    \ {}\n\n    explicit WaveletMatrix(const std::vector<T>& values)\n        : _n(int(values.size())),\n\
    \          _log(0),\n          _base(0),\n          _min_key(0),\n          _max_key(0)\
    \ {\n        std::vector<unsigned_type> current(_n);\n        std::vector<unsigned_type>\
    \ next(_n);\n        for (int i = 0; i < _n; i++) current[i] = encode(values[i]);\n\
    \        if (_n == 0) return;\n\n        _min_key = current[0];\n        _max_key\
    \ = current[0];\n        for (unsigned_type key : current) {\n            if (key\
    \ < _min_key) _min_key = key;\n            if (_max_key < key) _max_key = key;\n\
    \        }\n        // Only rebase the input if doing so eliminates a level. Otherwise\n\
    \        // the low bits already encode offsets from a shared aligned base.\n\
    \        _log = int(std::bit_width(unsigned_type(_max_key - _min_key)));\n   \
    \     if (_log < int(std::bit_width(unsigned_type(_min_key ^ _max_key)))) {\n\
    \            _base = _min_key;\n            for (auto& key : current) key -= _base;\n\
    \        } else if (_log < value_bit_width) {\n            _base = unsigned_type((_min_key\
    \ >> _log) << _log);\n        }\n        _zero_count.assign(_log, 0);\n\n    \
    \    _matrix.reserve(_log);\n        for (int level = 0; level < _log; level++)\
    \ {\n            _matrix.emplace_back(_n);\n            BitVector& bit_vector\
    \ = _matrix.back();\n            int shift = _log - 1 - level;\n            int\
    \ zeros = 0;\n            for (int base = 0; base < _n; base += 64) {\n      \
    \          int count = std::min(64, _n - base);\n                std::uint64_t\
    \ word = BitVector::extract_bits(\n                    current.data() + base,\n\
    \                    count,\n                    shift\n                );\n \
    \               bit_vector.bits[std::size_t(base) >> 6] = word;\n            \
    \    zeros += count - std::popcount(word);\n            }\n            bit_vector.build();\n\
    \n            _zero_count[level] = zeros;\n            int zero_pos = 0;\n   \
    \         int one_pos = zeros;\n            for (int base = 0; base < _n; base\
    \ += 64) {\n                int count = std::min(64, _n - base);\n           \
    \     std::uint64_t ones = bit_vector.bits[std::size_t(base) >> 6];\n        \
    \        std::uint64_t valid = count == 64\n                                 \
    \         ? ~std::uint64_t(0)\n                                          : (std::uint64_t(1)\
    \ << count) - 1;\n                std::uint64_t zeroes = (~ones) & valid;\n  \
    \              while (zeroes != 0) {\n                    int offset = std::countr_zero(zeroes);\n\
    \                    next[zero_pos++] = current[base + offset];\n            \
    \        zeroes &= zeroes - 1;\n                }\n                while (ones\
    \ != 0) {\n                    int offset = std::countr_zero(ones);\n        \
    \            next[one_pos++] = current[base + offset];\n                    ones\
    \ &= ones - 1;\n                }\n            }\n            current.swap(next);\n\
    \        }\n    }\n\n    int size() const {\n        return _n;\n    }\n\n   \
    \ bool empty() const {\n        return _n == 0;\n    }\n\n    T access(int p)\
    \ const {\n        assert(0 <= p && p < _n);\n        unsigned_type key = 0;\n\
    \        for (int level = 0; level < _log; level++) {\n            int ones_before\
    \ = _matrix[level].rank1(p);\n            bool one = _matrix[level].get(p);\n\
    \            if (one) {\n                key |= unsigned_type(1) << (_log - 1\
    \ - level);\n                p = _zero_count[level] + ones_before;\n         \
    \   } else {\n                p -= ones_before;\n            }\n        }\n  \
    \      return decode(unsigned_type(key + _base));\n    }\n\n    T operator[](int\
    \ p) const {\n        return access(p);\n    }\n\n    int rank(T value, int r)\
    \ const {\n        assert(0 <= r && r <= _n);\n        return rank(value, 0, r);\n\
    \    }\n\n    int rank(T value, int l, int r) const {\n        assert(0 <= l &&\
    \ l <= r && r <= _n);\n        unsigned_type key = encode(value);\n        if\
    \ (_n == 0 || key < _min_key || _max_key < key) return 0;\n        key -= _base;\n\
    \        for (int level = 0; level < _log; level++) {\n            int l1 = _matrix[level].rank1(l);\n\
    \            int r1 = _matrix[level].rank1(r);\n            if (bit(key, level))\
    \ {\n                l = _zero_count[level] + l1;\n                r = _zero_count[level]\
    \ + r1;\n            } else {\n                l -= l1;\n                r -=\
    \ r1;\n            }\n        }\n        return r - l;\n    }\n\n    T kth_smallest(int\
    \ l, int r, int k) const {\n        assert(0 <= l && l <= r && r <= _n);\n   \
    \     assert(0 <= k && k < r - l);\n        unsigned_type key = 0;\n        for\
    \ (int level = 0; level < _log; level++) {\n            int l1 = _matrix[level].rank1(l);\n\
    \            int r1 = _matrix[level].rank1(r);\n            int l0 = l - l1;\n\
    \            int r0 = r - r1;\n            int zeros = r0 - l0;\n            if\
    \ (k < zeros) {\n                l = l0;\n                r = r0;\n          \
    \  } else {\n                k -= zeros;\n                key |= unsigned_type(1)\
    \ << (_log - 1 - level);\n                l = _zero_count[level] + l1;\n     \
    \           r = _zero_count[level] + r1;\n            }\n        }\n        return\
    \ decode(unsigned_type(key + _base));\n    }\n\n    T kth_largest(int l, int r,\
    \ int k) const {\n        assert(0 <= l && l <= r && r <= _n);\n        assert(0\
    \ <= k && k < r - l);\n        return kth_smallest(l, r, r - l - 1 - k);\n   \
    \ }\n\n    int range_freq(int l, int r, T upper) const {\n        assert(0 <=\
    \ l && l <= r && r <= _n);\n        return count_less_encoded(l, r, encode(upper));\n\
    \    }\n\n    int range_freq(int l, int r, T lower, T upper) const {\n       \
    \ assert(0 <= l && l <= r && r <= _n);\n        if (upper <= lower) return 0;\n\
    \        return range_freq(l, r, upper) - range_freq(l, r, lower);\n    }\n\n\
    \    std::optional<T> prev_value(int l, int r, T upper) const {\n        assert(0\
    \ <= l && l <= r && r <= _n);\n        int count = range_freq(l, r, upper);\n\
    \        if (count == 0) return std::nullopt;\n        return kth_smallest(l,\
    \ r, count - 1);\n    }\n\n    std::optional<T> next_value(int l, int r, T lower)\
    \ const {\n        assert(0 <= l && l <= r && r <= _n);\n        int count = range_freq(l,\
    \ r, lower);\n        if (count == r - l) return std::nullopt;\n        return\
    \ kth_smallest(l, r, count);\n    }\n};\n\n}  // namespace ds\n}  // namespace\
    \ m1une\n\n\n#line 10 \"string/substring_search.hpp\"\n\nnamespace m1une::string\
    \ {\n\n// Index the suffix starts by rank for occurrences fully contained in [l,\
    \ r).\ntemplate <class Sequence = std::string>\nclass SubstringSearch {\n    LongestCommonExtension<Sequence>\
    \ _lce;\n    m1une::ds::WaveletMatrix<int> _starts;\n\n   public:\n    explicit\
    \ SubstringSearch(Sequence sequence)\n        : _lce(std::move(sequence)), _starts(_lce.suffix_array())\
    \ {}\n\n    int size() const { return _lce.size(); }\n    const LongestCommonExtension<Sequence>&\
    \ lce() const { return _lce; }\n\n    template <class Pattern>\n    std::pair<int,\
    \ int> equal_range(const Pattern& pattern) const {\n        return _lce.equal_range(pattern);\n\
    \    }\n\n    template <class Pattern>\n    int count_occurrences(const Pattern&\
    \ pattern) const {\n        return _lce.count_occurrences(pattern);\n    }\n\n\
    \    template <class Pattern>\n    int count_occurrences(const Pattern& pattern,\
    \ int l, int r) const {\n        assert(0 <= l && l <= r && r <= size());\n  \
    \      const int m = int(detail::symbols(pattern).size());\n        if (!m) return\
    \ r - l + 1;\n        if (m > r - l) return 0;\n        auto [a, b] = equal_range(pattern);\n\
    \        return _starts.range_freq(a, b, l, r - m + 1);\n    }\n\n    // k is\
    \ zero-based in text order, including overlapping matches.\n    template <class\
    \ Pattern>\n    int kth_occurrence(const Pattern& pattern, int l, int r, int k)\
    \ const {\n        assert(0 <= l && l <= r && r <= size() && k >= 0);\n      \
    \  const int m = int(detail::symbols(pattern).size());\n        if (m > r - l\
    \ || k > r - l - m) return -1;\n        if (!m) return l + k;\n        auto [a,\
    \ b] = equal_range(pattern);\n        const int before = _starts.range_freq(a,\
    \ b, l);\n        if (k >= b - a - before) return -1;\n        const int pos =\
    \ _starts.kth_smallest(a, b, before + k);\n        return pos <= r - m ? pos :\
    \ -1;\n    }\n\n    template <class Pattern>\n    int first_occurrence(const Pattern&\
    \ pattern, int l, int r) const {\n        return kth_occurrence(pattern, l, r,\
    \ 0);\n    }\n};\n\nSubstringSearch(const char*) -> SubstringSearch<std::string>;\n\
    \n}  // namespace m1une::string\n\n\n#line 1 \"string/suffix_automaton.hpp\"\n\
    \n\n\n#line 11 \"string/suffix_automaton.hpp\"\n\n#line 13 \"string/suffix_automaton.hpp\"\
    \n\nnamespace m1une {\nnamespace string {\n\ntemplate <int AlphabetSize = 26,\
    \ int FirstCharacter = 'a'>\nstruct SuffixAutomaton {\n    static_assert(0 < AlphabetSize);\n\
    \n    using state_id = int;\n    static constexpr state_id root_state = 0;\n \
    \   static constexpr state_id null_state = -1;\n\n    struct State {\n       \
    \ std::array<state_id, AlphabetSize> next;\n        state_id suffix_link;\n  \
    \      int length;\n        int first_end;\n        int direct_occurrences;\n\
    \        bool clone;\n\n        State(int length_value = 0)\n            : suffix_link(null_state),\n\
    \              length(length_value),\n              first_end(0),\n          \
    \    direct_occurrences(0),\n              clone(false) {\n            next.fill(null_state);\n\
    \        }\n    };\n\n   private:\n    std::vector<State> _states;\n    state_id\
    \ _last;\n    int _text_length;\n\n    template <class Symbol>\n    static int\
    \ symbol_index(const Symbol& symbol) {\n        int index = detail::symbol_code<FirstCharacter>(symbol)\
    \ - FirstCharacter;\n        assert(0 <= index && index < AlphabetSize);\n   \
    \     return index;\n    }\n\n    state_id new_state(int length) {\n        assert(_states.size()\
    \ < std::size_t(std::numeric_limits<int>::max()));\n        _states.emplace_back(length);\n\
    \        return int(_states.size()) - 1;\n    }\n\n   public:\n    SuffixAutomaton()\
    \ {\n        clear();\n    }\n\n    template <class Sequence>\n    explicit SuffixAutomaton(const\
    \ Sequence& sequence) {\n        clear();\n        build(sequence);\n    }\n\n\
    \    int state_count() const {\n        return int(_states.size());\n    }\n\n\
    \    int size() const {\n        return state_count();\n    }\n\n    bool empty()\
    \ const {\n        return _text_length == 0;\n    }\n\n    int text_length() const\
    \ {\n        return _text_length;\n    }\n\n    state_id root() const {\n    \
    \    return root_state;\n    }\n\n    state_id last() const {\n        return\
    \ _last;\n    }\n\n    const State& state(state_id id) const {\n        assert(0\
    \ <= id && id < state_count());\n        return _states[id];\n    }\n\n    const\
    \ std::vector<State>& states() const {\n        return _states;\n    }\n\n   \
    \ int minimum_length(state_id id) const {\n        assert(0 <= id && id < state_count());\n\
    \        return id == root_state ? 0 : _states[_states[id].suffix_link].length\
    \ + 1;\n    }\n\n    template <class Symbol>\n    state_id transition(state_id\
    \ id, const Symbol& symbol) const {\n        assert(0 <= id && id < state_count());\n\
    \        return _states[id].next[symbol_index(symbol)];\n    }\n\n    void reserve(std::size_t\
    \ text_capacity) {\n        _states.reserve(2 * text_capacity);\n    }\n\n   \
    \ void clear() {\n        _states.clear();\n        _states.emplace_back();\n\
    \        _last = root_state;\n        _text_length = 0;\n    }\n\n    template\
    \ <class Symbol>\n    state_id add(const Symbol& value) {\n        int symbol\
    \ = symbol_index(value);\n        assert(_text_length < std::numeric_limits<int>::max());\n\
    \        _text_length++;\n\n        state_id current = new_state(_states[_last].length\
    \ + 1);\n        _states[current].first_end = _text_length;\n        _states[current].direct_occurrences\
    \ = 1;\n\n        state_id p = _last;\n        while (p != null_state && _states[p].next[symbol]\
    \ == null_state) {\n            _states[p].next[symbol] = current;\n         \
    \   p = _states[p].suffix_link;\n        }\n\n        if (p == null_state) {\n\
    \            _states[current].suffix_link = root_state;\n        } else {\n  \
    \          state_id q = _states[p].next[symbol];\n            if (_states[p].length\
    \ + 1 == _states[q].length) {\n                _states[current].suffix_link =\
    \ q;\n            } else {\n                state_id clone = new_state(_states[p].length\
    \ + 1);\n                _states[clone] = _states[q];\n                _states[clone].length\
    \ = _states[p].length + 1;\n                _states[clone].direct_occurrences\
    \ = 0;\n                _states[clone].clone = true;\n\n                while\
    \ (p != null_state && _states[p].next[symbol] == q) {\n                    _states[p].next[symbol]\
    \ = clone;\n                    p = _states[p].suffix_link;\n                }\n\
    \                _states[q].suffix_link = clone;\n                _states[current].suffix_link\
    \ = clone;\n            }\n        }\n\n        _last = current;\n        return\
    \ current;\n    }\n\n    template <class Sequence>\n    void build(const Sequence&\
    \ sequence) {\n        for (const auto& symbol : detail::symbols(sequence)) add(symbol);\n\
    \    }\n\n    template <class Sequence>\n    state_id find(const Sequence& sequence)\
    \ const {\n        state_id current = root_state;\n        for (const auto& symbol\
    \ : detail::symbols(sequence)) {\n            current = transition(current, symbol);\n\
    \            if (current == null_state) return null_state;\n        }\n      \
    \  return current;\n    }\n\n    template <class Sequence>\n    bool contains(const\
    \ Sequence& sequence) const {\n        return find(sequence) != null_state;\n\
    \    }\n\n    std::vector<state_id> length_order() const {\n        std::vector<int>\
    \ count(_text_length + 1, 0);\n        for (const State& current : _states) count[current.length]++;\n\
    \        for (int length = 1; length <= _text_length; length++) count[length]\
    \ += count[length - 1];\n\n        std::vector<state_id> order(state_count());\n\
    \        for (state_id id = state_count() - 1; id >= 0; id--) {\n            order[--count[_states[id].length]]\
    \ = id;\n        }\n        return order;\n    }\n\n    std::vector<long long>\
    \ occurrence_counts() const {\n        std::vector<long long> result(state_count(),\
    \ 0);\n        for (state_id id = 0; id < state_count(); id++) {\n           \
    \ result[id] = _states[id].direct_occurrences;\n        }\n        std::vector<state_id>\
    \ order = length_order();\n        for (int i = int(order.size()) - 1; i > 0;\
    \ i--) {\n            state_id id = order[i];\n            result[_states[id].suffix_link]\
    \ += result[id];\n        }\n        return result;\n    }\n\n    std::vector<bool>\
    \ terminal_states() const {\n        std::vector<bool> result(state_count(), false);\n\
    \        for (state_id id = _last; id != null_state; id = _states[id].suffix_link)\
    \ {\n            result[id] = true;\n        }\n        return result;\n    }\n\
    \n    long long distinct_substring_count() const {\n        long long result =\
    \ 0;\n        for (state_id id = 1; id < state_count(); id++) {\n            result\
    \ += _states[id].length - _states[_states[id].suffix_link].length;\n        }\n\
    \        return result;\n    }\n\n    std::pair<int, int> longest_representative(state_id\
    \ id) const {\n        assert(0 <= id && id < state_count());\n        int end\
    \ = _states[id].first_end;\n        return {end - _states[id].length, end};\n\
    \    }\n\n    template <class Sequence>\n    std::pair<int, int> representative_occurrence(const\
    \ Sequence& sequence) const {\n        state_id id = root_state;\n        int\
    \ length = 0;\n        for (const auto& symbol : detail::symbols(sequence)) {\n\
    \            id = transition(id, symbol);\n            if (id == null_state) return\
    \ {-1, -1};\n            length++;\n        }\n        int end = _states[id].first_end;\n\
    \        return {end - length, end};\n    }\n\n    template <class Sequence>\n\
    \    std::pair<int, int> longest_common_substring(const Sequence& sequence) const\
    \ {\n        state_id current = root_state;\n        int current_length = 0;\n\
    \        int best_length = 0;\n        int best_end = 0;\n        int end = 0;\n\
    \n        for (const auto& value : detail::symbols(sequence)) {\n            int\
    \ symbol = symbol_index(value);\n            while (current != root_state && _states[current].next[symbol]\
    \ == null_state) {\n                current = _states[current].suffix_link;\n\
    \                current_length = std::min(current_length, _states[current].length);\n\
    \            }\n            state_id next = _states[current].next[symbol];\n \
    \           if (next == null_state) {\n                current = root_state;\n\
    \                current_length = 0;\n            } else {\n                current\
    \ = next;\n                current_length++;\n            }\n            end++;\n\
    \            if (best_length < current_length) {\n                best_length\
    \ = current_length;\n                best_end = end;\n            }\n        }\n\
    \        return {best_end - best_length, best_end};\n    }\n};\n\n}  // namespace\
    \ string\n}  // namespace m1une\n\n\n#line 1 \"string/suffix_tree.hpp\"\n\n\n\n\
    #line 11 \"string/suffix_tree.hpp\"\n\n#line 13 \"string/suffix_tree.hpp\"\n\n\
    namespace m1une {\nnamespace string {\n\ntemplate <int AlphabetSize = 26, int\
    \ FirstCharacter = 'a'>\nstruct SuffixTree {\n    static_assert(0 < AlphabetSize);\n\
    \n    using node_id = int;\n    static constexpr node_id root_node = 0;\n    static\
    \ constexpr node_id null_node = -1;\n    static constexpr int terminal_symbol\
    \ = AlphabetSize;\n\n    struct Node {\n        std::array<node_id, AlphabetSize\
    \ + 1> next;\n        node_id suffix_link;\n        node_id parent;\n        int\
    \ left;\n        int right;\n        int suffix_start;\n        int representative_suffix;\n\
    \        int leaf_count;\n        int incoming_symbol;\n        node_id first_child;\n\
    \        node_id next_sibling;\n        int child_count;\n\n        Node(int left_value\
    \ = 0, int right_value = 0, node_id parent_value = null_node)\n            : suffix_link(null_node),\n\
    \              parent(parent_value),\n              left(left_value),\n      \
    \        right(right_value),\n              suffix_start(-1),\n              representative_suffix(-1),\n\
    \              leaf_count(0),\n              incoming_symbol(-1),\n          \
    \    first_child(null_node),\n              next_sibling(null_node),\n       \
    \       child_count(0) {\n            next.fill(null_node);\n        }\n    };\n\
    \n    struct Locus {\n        node_id node;\n        int offset;\n\n        explicit\
    \ operator bool() const {\n            return node != null_node;\n        }\n\n\
    \        friend bool operator==(const Locus&, const Locus&) = default;\n    };\n\
    \n   private:\n    struct ActivePoint {\n        node_id node;\n        int offset;\n\
    \    };\n\n    std::vector<Node> _nodes;\n    std::vector<int> _text;\n    ActivePoint\
    \ _active;\n    int _text_length;\n\n    template <class Symbol>\n    static int\
    \ symbol_index(const Symbol& symbol) {\n        int index = detail::symbol_code<FirstCharacter>(symbol)\
    \ - FirstCharacter;\n        assert(0 <= index && index < AlphabetSize);\n   \
    \     return index;\n    }\n\n    int edge_length_unchecked(node_id id) const\
    \ {\n        return _nodes[id].right - _nodes[id].left;\n    }\n\n    node_id\
    \ new_node(int left, int right, node_id parent) {\n        assert(_nodes.size()\
    \ < std::size_t(std::numeric_limits<int>::max()));\n        _nodes.emplace_back(left,\
    \ right, parent);\n        return int(_nodes.size()) - 1;\n    }\n\n    ActivePoint\
    \ go(ActivePoint point, int left, int right) const {\n        while (left < right)\
    \ {\n            if (point.offset == edge_length_unchecked(point.node)) {\n  \
    \              point = {_nodes[point.node].next[_text[left]], 0};\n          \
    \      if (point.node == null_node) return point;\n            } else {\n    \
    \            if (_text[_nodes[point.node].left + point.offset] != _text[left])\
    \ {\n                    return {null_node, 0};\n                }\n         \
    \       int remaining = edge_length_unchecked(point.node) - point.offset;\n  \
    \              if (right - left < remaining) {\n                    point.offset\
    \ += right - left;\n                    return point;\n                }\n   \
    \             left += remaining;\n                point.offset = edge_length_unchecked(point.node);\n\
    \            }\n        }\n        return point;\n    }\n\n    node_id split(ActivePoint\
    \ point) {\n        if (point.offset == edge_length_unchecked(point.node)) return\
    \ point.node;\n        if (point.offset == 0) return _nodes[point.node].parent;\n\
    \n        node_id child = point.node;\n        node_id parent = _nodes[child].parent;\n\
    \        int left = _nodes[child].left;\n        node_id middle = new_node(left,\
    \ left + point.offset, parent);\n        _nodes[parent].next[_text[left]] = middle;\n\
    \        _nodes[middle].next[_text[left + point.offset]] = child;\n        _nodes[child].parent\
    \ = middle;\n        _nodes[child].left += point.offset;\n        return middle;\n\
    \    }\n\n    node_id get_suffix_link(node_id id) {\n        if (_nodes[id].suffix_link\
    \ != null_node) return _nodes[id].suffix_link;\n        node_id parent = _nodes[id].parent;\n\
    \        if (parent == null_node) return root_node;\n\n        node_id parent_link\
    \ = get_suffix_link(parent);\n        ActivePoint point = {\n            parent_link,\n\
    \            edge_length_unchecked(parent_link)\n        };\n        int left\
    \ = _nodes[id].left + (parent == root_node);\n        point = go(point, left,\
    \ _nodes[id].right);\n        assert(point.node != null_node);\n        return\
    \ _nodes[id].suffix_link = split(point);\n    }\n\n    void extend(int position)\
    \ {\n        while (true) {\n            ActivePoint next = go(_active, position,\
    \ position + 1);\n            if (next.node != null_node) {\n                _active\
    \ = next;\n                return;\n            }\n\n            node_id middle\
    \ = split(_active);\n            node_id leaf = new_node(position, int(_text.size()),\
    \ middle);\n            _nodes[middle].next[_text[position]] = leaf;\n\n     \
    \       _active.node = get_suffix_link(middle);\n            _active.offset =\
    \ edge_length_unchecked(_active.node);\n            if (middle == root_node) return;\n\
    \        }\n    }\n\n    void finish_metadata() {\n        std::vector<node_id>\
    \ order;\n        order.reserve(_nodes.size());\n        order.push_back(root_node);\n\
    \        std::vector<int> depth(_nodes.size(), 0);\n\n        for (std::size_t\
    \ i = 0; i < order.size(); i++) {\n            node_id id = order[i];\n      \
    \      node_id previous_child = null_node;\n            for (int symbol = 0; symbol\
    \ <= terminal_symbol; symbol++) {\n                node_id child = _nodes[id].next[symbol];\n\
    \                if (child == null_node) continue;\n                _nodes[child].incoming_symbol\
    \ = symbol;\n                if (previous_child == null_node) {\n            \
    \        _nodes[id].first_child = child;\n                } else {\n         \
    \           _nodes[previous_child].next_sibling = child;\n                }\n\
    \                previous_child = child;\n                _nodes[id].child_count++;\n\
    \                depth[child] = depth[id] + edge_length_unchecked(child);\n  \
    \              order.push_back(child);\n            }\n        }\n\n        for\
    \ (int i = int(order.size()) - 1; i >= 0; i--) {\n            node_id id = order[i];\n\
    \            bool leaf = true;\n            for (node_id child : _nodes[id].next)\
    \ {\n                if (child == null_node) continue;\n                leaf =\
    \ false;\n                _nodes[id].leaf_count += _nodes[child].leaf_count;\n\
    \                if (_nodes[id].representative_suffix == -1) {\n             \
    \       _nodes[id].representative_suffix = _nodes[child].representative_suffix;\n\
    \                }\n            }\n            if (leaf) {\n                _nodes[id].suffix_start\
    \ = int(_text.size()) - depth[id];\n                _nodes[id].representative_suffix\
    \ = _nodes[id].suffix_start;\n                _nodes[id].leaf_count = 1;\n   \
    \         }\n        }\n    }\n\n    void initialize() {\n        _nodes.clear();\n\
    \        _nodes.reserve(2 * _text.size() + 1);\n        _nodes.emplace_back();\n\
    \        _nodes[root_node].suffix_link = root_node;\n        _active = {root_node,\
    \ 0};\n        for (int position = 0; position < int(_text.size()); position++)\
    \ extend(position);\n        finish_metadata();\n    }\n\n   public:\n    SuffixTree()\
    \ {\n        clear();\n    }\n\n    template <class Sequence>\n    explicit SuffixTree(const\
    \ Sequence& sequence) {\n        build(sequence);\n    }\n\n    int size() const\
    \ {\n        return node_count();\n    }\n\n    bool empty() const {\n       \
    \ return _text_length == 0;\n    }\n\n    int node_count() const {\n        return\
    \ int(_nodes.size());\n    }\n\n    int text_length() const {\n        return\
    \ _text_length;\n    }\n\n    node_id root() const {\n        return root_node;\n\
    \    }\n\n    const Node& node(node_id id) const {\n        assert(0 <= id &&\
    \ id < node_count());\n        return _nodes[id];\n    }\n\n    const std::vector<Node>&\
    \ nodes() const {\n        return _nodes;\n    }\n\n    int edge_length(node_id\
    \ id) const {\n        assert(0 <= id && id < node_count());\n        return edge_length_unchecked(id);\n\
    \    }\n\n    bool is_leaf(node_id id) const {\n        assert(0 <= id && id <\
    \ node_count());\n        return _nodes[id].suffix_start != -1;\n    }\n\n   \
    \ template <class Symbol>\n    node_id child(node_id id, const Symbol& symbol)\
    \ const {\n        assert(0 <= id && id < node_count());\n        return _nodes[id].next[symbol_index(symbol)];\n\
    \    }\n\n    node_id child_by_index(node_id id, int symbol) const {\n       \
    \ assert(0 <= id && id < node_count());\n        assert(0 <= symbol && symbol\
    \ <= terminal_symbol);\n        return _nodes[id].next[symbol];\n    }\n\n   \
    \ template <class Callback>\n    void for_each_child(node_id id, Callback callback)\
    \ const {\n        assert(0 <= id && id < node_count());\n        for (\n    \
    \        node_id child_id = _nodes[id].first_child;\n            child_id != null_node;\n\
    \            child_id = _nodes[child_id].next_sibling\n        ) {\n         \
    \   callback(_nodes[child_id].incoming_symbol, child_id);\n        }\n    }\n\n\
    \    void clear() {\n        _text.clear();\n        _text.push_back(terminal_symbol);\n\
    \        _text_length = 0;\n        initialize();\n    }\n\n    template <class\
    \ Sequence>\n    void build(const Sequence& sequence) {\n        _text.clear();\n\
    \        for (const auto& symbol : detail::symbols(sequence)) _text.push_back(symbol_index(symbol));\n\
    \        assert(_text.size() < std::size_t(std::numeric_limits<int>::max()));\n\
    \        _text_length = int(_text.size());\n        _text.push_back(terminal_symbol);\n\
    \        initialize();\n    }\n\n    template <class Sequence>\n    Locus find(const\
    \ Sequence& sequence) const {\n        ActivePoint point = {root_node, 0};\n \
    \       for (const auto& value : detail::symbols(sequence)) {\n            int\
    \ symbol = symbol_index(value);\n            if (point.offset == edge_length_unchecked(point.node))\
    \ {\n                point = {_nodes[point.node].next[symbol], 0};\n         \
    \       if (point.node == null_node) return {null_node, 0};\n            }\n \
    \           if (_text[_nodes[point.node].left + point.offset] != symbol) {\n \
    \               return {null_node, 0};\n            }\n            point.offset++;\n\
    \        }\n        return {point.node, point.offset};\n    }\n\n    template\
    \ <class Sequence>\n    bool contains(const Sequence& sequence) const {\n    \
    \    return bool(find(sequence));\n    }\n\n    template <class Sequence>\n  \
    \  int count_occurrences(const Sequence& sequence) const {\n        Locus locus\
    \ = find(sequence);\n        return locus ? _nodes[locus.node].leaf_count : 0;\n\
    \    }\n\n    template <class Sequence>\n    std::pair<int, int> representative_occurrence(const\
    \ Sequence& sequence) const {\n        Locus locus = {root_node, 0};\n       \
    \ int length = 0;\n        for (const auto& value : detail::symbols(sequence))\
    \ {\n            int symbol = symbol_index(value);\n            if (locus.offset\
    \ == edge_length_unchecked(locus.node)) {\n                locus = {_nodes[locus.node].next[symbol],\
    \ 0};\n                if (locus.node == null_node) return {-1, -1};\n       \
    \     }\n            if (_text[_nodes[locus.node].left + locus.offset] != symbol)\
    \ return {-1, -1};\n            locus.offset++;\n            length++;\n     \
    \   }\n        int left = _nodes[locus.node].representative_suffix;\n        return\
    \ {left, left + length};\n    }\n\n    long long distinct_substring_count() const\
    \ {\n        long long result = 0;\n        for (node_id id = 1; id < node_count();\
    \ id++) {\n            result += std::max(0, std::min(_nodes[id].right, _text_length)\
    \ - _nodes[id].left);\n        }\n        return result;\n    }\n};\n\n}  // namespace\
    \ string\n}  // namespace m1une\n\n\n#line 1 \"string/trie.hpp\"\n\n\n\n#line\
    \ 9 \"string/trie.hpp\"\n\n#line 11 \"string/trie.hpp\"\n\nnamespace m1une {\n\
    namespace string {\n\n// A multiset trie for a contiguous character alphabet.\n\
    template <int AlphabetSize = 26, int FirstCharacter = 'a', bool ReuseNodes = true>\n\
    struct Trie {\n    static_assert(0 < AlphabetSize);\n\n    using node_id = int;\n\
    \    static constexpr node_id null_node = -1;\n\n    struct Node {\n        std::array<node_id,\
    \ AlphabetSize> child;\n        int subtree_count;\n        int terminal_count;\n\
    \n        Node() : subtree_count(0), terminal_count(0) {\n            child.fill(null_node);\n\
    \        }\n    };\n\n   private:\n    std::vector<Node> _nodes;\n    int _distinct_size;\n\
    \    node_id _free_head = null_node;\n\n    template <class Symbol>\n    static\
    \ int symbol_index(const Symbol& symbol) {\n        int index = detail::symbol_code<FirstCharacter>(symbol)\
    \ - FirstCharacter;\n        assert(0 <= index && index < AlphabetSize);\n   \
    \     return index;\n    }\n\n    node_id new_node() {\n        if constexpr (ReuseNodes)\
    \ {\n            if (_free_head != null_node) {\n                const node_id\
    \ id = _free_head;\n                _free_head = _nodes[id].terminal_count;\n\
    \                _nodes[id].terminal_count = 0;\n                return id;\n\
    \            }\n        }\n        assert(_nodes.size() < std::size_t(std::numeric_limits<int>::max()));\n\
    \        _nodes.emplace_back();\n        return int(_nodes.size()) - 1;\n    }\n\
    \n    template <class Sequence>\n    node_id find_node(const Sequence& sequence)\
    \ const {\n        node_id node = 0;\n        for (const auto& symbol : detail::symbols(sequence))\
    \ {\n            node = _nodes[node].child[symbol_index(symbol)];\n          \
    \  if (node == null_node || _nodes[node].subtree_count == 0) {\n             \
    \   return null_node;\n            }\n        }\n        return node;\n    }\n\
    \n    template <class Sequence>\n    int erase_impl(const Sequence& sequence,\
    \ bool all) {\n        const node_id end = find_node(sequence);\n        if (end\
    \ == null_node || _nodes[end].terminal_count == 0) return 0;\n        const int\
    \ removed = all ? _nodes[end].terminal_count : 1;\n        _nodes[end].terminal_count\
    \ -= removed;\n        if (_nodes[end].terminal_count == 0) --_distinct_size;\n\
    \n        // Empty nodes form a suffix of this path. Detach them in one pass,\n\
    \        // using the unused terminal counts as links until the next insertion.\n\
    \        node_id node = root();\n        _nodes[node].subtree_count -= removed;\n\
    \        for (const auto& symbol : detail::symbols(sequence)) {\n            const\
    \ int index = symbol_index(symbol);\n            const node_id child = _nodes[node].child[index];\n\
    \            _nodes[child].subtree_count -= removed;\n            if constexpr\
    \ (ReuseNodes) {\n                if (_nodes[child].subtree_count == 0) {\n  \
    \                  _nodes[node].child[index] = null_node;\n                  \
    \  _nodes[child].terminal_count = _free_head;\n                    _free_head\
    \ = child;\n                }\n            }\n            node = child;\n    \
    \    }\n        return removed;\n    }\n\n   public:\n    Trie() : _nodes(1),\
    \ _distinct_size(0) {}\n\n    int size() const {\n        return _nodes[0].subtree_count;\n\
    \    }\n\n    int distinct_size() const {\n        return _distinct_size;\n  \
    \  }\n\n    bool empty() const {\n        return size() == 0;\n    }\n\n    node_id\
    \ root() const {\n        return 0;\n    }\n\n    const Node& node(node_id id)\
    \ const {\n        assert(0 <= id && std::size_t(id) < _nodes.size());\n     \
    \   if constexpr (ReuseNodes) assert(id == root() || _nodes[id].subtree_count\
    \ > 0);\n        return _nodes[id];\n    }\n\n    template <class Sequence>\n\
    \    node_id find(const Sequence& sequence) const {\n        return find_node(sequence);\n\
    \    }\n\n    std::size_t node_count() const {\n        return _nodes.size();\n\
    \    }\n\n    void reserve(std::size_t node_capacity) {\n        _nodes.reserve(node_capacity);\n\
    \    }\n\n    void clear() {\n        _nodes.clear();\n        _nodes.emplace_back();\n\
    \        _distinct_size = 0;\n        _free_head = null_node;\n    }\n\n    template\
    \ <class Sequence>\n    node_id insert(const Sequence& sequence, int multiplicity\
    \ = 1) {\n        assert(0 < multiplicity);\n        node_id node = 0;\n     \
    \   _nodes[node].subtree_count += multiplicity;\n        for (const auto& symbol\
    \ : detail::symbols(sequence)) {\n            int index = symbol_index(symbol);\n\
    \            node_id child = _nodes[node].child[index];\n            if (child\
    \ == null_node) {\n                child = new_node();\n                _nodes[node].child[index]\
    \ = child;\n            }\n            node = child;\n            _nodes[node].subtree_count\
    \ += multiplicity;\n        }\n        if (_nodes[node].terminal_count == 0) _distinct_size++;\n\
    \        _nodes[node].terminal_count += multiplicity;\n        return node;\n\
    \    }\n\n    template <class Sequence>\n    int count(const Sequence& sequence)\
    \ const {\n        node_id node = find_node(sequence);\n        return node ==\
    \ null_node ? 0 : _nodes[node].terminal_count;\n    }\n\n    template <class Sequence>\n\
    \    bool contains(const Sequence& sequence) const {\n        return count(sequence)\
    \ != 0;\n    }\n\n    // Returns the number of stored strings beginning with prefix.\n\
    \    template <class Sequence>\n    int prefix_count(const Sequence& prefix) const\
    \ {\n        node_id node = find_node(prefix);\n        return node == null_node\
    \ ? 0 : _nodes[node].subtree_count;\n    }\n\n    template <class Sequence>\n\
    \    bool starts_with(const Sequence& prefix) const {\n        return prefix_count(prefix)\
    \ != 0;\n    }\n\n    template <class Sequence>\n    bool erase_one(const Sequence&\
    \ sequence) {\n        return erase_impl(sequence, false) != 0;\n    }\n\n   \
    \ template <class Sequence>\n    bool erase(const Sequence& sequence) {\n    \
    \    return erase_one(sequence);\n    }\n\n    template <class Sequence>\n   \
    \ int erase_all(const Sequence& sequence) {\n        return erase_impl(sequence,\
    \ true);\n    }\n\n    // Calls callback(length, multiplicity) for every stored\
    \ prefix.\n    // The empty prefix is reported with length 0 when it is stored.\n\
    \    template <class Sequence, class Callback>\n    void for_each_prefix(const\
    \ Sequence& sequence, Callback callback) const {\n        int node = 0;\n    \
    \    if (_nodes[node].terminal_count != 0) {\n            callback(0, _nodes[node].terminal_count);\n\
    \        }\n\n        int length = 0;\n        for (const auto& symbol : detail::symbols(sequence))\
    \ {\n            node = _nodes[node].child[symbol_index(symbol)];\n          \
    \  if (node == null_node || _nodes[node].subtree_count == 0) return;\n       \
    \     length++;\n            if (_nodes[node].terminal_count != 0) {\n       \
    \         callback(length, _nodes[node].terminal_count);\n            }\n    \
    \    }\n    }\n\n    // Returns the length of the longest stored string that is\
    \ a prefix.\n    // Returns -1 when no stored prefix exists.\n    template <class\
    \ Sequence>\n    int longest_prefix(const Sequence& sequence) const {\n      \
    \  int result = _nodes[0].terminal_count == 0 ? -1 : 0;\n        for_each_prefix(sequence,\
    \ [&result](int length, int) {\n            result = length;\n        });\n  \
    \      return result;\n    }\n};\n\n}  // namespace string\n}  // namespace m1une\n\
    \n\n#line 1 \"string/wildcard_pattern_matching.hpp\"\n\n\n\n#line 7 \"string/wildcard_pattern_matching.hpp\"\
    \n\n#line 1 \"math/fps/convolution.hpp\"\n\n\n\n#line 8 \"math/fps/convolution.hpp\"\
    \n#include <cstring>\n#include <new>\n#line 13 \"math/fps/convolution.hpp\"\n\n\
    #if defined(__GNUC__) && !defined(__clang__) && \\\n    (defined(__x86_64__) ||\
    \ defined(__i386__)) && \\\n    !defined(M1UNE_FPS_DISABLE_X86_SIMD)\n#include\
    \ <immintrin.h>\n#define M1UNE_FPS_HAS_X86_SIMD 1\n// Defer target selection until\
    \ compilation. The documentation bundler uses\n// -fpreprocessed -dD, where a\
    \ target pragma can inject extra macro lines.\n#pragma GCC push_options\n_Pragma(\"\
    GCC target(\\\"avx2,bmi\\\")\")\n#endif\n\n#line 1 \"math/fps/internal/ntt998_faster.hpp\"\
    \n\n\n\n#ifdef M1UNE_FPS_HAS_X86_SIMD\n\n#line 9 \"math/fps/internal/ntt998_faster.hpp\"\
    \n\n#include <immintrin.h>\n\nnamespace m1une {\nnamespace fps {\nnamespace internal\
    \ {\nnamespace fast998_v2 {\n\n// Fixed-modulus AVX2 transform with an in-register\
    \ degree-8 residue product.\n\nusing u32=unsigned;\nusing u64=unsigned long long;\n\
    using idt=std::size_t;\nusing I256=__m256i;\ninline void store256(void*p,I256\
    \ x){\n    _mm256_store_si256((I256*)p,x);\n}\ninline I256 load256(const void*p){\n\
    \    return _mm256_load_si256((const I256*)p);\n}\nconstexpr u32 shrk(u32 x,u32\
    \ M){\n    return std::min(x,x-M);\n}\nconstexpr u32 dilt(u32 x,u32 M){\n    return\
    \ std::min(x,x+M);\n}\nconstexpr u32 reduce(u64 x,u32 niv,u32 M){\n    return\
    \ (x+u64(u32(x)*niv)*M)>>32;\n}\nconstexpr u32 mul(u32 x,u32 y,u32 niv,u32 M){\n\
    \    return reduce(u64(x)*y,niv,M);\n}\nconstexpr u32 mul_s(u32 x,u32 y,u32 niv,u32\
    \ M){\n    return shrk(reduce(u64(x)*y,niv,M),M);\n}\nconstexpr u32 qpw(u32 a,u32\
    \ b,u32 niv,u32 M,u32 r){\n    for(;b;b>>=1,a=mul(a,a,niv,M)){\n        if(b&1){\n\
    \            r=mul(r,a,niv,M);\n        }\n    }\n    return r;\n}\nconstexpr\
    \ u32 qpw_s(u32 a,u32 b,u32 niv,u32 M,u32 r){\n    return shrk(qpw(a,b,niv,M,r),M);\n\
    }\ninline I256 shrk32(I256 x,I256 M){\n    return _mm256_min_epu32(x,_mm256_sub_epi32(x,M));\n\
    }\ninline I256 dilt32(I256 x,I256 M){\n    return _mm256_min_epu32(x,_mm256_add_epi32(x,M));\n\
    }\ninline I256 Ladd32(I256 x,I256 y,I256){\n    return _mm256_add_epi32(x,y);\n\
    }\ninline I256 Lsub32(I256 x,I256 y,I256 M){\n    return _mm256_add_epi32(_mm256_sub_epi32(x,y),M);\n\
    }\ninline I256 add32(I256 x,I256 y,I256 M){\n    return shrk32(_mm256_add_epi32(x,y),M);\n\
    }\ninline I256 sub32(I256 x,I256 y,I256 M){\n    return dilt32(_mm256_sub_epi32(x,y),M);\n\
    }\ntemplate<int msk>inline I256 neg32_m(I256 x,I256 M){\n    return _mm256_blend_epi32(x,_mm256_sub_epi32(M,x),msk);\n\
    }\ninline I256 reduce(I256 a,I256 b,I256 niv,I256 M){\n    I256 c=_mm256_mul_epu32(a,niv),d=_mm256_mul_epu32(b,niv);\n\
    \    c=_mm256_mul_epu32(c,M),d=_mm256_mul_epu32(d,M);\n    return _mm256_blend_epi32(_mm256_srli_epi64(_mm256_add_epi64(a,c),32),_mm256_add_epi64(b,d),0xaa);\n\
    }\ninline I256 mul(I256 a,I256 b,I256 niv,I256 M){\n    return reduce(_mm256_mul_epu32(a,b),_mm256_mul_epu32(_mm256_srli_epi64(a,32),_mm256_srli_epi64(b,32)),niv,M);\n\
    }\ninline I256 mul_s(I256 a,I256 b,I256 niv,I256 M){\n    return shrk32(mul(a,b,niv,M),M);\n\
    }\ninline I256 mul_bsm(I256 a,I256 b,I256 niv,I256 M){\n    return reduce(_mm256_mul_epu32(a,b),_mm256_mul_epu32(_mm256_srli_epi64(a,32),b),niv,M);\n\
    }\ninline I256 mul_bsmfxd(I256 a,I256 b,I256 bniv,I256 M){\n    I256 cc=_mm256_mul_epu32(a,bniv),dd=_mm256_mul_epu32(_mm256_srli_epi64(a,32),bniv);\n\
    \    I256 c=_mm256_mul_epu32(a,b),d=_mm256_mul_epu32(_mm256_srli_epi64(a,32),b);\n\
    \    cc=_mm256_mul_epu32(cc,M),dd=_mm256_mul_epu32(dd,M);\n    return _mm256_blend_epi32(_mm256_srli_epi64(_mm256_add_epi64(c,cc),32),_mm256_add_epi64(d,dd),0xaa);\n\
    }\ninline I256 mul_bfxd(I256 a,I256 b,I256 bniv,I256 M){\n    I256 cc=_mm256_mul_epu32(a,bniv),dd=_mm256_mul_epu32(_mm256_srli_epi64(a,32),_mm256_srli_epi64(bniv,32));\n\
    \    I256 c=_mm256_mul_epu32(a,b),d=_mm256_mul_epu32(_mm256_srli_epi64(a,32),_mm256_srli_epi64(b,32));\n\
    \    cc=_mm256_mul_epu32(cc,M),dd=_mm256_mul_epu32(dd,M);\n    return _mm256_blend_epi32(_mm256_srli_epi64(_mm256_add_epi64(c,cc),32),_mm256_add_epi64(d,dd),0xaa);\n\
    }\ninline I256 mul_upd_rt(I256 a,I256 bu,I256 M){\n    I256 cc=_mm256_mul_epu32(a,bu),c=_mm256_mul_epu32(a,_mm256_srli_epi64(bu,32));\n\
    \    cc=_mm256_mul_epu32(cc,M);\n    return shrk32(_mm256_srli_epi64(_mm256_add_epi64(c,cc),32),M);\n\
    }\nconstexpr auto _mxlg=26,_lg_itth=6;\nconstexpr auto _itth=idt(1)<<_lg_itth;\n\
    static_assert(_lg_itth%2==0);\nstruct FNTT32_info{\n    u32 mod,mod2,niv,one,r2,r3,img,imgniv,RT1[_mxlg];\n\
    \    alignas(32) std::array<u32,8> rt3[_mxlg-2],rt3i[_mxlg-2],bwbr,bwb,bwbi,rt4[_mxlg-3],rt4niv[_mxlg-3],rt4i[_mxlg-3],rt4iniv[_mxlg-3],pr2,pr4,pr2niv,pr4niv,pr2i,pr2iniv,pr4i,pr4iniv;\n\
    \    constexpr FNTT32_info(const u32 m):mod(m),mod2(m*2),niv([&]{u32 n=2+m;for(int\
    \ i=0;i<4;++i){n*=2+m*n;}return n;}()),one((-m)%m),r2((-u64(m))%m),r3(mul_s(r2,r2,niv,m)),img{},imgniv{},RT1{},rt3{},rt3i{},bwbr{},bwb{},bwbi{},rt4{},rt4niv{},rt4i{},rt4iniv{},pr2{},pr4{},pr2niv{},pr4niv{},pr2i{},pr2iniv{},pr4i{},pr4iniv{}{\n\
    \        const int k=__builtin_ctz(m-1);\n\t\tu32 _g=mul(3,r2,niv,mod);\n    \
    \    for(;;++_g){\n            if(qpw_s(_g,mod>>1,niv,mod,one)!=one){\n      \
    \          break;\n            }\n        }\n\t\t_g=qpw(_g,mod>>k,niv,mod,one);\n\
    \        u32 rt1[_mxlg-1],rt1i[_mxlg-1];\n        rt1[k-2]=_g,rt1i[k-2]=qpw(_g,mod-2,niv,mod,one);\n\
    \        for(int i=k-2;i>0;--i){\n            rt1[i-1]=mul(rt1[i],rt1[i],niv,mod);\n\
    \            rt1i[i-1]=mul(rt1i[i],rt1i[i],niv,mod);\n        }\n        RT1[k-1]=qpw_s(_g,3,niv,mod,one);\n\
    \        for(int i=k-1;i>0;--i){\n\t\t\tRT1[i-1]=mul_s(RT1[i],RT1[i],niv,mod);\n\
    \        }\n        img=rt1[0],imgniv=img*niv;\n        bwbr={one,0,one,0,one};\n\
    \        bwb={rt1[1],0,rt1[0],0,mod-mul_s(rt1[0],rt1[1],niv,mod)};\n        bwbi={rt1i[1],0,rt1i[0],0,mul_s(rt1i[0],rt1i[1],niv,mod)};\n\
    \        u32 pr=one,pri=one;\n        for(int i=0;i<k-2;++i){\n            const\
    \ u32 r=mul_s(pr,rt1[i+1],niv,mod),ri=mul_s(pri,rt1i[i+1],niv,mod);\n        \
    \    const u32 r2=mul_s(r,r,niv,mod),r2i=mul_s(ri,ri,niv,mod);\n            const\
    \ u32 r3=mul_s(r,r2,niv,mod),r3i=mul_s(ri,r2i,niv,mod);\n            rt3[i]={r*niv,r,r2*niv,r2,r3*niv,r3};\n\
    \            rt3i[i]={ri*niv,ri,r2i*niv,r2i,r3i*niv,r3i};\n            pr=mul(pr,rt1i[i+1],niv,mod),pri=mul(pri,rt1[i+1],niv,mod);\n\
    \        }\n        pr=one,pri=one;\n        for(int i=0;i<k-3;++i){\n       \
    \     const u32 r=mul_s(pr,rt1[i+2],niv,mod),ri=mul_s(pri,rt1i[i+2],niv,mod);\n\
    \            rt4[i][0]=rt4i[i][0]=one;\n            for(int j=1;j<8;++j){\n  \
    \              rt4[i][j]=mul_s(rt4[i][j-1],r,niv,mod);\n                rt4i[i][j]=mul_s(rt4i[i][j-1],ri,niv,mod);\n\
    \            }\n            for(int j=0;j<8;++j){\n                rt4niv[i][j]=rt4[i][j]*niv;\n\
    \                rt4iniv[i][j]=rt4i[i][j]*niv;\n            }\n            pr=mul(pr,rt1i[i+2],niv,mod),pri=mul(pri,rt1[i+2],niv,mod);\n\
    \        }\n        pr2={one,one,one,img,one,one,one,img};\n        pr4={one,one,one,one,one,rt1[1],img,mul_s(img,rt1[1],niv,mod)};\n\
    \        const u32 nr2=mod-r2,imgr2=mul_s(img,r2,niv,mod);\n        pr2i={nr2,nr2,nr2,imgr2,nr2,nr2,nr2,imgr2};\n\
    \        pr4i={one,one,one,one,one,rt1i[1],rt1i[0],mul_s(rt1i[0],rt1i[1],niv,mod)};\n\
    \        for(int j=0;j<8;++j){\n            pr2niv[j]=pr2[j]*niv,pr4niv[j]=pr4[j]*niv;\n\
    \            pr2iniv[j]=pr2i[j]*niv,pr4iniv[j]=pr4i[j]*niv;\n        }\n    }\n\
    };\ninline void vector_dif(I256*const f,const idt n,const FNTT32_info*info){\n\
    \    alignas(32) std::array<u32,8> st_1[_mxlg>>1];\n    const I256 Mod=_mm256_set1_epi32(info->mod),Mod2=_mm256_set1_epi32(info->mod2),Niv=_mm256_set1_epi32(info->niv);\n\
    \    const I256 Img=_mm256_set1_epi32(info->img),ImgNiv=_mm256_set1_epi32(info->imgniv),id=_mm256_setr_epi32(0,2,0,4,0,2,0,4);\n\
    \    const int lgn=__builtin_ctzll(n);\n    std::fill(st_1,st_1+(lgn>>1),info->bwb);\n\
    \    const idt nn=n>>(lgn&1),m=std::min(n,_itth),mm=std::min(nn,_itth);\n    //\
    \ I256 rr=_mm256_set1_epi32(info->one);\n    if(nn!=n){\n        for(idt i=0;i<nn;++i){\n\
    \            auto const p0=f+i,p1=f+nn+i;\n            const auto f0=load256(p0),f1=load256(p1);\n\
    \            const auto g0=add32(f0,f1,Mod2),g1=Lsub32(f0,f1,Mod2);\n        \
    \    store256(p0,g0),store256(p1,g1);\n        }\n    }\n    for(idt L=nn>>2;L>0;L>>=2){\n\
    \        for(idt i=0;i<L;++i){\n            auto const p0=f+i,p1=p0+L,p2=p1+L,p3=p2+L;\n\
    \            const auto f1=load256(p1),f3=load256(p3),f2=load256(p2),f0=load256(p0);\n\
    \            const auto g3=mul_bsmfxd(Lsub32(f1,f3,Mod2),Img,ImgNiv,Mod),g1=add32(f1,f3,Mod2);\n\
    \            const auto g0=add32(f0,f2,Mod2),g2=sub32(f0,f2,Mod2);\n         \
    \   const auto h0=add32(g0,g1,Mod2),h1=Lsub32(g0,g1,Mod2);\n            const\
    \ auto h2=Ladd32(g2,g3,Mod2),h3=Lsub32(g2,g3,Mod2);\n            store256(p0,h0),store256(p1,h1),store256(p2,h2),store256(p3,h3);\n\
    \        }\n    }\n    for(idt j=0;j<n;j+=m){\n        int t=((j==0)?std::min(_lg_itth,lgn):__builtin_ctzll(j))&-2,p=(t-2)>>1;\n\
    \        for(idt L=(idt(1)<<t)>>2;L>=_itth;L>>=2,t-=2,--p){\n            auto\
    \ rt=load256(st_1+p);\n            const auto r1=_mm256_permutevar8x32_epi32(rt,id);\n\
    \            const auto r1Niv=_mm256_permutevar8x32_epi32(_mm256_mul_epu32(rt,Niv),id);\n\
    \            rt=mul_upd_rt(rt,load256(info->rt3+__builtin_ctzll(~j>>t)),Mod);\n\
    \            const auto r2=_mm256_shuffle_epi32(r1,_MM_PERM_BBBB),nr3=_mm256_shuffle_epi32(r1,_MM_PERM_DDDD);\n\
    \            const auto r2Niv=_mm256_shuffle_epi32(r1Niv,_MM_PERM_BBBB),nr3Niv=_mm256_shuffle_epi32(r1Niv,_MM_PERM_DDDD);\n\
    \            store256(st_1+p,rt);\n            for(idt i=0;i<L;++i){\n       \
    \         auto const p0=f+i+j,p1=p0+L,p2=p1+L,p3=p2+L;\n                const\
    \ auto f1=load256(p1),f3=load256(p3),f2=load256(p2),f0=load256(p0);\n        \
    \        const auto g1=mul_bsmfxd(f1,r1,r1Niv,Mod),ng3=mul_bsmfxd(f3,nr3,nr3Niv,Mod);\n\
    \                const auto g2=mul_bsmfxd(f2,r2,r2Niv,Mod),g0=shrk32(f0,Mod2);\n\
    \                const auto h3=mul_bsmfxd(Ladd32(g1,ng3,Mod2),Img,ImgNiv,Mod),h1=sub32(g1,ng3,Mod2);\n\
    \                const auto h0=add32(g0,g2,Mod2),h2=sub32(g0,g2,Mod2);\n     \
    \           const auto u0=Ladd32(h0,h1,Mod2),u1=Lsub32(h0,h1,Mod2);\n        \
    \        const auto u2=Ladd32(h2,h3,Mod2),u3=Lsub32(h2,h3,Mod2);\n           \
    \     store256(p0,u0),store256(p1,u1),store256(p2,u2),store256(p3,u3);\n     \
    \       }\n        }\n        I256*const g=f+j;\n        for(idt l=mm,L=mm>>2;L;l=L,L>>=2,t-=2,--p){\n\
    \            auto rt=load256(st_1+p);\n            for(idt i=(j==0?l:0),k=(j+i)>>t;i<m;i+=l,++k){\n\
    \                const auto r1=_mm256_permutevar8x32_epi32(rt,id);\n         \
    \       const auto r2=_mm256_shuffle_epi32(r1,_MM_PERM_BBBB);\n              \
    \  const auto nr3=_mm256_shuffle_epi32(r1,_MM_PERM_DDDD);\n                for(idt\
    \ j=0;j<L;++j){\n                    auto const p0=g+i+j,p1=p0+L,p2=p1+L,p3=p2+L;\n\
    \                    const auto f1=load256(p1),f3=load256(p3),f2=load256(p2),f0=load256(p0);\n\
    \                    const auto g1=mul_bsm(f1,r1,Niv,Mod),ng3=mul_bsm(f3,nr3,Niv,Mod);\n\
    \                    const auto g2=mul_bsm(f2,r2,Niv,Mod),g0=shrk32(f0,Mod2);\n\
    \                    const auto h3=mul_bsmfxd(Ladd32(g1,ng3,Mod2),Img,ImgNiv,Mod),h1=sub32(g1,ng3,Mod2);\n\
    \                    const auto h0=add32(g0,g2,Mod2),h2=sub32(g0,g2,Mod2);\n \
    \                   const auto u0=Ladd32(h0,h1,Mod2),u1=Lsub32(h0,h1,Mod2);\n\
    \                    const auto u2=Ladd32(h2,h3,Mod2),u3=Lsub32(h2,h3,Mod2);\n\
    \                    store256(p0,u0),store256(p1,u1),store256(p2,u2),store256(p3,u3);\n\
    \                }\n                rt=mul_upd_rt(rt,load256(info->rt3+__builtin_ctzll(~k)),Mod);\n\
    \            }\n            store256(st_1+p,rt);\n        }\n        // const\
    \ auto pr2=load256(&info->pr2),pr4=load256(&info->pr4);\n        // const auto\
    \ pr2Niv=load256(&info->pr2niv),pr4Niv=load256(&info->pr4niv);\n        // for(idt\
    \ i=j;i<j+m;++i){\n        //     auto fi=load256(f+i);\n        //     fi=mul(fi,rr,Niv,Mod);\n\
    \        //     rr=shrk32(mul_bfxd(rr,load256(info->rt4+__builtin_ctzll(~i)),load256(info->rt4niv+__builtin_ctzll(~i)),Mod),Mod);\n\
    \        //     fi=mul_bfxd(Ladd32(neg32_m<0xf0>(fi,Mod2),_mm256_permute2x128_si256(fi,fi,1),Mod2),pr4,pr4Niv,Mod);\n\
    \        //     fi=mul_bfxd(Ladd32(neg32_m<0xcc>(fi,Mod2),_mm256_shuffle_epi32(fi,0x4e),Mod2),pr2,pr2Niv,Mod);\n\
    \        //     fi=sub32(_mm256_shuffle_epi32(fi,0xb1),neg32_m<0x55>(fi,Mod2),Mod2);\n\
    \        //     store256(f+i,fi);\n        // }\n    }\n}\ntemplate<bool shrk=false>inline\
    \ void vector_dit(I256*const f,idt n,const FNTT32_info*const info){\n    alignas(32)\
    \ std::array<u32,8> st_1[_mxlg>>1];\n    const I256 Mod=_mm256_set1_epi32(info->mod),Mod2=_mm256_set1_epi32(info->mod2),Niv=_mm256_set1_epi32(info->niv);\n\
    \    const I256 Img=_mm256_set1_epi32(info->img),ImgNiv=_mm256_set1_epi32(info->imgniv),id=_mm256_setr_epi32(0,2,0,4,0,2,0,4);\n\
    \    const int lgn=__builtin_ctzll(n);\n    std::fill(st_1,st_1+(_lg_itth>>1),info->bwbr);\n\
    \    std::fill(st_1+(_lg_itth>>1),st_1+(_mxlg>>1),info->bwbi);\n    const idt\
    \ nn=n>>(lgn&1),mm=std::min(nn,_itth);\n    // I256 rr=_mm256_set1_epi32((info->mod-1)>>(lgn+3));\n\
    \    for(idt j=0;j<n;j+=mm){\n        // const auto pr2=load256(&info->pr2i),pr4=load256(&info->pr4i);\n\
    \        // const auto pr2Niv=load256(&info->pr2iniv),pr4Niv=load256(&info->pr4iniv);\n\
    \        // for(idt i=j;i<j+mm;++i){\n        //     auto fi=load256(f+i);\n \
    \       //     const auto rt=rr;\n        //     rr=shrk32(mul_bfxd(rr,load256(info->rt4i+__builtin_ctzll(~i)),load256(info->rt4iniv+__builtin_ctzll(~i)),Mod),Mod);\n\
    \        //     fi=mul_bfxd(Ladd32(neg32_m<0xaa>(fi,Mod2),_mm256_shuffle_epi32(fi,0xb1),Mod2),pr2,pr2Niv,Mod);\n\
    \        //     fi=mul_bfxd(Ladd32(neg32_m<0xcc>(fi,Mod2),_mm256_shuffle_epi32(fi,0x4e),Mod2),pr4,pr4Niv,Mod);\n\
    \        //     fi=mul(Ladd32(neg32_m<0xf0>(fi,Mod2),_mm256_permute2x128_si256(fi,fi,1),Mod2),rt,Niv,Mod);\n\
    \        //     store256(f+i,fi);\n        // }\n        I256*const g=f+j;\n \
    \       int t=2,p=0;\n        for(idt l=4,L=1;l<=mm;L=l,l<<=2,t+=2,++p){\n   \
    \         auto rt=load256(st_1+p);\n            for(idt i=0,k=j>>t;i<mm;i+=l,++k){\n\
    \                const auto r1=_mm256_permutevar8x32_epi32(rt,id);\n         \
    \       const auto r2=_mm256_shuffle_epi32(r1,_MM_PERM_BBBB);\n              \
    \  const auto r3=_mm256_shuffle_epi32(r1,_MM_PERM_DDDD);\n                for(idt\
    \ j=0;j<L;++j){\n                    auto const p0=g+i+j,p1=p0+L,p2=p1+L,p3=p2+L;\n\
    \                    const auto f0=load256(p0),f1=load256(p1),f2=load256(p2),f3=load256(p3);\n\
    \                    const auto g0=add32(f0,f1,Mod2),g1=sub32(f0,f1,Mod2);\n \
    \                   const auto g2=add32(f2,f3,Mod2),g3=mul_bsmfxd(Lsub32(f3,f2,Mod2),Img,ImgNiv,Mod);\n\
    \                    const auto h0=Ladd32(g0,g2,Mod2),h1=Ladd32(g1,g3,Mod2);\n\
    \                    const auto h2=Lsub32(g0,g2,Mod2),h3=Lsub32(g1,g3,Mod2);\n\
    \                    const auto u0=shrk32(h0,Mod2),u1=mul_bsm(h1,r1,Niv,Mod);\n\
    \                    const auto u2=mul_bsm(h2,r2,Niv,Mod),u3=mul_bsm(h3,r3,Niv,Mod);\n\
    \                    store256(p0,u0),store256(p1,u1),store256(p2,u2),store256(p3,u3);\n\
    \                }\n                rt=mul_upd_rt(rt,load256(info->rt3i+__builtin_ctzll(~k)),Mod);\n\
    \            }\n            store256(st_1+p,rt);\n        }\n        int tt=std::min(__builtin_ctzll(~(j>>_lg_itth))+_lg_itth,lgn);\n\
    \        for(idt L=_itth,l=L<<2;t<=tt;L=l,l<<=2,t+=2,++p){\n            if((j+_itth)==l){\n\
    \                if(shrk && l==n){\n                    for(idt i=0;i<L;++i){\n\
    \                        auto const p0=f+i,p1=p0+L,p2=p1+L,p3=p2+L;\n        \
    \                const auto f2=load256(p2),f3=load256(p3),f0=load256(p0),f1=load256(p1);\n\
    \                        const auto g3=mul_bsmfxd(Lsub32(f3,f2,Mod2),Img,ImgNiv,Mod),g2=add32(f2,f3,Mod2);\n\
    \                        const auto g0=add32(f0,f1,Mod2),g1=sub32(f0,f1,Mod2);\n\
    \                        const auto h0=add32(g0,g2,Mod2),h1=add32(g1,g3,Mod2);\n\
    \                        const auto h2=sub32(g0,g2,Mod2),h3=sub32(g1,g3,Mod2);\n\
    \                        const auto u0=shrk32(h0,Mod),u1=shrk32(h1,Mod);\n   \
    \                     const auto u2=shrk32(h2,Mod),u3=shrk32(h3,Mod);\n      \
    \                  store256(p0,u0),store256(p1,u1),store256(p2,u2),store256(p3,u3);\n\
    \                    }\n                }\n                else{\n           \
    \         for(idt i=0;i<L;++i){\n                        auto const p0=f+i,p1=p0+L,p2=p1+L,p3=p2+L;\n\
    \                        const auto f2=load256(p2),f3=load256(p3),f0=load256(p0),f1=load256(p1);\n\
    \                        const auto g3=mul_bsmfxd(Lsub32(f3,f2,Mod2),Img,ImgNiv,Mod),g2=add32(f2,f3,Mod2);\n\
    \                        const auto g0=add32(f0,f1,Mod2),g1=sub32(f0,f1,Mod2);\n\
    \                        const auto h0=add32(g0,g2,Mod2),h1=add32(g1,g3,Mod2);\n\
    \                        const auto h2=sub32(g0,g2,Mod2),h3=sub32(g1,g3,Mod2);\n\
    \                        store256(p0,h0),store256(p1,h1),store256(p2,h2),store256(p3,h3);\n\
    \                    }\n                }\n            }\n            else{\n\
    \                auto rt=load256(st_1+p);\n                const auto r1=_mm256_permutevar8x32_epi32(rt,id);\n\
    \                const auto r1Niv=_mm256_permutevar8x32_epi32(_mm256_mul_epu32(rt,Niv),id);\n\
    \                rt=mul_upd_rt(rt,load256(info->rt3i+__builtin_ctzll(~j>>t)),Mod);\n\
    \                const auto r2=_mm256_shuffle_epi32(r1,_MM_PERM_BBBB),r3=_mm256_shuffle_epi32(r1,_MM_PERM_DDDD);\n\
    \                const auto r2Niv=_mm256_shuffle_epi32(r1Niv,_MM_PERM_BBBB),r3Niv=_mm256_shuffle_epi32(r1Niv,_MM_PERM_DDDD);\n\
    \                store256(st_1+p,rt);\n                for(idt i=0;i<L;++i){\n\
    \                    auto const p0=f+j+_itth-l+i,p1=p0+L,p2=p1+L,p3=p2+L;\n  \
    \                  const auto f0=load256(p0),f1=load256(p1),f2=load256(p2),f3=load256(p3);\n\
    \                    const auto g0=add32(f0,f1,Mod2),g1=sub32(f0,f1,Mod2);\n \
    \                   const auto g2=add32(f2,f3,Mod2),g3=mul_bsmfxd(Lsub32(f3,f2,Mod2),Img,ImgNiv,Mod);\n\
    \                    const auto h0=Ladd32(g0,g2,Mod2),h1=Ladd32(g1,g3,Mod2);\n\
    \                    const auto h2=Lsub32(g0,g2,Mod2),h3=Lsub32(g1,g3,Mod2);\n\
    \                    const auto u0=shrk32(h0,Mod2),u1=mul_bsmfxd(h1,r1,r1Niv,Mod);\n\
    \                    const auto u2=mul_bsmfxd(h2,r2,r2Niv,Mod),u3=mul_bsmfxd(h3,r3,r3Niv,Mod);\n\
    \                    store256(p0,u0),store256(p1,u1),store256(p2,u2),store256(p3,u3);\n\
    \                }\n            }\n        }\n    }\n    if(shrk && nn==n && n<=_itth){\n\
    \        for(idt i=0;i<n;++i){\n            const auto f0=load256(f+i);\n    \
    \        store256(f+i,shrk32(f0,Mod));\n        }\n    }\n    if(nn!=n){\n   \
    \     for(idt i=0;i<nn;++i){\n            auto const p0=f+i,p1=f+nn+i;\n     \
    \       const auto f0=load256(p0),f1=load256(p1);\n            const auto g0=add32(f0,f1,Mod2),g1=sub32(f0,f1,Mod2);\n\
    \            if constexpr(shrk){\n                const auto h0=shrk32(g0,Mod),h1=shrk32(g1,Mod);\n\
    \                store256(p0,h0),store256(p1,h1);\n            }\n           \
    \ else{\n                store256(p0,g0),store256(p1,g1);\n            }\n   \
    \     }\n    }\n}\n// Returns fx * f[0,8) * g[0,8) (mod x^8 - ww).\n[[gnu::always_inline]]\
    \ inline I256 convolve8(const I256*f,const I256*g,I256 ww,I256 fx,I256 Niv,I256\
    \ Mod,I256 Mod2){\n    const auto raa=load256(f),rbb=load256(g);\n    const auto\
    \ taa=shrk32(raa,Mod2),bb=shrk32(mul_bsm(rbb,fx,Niv,Mod),Mod);\n    const auto\
    \ aw=shrk32(mul_bsm(taa,ww,Niv,Mod),Mod);\n    const auto aa=shrk32(taa,Mod);\n\
    \    const auto awa=_mm256_permute2x128_si256(aa,aw,3);\n    \n    const auto\
    \ b0=_mm256_permute4x64_epi64(bb,0x00),b1=_mm256_shuffle_epi32(b0,_MM_PERM_CDAB);\n\
    \    const auto a0=aa,a1=_mm256_srli_epi64(a0,32);\n    const auto aw7=_mm256_alignr_epi8(aa,awa,12);\n\
    \    auto res00=_mm256_mul_epu32(a0,b0);\n    auto res01=_mm256_mul_epu32(a1,b0);\n\
    \    auto res10=_mm256_mul_epu32(aw7,b1);\n    auto res11=_mm256_mul_epu32(a0,b1);\n\
    \n    const auto b2=_mm256_permute4x64_epi64(bb,0x55),b3=_mm256_shuffle_epi32(b2,_MM_PERM_CDAB);\n\
    \    const auto aw6=_mm256_alignr_epi8(aa,awa,8);\n    const auto aw5=_mm256_alignr_epi8(aa,awa,4);\n\
    \    res00=_mm256_add_epi64(res00,_mm256_mul_epu32(aw6,b2));\n    res01=_mm256_add_epi64(res01,_mm256_mul_epu32(aw7,b2));\n\
    \    res10=_mm256_add_epi64(res10,_mm256_mul_epu32(aw5,b3));\n    res11=_mm256_add_epi64(res11,_mm256_mul_epu32(aw6,b3));\n\
    \n    const auto b4=_mm256_permute4x64_epi64(bb,0xaa),b5=_mm256_shuffle_epi32(b4,_MM_PERM_CDAB);\n\
    \    const auto aw3=_mm256_alignr_epi8(awa,aw,12);\n    res00=_mm256_add_epi64(res00,_mm256_mul_epu32(awa,b4));\n\
    \    res01=_mm256_add_epi64(res01,_mm256_mul_epu32(aw5,b4));\n    res10=_mm256_add_epi64(res10,_mm256_mul_epu32(aw3,b5));\n\
    \    res11=_mm256_add_epi64(res11,_mm256_mul_epu32(awa,b5));\n\n    const auto\
    \ b6=_mm256_permute4x64_epi64(bb,0xff),b7=_mm256_shuffle_epi32(b6,_MM_PERM_CDAB);\n\
    \    const auto aw2=_mm256_alignr_epi8(awa,aw,8);\n    const auto aw1=_mm256_alignr_epi8(awa,aw,4);\n\
    \    res00=_mm256_add_epi64(res00,_mm256_mul_epu32(aw2,b6));\n    res01=_mm256_add_epi64(res01,_mm256_mul_epu32(aw3,b6));\n\
    \    res10=_mm256_add_epi64(res10,_mm256_mul_epu32(aw1,b7));\n    res11=_mm256_add_epi64(res11,_mm256_mul_epu32(aw2,b7));\n\
    \n    res00=_mm256_add_epi64(res00,res10);\n    res01=_mm256_add_epi64(res01,res11);\n\
    \n    return shrk32(reduce(res00,res01,Niv,Mod),Mod2);\n}\ninline void vector_convolution_direct(I256*f,const\
    \ I256*g,idt lm,const FNTT32_info*const info){\n    u32 RR=info->one;\n    const\
    \ auto mod=info->mod,niv=info->niv;\n    const auto Fx=_mm256_set1_epi32(mul_s((mod-((mod-1)>>(__builtin_ctzll(lm)))),info->r3,niv,mod));\n\
    \    const auto Niv=_mm256_set1_epi32(niv),Mod=_mm256_set1_epi32(mod),Mod2=_mm256_set1_epi32(info->mod2);\n\
    \    for(idt i=0;i<lm;++i){\n        store256(f+i,convolve8(f+i,g+i,_mm256_set1_epi32(RR),Fx,Niv,Mod,Mod2));\n\
    \        RR=mul(RR,info->RT1[__builtin_ctzll(~i)],niv,mod);\n    }\n}\ninline\
    \ void vector_convolution_accumulate(I256*const result,const I256*const f,\n \
    \                                         const I256*const g,idt lm,\n       \
    \                                   const FNTT32_info*const info){\n    u32 RR=info->one;\n\
    \    const auto mod=info->mod,niv=info->niv;\n    const auto Fx=_mm256_set1_epi32(mul_s((mod-((mod-1)>>(__builtin_ctzll(lm)))),info->r3,niv,mod));\n\
    \    const auto Niv=_mm256_set1_epi32(niv),Mod=_mm256_set1_epi32(mod),Mod2=_mm256_set1_epi32(info->mod2);\n\
    \    for(idt i=0;i<lm;++i){\n        const auto product=convolve8(f+i,g+i,_mm256_set1_epi32(RR),Fx,Niv,Mod,Mod2);\n\
    \        store256(result+i,add32(load256(result+i),product,Mod2));\n        RR=mul(RR,info->RT1[__builtin_ctzll(~i)],niv,mod);\n\
    \    }\n}\n\n}  // namespace fast998_v2\n}  // namespace internal\n}  // namespace\
    \ fps\n}  // namespace m1une\n\n#endif  // M1UNE_FPS_HAS_X86_SIMD\n\n\n#line 26\
    \ \"math/fps/convolution.hpp\"\n#ifdef M1UNE_FPS_HAS_X86_SIMD\n#pragma GCC pop_options\n\
    #endif\n\n#line 1 \"math/modint.hpp\"\n\n\n\n#line 7 \"math/modint.hpp\"\n#include\
    \ <iostream>\n#line 10 \"math/modint.hpp\"\n\nnamespace m1une {\nnamespace math\
    \ {\nnamespace modint_detail {\n\n// Some standard libraries exclude the 128-bit\
    \ extension in strict C++ mode.\ntemplate <class T>\nconcept IntegerInput = std::is_integral_v<T>\
    \ || std::is_same_v<T, __int128_t>\n                    || std::is_same_v<T, __uint128_t>;\n\
    \ntemplate <IntegerInput T>\nconstexpr uint32_t normalize(T value, uint32_t mod)\
    \ noexcept {\n    if constexpr (std::is_signed_v<T> || std::is_same_v<T, __int128_t>)\
    \ {\n        using Wide = std::conditional_t<(sizeof(T) > sizeof(int64_t)), T,\
    \ int64_t>;\n        Wide x = static_cast<Wide>(value) % static_cast<Wide>(mod);\n\
    \        if (x < 0) x += mod;\n        return static_cast<uint32_t>(x);\n    }\
    \ else {\n        return static_cast<uint32_t>(value % mod);\n    }\n}\n\n}  //\
    \ namespace modint_detail\n\ntemplate <uint32_t Modulus>\nstruct ModInt {\n  \
    \  static_assert(0 < Modulus, \"Modulus must be positive\");\n\n   private:\n\
    \    uint32_t _v;\n\n    // For moduli greater than one, zero marks a missing\
    \ inverse.\n    static constexpr uint32_t inverse_or_zero(uint32_t value) noexcept\
    \ {\n        int64_t a = Modulus, b = value, u = 0, v = 1;\n        while (b)\
    \ {\n            const int64_t t = a / b;\n            a -= t * b;\n         \
    \   std::swap(a, b);\n            u -= t * v;\n            std::swap(u, v);\n\
    \        }\n        if (a != 1) return 0;\n        if (u < 0) u += Modulus;\n\
    \        return static_cast<uint32_t>(u);\n    }\n\n    static constexpr auto\
    \ small_inverses = [] {\n        std::array<uint32_t, 16> table{};\n        for\
    \ (uint32_t i = 1; i <= table.size() && i < Modulus; ++i) {\n            table[i\
    \ - 1] = inverse_or_zero(i);\n        }\n        return table;\n    }();\n\n \
    \  public:\n    static constexpr uint32_t mod() {\n        return Modulus;\n \
    \   }\n\n    static constexpr ModInt raw(uint32_t v) noexcept {\n        ModInt\
    \ x;\n        x._v = v;\n        return x;\n    }\n\n    constexpr ModInt() noexcept\
    \ : _v(0) {}\n\n    template <modint_detail::IntegerInput Integer>\n    constexpr\
    \ ModInt(Integer v) noexcept : _v(modint_detail::normalize(v, Modulus)) {}\n\n\
    \    constexpr uint32_t val() const noexcept {\n        return _v;\n    }\n\n\
    \    constexpr ModInt& operator++() noexcept {\n        _v++;\n        if (_v\
    \ == Modulus) _v = 0;\n        return *this;\n    }\n\n    constexpr ModInt& operator--()\
    \ noexcept {\n        if (_v == 0) _v = Modulus;\n        _v--;\n        return\
    \ *this;\n    }\n\n    constexpr ModInt operator++(int) noexcept {\n        ModInt\
    \ res = *this;\n        ++*this;\n        return res;\n    }\n\n    constexpr\
    \ ModInt operator--(int) noexcept {\n        ModInt res = *this;\n        --*this;\n\
    \        return res;\n    }\n\n    constexpr ModInt& operator+=(const ModInt&\
    \ rhs) noexcept {\n        if constexpr (Modulus <= (uint32_t(1) << 31)) {\n \
    \           _v += rhs._v;\n            if (_v >= Modulus) _v -= Modulus;\n   \
    \     } else {\n            const uint64_t sum = uint64_t(_v) + rhs._v;\n    \
    \        _v = static_cast<uint32_t>(sum >= Modulus ? sum - Modulus : sum);\n \
    \       }\n        return *this;\n    }\n\n    constexpr ModInt& operator-=(const\
    \ ModInt& rhs) noexcept {\n        const bool borrow = _v < rhs._v;\n        _v\
    \ -= rhs._v;\n        if (borrow) _v += Modulus;\n        return *this;\n    }\n\
    \n    constexpr ModInt& operator*=(const ModInt& rhs) noexcept {\n        uint64_t\
    \ z = _v;\n        z *= rhs._v;\n        _v = static_cast<uint32_t>(z % Modulus);\n\
    \        return *this;\n    }\n\n    constexpr ModInt& operator/=(const ModInt&\
    \ rhs) noexcept {\n        return *this *= rhs.inv();\n    }\n\n    constexpr\
    \ ModInt operator-() const noexcept {\n        return raw(_v == 0 ? 0 : Modulus\
    \ - _v);\n    }\n\n    constexpr ModInt operator+(const ModInt& rhs) const noexcept\
    \ {\n        return ModInt(*this) += rhs;\n    }\n    constexpr ModInt operator-(const\
    \ ModInt& rhs) const noexcept {\n        return ModInt(*this) -= rhs;\n    }\n\
    \    constexpr ModInt operator*(const ModInt& rhs) const noexcept {\n        return\
    \ ModInt(*this) *= rhs;\n    }\n    constexpr ModInt operator/(const ModInt& rhs)\
    \ const noexcept {\n        return ModInt(*this) /= rhs;\n    }\n\n    constexpr\
    \ bool operator==(const ModInt& rhs) const noexcept {\n        return _v == rhs._v;\n\
    \    }\n    constexpr bool operator!=(const ModInt& rhs) const noexcept {\n  \
    \      return _v != rhs._v;\n    }\n\n    constexpr ModInt pow(long long n) const\
    \ noexcept {\n        ModInt res = raw(1 % Modulus);\n        ModInt x = n < 0\
    \ ? inv() : *this;\n        uint64_t exponent = n < 0 ? uint64_t(-(n + 1)) + 1\
    \ : uint64_t(n);\n        while (exponent > 0) {\n            if (exponent & 1)\
    \ res *= x;\n            x *= x;\n            exponent >>= 1;\n        }\n   \
    \     return res;\n    }\n\n    constexpr ModInt inv() const noexcept {\n    \
    \    const uint32_t index = _v - 1;\n        const uint32_t result = index < small_inverses.size()\n\
    \            ? small_inverses[index]\n            : inverse_or_zero(_v);\n   \
    \     assert(result != 0 || Modulus == 1);\n        return raw(result);\n    }\n\
    \n    friend std::ostream& operator<<(std::ostream& os, const ModInt& rhs) {\n\
    \        return os << rhs._v;\n    }\n\n    friend std::istream& operator>>(std::istream&\
    \ is, ModInt& rhs) {\n        long long v;\n        is >> v;\n        rhs = ModInt(v);\n\
    \        return is;\n    }\n};\n\nusing modint998244353 = ModInt<998244353>;\n\
    using modint1000000007 = ModInt<1000000007>;\n\ntemplate <int Id = 0>\nstruct\
    \ DynamicModInt {\n   private:\n    uint32_t _v;\n    inline static uint32_t _mod\
    \ = 1;\n\n   public:\n    static uint32_t mod() noexcept {\n        return _mod;\n\
    \    }\n\n    static void set_mod(uint32_t modulus) noexcept {\n        assert(modulus\
    \ > 0);\n        assert(modulus <= uint32_t(1) << 31);\n        _mod = modulus;\n\
    \    }\n\n    static DynamicModInt raw(uint32_t v) noexcept {\n        assert(v\
    \ < _mod);\n        DynamicModInt x;\n        x._v = v;\n        return x;\n \
    \   }\n\n    DynamicModInt() noexcept : _v(0) {}\n\n    template <modint_detail::IntegerInput\
    \ Integer>\n    DynamicModInt(Integer v) noexcept : _v(modint_detail::normalize(v,\
    \ _mod)) {}\n\n    uint32_t val() const noexcept {\n        return _v;\n    }\n\
    \n    DynamicModInt& operator++() noexcept {\n        _v++;\n        if (_v ==\
    \ _mod) _v = 0;\n        return *this;\n    }\n\n    DynamicModInt& operator--()\
    \ noexcept {\n        if (_v == 0) _v = _mod;\n        _v--;\n        return *this;\n\
    \    }\n\n    DynamicModInt operator++(int) noexcept {\n        DynamicModInt\
    \ result = *this;\n        ++*this;\n        return result;\n    }\n\n    DynamicModInt\
    \ operator--(int) noexcept {\n        DynamicModInt result = *this;\n        --*this;\n\
    \        return result;\n    }\n\n    DynamicModInt& operator+=(const DynamicModInt&\
    \ rhs) noexcept {\n        _v += rhs._v;\n        if (_v >= _mod) _v -= _mod;\n\
    \        return *this;\n    }\n\n    DynamicModInt& operator-=(const DynamicModInt&\
    \ rhs) noexcept {\n        _v -= rhs._v;\n        if (_v >= _mod) _v += _mod;\n\
    \        return *this;\n    }\n\n    DynamicModInt& operator*=(const DynamicModInt&\
    \ rhs) noexcept {\n        _v = static_cast<uint32_t>(uint64_t(_v) * rhs._v %\
    \ _mod);\n        return *this;\n    }\n\n    DynamicModInt& operator/=(const\
    \ DynamicModInt& rhs) noexcept {\n        return *this *= rhs.inv();\n    }\n\n\
    \    DynamicModInt operator-() const noexcept {\n        return raw(_v == 0 ?\
    \ 0 : _mod - _v);\n    }\n\n    DynamicModInt operator+(const DynamicModInt& rhs)\
    \ const noexcept {\n        return DynamicModInt(*this) += rhs;\n    }\n\n   \
    \ DynamicModInt operator-(const DynamicModInt& rhs) const noexcept {\n       \
    \ return DynamicModInt(*this) -= rhs;\n    }\n\n    DynamicModInt operator*(const\
    \ DynamicModInt& rhs) const noexcept {\n        return DynamicModInt(*this) *=\
    \ rhs;\n    }\n\n    DynamicModInt operator/(const DynamicModInt& rhs) const noexcept\
    \ {\n        return DynamicModInt(*this) /= rhs;\n    }\n\n    bool operator==(const\
    \ DynamicModInt& rhs) const noexcept {\n        return _v == rhs._v;\n    }\n\n\
    \    bool operator!=(const DynamicModInt& rhs) const noexcept {\n        return\
    \ _v != rhs._v;\n    }\n\n    DynamicModInt pow(long long exponent) const noexcept\
    \ {\n        DynamicModInt result = raw(1 % _mod);\n        DynamicModInt base\
    \ = exponent < 0 ? inv() : *this;\n        uint64_t magnitude =\n            exponent\
    \ < 0 ? uint64_t(-(exponent + 1)) + 1 : uint64_t(exponent);\n        while (magnitude\
    \ > 0) {\n            if (magnitude & 1) result *= base;\n            base *=\
    \ base;\n            magnitude >>= 1;\n        }\n        return result;\n   \
    \ }\n\n    DynamicModInt inv() const noexcept {\n        int64_t a = _v, b = _mod,\
    \ u = 1, v = 0;\n        while (b) {\n            int64_t quotient = a / b;\n\
    \            a -= quotient * b;\n            std::swap(a, b);\n            u -=\
    \ quotient * v;\n            std::swap(u, v);\n        }\n        assert(a ==\
    \ 1);\n        u %= _mod;\n        if (u < 0) u += _mod;\n        return raw(static_cast<uint32_t>(u));\n\
    \    }\n\n    friend std::ostream& operator<<(std::ostream& os, const DynamicModInt&\
    \ rhs) {\n        return os << rhs._v;\n    }\n\n    friend std::istream& operator>>(std::istream&\
    \ is, DynamicModInt& rhs) {\n        long long value;\n        is >> value;\n\
    \        rhs = DynamicModInt(value);\n        return is;\n    }\n};\n\n}  // namespace\
    \ math\n}  // namespace m1une\n\n\n#line 31 \"math/fps/convolution.hpp\"\n\nnamespace\
    \ m1une {\nnamespace fps {\n\nnamespace internal {\n\ntemplate <class Mint, class\
    \ = void>\nstruct has_static_modulus : std::false_type {};\n\ntemplate <class\
    \ Mint>\nstruct has_static_modulus<\n    Mint, std::void_t<decltype(std::integral_constant<uint32_t,\
    \ Mint::mod()>{})>>\n    : std::true_type {};\n\nconstexpr uint32_t primitive_root_constexpr(uint32_t\
    \ mod) {\n    if (mod == 2) return 1;\n    if (mod == 167772161) return 3;\n \
    \   if (mod == 469762049) return 3;\n    if (mod == 754974721) return 11;\n  \
    \  if (mod == 998244353) return 3;\n    if (mod == 1224736769) return 3;\n\n \
    \   uint32_t divisors[32] = {};\n    int count = 0;\n    uint32_t x = mod - 1;\n\
    \    for (uint32_t p = 2; uint64_t(p) * p <= x; p++) {\n        if (x % p != 0)\
    \ continue;\n        divisors[count++] = p;\n        while (x % p == 0) x /= p;\n\
    \    }\n    if (x > 1) divisors[count++] = x;\n\n    for (uint32_t g = 2;; g++)\
    \ {\n        bool ok = true;\n        for (int i = 0; i < count; i++) {\n    \
    \        uint64_t value = 1;\n            uint64_t base = g;\n            uint32_t\
    \ exponent = (mod - 1) / divisors[i];\n            while (exponent > 0) {\n  \
    \              if (exponent & 1) value = value * base % mod;\n               \
    \ base = base * base % mod;\n                exponent >>= 1;\n            }\n\
    \            if (value == 1) {\n                ok = false;\n                break;\n\
    \            }\n        }\n        if (ok) return g;\n    }\n}\n\nconstexpr int\
    \ two_adic_order(uint32_t x) {\n    int result = 0;\n    while ((x & 1) == 0)\
    \ {\n        x >>= 1;\n        result++;\n    }\n    return result;\n}\n\ntemplate\
    \ <class Mint>\nstruct NttRoots {\n    static constexpr int max_base = two_adic_order(Mint::mod()\
    \ - 1);\n    std::array<Mint, max_base + 1> root;\n    std::array<Mint, max_base\
    \ + 1> inverse_root;\n    std::array<Mint, max_base> rate;\n    std::array<Mint,\
    \ max_base> inverse_rate;\n    std::array<Mint, max_base> rate_radix4;\n    std::array<Mint,\
    \ max_base> inverse_rate_radix4;\n\n    NttRoots() {\n        constexpr uint32_t\
    \ primitive_root = primitive_root_constexpr(Mint::mod());\n        for (int level\
    \ = 1; level <= max_base; level++) {\n            root[level] = Mint(primitive_root).pow((Mint::mod()\
    \ - 1) >> level);\n            inverse_root[level] = root[level].inv();\n    \
    \    }\n        Mint product = 1;\n        Mint inverse_product = 1;\n       \
    \ for (int i = 0; i + 1 < max_base; i++) {\n            rate[i] = root[i + 2]\
    \ * product;\n            inverse_rate[i] = inverse_root[i + 2] * inverse_product;\n\
    \            product *= inverse_root[i + 2];\n            inverse_product *= root[i\
    \ + 2];\n        }\n        product = 1;\n        inverse_product = 1;\n     \
    \   for (int i = 0; i + 2 < max_base; i++) {\n            rate_radix4[i] = root[i\
    \ + 3] * product;\n            inverse_rate_radix4[i] = inverse_root[i + 3] *\
    \ inverse_product;\n            product *= inverse_root[i + 3];\n            inverse_product\
    \ *= root[i + 3];\n        }\n    }\n};\n\ntemplate <class Mint>\nconst NttRoots<Mint>&\
    \ ntt_roots() {\n    static const NttRoots<Mint> roots;\n    return roots;\n}\n\
    \ntemplate <class Mint>\nvoid ntt(std::vector<Mint>& a, bool inverse, bool normalize\
    \ = true) {\n    const int n = int(a.size());\n    assert(n > 0 && (n & (n - 1))\
    \ == 0);\n    assert((Mint::mod() - 1) % uint32_t(n) == 0);\n\n    const auto&\
    \ roots = ntt_roots<Mint>();\n    const int height = two_adic_order(uint32_t(n));\n\
    \    if (!inverse) {\n        int phase = 0;\n        while (phase < height) {\n\
    \            if (height - phase == 1) {\n                const int width = 1 <<\
    \ (height - phase - 1);\n                Mint twiddle = 1;\n                for\
    \ (int block = 0; block < (1 << phase); block++) {\n                    const\
    \ int offset = block << (height - phase);\n                    for (int i = 0;\
    \ i < width; i++) {\n                        const Mint left = a[offset + i];\n\
    \                        const Mint right = a[offset + i + width] * twiddle;\n\
    \                        a[offset + i] = left + right;\n                     \
    \   a[offset + i + width] = left - right;\n                    }\n           \
    \         if (block + 1 != (1 << phase))\n                        twiddle *= roots.rate[__builtin_ctz(~uint32_t(block))];\n\
    \                }\n                phase++;\n                continue;\n    \
    \        }\n\n            const int width = 1 << (height - phase - 2);\n     \
    \       Mint twiddle = 1;\n            const Mint imaginary = roots.root[2];\n\
    \            for (int block = 0; block < (1 << phase); block++) {\n          \
    \      const Mint twiddle2 = twiddle * twiddle;\n                const Mint twiddle3\
    \ = twiddle2 * twiddle;\n                const int offset = block << (height -\
    \ phase);\n                for (int i = 0; i < width; i++) {\n               \
    \     const uint64_t mod2 = uint64_t(Mint::mod()) * Mint::mod();\n           \
    \         const uint64_t a0 = a[offset + i].val();\n                    const\
    \ uint64_t a1 = uint64_t(a[offset + i + width].val()) * twiddle.val();\n     \
    \               const uint64_t a2 =\n                        uint64_t(a[offset\
    \ + i + 2 * width].val()) * twiddle2.val();\n                    const uint64_t\
    \ a3 =\n                        uint64_t(a[offset + i + 3 * width].val()) * twiddle3.val();\n\
    \                    const uint64_t a1na3i =\n                        uint64_t(Mint(a1\
    \ + mod2 - a3).val()) * imaginary.val();\n                    const uint64_t negative_a2\
    \ = mod2 - a2;\n                    a[offset + i] = Mint(a0 + a2 + a1 + a3);\n\
    \                    a[offset + i + width] = Mint(a0 + a2 + 2 * mod2 - a1 - a3);\n\
    \                    a[offset + i + 2 * width] = Mint(a0 + negative_a2 + a1na3i);\n\
    \                    a[offset + i + 3 * width] = Mint(a0 + negative_a2 + mod2\
    \ - a1na3i);\n                }\n                if (block + 1 != (1 << phase))\n\
    \                    twiddle *= roots.rate_radix4[__builtin_ctz(~uint32_t(block))];\n\
    \            }\n            phase += 2;\n        }\n    } else {\n        int\
    \ phase = height;\n        while (phase > 0) {\n            if (phase == 1) {\n\
    \                const int width = 1 << (height - phase);\n                Mint\
    \ twiddle = 1;\n                for (int block = 0; block < (1 << (phase - 1));\
    \ block++) {\n                    const int offset = block << (height - phase\
    \ + 1);\n                    for (int i = 0; i < width; i++) {\n             \
    \           const Mint left = a[offset + i];\n                        const Mint\
    \ right = a[offset + i + width];\n                        a[offset + i] = left\
    \ + right;\n                        a[offset + i + width] = (left - right) * twiddle;\n\
    \                    }\n                    if (block + 1 != (1 << (phase - 1)))\n\
    \                        twiddle *= roots.inverse_rate[__builtin_ctz(~uint32_t(block))];\n\
    \                }\n                phase--;\n                continue;\n    \
    \        }\n\n            const int width = 1 << (height - phase);\n         \
    \   Mint twiddle = 1;\n            const Mint inverse_imaginary = roots.inverse_root[2];\n\
    \            for (int block = 0; block < (1 << (phase - 2)); block++) {\n    \
    \            const Mint twiddle2 = twiddle * twiddle;\n                const Mint\
    \ twiddle3 = twiddle2 * twiddle;\n                const int offset = block <<\
    \ (height - phase + 2);\n                for (int i = 0; i < width; i++) {\n \
    \                   const uint64_t a0 = a[offset + i].val();\n               \
    \     const uint64_t a1 = a[offset + i + width].val();\n                    const\
    \ uint64_t a2 = a[offset + i + 2 * width].val();\n                    const uint64_t\
    \ a3 = a[offset + i + 3 * width].val();\n                    const uint64_t a2na3i\
    \ =\n                        uint64_t(Mint((Mint::mod() + a2 - a3) * inverse_imaginary.val()).val());\n\
    \                    a[offset + i] = Mint(a0 + a1 + a2 + a3);\n              \
    \      a[offset + i + width] =\n                        Mint((a0 + Mint::mod()\
    \ - a1 + a2na3i) * twiddle.val());\n                    a[offset + i + 2 * width]\
    \ = Mint(\n                        (a0 + a1 + 2ULL * Mint::mod() - a2 - a3) *\
    \ twiddle2.val());\n                    a[offset + i + 3 * width] = Mint(\n  \
    \                      (a0 + Mint::mod() - a1 + Mint::mod() - a2na3i) * twiddle3.val());\n\
    \                }\n                if (block + 1 != (1 << (phase - 2)))\n   \
    \                 twiddle *= roots.inverse_rate_radix4[__builtin_ctz(~uint32_t(block))];\n\
    \            }\n            phase -= 2;\n        }\n        if (normalize) {\n\
    \            const Mint inverse_n = Mint(n).inv();\n            for (Mint& value\
    \ : a) value *= inverse_n;\n        }\n    }\n}\n\n#ifdef M1UNE_FPS_HAS_X86_SIMD\n\
    \n#pragma GCC push_options\n_Pragma(\"GCC target(\\\"avx2,bmi\\\")\")\n\ntemplate\
    \ <class Mint>\n__attribute__((target(\"avx2,bmi\"), hot))\nstd::vector<Mint>\
    \ convolution_998244353_simd(const std::vector<Mint>& a,\n                   \
    \                          const std::vector<Mint>& b) {\n    const int result_size\
    \ = int(a.size() + b.size() - 1);\n    int n = 1;\n    while (n < result_size)\
    \ n <<= 1;\n    const bool squaring = &a == &b;\n    auto* transformed_a = static_cast<uint32_t*>(\n\
    \        ::operator new[](sizeof(uint32_t) * n, std::align_val_t(32)));\n    auto*\
    \ transformed_b = squaring\n                              ? transformed_a\n  \
    \                            : static_cast<uint32_t*>(::operator new[](\n    \
    \                                sizeof(uint32_t) * n, std::align_val_t(32)));\n\
    \    if constexpr (std::is_same_v<Mint, math::ModInt<998244353>>) {\n        static_assert(sizeof(Mint)\
    \ == sizeof(uint32_t) && std::is_trivially_copyable_v<Mint>);\n        std::memcpy(transformed_a,\
    \ a.data(), sizeof(uint32_t) * a.size());\n        if (!squaring)\n          \
    \  std::memcpy(transformed_b, b.data(), sizeof(uint32_t) * b.size());\n    } else\
    \ {\n        for (int i = 0; i < int(a.size()); i++) transformed_a[i] = a[i].val();\n\
    \        if (!squaring)\n            for (int i = 0; i < int(b.size()); i++) transformed_b[i]\
    \ = b[i].val();\n    }\n    std::memset(transformed_a + a.size(), 0, sizeof(uint32_t)\
    \ * (n - a.size()));\n    if (!squaring)\n        std::memset(transformed_b +\
    \ b.size(), 0, sizeof(uint32_t) * (n - b.size()));\n\n    static constexpr fast998_v2::FNTT32_info\
    \ transform(998244353);\n    const std::size_t vector_size = std::size_t(n) >>\
    \ 3;\n    fast998_v2::vector_dif(reinterpret_cast<__m256i*>(transformed_a), vector_size,\
    \ &transform);\n    if (!squaring)\n        fast998_v2::vector_dif(reinterpret_cast<__m256i*>(transformed_b),\
    \ vector_size,\n                              &transform);\n    fast998_v2::vector_convolution_direct(\n\
    \        reinterpret_cast<__m256i*>(transformed_a),\n        reinterpret_cast<const\
    \ __m256i*>(transformed_b), vector_size, &transform);\n    fast998_v2::vector_dit<true>(reinterpret_cast<__m256i*>(transformed_a),\
    \ vector_size,\n                                 &transform);\n\n    std::vector<Mint>\
    \ result(result_size);\n    for (int j = 0; j < result_size; j++) result[j] =\
    \ Mint::raw(transformed_a[j]);\n    ::operator delete[](transformed_a, std::align_val_t(32));\n\
    \    if (!squaring) ::operator delete[](transformed_b, std::align_val_t(32));\n\
    \    return result;\n}\n\n#pragma GCC pop_options\n\n#endif\n\n}  // namespace\
    \ internal\n\ntemplate <class Mint>\nstd::vector<Mint> convolution_naive(const\
    \ std::vector<Mint>& a, const std::vector<Mint>& b) {\n    if (a.empty() || b.empty())\
    \ return {};\n    std::vector<Mint> result(a.size() + b.size() - 1);\n    if (a.size()\
    \ < b.size()) {\n        for (int i = 0; i < int(a.size()); i++) {\n         \
    \   for (int j = 0; j < int(b.size()); j++) result[i + j] += a[i] * b[j];\n  \
    \      }\n    } else {\n        for (int j = 0; j < int(b.size()); j++) {\n  \
    \          for (int i = 0; i < int(a.size()); i++) result[i + j] += a[i] * b[j];\n\
    \        }\n    }\n    return result;\n}\n\ntemplate <class Mint>\nstd::vector<Mint>\
    \ convolution_ntt(const std::vector<Mint>& a, const std::vector<Mint>& b) {\n\
    \    const int result_size = int(a.size() + b.size() - 1);\n    int n = 1;\n \
    \   while (n < result_size) n <<= 1;\n    assert((Mint::mod() - 1) % uint32_t(n)\
    \ == 0);\n\n#ifdef M1UNE_FPS_HAS_X86_SIMD\n    if constexpr (Mint::mod() == 998244353)\
    \ {\n        if (n >= 64 && __builtin_cpu_supports(\"avx2\"))\n            return\
    \ internal::convolution_998244353_simd(a, b);\n    }\n#endif\n\n    // Allocate\
    \ the padded buffers directly.  Constructing from the inputs and\n    // then\
    \ resizing used to allocate and copy both large operands twice.\n    const bool\
    \ squaring = &a == &b;\n    std::vector<Mint> fa(n);\n    std::copy(a.begin(),\
    \ a.end(), fa.begin());\n    internal::ntt(fa, false);\n    const Mint inverse_n\
    \ = Mint(n).inv();\n    if (squaring) {\n        for (int i = 0; i < n; i++) fa[i]\
    \ *= fa[i] * inverse_n;\n    } else {\n        std::vector<Mint> fb(n);\n    \
    \    std::copy(b.begin(), b.end(), fb.begin());\n        internal::ntt(fb, false);\n\
    \        for (int i = 0; i < n; i++) fa[i] *= fb[i] * inverse_n;\n    }\n    internal::ntt(fa,\
    \ true, false);\n    fa.resize(result_size);\n    return fa;\n}\n\nnamespace internal\
    \ {\n\ntemplate <class Mint>\nstd::vector<Mint> convolution_998244353_blocked_scalar(const\
    \ std::vector<Mint>& a,\n                                                    \
    \   const std::vector<Mint>& b,\n                                            \
    \           int transform_size) {\n    assert(Mint::mod() == 998244353);\n   \
    \ assert(transform_size >= 2 && (transform_size & (transform_size - 1)) == 0);\n\
    \    assert((Mint::mod() - 1) % uint32_t(transform_size) == 0);\n\n    const int\
    \ block_size = transform_size / 2;\n    const int a_blocks = int((a.size() + block_size\
    \ - 1) / block_size);\n    const int b_blocks = int((b.size() + block_size - 1)\
    \ / block_size);\n\n    auto transform_blocks = [&](const std::vector<Mint>& values,\
    \ int block_count) {\n        std::vector<std::vector<Mint>> blocks;\n       \
    \ blocks.reserve(block_count);\n        for (int block = 0; block < block_count;\
    \ block++) {\n            const int begin = block * block_size;\n            const\
    \ int count = std::min(block_size, int(values.size()) - begin);\n            std::vector<Mint>\
    \ transformed(transform_size);\n            std::copy_n(values.begin() + begin,\
    \ count, transformed.begin());\n            ntt(transformed, false);\n       \
    \     blocks.emplace_back(std::move(transformed));\n        }\n        return\
    \ blocks;\n    };\n\n    std::vector<std::vector<Mint>> transformed_a = transform_blocks(a,\
    \ a_blocks);\n    std::vector<std::vector<Mint>> transformed_b = transform_blocks(b,\
    \ b_blocks);\n    const int result_size = int(a.size() + b.size() - 1);\n    std::vector<Mint>\
    \ result(result_size);\n    std::vector<Mint> transformed_result(transform_size);\n\
    \    for (int diagonal = 0; diagonal < a_blocks + b_blocks - 1; diagonal++) {\n\
    \        std::fill(transformed_result.begin(), transformed_result.end(), Mint(0));\n\
    \        const int first_a = std::max(0, diagonal - (b_blocks - 1));\n       \
    \ const int last_a = std::min(a_blocks - 1, diagonal);\n        for (int a_block\
    \ = first_a; a_block <= last_a; a_block++) {\n            const int b_block =\
    \ diagonal - a_block;\n            for (int i = 0; i < transform_size; i++)\n\
    \                transformed_result[i] +=\n                    transformed_a[a_block][i]\
    \ * transformed_b[b_block][i];\n        }\n        ntt(transformed_result, true);\n\
    \n        const int output_offset = diagonal * block_size;\n        const int\
    \ output_count = std::min(transform_size, result_size - output_offset);\n    \
    \    for (int i = 0; i < output_count; i++)\n            result[output_offset\
    \ + i] += transformed_result[i];\n    }\n    return result;\n}\n\n#ifdef M1UNE_FPS_HAS_X86_SIMD\n\
    \nclass AlignedUint32Buffer {\n   private:\n    uint32_t* data_;\n\n   public:\n\
    \    explicit AlignedUint32Buffer(std::size_t size)\n        : data_(static_cast<uint32_t*>(\n\
    \              ::operator new[](sizeof(uint32_t) * size, std::align_val_t(32))))\
    \ {}\n\n    AlignedUint32Buffer(const AlignedUint32Buffer&) = delete;\n    AlignedUint32Buffer&\
    \ operator=(const AlignedUint32Buffer&) = delete;\n\n    AlignedUint32Buffer(AlignedUint32Buffer&&\
    \ other) noexcept : data_(other.data_) {\n        other.data_ = nullptr;\n   \
    \ }\n\n    AlignedUint32Buffer& operator=(AlignedUint32Buffer&& other) noexcept\
    \ {\n        if (this == &other) return *this;\n        ::operator delete[](data_,\
    \ std::align_val_t(32));\n        data_ = other.data_;\n        other.data_ =\
    \ nullptr;\n        return *this;\n    }\n\n    ~AlignedUint32Buffer() {\n   \
    \     ::operator delete[](data_, std::align_val_t(32));\n    }\n\n    uint32_t*\
    \ data() {\n        return data_;\n    }\n\n    const uint32_t* data() const {\n\
    \        return data_;\n    }\n};\n\ntemplate <class Mint>\n__attribute__((target(\"\
    avx2,bmi\"), hot))\nstd::vector<Mint> convolution_998244353_blocked_simd(const\
    \ std::vector<Mint>& a,\n                                                    \
    \ const std::vector<Mint>& b,\n                                              \
    \       int transform_size) {\n    assert(Mint::mod() == 998244353);\n    assert(transform_size\
    \ >= 64 && (transform_size & (transform_size - 1)) == 0);\n    assert((Mint::mod()\
    \ - 1) % uint32_t(transform_size) == 0);\n\n    const int block_size = transform_size\
    \ / 2;\n    const int a_blocks = int((a.size() + block_size - 1) / block_size);\n\
    \    const int b_blocks = int((b.size() + block_size - 1) / block_size);\n   \
    \ static constexpr fast998_v2::FNTT32_info transform(998244353);\n    const std::size_t\
    \ vector_size = std::size_t(transform_size) / 8;\n\n    auto transform_blocks\
    \ = [&](const std::vector<Mint>& values, int block_count) {\n        std::vector<AlignedUint32Buffer>\
    \ blocks;\n        blocks.reserve(block_count);\n        for (int block = 0; block\
    \ < block_count; block++) {\n            const int begin = block * block_size;\n\
    \            const int count = std::min(block_size, int(values.size()) - begin);\n\
    \            AlignedUint32Buffer transformed(transform_size);\n            if\
    \ constexpr (std::is_same_v<Mint, math::ModInt<998244353>>) {\n              \
    \  static_assert(sizeof(Mint) == sizeof(uint32_t) &&\n                       \
    \       std::is_trivially_copyable_v<Mint>);\n                std::memcpy(transformed.data(),\
    \ values.data() + begin,\n                            sizeof(uint32_t) * count);\n\
    \            } else {\n                for (int i = 0; i < count; i++)\n     \
    \               transformed.data()[i] = values[begin + i].val();\n           \
    \ }\n            std::memset(transformed.data() + count, 0,\n                \
    \        sizeof(uint32_t) * (transform_size - count));\n            fast998_v2::vector_dif(reinterpret_cast<__m256i*>(transformed.data()),\n\
    \                                   vector_size, &transform);\n            blocks.emplace_back(std::move(transformed));\n\
    \        }\n        return blocks;\n    };\n\n    std::vector<AlignedUint32Buffer>\
    \ transformed_a = transform_blocks(a, a_blocks);\n    std::vector<AlignedUint32Buffer>\
    \ transformed_b = transform_blocks(b, b_blocks);\n    const int result_size =\
    \ int(a.size() + b.size() - 1);\n    std::vector<Mint> result(result_size);\n\
    \    AlignedUint32Buffer transformed_result(transform_size);\n    for (int diagonal\
    \ = 0; diagonal < a_blocks + b_blocks - 1; diagonal++) {\n        std::memset(transformed_result.data(),\
    \ 0, sizeof(uint32_t) * transform_size);\n        const int first_a = std::max(0,\
    \ diagonal - (b_blocks - 1));\n        const int last_a = std::min(a_blocks -\
    \ 1, diagonal);\n        for (int a_block = first_a; a_block <= last_a; a_block++)\
    \ {\n            const int b_block = diagonal - a_block;\n            fast998_v2::vector_convolution_accumulate(\n\
    \                reinterpret_cast<__m256i*>(transformed_result.data()),\n    \
    \            reinterpret_cast<const __m256i*>(transformed_a[a_block].data()),\n\
    \                reinterpret_cast<const __m256i*>(transformed_b[b_block].data()),\n\
    \                vector_size, &transform);\n        }\n        fast998_v2::vector_dit<true>(\n\
    \            reinterpret_cast<__m256i*>(transformed_result.data()), vector_size,\n\
    \            &transform);\n\n        const int output_offset = diagonal * block_size;\n\
    \        const int output_count = std::min(transform_size, result_size - output_offset);\n\
    \        for (int i = 0; i < output_count; i++) {\n            uint32_t value\
    \ = result[output_offset + i].val() + transformed_result.data()[i];\n        \
    \    if (value >= Mint::mod()) value -= Mint::mod();\n            result[output_offset\
    \ + i] = Mint::raw(value);\n        }\n    }\n    return result;\n}\n\n#endif\n\
    \ntemplate <class Mint>\nstd::vector<Mint> convolution_998244353_blocked(const\
    \ std::vector<Mint>& a,\n                                                const\
    \ std::vector<Mint>& b,\n                                                int transform_size\
    \ = 1 << 23) {\n#ifdef M1UNE_FPS_HAS_X86_SIMD\n    if (transform_size >= 64 &&\
    \ __builtin_cpu_supports(\"avx2\"))\n        return convolution_998244353_blocked_simd(a,\
    \ b, transform_size);\n#endif\n    return convolution_998244353_blocked_scalar(a,\
    \ b, transform_size);\n}\n\n}  // namespace internal\n\ntemplate <class Mint>\n\
    std::vector<Mint> convolution(const std::vector<Mint>& a, const std::vector<Mint>&\
    \ b) {\n    if (a.empty() || b.empty()) return {};\n    if (std::min(a.size(),\
    \ b.size()) <= 32) return convolution_naive(a, b);\n\n    const int result_size\
    \ = int(a.size() + b.size() - 1);\n    int n = 1;\n    while (n < result_size)\
    \ n <<= 1;\n    if constexpr (internal::has_static_modulus<Mint>::value) {\n \
    \       if constexpr (Mint::mod() == 998244353) {\n            if (n > (1 << 23))\n\
    \                return internal::convolution_998244353_blocked(a, b);\n     \
    \   }\n        if ((Mint::mod() - 1) % uint32_t(n) == 0) return convolution_ntt(a,\
    \ b);\n    }\n\n    using Mint1 = math::ModInt<167772161>;\n    using Mint2 =\
    \ math::ModInt<469762049>;\n    using Mint3 = math::ModInt<754974721>;\n    assert(n\
    \ <= (1 << 24));\n\n    [[maybe_unused]] const unsigned __int128 coefficient_bound\
    \ =\n        static_cast<unsigned __int128>(std::min(a.size(), b.size())) * (Mint::mod()\
    \ - 1) *\n        (Mint::mod() - 1);\n    [[maybe_unused]] const unsigned __int128\
    \ crt_modulus =\n        static_cast<unsigned __int128>(Mint1::mod()) * Mint2::mod()\
    \ * Mint3::mod();\n    assert(coefficient_bound < crt_modulus);\n\n    auto converted_convolution\
    \ = [&]<class OtherMint>() {\n        std::vector<OtherMint> converted_a(a.size());\n\
    \        std::vector<OtherMint> converted_b(b.size());\n        for (int i = 0;\
    \ i < int(a.size()); i++) converted_a[i] = OtherMint(a[i].val());\n        for\
    \ (int i = 0; i < int(b.size()); i++) converted_b[i] = OtherMint(b[i].val());\n\
    \        return convolution_ntt(converted_a, converted_b);\n    };\n    std::vector<Mint1>\
    \ c1 = converted_convolution.template operator()<Mint1>();\n    std::vector<Mint2>\
    \ c2 = converted_convolution.template operator()<Mint2>();\n    std::vector<Mint3>\
    \ c3 = converted_convolution.template operator()<Mint3>();\n    static const uint64_t\
    \ inverse_mod1_mod2 = Mint2(Mint1::mod()).inv().val();\n    static const uint64_t\
    \ mod1_mod3 = Mint1::mod() % Mint3::mod();\n    static const uint64_t mod1_mod2_mod3\
    \ =\n        mod1_mod3 * (Mint2::mod() % Mint3::mod()) % Mint3::mod();\n    static\
    \ const uint64_t inverse_mod1_mod2_mod3 = Mint3(uint32_t(mod1_mod2_mod3)).inv().val();\n\
    \n    const uint64_t target_mod = Mint::mod();\n    const uint64_t mod1_target\
    \ = Mint1::mod() % target_mod;\n    const uint64_t mod1_mod2_target = mod1_target\
    \ * (Mint2::mod() % target_mod) % target_mod;\n    std::vector<Mint> result(result_size);\n\
    \    for (int i = 0; i < result_size; i++) {\n        const uint64_t r1 = c1[i].val();\n\
    \        const uint64_t r2 = c2[i].val();\n        const uint64_t r3 = c3[i].val();\n\
    \        const uint64_t first =\n            (r2 + Mint2::mod() - r1 % Mint2::mod())\
    \ % Mint2::mod() * inverse_mod1_mod2 %\n            Mint2::mod();\n        const\
    \ uint64_t combined_mod3 =\n            (r1 % Mint3::mod() + mod1_mod3 * (first\
    \ % Mint3::mod())) % Mint3::mod();\n        const uint64_t second =\n        \
    \    (r3 + Mint3::mod() - combined_mod3) % Mint3::mod() * inverse_mod1_mod2_mod3\
    \ %\n            Mint3::mod();\n\n        uint64_t value = r1 % target_mod;\n\
    \        value = (value + mod1_target * (first % target_mod)) % target_mod;\n\
    \        value = (value + mod1_mod2_target * (second % target_mod)) % target_mod;\n\
    \        result[i] = Mint::raw(uint32_t(value));\n    }\n    return result;\n\
    }\n\n}  // namespace fps\n}  // namespace m1une\n\n#ifdef M1UNE_FPS_HAS_X86_SIMD\n\
    #undef M1UNE_FPS_HAS_X86_SIMD\n#endif\n\n\n#line 9 \"string/wildcard_pattern_matching.hpp\"\
    \n\nnamespace m1une {\nnamespace string {\n\nnamespace internal {\n\ntemplate\
    \ <class Mint>\nstd::vector<Mint> wildcard_mismatch_scores(\n    const std::string&\
    \ text,\n    const std::string& pattern,\n    char wildcard\n) {\n    int n =\
    \ int(text.size());\n    int m = int(pattern.size());\n    std::array<std::vector<Mint>,\
    \ 3> text_powers;\n    std::array<std::vector<Mint>, 3> pattern_powers;\n    for\
    \ (auto& powers : text_powers) powers.resize(n);\n    for (auto& powers : pattern_powers)\
    \ powers.resize(m);\n\n    auto encode = [wildcard](char character) {\n      \
    \  if (character == wildcard) return 0;\n        return int(static_cast<unsigned\
    \ char>(character)) + 1;\n    };\n    for (int i = 0; i < n; i++) {\n        Mint\
    \ value = encode(text[i]);\n        text_powers[0][i] = value;\n        text_powers[1][i]\
    \ = value * value;\n        text_powers[2][i] = value * value * value;\n    }\n\
    \    for (int i = 0; i < m; i++) {\n        Mint value = encode(pattern[m - 1\
    \ - i]);\n        pattern_powers[0][i] = value;\n        pattern_powers[1][i]\
    \ = value * value;\n        pattern_powers[2][i] = value * value * value;\n  \
    \  }\n\n    std::vector<Mint> scores(n - m + 1);\n    for (int power = 0; power\
    \ < 3; power++) {\n        std::vector<Mint> product = fps::convolution(\n   \
    \         text_powers[power],\n            pattern_powers[2 - power]\n       \
    \ );\n        Mint multiplier = power == 1 ? Mint(-2) : Mint(1);\n        for\
    \ (int start = 0; start <= n - m; start++) {\n            scores[start] += multiplier\
    \ * product[start + m - 1];\n        }\n    }\n    return scores;\n}\n\n}  //\
    \ namespace internal\n\n// result[i] is true exactly when pattern matches text[i,\
    \ i + pattern.size()).\n// The wildcard character matches every character on either\
    \ side.\ninline std::vector<bool> wildcard_pattern_matching(\n    const std::string&\
    \ text,\n    const std::string& pattern,\n    char wildcard = '*'\n) {\n    int\
    \ n = int(text.size());\n    int m = int(pattern.size());\n    if (m == 0) return\
    \ std::vector<bool>(n + 1, true);\n    if (n < m) return {};\n\n    using Mint1\
    \ = math::ModInt<469762049>;\n    using Mint2 = math::ModInt<754974721>;\n   \
    \ std::vector<Mint1> first_scores =\n        internal::wildcard_mismatch_scores<Mint1>(text,\
    \ pattern, wildcard);\n    std::vector<Mint2> second_scores =\n        internal::wildcard_mismatch_scores<Mint2>(text,\
    \ pattern, wildcard);\n\n    std::vector<bool> result(n - m + 1, false);\n   \
    \ for (int start = 0; start <= n - m; start++) {\n        result[start] = first_scores[start].val()\
    \ == 0 &&\n                        second_scores[start].val() == 0;\n    }\n \
    \   return result;\n}\n\n}  // namespace string\n}  // namespace m1une\n\n\n#line\
    \ 1 \"string/z_algorithm.hpp\"\n\n\n\n#line 6 \"string/z_algorithm.hpp\"\n\n#line\
    \ 8 \"string/z_algorithm.hpp\"\n\nnamespace m1une {\nnamespace string {\n\n//\
    \ Returns z[i] = LCP(sequence, sequence[i..]).\ntemplate <class Sequence>\nstd::vector<int>\
    \ z_algorithm(const Sequence& sequence) {\n    int n = int(detail::symbols(sequence).size());\n\
    \    if (n == 0) return {};\n\n    std::vector<int> z(n);\n    z[0] = n;\n   \
    \ int left = 0;\n    int right = 0;\n    for (int i = 1; i < n; i++) {\n     \
    \   if (i < right) z[i] = std::min(right - i, z[i - left]);\n        while (i\
    \ + z[i] < n && sequence[z[i]] == sequence[i + z[i]]) {\n            z[i]++;\n\
    \        }\n        if (right < i + z[i]) {\n            left = i;\n         \
    \   right = i + z[i];\n        }\n    }\n    return z;\n}\n\n}  // namespace string\n\
    }  // namespace m1une\n\n\n#line 32 \"string/all.hpp\"\n\n\n#line 4 \"verify/string/string_algorithms.test.cpp\"\
    \n\n#line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line 6 \"utilities/fast_io.hpp\"\
    \n#include <cerrno>\n#include <charconv>\n#line 9 \"utilities/fast_io.hpp\"\n\
    #include <cstdio>\n#include <cstdlib>\n#line 15 \"utilities/fast_io.hpp\"\n#include\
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
    \ m1une\n\n\n#line 12 \"verify/string/string_algorithms.test.cpp\"\n\nnamespace\
    \ {\n\nvoid test_byte_alphabets() {\n    using namespace m1une::string;\n    const\
    \ std::string text{char(255), '\\0', char(255)};\n    const std::vector<int> pattern{255,\
    \ 0, 255};\n\n    SuffixAutomaton<256, 0> automaton(text);\n    SuffixTree<256,\
    \ 0> tree(text);\n    assert(automaton.contains(pattern) && tree.contains(pattern));\n\
    \n    Eertree<256, 0> palindromes(text);\n    DequeEertree<256, 0> deque(text);\n\
    \    assert(palindromes.longest_suffix_length() == 3);\n    assert(deque.longest_suffix_length()\
    \ == 3);\n    PalindromeLexicographicalOrder<std::string, 256, 0> order(text);\n\
    \    assert(order.contains(text) && order.kth(0) == std::string(1, '\\0'));\n\n\
    \    AhoCorasick<256, 0> aho;\n    aho.insert(pattern);\n    aho.build();\n  \
    \  int matches = 0;\n    aho.match(text, [&](int end, int id) {\n        assert(end\
    \ == 3 && id == 0);\n        matches++;\n    });\n    assert(matches == 1);\n\
    }\n\nvoid test_literals() {\n    using namespace m1une::string;\n    assert(z_algorithm(\"\
    \").empty());\n    assert(z_algorithm(\"aba\") == std::vector<int>({3, 0, 1}));\n\
    \    assert(prefix_function(\"aba\") == std::vector<int>({0, 0, 1}));\n    assert(kmp_search(\"\
    aba\", \"a\") == std::vector<int>({0, 2}));\n    assert(kmp_search(\"ab\", \"\"\
    ).size() == 3);\n    assert(levenshtein_distance(\"ab\", \"\") == 2);\n    assert(levenshtein_distance(\"\
    ab\", \"a\", 1) == 1);\n    assert(longest_common_subsequence_length(\"aba\",\
    \ \"aa\") == 2);\n    assert(longest_common_subsequence(\"aba\", \"aa\").length()\
    \ == 2);\n    assert(longest_common_substring(\"aba\", \"ba\").length() == 2);\n\
    \    assert(lyndon_factor_boundaries(\"abc\") == std::vector<int>({0, 3}));\n\
    \    assert(minimum_cyclic_shift(\"ba\") == 1);\n    assert(manacher(\"aba\").size()\
    \ == 3);\n    assert(enumerate_runs(\"abab\").size() == 1);\n    auto sa = suffix_array(\"\
    aba\");\n    assert(sa == std::vector<int>({2, 0, 1}));\n    assert(lcp_array(\"\
    aba\", sa) == std::vector<int>({1, 0}));\n    assert(Eertree<>(\"aba\").size()\
    \ == 3);\n    assert(DequeEertree<>(\"aba\").size() == 3);\n    assert(SuffixAutomaton<>(\"\
    aba\").contains(\"ba\"));\n    assert(SuffixTree<>(\"aba\").count_occurrences(\"\
    a\") == 2);\n}\n\nvoid test_edge_cases() {\n    std::string empty;\n    assert(m1une::string::z_algorithm(empty).empty());\n\
    \    assert(m1une::string::prefix_function(empty).empty());\n    assert(m1une::string::suffix_array(empty).empty());\n\
    \    assert(m1une::string::lcp_array(empty, std::vector<int>()).empty());\n  \
    \  assert(m1une::string::lyndon_factor_boundaries(empty) == std::vector<int>(1,\
    \ 0));\n    assert(m1une::string::lyndon_factorization(empty).empty());\n    assert(m1une::string::minimum_cyclic_shift(empty)\
    \ == 0);\n\n    auto empty_palindromes = m1une::string::manacher(empty);\n   \
    \ assert(empty_palindromes.empty());\n    assert(empty_palindromes.longest_length()\
    \ == 0);\n    assert(empty_palindromes.is_palindrome(0, 0));\n\n    std::string\
    \ text = \"aaaa\";\n    assert(\n        m1une::string::kmp_search(text, std::string(\"\
    aa\")) ==\n        std::vector<int>({0, 1, 2})\n    );\n    assert(\n        m1une::string::kmp_search(text,\
    \ empty) ==\n        std::vector<int>({0, 1, 2, 3, 4})\n    );\n\n    std::vector<int>\
    \ values;\n    values.push_back(2);\n    values.push_back(-1);\n    values.push_back(2);\n\
    \    assert(\n        m1une::string::suffix_array(values) ==\n        std::vector<int>({1,\
    \ 2, 0})\n    );\n    assert(\n        m1une::string::z_algorithm(values) ==\n\
    \        std::vector<int>({3, 0, 1})\n    );\n    assert(\n        m1une::string::lyndon_factor_boundaries(values)\
    \ ==\n        std::vector<int>({0, 1, 3})\n    );\n    assert(m1une::string::minimum_cyclic_shift(values)\
    \ == 1);\n\n    std::string bytes;\n    bytes.push_back(char(255));\n    bytes.push_back(char(0));\n\
    \    bytes.push_back(char(128));\n    assert(\n        m1une::string::suffix_array(bytes)\
    \ ==\n        std::vector<int>({1, 2, 0})\n    );\n}\n\nvoid test_randomized()\
    \ {\n    std::uint64_t state = 31;\n    auto random = [&state]() {\n        state\
    \ ^= state << 7;\n        state ^= state >> 9;\n        return state;\n    };\n\
    \n    for (int trial = 0; trial < 1500; trial++) {\n        int n = int(random()\
    \ % 45);\n        std::string text(n, 'a');\n        for (char& character : text)\
    \ character = char('a' + random() % 4);\n\n        std::vector<int> z = m1une::string::z_algorithm(text);\n\
    \        for (int i = 0; i < n; i++) {\n            [[maybe_unused]] int expected\
    \ = 0;\n            while (\n                i + expected < n &&\n           \
    \     text[expected] == text[i + expected]\n            ) {\n                expected++;\n\
    \            }\n            assert(z[i] == expected);\n        }\n\n        std::vector<int>\
    \ prefix = m1une::string::prefix_function(text);\n        for (int i = 0; i <\
    \ n; i++) {\n            [[maybe_unused]] int expected = 0;\n            for (int\
    \ length = 1; length <= i; length++) {\n                if (\n               \
    \     text.substr(0, length) ==\n                    text.substr(i - length +\
    \ 1, length)\n                ) {\n                    expected = length;\n  \
    \              }\n            }\n            assert(prefix[i] == expected);\n\
    \        }\n\n        int pattern_length = int(random() % 12);\n        std::string\
    \ pattern(pattern_length, 'a');\n        for (char& character : pattern) character\
    \ = char('a' + random() % 4);\n        std::vector<int> expected_occurrences;\n\
    \        for (int i = 0; i + pattern_length <= n; i++) {\n            if (text.substr(i,\
    \ pattern_length) == pattern) {\n                expected_occurrences.push_back(i);\n\
    \            }\n        }\n        assert(\n            m1une::string::kmp_search(text,\
    \ pattern) ==\n            expected_occurrences\n        );\n\n        m1une::string::ManacherResult\
    \ palindromes =\n            m1une::string::manacher(text);\n        int longest\
    \ = 0;\n        for (int left = 0; left <= n; left++) {\n            for (int\
    \ right = left; right <= n; right++) {\n                bool expected = true;\n\
    \                for (int offset = 0; offset < (right - left) / 2; offset++) {\n\
    \                    if (text[left + offset] != text[right - 1 - offset]) {\n\
    \                        expected = false;\n                        break;\n \
    \                   }\n                }\n                assert(palindromes.is_palindrome(left,\
    \ right) == expected);\n                if (expected) longest = std::max(longest,\
    \ right - left);\n            }\n        }\n        assert(palindromes.longest_length()\
    \ == longest);\n\n        std::vector<int> suffixes = m1une::string::suffix_array(text);\n\
    \        std::vector<int> expected_suffixes(n);\n        std::iota(expected_suffixes.begin(),\
    \ expected_suffixes.end(), 0);\n        std::sort(\n            expected_suffixes.begin(),\n\
    \            expected_suffixes.end(),\n            [&text](int a, int b) {\n \
    \               return text.substr(a) < text.substr(b);\n            }\n     \
    \   );\n        assert(suffixes == expected_suffixes);\n\n        std::vector<int>\
    \ lcp = m1une::string::lcp_array(text, suffixes);\n        for (int i = 0; i +\
    \ 1 < n; i++) {\n            int expected = 0;\n            while (\n        \
    \        suffixes[i] + expected < n &&\n                suffixes[i + 1] + expected\
    \ < n &&\n                text[suffixes[i] + expected] ==\n                  \
    \  text[suffixes[i + 1] + expected]\n            ) {\n                expected++;\n\
    \            }\n            assert(lcp[i] == expected);\n        }\n\n       \
    \ std::vector<std::pair<int, int>> lyndon_factors =\n            m1une::string::lyndon_factorization(text);\n\
    \        int minimum_shift = m1une::string::minimum_cyclic_shift(text);\n    \
    \    assert(\n            (n == 0 && minimum_shift == 0) ||\n            (0 <=\
    \ minimum_shift && minimum_shift < n)\n        );\n        std::string restored;\n\
    \        std::vector<std::string> factor_words;\n        for (auto [left, right]\
    \ : lyndon_factors) {\n            assert(0 <= left && left < right && right <=\
    \ n);\n            std::string word = text.substr(left, right - left);\n     \
    \       restored += word;\n            factor_words.push_back(word);\n       \
    \ }\n        assert(restored == text);\n        for (int i = 0; i + 1 < int(factor_words.size());\
    \ i++) {\n            assert(!(factor_words[i] < factor_words[i + 1]));\n    \
    \    }\n    }\n}\n\n}  // namespace\n\nint main() {\n    m1une::utilities::FastInput\
    \ fast_input;\n    m1une::utilities::FastOutput fast_output;\n\n    test_literals();\n\
    \    test_byte_alphabets();\n    test_edge_cases();\n    test_randomized();\n\n\
    \    long long a, b;\n    fast_input >> a >> b;\n    fast_output << a + b << '\\\
    n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\n\n#include \"\
    ../../string/all.hpp\"\n\n#include <algorithm>\n#include <cassert>\n#include <cstdint>\n\
    #include \"../../utilities/fast_io.hpp\"\n#include <numeric>\n#include <string>\n\
    #include <vector>\n\nnamespace {\n\nvoid test_byte_alphabets() {\n    using namespace\
    \ m1une::string;\n    const std::string text{char(255), '\\0', char(255)};\n \
    \   const std::vector<int> pattern{255, 0, 255};\n\n    SuffixAutomaton<256, 0>\
    \ automaton(text);\n    SuffixTree<256, 0> tree(text);\n    assert(automaton.contains(pattern)\
    \ && tree.contains(pattern));\n\n    Eertree<256, 0> palindromes(text);\n    DequeEertree<256,\
    \ 0> deque(text);\n    assert(palindromes.longest_suffix_length() == 3);\n   \
    \ assert(deque.longest_suffix_length() == 3);\n    PalindromeLexicographicalOrder<std::string,\
    \ 256, 0> order(text);\n    assert(order.contains(text) && order.kth(0) == std::string(1,\
    \ '\\0'));\n\n    AhoCorasick<256, 0> aho;\n    aho.insert(pattern);\n    aho.build();\n\
    \    int matches = 0;\n    aho.match(text, [&](int end, int id) {\n        assert(end\
    \ == 3 && id == 0);\n        matches++;\n    });\n    assert(matches == 1);\n\
    }\n\nvoid test_literals() {\n    using namespace m1une::string;\n    assert(z_algorithm(\"\
    \").empty());\n    assert(z_algorithm(\"aba\") == std::vector<int>({3, 0, 1}));\n\
    \    assert(prefix_function(\"aba\") == std::vector<int>({0, 0, 1}));\n    assert(kmp_search(\"\
    aba\", \"a\") == std::vector<int>({0, 2}));\n    assert(kmp_search(\"ab\", \"\"\
    ).size() == 3);\n    assert(levenshtein_distance(\"ab\", \"\") == 2);\n    assert(levenshtein_distance(\"\
    ab\", \"a\", 1) == 1);\n    assert(longest_common_subsequence_length(\"aba\",\
    \ \"aa\") == 2);\n    assert(longest_common_subsequence(\"aba\", \"aa\").length()\
    \ == 2);\n    assert(longest_common_substring(\"aba\", \"ba\").length() == 2);\n\
    \    assert(lyndon_factor_boundaries(\"abc\") == std::vector<int>({0, 3}));\n\
    \    assert(minimum_cyclic_shift(\"ba\") == 1);\n    assert(manacher(\"aba\").size()\
    \ == 3);\n    assert(enumerate_runs(\"abab\").size() == 1);\n    auto sa = suffix_array(\"\
    aba\");\n    assert(sa == std::vector<int>({2, 0, 1}));\n    assert(lcp_array(\"\
    aba\", sa) == std::vector<int>({1, 0}));\n    assert(Eertree<>(\"aba\").size()\
    \ == 3);\n    assert(DequeEertree<>(\"aba\").size() == 3);\n    assert(SuffixAutomaton<>(\"\
    aba\").contains(\"ba\"));\n    assert(SuffixTree<>(\"aba\").count_occurrences(\"\
    a\") == 2);\n}\n\nvoid test_edge_cases() {\n    std::string empty;\n    assert(m1une::string::z_algorithm(empty).empty());\n\
    \    assert(m1une::string::prefix_function(empty).empty());\n    assert(m1une::string::suffix_array(empty).empty());\n\
    \    assert(m1une::string::lcp_array(empty, std::vector<int>()).empty());\n  \
    \  assert(m1une::string::lyndon_factor_boundaries(empty) == std::vector<int>(1,\
    \ 0));\n    assert(m1une::string::lyndon_factorization(empty).empty());\n    assert(m1une::string::minimum_cyclic_shift(empty)\
    \ == 0);\n\n    auto empty_palindromes = m1une::string::manacher(empty);\n   \
    \ assert(empty_palindromes.empty());\n    assert(empty_palindromes.longest_length()\
    \ == 0);\n    assert(empty_palindromes.is_palindrome(0, 0));\n\n    std::string\
    \ text = \"aaaa\";\n    assert(\n        m1une::string::kmp_search(text, std::string(\"\
    aa\")) ==\n        std::vector<int>({0, 1, 2})\n    );\n    assert(\n        m1une::string::kmp_search(text,\
    \ empty) ==\n        std::vector<int>({0, 1, 2, 3, 4})\n    );\n\n    std::vector<int>\
    \ values;\n    values.push_back(2);\n    values.push_back(-1);\n    values.push_back(2);\n\
    \    assert(\n        m1une::string::suffix_array(values) ==\n        std::vector<int>({1,\
    \ 2, 0})\n    );\n    assert(\n        m1une::string::z_algorithm(values) ==\n\
    \        std::vector<int>({3, 0, 1})\n    );\n    assert(\n        m1une::string::lyndon_factor_boundaries(values)\
    \ ==\n        std::vector<int>({0, 1, 3})\n    );\n    assert(m1une::string::minimum_cyclic_shift(values)\
    \ == 1);\n\n    std::string bytes;\n    bytes.push_back(char(255));\n    bytes.push_back(char(0));\n\
    \    bytes.push_back(char(128));\n    assert(\n        m1une::string::suffix_array(bytes)\
    \ ==\n        std::vector<int>({1, 2, 0})\n    );\n}\n\nvoid test_randomized()\
    \ {\n    std::uint64_t state = 31;\n    auto random = [&state]() {\n        state\
    \ ^= state << 7;\n        state ^= state >> 9;\n        return state;\n    };\n\
    \n    for (int trial = 0; trial < 1500; trial++) {\n        int n = int(random()\
    \ % 45);\n        std::string text(n, 'a');\n        for (char& character : text)\
    \ character = char('a' + random() % 4);\n\n        std::vector<int> z = m1une::string::z_algorithm(text);\n\
    \        for (int i = 0; i < n; i++) {\n            [[maybe_unused]] int expected\
    \ = 0;\n            while (\n                i + expected < n &&\n           \
    \     text[expected] == text[i + expected]\n            ) {\n                expected++;\n\
    \            }\n            assert(z[i] == expected);\n        }\n\n        std::vector<int>\
    \ prefix = m1une::string::prefix_function(text);\n        for (int i = 0; i <\
    \ n; i++) {\n            [[maybe_unused]] int expected = 0;\n            for (int\
    \ length = 1; length <= i; length++) {\n                if (\n               \
    \     text.substr(0, length) ==\n                    text.substr(i - length +\
    \ 1, length)\n                ) {\n                    expected = length;\n  \
    \              }\n            }\n            assert(prefix[i] == expected);\n\
    \        }\n\n        int pattern_length = int(random() % 12);\n        std::string\
    \ pattern(pattern_length, 'a');\n        for (char& character : pattern) character\
    \ = char('a' + random() % 4);\n        std::vector<int> expected_occurrences;\n\
    \        for (int i = 0; i + pattern_length <= n; i++) {\n            if (text.substr(i,\
    \ pattern_length) == pattern) {\n                expected_occurrences.push_back(i);\n\
    \            }\n        }\n        assert(\n            m1une::string::kmp_search(text,\
    \ pattern) ==\n            expected_occurrences\n        );\n\n        m1une::string::ManacherResult\
    \ palindromes =\n            m1une::string::manacher(text);\n        int longest\
    \ = 0;\n        for (int left = 0; left <= n; left++) {\n            for (int\
    \ right = left; right <= n; right++) {\n                bool expected = true;\n\
    \                for (int offset = 0; offset < (right - left) / 2; offset++) {\n\
    \                    if (text[left + offset] != text[right - 1 - offset]) {\n\
    \                        expected = false;\n                        break;\n \
    \                   }\n                }\n                assert(palindromes.is_palindrome(left,\
    \ right) == expected);\n                if (expected) longest = std::max(longest,\
    \ right - left);\n            }\n        }\n        assert(palindromes.longest_length()\
    \ == longest);\n\n        std::vector<int> suffixes = m1une::string::suffix_array(text);\n\
    \        std::vector<int> expected_suffixes(n);\n        std::iota(expected_suffixes.begin(),\
    \ expected_suffixes.end(), 0);\n        std::sort(\n            expected_suffixes.begin(),\n\
    \            expected_suffixes.end(),\n            [&text](int a, int b) {\n \
    \               return text.substr(a) < text.substr(b);\n            }\n     \
    \   );\n        assert(suffixes == expected_suffixes);\n\n        std::vector<int>\
    \ lcp = m1une::string::lcp_array(text, suffixes);\n        for (int i = 0; i +\
    \ 1 < n; i++) {\n            int expected = 0;\n            while (\n        \
    \        suffixes[i] + expected < n &&\n                suffixes[i + 1] + expected\
    \ < n &&\n                text[suffixes[i] + expected] ==\n                  \
    \  text[suffixes[i + 1] + expected]\n            ) {\n                expected++;\n\
    \            }\n            assert(lcp[i] == expected);\n        }\n\n       \
    \ std::vector<std::pair<int, int>> lyndon_factors =\n            m1une::string::lyndon_factorization(text);\n\
    \        int minimum_shift = m1une::string::minimum_cyclic_shift(text);\n    \
    \    assert(\n            (n == 0 && minimum_shift == 0) ||\n            (0 <=\
    \ minimum_shift && minimum_shift < n)\n        );\n        std::string restored;\n\
    \        std::vector<std::string> factor_words;\n        for (auto [left, right]\
    \ : lyndon_factors) {\n            assert(0 <= left && left < right && right <=\
    \ n);\n            std::string word = text.substr(left, right - left);\n     \
    \       restored += word;\n            factor_words.push_back(word);\n       \
    \ }\n        assert(restored == text);\n        for (int i = 0; i + 1 < int(factor_words.size());\
    \ i++) {\n            assert(!(factor_words[i] < factor_words[i + 1]));\n    \
    \    }\n    }\n}\n\n}  // namespace\n\nint main() {\n    m1une::utilities::FastInput\
    \ fast_input;\n    m1une::utilities::FastOutput fast_output;\n\n    test_literals();\n\
    \    test_byte_alphabets();\n    test_edge_cases();\n    test_randomized();\n\n\
    \    long long a, b;\n    fast_input >> a >> b;\n    fast_output << a + b << '\\\
    n';\n}\n"
  dependsOn:
  - string/all.hpp
  - string/aho_corasick.hpp
  - string/detail/symbols.hpp
  - string/aho_corasick_weights.hpp
  - ds/range_query/fenwick_tree.hpp
  - ds/detail/fenwick_value.hpp
  - string/deque_eertree.hpp
  - string/distinct_substring_index.hpp
  - ds/range_query/linear_rmq.hpp
  - string/suffix_array.hpp
  - string/eertree.hpp
  - string/kmp.hpp
  - string/levenshtein_distance.hpp
  - string/detail/hirschberg.hpp
  - string/longest_common_extension.hpp
  - string/longest_common_subsequence.hpp
  - algo/sequence/occurrence_index.hpp
  - string/longest_common_substring.hpp
  - string/lyndon_factorization.hpp
  - string/minimum_rotation.hpp
  - string/manacher.hpp
  - string/map_trie.hpp
  - string/palindrome_lexicographical_order.hpp
  - string/palindrome_partition.hpp
  - string/prefix_substring_lcs.hpp
  - string/range_longest_palindrome.hpp
  - string/rolling_hash.hpp
  - string/runs.hpp
  - string/string_hash.hpp
  - string/substring_search.hpp
  - ds/wavelet_matrix/wavelet_matrix.hpp
  - ds/detail/wavelet_matrix_bit_vector.hpp
  - string/suffix_automaton.hpp
  - string/suffix_tree.hpp
  - string/trie.hpp
  - string/wildcard_pattern_matching.hpp
  - math/fps/convolution.hpp
  - math/fps/internal/ntt998_faster.hpp
  - math/modint.hpp
  - string/z_algorithm.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/string/string_algorithms.test.cpp
  requiredBy: []
  timestamp: '2026-12-25 01:10:31+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/string/string_algorithms.test.cpp
layout: document
redirect_from:
- /verify/verify/string/string_algorithms.test.cpp
- /verify/verify/string/string_algorithms.test.cpp.html
title: verify/string/string_algorithms.test.cpp
---
