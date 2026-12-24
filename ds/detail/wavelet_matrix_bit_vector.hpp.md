---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/library.cpp
    title: benchmarks/library.cpp
  - icon: ':warning:'
    path: benchmarks/library.cpp
    title: benchmarks/library.cpp
  - icon: ':heavy_check_mark:'
    path: ds/range_query/merge_sort_tree.hpp
    title: Merge Sort Tree
  - icon: ':heavy_check_mark:'
    path: ds/range_query/range_inversion_count.hpp
    title: Static Range Inversion Count
  - icon: ':heavy_check_mark:'
    path: ds/range_query/range_lis_query.hpp
    title: Static Range LIS Query
  - icon: ':heavy_check_mark:'
    path: ds/range_query/static_range_count_distinct.hpp
    title: Static Range Count Distinct
  - icon: ':heavy_check_mark:'
    path: ds/range_query/static_rectangle_count.hpp
    title: Static Rectangle Count
  - icon: ':heavy_check_mark:'
    path: ds/range_query/static_rectangle_sum.hpp
    title: Static Rectangle Sum
  - icon: ':heavy_check_mark:'
    path: ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.hpp
    title: Offline Point Update Wavelet Matrix with Sums
  - icon: ':heavy_check_mark:'
    path: ds/wavelet_matrix/wavelet_matrix.hpp
    title: Wavelet Matrix
  - icon: ':heavy_check_mark:'
    path: ds/wavelet_matrix/wavelet_matrix_2d.hpp
    title: Wavelet Matrix 2D
  - icon: ':heavy_check_mark:'
    path: ds/wavelet_matrix/wavelet_matrix_sum.hpp
    title: Wavelet Matrix with Sums
  - icon: ':heavy_check_mark:'
    path: string/all.hpp
    title: String Algorithms Bundle
  - icon: ':heavy_check_mark:'
    path: string/substring_search.hpp
    title: Substring Search in a Text Interval
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/ds/range_query/merge_sort_tree.test.cpp
    title: verify/ds/range_query/merge_sort_tree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/range_query/merge_sort_tree_sum.test.cpp
    title: verify/ds/range_query/merge_sort_tree_sum.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/range_query/range_inversion_count.test.cpp
    title: verify/ds/range_query/range_inversion_count.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/range_query/range_lis_query.test.cpp
    title: verify/ds/range_query/range_lis_query.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/range_query/static_range_count_distinct.test.cpp
    title: verify/ds/range_query/static_range_count_distinct.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/range_query/static_rectangle_count.test.cpp
    title: verify/ds/range_query/static_rectangle_count.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/range_query/static_rectangle_sum.test.cpp
    title: verify/ds/range_query/static_rectangle_sum.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.test.cpp
    title: verify/ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/wavelet_matrix/wavelet_matrix.test.cpp
    title: verify/ds/wavelet_matrix/wavelet_matrix.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/wavelet_matrix/wavelet_matrix_2d.test.cpp
    title: verify/ds/wavelet_matrix/wavelet_matrix_2d.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/wavelet_matrix/wavelet_matrix_sum.test.cpp
    title: verify/ds/wavelet_matrix/wavelet_matrix_sum.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/string/string_algorithms.test.cpp
    title: verify/string/string_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/string/substring_search.test.cpp
    title: verify/string/substring_search.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"ds/detail/wavelet_matrix_bit_vector.hpp\"\n\n\n\n#include\
    \ <bit>\n#include <cstddef>\n#include <cstdint>\n#include <vector>\n\n#if defined(__AVX2__)\
    \ || defined(__BMI2__)\n#include <immintrin.h>\n#endif\n\nnamespace m1une {\n\
    namespace ds {\nnamespace detail {\n\nstruct WaveletMatrixBitVector {\n    std::vector<std::uint64_t>\
    \ bits;\n    std::vector<int> prefix;\n\n    WaveletMatrixBitVector() = default;\n\
    \n    explicit WaveletMatrixBitVector(int n)\n        : bits(((std::size_t(n)\
    \ + 63) >> 6) + 1, 0),\n          prefix(bits.size(), 0) {}\n\n    // Pack one\
    \ bit from each of at most 64 keys, lowest index first.\n    template <class Word>\n\
    \    static std::uint64_t extract_bits(\n        const Word* values,\n       \
    \ int count,\n        int shift\n    ) {\n        std::uint64_t result = 0;\n\
    \        int i = 0;\n#if defined(__AVX2__)\n        if constexpr (sizeof(Word)\
    \ == 8) {\n            __m128i left = _mm_cvtsi32_si128(63 - shift);\n       \
    \     for (; i + 4 <= count; i += 4) {\n                __m256i data = _mm256_loadu_si256(\n\
    \                    reinterpret_cast<const __m256i*>(values + i)\n          \
    \      );\n                data = _mm256_sll_epi64(data, left);\n            \
    \    int mask = _mm256_movemask_pd(_mm256_castsi256_pd(data));\n             \
    \   result |= std::uint64_t(mask) << i;\n            }\n        } else if constexpr\
    \ (sizeof(Word) == 4) {\n            __m128i left = _mm_cvtsi32_si128(31 - shift);\n\
    \            for (; i + 8 <= count; i += 8) {\n                __m256i data =\
    \ _mm256_loadu_si256(\n                    reinterpret_cast<const __m256i*>(values\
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
    \ detail\n}  // namespace ds\n}  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_DS_DETAIL_WAVELET_MATRIX_BIT_VECTOR_HPP\n#define M1UNE_DS_DETAIL_WAVELET_MATRIX_BIT_VECTOR_HPP\
    \ 1\n\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <vector>\n\
    \n#if defined(__AVX2__) || defined(__BMI2__)\n#include <immintrin.h>\n#endif\n\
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
    \ detail\n}  // namespace ds\n}  // namespace m1une\n\n#endif  // M1UNE_DS_DETAIL_WAVELET_MATRIX_BIT_VECTOR_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: ds/detail/wavelet_matrix_bit_vector.hpp
  requiredBy:
  - ds/range_query/merge_sort_tree.hpp
  - ds/range_query/static_range_count_distinct.hpp
  - ds/range_query/range_lis_query.hpp
  - ds/range_query/range_inversion_count.hpp
  - ds/range_query/static_rectangle_sum.hpp
  - ds/range_query/static_rectangle_count.hpp
  - ds/wavelet_matrix/wavelet_matrix_2d.hpp
  - ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.hpp
  - ds/wavelet_matrix/wavelet_matrix.hpp
  - ds/wavelet_matrix/wavelet_matrix_sum.hpp
  - benchmarks/library.cpp
  - benchmarks/library.cpp
  - string/substring_search.hpp
  - string/all.hpp
  timestamp: '2026-12-22 20:41:11+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/range_query/merge_sort_tree_sum.test.cpp
  - verify/ds/range_query/merge_sort_tree.test.cpp
  - verify/ds/range_query/static_rectangle_count.test.cpp
  - verify/ds/range_query/range_inversion_count.test.cpp
  - verify/ds/range_query/static_range_count_distinct.test.cpp
  - verify/ds/range_query/static_rectangle_sum.test.cpp
  - verify/ds/range_query/range_lis_query.test.cpp
  - verify/ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.test.cpp
  - verify/ds/wavelet_matrix/wavelet_matrix_2d.test.cpp
  - verify/ds/wavelet_matrix/wavelet_matrix_sum.test.cpp
  - verify/ds/wavelet_matrix/wavelet_matrix.test.cpp
  - verify/string/string_algorithms.test.cpp
  - verify/string/substring_search.test.cpp
documentation_of: ds/detail/wavelet_matrix_bit_vector.hpp
layout: document
redirect_from:
- /library/ds/detail/wavelet_matrix_bit_vector.hpp
- /library/ds/detail/wavelet_matrix_bit_vector.hpp.html
title: ds/detail/wavelet_matrix_bit_vector.hpp
---
