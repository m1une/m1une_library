---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: string/detail/symbols.hpp
    title: string/detail/symbols.hpp
  - icon: ':heavy_check_mark:'
    path: string/eertree.hpp
    title: Eertree
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: string/all.hpp
    title: String Algorithms Bundle
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/string/eertree.test.cpp
    title: verify/string/eertree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/string/string_algorithms.test.cpp
    title: verify/string/string_algorithms.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"string/palindrome_partition.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <utility>\n#include <vector>\n\n#line 1 \"string/eertree.hpp\"\n\n\n\n\
    #include <array>\n#include <cassert>\n#include <cstddef>\n#include <limits>\n\
    #line 10 \"string/eertree.hpp\"\n\n#line 1 \"string/detail/symbols.hpp\"\n\n\n\
    \n#line 5 \"string/detail/symbols.hpp\"\n#include <string>\n#include <string_view>\n\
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
    \n}  // namespace m1une::string::detail\n\n\n#line 12 \"string/eertree.hpp\"\n\
    \nnamespace m1une {\nnamespace string {\n\ntemplate <int AlphabetSize = 26, int\
    \ FirstCharacter = 'a'>\nstruct Eertree {\n    static_assert(0 < AlphabetSize);\n\
    \n    using node_id = int;\n    static constexpr node_id even_root = 0;\n    static\
    \ constexpr node_id odd_root = 1;\n    static constexpr node_id null_node = -1;\n\
    \n    struct Node {\n        std::array<node_id, AlphabetSize> next;\n       \
    \ node_id suffix_link;\n        node_id series_link;\n        int length;\n  \
    \      int diff;\n        int suffix_count;\n        int first_end;\n        long\
    \ long suffix_occurrences;\n\n        Node(int length_value = 0, node_id suffix_link_value\
    \ = even_root, node_id series_link_value = even_root)\n            : suffix_link(suffix_link_value),\n\
    \              series_link(series_link_value),\n              length(length_value),\n\
    \              diff(0),\n              suffix_count(0),\n              first_end(0),\n\
    \              suffix_occurrences(0) {\n            next.fill(null_node);\n  \
    \      }\n    };\n\n   private:\n    std::vector<Node> _nodes;\n    std::vector<int>\
    \ _text;\n    std::vector<node_id> _longest_suffix;\n    node_id _last;\n\n  \
    \  template <class Symbol>\n    static int symbol_index(const Symbol& symbol)\
    \ {\n        int index = detail::symbol_code<FirstCharacter>(symbol) - FirstCharacter;\n\
    \        assert(0 <= index && index < AlphabetSize);\n        return index;\n\
    \    }\n\n    node_id find_extendable(node_id node, int position, int symbol)\
    \ const {\n        while (true) {\n            int length = _nodes[node].length;\n\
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
    \ string\n}  // namespace m1une\n\n\n#line 9 \"string/palindrome_partition.hpp\"\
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
    }\n\n}  // namespace m1une::string\n\n\n"
  code: "#ifndef M1UNE_STRING_PALINDROME_PARTITION_HPP\n#define M1UNE_STRING_PALINDROME_PARTITION_HPP\
    \ 1\n\n#include <algorithm>\n#include <utility>\n#include <vector>\n\n#include\
    \ \"eertree.hpp\"\n\nnamespace m1une::string {\n\nnamespace detail {\n\ntemplate\
    \ <int A, int F>\nstd::vector<int> partition_rows(const Eertree<A, F>& tree, std::vector<int>*\
    \ previous) {\n    const int n = tree.text_length();\n    std::vector<int> dp(n\
    \ + 1), best(tree.node_count());\n    if (previous) previous->resize(n + 1);\n\
    \    for (int i = 1; i <= n; ++i) {\n        dp[i] = i + 1;\n        int v = tree.longest_suffix_node(i);\n\
    \        while (tree.node(v).length > 0) {\n            const auto& node = tree.node(v);\n\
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
    }\n\n}  // namespace m1une::string\n\n#endif  // M1UNE_STRING_PALINDROME_PARTITION_HPP\n"
  dependsOn:
  - string/eertree.hpp
  - string/detail/symbols.hpp
  isVerificationFile: false
  path: string/palindrome_partition.hpp
  requiredBy:
  - string/all.hpp
  timestamp: '2026-12-24 15:15:53+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/string/string_algorithms.test.cpp
  - verify/string/eertree.test.cpp
documentation_of: string/palindrome_partition.hpp
layout: document
title: Minimum palindrome partition
---

## Overview

Split a sequence into the fewest nonempty palindromes. The empty sequence needs zero pieces. Only the restoration call allocates predecessors. The DP groups palindromic suffixes by their length difference along [Eertree](https://m1une.github.io/m1une_library/string/eertree.hpp) series links.

The default alphabet is lowercase English. Set `<A, F>` to accept codes in `[F,F+A)`, or pass an existing `Eertree<A, F>`. For fixed alphabet size the space is $O(N)$. Building a new tree takes $O(AN)$ time and space for variable alphabet size. The table assumes fixed $A$.

## Methods

| Signature | Behavior | Time |
| --- | --- | --- |
| `int minimum_palindrome_partition_count(const Sequence& text)` | Minimum number of pieces. | $O(N\log(N+1))$ |
| `std::vector<int> minimum_palindrome_partition_dp(const Sequence& text)` | Minimum for every prefix `[0,i)`, including `dp[0] = 0`. | $O(N\log(N+1))$ |
| `std::vector<std::pair<int, int>> minimum_palindrome_partition(const Sequence& text)` | One optimal partition as half-open intervals in input order. | $O(N\log(N+1))$ |
| `int minimum_palindrome_partition_count(const Eertree<A, F>& tree)` | Minimum using an existing tree. | $O(N\log(N+1))$ |
| `std::vector<int> minimum_palindrome_partition_dp(const Eertree<A, F>& tree)` | Prefix costs using an existing tree. | $O(N\log(N+1))$ |
| `std::vector<std::pair<int, int>> minimum_palindrome_partition(const Eertree<A, F>& tree)` | Restore using an existing tree. | $O(N\log(N+1))$ |

## Example

<!-- verify-run -->
```cpp
#include "string/palindrome_partition.hpp"
#include <cassert>
int main() {
    using namespace m1une::string;
    auto dp = minimum_palindrome_partition_dp("aab");
    assert(dp == std::vector<int>({0, 1, 1, 2}));
    auto parts = minimum_palindrome_partition("aab");
    assert(parts.size() == 2 && parts[0] == std::pair(0, 2));
    std::vector<int> x = {0, 1, 0};
    assert((minimum_palindrome_partition_count<2, 0>(x) == 1));
}
```
