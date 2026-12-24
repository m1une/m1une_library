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
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/algo/sequence/sequence_algorithms.test.cpp
    title: verify/algo/sequence/sequence_algorithms.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"algo/sequence/run_length_encoding.hpp\"\n\n\n\n#include\
    \ <cassert>\n#include <iterator>\n#include <limits>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace m1une {\nnamespace algo {\n\ntemplate <typename Container>\n\
    auto run_length_encoding(const Container& values) {\n    using T = typename Container::value_type;\n\
    \    std::vector<std::pair<T, long long>> result;\n\n    auto it = std::begin(values);\n\
    \    auto last = std::end(values);\n    if (it == last) {\n        return result;\n\
    \    }\n\n    T current = *it;\n    long long count = 0;\n    for (; it != last;\
    \ ++it) {\n        if (*it == current) {\n            ++count;\n        } else\
    \ {\n            result.emplace_back(current, count);\n            current = *it;\n\
    \            count = 1;\n        }\n    }\n    result.emplace_back(current, count);\n\
    \    return result;\n}\n\n// Index the original positions only when random access\
    \ to runs is needed.\nclass RunLengthIndex {\n    std::vector<int> _id;\n    std::vector<int>\
    \ _start;\n\n   public:\n    template <class Sequence>\n    explicit RunLengthIndex(const\
    \ Sequence& values) {\n        assert(values.size() <= std::numeric_limits<int>::max());\n\
    \        _id.resize(values.size());\n        for (int i = 0; i < size(); ++i)\
    \ {\n            if (i == 0 || !(values[i] == values[i - 1])) _start.push_back(i);\n\
    \            _id[i] = int(_start.size()) - 1;\n        }\n        _start.push_back(size());\n\
    \    }\n\n    int size() const { return int(_id.size()); }\n    int run_count()\
    \ const { return int(_start.size() - 1); }\n\n    int run_id(int i) const {\n\
    \        assert(0 <= i && i < size());\n        return _id[i];\n    }\n\n    int\
    \ run_start(int i) const { return _start[run_id(i)]; }\n    int run_end(int i)\
    \ const { return _start[run_id(i) + 1]; }\n\n    std::pair<int, int> range(int\
    \ id) const {\n        assert(0 <= id && id < run_count());\n        return {_start[id],\
    \ _start[id + 1]};\n    }\n};\n\n}  // namespace algo\n}  // namespace m1une\n\
    \n\n"
  code: "#ifndef M1UNE_ALGO_SEQUENCE_RUN_LENGTH_ENCODING_HPP\n#define M1UNE_ALGO_SEQUENCE_RUN_LENGTH_ENCODING_HPP\
    \ 1\n\n#include <cassert>\n#include <iterator>\n#include <limits>\n#include <utility>\n\
    #include <vector>\n\nnamespace m1une {\nnamespace algo {\n\ntemplate <typename\
    \ Container>\nauto run_length_encoding(const Container& values) {\n    using T\
    \ = typename Container::value_type;\n    std::vector<std::pair<T, long long>>\
    \ result;\n\n    auto it = std::begin(values);\n    auto last = std::end(values);\n\
    \    if (it == last) {\n        return result;\n    }\n\n    T current = *it;\n\
    \    long long count = 0;\n    for (; it != last; ++it) {\n        if (*it ==\
    \ current) {\n            ++count;\n        } else {\n            result.emplace_back(current,\
    \ count);\n            current = *it;\n            count = 1;\n        }\n   \
    \ }\n    result.emplace_back(current, count);\n    return result;\n}\n\n// Index\
    \ the original positions only when random access to runs is needed.\nclass RunLengthIndex\
    \ {\n    std::vector<int> _id;\n    std::vector<int> _start;\n\n   public:\n \
    \   template <class Sequence>\n    explicit RunLengthIndex(const Sequence& values)\
    \ {\n        assert(values.size() <= std::numeric_limits<int>::max());\n     \
    \   _id.resize(values.size());\n        for (int i = 0; i < size(); ++i) {\n \
    \           if (i == 0 || !(values[i] == values[i - 1])) _start.push_back(i);\n\
    \            _id[i] = int(_start.size()) - 1;\n        }\n        _start.push_back(size());\n\
    \    }\n\n    int size() const { return int(_id.size()); }\n    int run_count()\
    \ const { return int(_start.size() - 1); }\n\n    int run_id(int i) const {\n\
    \        assert(0 <= i && i < size());\n        return _id[i];\n    }\n\n    int\
    \ run_start(int i) const { return _start[run_id(i)]; }\n    int run_end(int i)\
    \ const { return _start[run_id(i) + 1]; }\n\n    std::pair<int, int> range(int\
    \ id) const {\n        assert(0 <= id && id < run_count());\n        return {_start[id],\
    \ _start[id + 1]};\n    }\n};\n\n}  // namespace algo\n}  // namespace m1une\n\
    \n#endif  // M1UNE_ALGO_SEQUENCE_RUN_LENGTH_ENCODING_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: algo/sequence/run_length_encoding.hpp
  requiredBy:
  - algo/all.hpp
  - algo/sequence/all.hpp
  timestamp: '2026-12-24 15:15:53+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/algo/sequence/sequence_algorithms.test.cpp
documentation_of: algo/sequence/run_length_encoding.hpp
layout: document
title: Run Length Encoding
---

## Overview

`m1une::algo::run_length_encoding` compresses consecutive equal values into
`(value, count)` pairs. It reads an iterable container and stores only the
$R$ output runs. Use `m1une::algo::RunLengthIndex` when given a position
in the original sequence and asked where its run starts or ends.

The index needs `size()`, indexed access, equality comparison and a length
that fits in `int`. It owns $O(N+R)$ integers and keeps no copy of the
input values. An empty sequence has zero runs.

## Functions

| Function | Description | Complexity |
| --- | --- | --- |
| `template <typename Container> auto run_length_encoding(const Container& values)` | Returns `std::vector<std::pair<T, long long>>` for consecutive runs, where `T` is the container's value type. | $O(N)$ |
| `template <class Sequence> explicit RunLengthIndex(const Sequence& values)` | Builds the index. | $O(N)$ |
| `int size() const` | Original length. | $O(1)$ |
| `int run_count() const` | Number of runs. | $O(1)$ |
| `int run_id(int i) const` | Zero-based run ID containing position `i`. | $O(1)$ |
| `int run_start(int i) const` | First position of the run containing `i`. | $O(1)$ |
| `int run_end(int i) const` | Exclusive end of the run containing `i`. | $O(1)$ |
| `std::pair<int, int> range(int id) const` | Original half-open interval for run number `id`. | $O(1)$ |

## Example

<!-- verify-run -->
```cpp
#include "algo/sequence/run_length_encoding.hpp"
#include <cassert>
#include <string>

int main() {
    std::string s = "aaabbc";
    auto runs = m1une::algo::run_length_encoding(s);
    // ('a', 3), ('b', 2), ('c', 1)
    m1une::algo::RunLengthIndex index(s);
    assert(index.run_end(1) == 3);
    assert(index.run_start(4) == 3);
    assert(runs[index.run_id(4)].first == 'b');
}
```
