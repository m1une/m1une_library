---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/ds/range_query/static_range_mode_query.test.cpp
    title: verify/ds/range_query/static_range_mode_query.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"ds/range_query/static_range_mode_query.hpp\"\n\n\n\n#include\
    \ <algorithm>\n#include <cassert>\n#include <cmath>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace m1une {\nnamespace ds {\n\n// Static range modes with\
    \ O(N sqrt N) preprocessing and O(sqrt N) queries.\ntemplate <class T>\nstruct\
    \ StaticRangeModeQuery {\n    using result_type = std::pair<T, int>;\n\n   private:\n\
    \    int _n;\n    int _block_size;\n    int _block_count;\n    std::vector<T>\
    \ _values;\n    std::vector<int> _rank;\n    // Positions are grouped by rank\
    \ and sorted within each group.\n    // _slot[i] is the index of i in the flat\
    \ array _position.\n    std::vector<int> _offset, _position, _slot;\n    std::vector<std::vector<int>>\
    \ _mode;\n    std::vector<std::vector<int>> _mode_frequency;\n\n    int block_start(int\
    \ block) const {\n        return block == _block_count ? _n : block * _block_size;\n\
    \    }\n\n    void build_positions() {\n        _offset.assign(_values.size()\
    \ + 1, 0);\n        for (int value : _rank) ++_offset[value + 1];\n        for\
    \ (int v = 0; v < int(_values.size()); ++v) _offset[v + 1] += _offset[v];\n\n\
    \        std::vector<int> next = _offset;\n        _position.resize(_n);\n   \
    \     _slot.resize(_n);\n        for (int i = 0; i < _n; ++i) {\n            _slot[i]\
    \ = next[_rank[i]]++;\n            _position[_slot[i]] = i;\n        }\n    }\n\
    \n    void build_block_modes() {\n        int value_count = int(_values.size());\n\
    \        _mode.assign(\n            _block_count,\n            std::vector<int>(_block_count\
    \ + 1, -1)\n        );\n        _mode_frequency.assign(\n            _block_count,\n\
    \            std::vector<int>(_block_count + 1, 0)\n        );\n\n        std::vector<int>\
    \ frequency(value_count, 0);\n        for (int first = 0; first < _block_count;\
    \ first++) {\n            std::fill(frequency.begin(), frequency.end(), 0);\n\
    \            int best = -1;\n            int best_frequency = 0;\n           \
    \ for (int last = first; last < _block_count; last++) {\n                for (\n\
    \                    int i = block_start(last);\n                    i < block_start(last\
    \ + 1);\n                    i++\n                ) {\n                    int\
    \ value = _rank[i];\n                    frequency[value]++;\n               \
    \     if (frequency[value] > best_frequency) {\n                        best =\
    \ value;\n                        best_frequency = frequency[value];\n       \
    \             }\n                }\n                _mode[first][last + 1] = best;\n\
    \                _mode_frequency[first][last + 1] = best_frequency;\n        \
    \    }\n        }\n    }\n\n   public:\n    StaticRangeModeQuery()\n        :\
    \ _n(0),\n          _block_size(1),\n          _block_count(0) {}\n\n    explicit\
    \ StaticRangeModeQuery(const std::vector<T>& values)\n        : _n(int(values.size())),\n\
    \          _block_size(1),\n          _block_count(0),\n          _values(values)\
    \ {\n        if (_n == 0) return;\n\n        _block_size = std::max(\n       \
    \     1,\n            int(std::sqrt(static_cast<long double>(_n)))\n        );\n\
    \        while (1LL * _block_size * _block_size < _n) _block_size++;\n       \
    \ _block_count = 1 + (_n - 1) / _block_size;\n\n        std::sort(_values.begin(),\
    \ _values.end());\n        _values.erase(\n            std::unique(_values.begin(),\
    \ _values.end()),\n            _values.end()\n        );\n        _rank.resize(_n);\n\
    \        for (int i = 0; i < _n; i++) {\n            _rank[i] = int(\n       \
    \         std::lower_bound(_values.begin(), _values.end(), values[i])\n      \
    \          - _values.begin()\n            );\n        }\n\n        build_positions();\n\
    \        build_block_modes();\n    }\n\n    int size() const {\n        return\
    \ _n;\n    }\n\n    bool empty() const {\n        return _n == 0;\n    }\n\n \
    \   int block_size() const {\n        return _block_size;\n    }\n\n    // Returns\
    \ {a mode, its frequency} for the nonempty range [left, right).\n    result_type\
    \ query(int left, int right) const {\n        assert(0 <= left && left < right\
    \ && right <= _n);\n\n        int first_full = left / _block_size + (left % _block_size\
    \ != 0);\n        int last_full = right / _block_size;\n        int left_end =\
    \ std::min(right, block_start(first_full));\n        int right_start = std::max(left_end,\
    \ block_start(last_full));\n\n        int answer = -1;\n        int answer_frequency\
    \ = 0;\n        if (first_full < last_full) {\n            answer = _mode[first_full][last_full];\n\
    \            answer_frequency = _mode_frequency[first_full][last_full];\n    \
    \    }\n\n        // Any improvement must have its first occurrence in the left\
    \ fringe\n        // or its last in the right fringe. Each successful step increases\
    \ the\n        // global best, at most once per element outside the complete blocks.\n\
    \        for (int i = left; i < left_end; ++i) {\n            const int v = _rank[i],\
    \ slot = _slot[i];\n            while (answer_frequency < _offset[v + 1] - slot\
    \ &&\n                   _position[slot + answer_frequency] < right) {\n     \
    \           answer = v;\n                ++answer_frequency;\n            }\n\
    \        }\n        for (int i = right_start; i < right; ++i) {\n            const\
    \ int v = _rank[i], slot = _slot[i];\n            while (answer_frequency <= slot\
    \ - _offset[v] &&\n                   _position[slot - answer_frequency] >= left)\
    \ {\n                answer = v;\n                ++answer_frequency;\n      \
    \      }\n        }\n        assert(answer != -1);\n        return {_values[answer],\
    \ answer_frequency};\n    }\n\n    result_type mode(int left, int right) const\
    \ {\n        return query(left, right);\n    }\n};\n\n}  // namespace ds\n}  //\
    \ namespace m1une\n\n\n"
  code: "#ifndef M1UNE_DS_RANGE_QUERY_STATIC_RANGE_MODE_QUERY_HPP\n#define M1UNE_DS_RANGE_QUERY_STATIC_RANGE_MODE_QUERY_HPP\
    \ 1\n\n#include <algorithm>\n#include <cassert>\n#include <cmath>\n#include <utility>\n\
    #include <vector>\n\nnamespace m1une {\nnamespace ds {\n\n// Static range modes\
    \ with O(N sqrt N) preprocessing and O(sqrt N) queries.\ntemplate <class T>\n\
    struct StaticRangeModeQuery {\n    using result_type = std::pair<T, int>;\n\n\
    \   private:\n    int _n;\n    int _block_size;\n    int _block_count;\n    std::vector<T>\
    \ _values;\n    std::vector<int> _rank;\n    // Positions are grouped by rank\
    \ and sorted within each group.\n    // _slot[i] is the index of i in the flat\
    \ array _position.\n    std::vector<int> _offset, _position, _slot;\n    std::vector<std::vector<int>>\
    \ _mode;\n    std::vector<std::vector<int>> _mode_frequency;\n\n    int block_start(int\
    \ block) const {\n        return block == _block_count ? _n : block * _block_size;\n\
    \    }\n\n    void build_positions() {\n        _offset.assign(_values.size()\
    \ + 1, 0);\n        for (int value : _rank) ++_offset[value + 1];\n        for\
    \ (int v = 0; v < int(_values.size()); ++v) _offset[v + 1] += _offset[v];\n\n\
    \        std::vector<int> next = _offset;\n        _position.resize(_n);\n   \
    \     _slot.resize(_n);\n        for (int i = 0; i < _n; ++i) {\n            _slot[i]\
    \ = next[_rank[i]]++;\n            _position[_slot[i]] = i;\n        }\n    }\n\
    \n    void build_block_modes() {\n        int value_count = int(_values.size());\n\
    \        _mode.assign(\n            _block_count,\n            std::vector<int>(_block_count\
    \ + 1, -1)\n        );\n        _mode_frequency.assign(\n            _block_count,\n\
    \            std::vector<int>(_block_count + 1, 0)\n        );\n\n        std::vector<int>\
    \ frequency(value_count, 0);\n        for (int first = 0; first < _block_count;\
    \ first++) {\n            std::fill(frequency.begin(), frequency.end(), 0);\n\
    \            int best = -1;\n            int best_frequency = 0;\n           \
    \ for (int last = first; last < _block_count; last++) {\n                for (\n\
    \                    int i = block_start(last);\n                    i < block_start(last\
    \ + 1);\n                    i++\n                ) {\n                    int\
    \ value = _rank[i];\n                    frequency[value]++;\n               \
    \     if (frequency[value] > best_frequency) {\n                        best =\
    \ value;\n                        best_frequency = frequency[value];\n       \
    \             }\n                }\n                _mode[first][last + 1] = best;\n\
    \                _mode_frequency[first][last + 1] = best_frequency;\n        \
    \    }\n        }\n    }\n\n   public:\n    StaticRangeModeQuery()\n        :\
    \ _n(0),\n          _block_size(1),\n          _block_count(0) {}\n\n    explicit\
    \ StaticRangeModeQuery(const std::vector<T>& values)\n        : _n(int(values.size())),\n\
    \          _block_size(1),\n          _block_count(0),\n          _values(values)\
    \ {\n        if (_n == 0) return;\n\n        _block_size = std::max(\n       \
    \     1,\n            int(std::sqrt(static_cast<long double>(_n)))\n        );\n\
    \        while (1LL * _block_size * _block_size < _n) _block_size++;\n       \
    \ _block_count = 1 + (_n - 1) / _block_size;\n\n        std::sort(_values.begin(),\
    \ _values.end());\n        _values.erase(\n            std::unique(_values.begin(),\
    \ _values.end()),\n            _values.end()\n        );\n        _rank.resize(_n);\n\
    \        for (int i = 0; i < _n; i++) {\n            _rank[i] = int(\n       \
    \         std::lower_bound(_values.begin(), _values.end(), values[i])\n      \
    \          - _values.begin()\n            );\n        }\n\n        build_positions();\n\
    \        build_block_modes();\n    }\n\n    int size() const {\n        return\
    \ _n;\n    }\n\n    bool empty() const {\n        return _n == 0;\n    }\n\n \
    \   int block_size() const {\n        return _block_size;\n    }\n\n    // Returns\
    \ {a mode, its frequency} for the nonempty range [left, right).\n    result_type\
    \ query(int left, int right) const {\n        assert(0 <= left && left < right\
    \ && right <= _n);\n\n        int first_full = left / _block_size + (left % _block_size\
    \ != 0);\n        int last_full = right / _block_size;\n        int left_end =\
    \ std::min(right, block_start(first_full));\n        int right_start = std::max(left_end,\
    \ block_start(last_full));\n\n        int answer = -1;\n        int answer_frequency\
    \ = 0;\n        if (first_full < last_full) {\n            answer = _mode[first_full][last_full];\n\
    \            answer_frequency = _mode_frequency[first_full][last_full];\n    \
    \    }\n\n        // Any improvement must have its first occurrence in the left\
    \ fringe\n        // or its last in the right fringe. Each successful step increases\
    \ the\n        // global best, at most once per element outside the complete blocks.\n\
    \        for (int i = left; i < left_end; ++i) {\n            const int v = _rank[i],\
    \ slot = _slot[i];\n            while (answer_frequency < _offset[v + 1] - slot\
    \ &&\n                   _position[slot + answer_frequency] < right) {\n     \
    \           answer = v;\n                ++answer_frequency;\n            }\n\
    \        }\n        for (int i = right_start; i < right; ++i) {\n            const\
    \ int v = _rank[i], slot = _slot[i];\n            while (answer_frequency <= slot\
    \ - _offset[v] &&\n                   _position[slot - answer_frequency] >= left)\
    \ {\n                answer = v;\n                ++answer_frequency;\n      \
    \      }\n        }\n        assert(answer != -1);\n        return {_values[answer],\
    \ answer_frequency};\n    }\n\n    result_type mode(int left, int right) const\
    \ {\n        return query(left, right);\n    }\n};\n\n}  // namespace ds\n}  //\
    \ namespace m1une\n\n#endif  // M1UNE_DS_RANGE_QUERY_STATIC_RANGE_MODE_QUERY_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: ds/range_query/static_range_mode_query.hpp
  requiredBy: []
  timestamp: '2026-12-20 20:52:56+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/range_query/static_range_mode_query.test.cpp
documentation_of: ds/range_query/static_range_mode_query.hpp
layout: document
title: Static Range Mode Query
---

## Overview

`StaticRangeModeQuery<T>` preprocesses a static array and finds a mode of any
nonempty subarray `[left, right)`. A query returns the mode and its frequency.
If several values have maximum frequency, any one of them may be returned.

The array is divided into blocks of size $\lceil\sqrt N\rceil$. The structure
stores a mode and its frequency for every range of complete blocks. It also
stores the sorted positions of each distinct value.

A query starts with the best frequency $f$ in the complete blocks. Any
value that improves it must occur in a partial block at either end. For
each position in the left partial block, check whether the occurrence $f$
steps ahead is still in the query. Do the symmetric check backwards on the
right. Each successful check increases $f$, so there are at most as many
increases as there are positions in the two partial blocks.

## Requirements

`T` must support `<` and equality consistently. The values are coordinate
compressed during construction. The input array is not modified.

## Complexity

| Operation | Time | Memory |
| --- | --- | --- |
| Construction | $O(N\sqrt N)$ | $O(N)$ |
| Query | $O(\sqrt N)$ | $O(1)$ extra space |

## Methods

| Method | Complexity | Description |
| --- | --- | --- |
| `StaticRangeModeQuery()` | $O(1)$ | Constructs an empty structure. |
| `explicit StaticRangeModeQuery(const std::vector<T>& values)` | $O(N\sqrt N)$ | Builds the static structure. |
| `result_type query(int left, int right) const` | $O(\sqrt N)$ | Returns `{mode, frequency}` for nonempty `[left, right)`. |
| `result_type mode(int left, int right) const` | $O(\sqrt N)$ | Alias of `query`. |
| `int size() const` | $O(1)$ | Returns the array size. |
| `bool empty() const` | $O(1)$ | Returns whether the array is empty. |
| `int block_size() const` | $O(1)$ | Returns the selected block size. |

`result_type` is `std::pair<T, int>`. Both query methods are read-only and
allocate no workspace.

## Example

```cpp
#include "ds/range_query/static_range_mode_query.hpp"

#include <iostream>
#include <vector>

int main() {
    std::vector<int> values = {1, 2, 2, 3, 3, 3};
    m1une::ds::StaticRangeModeQuery<int> modes(values);

    auto answer = modes.query(1, 6);
    std::cout << answer.first << " " << answer.second << "\n"; // 3 3
}
```
