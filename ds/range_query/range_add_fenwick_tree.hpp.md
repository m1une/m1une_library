---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/detail/fenwick_value.hpp
    title: ds/detail/fenwick_value.hpp
  - icon: ':heavy_check_mark:'
    path: ds/range_query/fenwick_tree.hpp
    title: Fenwick Tree (Binary Indexed Tree)
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/ds/range_query/range_add_fenwick_tree.test.cpp
    title: verify/ds/range_query/range_add_fenwick_tree.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"ds/range_query/range_add_fenwick_tree.hpp\"\n\n\n\n#include\
    \ <cassert>\n#include <limits>\n#include <type_traits>\n#include <vector>\n\n\
    #line 1 \"ds/range_query/fenwick_tree.hpp\"\n\n\n\n#include <bit>\n#line 6 \"\
    ds/range_query/fenwick_tree.hpp\"\n#include <cstddef>\n#line 9 \"ds/range_query/fenwick_tree.hpp\"\
    \n\n#line 1 \"ds/detail/fenwick_value.hpp\"\n\n\n\n#line 5 \"ds/detail/fenwick_value.hpp\"\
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
    };\n\n}  // namespace ds\n}  // namespace m1une\n\n\n#line 10 \"ds/range_query/range_add_fenwick_tree.hpp\"\
    \n\nnamespace m1une::ds {\n\ntemplate <class T>\nclass RangeAddFenwickTree {\n\
    \    using Cell = typename detail::FenwickValue<T>::type;\n\n    // Store the\
    \ two Fenwick trees together so each endpoint takes one walk.\n    struct Node\
    \ {\n        Cell delta{}, moment{};\n        Node& operator+=(const Node& other)\
    \ {\n            delta += other.delta;\n            moment += other.moment;\n\
    \            return *this;\n        }\n    };\n    FenwickTree<Node> _tree;\n\n\
    \    static Cell times(const Cell& value, int i) {\n        // Unsigned multiplication\
    \ also avoids signed promotions for narrow T.\n        if constexpr (std::is_integral_v<Cell>)\
    \ return Cell(value * unsigned(i));\n        else return value * i;\n    }\n\n\
    \    static Node change(int i, const Cell& delta) {\n        return {delta, times(delta,\
    \ i)};\n    }\n\n    // For d[i] = a[i] - a[i-1], the prefix sum is sum_{i<r}\
    \ (r-i)*d[i].\n    Cell prefix(int r) const {\n        const Node x = _tree.sum(r);\n\
    \        return times(x.delta, r) - x.moment;\n    }\n\n   public:\n    RangeAddFenwickTree()\
    \ = default;\n    explicit RangeAddFenwickTree(int n) : _tree(n) {}\n\n    explicit\
    \ RangeAddFenwickTree(const std::vector<T>& values) {\n        assert(values.size()\
    \ < std::numeric_limits<int>::max());\n        std::vector<Node> diff;\n     \
    \   diff.reserve(values.size());\n        Cell previous{};\n        for (int i\
    \ = 0; i < int(values.size()); ++i) {\n            const Cell x = Cell(values[i]);\n\
    \            diff.push_back(change(i, x - previous));\n            previous =\
    \ x;\n        }\n        _tree = FenwickTree<Node>(diff);\n    }\n\n    int size()\
    \ const { return _tree.size(); }\n    bool empty() const { return _tree.empty();\
    \ }\n\n    void add(int l, int r, const T& x) {\n        assert(0 <= l && l <=\
    \ r && r <= size());\n        if (l == r) return;\n        _tree.add(l, change(l,\
    \ Cell(x)));\n        if (r < size()) _tree.add(r, change(r, Cell{} - Cell(x)));\n\
    \    }\n\n    T get(int i) const {\n        assert(0 <= i && i < size());\n  \
    \      return T(_tree.sum(i + 1).delta);\n    }\n\n    T sum(int r) const { return\
    \ T(prefix(r)); }\n\n    T sum(int l, int r) const {\n        assert(0 <= l &&\
    \ l <= r && r <= size());\n        return T(prefix(r) - prefix(l));\n    }\n};\n\
    \n}  // namespace m1une::ds\n\n\n"
  code: "#ifndef M1UNE_DS_RANGE_ADD_FENWICK_TREE_HPP\n#define M1UNE_DS_RANGE_ADD_FENWICK_TREE_HPP\
    \ 1\n\n#include <cassert>\n#include <limits>\n#include <type_traits>\n#include\
    \ <vector>\n\n#include \"fenwick_tree.hpp\"\n\nnamespace m1une::ds {\n\ntemplate\
    \ <class T>\nclass RangeAddFenwickTree {\n    using Cell = typename detail::FenwickValue<T>::type;\n\
    \n    // Store the two Fenwick trees together so each endpoint takes one walk.\n\
    \    struct Node {\n        Cell delta{}, moment{};\n        Node& operator+=(const\
    \ Node& other) {\n            delta += other.delta;\n            moment += other.moment;\n\
    \            return *this;\n        }\n    };\n    FenwickTree<Node> _tree;\n\n\
    \    static Cell times(const Cell& value, int i) {\n        // Unsigned multiplication\
    \ also avoids signed promotions for narrow T.\n        if constexpr (std::is_integral_v<Cell>)\
    \ return Cell(value * unsigned(i));\n        else return value * i;\n    }\n\n\
    \    static Node change(int i, const Cell& delta) {\n        return {delta, times(delta,\
    \ i)};\n    }\n\n    // For d[i] = a[i] - a[i-1], the prefix sum is sum_{i<r}\
    \ (r-i)*d[i].\n    Cell prefix(int r) const {\n        const Node x = _tree.sum(r);\n\
    \        return times(x.delta, r) - x.moment;\n    }\n\n   public:\n    RangeAddFenwickTree()\
    \ = default;\n    explicit RangeAddFenwickTree(int n) : _tree(n) {}\n\n    explicit\
    \ RangeAddFenwickTree(const std::vector<T>& values) {\n        assert(values.size()\
    \ < std::numeric_limits<int>::max());\n        std::vector<Node> diff;\n     \
    \   diff.reserve(values.size());\n        Cell previous{};\n        for (int i\
    \ = 0; i < int(values.size()); ++i) {\n            const Cell x = Cell(values[i]);\n\
    \            diff.push_back(change(i, x - previous));\n            previous =\
    \ x;\n        }\n        _tree = FenwickTree<Node>(diff);\n    }\n\n    int size()\
    \ const { return _tree.size(); }\n    bool empty() const { return _tree.empty();\
    \ }\n\n    void add(int l, int r, const T& x) {\n        assert(0 <= l && l <=\
    \ r && r <= size());\n        if (l == r) return;\n        _tree.add(l, change(l,\
    \ Cell(x)));\n        if (r < size()) _tree.add(r, change(r, Cell{} - Cell(x)));\n\
    \    }\n\n    T get(int i) const {\n        assert(0 <= i && i < size());\n  \
    \      return T(_tree.sum(i + 1).delta);\n    }\n\n    T sum(int r) const { return\
    \ T(prefix(r)); }\n\n    T sum(int l, int r) const {\n        assert(0 <= l &&\
    \ l <= r && r <= size());\n        return T(prefix(r) - prefix(l));\n    }\n};\n\
    \n}  // namespace m1une::ds\n\n#endif  // M1UNE_DS_RANGE_ADD_FENWICK_TREE_HPP\n"
  dependsOn:
  - ds/range_query/fenwick_tree.hpp
  - ds/detail/fenwick_value.hpp
  isVerificationFile: false
  path: ds/range_query/range_add_fenwick_tree.hpp
  requiredBy: []
  timestamp: '2026-12-23 15:15:07+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/range_query/range_add_fenwick_tree.test.cpp
documentation_of: ds/range_query/range_add_fenwick_tree.hpp
layout: document
title: Range Add Range Sum Fenwick Tree
---

## Overview

`m1une::ds::RangeAddFenwickTree<T>` adds a constant to `[l, r)` and
returns prefix or range sums. Two Fenwick aggregates share one traversal
per endpoint. Use the [ordinary Fenwick tree](https://m1une.github.io/m1une_library/ds/range_query/fenwick_tree.hpp)
when updates affect only a single element.

## Requirements

Indices are zero-based and `0 <= N < INT_MAX`. Values form an additive
commutative group with zero `T{}`, addition via `+=`, subtraction, and
multiplication by a nonnegative integer. Modular integers work.
For built-in signed integers, unsigned cells handle intermediate differences
and index products modulo the word size. Each requested result must fit in
`T`. Construction uses $O(N)$ memory.

## Methods

| Method | Description | Time |
| --- | --- | --- |
| `RangeAddFenwickTree()` | Creates an empty array. | $O(1)$ |
| `explicit RangeAddFenwickTree(int n)` | Creates `n` zeros. | $O(N)$ |
| `explicit RangeAddFenwickTree(const std::vector<T>& values)` | Builds from the initial values. | $O(N)$ |
| `int size() const` | Returns the array length. | $O(1)$ |
| `bool empty() const` | Tests for zero length. | $O(1)$ |
| `void add(int l, int r, const T& x)` | Adds `x` to each element of `[l, r)` in place. | $O(\log N)$ |
| `T get(int i) const` | Returns the value at `i`. | $O(\log N)$ |
| `T sum(int r) const` | Sums `[0, r)`. | $O(\log N)$ |
| `T sum(int l, int r) const` | Sums `[l, r)`. An empty range has sum zero. | $O(\log N)$ |

For the difference array $d_i=a_i-a_{i-1}$ with $a_{-1}=0$, a range
addition changes only the two endpoints. The stored aggregates give the
prefix sum $r\sum_{i<r}d_i-\sum_{i<r}i\,d_i$.

## Example

<!-- verify-run -->
```cpp
#include "ds/range_query/range_add_fenwick_tree.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<long long> a = {1, 2, 3, 4};
    m1une::ds::RangeAddFenwickTree tree(a);
    tree.add(1, 4, 5);
    assert(tree.get(2) == 8);
    assert(tree.sum(3) == 16);
    assert(tree.sum(1, 4) == 24);
}
```
