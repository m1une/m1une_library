---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/detail/fenwick_value.hpp
    title: ds/detail/fenwick_value.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/ds/range_query/fenwick_tree_2d.test.cpp
    title: verify/ds/range_query/fenwick_tree_2d.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"ds/range_query/dense_fenwick_tree_2d.hpp\"\n\n\n\n#include\
    \ <cassert>\n#include <cstddef>\n#include <vector>\n\n#line 1 \"ds/detail/fenwick_value.hpp\"\
    \n\n\n\n#include <type_traits>\n\nnamespace m1une::ds::detail {\n\n// Signed Fenwick\
    \ cells and partial sums can exceed T before cancellation.\n// Compute modulo\
    \ 2^w and convert back to T only at the public boundary.\ntemplate <class T, bool\
    \ = std::is_integral_v<T> && std::is_signed_v<T>>\nstruct FenwickValue {\n   \
    \ using type = T;\n};\n\ntemplate <class T>\nstruct FenwickValue<T, true> {\n\
    \    using type = std::make_unsigned_t<T>;\n};\n\n}  // namespace m1une::ds::detail\n\
    \n\n#line 9 \"ds/range_query/dense_fenwick_tree_2d.hpp\"\n\nnamespace m1une::ds\
    \ {\n\n// Online point additions and half-open rectangle sums on a dense grid.\n\
    template <class T>\nclass DenseFenwickTree2D {\n    using Cell = typename detail::FenwickValue<T>::type;\n\
    \    int _h = 0, _w = 0;\n    std::vector<Cell> _data;\n\n    std::size_t row(int\
    \ i) const { return std::size_t(i) * _w; }\n\n    Cell prefix(int x, int y) const\
    \ {\n        Cell result{};\n        for (int i = x; i; i &= i - 1) {\n      \
    \      for (int j = y; j; j &= j - 1) result += _data[row(i - 1) + j - 1];\n \
    \       }\n        return result;\n    }\n\n   public:\n    using value_type =\
    \ T;\n\n    DenseFenwickTree2D() = default;\n\n    DenseFenwickTree2D(int h, int\
    \ w) : _h(h), _w(w) {\n        assert(h >= 0 && w >= 0);\n        assert(!w ||\
    \ std::size_t(h) <= _data.max_size() / w);\n        _data.resize(row(h));\n  \
    \  }\n\n    explicit DenseFenwickTree2D(const std::vector<std::vector<T>>& a)\n\
    \        : DenseFenwickTree2D(int(a.size()), a.empty() ? 0 : int(a[0].size()))\
    \ {\n        // Finish the horizontal Fenwick transform before propagating rows.\n\
    \        for (int i = 0; i < _h; ++i) {\n            assert(a[i].size() == std::size_t(_w));\n\
    \            for (int j = 0; j < _w; ++j) {\n                _data[row(i) + j]\
    \ += a[i][j];\n                int parent = j | (j + 1);\n                if (parent\
    \ < _w) _data[row(i) + parent] += _data[row(i) + j];\n            }\n        }\n\
    \        for (int i = 0; i < _h; ++i) {\n            int parent = i | (i + 1);\n\
    \            if (parent >= _h) continue;\n            for (int j = 0; j < _w;\
    \ ++j) _data[row(parent) + j] += _data[row(i) + j];\n        }\n    }\n\n    int\
    \ height() const { return _h; }\n    int width() const { return _w; }\n    bool\
    \ empty() const { return _data.empty(); }\n\n    void add(int x, int y, const\
    \ T& delta) {\n        assert(0 <= x && x < _h && 0 <= y && y < _w);\n       \
    \ for (int i = x; i < _h; i |= i + 1) {\n            for (int j = y; j < _w; j\
    \ |= j + 1) _data[row(i) + j] += delta;\n        }\n    }\n\n    T sum(int x,\
    \ int y) const {\n        assert(0 <= x && x <= _h && 0 <= y && y <= _w);\n  \
    \      return prefix(x, y);\n    }\n\n    T sum(int x1, int x2, int y1, int y2)\
    \ const {\n        assert(0 <= x1 && x1 <= x2 && x2 <= _h);\n        assert(0\
    \ <= y1 && y1 <= y2 && y2 <= _w);\n        return prefix(x2, y2) - prefix(x1,\
    \ y2) - prefix(x2, y1) + prefix(x1, y1);\n    }\n};\n\n}  // namespace m1une::ds\n\
    \n\n"
  code: "#ifndef M1UNE_DS_DENSE_FENWICK_TREE_2D_HPP\n#define M1UNE_DS_DENSE_FENWICK_TREE_2D_HPP\
    \ 1\n\n#include <cassert>\n#include <cstddef>\n#include <vector>\n\n#include \"\
    ../detail/fenwick_value.hpp\"\n\nnamespace m1une::ds {\n\n// Online point additions\
    \ and half-open rectangle sums on a dense grid.\ntemplate <class T>\nclass DenseFenwickTree2D\
    \ {\n    using Cell = typename detail::FenwickValue<T>::type;\n    int _h = 0,\
    \ _w = 0;\n    std::vector<Cell> _data;\n\n    std::size_t row(int i) const {\
    \ return std::size_t(i) * _w; }\n\n    Cell prefix(int x, int y) const {\n   \
    \     Cell result{};\n        for (int i = x; i; i &= i - 1) {\n            for\
    \ (int j = y; j; j &= j - 1) result += _data[row(i - 1) + j - 1];\n        }\n\
    \        return result;\n    }\n\n   public:\n    using value_type = T;\n\n  \
    \  DenseFenwickTree2D() = default;\n\n    DenseFenwickTree2D(int h, int w) : _h(h),\
    \ _w(w) {\n        assert(h >= 0 && w >= 0);\n        assert(!w || std::size_t(h)\
    \ <= _data.max_size() / w);\n        _data.resize(row(h));\n    }\n\n    explicit\
    \ DenseFenwickTree2D(const std::vector<std::vector<T>>& a)\n        : DenseFenwickTree2D(int(a.size()),\
    \ a.empty() ? 0 : int(a[0].size())) {\n        // Finish the horizontal Fenwick\
    \ transform before propagating rows.\n        for (int i = 0; i < _h; ++i) {\n\
    \            assert(a[i].size() == std::size_t(_w));\n            for (int j =\
    \ 0; j < _w; ++j) {\n                _data[row(i) + j] += a[i][j];\n         \
    \       int parent = j | (j + 1);\n                if (parent < _w) _data[row(i)\
    \ + parent] += _data[row(i) + j];\n            }\n        }\n        for (int\
    \ i = 0; i < _h; ++i) {\n            int parent = i | (i + 1);\n            if\
    \ (parent >= _h) continue;\n            for (int j = 0; j < _w; ++j) _data[row(parent)\
    \ + j] += _data[row(i) + j];\n        }\n    }\n\n    int height() const { return\
    \ _h; }\n    int width() const { return _w; }\n    bool empty() const { return\
    \ _data.empty(); }\n\n    void add(int x, int y, const T& delta) {\n        assert(0\
    \ <= x && x < _h && 0 <= y && y < _w);\n        for (int i = x; i < _h; i |= i\
    \ + 1) {\n            for (int j = y; j < _w; j |= j + 1) _data[row(i) + j] +=\
    \ delta;\n        }\n    }\n\n    T sum(int x, int y) const {\n        assert(0\
    \ <= x && x <= _h && 0 <= y && y <= _w);\n        return prefix(x, y);\n    }\n\
    \n    T sum(int x1, int x2, int y1, int y2) const {\n        assert(0 <= x1 &&\
    \ x1 <= x2 && x2 <= _h);\n        assert(0 <= y1 && y1 <= y2 && y2 <= _w);\n \
    \       return prefix(x2, y2) - prefix(x1, y2) - prefix(x2, y1) + prefix(x1, y1);\n\
    \    }\n};\n\n}  // namespace m1une::ds\n\n#endif  // M1UNE_DS_DENSE_FENWICK_TREE_2D_HPP\n"
  dependsOn:
  - ds/detail/fenwick_value.hpp
  isVerificationFile: false
  path: ds/range_query/dense_fenwick_tree_2d.hpp
  requiredBy: []
  timestamp: '2026-12-24 23:54:53+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/range_query/fenwick_tree_2d.test.cpp
documentation_of: ds/range_query/dense_fenwick_tree_2d.hpp
layout: document
title: Dense Fenwick Tree 2D
---

## Overview

`m1une::ds::DenseFenwickTree2D<T>` supports point additions and rectangle
sums on an $H \times W$ grid. Any cell can be updated immediately. The tree
stores $HW$ cells in one allocation and builds a matrix by propagating
horizontal sums, then vertical sums.

For large coordinate bounds with few update positions, use the
[coordinate-compressed Fenwick tree](https://m1une.github.io/m1une_library/ds/range_query/fenwick_tree_2d.hpp).

## Requirements

Dimensions are nonnegative `int` values and the matrix must be rectangular.
`T` is an additive commutative group with identity `T{}`, in-place addition,
addition and subtraction. For built-in signed integers only the answer needs
to fit in `T`. Internal sums use the corresponding unsigned type.

## Methods

The grid has $H$ rows and $W$ columns. The first coordinate indexes rows
and the second indexes columns. Each pair of bounds is half-open.

| Method | Description | Time |
| --- | --- | --- |
| `DenseFenwickTree2D()` | Creates an empty grid. | $O(1)$ |
| `DenseFenwickTree2D(int h, int w)` | Creates a zero-filled grid. | $O(HW)$ |
| `explicit DenseFenwickTree2D(const std::vector<std::vector<T>>& a)` | Builds from the given rows. An empty input has width zero. | $O(HW)$ |
| `int height() const` | Number of rows. | $O(1)$ |
| `int width() const` | Number of columns. | $O(1)$ |
| `bool empty() const` | True if either dimension is zero. | $O(1)$ |
| `void add(int x, int y, const T& delta)` | Adds `delta` to cell `(x,y)` in place. | $O(\log H\log W)$ |
| `T sum(int x, int y) const` | Sum on `[0,x) × [0,y)`. | $O(\log H\log W)$ |
| `T sum(int x1, int x2, int y1, int y2) const` | Sum on `[x1,x2) × [y1,y2)`. | $O(\log H\log W)$ |

## Example

<!-- verify-run -->
```cpp
#include "ds/range_query/dense_fenwick_tree_2d.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<std::vector<long long>> a = { {1, 2, 3}, {4, 5, 6} };
    m1une::ds::DenseFenwickTree2D<long long> bit(a);
    bit.add(1, 2, -4);
    assert(bit.sum(2, 3) == 17);
    assert(bit.sum(0, 2, 1, 3) == 12);
}
```
