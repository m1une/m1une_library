#ifndef M1UNE_UTILITIES_DETAIL_BIT_SHIFT_HPP
#define M1UNE_UTILITIES_DETAIL_BIT_SHIFT_HPP 1

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <limits>
#include <type_traits>
#include <vector>

namespace m1une {
namespace utilities {
namespace detail {

// Shift packed unsigned words in place. The caller masks the last word.
// An optional callback observes only newly set bits of an OR shift.
template <bool Merge, class Word, class OnNew = std::nullptr_t>
void shift_left_blocks(std::vector<Word>& blocks, int k, OnNew on_new = nullptr) {
    constexpr int width = std::numeric_limits<Word>::digits;
    assert(k >= 0);
    const std::size_t offset = k / width;
    const int shift = k % width;
    assert(offset <= blocks.size());
    // Descending writes preserve every source, including when offset == 0.
    for (std::size_t i = blocks.size(); i > offset;) {
        const std::size_t src = --i - offset;
        Word value = blocks[src] << shift;
        if (shift && src) value |= blocks[src - 1] >> (width - shift);
        if constexpr (Merge) {
            if constexpr (!std::is_same_v<OnNew, std::nullptr_t>) {
                const Word fresh = value & ~blocks[i];
                if (fresh) on_new(i, fresh);
            }
            blocks[i] |= value;
        } else {
            blocks[i] = value;
        }
    }
    if constexpr (!Merge) std::fill_n(blocks.begin(), offset, Word(0));
}

}  // namespace detail
}  // namespace utilities
}  // namespace m1une

#endif  // M1UNE_UTILITIES_DETAIL_BIT_SHIFT_HPP
