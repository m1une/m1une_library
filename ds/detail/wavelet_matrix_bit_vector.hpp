#ifndef M1UNE_DS_DETAIL_WAVELET_MATRIX_BIT_VECTOR_HPP
#define M1UNE_DS_DETAIL_WAVELET_MATRIX_BIT_VECTOR_HPP 1

#include <bit>
#include <cstddef>
#include <cstdint>
#include <vector>

#if defined(__BMI2__)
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
