---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/range_query/sqrt_blocks.hpp
    title: Custom Square-Root Blocks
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
    #include <vector>\n\n#line 1 \"ds/range_query/sqrt_blocks.hpp\"\n\n\n\n#include\
    \ <algorithm>\n#line 6 \"ds/range_query/sqrt_blocks.hpp\"\n#include <cmath>\n\
    #line 9 \"ds/range_query/sqrt_blocks.hpp\"\n\nnamespace m1une {\nnamespace ds\
    \ {\n\n// Square-root decomposition framework with user-defined per-block state.\n\
    template <class T, class Block>\nstruct SqrtBlocks {\n   private:\n    int _n;\n\
    \    int _block_size;\n    int _block_count;\n    std::vector<T> _values;\n  \
    \  std::vector<Block> _blocks;\n\n    void initialize_blocks(int requested_block_size)\
    \ {\n        if (requested_block_size > 0) {\n            _block_size = requested_block_size;\n\
    \        } else {\n            _block_size = std::max(\n                1,\n \
    \               int(std::ceil(std::sqrt(static_cast<long double>(_n))))\n    \
    \        );\n        }\n        _block_count = _n == 0 ? 0 : 1 + (_n - 1) / _block_size;\n\
    \        _blocks.resize(_block_count);\n        for (int block_index = 0; block_index\
    \ < _block_count; ++block_index) {\n            rebuild(block_index);\n      \
    \  }\n    }\n\n   public:\n    SqrtBlocks()\n        : _n(0), _block_size(1),\
    \ _block_count(0) {}\n\n    explicit SqrtBlocks(std::vector<T> values, int block_size\
    \ = -1)\n        : _n(int(values.size())),\n          _block_size(1),\n      \
    \    _block_count(0),\n          _values(std::move(values)) {\n        initialize_blocks(block_size);\n\
    \    }\n\n    int size() const {\n        return _n;\n    }\n\n    bool empty()\
    \ const {\n        return _n == 0;\n    }\n\n    int block_size() const {\n  \
    \      return _block_size;\n    }\n\n    int block_count() const {\n        return\
    \ _block_count;\n    }\n\n    int block_of(int index) const {\n        assert(0\
    \ <= index && index < _n);\n        return index / _block_size;\n    }\n\n   \
    \ std::pair<int, int> block_range(int block_index) const {\n        assert(0 <=\
    \ block_index && block_index < _block_count);\n        int left = block_index\
    \ * _block_size;\n        return {left, left + std::min(_n - left, _block_size)};\n\
    \    }\n\n    const std::vector<T>& values() const {\n        return _values;\n\
    \    }\n\n    const Block& block(int block_index) const {\n        assert(0 <=\
    \ block_index && block_index < _block_count);\n        return _blocks[block_index];\n\
    \    }\n\n    Block& block(int block_index) {\n        assert(0 <= block_index\
    \ && block_index < _block_count);\n        return _blocks[block_index];\n    }\n\
    \n    // Rebuilds the cached state from raw values. This does not push first.\n\
    \    void rebuild(int block_index) {\n        auto [left, right] = block_range(block_index);\n\
    \        _blocks[block_index].build(_values, left, right);\n    }\n\n    // Materializes\
    \ this block's optional lazy state into raw values.\n    void push(int block_index)\
    \ {\n        assert(0 <= block_index && block_index < _block_count);\n       \
    \ if constexpr (requires(\n            Block& current,\n            std::vector<T>&\
    \ values,\n            int left,\n            int right\n        ) {\n       \
    \     current.push(values, left, right);\n        }) {\n            auto [left,\
    \ right] = block_range(block_index);\n            _blocks[block_index].push(_values,\
    \ left, right);\n        }\n    }\n\n    T get(int index) const {\n        assert(0\
    \ <= index && index < _n);\n        const Block& current = _blocks[block_of(index)];\n\
    \        if constexpr (requires(\n            const Block& candidate,\n      \
    \      const T& raw,\n            int position\n        ) {\n            candidate.value(raw,\
    \ position);\n        }) {\n            return current.value(_values[index], index);\n\
    \        } else if constexpr (requires(const Block& candidate, const T& raw) {\n\
    \            candidate.value(raw);\n        }) {\n            return current.value(_values[index]);\n\
    \        } else {\n            return _values[index];\n        }\n    }\n\n  \
    \  T operator[](int index) const {\n        return get(index);\n    }\n\n    void\
    \ set(int index, T value) {\n        assert(0 <= index && index < _n);\n     \
    \   int block_index = block_of(index);\n        push(block_index);\n        _values[index]\
    \ = std::move(value);\n        rebuild(block_index);\n    }\n\n    template <class\
    \ F>\n    void apply_point(int index, F f) {\n        assert(0 <= index && index\
    \ < _n);\n        int block_index = block_of(index);\n        push(block_index);\n\
    \        f(_values[index]);\n        rebuild(block_index);\n    }\n\n    template\
    \ <class Full, class Partial>\n    void update_range(int left, int right, Full\
    \ full, Partial partial) {\n        assert(0 <= left && left <= right && right\
    \ <= _n);\n        while (left < right) {\n            int block_index = left\
    \ / _block_size;\n            auto [block_left, block_right] = block_range(block_index);\n\
    \            int segment_right = std::min(right, block_right);\n            if\
    \ (left == block_left && segment_right == block_right) {\n                full(block_index,\
    \ _blocks[block_index]);\n            } else {\n                push(block_index);\n\
    \                partial(\n                    left,\n                    segment_right,\n\
    \                    block_index,\n                    _values,\n            \
    \        _blocks[block_index]\n                );\n                rebuild(block_index);\n\
    \            }\n            left = segment_right;\n        }\n    }\n\n    template\
    \ <class Full, class Partial>\n    void query_range(int left, int right, Full\
    \ full, Partial partial) const {\n        assert(0 <= left && left <= right &&\
    \ right <= _n);\n        while (left < right) {\n            int block_index =\
    \ left / _block_size;\n            auto [block_left, block_right] = block_range(block_index);\n\
    \            int segment_right = std::min(right, block_right);\n            if\
    \ (left == block_left && segment_right == block_right) {\n                full(block_index,\
    \ _blocks[block_index]);\n            } else {\n                partial(left,\
    \ segment_right, block_index, _blocks[block_index]);\n            }\n        \
    \    left = segment_right;\n        }\n    }\n};\n\n}  // namespace ds\n}  //\
    \ namespace m1une\n\n\n#line 11 \"ds/range_query/range_linear_add_range_min.hpp\"\
    \n\nnamespace m1une::ds {\n\ntemplate <std::signed_integral T = long long>\nclass\
    \ RangeLinearAddRangeMin {\n    static_assert(sizeof(T) <= 8);\n    using Wide\
    \ = __int128_t;\n\n    static T narrow(Wide x) {\n        assert(std::numeric_limits<T>::lowest()\
    \ <= x && x <= std::numeric_limits<T>::max());\n        return T(x);\n    }\n\n\
    \    struct Block {\n        Wide slope = 0, intercept = 0;\n        std::vector<int>\
    \ hull;\n\n        T value(T raw, int i) const {\n            return narrow(raw\
    \ + slope * i + intercept);\n        }\n\n        void push(std::vector<T>& a,\
    \ int l, int r) {\n            if (slope == 0 && intercept == 0) return;\n   \
    \         for (int i = l; i < r; ++i) a[i] = value(a[i], i);\n            slope\
    \ = intercept = 0;\n        }\n\n        // A full-block linear addition preserves\
    \ the lower hull of (i, a[i]).\n        void build(const std::vector<T>& a, int\
    \ l, int r) {\n            hull.clear();\n            hull.reserve(r - l);\n \
    \           for (int i = l; i < r; ++i) {\n                while (hull.size()\
    \ >= 2) {\n                    const int p = hull[hull.size() - 2], q = hull.back();\n\
    \                    if ((Wide(a[q]) - a[p]) * (i - q) < (Wide(a[i]) - a[q]) *\
    \ (q - p)) break;\n                    hull.pop_back();\n                }\n \
    \               hull.push_back(i);\n            }\n        }\n\n        int argmin(const\
    \ std::vector<T>& a) const {\n            int lo = 0, hi = int(hull.size()) -\
    \ 1;\n            while (lo < hi) {\n                const int mid = lo + (hi\
    \ - lo) / 2;\n                const int p = hull[mid], q = hull[mid + 1];\n  \
    \              // Find the first nonnegative difference to break ties to the left.\n\
    \                if (Wide(a[q]) - a[p] + slope * (q - p) < 0) lo = mid + 1;\n\
    \                else hi = mid;\n            }\n            return hull[lo];\n\
    \        }\n    };\n\n    SqrtBlocks<T, Block> _blocks;\n\n    std::pair<T, int>\
    \ minimum(int l, int r) const {\n        assert(0 <= l && l < r && r <= size());\n\
    \        const auto& a = _blocks.values();\n        std::pair<T, int> best = {std::numeric_limits<T>::max(),\
    \ l};\n        auto consider = [&](int i, const Block& block) {\n            const\
    \ T x = block.value(a[i], i);\n            if (x < best.first) best = {x, i};\n\
    \        };\n        _blocks.query_range(l, r, [&](int, const Block& block) {\n\
    \            consider(block.argmin(a), block);\n        }, [&](int left, int right,\
    \ int, const Block& block) {\n            for (int i = left; i < right; ++i) consider(i,\
    \ block);\n        });\n        return best;\n    }\n\n   public:\n    explicit\
    \ RangeLinearAddRangeMin(std::vector<T> values, int block_size = -1) {\n     \
    \   assert(values.size() <= std::numeric_limits<int>::max());\n        _blocks\
    \ = SqrtBlocks<T, Block>(std::move(values), block_size);\n    }\n\n    int size()\
    \ const { return _blocks.size(); }\n    bool empty() const { return _blocks.empty();\
    \ }\n    T get(int i) const { return _blocks.get(i); }\n    void set(int i, T\
    \ value) { _blocks.set(i, value); }\n\n    // Add a*i + b using the original,\
    \ zero-based index.\n    void add(int l, int r, T a, T b) {\n        _blocks.update_range(l,\
    \ r, [&](int, Block& block) {\n            block.slope += a;\n            block.intercept\
    \ += b;\n        }, [&](int left, int right, int, std::vector<T>& values, Block&)\
    \ {\n            for (int i = left; i < right; ++i) values[i] = narrow(values[i]\
    \ + Wide(a) * i + b);\n        });\n    }\n\n    T min(int l, int r) const { return\
    \ minimum(l, r).first; }\n    int argmin(int l, int r) const { return minimum(l,\
    \ r).second; }\n};\n\n}  // namespace m1une::ds\n\n\n"
  code: "#ifndef M1UNE_DS_RANGE_LINEAR_ADD_RANGE_MIN_HPP\n#define M1UNE_DS_RANGE_LINEAR_ADD_RANGE_MIN_HPP\
    \ 1\n\n#include <cassert>\n#include <concepts>\n#include <limits>\n#include <utility>\n\
    #include <vector>\n\n#include \"sqrt_blocks.hpp\"\n\nnamespace m1une::ds {\n\n\
    template <std::signed_integral T = long long>\nclass RangeLinearAddRangeMin {\n\
    \    static_assert(sizeof(T) <= 8);\n    using Wide = __int128_t;\n\n    static\
    \ T narrow(Wide x) {\n        assert(std::numeric_limits<T>::lowest() <= x &&\
    \ x <= std::numeric_limits<T>::max());\n        return T(x);\n    }\n\n    struct\
    \ Block {\n        Wide slope = 0, intercept = 0;\n        std::vector<int> hull;\n\
    \n        T value(T raw, int i) const {\n            return narrow(raw + slope\
    \ * i + intercept);\n        }\n\n        void push(std::vector<T>& a, int l,\
    \ int r) {\n            if (slope == 0 && intercept == 0) return;\n          \
    \  for (int i = l; i < r; ++i) a[i] = value(a[i], i);\n            slope = intercept\
    \ = 0;\n        }\n\n        // A full-block linear addition preserves the lower\
    \ hull of (i, a[i]).\n        void build(const std::vector<T>& a, int l, int r)\
    \ {\n            hull.clear();\n            hull.reserve(r - l);\n           \
    \ for (int i = l; i < r; ++i) {\n                while (hull.size() >= 2) {\n\
    \                    const int p = hull[hull.size() - 2], q = hull.back();\n \
    \                   if ((Wide(a[q]) - a[p]) * (i - q) < (Wide(a[i]) - a[q]) *\
    \ (q - p)) break;\n                    hull.pop_back();\n                }\n \
    \               hull.push_back(i);\n            }\n        }\n\n        int argmin(const\
    \ std::vector<T>& a) const {\n            int lo = 0, hi = int(hull.size()) -\
    \ 1;\n            while (lo < hi) {\n                const int mid = lo + (hi\
    \ - lo) / 2;\n                const int p = hull[mid], q = hull[mid + 1];\n  \
    \              // Find the first nonnegative difference to break ties to the left.\n\
    \                if (Wide(a[q]) - a[p] + slope * (q - p) < 0) lo = mid + 1;\n\
    \                else hi = mid;\n            }\n            return hull[lo];\n\
    \        }\n    };\n\n    SqrtBlocks<T, Block> _blocks;\n\n    std::pair<T, int>\
    \ minimum(int l, int r) const {\n        assert(0 <= l && l < r && r <= size());\n\
    \        const auto& a = _blocks.values();\n        std::pair<T, int> best = {std::numeric_limits<T>::max(),\
    \ l};\n        auto consider = [&](int i, const Block& block) {\n            const\
    \ T x = block.value(a[i], i);\n            if (x < best.first) best = {x, i};\n\
    \        };\n        _blocks.query_range(l, r, [&](int, const Block& block) {\n\
    \            consider(block.argmin(a), block);\n        }, [&](int left, int right,\
    \ int, const Block& block) {\n            for (int i = left; i < right; ++i) consider(i,\
    \ block);\n        });\n        return best;\n    }\n\n   public:\n    explicit\
    \ RangeLinearAddRangeMin(std::vector<T> values, int block_size = -1) {\n     \
    \   assert(values.size() <= std::numeric_limits<int>::max());\n        _blocks\
    \ = SqrtBlocks<T, Block>(std::move(values), block_size);\n    }\n\n    int size()\
    \ const { return _blocks.size(); }\n    bool empty() const { return _blocks.empty();\
    \ }\n    T get(int i) const { return _blocks.get(i); }\n    void set(int i, T\
    \ value) { _blocks.set(i, value); }\n\n    // Add a*i + b using the original,\
    \ zero-based index.\n    void add(int l, int r, T a, T b) {\n        _blocks.update_range(l,\
    \ r, [&](int, Block& block) {\n            block.slope += a;\n            block.intercept\
    \ += b;\n        }, [&](int left, int right, int, std::vector<T>& values, Block&)\
    \ {\n            for (int i = left; i < right; ++i) values[i] = narrow(values[i]\
    \ + Wide(a) * i + b);\n        });\n    }\n\n    T min(int l, int r) const { return\
    \ minimum(l, r).first; }\n    int argmin(int l, int r) const { return minimum(l,\
    \ r).second; }\n};\n\n}  // namespace m1une::ds\n\n#endif  // M1UNE_DS_RANGE_LINEAR_ADD_RANGE_MIN_HPP\n"
  dependsOn:
  - ds/range_query/sqrt_blocks.hpp
  isVerificationFile: false
  path: ds/range_query/range_linear_add_range_min.hpp
  requiredBy: []
  timestamp: '2026-12-24 01:33:37+09:00'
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
intercept if it fits.

## Requirements and representation

`T` is a signed integer type of up to 64 bits, defaulting to `long long`.
The array length must fit in `int`. Every resulting element must fit in
`T` after each update. The implementation uses signed 128-bit arithmetic
for lazy coefficients, evaluation and slope comparisons. Intermediate
expressions must fit that type.

Each [square-root block](https://m1une.github.io/m1une_library/ds/range_query/sqrt_blocks.hpp)
keeps the lower convex hull of points `(i, value[i])`. Adding a line to
the entire block preserves the hull and changes only two coefficients.
A binary search along this hull finds the leftmost minimum. Partial
updates materialize and rebuild only the affected boundary blocks.

## Methods

Let $B$ be the block size, defaulting to $\lceil\sqrt N\rceil$ for
nonempty input. The structure uses $O(N)$ space. All indices are zero-based.
Updates modify the object in place. Both queries require a nonempty interval.

| Method | Description | Time |
| --- | --- | --- |
| `explicit RangeLinearAddRangeMin(std::vector<T> values, int block_size = -1)` | Builds from the initial values. A nonpositive block size selects the default. | $O(N)$ |
| `int size() const` | Returns the array length. | $O(1)$ |
| `bool empty() const` | Tests whether the array is empty. | $O(1)$ |
| `T get(int i) const` | Reads the current value. | $O(1)$ |
| `void set(int i, T value)` | Assigns the value at `i`. | $O(B)$ |
| `void add(int l, int r, T a, T b)` | Adds `a*i + b` on `[l, r)`. Empty updates have no effect. | $O(B+N/B)$ |
| `T min(int l, int r) const` | Returns the minimum on `[l, r)`. | $O(B+(N/B)\log(B+1))$ |
| `int argmin(int l, int r) const` | Returns the smallest original index attaining that minimum. | $O(B+(N/B)\log(B+1))$ |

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
