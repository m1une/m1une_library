---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: algo/all.hpp
    title: Algorithms All
  - icon: ':warning:'
    path: algo/sequence/all.hpp
    title: Sequence Algorithms All
  - icon: ':heavy_check_mark:'
    path: algo/sequence/number_of_subsequences.hpp
    title: Number of Subsequences
  - icon: ':heavy_check_mark:'
    path: ds/range_query/static_range_count_distinct.hpp
    title: Static Range Count Distinct
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/algo/sequence/number_of_subsequences.test.cpp
    title: verify/algo/sequence/number_of_subsequences.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/range_query/static_range_count_distinct.test.cpp
    title: verify/ds/range_query/static_range_count_distinct.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/utilities/compressor.test.cpp
    title: verify/utilities/compressor.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/utilities/extra_utilities.test.cpp
    title: verify/utilities/extra_utilities.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"utilities/compressor.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <cassert>\n#include <functional>\n#include <initializer_list>\n#include\
    \ <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\n\
    namespace m1une {\nnamespace utilities {\n\ntemplate <typename T, class Compare\
    \ = std::less<T>>\nstruct Compressor {\n   private:\n    std::vector<T> _values;\n\
    \    [[no_unique_address]] Compare _compare;\n    bool _built = true;\n\n   public:\n\
    \    Compressor() = default;\n\n    explicit Compressor(Compare compare) : _compare(std::move(compare))\
    \ {}\n\n    explicit Compressor(std::vector<T> values, Compare compare = Compare{})\n\
    \        : _values(std::move(values)), _compare(std::move(compare)) {\n      \
    \  build();\n    }\n\n    Compressor(std::initializer_list<T> values, Compare\
    \ compare = Compare{})\n        : _values(values), _compare(std::move(compare))\
    \ {\n        build();\n    }\n\n    template <typename Iterator>\n    Compressor(Iterator\
    \ first, Iterator last, Compare compare = Compare{})\n        : _values(first,\
    \ last), _compare(std::move(compare)) {\n        build();\n    }\n\n    void reserve(int\
    \ n) {\n        assert(n >= 0);\n        _values.reserve(n);\n    }\n\n    void\
    \ add(const T& value) {\n        _values.push_back(value);\n        _built = false;\n\
    \    }\n\n    void build() {\n        std::sort(_values.begin(), _values.end(),\
    \ _compare);\n        auto equivalent = [this](const T& a, const T& b) {\n   \
    \         return !_compare(a, b) && !_compare(b, a);\n        };\n        _values.erase(std::unique(_values.begin(),\
    \ _values.end(), equivalent), _values.end());\n        _built = true;\n    }\n\
    \n    std::optional<int> get_if(const T& value) const {\n        const int i =\
    \ lower_bound(value);\n        if (i == size() || _compare(value, _values[i]))\
    \ return std::nullopt;\n        return i;\n    }\n\n    int get(const T& value)\
    \ const {\n        auto index = get_if(value);\n        if (!index) throw std::out_of_range(\"\
    value is not contained in Compressor\");\n        return *index;\n    }\n\n  \
    \  std::vector<int> compress(const std::vector<T>& values) const {\n        assert(_built);\n\
    \        std::vector<int> result;\n        result.reserve(values.size());\n  \
    \      for (const T& value : values) result.push_back(get(value));\n        return\
    \ result;\n    }\n\n    int lower_bound(const T& value) const {\n        assert(_built);\n\
    \        auto it = std::lower_bound(_values.begin(), _values.end(), value, _compare);\n\
    \        return static_cast<int>(it - _values.begin());\n    }\n\n    int upper_bound(const\
    \ T& value) const {\n        assert(_built);\n        auto it = std::upper_bound(_values.begin(),\
    \ _values.end(), value, _compare);\n        return static_cast<int>(it - _values.begin());\n\
    \    }\n\n    bool contains(const T& value) const {\n        return get_if(value).has_value();\n\
    \    }\n\n    typename std::vector<T>::const_reference operator[](int index) const\
    \ {\n        assert(_built);\n        return _values.at(index);\n    }\n\n   \
    \ const std::vector<T>& values() const {\n        assert(_built);\n        return\
    \ _values;\n    }\n\n    int size() const {\n        return static_cast<int>(_values.size());\n\
    \    }\n\n    bool empty() const {\n        return _values.empty();\n    }\n};\n\
    \n}  // namespace utilities\n}  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_COMPRESSOR_HPP\n#define M1UNE_COMPRESSOR_HPP 1\n\n#include\
    \ <algorithm>\n#include <cassert>\n#include <functional>\n#include <initializer_list>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace m1une {\nnamespace utilities {\n\ntemplate <typename T, class Compare\
    \ = std::less<T>>\nstruct Compressor {\n   private:\n    std::vector<T> _values;\n\
    \    [[no_unique_address]] Compare _compare;\n    bool _built = true;\n\n   public:\n\
    \    Compressor() = default;\n\n    explicit Compressor(Compare compare) : _compare(std::move(compare))\
    \ {}\n\n    explicit Compressor(std::vector<T> values, Compare compare = Compare{})\n\
    \        : _values(std::move(values)), _compare(std::move(compare)) {\n      \
    \  build();\n    }\n\n    Compressor(std::initializer_list<T> values, Compare\
    \ compare = Compare{})\n        : _values(values), _compare(std::move(compare))\
    \ {\n        build();\n    }\n\n    template <typename Iterator>\n    Compressor(Iterator\
    \ first, Iterator last, Compare compare = Compare{})\n        : _values(first,\
    \ last), _compare(std::move(compare)) {\n        build();\n    }\n\n    void reserve(int\
    \ n) {\n        assert(n >= 0);\n        _values.reserve(n);\n    }\n\n    void\
    \ add(const T& value) {\n        _values.push_back(value);\n        _built = false;\n\
    \    }\n\n    void build() {\n        std::sort(_values.begin(), _values.end(),\
    \ _compare);\n        auto equivalent = [this](const T& a, const T& b) {\n   \
    \         return !_compare(a, b) && !_compare(b, a);\n        };\n        _values.erase(std::unique(_values.begin(),\
    \ _values.end(), equivalent), _values.end());\n        _built = true;\n    }\n\
    \n    std::optional<int> get_if(const T& value) const {\n        const int i =\
    \ lower_bound(value);\n        if (i == size() || _compare(value, _values[i]))\
    \ return std::nullopt;\n        return i;\n    }\n\n    int get(const T& value)\
    \ const {\n        auto index = get_if(value);\n        if (!index) throw std::out_of_range(\"\
    value is not contained in Compressor\");\n        return *index;\n    }\n\n  \
    \  std::vector<int> compress(const std::vector<T>& values) const {\n        assert(_built);\n\
    \        std::vector<int> result;\n        result.reserve(values.size());\n  \
    \      for (const T& value : values) result.push_back(get(value));\n        return\
    \ result;\n    }\n\n    int lower_bound(const T& value) const {\n        assert(_built);\n\
    \        auto it = std::lower_bound(_values.begin(), _values.end(), value, _compare);\n\
    \        return static_cast<int>(it - _values.begin());\n    }\n\n    int upper_bound(const\
    \ T& value) const {\n        assert(_built);\n        auto it = std::upper_bound(_values.begin(),\
    \ _values.end(), value, _compare);\n        return static_cast<int>(it - _values.begin());\n\
    \    }\n\n    bool contains(const T& value) const {\n        return get_if(value).has_value();\n\
    \    }\n\n    typename std::vector<T>::const_reference operator[](int index) const\
    \ {\n        assert(_built);\n        return _values.at(index);\n    }\n\n   \
    \ const std::vector<T>& values() const {\n        assert(_built);\n        return\
    \ _values;\n    }\n\n    int size() const {\n        return static_cast<int>(_values.size());\n\
    \    }\n\n    bool empty() const {\n        return _values.empty();\n    }\n};\n\
    \n}  // namespace utilities\n}  // namespace m1une\n\n#endif  // M1UNE_COMPRESSOR_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: utilities/compressor.hpp
  requiredBy:
  - ds/range_query/static_range_count_distinct.hpp
  - algo/all.hpp
  - algo/sequence/number_of_subsequences.hpp
  - algo/sequence/all.hpp
  timestamp: '2026-12-22 21:39:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/range_query/static_range_count_distinct.test.cpp
  - verify/utilities/compressor.test.cpp
  - verify/utilities/extra_utilities.test.cpp
  - verify/algo/sequence/number_of_subsequences.test.cpp
documentation_of: utilities/compressor.hpp
layout: document
title: Compressor
---

## Overview

`Compressor<T, Compare = std::less<T>>` maps coordinates to zero-based ranks
in the order defined by `Compare`. The comparator must define a strict weak
ordering. Two values share a rank when neither compares before the other.
The compressor keeps one representative per rank. No equality operator is
required.

A constructor taking values builds immediately. After `add`, call `build()`
before looking up or restoring coordinates. Rebuilding can change every rank.
The number of stored values must fit in `int`.

## Methods

Let $N$ be the number of stored values and $M$ the length of a batch.
Bounds assume constant-time comparisons and element operations.

| Method | Description | Complexity |
| --- | --- | --- |
| `Compressor()` | Creates an empty compressor. | $O(1)$ |
| `explicit Compressor(Compare compare)` | Creates an empty compressor with the supplied ordering. | $O(1)$ |
| `explicit Compressor(std::vector<T> values, Compare compare = Compare{})` | Builds from a vector. | $O(N \log N)$ |
| `Compressor(std::initializer_list<T> values, Compare compare = Compare{})` | Builds from an initializer list. | $O(N \log N)$ |
| `template<class Iterator> Compressor(Iterator first, Iterator last, Compare compare = Compare{})` | Builds from `[first, last)`. | $O(N \log N)$ |
| `void reserve(int n)` | Reserves room for at least `n` elements. | $O(N)$ worst case |
| `void add(const T& value)` | Appends one coordinate and invalidates the rank mapping. | Amortized $O(1)$ |
| `void build()` | Sorts and merges equivalent coordinates. | $O(N \log N)$ |
| `int get(const T& value) const` | Returns the rank or throws `std::out_of_range` if absent. | $O(\log N)$ |
| `std::optional<int> get_if(const T& value) const` | Returns the rank or `std::nullopt` if absent. | $O(\log N)$ |
| `std::vector<int> compress(const std::vector<T>& values) const` | Applies `get` in input order. A missing value throws `std::out_of_range`. | $O(M \log(N+1))$ time and $O(M)$ output |
| `int lower_bound(const T& value) const` | Returns the first rank that does not precede `value`, or `size()`. | $O(\log N)$ |
| `int upper_bound(const T& value) const` | Returns the first rank strictly after `value`, or `size()`. | $O(\log N)$ |
| `bool contains(const T& value) const` | Tests membership under the comparator. | $O(\log N)$ |
| `typename std::vector<T>::const_reference operator[](int index) const` | Returns a representative. An invalid rank throws `std::out_of_range`. | $O(1)$ |
| `const std::vector<T>& values() const` | Returns the ordered representatives. | $O(1)$ |
| `int size() const` | Counts stored entries, including duplicates before rebuilding. | $O(1)$ |
| `bool empty() const` | Tests whether any entries are stored. | $O(1)$ |

## Example

<!-- verify-run -->
```cpp
#include "utilities/compressor.hpp"
#include <cassert>
#include <functional>
#include <vector>

int main() {
    std::vector<int> xs = {100, -5, 100, 7};
    m1une::utilities::Compressor<int, std::greater<int>> comp(xs);
    const std::vector<int> expected = {0, 2, 0, 1};
    assert(comp.compress(xs) == expected);
    assert(!comp.get_if(8));

    comp.add(8);
    comp.build();
    assert(comp.get(8) == 1 && comp[2] == 7);
}
```
