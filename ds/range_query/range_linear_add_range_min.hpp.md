---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/ds/range_query/range_linear_add_range_min.test.cpp
    title: verify/ds/range_query/range_linear_add_range_min.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"ds/range_query/range_linear_add_range_min.hpp\"\n\n\n\n\
    #include <cassert>\n#include <concepts>\n#include <limits>\n#include <utility>\n\
    #include <vector>\n\nnamespace m1une::ds {\n\n// Segment tree of lower hulls.\
    \ Only the edge crossing each split is stored.\ntemplate <std::signed_integral\
    \ T = long long>\nclass RangeLinearAddRangeMin {\n    static_assert(sizeof(T)\
    \ <= 8);\n    using Wide = __int128_t;\n\n    static T narrow(Wide x) {\n    \
    \    assert(std::numeric_limits<T>::lowest() <= x && x <= std::numeric_limits<T>::max());\n\
    \        return T(x);\n    }\n\n    struct Line {\n        Wide slope = 0, intercept\
    \ = 0;\n\n        void add(Line f) {\n            slope += f.slope;\n        \
    \    intercept += f.intercept;\n        }\n\n        T apply(int i, T y) const\
    \ { return narrow(y + slope * i + intercept); }\n    };\n\n    struct Point {\n\
    \        int x;\n        T y;\n    };\n\n    struct Node {\n        // Coordinates\
    \ before this node's lazy addition.\n        Point a, b;\n        Line lazy;\n\
    \    };\n\n    // A non-leaf [l,r) is identified by its unique split m in [1,n).\n\
    \    struct Range {\n        int l, r;\n        bool leaf() const { return r -\
    \ l == 1; }\n        int mid() const { return l + (r - l) / 2; }\n        Range\
    \ left() const { return {l, mid()}; }\n        Range right() const { return {mid(),\
    \ r}; }\n    };\n\n    std::vector<T> _values;\n    std::vector<Node> _nodes;\n\
    \n    // A cursor on a child hull, with all inherited additions included.\n  \
    \  struct Cursor {\n        Range range;\n        Line shift;\n        Point a,\
    \ b;\n    };\n\n    void load(Cursor& cur, Range range) const {\n        cur.range\
    \ = range;\n        if (range.leaf()) {\n            int i = range.l;\n      \
    \      cur.a = cur.b = {i, cur.shift.apply(i, _values[i])};\n            return;\n\
    \        }\n        const auto& node = _nodes[range.mid()];\n        cur.shift.add(node.lazy);\n\
    \        cur.a = {node.a.x, cur.shift.apply(node.a.x, node.a.y)};\n        cur.b\
    \ = {node.b.x, cur.shift.apply(node.b.x, node.b.y)};\n    }\n\n    // Positive\
    \ if c lies above the oriented line ab.\n    static Wide turn(Point a, Point b,\
    \ Point c) {\n        return (Wide(c.y) - a.y) * (b.x - a.x) - (Wide(b.y) - a.y)\
    \ * (c.x - a.x);\n    }\n\n    // Rebuild after pushing. Descend one of the two\
    \ hulls at each step\n    // until the two remaining points form their lower common\
    \ tangent.\n    void pull(Range range) {\n        const int m = range.mid();\n\
    \        Cursor left, right;\n        load(left, range.left());\n        load(right,\
    \ range.right());\n        while (!left.range.leaf() || !right.range.leaf()) {\n\
    \            const auto a = left.a, b = left.b, c = right.a, d = right.b;\n  \
    \          const Wide gap = turn(a, b, c);\n            if (gap < 0) {\n     \
    \           load(left, left.range.left());\n            } else if (turn(b, c,\
    \ d) < 0) {\n                load(right, right.range.right());\n            }\
    \ else if (left.range.leaf()) {\n                load(right, right.range.left());\n\
    \            } else if (right.range.leaf()) {\n                load(left, left.range.right());\n\
    \            } else {\n                // The supporting lines meet between b\
    \ and c (or coincide).\n                // Compare their heights at x=m, using\
    \ integer interpolation\n                // of the signed vertical gaps at c and\
    \ d.\n                if (gap * (d.x - m) > turn(a, b, d) * (c.x - m)) {\n   \
    \                 load(left, left.range.right());\n                } else {\n\
    \                    load(right, right.range.left());\n                }\n   \
    \         }\n        }\n        _nodes[m].a = left.a;\n        _nodes[m].b = right.a;\n\
    \    }\n\n    void build(Range range) {\n        if (range.leaf()) return;\n \
    \       build(range.left());\n        build(range.right());\n        pull(range);\n\
    \    }\n\n    void apply(Range range, Line f) {\n        if (range.leaf()) _values[range.l]\
    \ = f.apply(range.l, _values[range.l]);\n        else _nodes[range.mid()].lazy.add(f);\n\
    \    }\n\n    void update(Range range, int l, int r, Line f) {\n        if (l\
    \ <= range.l && range.r <= r) {\n            apply(range, f);\n            return;\n\
    \        }\n        const int m = range.mid();\n        auto& lazy = _nodes[m].lazy;\n\
    \        if (lazy.slope || lazy.intercept) {\n            apply(range.left(),\
    \ lazy);\n            apply(range.right(), lazy);\n            lazy = {};\n  \
    \      }\n        if (l < m) update(range.left(), l, r, f);\n        if (m < r)\
    \ update(range.right(), l, r, f);\n        pull(range);\n    }\n\n    // A horizontal\
    \ or ascending bridge puts the leftmost minimum on\n    // the left. Only the\
    \ slope affects this choice.\n    Point minimum(Range range, int l, int r, Line\
    \ shift) const {\n        while (!range.leaf()) {\n            int m = range.mid();\n\
    \            const auto& node = _nodes[m];\n            shift.add(node.lazy);\n\
    \            if (l <= range.l && range.r <= r) {\n                Wide dy = Wide(node.b.y)\
    \ - node.a.y + shift.slope * (node.b.x - node.a.x);\n                range = dy\
    \ < 0 ? range.right() : range.left();\n            } else if (r <= m) {\n    \
    \            range = range.left();\n            } else if (l >= m) {\n       \
    \         range = range.right();\n            } else {\n                Point\
    \ a = minimum(range.left(), l, r, shift);\n                Point b = minimum(range.right(),\
    \ l, r, shift);\n                return a.y <= b.y ? a : b;\n            }\n \
    \       }\n        return {range.l, shift.apply(range.l, _values[range.l])};\n\
    \    }\n\n    Point minimum(int l, int r) const {\n        assert(0 <= l && l\
    \ < r && r <= size());\n        return minimum({0, size()}, l, r, {});\n    }\n\
    \n   public:\n    explicit RangeLinearAddRangeMin(std::vector<T> values) : _values(std::move(values))\
    \ {\n        assert(_values.size() <= std::numeric_limits<int>::max());\n    \
    \    if (empty()) return;\n        _nodes.resize(size());\n        build({0, size()});\n\
    \    }\n\n    int size() const { return int(_values.size()); }\n    bool empty()\
    \ const { return _values.empty(); }\n\n    T get(int i) const {\n        assert(0\
    \ <= i && i < size());\n        return minimum(i, i + 1).y;\n    }\n\n    void\
    \ set(int i, T value) {\n        assert(0 <= i && i < size());\n        update({0,\
    \ size()}, i, i + 1, {0, Wide(value) - get(i)});\n    }\n\n    // Add a*i + b\
    \ using the original, zero-based index.\n    void add(int l, int r, T a, T b)\
    \ {\n        assert(0 <= l && l <= r && r <= size());\n        if (l != r) update({0,\
    \ size()}, l, r, {a, b});\n    }\n\n    T min(int l, int r) const { return minimum(l,\
    \ r).y; }\n    int argmin(int l, int r) const { return minimum(l, r).x; }\n};\n\
    \n}  // namespace m1une::ds\n\n\n"
  code: "#ifndef M1UNE_DS_RANGE_LINEAR_ADD_RANGE_MIN_HPP\n#define M1UNE_DS_RANGE_LINEAR_ADD_RANGE_MIN_HPP\
    \ 1\n\n#include <cassert>\n#include <concepts>\n#include <limits>\n#include <utility>\n\
    #include <vector>\n\nnamespace m1une::ds {\n\n// Segment tree of lower hulls.\
    \ Only the edge crossing each split is stored.\ntemplate <std::signed_integral\
    \ T = long long>\nclass RangeLinearAddRangeMin {\n    static_assert(sizeof(T)\
    \ <= 8);\n    using Wide = __int128_t;\n\n    static T narrow(Wide x) {\n    \
    \    assert(std::numeric_limits<T>::lowest() <= x && x <= std::numeric_limits<T>::max());\n\
    \        return T(x);\n    }\n\n    struct Line {\n        Wide slope = 0, intercept\
    \ = 0;\n\n        void add(Line f) {\n            slope += f.slope;\n        \
    \    intercept += f.intercept;\n        }\n\n        T apply(int i, T y) const\
    \ { return narrow(y + slope * i + intercept); }\n    };\n\n    struct Point {\n\
    \        int x;\n        T y;\n    };\n\n    struct Node {\n        // Coordinates\
    \ before this node's lazy addition.\n        Point a, b;\n        Line lazy;\n\
    \    };\n\n    // A non-leaf [l,r) is identified by its unique split m in [1,n).\n\
    \    struct Range {\n        int l, r;\n        bool leaf() const { return r -\
    \ l == 1; }\n        int mid() const { return l + (r - l) / 2; }\n        Range\
    \ left() const { return {l, mid()}; }\n        Range right() const { return {mid(),\
    \ r}; }\n    };\n\n    std::vector<T> _values;\n    std::vector<Node> _nodes;\n\
    \n    // A cursor on a child hull, with all inherited additions included.\n  \
    \  struct Cursor {\n        Range range;\n        Line shift;\n        Point a,\
    \ b;\n    };\n\n    void load(Cursor& cur, Range range) const {\n        cur.range\
    \ = range;\n        if (range.leaf()) {\n            int i = range.l;\n      \
    \      cur.a = cur.b = {i, cur.shift.apply(i, _values[i])};\n            return;\n\
    \        }\n        const auto& node = _nodes[range.mid()];\n        cur.shift.add(node.lazy);\n\
    \        cur.a = {node.a.x, cur.shift.apply(node.a.x, node.a.y)};\n        cur.b\
    \ = {node.b.x, cur.shift.apply(node.b.x, node.b.y)};\n    }\n\n    // Positive\
    \ if c lies above the oriented line ab.\n    static Wide turn(Point a, Point b,\
    \ Point c) {\n        return (Wide(c.y) - a.y) * (b.x - a.x) - (Wide(b.y) - a.y)\
    \ * (c.x - a.x);\n    }\n\n    // Rebuild after pushing. Descend one of the two\
    \ hulls at each step\n    // until the two remaining points form their lower common\
    \ tangent.\n    void pull(Range range) {\n        const int m = range.mid();\n\
    \        Cursor left, right;\n        load(left, range.left());\n        load(right,\
    \ range.right());\n        while (!left.range.leaf() || !right.range.leaf()) {\n\
    \            const auto a = left.a, b = left.b, c = right.a, d = right.b;\n  \
    \          const Wide gap = turn(a, b, c);\n            if (gap < 0) {\n     \
    \           load(left, left.range.left());\n            } else if (turn(b, c,\
    \ d) < 0) {\n                load(right, right.range.right());\n            }\
    \ else if (left.range.leaf()) {\n                load(right, right.range.left());\n\
    \            } else if (right.range.leaf()) {\n                load(left, left.range.right());\n\
    \            } else {\n                // The supporting lines meet between b\
    \ and c (or coincide).\n                // Compare their heights at x=m, using\
    \ integer interpolation\n                // of the signed vertical gaps at c and\
    \ d.\n                if (gap * (d.x - m) > turn(a, b, d) * (c.x - m)) {\n   \
    \                 load(left, left.range.right());\n                } else {\n\
    \                    load(right, right.range.left());\n                }\n   \
    \         }\n        }\n        _nodes[m].a = left.a;\n        _nodes[m].b = right.a;\n\
    \    }\n\n    void build(Range range) {\n        if (range.leaf()) return;\n \
    \       build(range.left());\n        build(range.right());\n        pull(range);\n\
    \    }\n\n    void apply(Range range, Line f) {\n        if (range.leaf()) _values[range.l]\
    \ = f.apply(range.l, _values[range.l]);\n        else _nodes[range.mid()].lazy.add(f);\n\
    \    }\n\n    void update(Range range, int l, int r, Line f) {\n        if (l\
    \ <= range.l && range.r <= r) {\n            apply(range, f);\n            return;\n\
    \        }\n        const int m = range.mid();\n        auto& lazy = _nodes[m].lazy;\n\
    \        if (lazy.slope || lazy.intercept) {\n            apply(range.left(),\
    \ lazy);\n            apply(range.right(), lazy);\n            lazy = {};\n  \
    \      }\n        if (l < m) update(range.left(), l, r, f);\n        if (m < r)\
    \ update(range.right(), l, r, f);\n        pull(range);\n    }\n\n    // A horizontal\
    \ or ascending bridge puts the leftmost minimum on\n    // the left. Only the\
    \ slope affects this choice.\n    Point minimum(Range range, int l, int r, Line\
    \ shift) const {\n        while (!range.leaf()) {\n            int m = range.mid();\n\
    \            const auto& node = _nodes[m];\n            shift.add(node.lazy);\n\
    \            if (l <= range.l && range.r <= r) {\n                Wide dy = Wide(node.b.y)\
    \ - node.a.y + shift.slope * (node.b.x - node.a.x);\n                range = dy\
    \ < 0 ? range.right() : range.left();\n            } else if (r <= m) {\n    \
    \            range = range.left();\n            } else if (l >= m) {\n       \
    \         range = range.right();\n            } else {\n                Point\
    \ a = minimum(range.left(), l, r, shift);\n                Point b = minimum(range.right(),\
    \ l, r, shift);\n                return a.y <= b.y ? a : b;\n            }\n \
    \       }\n        return {range.l, shift.apply(range.l, _values[range.l])};\n\
    \    }\n\n    Point minimum(int l, int r) const {\n        assert(0 <= l && l\
    \ < r && r <= size());\n        return minimum({0, size()}, l, r, {});\n    }\n\
    \n   public:\n    explicit RangeLinearAddRangeMin(std::vector<T> values) : _values(std::move(values))\
    \ {\n        assert(_values.size() <= std::numeric_limits<int>::max());\n    \
    \    if (empty()) return;\n        _nodes.resize(size());\n        build({0, size()});\n\
    \    }\n\n    int size() const { return int(_values.size()); }\n    bool empty()\
    \ const { return _values.empty(); }\n\n    T get(int i) const {\n        assert(0\
    \ <= i && i < size());\n        return minimum(i, i + 1).y;\n    }\n\n    void\
    \ set(int i, T value) {\n        assert(0 <= i && i < size());\n        update({0,\
    \ size()}, i, i + 1, {0, Wide(value) - get(i)});\n    }\n\n    // Add a*i + b\
    \ using the original, zero-based index.\n    void add(int l, int r, T a, T b)\
    \ {\n        assert(0 <= l && l <= r && r <= size());\n        if (l != r) update({0,\
    \ size()}, l, r, {a, b});\n    }\n\n    T min(int l, int r) const { return minimum(l,\
    \ r).y; }\n    int argmin(int l, int r) const { return minimum(l, r).x; }\n};\n\
    \n}  // namespace m1une::ds\n\n#endif  // M1UNE_DS_RANGE_LINEAR_ADD_RANGE_MIN_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: ds/range_query/range_linear_add_range_min.hpp
  requiredBy: []
  timestamp: '2026-12-25 01:10:31+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/range_query/range_linear_add_range_min.test.cpp
documentation_of: ds/range_query/range_linear_add_range_min.hpp
layout: document
title: Range Linear Add Range Min
---

## Overview

`m1une::ds::RangeLinearAddRangeMin<T>` adds `a*i + b` at every index `i`
in `[l, r)`, then answers minimum and leftmost minimum-position queries.
The index is **absolute**. To add `a*(i-l) + c`, pass `c - a*l` as the
intercept if it fits. For example, `add(3, 6, 2, -1)` adds $5,7,9$.
The [linear acted monoids](https://m1une.github.io/m1une_library/acted_monoid/concept.hpp#affine-functions-and-arithmetic-progressions)
use an offset from the left endpoint, so their tag for this progression
is `{2, 5}`.

## Requirements and representation

`T` is a signed integer type of up to 64 bits, defaulting to `long long`.
The array length must fit in `int`. Every resulting element must fit in
`T` after each update. The implementation uses signed 128-bit arithmetic
for lazy coefficients, evaluation and slope comparisons. Intermediate
expressions must fit that type.

Represent each element by the point $(i,A_i)$. Each internal node of a
segment tree stores just the lower common tangent between the two child
hulls, as an edge joining one point in each child. Adding a line to the
whole interval preserves the endpoints of this edge, so the node can
defer the update using two coefficients.

* For a partial update, rebuild each affected ancestor by finding a new
  tangent. One step discards half of one child interval. This costs
  $O(\log k)$ for a node covering $k$ elements.
* For a fully covered query node, follow the right child if the edge
  slopes down to the right. Otherwise follow the left child. A horizontal
  edge goes left to preserve the smallest index. Queries carry pending
  coefficients as they descend and never modify the tree.
* Both operations visit $O(\log N)$ boundary or fully covered nodes.
  Building bottom-up costs $O(N)$ because the sum over heights of
  $O(Nh/2^h)$ is linear.

See the [Library Checker reference solution](https://github.com/yosupo06/library-checker-problems/blob/master/data_structure/range_linear_add_range_min/sol/correct.cpp)
for the same bridge search.

## Methods

For an array of length $N$, the structure uses $O(N)$ space. All indices are
zero-based. Updates modify the object in place. Both minimum queries
require a nonempty interval.

| Method | Description | Time |
| --- | --- | --- |
| `explicit RangeLinearAddRangeMin(std::vector<T> values)` | Builds from the initial values. | $O(N)$ |
| `int size() const` | Returns the array length. | $O(1)$ |
| `bool empty() const` | Tests whether the array is empty. | $O(1)$ |
| `T get(int i) const` | Reads the current value. | $O(\log N)$ |
| `void set(int i, T value)` | Assigns the value at `i`. | $O(\log^2 N)$ |
| `void add(int l, int r, T a, T b)` | Adds `a*i + b` on `[l, r)`. Empty updates have no effect. | $O(\log^2 N)$ |
| `T min(int l, int r) const` | Returns the minimum on `[l, r)`. | $O(\log^2 N)$ |
| `int argmin(int l, int r) const` | Returns the smallest original index attaining that minimum. | $O(\log^2 N)$ |

## Example

<!-- verify-run -->
```cpp
#include "ds/range_query/range_linear_add_range_min.hpp"
#include <cassert>

int main() {
    m1une::ds::RangeLinearAddRangeMin<> seg({6, 5, 3, 5});
    seg.add(1, 4, -2, 1);  // Values become 6, 4, 0, 0.
    assert(seg.min(0, 4) == 0 && seg.argmin(1, 4) == 2);
    seg.set(2, 9);
    assert(seg.argmin(1, 4) == 3);
}
```
