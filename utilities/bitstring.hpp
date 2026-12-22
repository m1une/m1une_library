#ifndef M1UNE_UTILITIES_BITSTRING_HPP
#define M1UNE_UTILITIES_BITSTRING_HPP 1

#include <cassert>
#include <concepts>
#include <limits>
#include <string>
#include <type_traits>

namespace m1une::utilities {

// Most significant bit first. A fixed width selects low bits and extends
// the sign when necessary. The default preserves the input type for negatives.
template <class Integer>
requires (std::integral<Integer> || std::same_as<Integer, __int128_t> ||
          std::same_as<Integer, __uint128_t>)
std::string to_bitstring(Integer value, int width = -1) {
    assert(width >= -1);
    using Word = std::conditional_t<(sizeof(Integer) <= 8), unsigned long long, __uint128_t>;
    Word bits = static_cast<Word>(value);
    const bool negative = std::numeric_limits<Integer>::is_signed && value < 0;
    if (width < 0) {
        if (negative) {
            width = std::numeric_limits<Integer>::digits + 1;
        } else {
            width = 1;
            for (Word rest = bits; rest > 1; rest >>= 1) ++width;
        }
    }

    std::string result(width, negative ? '1' : '0');
    for (int i = width; i > 0 && bits != 0; bits >>= 1) {
        result[--i] = char('0' + (bits & 1));
    }
    return result;
}

}  // namespace m1une::utilities

#endif  // M1UNE_UTILITIES_BITSTRING_HPP
