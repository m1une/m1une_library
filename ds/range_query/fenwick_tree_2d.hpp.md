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
  bundledCode: "#line 1 \"ds/range_query/fenwick_tree_2d.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <cassert>\n#include <cstddef>\n#include <numeric>\n#include <tuple>\n\
    #include <type_traits>\n#include <utility>\n#include <vector>\n\n#line 1 \"ds/detail/fenwick_value.hpp\"\
    \n\n\n\n#line 5 \"ds/detail/fenwick_value.hpp\"\n\nnamespace m1une::ds::detail\
    \ {\n\n// Signed Fenwick cells and partial sums can exceed T before cancellation.\n\
    // Compute modulo 2^w and convert back to T only at the public boundary.\ntemplate\
    \ <class T, bool = std::is_integral_v<T> && std::is_signed_v<T>>\nstruct FenwickValue\
    \ {\n    using type = T;\n};\n\ntemplate <class T>\nstruct FenwickValue<T, true>\
    \ {\n    using type = std::make_unsigned_t<T>;\n};\n\n}  // namespace m1une::ds::detail\n\
    \n\n#line 14 \"ds/range_query/fenwick_tree_2d.hpp\"\n\nnamespace m1une {\nnamespace\
    \ ds {\n\ntemplate <class T, class X = int, class Y = X>\nclass FenwickTree2D\
    \ {\n   public:\n    using value_type = T;\n    using point_type = std::pair<X,\
    \ Y>;\n    using weighted_point_type = std::tuple<X, Y, T>;\n\n   private:\n \
    \   using Cell = typename detail::FenwickValue<T>::type;\n    std::vector<point_type>\
    \ _points;\n    std::vector<X> _xs;\n    std::vector<std::vector<Y>> _ys;\n  \
    \  std::vector<std::vector<Cell>> _data;\n\n    static std::vector<point_type>\
    \ normalize_points(\n        std::vector<point_type> points\n    ) {\n       \
    \ std::sort(points.begin(), points.end());\n        points.erase(std::unique(points.begin(),\
    \ points.end()), points.end());\n        return points;\n    }\n\n    template\
    \ <class Point>\n    void build_rows(const std::vector<Point>& points) {\n   \
    \     _xs.clear();\n        for (const auto& point : _points) {\n            if\
    \ (_xs.empty() || _xs.back() != point.first) _xs.push_back(point.first);\n   \
    \     }\n        const std::size_t n = _xs.size();\n        _ys.assign(n + 1,\
    \ {});\n        _data.assign(n + 1, {});\n        std::vector<std::size_t> order(points.size());\n\
    \        std::iota(order.begin(), order.end(), std::size_t(0));\n        std::sort(order.begin(),\
    \ order.end(), [&](std::size_t i, std::size_t j) {\n            return std::get<1>(points[i])\
    \ < std::get<1>(points[j]);\n        });\n\n        // All rows receive their\
    \ y-coordinates in sorted order. Count each\n        // distinct y once per row\
    \ so duplicate-heavy inputs stay compact.\n        std::vector<std::size_t> row(points.size()),\
    \ count(n + 1), last(n + 1, points.size());\n        for (auto i : order) {\n\
    \            const auto& x = std::get<0>(points[i]);\n            row[i] = std::lower_bound(_xs.begin(),\
    \ _xs.end(), x) - _xs.begin() + 1;\n            for (auto k = row[i]; k <= n;\
    \ k += k & -k) {\n                if (last[k] != points.size() &&\n          \
    \          std::get<1>(points[last[k]]) == std::get<1>(points[i])) break;\n  \
    \              ++count[k];\n                last[k] = i;\n            }\n    \
    \    }\n        for (std::size_t k = 1; k <= n; ++k) {\n            _ys[k].reserve(count[k]);\n\
    \            _data[k].assign(count[k] + 1, Cell{});\n        }\n        for (auto\
    \ i : order) {\n            const auto& y = std::get<1>(points[i]);\n        \
    \    for (auto k = row[i]; k <= n; k += k & -k) {\n                auto& ys =\
    \ _ys[k];\n                if (ys.empty() || ys.back() != y) ys.push_back(y);\n\
    \                if constexpr (std::is_same_v<Point, weighted_point_type>) {\n\
    \                    _data[k][ys.size()] += std::get<2>(points[i]);\n        \
    \        }\n            }\n        }\n        if constexpr (std::is_same_v<Point,\
    \ weighted_point_type>) {\n            // Linear Fenwick build in every row.\n\
    \            for (auto& data : _data) {\n                for (std::size_t j =\
    \ 1; j < data.size(); ++j) {\n                    auto parent = j + (j & -j);\n\
    \                    if (parent < data.size()) data[parent] += data[j];\n    \
    \            }\n            }\n        }\n    }\n\n    Cell prefix_sum_by_x_count(std::size_t\
    \ x_count, const Y& y_upper) const {\n        Cell result{};\n        for (std::size_t\
    \ x_index = x_count; x_index > 0; x_index -= x_index & -x_index) {\n         \
    \   const std::vector<Y>& ys = _ys[x_index];\n            std::size_t y_index\
    \ = std::size_t(\n                std::lower_bound(ys.begin(), ys.end(), y_upper)\
    \ - ys.begin()\n            );\n            const std::vector<Cell>& data = _data[x_index];\n\
    \            while (y_index > 0) {\n                result += data[y_index];\n\
    \                y_index -= y_index & -y_index;\n            }\n        }\n  \
    \      return result;\n    }\n\n    Cell prefix_sum(const X& x_upper, const Y&\
    \ y_upper) const {\n        const std::size_t x_count = std::size_t(\n       \
    \     std::lower_bound(_xs.begin(), _xs.end(), x_upper) - _xs.begin()\n      \
    \  );\n        return prefix_sum_by_x_count(x_count, y_upper);\n    }\n\n   public:\n\
    \    FenwickTree2D() : _ys(1), _data(1) {}\n\n    explicit FenwickTree2D(std::vector<point_type>\
    \ points) {\n        build(std::move(points));\n    }\n\n    explicit FenwickTree2D(\n\
    \        const std::vector<weighted_point_type>& points\n    ) {\n        build(points);\n\
    \    }\n\n    void build(std::vector<point_type> points) {\n        _points =\
    \ normalize_points(std::move(points));\n        build_rows(_points);\n    }\n\n\
    \    void build(const std::vector<weighted_point_type>& points) {\n        std::vector<point_type>\
    \ coordinates;\n        coordinates.reserve(points.size());\n        for (const\
    \ auto& [x, y, value] : points) {\n            (void)value;\n            coordinates.emplace_back(x,\
    \ y);\n        }\n        _points = normalize_points(std::move(coordinates));\n\
    \        build_rows(points);\n    }\n\n    int size() const {\n        return\
    \ int(_points.size());\n    }\n\n    bool empty() const {\n        return _points.empty();\n\
    \    }\n\n    int x_size() const {\n        return int(_xs.size());\n    }\n\n\
    \    const std::vector<X>& xs() const {\n        return _xs;\n    }\n\n    bool\
    \ contains_point(const X& x, const Y& y) const {\n        return std::binary_search(_points.begin(),\
    \ _points.end(), point_type(x, y));\n    }\n\n    void add(const X& x, const Y&\
    \ y, const T& value) {\n        assert(contains_point(x, y));\n        std::size_t\
    \ x_index = std::size_t(\n            std::lower_bound(_xs.begin(), _xs.end(),\
    \ x) - _xs.begin()\n        ) + 1;\n        while (x_index <= _xs.size()) {\n\
    \            const std::vector<Y>& ys = _ys[x_index];\n            std::size_t\
    \ y_index = std::size_t(\n                std::lower_bound(ys.begin(), ys.end(),\
    \ y) - ys.begin()\n            ) + 1;\n            std::vector<Cell>& data = _data[x_index];\n\
    \            while (y_index < data.size()) {\n                data[y_index] +=\
    \ value;\n                y_index += y_index & -y_index;\n            }\n    \
    \        x_index += x_index & -x_index;\n        }\n    }\n\n    T sum(const X&\
    \ x_upper, const Y& y_upper) const {\n        return prefix_sum(x_upper, y_upper);\n\
    \    }\n\n    T sum(\n        const X& x_lower,\n        const X& x_upper,\n \
    \       const Y& y_lower,\n        const Y& y_upper\n    ) const {\n        assert(!(x_upper\
    \ < x_lower));\n        assert(!(y_upper < y_lower));\n        return prefix_sum(x_upper,\
    \ y_upper) -\n               prefix_sum(x_lower, y_upper) -\n               prefix_sum(x_upper,\
    \ y_lower) +\n               prefix_sum(x_lower, y_lower);\n    }\n};\n\n}  //\
    \ namespace ds\n}  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_DS_FENWICK_TREE_2D_HPP\n#define M1UNE_DS_FENWICK_TREE_2D_HPP\
    \ 1\n\n#include <algorithm>\n#include <cassert>\n#include <cstddef>\n#include\
    \ <numeric>\n#include <tuple>\n#include <type_traits>\n#include <utility>\n#include\
    \ <vector>\n\n#include \"../detail/fenwick_value.hpp\"\n\nnamespace m1une {\n\
    namespace ds {\n\ntemplate <class T, class X = int, class Y = X>\nclass FenwickTree2D\
    \ {\n   public:\n    using value_type = T;\n    using point_type = std::pair<X,\
    \ Y>;\n    using weighted_point_type = std::tuple<X, Y, T>;\n\n   private:\n \
    \   using Cell = typename detail::FenwickValue<T>::type;\n    std::vector<point_type>\
    \ _points;\n    std::vector<X> _xs;\n    std::vector<std::vector<Y>> _ys;\n  \
    \  std::vector<std::vector<Cell>> _data;\n\n    static std::vector<point_type>\
    \ normalize_points(\n        std::vector<point_type> points\n    ) {\n       \
    \ std::sort(points.begin(), points.end());\n        points.erase(std::unique(points.begin(),\
    \ points.end()), points.end());\n        return points;\n    }\n\n    template\
    \ <class Point>\n    void build_rows(const std::vector<Point>& points) {\n   \
    \     _xs.clear();\n        for (const auto& point : _points) {\n            if\
    \ (_xs.empty() || _xs.back() != point.first) _xs.push_back(point.first);\n   \
    \     }\n        const std::size_t n = _xs.size();\n        _ys.assign(n + 1,\
    \ {});\n        _data.assign(n + 1, {});\n        std::vector<std::size_t> order(points.size());\n\
    \        std::iota(order.begin(), order.end(), std::size_t(0));\n        std::sort(order.begin(),\
    \ order.end(), [&](std::size_t i, std::size_t j) {\n            return std::get<1>(points[i])\
    \ < std::get<1>(points[j]);\n        });\n\n        // All rows receive their\
    \ y-coordinates in sorted order. Count each\n        // distinct y once per row\
    \ so duplicate-heavy inputs stay compact.\n        std::vector<std::size_t> row(points.size()),\
    \ count(n + 1), last(n + 1, points.size());\n        for (auto i : order) {\n\
    \            const auto& x = std::get<0>(points[i]);\n            row[i] = std::lower_bound(_xs.begin(),\
    \ _xs.end(), x) - _xs.begin() + 1;\n            for (auto k = row[i]; k <= n;\
    \ k += k & -k) {\n                if (last[k] != points.size() &&\n          \
    \          std::get<1>(points[last[k]]) == std::get<1>(points[i])) break;\n  \
    \              ++count[k];\n                last[k] = i;\n            }\n    \
    \    }\n        for (std::size_t k = 1; k <= n; ++k) {\n            _ys[k].reserve(count[k]);\n\
    \            _data[k].assign(count[k] + 1, Cell{});\n        }\n        for (auto\
    \ i : order) {\n            const auto& y = std::get<1>(points[i]);\n        \
    \    for (auto k = row[i]; k <= n; k += k & -k) {\n                auto& ys =\
    \ _ys[k];\n                if (ys.empty() || ys.back() != y) ys.push_back(y);\n\
    \                if constexpr (std::is_same_v<Point, weighted_point_type>) {\n\
    \                    _data[k][ys.size()] += std::get<2>(points[i]);\n        \
    \        }\n            }\n        }\n        if constexpr (std::is_same_v<Point,\
    \ weighted_point_type>) {\n            // Linear Fenwick build in every row.\n\
    \            for (auto& data : _data) {\n                for (std::size_t j =\
    \ 1; j < data.size(); ++j) {\n                    auto parent = j + (j & -j);\n\
    \                    if (parent < data.size()) data[parent] += data[j];\n    \
    \            }\n            }\n        }\n    }\n\n    Cell prefix_sum_by_x_count(std::size_t\
    \ x_count, const Y& y_upper) const {\n        Cell result{};\n        for (std::size_t\
    \ x_index = x_count; x_index > 0; x_index -= x_index & -x_index) {\n         \
    \   const std::vector<Y>& ys = _ys[x_index];\n            std::size_t y_index\
    \ = std::size_t(\n                std::lower_bound(ys.begin(), ys.end(), y_upper)\
    \ - ys.begin()\n            );\n            const std::vector<Cell>& data = _data[x_index];\n\
    \            while (y_index > 0) {\n                result += data[y_index];\n\
    \                y_index -= y_index & -y_index;\n            }\n        }\n  \
    \      return result;\n    }\n\n    Cell prefix_sum(const X& x_upper, const Y&\
    \ y_upper) const {\n        const std::size_t x_count = std::size_t(\n       \
    \     std::lower_bound(_xs.begin(), _xs.end(), x_upper) - _xs.begin()\n      \
    \  );\n        return prefix_sum_by_x_count(x_count, y_upper);\n    }\n\n   public:\n\
    \    FenwickTree2D() : _ys(1), _data(1) {}\n\n    explicit FenwickTree2D(std::vector<point_type>\
    \ points) {\n        build(std::move(points));\n    }\n\n    explicit FenwickTree2D(\n\
    \        const std::vector<weighted_point_type>& points\n    ) {\n        build(points);\n\
    \    }\n\n    void build(std::vector<point_type> points) {\n        _points =\
    \ normalize_points(std::move(points));\n        build_rows(_points);\n    }\n\n\
    \    void build(const std::vector<weighted_point_type>& points) {\n        std::vector<point_type>\
    \ coordinates;\n        coordinates.reserve(points.size());\n        for (const\
    \ auto& [x, y, value] : points) {\n            (void)value;\n            coordinates.emplace_back(x,\
    \ y);\n        }\n        _points = normalize_points(std::move(coordinates));\n\
    \        build_rows(points);\n    }\n\n    int size() const {\n        return\
    \ int(_points.size());\n    }\n\n    bool empty() const {\n        return _points.empty();\n\
    \    }\n\n    int x_size() const {\n        return int(_xs.size());\n    }\n\n\
    \    const std::vector<X>& xs() const {\n        return _xs;\n    }\n\n    bool\
    \ contains_point(const X& x, const Y& y) const {\n        return std::binary_search(_points.begin(),\
    \ _points.end(), point_type(x, y));\n    }\n\n    void add(const X& x, const Y&\
    \ y, const T& value) {\n        assert(contains_point(x, y));\n        std::size_t\
    \ x_index = std::size_t(\n            std::lower_bound(_xs.begin(), _xs.end(),\
    \ x) - _xs.begin()\n        ) + 1;\n        while (x_index <= _xs.size()) {\n\
    \            const std::vector<Y>& ys = _ys[x_index];\n            std::size_t\
    \ y_index = std::size_t(\n                std::lower_bound(ys.begin(), ys.end(),\
    \ y) - ys.begin()\n            ) + 1;\n            std::vector<Cell>& data = _data[x_index];\n\
    \            while (y_index < data.size()) {\n                data[y_index] +=\
    \ value;\n                y_index += y_index & -y_index;\n            }\n    \
    \        x_index += x_index & -x_index;\n        }\n    }\n\n    T sum(const X&\
    \ x_upper, const Y& y_upper) const {\n        return prefix_sum(x_upper, y_upper);\n\
    \    }\n\n    T sum(\n        const X& x_lower,\n        const X& x_upper,\n \
    \       const Y& y_lower,\n        const Y& y_upper\n    ) const {\n        assert(!(x_upper\
    \ < x_lower));\n        assert(!(y_upper < y_lower));\n        return prefix_sum(x_upper,\
    \ y_upper) -\n               prefix_sum(x_lower, y_upper) -\n               prefix_sum(x_upper,\
    \ y_lower) +\n               prefix_sum(x_lower, y_lower);\n    }\n};\n\n}  //\
    \ namespace ds\n}  // namespace m1une\n\n#endif  // M1UNE_DS_FENWICK_TREE_2D_HPP\n"
  dependsOn:
  - ds/detail/fenwick_value.hpp
  isVerificationFile: false
  path: ds/range_query/fenwick_tree_2d.hpp
  requiredBy: []
  timestamp: '2026-12-25 01:10:31+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/range_query/fenwick_tree_2d.test.cpp
documentation_of: ds/range_query/fenwick_tree_2d.hpp
layout: document
title: Fenwick Tree 2D
---

## Overview

`FenwickTree2D` is a coordinate-compressed two-dimensional Fenwick tree. It
supports additive point updates and rectangle-sum queries while storing only
coordinates that may be updated.

```cpp
#include "ds/range_query/fenwick_tree_2d.hpp"
```

For a dense rectangular grid, use [DenseFenwickTree2D](https://m1une.github.io/m1une_library/ds/range_query/dense_fenwick_tree_2d.hpp) to
build directly from a matrix and update arbitrary cells.

All points that may be updated must be registered during construction or the
last call to `build`.

## Template Parameters

```cpp
template <class T, class X = int, class Y = X>
class FenwickTree2D;
```

* `T` is the stored sum type. It must support default construction, addition,
  and subtraction.
* `X` and `Y` are the coordinate types and must be sortable and
  equality-comparable.

With built-in signed integers, the tree evaluates cell updates, prefix sums
and inclusion-exclusion in the corresponding unsigned type. Only the requested
sum needs to fit in `T`. Each registered coordinate count must fit in `int`.

The class is in `m1une::ds` and provides these aliases:

```cpp
using value_type = T;
using point_type = std::pair<X, Y>;
using weighted_point_type = std::tuple<X, Y, T>;
```

## Interface

$N$ counts input points including duplicates. Construction sorts the points
by y-coordinate once, distributes them to the outer Fenwick rows in that
order and builds each inner Fenwick array in linear time. It uses $O(N)$
temporary storage beyond the finished structure.

| Method | Description | Complexity |
| --- | --- | --- |
| `FenwickTree2D()` | Constructs an empty tree. | $O(1)$ |
| `FenwickTree2D(std::vector<point_type> points)` | Registers the points with initial value zero. Duplicate coordinates are removed. | $O(N\log N)$ |
| `FenwickTree2D(const std::vector<weighted_point_type>& points)` | Registers the coordinates and adds every supplied weight. Weights at duplicate coordinates are summed. | $O(N\log N)$ |
| `void build(std::vector<point_type> points)` | Rebuilds from registered coordinates and resets all values to zero. | $O(N\log N)$ |
| `void build(const std::vector<weighted_point_type>& points)` | Rebuilds and adds all supplied weights. | $O(N\log N)$ |
| `int size() const` | Returns the number of distinct registered points. | $O(1)$ |
| `bool empty() const` | Returns whether no points are registered. | $O(1)$ |
| `int x_size() const` | Returns the number of distinct registered x-coordinates. | $O(1)$ |
| `const std::vector<X>& xs() const` | Returns the sorted distinct x-coordinates. | $O(1)$ |
| `bool contains_point(x, y) const` | Tests whether `(x, y)` is registered. | $O(\log N)$ |
| `void add(x, y, value)` | Adds `value` at a registered point. | $O(\log^2 N)$ |
| `T sum(x_upper, y_upper) const` | Returns the sum over `x < x_upper` and `y < y_upper`. | $O(\log^2 N)$ |
| `T sum(x_lower, x_upper, y_lower, y_upper) const` | Returns the sum in `[x_lower, x_upper) × [y_lower, y_upper)`. | $O(\log^2 N)$ |

The structure uses $O(N\log N)$ memory. Query boundaries do not need to be
registered coordinates. Calling `add` for an unregistered point is invalid.

Unlike `Segtree2D`, this structure only supports additive updates and sums. In
return, its nodes are Fenwick arrays rather than segment trees, giving smaller
memory use and constants for this operation set.

## Example

<!-- verify-run -->
```cpp
#include "ds/range_query/fenwick_tree_2d.hpp"

#include <cassert>
#include <utility>
#include <vector>

int main() {
    std::vector<std::pair<int, int>> points{
        {1, 2},
        {3, 4},
        {5, 1}
    };
    m1une::ds::FenwickTree2D<long long> fenwick(points);

    fenwick.add(1, 2, 10);
    fenwick.add(3, 4, 20);
    fenwick.add(5, 1, 30);

    assert(fenwick.sum(0, 4, 0, 5) == 30);
    assert(fenwick.sum(4, 3) == 10);
}
```
