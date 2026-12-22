#ifndef M1UNE_DS_DETAIL_WAVELET_MATRIX_BIT_VECTOR_HPP
#define M1UNE_DS_DETAIL_WAVELET_MATRIX_BIT_VECTOR_HPP 1

#include <bit>
#include <cstddef>
#include <cstdint>
#include <vector>

#if defined(__AVX2__) || defined(__BMI2__)
#include <immintrin.h>
#endif

namespace m1une {
namespace ds {
namespace detail {

struct WaveletMatrixBitVector {
    std::vector<std::uint64_t> bits;
    std::vector<int> prefix;

    WaveletMatrixBitVector() = default;

    explicit WaveletMatrixBitVector(int n)
        : bits(((std::size_t(n) + 63) >> 6) + 1, 0),
          prefix(bits.size(), 0) {}

    // Pack one bit from each of at most 64 keys, lowest index first.
    template <class Word>
    static std::uint64_t extract_bits(
        const Word* values,
        int count,
        int shift
    ) {
        std::uint64_t result = 0;
        int i = 0;
#if defined(__AVX2__)
        if constexpr (sizeof(Word) == 8) {
            __m128i left = _mm_cvtsi32_si128(63 - shift);
            for (; i + 4 <= count; i += 4) {
                __m256i data = _mm256_loadu_si256(
                    reinterpret_cast<const __m256i*>(values + i)
                );
                data = _mm256_sll_epi64(data, left);
                int mask = _mm256_movemask_pd(_mm256_castsi256_pd(data));
                result |= std::uint64_t(mask) << i;
            }
        } else if constexpr (sizeof(Word) == 4) {
            __m128i left = _mm_cvtsi32_si128(31 - shift);
            for (; i + 8 <= count; i += 8) {
                __m256i data = _mm256_loadu_si256(
                    reinterpret_cast<const __m256i*>(values + i)
                );
                data = _mm256_sll_epi32(data, left);
                int mask = _mm256_movemask_ps(_mm256_castsi256_ps(data));
                result |= std::uint64_t(mask) << i;
            }
        }
#endif
        for (; i < count; i++) {
            result |= std::uint64_t((values[i] >> shift) & Word(1))
                      << i;
        }
        return result;
    }

    void build() {
        for (std::size_t i = 0; i + 1 < bits.size(); i++) {
            prefix[i + 1] = prefix[i] + std::popcount(bits[i]);
        }
    }

    bool get(int p) const {
        return (bits[std::size_t(p) >> 6] >> (p & 63)) & 1;
    }

    int rank1(int r) const {
        std::size_t word = std::size_t(r) >> 6;
        int offset = r & 63;
        int result = prefix[word];
#if defined(__BMI2__)
        result += std::popcount(
            _bzhi_u64(bits[word], static_cast<unsigned int>(offset))
        );
#else
        if (offset != 0) {
            result += std::popcount(
                bits[word] & ((std::uint64_t(1) << offset) - 1)
            );
        }
#endif
        return result;
    }
};

}  // namespace detail
}  // namespace ds
}  // namespace m1une

#endif  // M1UNE_DS_DETAIL_WAVELET_MATRIX_BIT_VECTOR_HPP
