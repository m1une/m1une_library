---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: string/detail/symbols.hpp
    title: string/detail/symbols.hpp
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: string/all.hpp
    title: String Algorithms Bundle
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/string/aoj_alds1_14_b.test.cpp
    title: verify/string/aoj_alds1_14_b.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/string/string_algorithms.test.cpp
    title: verify/string/string_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/string/trie.test.cpp
    title: verify/string/trie.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"string/trie.hpp\"\n\n\n\n#include <array>\n#include <cassert>\n\
    #include <cstddef>\n#include <limits>\n#include <vector>\n\n#line 1 \"string/detail/symbols.hpp\"\
    \n\n\n\n#line 5 \"string/detail/symbols.hpp\"\n#include <string>\n#include <string_view>\n\
    #include <type_traits>\n\nnamespace m1une::string::detail {\n\ntemplate <class\
    \ Sequence>\nconstexpr const Sequence& symbols(const Sequence& sequence) {\n \
    \   return sequence;\n}\n\n// A literal includes a trailing null in its array\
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
    \n}  // namespace m1une::string::detail\n\n\n#line 11 \"string/trie.hpp\"\n\n\
    namespace m1une {\nnamespace string {\n\n// A multiset trie for a contiguous character\
    \ alphabet.\ntemplate <int AlphabetSize = 26, int FirstCharacter = 'a', bool ReuseNodes\
    \ = true>\nstruct Trie {\n    static_assert(0 < AlphabetSize);\n\n    using node_id\
    \ = int;\n    static constexpr node_id null_node = -1;\n\n    struct Node {\n\
    \        std::array<node_id, AlphabetSize> child;\n        int subtree_count;\n\
    \        int terminal_count;\n\n        Node() : subtree_count(0), terminal_count(0)\
    \ {\n            child.fill(null_node);\n        }\n    };\n\n   private:\n  \
    \  std::vector<Node> _nodes;\n    int _distinct_size;\n    node_id _free_head\
    \ = null_node;\n\n    template <class Symbol>\n    static int symbol_index(const\
    \ Symbol& symbol) {\n        int index = detail::symbol_code<FirstCharacter>(symbol)\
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
    \n\n"
  code: "#ifndef M1UNE_STRING_TRIE_HPP\n#define M1UNE_STRING_TRIE_HPP 1\n\n#include\
    \ <array>\n#include <cassert>\n#include <cstddef>\n#include <limits>\n#include\
    \ <vector>\n\n#include \"detail/symbols.hpp\"\n\nnamespace m1une {\nnamespace\
    \ string {\n\n// A multiset trie for a contiguous character alphabet.\ntemplate\
    \ <int AlphabetSize = 26, int FirstCharacter = 'a', bool ReuseNodes = true>\n\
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
    \n#endif  // M1UNE_STRING_TRIE_HPP\n"
  dependsOn:
  - string/detail/symbols.hpp
  isVerificationFile: false
  path: string/trie.hpp
  requiredBy:
  - string/all.hpp
  timestamp: '2026-12-23 13:57:33+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/string/trie.test.cpp
  - verify/string/aoj_alds1_14_b.test.cpp
  - verify/string/string_algorithms.test.cpp
documentation_of: string/trie.hpp
layout: document
title: Trie
---

## Overview

`m1une::string::Trie` is a multiset of strings represented by a prefix tree.
It supports duplicate insertion, deletion, exact lookup, counting strings with
a given prefix, and enumerating stored strings that are prefixes of a query.

Nodes are stored in one contiguous vector. The alphabet must be a contiguous
range of character codes, making transitions constant-time without maps or
per-edge allocations.

For byte strings, use `AlphabetSize = 256` and `FirstCharacter = 0`.
When `FirstCharacter >= 0`, plain `char` symbols are converted to unsigned
bytes. Explicitly signed integer symbols keep their numeric values.

## Template Parameters

* `AlphabetSize`: Number of symbols in the alphabet. Defaults to `26`.
* `FirstCharacter`: Character code corresponding to transition `0`. Defaults
  to `'a'`.
* `ReuseNodes` (default `true`) controls whether erased paths can be reused.

The default `Trie<>` accepts lowercase English letters. For decimal digits,
use `Trie<10, '0'>`.

Methods are generic over iterable sequences whose symbols can be converted to
integers, including `std::string`, `std::string_view`, and character vectors.
Every symbol must lie in the configured alphabet.

You can pass string literals directly. For a `char` array, only a final
null terminator is excluded. Use `std::string_view(data, length)` to specify
the exact length.

## Methods

Let $L$ be the sequence length.

| Method | Description | Complexity |
| --- | --- | --- |
| `int size()` | Returns the number of stored strings including duplicates. | $O(1)$ |
| `int distinct_size()` | Returns the number of distinct stored strings. | $O(1)$ |
| `bool empty()` | Returns whether no strings are stored. | $O(1)$ |
| `node_id root()` | Returns the root node handle. | $O(1)$ |
| `node_id find(sequence)` | Returns the node reached by an active path, or `null_node` if it is absent. | $O(L)$ |
| `const Node& node(node_id id)` | Returns a read-only view of a node. | $O(1)$ |
| `size_t node_count()` | Counts allocated slots, including the root and reusable slots. | $O(1)$ |
| `void reserve(size_t n)` | Reserves storage for approximately `n` nodes. | $O(K)$ |
| `void clear()` | Removes all strings. | $O(K)$ |
| `node_id insert(sequence, int multiplicity = 1)` | Inserts copies of `sequence` and returns its endpoint node handle. | $O(L)$ |
| `int count(sequence)` | Returns the sequence multiplicity. | $O(L)$ |
| `bool contains(sequence)` | Returns whether the sequence is stored. | $O(L)$ |
| `int prefix_count(prefix)` | Counts stored strings beginning with `prefix`, including duplicates. | $O(L)$ |
| `bool starts_with(prefix)` | Returns whether any stored string begins with `prefix`. | $O(L)$ |
| `bool erase_one(sequence)`, `bool erase(sequence)` | Erases one copy and reports success. | $O(L)$ |
| `int erase_all(sequence)` | Erases all copies and returns the number erased. | $O(L)$ |
| `void for_each_prefix(sequence, callback)` | Calls `callback(length, multiplicity)` for each stored string that is a prefix of `sequence`. | $O(L)$ |
| `int longest_prefix(sequence)` | Returns the longest stored prefix length, or `-1` if none exists. | $O(L)$ |

Here $K$ is the allocated node count. Each `Node` exposes `child`,
`subtree_count`, and `terminal_count`.

**Memory per node.** With 32-bit `int`, `child` takes 104 bytes for
26 letters or 1 KiB for 256 byte values, even at a leaf. For a large
alphabet with few outgoing edges per node, consider
[`MapTrie`](https://m1une.github.io/m1une_library/string/map_trie.hpp).

## Node IDs and erasure

`node_id` is an integer handle. `null_node` denotes a missing path.
By default, deleting the last string with a given prefix invalidates the
ID for that prefix. The next insertion can reuse the slot. IDs for prefixes
still in use remain valid. For example, if `"ab"` and `"ac"` are stored,
erasing `"ab"` preserves the ID of `"a"`.

Use `Trie<26, 'a', false>` to keep IDs and paths across erasures and
reinsertions. In both modes, `clear()` resets the slot count to one and
invalidates all IDs except the root. Insertion, `reserve()` and `clear()`
can invalidate references returned by `node()`.

The empty string is supported. When stored, it is reported by
`for_each_prefix` with length `0`, and `prefix_count("")` equals `size()`.

## Example

```cpp
#include "string/trie.hpp"

#include <iostream>
#include <string>

int main() {
    m1une::string::Trie<> trie;
    trie.insert(std::string("app"));
    trie.insert(std::string("apple"));
    trie.insert(std::string("app"));

    std::cout << trie.count(std::string("app")) << "\n";       // 2
    std::cout << trie.prefix_count(std::string("app")) << "\n"; // 3
    std::cout << trie.longest_prefix(std::string("apples")) << "\n"; // 5
}
```
