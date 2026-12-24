---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/detail/wavelet_matrix_bit_vector.hpp
    title: ds/detail/wavelet_matrix_bit_vector.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/ds/range_query/range_inversion_count.test.cpp
    title: verify/ds/range_query/range_inversion_count.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"ds/range_query/range_inversion_count.hpp\"\n\n\n\n#include\
    \ <algorithm>\n#include <bit>\n#include <cassert>\n#include <cmath>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <numeric>\n#include <vector>\n\n#line\
    \ 1 \"ds/detail/wavelet_matrix_bit_vector.hpp\"\n\n\n\n#line 8 \"ds/detail/wavelet_matrix_bit_vector.hpp\"\
    \n\n#if defined(__AVX2__) || defined(__BMI2__)\n#include <immintrin.h>\n#endif\n\
    \nnamespace m1une {\nnamespace ds {\nnamespace detail {\n\nstruct WaveletMatrixBitVector\
    \ {\n    std::vector<std::uint64_t> bits;\n    std::vector<int> prefix;\n\n  \
    \  WaveletMatrixBitVector() = default;\n\n    explicit WaveletMatrixBitVector(int\
    \ n)\n        : bits(((std::size_t(n) + 63) >> 6) + 1, 0),\n          prefix(bits.size(),\
    \ 0) {}\n\n    // Pack one bit from each of at most 64 keys, lowest index first.\n\
    \    template <class Word>\n    static std::uint64_t extract_bits(\n        const\
    \ Word* values,\n        int count,\n        int shift\n    ) {\n        std::uint64_t\
    \ result = 0;\n        int i = 0;\n#if defined(__AVX2__)\n        if constexpr\
    \ (sizeof(Word) == 8) {\n            __m128i left = _mm_cvtsi32_si128(63 - shift);\n\
    \            for (; i + 4 <= count; i += 4) {\n                __m256i data =\
    \ _mm256_loadu_si256(\n                    reinterpret_cast<const __m256i*>(values\
    \ + i)\n                );\n                data = _mm256_sll_epi64(data, left);\n\
    \                int mask = _mm256_movemask_pd(_mm256_castsi256_pd(data));\n \
    \               result |= std::uint64_t(mask) << i;\n            }\n        }\
    \ else if constexpr (sizeof(Word) == 4) {\n            __m128i left = _mm_cvtsi32_si128(31\
    \ - shift);\n            for (; i + 8 <= count; i += 8) {\n                __m256i\
    \ data = _mm256_loadu_si256(\n                    reinterpret_cast<const __m256i*>(values\
    \ + i)\n                );\n                data = _mm256_sll_epi32(data, left);\n\
    \                int mask = _mm256_movemask_ps(_mm256_castsi256_ps(data));\n \
    \               result |= std::uint64_t(mask) << i;\n            }\n        }\n\
    #endif\n        for (; i < count; i++) {\n            result |= std::uint64_t((values[i]\
    \ >> shift) & Word(1))\n                      << i;\n        }\n        return\
    \ result;\n    }\n\n    void build() {\n        for (std::size_t i = 0; i + 1\
    \ < bits.size(); i++) {\n            prefix[i + 1] = prefix[i] + std::popcount(bits[i]);\n\
    \        }\n    }\n\n    bool get(int p) const {\n        return (bits[std::size_t(p)\
    \ >> 6] >> (p & 63)) & 1;\n    }\n\n    int rank1(int r) const {\n        std::size_t\
    \ word = std::size_t(r) >> 6;\n        int offset = r & 63;\n        int result\
    \ = prefix[word];\n#if defined(__BMI2__)\n        result += std::popcount(\n \
    \           _bzhi_u64(bits[word], static_cast<unsigned int>(offset))\n       \
    \ );\n#else\n        if (offset != 0) {\n            result += std::popcount(\n\
    \                bits[word] & ((std::uint64_t(1) << offset) - 1)\n           \
    \ );\n        }\n#endif\n        return result;\n    }\n};\n\n}  // namespace\
    \ detail\n}  // namespace ds\n}  // namespace m1une\n\n\n#line 14 \"ds/range_query/range_inversion_count.hpp\"\
    \n\nnamespace m1une::ds {\n\n// Static range inversion counts with O(N sqrt N)\
    \ construction and O(sqrt N) queries.\ntemplate <class T>\nstruct RangeInversionCount\
    \ {\n   private:\n    using Bits = detail::WaveletMatrixBitVector;\n    int _n\
    \ = 0, _block_size = 1, _blocks = 0, _words = 0;\n    std::vector<int> _rank,\
    \ _local_rank, _order;\n    std::vector<int> _prefix, _suffix;\n    std::vector<Bits>\
    \ _boundary;\n    // Row last contains the entries 0 <= first <= last.\n    std::vector<long\
    \ long> _full;\n\n    // Row i is the set of local ranks strictly before i in\
    \ the same block.\n    struct Word {\n        std::uint64_t mask;\n        int\
    \ before;\n    };\n    std::vector<Word> _local;\n    std::vector<std::uint64_t>\
    \ _recent;\n\n    int block_end(int block) const {\n        int start = block\
    \ * _block_size;\n        return start + std::min(_block_size, _n - start);\n\
    \    }\n\n    int local_less(int i, int rank) const {\n        const Word& w =\
    \ _local[std::size_t(i) * _words + rank / 64];\n        return w.before + std::popcount(w.mask\
    \ & ((std::uint64_t(1) << (rank % 64)) - 1));\n    }\n\n    std::size_t index(int\
    \ first, int last) const {\n        return std::size_t(last) * (last + 1) / 2\
    \ + first;\n    }\n\n    void build_order(const std::vector<T>& values) {\n  \
    \      // Breaking ties by original position makes ranks unique without\n    \
    \    // introducing inversions between equal values.\n        std::vector<int>\
    \ ids(_n), count(_blocks);\n        std::iota(ids.begin(), ids.end(), 0);\n  \
    \      std::sort(ids.begin(), ids.end(), [&](int i, int j) {\n            if (values[i]\
    \ < values[j]) return true;\n            if (values[j] < values[i]) return false;\n\
    \            return i < j;\n        });\n        for (int r = 0; r < _n; ++r)\
    \ {\n            int i = ids[r], b = i / _block_size;\n            _rank[i] =\
    \ r;\n            _local_rank[i] = count[b]++;\n            _order[b * _block_size\
    \ + _local_rank[i]] = i;\n        }\n    }\n\n    // Bit k records an inversion\
    \ with the element k+1 positions earlier.\n    void build_recent() {\n       \
    \ _recent.resize(_n);\n        for (int i = 1; i < _n; ++i) {\n            std::uint64_t\
    \ mask = 0;\n            for (int j = std::max(0, i - 64); j < i; ++j) {\n   \
    \             mask = (mask << 1) | (_rank[j] > _rank[i]);\n            }\n   \
    \         _recent[i] = mask;\n        }\n    }\n\n    void build_ranks() {\n \
    \       _boundary.reserve(_blocks + 1);\n        _boundary.emplace_back(_n);\n\
    \        std::vector<std::uint64_t> mask(_words);\n        for (int b = 0; b <\
    \ _blocks; ++b) {\n            int start = b * _block_size, end = block_end(b);\n\
    \            _boundary.push_back(_boundary.back());\n            Bits& bits =\
    \ _boundary.back();\n            std::fill(mask.begin(), mask.end(), 0);\n   \
    \         for (int i = start; i < end; ++i) {\n                int r = _rank[i],\
    \ k = _local_rank[i];\n                bits.bits[r / 64] |= std::uint64_t(1) <<\
    \ (r % 64);\n                int before = 0;\n                for (int w = 0;\
    \ w < _words; ++w) {\n                    _local[std::size_t(i) * _words + w]\
    \ = {mask[w], before};\n                    before += std::popcount(mask[w]);\n\
    \                }\n                int smaller = local_less(i, k);\n        \
    \        _prefix[i] = (i == start ? 0 : _prefix[i - 1]) + (i - start - smaller);\n\
    \                _suffix[i] = k - smaller;\n                mask[k / 64] |= std::uint64_t(1)\
    \ << (k % 64);\n            }\n            for (int i = end - 2; i >= start; --i)\
    \ _suffix[i] += _suffix[i + 1];\n            bits.build();\n        }\n    }\n\
    \n    void build_full_blocks() {\n        std::vector<int> greater(_n);\n    \
    \    for (int i = 0; i < _n; ++i) {\n            int b = i / _block_size;\n  \
    \          greater[i] = b * _block_size - _boundary[b].rank1(_rank[i]);\n    \
    \    }\n        for (int first = 0; first < _blocks; ++first) {\n            long\
    \ long total = 0;\n            for (int b = first; b < _blocks; ++b) {\n     \
    \           int end = block_end(b);\n                total += _prefix[end - 1];\n\
    \                // Count larger elements in complete blocks [first, b).\n   \
    \             for (int i = b * _block_size; i < end; ++i) {\n                \
    \    total += greater[i] - first * _block_size + _boundary[first].rank1(_rank[i]);\n\
    \                }\n                _full[index(first, b + 1)] = total;\n    \
    \        }\n        }\n    }\n\n   public:\n    RangeInversionCount() = default;\n\
    \n    explicit RangeInversionCount(const std::vector<T>& values)\n        : _n(int(values.size())),\n\
    \          _block_size(std::max(1, int(std::ceil(0.4 * std::sqrt(_n))))),\n  \
    \        _blocks(_n ? 1 + (_n - 1) / _block_size : 0),\n          _words((_block_size\
    \ + 63) / 64),\n          _rank(_n), _local_rank(_n), _order(_n), _prefix(_n),\
    \ _suffix(_n),\n          _full(std::size_t(_blocks + 1) * (_blocks + 2) / 2),\n\
    \          _local(std::size_t(_n) * _words) {\n        if (_n == 0) return;\n\
    \        build_order(values);\n        build_recent();\n        build_ranks();\n\
    \        build_full_blocks();\n    }\n\n    int size() const { return _n; }\n\
    \    bool empty() const { return _n == 0; }\n    int block_size() const { return\
    \ _block_size; }\n\n    long long query(int left, int right) const {\n       \
    \ assert(0 <= left && left <= right && right <= _n);\n        if (right - left\
    \ <= 1) return 0;\n        if (right - left <= 65) {\n            int count =\
    \ 0;\n            std::uint64_t mask = 1;\n            for (int i = left + 1;\
    \ i < right; ++i) {\n                count += std::popcount(_recent[i] & mask);\n\
    \                mask = (mask << 1) | 1;\n            }\n            return count;\n\
    \        }\n        int a = left / _block_size, b = (right - 1) / _block_size;\n\
    \        if (a == b) {\n            int omitted = left - a * _block_size;\n  \
    \          if (omitted == 0) return _prefix[right - 1];\n            if (right\
    \ == block_end(a)) return _suffix[left];\n            long long result = _prefix[right\
    \ - 1] - _prefix[left - 1];\n            for (int j = left; j < right; ++j) {\n\
    \                result -= omitted - local_less(left, _local_rank[j]);\n     \
    \       }\n            return result;\n        }\n\n        int s = (a + 1) *\
    \ _block_size, t = b * _block_size;\n        long long result = _full[index(a\
    \ + 1, b)] + _suffix[left] + _prefix[right - 1];\n        if (s < t) {\n     \
    \       for (int i = left; i < s; ++i) {\n                result += _boundary[b].rank1(_rank[i])\
    \ - _boundary[a + 1].rank1(_rank[i]);\n            }\n            for (int j =\
    \ t; j < right; ++j) {\n                result += (t - s) - (_boundary[b].rank1(_rank[j])\
    \ - _boundary[a + 1].rank1(_rank[j]));\n            }\n        }\n        // Merge\
    \ the two sorted blocks, skipping positions outside the query.\n        int j\
    \ = t, smaller = 0, end = block_end(b);\n        for (int i = a * _block_size;\
    \ i < s; ++i) {\n            int pos = _order[i];\n            if (pos < left)\
    \ continue;\n            while (j < end && _rank[_order[j]] < _rank[pos]) {\n\
    \                smaller += _order[j++] < right;\n            }\n            result\
    \ += smaller;\n        }\n        return result;\n    }\n\n    long long inversion_count(int\
    \ left, int right) const {\n        return query(left, right);\n    }\n};\n\n\
    }  // namespace m1une::ds\n\n\n"
  code: "#ifndef M1UNE_DS_RANGE_QUERY_RANGE_INVERSION_COUNT_HPP\n#define M1UNE_DS_RANGE_QUERY_RANGE_INVERSION_COUNT_HPP\
    \ 1\n\n#include <algorithm>\n#include <bit>\n#include <cassert>\n#include <cmath>\n\
    #include <cstddef>\n#include <cstdint>\n#include <numeric>\n#include <vector>\n\
    \n#include \"../detail/wavelet_matrix_bit_vector.hpp\"\n\nnamespace m1une::ds\
    \ {\n\n// Static range inversion counts with O(N sqrt N) construction and O(sqrt\
    \ N) queries.\ntemplate <class T>\nstruct RangeInversionCount {\n   private:\n\
    \    using Bits = detail::WaveletMatrixBitVector;\n    int _n = 0, _block_size\
    \ = 1, _blocks = 0, _words = 0;\n    std::vector<int> _rank, _local_rank, _order;\n\
    \    std::vector<int> _prefix, _suffix;\n    std::vector<Bits> _boundary;\n  \
    \  // Row last contains the entries 0 <= first <= last.\n    std::vector<long\
    \ long> _full;\n\n    // Row i is the set of local ranks strictly before i in\
    \ the same block.\n    struct Word {\n        std::uint64_t mask;\n        int\
    \ before;\n    };\n    std::vector<Word> _local;\n    std::vector<std::uint64_t>\
    \ _recent;\n\n    int block_end(int block) const {\n        int start = block\
    \ * _block_size;\n        return start + std::min(_block_size, _n - start);\n\
    \    }\n\n    int local_less(int i, int rank) const {\n        const Word& w =\
    \ _local[std::size_t(i) * _words + rank / 64];\n        return w.before + std::popcount(w.mask\
    \ & ((std::uint64_t(1) << (rank % 64)) - 1));\n    }\n\n    std::size_t index(int\
    \ first, int last) const {\n        return std::size_t(last) * (last + 1) / 2\
    \ + first;\n    }\n\n    void build_order(const std::vector<T>& values) {\n  \
    \      // Breaking ties by original position makes ranks unique without\n    \
    \    // introducing inversions between equal values.\n        std::vector<int>\
    \ ids(_n), count(_blocks);\n        std::iota(ids.begin(), ids.end(), 0);\n  \
    \      std::sort(ids.begin(), ids.end(), [&](int i, int j) {\n            if (values[i]\
    \ < values[j]) return true;\n            if (values[j] < values[i]) return false;\n\
    \            return i < j;\n        });\n        for (int r = 0; r < _n; ++r)\
    \ {\n            int i = ids[r], b = i / _block_size;\n            _rank[i] =\
    \ r;\n            _local_rank[i] = count[b]++;\n            _order[b * _block_size\
    \ + _local_rank[i]] = i;\n        }\n    }\n\n    // Bit k records an inversion\
    \ with the element k+1 positions earlier.\n    void build_recent() {\n       \
    \ _recent.resize(_n);\n        for (int i = 1; i < _n; ++i) {\n            std::uint64_t\
    \ mask = 0;\n            for (int j = std::max(0, i - 64); j < i; ++j) {\n   \
    \             mask = (mask << 1) | (_rank[j] > _rank[i]);\n            }\n   \
    \         _recent[i] = mask;\n        }\n    }\n\n    void build_ranks() {\n \
    \       _boundary.reserve(_blocks + 1);\n        _boundary.emplace_back(_n);\n\
    \        std::vector<std::uint64_t> mask(_words);\n        for (int b = 0; b <\
    \ _blocks; ++b) {\n            int start = b * _block_size, end = block_end(b);\n\
    \            _boundary.push_back(_boundary.back());\n            Bits& bits =\
    \ _boundary.back();\n            std::fill(mask.begin(), mask.end(), 0);\n   \
    \         for (int i = start; i < end; ++i) {\n                int r = _rank[i],\
    \ k = _local_rank[i];\n                bits.bits[r / 64] |= std::uint64_t(1) <<\
    \ (r % 64);\n                int before = 0;\n                for (int w = 0;\
    \ w < _words; ++w) {\n                    _local[std::size_t(i) * _words + w]\
    \ = {mask[w], before};\n                    before += std::popcount(mask[w]);\n\
    \                }\n                int smaller = local_less(i, k);\n        \
    \        _prefix[i] = (i == start ? 0 : _prefix[i - 1]) + (i - start - smaller);\n\
    \                _suffix[i] = k - smaller;\n                mask[k / 64] |= std::uint64_t(1)\
    \ << (k % 64);\n            }\n            for (int i = end - 2; i >= start; --i)\
    \ _suffix[i] += _suffix[i + 1];\n            bits.build();\n        }\n    }\n\
    \n    void build_full_blocks() {\n        std::vector<int> greater(_n);\n    \
    \    for (int i = 0; i < _n; ++i) {\n            int b = i / _block_size;\n  \
    \          greater[i] = b * _block_size - _boundary[b].rank1(_rank[i]);\n    \
    \    }\n        for (int first = 0; first < _blocks; ++first) {\n            long\
    \ long total = 0;\n            for (int b = first; b < _blocks; ++b) {\n     \
    \           int end = block_end(b);\n                total += _prefix[end - 1];\n\
    \                // Count larger elements in complete blocks [first, b).\n   \
    \             for (int i = b * _block_size; i < end; ++i) {\n                \
    \    total += greater[i] - first * _block_size + _boundary[first].rank1(_rank[i]);\n\
    \                }\n                _full[index(first, b + 1)] = total;\n    \
    \        }\n        }\n    }\n\n   public:\n    RangeInversionCount() = default;\n\
    \n    explicit RangeInversionCount(const std::vector<T>& values)\n        : _n(int(values.size())),\n\
    \          _block_size(std::max(1, int(std::ceil(0.4 * std::sqrt(_n))))),\n  \
    \        _blocks(_n ? 1 + (_n - 1) / _block_size : 0),\n          _words((_block_size\
    \ + 63) / 64),\n          _rank(_n), _local_rank(_n), _order(_n), _prefix(_n),\
    \ _suffix(_n),\n          _full(std::size_t(_blocks + 1) * (_blocks + 2) / 2),\n\
    \          _local(std::size_t(_n) * _words) {\n        if (_n == 0) return;\n\
    \        build_order(values);\n        build_recent();\n        build_ranks();\n\
    \        build_full_blocks();\n    }\n\n    int size() const { return _n; }\n\
    \    bool empty() const { return _n == 0; }\n    int block_size() const { return\
    \ _block_size; }\n\n    long long query(int left, int right) const {\n       \
    \ assert(0 <= left && left <= right && right <= _n);\n        if (right - left\
    \ <= 1) return 0;\n        if (right - left <= 65) {\n            int count =\
    \ 0;\n            std::uint64_t mask = 1;\n            for (int i = left + 1;\
    \ i < right; ++i) {\n                count += std::popcount(_recent[i] & mask);\n\
    \                mask = (mask << 1) | 1;\n            }\n            return count;\n\
    \        }\n        int a = left / _block_size, b = (right - 1) / _block_size;\n\
    \        if (a == b) {\n            int omitted = left - a * _block_size;\n  \
    \          if (omitted == 0) return _prefix[right - 1];\n            if (right\
    \ == block_end(a)) return _suffix[left];\n            long long result = _prefix[right\
    \ - 1] - _prefix[left - 1];\n            for (int j = left; j < right; ++j) {\n\
    \                result -= omitted - local_less(left, _local_rank[j]);\n     \
    \       }\n            return result;\n        }\n\n        int s = (a + 1) *\
    \ _block_size, t = b * _block_size;\n        long long result = _full[index(a\
    \ + 1, b)] + _suffix[left] + _prefix[right - 1];\n        if (s < t) {\n     \
    \       for (int i = left; i < s; ++i) {\n                result += _boundary[b].rank1(_rank[i])\
    \ - _boundary[a + 1].rank1(_rank[i]);\n            }\n            for (int j =\
    \ t; j < right; ++j) {\n                result += (t - s) - (_boundary[b].rank1(_rank[j])\
    \ - _boundary[a + 1].rank1(_rank[j]));\n            }\n        }\n        // Merge\
    \ the two sorted blocks, skipping positions outside the query.\n        int j\
    \ = t, smaller = 0, end = block_end(b);\n        for (int i = a * _block_size;\
    \ i < s; ++i) {\n            int pos = _order[i];\n            if (pos < left)\
    \ continue;\n            while (j < end && _rank[_order[j]] < _rank[pos]) {\n\
    \                smaller += _order[j++] < right;\n            }\n            result\
    \ += smaller;\n        }\n        return result;\n    }\n\n    long long inversion_count(int\
    \ left, int right) const {\n        return query(left, right);\n    }\n};\n\n\
    }  // namespace m1une::ds\n\n#endif  // M1UNE_DS_RANGE_QUERY_RANGE_INVERSION_COUNT_HPP\n"
  dependsOn:
  - ds/detail/wavelet_matrix_bit_vector.hpp
  isVerificationFile: false
  path: ds/range_query/range_inversion_count.hpp
  requiredBy: []
  timestamp: '2026-12-24 23:54:53+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/range_query/range_inversion_count.test.cpp
documentation_of: ds/range_query/range_inversion_count.hpp
layout: document
title: Static Range Inversion Count
---

## Overview

`RangeInversionCount<T>` preprocesses a static array and answers inversion
counts for arbitrary subarrays.

For a query `[left, right)`, it returns the number of pairs `(i, j)` satisfying

$$
\mathrm{left}\le i<j<\mathrm{right}
\quad\text{and}\quad
a_i>a_j.
$$

Equal values are not inversions.

## Complexity

| Operation | Complexity |
| --- | --- |
| Construction | $O(N\sqrt N)$ time |
| `query(left, right)` | $O(\sqrt N)$ |

Values require a strict weak ordering under `<`. The length must fit in `int`.
The structure uses $O(N + N\sqrt N / 64)$ machine words with packed 64-bit
masks. Construction also uses $O(N)$ temporary words.

## How It Works

Assign a unique rank to each position by sorting on value, breaking ties by
index. This preserves the order of equal elements. Split the array into
blocks of size $\Theta(\sqrt N)$.

* A triangular table stores inversion counts for consecutive complete blocks.
* At each block boundary a bitvector marks all ranks to its left. Subtracting
  two prefix ranks counts elements smaller than a given rank in complete
  blocks.
* Each block stores its indices in rank order, prefix and suffix inversion
  counts, and local rank masks. These handle the two partial blocks with one
  merge, or subtract the omitted prefix for a range inside a single block.

Each element also stores a 64-bit mask of inversions with the previous
64 positions. A query spanning up to 65 elements uses one population count
per position, even when it crosses a block boundary.

## Methods

| Method | Complexity | Description |
| --- | --- | --- |
| `RangeInversionCount()` | $O(1)$ | Constructs an empty structure. |
| `explicit RangeInversionCount(const std::vector<T>& values)` | $O(N\sqrt N)$ | Builds the static structure. |
| `long long query(int left, int right) const` | $O(\sqrt N)$ | Returns inversions in `[left, right)`. |
| `long long inversion_count(int left, int right) const` | $O(\sqrt N)$ | Alias of `query`. |
| `int size() const` | $O(1)$ | Returns the array size. |
| `bool empty() const` | $O(1)$ | Returns whether the array is empty. |
| `int block_size() const` | $O(1)$ | Returns the selected decomposition block size. |

## Example

```cpp
#include "ds/range_query/range_inversion_count.hpp"

#include <iostream>
#include <vector>

int main() {
    std::vector<int> values = {3, 1, 4, 1, 5};
    m1une::ds::RangeInversionCount<int> inversions(values);

    std::cout << inversions.query(0, 5) << "\n"; // 3
    std::cout << inversions.query(1, 4) << "\n"; // 1
}
```
