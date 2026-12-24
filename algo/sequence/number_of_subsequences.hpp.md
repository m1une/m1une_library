---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: utilities/compressor.hpp
    title: Compressor
  _extendedRequiredBy:
  - icon: ':warning:'
    path: algo/all.hpp
    title: Algorithms All
  - icon: ':warning:'
    path: algo/sequence/all.hpp
    title: Sequence Algorithms All
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/algo/sequence/number_of_subsequences.test.cpp
    title: verify/algo/sequence/number_of_subsequences.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"algo/sequence/number_of_subsequences.hpp\"\n\n\n\n#line\
    \ 1 \"utilities/compressor.hpp\"\n\n\n\n#include <algorithm>\n#include <cassert>\n\
    #include <functional>\n#include <initializer_list>\n#include <optional>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace m1une {\nnamespace\
    \ utilities {\n\ntemplate <typename T, class Compare = std::less<T>>\nstruct Compressor\
    \ {\n   private:\n    std::vector<T> _values;\n    [[no_unique_address]] Compare\
    \ _compare;\n    bool _built = true;\n\n   public:\n    Compressor() = default;\n\
    \n    explicit Compressor(Compare compare) : _compare(std::move(compare)) {}\n\
    \n    explicit Compressor(std::vector<T> values, Compare compare = Compare{})\n\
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
    \n}  // namespace utilities\n}  // namespace m1une\n\n\n#line 5 \"algo/sequence/number_of_subsequences.hpp\"\
    \n\n#line 7 \"algo/sequence/number_of_subsequences.hpp\"\n\nnamespace m1une {\n\
    namespace algo {\n\n// Returns the number of distinct nonempty subsequences.\n\
    template <class Mint, class T>\nMint number_of_distinct_subsequences(const std::vector<T>&\
    \ values) {\n    const utilities::Compressor<T> compressed(values);\n    std::vector<Mint>\
    \ previous_total(compressed.size(), Mint(0));\n    Mint total = 1;\n    for (const\
    \ T& value : values) {\n        int rank = compressed.lower_bound(value);\n  \
    \      Mint old_total = total;\n        total = total + total - previous_total[rank];\n\
    \        previous_total[rank] = old_total;\n    }\n    return total - Mint(1);\n\
    }\n\ntemplate <class Mint, class T>\nMint number_of_subsequences(const std::vector<T>&\
    \ values) {\n    return number_of_distinct_subsequences<Mint>(values);\n}\n\n\
    }  // namespace algo\n}  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_ALGO_SEQUENCE_NUMBER_OF_SUBSEQUENCES_HPP\n#define M1UNE_ALGO_SEQUENCE_NUMBER_OF_SUBSEQUENCES_HPP\
    \ 1\n\n#include \"../../utilities/compressor.hpp\"\n\n#include <vector>\n\nnamespace\
    \ m1une {\nnamespace algo {\n\n// Returns the number of distinct nonempty subsequences.\n\
    template <class Mint, class T>\nMint number_of_distinct_subsequences(const std::vector<T>&\
    \ values) {\n    const utilities::Compressor<T> compressed(values);\n    std::vector<Mint>\
    \ previous_total(compressed.size(), Mint(0));\n    Mint total = 1;\n    for (const\
    \ T& value : values) {\n        int rank = compressed.lower_bound(value);\n  \
    \      Mint old_total = total;\n        total = total + total - previous_total[rank];\n\
    \        previous_total[rank] = old_total;\n    }\n    return total - Mint(1);\n\
    }\n\ntemplate <class Mint, class T>\nMint number_of_subsequences(const std::vector<T>&\
    \ values) {\n    return number_of_distinct_subsequences<Mint>(values);\n}\n\n\
    }  // namespace algo\n}  // namespace m1une\n\n#endif  // M1UNE_ALGO_SEQUENCE_NUMBER_OF_SUBSEQUENCES_HPP\n"
  dependsOn:
  - utilities/compressor.hpp
  isVerificationFile: false
  path: algo/sequence/number_of_subsequences.hpp
  requiredBy:
  - algo/all.hpp
  - algo/sequence/all.hpp
  timestamp: '2026-12-24 23:54:53+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/algo/sequence/number_of_subsequences.test.cpp
documentation_of: algo/sequence/number_of_subsequences.hpp
layout: document
title: Number of Subsequences
---

## Overview

`number_of_distinct_subsequences` counts the distinct nonempty subsequences of
a sequence. Two subsequences are considered equal when their value sequences
are equal, even if they use different source indices.

For example, `[1, 1]` has two distinct nonempty subsequences: `[1]` and
`[1, 1]`.

The dynamic program maintains the number of distinct subsequences including
the empty sequence. Appending a value initially doubles that number. The
subsequences already created when the same value last appeared are subtracted
to remove duplicates.

## Requirements

`T` must support `<` as a strict weak ordering. `Mint` must be constructible
from integers and support addition and subtraction. It is normally a modular
integer type such as `m1une::math::ModInt<998244353>`.

## Interface

| Function | Complexity | Description |
| --- | --- | --- |
| `Mint number_of_distinct_subsequences<Mint>(const std::vector<T>& values)` | $O(N\log N)$ time and $O(N)$ memory | Counts distinct nonempty subsequences. |
| `Mint number_of_subsequences<Mint>(const std::vector<T>& values)` | $O(N\log N)$ time and $O(N)$ memory | Alias matching the Library Checker problem name. |

The empty input has zero nonempty subsequences. The input vector is not
modified.

## Example

```cpp
#include "algo/sequence/number_of_subsequences.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <vector>

int main() {
    using Mint = m1une::math::ModInt<998244353>;
    std::vector<int> values = {1, 2, 1};

    Mint answer = m1une::algo::number_of_subsequences<Mint>(values);
    std::cout << answer << "\n"; // 6
}
```
