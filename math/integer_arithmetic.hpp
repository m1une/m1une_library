#ifndef M1UNE_MATH_INTEGER_ARITHMETIC_HPP
#define M1UNE_MATH_INTEGER_ARITHMETIC_HPP 1

#include <bit>
#include <cassert>
#include <cmath>
#include <concepts>
#include <limits>
#include <optional>
#include <type_traits>

#include "integer_division.hpp"

namespace m1une {
namespace math {

namespace integer_arithmetic_detail {

template <std::integral T>
requires(!std::same_as<std::remove_cv_t<T>, bool>)
constexpr std::optional<T> checked_multiply(T first, T second) {
    constexpr T minimum = std::numeric_limits<T>::min();
    constexpr T maximum = std::numeric_limits<T>::max();

    if constexpr (std::unsigned_integral<T>) {
        if (second != 0 && maximum / second < first) return std::nullopt;
    } else {
        if (0 < first) {
            if (0 < second) {
                if (maximum / second < first) return std::nullopt;
            } else if (second < minimum / first) {
                return std::nullopt;
            }
        } else if (first < 0) {
            if (0 < second) {
                if (first < minimum / second) return std::nullopt;
            } else if (second < maximum / first) {
                return std::nullopt;
            }
        }
    }
    return T(first * second);
}

// U is an unsigned working type with 64 or 128 bits.
template <std::unsigned_integral U>
U runtime_isqrt(U n) {
    using Word = unsigned long long;
    constexpr int bits = std::numeric_limits<U>::digits;
    constexpr U max_root = (U(1) << (bits / 2)) - 1;
    U r = static_cast<U>(std::sqrt(static_cast<double>(n)));

    if constexpr (bits == 128) {
        // A double estimate can miss by thousands near 2^128.
        // Approximate the Newton correction |n - r^2| / (2r) by
        // shifting both operands down 32 bits before a 64-bit division.
        if (r >= (1ULL << 32)) {
            if (r > max_root) r = max_root;
            const U square = r * r;
            const U error = square > n ? square - n : n - square;
            const Word step = Word(error >> 32) / Word(r >> 31);
            r = square > n ? r - step : r + step;
        }
    }
    // The estimate can round up to 2^32 or 2^64.
    while (r > max_root || r * r > n) --r;
    // (r + 1)^2 <= n without overflowing at the largest root.
    while (n - r * r > 2 * r) ++r;
    return r;
}

}  // namespace integer_arithmetic_detail

// Returns floor(sqrt(value)) exactly.
template <std::integral T>
requires(!std::same_as<std::remove_cv_t<T>, bool>)
constexpr T isqrt(T value) {
    if constexpr (std::signed_integral<T>) assert(0 <= value);
    if (value <= 1) return value;

    using Unsigned = std::make_unsigned_t<T>;
    constexpr int bits = std::numeric_limits<Unsigned>::digits;
    if constexpr (bits <= 64 || bits == 128) {
        if (!std::is_constant_evaluated()) {
            using U = std::conditional_t<bits == 128, Unsigned, unsigned long long>;
            return static_cast<T>(integer_arithmetic_detail::runtime_isqrt<U>(value));
        }
    }

    T low = 1;
    T high = value / 2 + 1;
    while (low < high) {
        T middle = low + (high - low + 1) / 2;
        if (middle <= value / middle) {
            low = middle;
        } else {
            high = middle - 1;
        }
    }
    return low;
}

template <std::integral T>
requires(!std::same_as<std::remove_cv_t<T>, bool>)
constexpr T floor_sqrt(T value) {
    return isqrt(value);
}

// Returns ceil(sqrt(value)) exactly.
template <std::integral T>
requires(!std::same_as<std::remove_cv_t<T>, bool>)
constexpr T ceil_sqrt(T value) {
    const T result = isqrt(value);
    // The floor root squared is at most value.
    return result + (result * result != value);
}

// Returns base^exponent, or nullopt when the result does not fit in T.
template <std::integral T, std::unsigned_integral Exponent>
requires(
    !std::same_as<std::remove_cv_t<T>, bool>
    && !std::same_as<std::remove_cv_t<Exponent>, bool>
)
constexpr std::optional<T> checked_ipow(T base, Exponent exponent) {
    T result = 1;
    while (exponent != 0) {
        if (exponent & 1) {
            auto product =
                integer_arithmetic_detail::checked_multiply(result, base);
            if (!product.has_value()) return std::nullopt;
            result = *product;
        }
        exponent >>= 1;
        if (exponent != 0) {
            auto square =
                integer_arithmetic_detail::checked_multiply(base, base);
            if (!square.has_value()) return std::nullopt;
            base = *square;
        }
    }
    return result;
}

// Returns floor(value^(1 / degree)) exactly.
template <std::integral T, std::integral Degree>
requires(
    !std::same_as<std::remove_cv_t<T>, bool>
    && !std::same_as<std::remove_cv_t<Degree>, bool>
)
constexpr T floor_kth_root(T value, Degree degree) {
    if constexpr (std::signed_integral<T>) {
        assert(0 <= value);
        if (value < 0) return T();
    }
    assert(0 < degree);
    if (degree <= 0) return T();
    if (value <= 1 || degree == 1) return value;
    if (degree == 2) return isqrt(value);

    using U = std::make_unsigned_t<T>;
    using UDegree = std::make_unsigned_t<Degree>;
    const U n = static_cast<U>(value);
    const unsigned width = std::bit_width(n);
    if (static_cast<UDegree>(degree) >= width) return T(1);
    const unsigned k = static_cast<unsigned>(degree);
    auto fits = [=](U base) {
        const auto power = checked_ipow(base, k);
        return power && *power <= n;
    };

    // Here 2^k <= n. If n < 4^k, only 2 and 3 are possible.
    if (2 * k >= width) {
        // 3^(2k) > 2^(3k), so this can rule out 3 without a power.
        if (3 * k >= 2 * width) return T(2);
        return fits(3) ? T(3) : T(2);
    }

    if constexpr (std::numeric_limits<U>::digits <= 128) {
        // When the answer is in [4, 7], two integer checks suffice.
        if (!std::is_constant_evaluated() && 3 * k < width) {
            if constexpr (std::numeric_limits<U>::digits <= 64) {
                if (std::has_single_bit(k)) {
                    // Repeated floor square roots give the exact 2^j-th root.
                    for (unsigned d = k; d > 1; d >>= 1) value = isqrt(value);
                    return value;
                }
            }
            const double x = static_cast<double>(n);
            U r = static_cast<U>(k == 3 ? std::cbrt(x) : std::pow(x, 1.0 / k));
            // Correct rounding on either side of a perfect power.
            while (!fits(r)) --r;
            while (fits(r + 1)) ++r;
            return static_cast<T>(r);
        }
    }

    const unsigned root_bits = (width + k - 1) / k;
    U low = U(1) << (root_bits - 1);
    U high = U(1) << root_bits;
    while (high - low > 1) {
        const U middle = low + (high - low) / 2;
        if (fits(middle)) low = middle;
        else high = middle;
    }
    return static_cast<T>(low);
}

template <std::integral T, std::unsigned_integral Exponent>
requires(
    !std::same_as<std::remove_cv_t<T>, bool>
    && !std::same_as<std::remove_cv_t<Exponent>, bool>
)
constexpr std::optional<T> checked_integer_pow(T base, Exponent exponent) {
    return checked_ipow(base, exponent);
}

// Returns base^exponent. The result must be representable by T.
template <std::integral T, std::unsigned_integral Exponent>
requires(
    !std::same_as<std::remove_cv_t<T>, bool>
    && !std::same_as<std::remove_cv_t<Exponent>, bool>
)
constexpr T ipow(T base, Exponent exponent) {
    std::optional<T> result = checked_ipow(base, exponent);
    assert(result.has_value());
    return result.value_or(T());
}

template <std::integral T, std::unsigned_integral Exponent>
requires(
    !std::same_as<std::remove_cv_t<T>, bool>
    && !std::same_as<std::remove_cv_t<Exponent>, bool>
)
constexpr T integer_pow(T base, Exponent exponent) {
    return ipow(base, exponent);
}

}  // namespace math
}  // namespace m1une

#endif  // M1UNE_MATH_INTEGER_ARITHMETIC_HPP
