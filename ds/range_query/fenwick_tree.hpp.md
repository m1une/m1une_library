---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/detail/fenwick_value.hpp
    title: ds/detail/fenwick_value.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/library.cpp
    title: benchmarks/library.cpp
  - icon: ':heavy_check_mark:'
    path: ds/range_query/offline_rectangle_add_rectangle_sum.hpp
    title: Offline Rectangle Add Rectangle Sum
  - icon: ':heavy_check_mark:'
    path: ds/range_query/range_add_fenwick_tree.hpp
    title: Range Add Range Sum Fenwick Tree
  - icon: ':heavy_check_mark:'
    path: geometry/all.hpp
    title: Geometry Bundle
  - icon: ':heavy_check_mark:'
    path: geometry/manhattan_segment_intersections.hpp
    title: Manhattan Segment Intersections
  - icon: ':heavy_check_mark:'
    path: graph/all.hpp
    title: Graph All
  - icon: ':heavy_check_mark:'
    path: graph/tree/all.hpp
    title: Tree All
  - icon: ':heavy_check_mark:'
    path: graph/tree/path_sum.hpp
    title: Vertex or Edge Add Path Sum
  - icon: ':heavy_check_mark:'
    path: string/aho_corasick_weights.hpp
    title: Dynamic pattern weights for Aho-Corasick
  - icon: ':heavy_check_mark:'
    path: string/all.hpp
    title: String Algorithms Bundle
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/algo/offline/mo.test.cpp
    title: verify/algo/offline/mo.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/algo/offline/parallel_binary_search.test.cpp
    title: verify/algo/offline/parallel_binary_search.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/range_query/fenwick_tree.test.cpp
    title: verify/ds/range_query/fenwick_tree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/range_query/offline_rectangle_add_rectangle_sum.test.cpp
    title: verify/ds/range_query/offline_rectangle_add_rectangle_sum.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/range_query/range_add_fenwick_tree.test.cpp
    title: verify/ds/range_query/range_add_fenwick_tree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/segtree/segment_tree_over_time.test.cpp
    title: verify/ds/segtree/segment_tree_over_time.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/geometry/centroid.test.cpp
    title: verify/geometry/centroid.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/geometry/geometry_algorithms.test.cpp
    title: verify/geometry/geometry_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/geometry/manhattan_segment_intersections.test.cpp
    title: verify/geometry/manhattan_segment_intersections.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/geometry/point_data.test.cpp
    title: verify/geometry/point_data.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/geometry/rational.test.cpp
    title: verify/geometry/rational.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/graph_algorithms.test.cpp
    title: verify/graph/graph_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/range_edge_graph.test.cpp
    title: verify/graph/range_edge_graph.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/dsu_on_tree.test.cpp
    title: verify/graph/tree/dsu_on_tree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/path_add.test.cpp
    title: verify/graph/tree/path_add.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/tree_algorithms.test.cpp
    title: verify/graph/tree/tree_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/vertex_add_path_sum.test.cpp
    title: verify/graph/tree/vertex_add_path_sum.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/vertex_add_subtree_sum.test.cpp
    title: verify/graph/tree/vertex_add_subtree_sum.test.cpp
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
  bundledCode: "#line 1 \"ds/range_query/fenwick_tree.hpp\"\n\n\n\n#include <bit>\n\
    #include <cassert>\n#include <cstddef>\n#include <limits>\n#include <vector>\n\
    \n#line 1 \"ds/detail/fenwick_value.hpp\"\n\n\n\n#include <type_traits>\n\nnamespace\
    \ m1une::ds::detail {\n\n// Signed Fenwick cells and partial sums can exceed T\
    \ before cancellation.\n// Compute modulo 2^w and convert back to T only at the\
    \ public boundary.\ntemplate <class T, bool = std::is_integral_v<T> && std::is_signed_v<T>>\n\
    struct FenwickValue {\n    using type = T;\n};\n\ntemplate <class T>\nstruct FenwickValue<T,\
    \ true> {\n    using type = std::make_unsigned_t<T>;\n};\n\n}  // namespace m1une::ds::detail\n\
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
    };\n\n}  // namespace ds\n}  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_DS_FENWICK_TREE_HPP\n#define M1UNE_DS_FENWICK_TREE_HPP 1\n\n\
    #include <bit>\n#include <cassert>\n#include <cstddef>\n#include <limits>\n#include\
    \ <vector>\n\n#include \"../detail/fenwick_value.hpp\"\n\nnamespace m1une {\n\
    namespace ds {\n\ntemplate <typename T>\nstruct FenwickTree {\n   private:\n \
    \   using Cell = typename detail::FenwickValue<T>::type;\n    // The unsuccessful\
    \ lower_bound result n + 1 must fit in int.\n    static int checked_size(std::size_t\
    \ n) {\n        assert(n < std::numeric_limits<int>::max());\n        return int(n);\n\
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
    };\n\n}  // namespace ds\n}  // namespace m1une\n\n#endif  // M1UNE_DS_FENWICK_TREE_HPP\n"
  dependsOn:
  - ds/detail/fenwick_value.hpp
  isVerificationFile: false
  path: ds/range_query/fenwick_tree.hpp
  requiredBy:
  - geometry/manhattan_segment_intersections.hpp
  - geometry/all.hpp
  - ds/range_query/offline_rectangle_add_rectangle_sum.hpp
  - ds/range_query/range_add_fenwick_tree.hpp
  - benchmarks/library.cpp
  - graph/all.hpp
  - graph/tree/path_sum.hpp
  - graph/tree/all.hpp
  - string/aho_corasick_weights.hpp
  - string/all.hpp
  timestamp: '2026-12-22 22:26:03+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/geometry/centroid.test.cpp
  - verify/geometry/geometry_algorithms.test.cpp
  - verify/geometry/rational.test.cpp
  - verify/geometry/point_data.test.cpp
  - verify/geometry/manhattan_segment_intersections.test.cpp
  - verify/ds/range_query/range_add_fenwick_tree.test.cpp
  - verify/ds/range_query/offline_rectangle_add_rectangle_sum.test.cpp
  - verify/ds/range_query/fenwick_tree.test.cpp
  - verify/ds/segtree/segment_tree_over_time.test.cpp
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/tree/vertex_add_subtree_sum.test.cpp
  - verify/graph/tree/vertex_add_path_sum.test.cpp
  - verify/graph/tree/path_add.test.cpp
  - verify/graph/tree/tree_algorithms.test.cpp
  - verify/graph/tree/dsu_on_tree.test.cpp
  - verify/graph/graph_algorithms.test.cpp
  - verify/algo/offline/mo.test.cpp
  - verify/algo/offline/parallel_binary_search.test.cpp
  - verify/string/string_algorithms.test.cpp
  - verify/string/aho_corasick.test.cpp
documentation_of: ds/range_query/fenwick_tree.hpp
layout: document
title: Fenwick Tree (Binary Indexed Tree)
---

## Overview

A Fenwick tree, also called a binary indexed tree, supports point additions and
prefix-sum queries in logarithmic time.

Indices are zero-based and range queries use half-open intervals `[l, r)`.

For range additions with the same prefix and range sum queries, see
[`RangeAddFenwickTree`](https://m1une.github.io/m1une_library/ds/range_query/range_add_fenwick_tree.hpp).

## Template Parameters

* `T`: The underlying numeric type of the elements (e.g., `int`, `long long`, or a modular integer `modint`).

## Requirements and Behavior

The array length satisfies `0 <= N < INT_MAX` so that `N + 1` fits in `int`. `T{}` must be zero; prefix sums and updates use `+=`,
and range sums use subtraction. Addition must form a commutative group for
arbitrary signed updates and range sums. For built-in signed integers, cells and partial sums use same-width unsigned
arithmetic. Each requested sum must fit in `T`. For other types, the usual
arithmetic rules of `T` apply.

`lower_bound(w)` requires nonnegative values, a total sum representable by `T`, and `T`
must support the comparisons and subtraction used by the search. Its return
value is a **prefix length**, which can be $N + 1$ when no prefix reaches `w`.
Ordinary sums and updates do not require an ordering, so they also work with
modular integers.

## Methods

| Method | Description | Complexity |
| --- | --- | --- |
| `FenwickTree()` | Creates an empty tree. | $O(1)$ |
| `explicit FenwickTree(int n)` | Initializes an array of size `n` with `0`s. | $O(N)$ |
| `explicit FenwickTree(const std::vector<T>& a)` | Builds a tree from a given vector array `a`. | $O(N)$ |
| `int size() const` | Returns the number of elements. | $O(1)$ |
| `bool empty() const` | Returns whether the tree is empty. | $O(1)$ |
| `void add(int p, const T& x)` | Adds `x` to the element at index `p`. | $O(\log N)$ |
| `T sum(int r) const` | Returns the sum of elements in the prefix `[0, r)`. | $O(\log N)$ |
| `T sum(int l, int r) const` | Returns the sum of elements in the interval `[l, r)`. | $O(\log N)$ |
| `int lower_bound(T w) const` | Returns the minimum `r` such that `sum(r) >= w`. Returns `0` when `w <= 0` and `size() + 1` when no such prefix exists. All values must be non-negative. | $O(\log N)$ |

## Example

```cpp
#include "ds/range_query/fenwick_tree.hpp"
#include <iostream>
#include <vector>

int main() {
    std::vector<long long> a = {1, 2, 3, 4, 5};
    m1une::ds::FenwickTree<long long> tree(a);

    // Sum of [1, 4) which is elements at index 1, 2, 3 (2 + 3 + 4 = 9)
    std::cout << tree.sum(1, 4) << "\n"; // Output: 9

    // Add 10 to index 2
    tree.add(2, 10); // Array logically becomes: 1, 2, 13, 4, 5

    // Re-query the sum
    std::cout << tree.sum(1, 4) << "\n"; // Output: 19

    // Find the smallest prefix whose sum is >= 15
    // prefix [0, 3) = 1 + 2 + 13 = 16
    std::cout << tree.lower_bound(15) << "\n"; // Output: 3

    return 0;
}
```
