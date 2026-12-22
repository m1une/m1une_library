#ifndef M1UNE_MONOID_GCD_HPP
#define M1UNE_MONOID_GCD_HPP 1

#include <cassert>
#include <limits>
#include <numeric>
#include <type_traits>

namespace m1une {
namespace monoid {

// Monoid for Greatest Common Divisor (Range GCD).
template <typename T>
struct Gcd {
    static_assert(std::is_integral_v<T> && !std::is_same_v<T, bool>);
    using value_type = T;
    static constexpr bool commutative = true;

    // The identity element for GCD is 0.
    static constexpr T id() {
        return T(0);
    }

    // Normalize signed inputs before storing them as monoid elements.
    static constexpr T make(T value) {
        if constexpr (std::is_signed_v<T>) {
            assert(value != std::numeric_limits<T>::lowest());
            if (value < 0) return -value;
        }
        return value;
    }

    // The monoid domain consists of nonnegative integers.
    static constexpr T op(const T& a, const T& b) {
        return std::gcd(a, b);
    }
};

}  // namespace monoid
}  // namespace m1une

#endif  // M1UNE_MONOID_GCD_HPP
