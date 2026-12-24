---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/detail/wavelet_matrix_bit_vector.hpp
    title: ds/detail/wavelet_matrix_bit_vector.hpp
  - icon: ':heavy_check_mark:'
    path: ds/wavelet_matrix/wavelet_matrix.hpp
    title: Wavelet Matrix
  - icon: ':heavy_check_mark:'
    path: utilities/compressor.hpp
    title: Compressor
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/ds/range_query/static_range_count_distinct.test.cpp
    title: verify/ds/range_query/static_range_count_distinct.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"ds/range_query/static_range_count_distinct.hpp\"\n\n\n\n\
    #line 1 \"utilities/compressor.hpp\"\n\n\n\n#include <algorithm>\n#include <cassert>\n\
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
    \n}  // namespace utilities\n}  // namespace m1une\n\n\n#line 1 \"ds/wavelet_matrix/wavelet_matrix.hpp\"\
    \n\n\n\n#line 5 \"ds/wavelet_matrix/wavelet_matrix.hpp\"\n#include <bit>\n#line\
    \ 7 \"ds/wavelet_matrix/wavelet_matrix.hpp\"\n#include <concepts>\n#include <cstdint>\n\
    #include <limits>\n#line 11 \"ds/wavelet_matrix/wavelet_matrix.hpp\"\n#include\
    \ <type_traits>\n#line 14 \"ds/wavelet_matrix/wavelet_matrix.hpp\"\n\n#line 1\
    \ \"ds/detail/wavelet_matrix_bit_vector.hpp\"\n\n\n\n#line 5 \"ds/detail/wavelet_matrix_bit_vector.hpp\"\
    \n#include <cstddef>\n#line 8 \"ds/detail/wavelet_matrix_bit_vector.hpp\"\n\n\
    #if defined(__AVX2__) || defined(__BMI2__)\n#include <immintrin.h>\n#endif\n\n\
    namespace m1une {\nnamespace ds {\nnamespace detail {\n\nstruct WaveletMatrixBitVector\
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
    \ detail\n}  // namespace ds\n}  // namespace m1une\n\n\n#line 16 \"ds/wavelet_matrix/wavelet_matrix.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\n\n// A static wavelet matrix for integral\
    \ values.\ntemplate <std::integral T>\nrequires(!std::same_as<std::remove_cv_t<T>,\
    \ bool>)\nstruct WaveletMatrix {\n    using value_type = T;\n    using unsigned_type\
    \ = std::make_unsigned_t<T>;\n\n   private:\n    static constexpr int value_bit_width\
    \ =\n        std::numeric_limits<unsigned_type>::digits;\n    static constexpr\
    \ unsigned_type sign_mask = [] {\n        if constexpr (std::signed_integral<T>)\
    \ {\n            return unsigned_type(1) << (value_bit_width - 1);\n        }\
    \ else {\n            return unsigned_type(0);\n        }\n    }();\n\n    using\
    \ BitVector = detail::WaveletMatrixBitVector;\n\n    int _n;\n    int _log;\n\
    \    unsigned_type _base;\n    unsigned_type _min_key;\n    unsigned_type _max_key;\n\
    \    std::vector<BitVector> _matrix;\n    std::vector<int> _zero_count;\n\n  \
    \  static unsigned_type encode(T value) {\n        unsigned_type bits;\n     \
    \   if constexpr (std::signed_integral<T>) {\n            bits = std::bit_cast<unsigned_type>(value);\n\
    \        } else {\n            bits = value;\n        }\n        return bits ^\
    \ sign_mask;\n    }\n\n    static T decode(unsigned_type key) {\n        unsigned_type\
    \ bits = key ^ sign_mask;\n        if constexpr (std::signed_integral<T>) {\n\
    \            return std::bit_cast<T>(bits);\n        } else {\n            return\
    \ bits;\n        }\n    }\n\n    bool bit(unsigned_type value, int level) const\
    \ {\n        return (value >> (_log - 1 - level)) & unsigned_type(1);\n    }\n\
    \n    int count_less_encoded(int l, int r, unsigned_type upper) const {\n    \
    \    if (_n == 0 || upper <= _min_key) return 0;\n        if (upper > _max_key)\
    \ return r - l;\n        upper -= _base;\n\n        int result = 0;\n        for\
    \ (int level = 0; level < _log; level++) {\n            int l1 = _matrix[level].rank1(l);\n\
    \            int r1 = _matrix[level].rank1(r);\n            if (bit(upper, level))\
    \ {\n                result += (r - l) - (r1 - l1);\n                l = _zero_count[level]\
    \ + l1;\n                r = _zero_count[level] + r1;\n            } else {\n\
    \                l -= l1;\n                r -= r1;\n            }\n        }\n\
    \        return result;\n    }\n\n   public:\n    WaveletMatrix()\n        : _n(0),\n\
    \          _log(0),\n          _base(0),\n          _min_key(0),\n          _max_key(0)\
    \ {}\n\n    explicit WaveletMatrix(const std::vector<T>& values)\n        : _n(int(values.size())),\n\
    \          _log(0),\n          _base(0),\n          _min_key(0),\n          _max_key(0)\
    \ {\n        std::vector<unsigned_type> current(_n);\n        std::vector<unsigned_type>\
    \ next(_n);\n        for (int i = 0; i < _n; i++) current[i] = encode(values[i]);\n\
    \        if (_n == 0) return;\n\n        _min_key = current[0];\n        _max_key\
    \ = current[0];\n        for (unsigned_type key : current) {\n            if (key\
    \ < _min_key) _min_key = key;\n            if (_max_key < key) _max_key = key;\n\
    \        }\n        // Only rebase the input if doing so eliminates a level. Otherwise\n\
    \        // the low bits already encode offsets from a shared aligned base.\n\
    \        _log = int(std::bit_width(unsigned_type(_max_key - _min_key)));\n   \
    \     if (_log < int(std::bit_width(unsigned_type(_min_key ^ _max_key)))) {\n\
    \            _base = _min_key;\n            for (auto& key : current) key -= _base;\n\
    \        } else if (_log < value_bit_width) {\n            _base = unsigned_type((_min_key\
    \ >> _log) << _log);\n        }\n        _zero_count.assign(_log, 0);\n\n    \
    \    _matrix.reserve(_log);\n        for (int level = 0; level < _log; level++)\
    \ {\n            _matrix.emplace_back(_n);\n            BitVector& bit_vector\
    \ = _matrix.back();\n            int shift = _log - 1 - level;\n            int\
    \ zeros = 0;\n            for (int base = 0; base < _n; base += 64) {\n      \
    \          int count = std::min(64, _n - base);\n                std::uint64_t\
    \ word = BitVector::extract_bits(\n                    current.data() + base,\n\
    \                    count,\n                    shift\n                );\n \
    \               bit_vector.bits[std::size_t(base) >> 6] = word;\n            \
    \    zeros += count - std::popcount(word);\n            }\n            bit_vector.build();\n\
    \n            _zero_count[level] = zeros;\n            int zero_pos = 0;\n   \
    \         int one_pos = zeros;\n            for (int base = 0; base < _n; base\
    \ += 64) {\n                int count = std::min(64, _n - base);\n           \
    \     std::uint64_t ones = bit_vector.bits[std::size_t(base) >> 6];\n        \
    \        std::uint64_t valid = count == 64\n                                 \
    \         ? ~std::uint64_t(0)\n                                          : (std::uint64_t(1)\
    \ << count) - 1;\n                std::uint64_t zeroes = (~ones) & valid;\n  \
    \              while (zeroes != 0) {\n                    int offset = std::countr_zero(zeroes);\n\
    \                    next[zero_pos++] = current[base + offset];\n            \
    \        zeroes &= zeroes - 1;\n                }\n                while (ones\
    \ != 0) {\n                    int offset = std::countr_zero(ones);\n        \
    \            next[one_pos++] = current[base + offset];\n                    ones\
    \ &= ones - 1;\n                }\n            }\n            current.swap(next);\n\
    \        }\n    }\n\n    int size() const {\n        return _n;\n    }\n\n   \
    \ bool empty() const {\n        return _n == 0;\n    }\n\n    T access(int p)\
    \ const {\n        assert(0 <= p && p < _n);\n        unsigned_type key = 0;\n\
    \        for (int level = 0; level < _log; level++) {\n            int ones_before\
    \ = _matrix[level].rank1(p);\n            bool one = _matrix[level].get(p);\n\
    \            if (one) {\n                key |= unsigned_type(1) << (_log - 1\
    \ - level);\n                p = _zero_count[level] + ones_before;\n         \
    \   } else {\n                p -= ones_before;\n            }\n        }\n  \
    \      return decode(unsigned_type(key + _base));\n    }\n\n    T operator[](int\
    \ p) const {\n        return access(p);\n    }\n\n    int rank(T value, int r)\
    \ const {\n        assert(0 <= r && r <= _n);\n        return rank(value, 0, r);\n\
    \    }\n\n    int rank(T value, int l, int r) const {\n        assert(0 <= l &&\
    \ l <= r && r <= _n);\n        unsigned_type key = encode(value);\n        if\
    \ (_n == 0 || key < _min_key || _max_key < key) return 0;\n        key -= _base;\n\
    \        for (int level = 0; level < _log; level++) {\n            int l1 = _matrix[level].rank1(l);\n\
    \            int r1 = _matrix[level].rank1(r);\n            if (bit(key, level))\
    \ {\n                l = _zero_count[level] + l1;\n                r = _zero_count[level]\
    \ + r1;\n            } else {\n                l -= l1;\n                r -=\
    \ r1;\n            }\n        }\n        return r - l;\n    }\n\n    T kth_smallest(int\
    \ l, int r, int k) const {\n        assert(0 <= l && l <= r && r <= _n);\n   \
    \     assert(0 <= k && k < r - l);\n        unsigned_type key = 0;\n        for\
    \ (int level = 0; level < _log; level++) {\n            int l1 = _matrix[level].rank1(l);\n\
    \            int r1 = _matrix[level].rank1(r);\n            int l0 = l - l1;\n\
    \            int r0 = r - r1;\n            int zeros = r0 - l0;\n            if\
    \ (k < zeros) {\n                l = l0;\n                r = r0;\n          \
    \  } else {\n                k -= zeros;\n                key |= unsigned_type(1)\
    \ << (_log - 1 - level);\n                l = _zero_count[level] + l1;\n     \
    \           r = _zero_count[level] + r1;\n            }\n        }\n        return\
    \ decode(unsigned_type(key + _base));\n    }\n\n    T kth_largest(int l, int r,\
    \ int k) const {\n        assert(0 <= l && l <= r && r <= _n);\n        assert(0\
    \ <= k && k < r - l);\n        return kth_smallest(l, r, r - l - 1 - k);\n   \
    \ }\n\n    int range_freq(int l, int r, T upper) const {\n        assert(0 <=\
    \ l && l <= r && r <= _n);\n        return count_less_encoded(l, r, encode(upper));\n\
    \    }\n\n    int range_freq(int l, int r, T lower, T upper) const {\n       \
    \ assert(0 <= l && l <= r && r <= _n);\n        if (upper <= lower) return 0;\n\
    \        return range_freq(l, r, upper) - range_freq(l, r, lower);\n    }\n\n\
    \    std::optional<T> prev_value(int l, int r, T upper) const {\n        assert(0\
    \ <= l && l <= r && r <= _n);\n        int count = range_freq(l, r, upper);\n\
    \        if (count == 0) return std::nullopt;\n        return kth_smallest(l,\
    \ r, count - 1);\n    }\n\n    std::optional<T> next_value(int l, int r, T lower)\
    \ const {\n        assert(0 <= l && l <= r && r <= _n);\n        int count = range_freq(l,\
    \ r, lower);\n        if (count == r - l) return std::nullopt;\n        return\
    \ kth_smallest(l, r, count);\n    }\n};\n\n}  // namespace ds\n}  // namespace\
    \ m1une\n\n\n#line 6 \"ds/range_query/static_range_count_distinct.hpp\"\n\n#line\
    \ 9 \"ds/range_query/static_range_count_distinct.hpp\"\n\nnamespace m1une {\n\
    namespace ds {\n\n// Counts distinct values in static half-open ranges.\ntemplate\
    \ <class T>\nstruct StaticRangeCountDistinct {\n   private:\n    int _n;\n   \
    \ WaveletMatrix<int> _previous;\n\n   public:\n    StaticRangeCountDistinct()\
    \ : _n(0), _previous() {}\n\n    explicit StaticRangeCountDistinct(const std::vector<T>&\
    \ values)\n        : _n(int(values.size())), _previous() {\n        if (_n ==\
    \ 0) return;\n\n        const utilities::Compressor<T> compressed(values);\n \
    \       std::vector<int> last(compressed.size(), -1);\n        std::vector<int>\
    \ previous(_n);\n        for (int i = 0; i < _n; i++) {\n            int rank\
    \ = compressed.lower_bound(values[i]);\n            previous[i] = last[rank];\n\
    \            last[rank] = i;\n        }\n        _previous = WaveletMatrix<int>(previous);\n\
    \    }\n\n    int size() const {\n        return _n;\n    }\n\n    bool empty()\
    \ const {\n        return _n == 0;\n    }\n\n    int query(int left, int right)\
    \ const {\n        assert(0 <= left && left <= right && right <= _n);\n      \
    \  if (left == right) return 0;\n        return _previous.range_freq(left, right,\
    \ left);\n    }\n\n    int count_distinct(int left, int right) const {\n     \
    \   return query(left, right);\n    }\n};\n\n}  // namespace ds\n}  // namespace\
    \ m1une\n\n\n"
  code: "#ifndef M1UNE_DS_RANGE_QUERY_STATIC_RANGE_COUNT_DISTINCT_HPP\n#define M1UNE_DS_RANGE_QUERY_STATIC_RANGE_COUNT_DISTINCT_HPP\
    \ 1\n\n#include \"../../utilities/compressor.hpp\"\n#include \"../wavelet_matrix/wavelet_matrix.hpp\"\
    \n\n#include <cassert>\n#include <vector>\n\nnamespace m1une {\nnamespace ds {\n\
    \n// Counts distinct values in static half-open ranges.\ntemplate <class T>\n\
    struct StaticRangeCountDistinct {\n   private:\n    int _n;\n    WaveletMatrix<int>\
    \ _previous;\n\n   public:\n    StaticRangeCountDistinct() : _n(0), _previous()\
    \ {}\n\n    explicit StaticRangeCountDistinct(const std::vector<T>& values)\n\
    \        : _n(int(values.size())), _previous() {\n        if (_n == 0) return;\n\
    \n        const utilities::Compressor<T> compressed(values);\n        std::vector<int>\
    \ last(compressed.size(), -1);\n        std::vector<int> previous(_n);\n     \
    \   for (int i = 0; i < _n; i++) {\n            int rank = compressed.lower_bound(values[i]);\n\
    \            previous[i] = last[rank];\n            last[rank] = i;\n        }\n\
    \        _previous = WaveletMatrix<int>(previous);\n    }\n\n    int size() const\
    \ {\n        return _n;\n    }\n\n    bool empty() const {\n        return _n\
    \ == 0;\n    }\n\n    int query(int left, int right) const {\n        assert(0\
    \ <= left && left <= right && right <= _n);\n        if (left == right) return\
    \ 0;\n        return _previous.range_freq(left, right, left);\n    }\n\n    int\
    \ count_distinct(int left, int right) const {\n        return query(left, right);\n\
    \    }\n};\n\n}  // namespace ds\n}  // namespace m1une\n\n#endif  // M1UNE_DS_RANGE_QUERY_STATIC_RANGE_COUNT_DISTINCT_HPP\n"
  dependsOn:
  - utilities/compressor.hpp
  - ds/wavelet_matrix/wavelet_matrix.hpp
  - ds/detail/wavelet_matrix_bit_vector.hpp
  isVerificationFile: false
  path: ds/range_query/static_range_count_distinct.hpp
  requiredBy: []
  timestamp: '2026-12-24 23:54:53+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/range_query/static_range_count_distinct.test.cpp
documentation_of: ds/range_query/static_range_count_distinct.hpp
layout: document
title: Static Range Count Distinct
---

## Overview

`StaticRangeCountDistinct<T>` counts the number of distinct values in any
half-open subarray `[left, right)` of a static array.

For every position, the structure records the previous position containing the
same value. A position is the first occurrence of its value inside a query
exactly when its previous occurrence is before `left`. These two-dimensional
counting queries are answered by a wavelet matrix.

## Requirements

`T` must support `<` as a strict weak ordering. Duplicate values and empty
ranges are supported. The input array is not modified.

## Complexity

| Operation | Time | Memory |
| --- | --- | --- |
| Construction | $O(N\log N)$ | $O(N\log N)$ bits |
| Query | $O(\log N)$ | $O(1)$ |

## Methods

| Method | Complexity | Description |
| --- | --- | --- |
| `StaticRangeCountDistinct()` | $O(1)$ | Constructs an empty structure. |
| `explicit StaticRangeCountDistinct(const std::vector<T>& values)` | $O(N\log N)$ | Builds the static structure. |
| `int query(int left, int right) const` | $O(\log N)$ | Counts distinct values in `[left, right)`. |
| `int count_distinct(int left, int right) const` | $O(\log N)$ | Alias of `query`. |
| `int size() const` | $O(1)$ | Returns the array size. |
| `bool empty() const` | $O(1)$ | Returns whether the array is empty. |

## Example

```cpp
#include "ds/range_query/static_range_count_distinct.hpp"

#include <iostream>
#include <vector>

int main() {
    std::vector<int> values = {1, 2, 1, 3, 2};
    m1une::ds::StaticRangeCountDistinct<int> distinct(values);

    std::cout << distinct.query(0, 5) << "\n"; // 3
    std::cout << distinct.query(1, 4) << "\n"; // 3
    std::cout << distinct.query(2, 2) << "\n"; // 0
}
```
