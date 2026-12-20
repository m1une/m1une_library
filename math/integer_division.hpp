#ifndef M1UNE_MATH_INTEGER_DIVISION_HPP
#define M1UNE_MATH_INTEGER_DIVISION_HPP 1

#include <cassert>
#include <limits>
#include <type_traits>
#include <utility>

namespace m1une {
namespace math {

// The remainder has the sign of the divisor, or is zero.
template <class T>
constexpr std::pair<T, T> floor_divmod(T x, T y) {
    static_assert(std::numeric_limits<T>::is_integer && !std::is_same_v<T, bool>);
    assert(y != 0);
    assert(!(std::numeric_limits<T>::is_signed && x == std::numeric_limits<T>::min() && y == T(-1)));
    T q = x / y, r = x % y;
    if (r != 0 && (r < 0) != (y < 0)) {
        --q;
        r += y;
    }
    return {q, r};
}

template <class T>
constexpr T floor_div(T x, T y) {
    return floor_divmod(x, y).first;
}

template <class T>
constexpr T ceil_div(T x, T y) {
    auto [q, r] = floor_divmod(x, y);
    return q + (r != 0);
}

}  // namespace math
}  // namespace m1une

#endif  // M1UNE_MATH_INTEGER_DIVISION_HPP
