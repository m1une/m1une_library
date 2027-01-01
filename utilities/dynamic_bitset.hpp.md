---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: utilities/detail/bit_shift.hpp
    title: utilities/detail/bit_shift.hpp
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: graph/all.hpp
    title: Graph All
  - icon: ':heavy_check_mark:'
    path: graph/dag.hpp
    title: DAG Algorithms
  - icon: ':heavy_check_mark:'
    path: graph/dag_reachability.hpp
    title: DAG Reachability and Transitive Reduction
  - icon: ':heavy_check_mark:'
    path: graph/directed.hpp
    title: Directed Graph Algorithms
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/graph/dag_algorithms.test.cpp
    title: verify/graph/dag_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/graph_algorithms.test.cpp
    title: verify/graph/graph_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/range_edge_graph.test.cpp
    title: verify/graph/range_edge_graph.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/utilities/dynamic_bitset.test.cpp
    title: verify/utilities/dynamic_bitset.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"utilities/dynamic_bitset.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <vector>\n\
    \n#line 1 \"utilities/detail/bit_shift.hpp\"\n\n\n\n#line 7 \"utilities/detail/bit_shift.hpp\"\
    \n#include <limits>\n#include <type_traits>\n#line 10 \"utilities/detail/bit_shift.hpp\"\
    \n\nnamespace m1une {\nnamespace utilities {\nnamespace detail {\n\n// Shift packed\
    \ unsigned words in place. The caller masks the last word.\n// An optional callback\
    \ observes only newly set bits of an OR shift.\ntemplate <bool Merge, class Word,\
    \ class OnNew = std::nullptr_t>\nvoid shift_left_blocks(std::vector<Word>& blocks,\
    \ int k, OnNew on_new = nullptr) {\n    constexpr int width = std::numeric_limits<Word>::digits;\n\
    \    assert(k >= 0);\n    const std::size_t offset = k / width;\n    const int\
    \ shift = k % width;\n    assert(offset <= blocks.size());\n    // Descending\
    \ writes preserve every source, including when offset == 0.\n    for (std::size_t\
    \ i = blocks.size(); i > offset;) {\n        const std::size_t src = --i - offset;\n\
    \        Word value = blocks[src] << shift;\n        if (shift && src) value |=\
    \ blocks[src - 1] >> (width - shift);\n        if constexpr (Merge) {\n      \
    \      if constexpr (!std::is_same_v<OnNew, std::nullptr_t>) {\n             \
    \   const Word fresh = value & ~blocks[i];\n                if (fresh) on_new(i,\
    \ fresh);\n            }\n            blocks[i] |= value;\n        } else {\n\
    \            blocks[i] = value;\n        }\n    }\n    if constexpr (!Merge) std::fill_n(blocks.begin(),\
    \ offset, Word(0));\n}\n\n}  // namespace detail\n}  // namespace utilities\n\
    }  // namespace m1une\n\n\n#line 11 \"utilities/dynamic_bitset.hpp\"\n\nnamespace\
    \ m1une {\nnamespace utilities {\n\nstruct DynamicBitset {\n   private:\n    static\
    \ constexpr int BITS_PER_BLOCK = 64;\n    static constexpr uint64_t FULL_BLOCK\
    \ = ~uint64_t{0};\n\n    int _n;\n    std::vector<uint64_t> blocks;\n\n    static\
    \ int block_count(int n) {\n        assert(n >= 0);\n        return n / BITS_PER_BLOCK\
    \ + (n % BITS_PER_BLOCK != 0);\n    }\n\n    uint64_t tail_mask() const {\n  \
    \      const int rem = _n & (BITS_PER_BLOCK - 1);\n        return rem == 0 ? FULL_BLOCK\
    \ : ((uint64_t{1} << rem) - 1);\n    }\n\n    // Keep unused bits in the last\
    \ block equal to zero.\n    void clean() {\n        if (!blocks.empty()) blocks.back()\
    \ &= tail_mask();\n    }\n\n   public:\n    DynamicBitset() : _n(0), blocks()\
    \ {}\n\n    explicit DynamicBitset(int n, bool val = false) : _n(n), blocks(block_count(n),\
    \ val ? FULL_BLOCK : 0) {\n        if (val) clean();\n    }\n\n    // Returns\
    \ the logical number of bits.\n    int size() const {\n        return _n;\n  \
    \  }\n\n    // Preserve the common prefix and initialize only newly added bits.\n\
    \    void resize(int n, bool val = false) {\n        const std::size_t old_blocks\
    \ = blocks.size();\n        blocks.resize(block_count(n), val ? FULL_BLOCK : 0);\n\
    \        if (_n < n && val && old_blocks != 0) blocks[old_blocks - 1] |= ~tail_mask();\n\
    \        _n = n;\n        clean();\n    }\n\n    // Returns whether the bit at\
    \ index i is set.\n    bool test(int i) const {\n        assert(0 <= i && i <\
    \ _n);\n        return (blocks[i >> 6] >> (i & (BITS_PER_BLOCK - 1))) & 1;\n \
    \   }\n\n    // Sets the bit at index i to true.\n    void set(int i) {\n    \
    \    assert(0 <= i && i < _n);\n        blocks[i >> 6] |= uint64_t{1} << (i &\
    \ (BITS_PER_BLOCK - 1));\n    }\n\n    // Sets all bits to true.\n    void set()\
    \ {\n        std::fill(blocks.begin(), blocks.end(), FULL_BLOCK);\n        clean();\n\
    \    }\n\n    // Sets the bit at index i to false.\n    void reset(int i) {\n\
    \        assert(0 <= i && i < _n);\n        blocks[i >> 6] &= ~(uint64_t{1} <<\
    \ (i & (BITS_PER_BLOCK - 1)));\n    }\n\n    // Sets all bits to false.\n    void\
    \ reset() {\n        std::fill(blocks.begin(), blocks.end(), uint64_t{0});\n \
    \   }\n\n    // Flips the bit at index i.\n    void flip(int i) {\n        assert(0\
    \ <= i && i < _n);\n        blocks[i >> 6] ^= uint64_t{1} << (i & (BITS_PER_BLOCK\
    \ - 1));\n    }\n\n    // Flips all bits.\n    void flip() {\n        for (uint64_t&\
    \ block : blocks) block = ~block;\n        clean();\n    }\n\n    // Returns the\
    \ number of set bits.\n    int popcount() const {\n        int res = 0;\n    \
    \    for (uint64_t block : blocks) res += __builtin_popcountll(block);\n     \
    \   return res;\n    }\n\n    // Number of set bits in [l, r).\n    int count(int\
    \ l, int r) const {\n        assert(0 <= l && l <= r && r <= _n);\n        if\
    \ (l == r) return 0;\n        const int first = l >> 6, last = (r - 1) >> 6;\n\
    \        const uint64_t left = FULL_BLOCK << (l & 63);\n        const uint64_t\
    \ right = FULL_BLOCK >> (63 - ((r - 1) & 63));\n        if (first == last) return\
    \ __builtin_popcountll(blocks[first] & left & right);\n        int result = __builtin_popcountll(blocks[first]\
    \ & left)\n                   + __builtin_popcountll(blocks[last] & right);\n\
    \        for (int i = first + 1; i < last; ++i) result += __builtin_popcountll(blocks[i]);\n\
    \        return result;\n    }\n\n    // Find the next set bit strictly after\
    \ i, or -1 when exhausted.\n    int find_next(int i) const {\n        assert(-1\
    \ <= i && i < _n);\n        if (++i == _n) return -1;\n        int block = i >>\
    \ 6;\n        uint64_t word = blocks[block] & (FULL_BLOCK << (i & 63));\n    \
    \    while (!word) {\n            if (++block == int(blocks.size())) return -1;\n\
    \            word = blocks[block];\n        }\n        return (block << 6) + __builtin_ctzll(word);\n\
    \    }\n\n    int find_first() const {\n        return find_next(-1);\n    }\n\
    \n    int lowbit() const {\n        return find_first();\n    }\n\n    // Returns\
    \ the index of the most significant set bit, or -1 if no bit is set.\n    int\
    \ topbit() const {\n        for (int i = static_cast<int>(blocks.size()) - 1;\
    \ i >= 0; --i) {\n            if (blocks[i] != 0) return (i << 6) + (BITS_PER_BLOCK\
    \ - 1 - __builtin_clzll(blocks[i]));\n        }\n        return -1;\n    }\n\n\
    \    // Returns whether at least one bit is set.\n    bool any() const {\n   \
    \     for (uint64_t block : blocks) {\n            if (block != 0) return true;\n\
    \        }\n        return false;\n    }\n\n    // Returns whether every logical\
    \ bit is set.\n    // Parentheses keep the contest template's function-like all\
    \ macro inactive.\n    bool (all)() const {\n        return all_set();\n    }\n\
    \n    bool all_set() const {\n        if (_n == 0) return true;\n\n        const\
    \ int m = static_cast<int>(blocks.size());\n        for (int i = 0; i + 1 < m;\
    \ ++i) {\n            if (blocks[i] != FULL_BLOCK) return false;\n        }\n\
    \        return blocks.back() == tail_mask();\n    }\n\n    // Returns whether\
    \ no bit is set.\n    bool none() const {\n        return !any();\n    }\n\n \
    \   DynamicBitset& operator<<=(int k) {\n        assert(k >= 0);\n        if (k\
    \ >= _n) reset();\n        else if (k) {\n            detail::shift_left_blocks<false>(blocks,\
    \ k);\n            clean();\n        }\n        return *this;\n    }\n\n    //\
    \ Equivalent to *this |= (*this << k), without allocating a copy.\n    DynamicBitset&\
    \ or_shift_left(int k) {\n        assert(k >= 0);\n        if (0 < k && k < _n)\
    \ {\n            detail::shift_left_blocks<true>(blocks, k);\n            clean();\n\
    \        }\n        return *this;\n    }\n\n    DynamicBitset& operator>>=(int\
    \ k) {\n        assert(k >= 0);\n        if (k >= _n) reset();\n        else if\
    \ (k) {\n            const int offset = k >> 6, shift = k & 63;\n            const\
    \ int end = int(blocks.size()) - offset;\n            for (int i = 0; i < end;\
    \ ++i) {\n                uint64_t value = blocks[i + offset] >> shift;\n    \
    \            if (shift && i + 1 < end) {\n                    value |= blocks[i\
    \ + offset + 1] << (BITS_PER_BLOCK - shift);\n                }\n            \
    \    blocks[i] = value;\n            }\n            std::fill(blocks.begin() +\
    \ end, blocks.end(), uint64_t{0});\n        }\n        return *this;\n    }\n\n\
    \    friend DynamicBitset operator<<(DynamicBitset bits, int k) {\n        bits\
    \ <<= k;\n        return bits;\n    }\n\n    friend DynamicBitset operator>>(DynamicBitset\
    \ bits, int k) {\n        bits >>= k;\n        return bits;\n    }\n\n    DynamicBitset&\
    \ operator&=(const DynamicBitset& other) {\n        assert(_n == other._n);\n\
    \        const std::size_t m = blocks.size();\n        for (std::size_t i = 0;\
    \ i < m; ++i) blocks[i] &= other.blocks[i];\n        return *this;\n    }\n\n\
    \    DynamicBitset& operator|=(const DynamicBitset& other) {\n        assert(_n\
    \ == other._n);\n        const std::size_t m = blocks.size();\n        for (std::size_t\
    \ i = 0; i < m; ++i) blocks[i] |= other.blocks[i];\n        return *this;\n  \
    \  }\n\n    DynamicBitset& operator^=(const DynamicBitset& other) {\n        assert(_n\
    \ == other._n);\n        const std::size_t m = blocks.size();\n        for (std::size_t\
    \ i = 0; i < m; ++i) blocks[i] ^= other.blocks[i];\n        return *this;\n  \
    \  }\n\n    DynamicBitset operator~() const {\n        DynamicBitset res = *this;\n\
    \        res.flip();\n        return res;\n    }\n\n    friend DynamicBitset operator&(DynamicBitset\
    \ lhs, const DynamicBitset& rhs) {\n        lhs &= rhs;\n        return lhs;\n\
    \    }\n\n    friend DynamicBitset operator|(DynamicBitset lhs, const DynamicBitset&\
    \ rhs) {\n        lhs |= rhs;\n        return lhs;\n    }\n\n    friend DynamicBitset\
    \ operator^(DynamicBitset lhs, const DynamicBitset& rhs) {\n        lhs ^= rhs;\n\
    \        return lhs;\n    }\n};\n\n}  // namespace utilities\n}  // namespace\
    \ m1une\n\n\n"
  code: "#ifndef M1UNE_UTILITIES_DYNAMIC_BITSET_HPP\n#define M1UNE_UTILITIES_DYNAMIC_BITSET_HPP\
    \ 1\n\n#include <algorithm>\n#include <cassert>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <vector>\n\n#include \"detail/bit_shift.hpp\"\n\nnamespace\
    \ m1une {\nnamespace utilities {\n\nstruct DynamicBitset {\n   private:\n    static\
    \ constexpr int BITS_PER_BLOCK = 64;\n    static constexpr uint64_t FULL_BLOCK\
    \ = ~uint64_t{0};\n\n    int _n;\n    std::vector<uint64_t> blocks;\n\n    static\
    \ int block_count(int n) {\n        assert(n >= 0);\n        return n / BITS_PER_BLOCK\
    \ + (n % BITS_PER_BLOCK != 0);\n    }\n\n    uint64_t tail_mask() const {\n  \
    \      const int rem = _n & (BITS_PER_BLOCK - 1);\n        return rem == 0 ? FULL_BLOCK\
    \ : ((uint64_t{1} << rem) - 1);\n    }\n\n    // Keep unused bits in the last\
    \ block equal to zero.\n    void clean() {\n        if (!blocks.empty()) blocks.back()\
    \ &= tail_mask();\n    }\n\n   public:\n    DynamicBitset() : _n(0), blocks()\
    \ {}\n\n    explicit DynamicBitset(int n, bool val = false) : _n(n), blocks(block_count(n),\
    \ val ? FULL_BLOCK : 0) {\n        if (val) clean();\n    }\n\n    // Returns\
    \ the logical number of bits.\n    int size() const {\n        return _n;\n  \
    \  }\n\n    // Preserve the common prefix and initialize only newly added bits.\n\
    \    void resize(int n, bool val = false) {\n        const std::size_t old_blocks\
    \ = blocks.size();\n        blocks.resize(block_count(n), val ? FULL_BLOCK : 0);\n\
    \        if (_n < n && val && old_blocks != 0) blocks[old_blocks - 1] |= ~tail_mask();\n\
    \        _n = n;\n        clean();\n    }\n\n    // Returns whether the bit at\
    \ index i is set.\n    bool test(int i) const {\n        assert(0 <= i && i <\
    \ _n);\n        return (blocks[i >> 6] >> (i & (BITS_PER_BLOCK - 1))) & 1;\n \
    \   }\n\n    // Sets the bit at index i to true.\n    void set(int i) {\n    \
    \    assert(0 <= i && i < _n);\n        blocks[i >> 6] |= uint64_t{1} << (i &\
    \ (BITS_PER_BLOCK - 1));\n    }\n\n    // Sets all bits to true.\n    void set()\
    \ {\n        std::fill(blocks.begin(), blocks.end(), FULL_BLOCK);\n        clean();\n\
    \    }\n\n    // Sets the bit at index i to false.\n    void reset(int i) {\n\
    \        assert(0 <= i && i < _n);\n        blocks[i >> 6] &= ~(uint64_t{1} <<\
    \ (i & (BITS_PER_BLOCK - 1)));\n    }\n\n    // Sets all bits to false.\n    void\
    \ reset() {\n        std::fill(blocks.begin(), blocks.end(), uint64_t{0});\n \
    \   }\n\n    // Flips the bit at index i.\n    void flip(int i) {\n        assert(0\
    \ <= i && i < _n);\n        blocks[i >> 6] ^= uint64_t{1} << (i & (BITS_PER_BLOCK\
    \ - 1));\n    }\n\n    // Flips all bits.\n    void flip() {\n        for (uint64_t&\
    \ block : blocks) block = ~block;\n        clean();\n    }\n\n    // Returns the\
    \ number of set bits.\n    int popcount() const {\n        int res = 0;\n    \
    \    for (uint64_t block : blocks) res += __builtin_popcountll(block);\n     \
    \   return res;\n    }\n\n    // Number of set bits in [l, r).\n    int count(int\
    \ l, int r) const {\n        assert(0 <= l && l <= r && r <= _n);\n        if\
    \ (l == r) return 0;\n        const int first = l >> 6, last = (r - 1) >> 6;\n\
    \        const uint64_t left = FULL_BLOCK << (l & 63);\n        const uint64_t\
    \ right = FULL_BLOCK >> (63 - ((r - 1) & 63));\n        if (first == last) return\
    \ __builtin_popcountll(blocks[first] & left & right);\n        int result = __builtin_popcountll(blocks[first]\
    \ & left)\n                   + __builtin_popcountll(blocks[last] & right);\n\
    \        for (int i = first + 1; i < last; ++i) result += __builtin_popcountll(blocks[i]);\n\
    \        return result;\n    }\n\n    // Find the next set bit strictly after\
    \ i, or -1 when exhausted.\n    int find_next(int i) const {\n        assert(-1\
    \ <= i && i < _n);\n        if (++i == _n) return -1;\n        int block = i >>\
    \ 6;\n        uint64_t word = blocks[block] & (FULL_BLOCK << (i & 63));\n    \
    \    while (!word) {\n            if (++block == int(blocks.size())) return -1;\n\
    \            word = blocks[block];\n        }\n        return (block << 6) + __builtin_ctzll(word);\n\
    \    }\n\n    int find_first() const {\n        return find_next(-1);\n    }\n\
    \n    int lowbit() const {\n        return find_first();\n    }\n\n    // Returns\
    \ the index of the most significant set bit, or -1 if no bit is set.\n    int\
    \ topbit() const {\n        for (int i = static_cast<int>(blocks.size()) - 1;\
    \ i >= 0; --i) {\n            if (blocks[i] != 0) return (i << 6) + (BITS_PER_BLOCK\
    \ - 1 - __builtin_clzll(blocks[i]));\n        }\n        return -1;\n    }\n\n\
    \    // Returns whether at least one bit is set.\n    bool any() const {\n   \
    \     for (uint64_t block : blocks) {\n            if (block != 0) return true;\n\
    \        }\n        return false;\n    }\n\n    // Returns whether every logical\
    \ bit is set.\n    // Parentheses keep the contest template's function-like all\
    \ macro inactive.\n    bool (all)() const {\n        return all_set();\n    }\n\
    \n    bool all_set() const {\n        if (_n == 0) return true;\n\n        const\
    \ int m = static_cast<int>(blocks.size());\n        for (int i = 0; i + 1 < m;\
    \ ++i) {\n            if (blocks[i] != FULL_BLOCK) return false;\n        }\n\
    \        return blocks.back() == tail_mask();\n    }\n\n    // Returns whether\
    \ no bit is set.\n    bool none() const {\n        return !any();\n    }\n\n \
    \   DynamicBitset& operator<<=(int k) {\n        assert(k >= 0);\n        if (k\
    \ >= _n) reset();\n        else if (k) {\n            detail::shift_left_blocks<false>(blocks,\
    \ k);\n            clean();\n        }\n        return *this;\n    }\n\n    //\
    \ Equivalent to *this |= (*this << k), without allocating a copy.\n    DynamicBitset&\
    \ or_shift_left(int k) {\n        assert(k >= 0);\n        if (0 < k && k < _n)\
    \ {\n            detail::shift_left_blocks<true>(blocks, k);\n            clean();\n\
    \        }\n        return *this;\n    }\n\n    DynamicBitset& operator>>=(int\
    \ k) {\n        assert(k >= 0);\n        if (k >= _n) reset();\n        else if\
    \ (k) {\n            const int offset = k >> 6, shift = k & 63;\n            const\
    \ int end = int(blocks.size()) - offset;\n            for (int i = 0; i < end;\
    \ ++i) {\n                uint64_t value = blocks[i + offset] >> shift;\n    \
    \            if (shift && i + 1 < end) {\n                    value |= blocks[i\
    \ + offset + 1] << (BITS_PER_BLOCK - shift);\n                }\n            \
    \    blocks[i] = value;\n            }\n            std::fill(blocks.begin() +\
    \ end, blocks.end(), uint64_t{0});\n        }\n        return *this;\n    }\n\n\
    \    friend DynamicBitset operator<<(DynamicBitset bits, int k) {\n        bits\
    \ <<= k;\n        return bits;\n    }\n\n    friend DynamicBitset operator>>(DynamicBitset\
    \ bits, int k) {\n        bits >>= k;\n        return bits;\n    }\n\n    DynamicBitset&\
    \ operator&=(const DynamicBitset& other) {\n        assert(_n == other._n);\n\
    \        const std::size_t m = blocks.size();\n        for (std::size_t i = 0;\
    \ i < m; ++i) blocks[i] &= other.blocks[i];\n        return *this;\n    }\n\n\
    \    DynamicBitset& operator|=(const DynamicBitset& other) {\n        assert(_n\
    \ == other._n);\n        const std::size_t m = blocks.size();\n        for (std::size_t\
    \ i = 0; i < m; ++i) blocks[i] |= other.blocks[i];\n        return *this;\n  \
    \  }\n\n    DynamicBitset& operator^=(const DynamicBitset& other) {\n        assert(_n\
    \ == other._n);\n        const std::size_t m = blocks.size();\n        for (std::size_t\
    \ i = 0; i < m; ++i) blocks[i] ^= other.blocks[i];\n        return *this;\n  \
    \  }\n\n    DynamicBitset operator~() const {\n        DynamicBitset res = *this;\n\
    \        res.flip();\n        return res;\n    }\n\n    friend DynamicBitset operator&(DynamicBitset\
    \ lhs, const DynamicBitset& rhs) {\n        lhs &= rhs;\n        return lhs;\n\
    \    }\n\n    friend DynamicBitset operator|(DynamicBitset lhs, const DynamicBitset&\
    \ rhs) {\n        lhs |= rhs;\n        return lhs;\n    }\n\n    friend DynamicBitset\
    \ operator^(DynamicBitset lhs, const DynamicBitset& rhs) {\n        lhs ^= rhs;\n\
    \        return lhs;\n    }\n};\n\n}  // namespace utilities\n}  // namespace\
    \ m1une\n\n#endif  // M1UNE_UTILITIES_DYNAMIC_BITSET_HPP\n"
  dependsOn:
  - utilities/detail/bit_shift.hpp
  isVerificationFile: false
  path: utilities/dynamic_bitset.hpp
  requiredBy:
  - graph/dag_reachability.hpp
  - graph/directed.hpp
  - graph/dag.hpp
  - graph/all.hpp
  timestamp: '2026-12-23 16:23:01+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/graph/dag_algorithms.test.cpp
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/graph_algorithms.test.cpp
  - verify/utilities/dynamic_bitset.test.cpp
documentation_of: utilities/dynamic_bitset.hpp
layout: document
title: Dynamic Bitset
---

## Overview

`DynamicBitset` stores $N$ bits in $O(N/w)$ words of $w=64$ bits each.
Bit zero is the least significant bit. Padding in the last word is always zero.
Sizes and shift counts are nonnegative `int` values. A left shift moves bit
`i` to `i + k`. Both shifts keep the size fixed, discard bits outside
`[0, N)` and fill vacated positions with zero. Shifting by at least `N` clears
all bits, so `or_shift_left(k)` leaves the bitset unchanged in this case.

For one-shot subset sum queries see the
[knapsack helpers](https://m1une.github.io/m1une_library/algo/dp/knapsack.hpp).

## Methods

| Method | Description | Complexity |
| --- | --- | --- |
| `DynamicBitset()` | Initializes an empty bitset of size `0`. | $O(1)$ |
| `explicit DynamicBitset(int n, bool val = false)` | Initializes a bitset of size `n`. If `val` is `true`, all logical bits are set to `1`; otherwise they are set to `0`. | $O(N/w)$ |
| `int size() const` | Returns the logical number of bits. | $O(1)$ |
| `void resize(int n, bool val = false)` | Keeps the common prefix and fills new bits with `val`. Truncated bits are discarded. | $O(\max(N,n)/w)$ worst case |
| `bool test(int i) const` | Returns whether bit `i` is set. | $O(1)$ |
| `void set(int i)` | Sets bit `i` to `true`. | $O(1)$ |
| `void set()` | Sets all logical bits to `true`. | $O(N/w)$ |
| `void reset(int i)` | Sets bit `i` to `false`. | $O(1)$ |
| `void reset()` | Sets all bits to `false`. | $O(N/w)$ |
| `void flip(int i)` | Flips bit `i`. | $O(1)$ |
| `void flip()` | Flips all logical bits. | $O(N/w)$ |
| `int popcount() const` | Returns the number of set bits. | $O(N/w)$ |
| `int count(int l, int r) const` | Counts set bits in `[l, r)`. | $O((r-l)/w)$ |
| `int find_first() const` | Returns the first set index or `-1`. | $O(N/w)$ |
| `int find_next(int i) const` | Returns the next set index strictly after `i` or `-1`. Accepts `-1 <= i < N`. | $O((N-i)/w)$ |
| `int lowbit() const` | Returns the smallest index `i` such that bit `i` is set, or `-1` if no bit is set. | $O(N/w)$ |
| `int topbit() const` | Returns the largest index `i` such that bit `i` is set, or `-1` if no bit is set. | $O(N/w)$ |
| `bool any() const` | Returns `true` if at least one bit is set. | $O(N/w)$ |
| `bool all_set() const`, `bool all() const` | Returns `true` if all logical bits are set. For size `0`, this returns `true`. | $O(N/w)$ |
| `bool none() const` | Returns `true` if no bit is set. | $O(N/w)$ |
| `DynamicBitset& operator<<=(int k)`, `DynamicBitset& operator>>=(int k)` | Shifts in place. | $O(N/w)$ |
| `DynamicBitset operator<<(DynamicBitset bits, int k)`, `DynamicBitset operator>>(DynamicBitset bits, int k)` | Returns a shifted copy. | $O(N/w)$ |
| `DynamicBitset& or_shift_left(int k)` | Sets every bit reachable by shifting the original set bits left by `k`. Preserves the original set bits. | $O(N/w)$ time and $O(1)$ extra space |
| `operator&=`, `operator\|=`, `operator^=` | Performs an in-place bitwise operation with another bitset of the same size. | $O(N/w)$ |
| `operator&`, `operator\|`, `operator^`, `operator~` | Returns the result of a bitwise operation. | $O(N/w)$ |

## Notes

**Cost of a full scan.** At $N=10^6$, the bit array occupies 15,625
64-bit words (125,000 bytes). A full `popcount()` calls the population-count
builtin once per word. A smaller range can use `count(l, r)` to visit only
the words it intersects.

With the contest template's `all(v)` macro, use `bits.all_set()`. Both
spellings have the same behavior when the macro is absent.

- Use `popcount()` for the whole bitset and `count(l, r)` for a range.
- `lowbit()` and `topbit()` return bit indices, not bit masks.
- The implementation uses `__builtin_popcountll`, `__builtin_ctzll`, and `__builtin_clzll`, so it targets GCC/Clang-compatible competitive-programming environments.
- Unused high bits in the last 64-bit block are always cleared after operations that may touch them.

## Example

This subset sum DP uses each weight once. One update reads the old bits
even when the source and destination share a word.

<!-- verify-run -->
```cpp
#include "utilities/dynamic_bitset.hpp"
#include <cassert>
#include <vector>

int main() {
    m1une::utilities::DynamicBitset dp(70);
    dp.set(0);
    for (int w : {2, 3, 64}) dp.or_shift_left(w);
    assert(dp.test(69) && !dp.test(4));
    assert(dp.count(64, 70) == 4);

    std::vector<int> sums;
    for (int i = dp.find_first(); i != -1; i = dp.find_next(i)) {
        sums.push_back(i);
    }
    assert(sums.size() == 8);
    dp.resize(64);
    dp.resize(70);
    assert(dp.topbit() == 5);
}
```
