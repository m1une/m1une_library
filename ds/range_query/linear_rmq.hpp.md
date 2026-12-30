---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/library.cpp
    title: benchmarks/library.cpp
  - icon: ':warning:'
    path: benchmarks/preprocessing.cpp
    title: benchmarks/preprocessing.cpp
  - icon: ':warning:'
    path: benchmarks/preprocessing.cpp
    title: benchmarks/preprocessing.cpp
  - icon: ':heavy_check_mark:'
    path: graph/all.hpp
    title: Graph All
  - icon: ':heavy_check_mark:'
    path: graph/all.hpp
    title: Graph All
  - icon: ':heavy_check_mark:'
    path: graph/kruskal_reconstruction_tree.hpp
    title: Kruskal Reconstruction Tree
  - icon: ':heavy_check_mark:'
    path: graph/removal_connectivity.hpp
    title: Connectivity after a single deletion
  - icon: ':heavy_check_mark:'
    path: graph/tree/active_vertices.hpp
    title: Active Vertices on a Tree
  - icon: ':heavy_check_mark:'
    path: graph/tree/all.hpp
    title: Tree All
  - icon: ':heavy_check_mark:'
    path: graph/tree/common_interval_decomposition_tree.hpp
    title: Common Interval Decomposition Tree
  - icon: ':heavy_check_mark:'
    path: graph/tree/lca.hpp
    title: Lowest Common Ancestor (LCA)
  - icon: ':heavy_check_mark:'
    path: graph/tree/path_add.hpp
    title: Offline Tree Path Additions
  - icon: ':heavy_check_mark:'
    path: graph/tree/path_order_statistics.hpp
    title: Tree Path Order Statistics
  - icon: ':heavy_check_mark:'
    path: graph/tree/path_sum.hpp
    title: Vertex or Edge Add Path Sum
  - icon: ':heavy_check_mark:'
    path: graph/tree/tree.hpp
    title: Tree
  - icon: ':heavy_check_mark:'
    path: graph/tree/virtual_tree.hpp
    title: Virtual Tree
  - icon: ':heavy_check_mark:'
    path: graph/undirected.hpp
    title: Undirected Graph Algorithms
  - icon: ':heavy_check_mark:'
    path: graph/undirected.hpp
    title: Undirected Graph Algorithms
  - icon: ':heavy_check_mark:'
    path: string/all.hpp
    title: String Algorithms Bundle
  - icon: ':heavy_check_mark:'
    path: string/distinct_substring_index.hpp
    title: Distinct substring rank and selection
  - icon: ':heavy_check_mark:'
    path: string/longest_common_extension.hpp
    title: Longest Common Extension
  - icon: ':heavy_check_mark:'
    path: string/range_longest_palindrome.hpp
    title: Longest palindrome in a range
  - icon: ':heavy_check_mark:'
    path: string/runs.hpp
    title: Runs
  - icon: ':heavy_check_mark:'
    path: string/substring_search.hpp
    title: Substring Search in a Text Interval
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/ds/range_query/linear_rmq.test.cpp
    title: verify/ds/range_query/linear_rmq.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/biconnected_components.test.cpp
    title: verify/graph/biconnected_components.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/graph_algorithms.test.cpp
    title: verify/graph/graph_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/graph_algorithms.test.cpp
    title: verify/graph/graph_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/kruskal_reconstruction_tree.test.cpp
    title: verify/graph/kruskal_reconstruction_tree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/range_edge_graph.test.cpp
    title: verify/graph/range_edge_graph.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/range_edge_graph.test.cpp
    title: verify/graph/range_edge_graph.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/active_vertices.test.cpp
    title: verify/graph/tree/active_vertices.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/common_interval_decomposition_tree.test.cpp
    title: verify/graph/tree/common_interval_decomposition_tree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/distance_frequency.test.cpp
    title: verify/graph/tree/distance_frequency.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/lca.test.cpp
    title: verify/graph/tree/lca.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/path_add.test.cpp
    title: verify/graph/tree/path_add.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/path_order_statistics.test.cpp
    title: verify/graph/tree/path_order_statistics.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/tree_algorithms.test.cpp
    title: verify/graph/tree/tree_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/vertex_add_path_sum.test.cpp
    title: verify/graph/tree/vertex_add_path_sum.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/vertex_ranking.test.cpp
    title: verify/graph/tree/vertex_ranking.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/two_edge_connected_components.test.cpp
    title: verify/graph/two_edge_connected_components.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/string/distinct_substring_index.test.cpp
    title: verify/string/distinct_substring_index.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/string/longest_common_extension.test.cpp
    title: verify/string/longest_common_extension.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/string/manacher.test.cpp
    title: verify/string/manacher.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/string/runs.test.cpp
    title: verify/string/runs.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/string/string_algorithms.test.cpp
    title: verify/string/string_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/string/substring_search.test.cpp
    title: verify/string/substring_search.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"ds/range_query/linear_rmq.hpp\"\n\n\n\n#include <bit>\n\
    #include <cassert>\n#include <limits>\n#include <utility>\n#include <vector>\n\
    \nnamespace m1une::ds {\n\ntemplate <class T>\nclass LinearRMQ {\n    std::vector<T>\
    \ _values;\n    std::vector<unsigned> _mask;\n    std::vector<std::vector<int>>\
    \ _table;\n    int _width = 1;\n\n    // Candidates are passed in interval order.\
    \ Keep the first on ties.\n    int better(int a, int b) const {\n        return\
    \ _values[b] < _values[a] ? b : a;\n    }\n\n    // The stack at r contains exactly\
    \ the suffix minima of its block up to r.\n    int within(int base, int l, int\
    \ r) const {\n        return base + std::countr_zero(_mask[r] & (~0u << (l - base)));\n\
    \    }\n\n   public:\n    LinearRMQ() = default;\n\n    explicit LinearRMQ(std::vector<T>\
    \ values) : _values(std::move(values)) {\n        assert(_values.size() <= std::numeric_limits<int>::max());\n\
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
    \n\n"
  code: "#ifndef M1UNE_DS_LINEAR_RMQ_HPP\n#define M1UNE_DS_LINEAR_RMQ_HPP 1\n\n#include\
    \ <bit>\n#include <cassert>\n#include <limits>\n#include <utility>\n#include <vector>\n\
    \nnamespace m1une::ds {\n\ntemplate <class T>\nclass LinearRMQ {\n    std::vector<T>\
    \ _values;\n    std::vector<unsigned> _mask;\n    std::vector<std::vector<int>>\
    \ _table;\n    int _width = 1;\n\n    // Candidates are passed in interval order.\
    \ Keep the first on ties.\n    int better(int a, int b) const {\n        return\
    \ _values[b] < _values[a] ? b : a;\n    }\n\n    // The stack at r contains exactly\
    \ the suffix minima of its block up to r.\n    int within(int base, int l, int\
    \ r) const {\n        return base + std::countr_zero(_mask[r] & (~0u << (l - base)));\n\
    \    }\n\n   public:\n    LinearRMQ() = default;\n\n    explicit LinearRMQ(std::vector<T>\
    \ values) : _values(std::move(values)) {\n        assert(_values.size() <= std::numeric_limits<int>::max());\n\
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
    \n#endif  // M1UNE_DS_LINEAR_RMQ_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: ds/range_query/linear_rmq.hpp
  requiredBy:
  - benchmarks/preprocessing.cpp
  - benchmarks/preprocessing.cpp
  - benchmarks/library.cpp
  - graph/undirected.hpp
  - graph/undirected.hpp
  - graph/tree/path_add.hpp
  - graph/tree/tree.hpp
  - graph/tree/path_order_statistics.hpp
  - graph/tree/all.hpp
  - graph/tree/active_vertices.hpp
  - graph/tree/virtual_tree.hpp
  - graph/tree/lca.hpp
  - graph/tree/common_interval_decomposition_tree.hpp
  - graph/tree/path_sum.hpp
  - graph/all.hpp
  - graph/all.hpp
  - graph/removal_connectivity.hpp
  - graph/kruskal_reconstruction_tree.hpp
  - string/substring_search.hpp
  - string/distinct_substring_index.hpp
  - string/all.hpp
  - string/longest_common_extension.hpp
  - string/runs.hpp
  - string/range_longest_palindrome.hpp
  timestamp: '2026-12-22 21:01:00+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/range_query/linear_rmq.test.cpp
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/tree/vertex_ranking.test.cpp
  - verify/graph/tree/vertex_add_path_sum.test.cpp
  - verify/graph/tree/tree_algorithms.test.cpp
  - verify/graph/tree/distance_frequency.test.cpp
  - verify/graph/tree/path_order_statistics.test.cpp
  - verify/graph/tree/lca.test.cpp
  - verify/graph/tree/common_interval_decomposition_tree.test.cpp
  - verify/graph/tree/path_add.test.cpp
  - verify/graph/tree/active_vertices.test.cpp
  - verify/graph/graph_algorithms.test.cpp
  - verify/graph/graph_algorithms.test.cpp
  - verify/graph/kruskal_reconstruction_tree.test.cpp
  - verify/graph/two_edge_connected_components.test.cpp
  - verify/graph/biconnected_components.test.cpp
  - verify/string/runs.test.cpp
  - verify/string/distinct_substring_index.test.cpp
  - verify/string/string_algorithms.test.cpp
  - verify/string/substring_search.test.cpp
  - verify/string/longest_common_extension.test.cpp
  - verify/string/manacher.test.cpp
documentation_of: ds/range_query/linear_rmq.hpp
layout: document
title: Linear RMQ
---

## Overview

`m1une::ds::LinearRMQ<T>` builds an immutable array index in $O(N)$ time and
space. It answers minimum and leftmost minimum position queries in $O(1)$.
Use a [sparse table](https://m1une.github.io/m1une_library/ds/range_query/sparse_table.hpp)
for other idempotent operations or queries that include empty ranges.

## Requirements and behavior

The length must fit in `int`. Values must have a strict weak ordering under
`<`. Equal minima keep the smallest index. Passing an lvalue copies the input,
and passing an rvalue transfers its storage. Returning a value from `prod`
requires copying it. Bounds assume constant-time comparisons and copies.

Both queries require `0 <= l < r <= size()` and leave the index unchanged.
A default-constructed or empty index supports `size`, `empty` and `values`.

## Methods

| Method | Description | Complexity |
| --- | --- | --- |
| `LinearRMQ()` | Constructs an empty index. | $O(1)$ |
| `explicit LinearRMQ(std::vector<T> values)` | Builds the index. | $O(N)$ |
| `int size() const` | Returns the array length. | $O(1)$ |
| `bool empty() const` | Tests whether the array is empty. | $O(1)$ |
| `const std::vector<T>& values() const` | Returns a read-only reference to the original values. | $O(1)$ |
| `int argmin(int l, int r) const` | Returns the first minimum's zero-based index in `[l, r)`. | $O(1)$ |
| `T prod(int l, int r) const` | Returns the minimum value in `[l, r)`. | $O(1)$ |

## Example

<!-- verify-run -->
```cpp
#include "ds/range_query/linear_rmq.hpp"
#include <cassert>

int main() {
    const m1une::ds::LinearRMQ<int> rmq({5, 2, 8, 2, 3});
    assert(rmq.prod(0, 5) == 2);
    assert(rmq.argmin(0, 5) == 1);
    assert(rmq.argmin(2, 5) == 3);
}
```

## Construction

Each block has $B = \lfloor\log_2 N\rfloor + 1$ positions, except possibly
the last. A monotone stack records suffix minima for every block prefix in one
unsigned word. Each position enters once and leaves at most once. Masking off
positions before the query start and finding the lowest set bit gives the
leftmost minimum within a block. A sparse table on block minima covers the
complete blocks between the two ends. Its $O((N/B)\log N)$ entries take
linear space and time to build.
