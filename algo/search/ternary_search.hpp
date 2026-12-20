#ifndef M1UNE_ALGO_SEARCH_TERNARY_SEARCH_HPP
#define M1UNE_ALGO_SEARCH_TERNARY_SEARCH_HPP 1

#include <cassert>
#include <cmath>
#include <concepts>
#include <numeric>
#include <type_traits>

namespace m1une {
namespace algo {

template <std::integral Int, class F>
Int ternary_search_argmin(Int left, Int right, F f) {
    assert(left < right);
    using UInt = std::make_unsigned_t<Int>;
    while (true) {
        const UInt width = UInt(UInt(right) - UInt(left));
        if (width <= 3) break;
        const Int third = Int(width / 3);
        const Int middle_left = left + third;
        const Int middle_right = right - third;
        if (f(middle_right) < f(middle_left)) {
            left = middle_left + 1;
        } else {
            right = middle_right;
        }
    }

    Int best = left;
    auto best_value = f(best);
    for (Int x = left + 1; x < right; ++x) {
        auto value = f(x);
        if (value < best_value) {
            best = x;
            best_value = value;
        }
    }
    return best;
}

template <std::integral Int, class F>
Int ternary_search_argmax(Int left, Int right, F f) {
    assert(left < right);
    using UInt = std::make_unsigned_t<Int>;
    while (true) {
        const UInt width = UInt(UInt(right) - UInt(left));
        if (width <= 3) break;
        const Int third = Int(width / 3);
        const Int middle_left = left + third;
        const Int middle_right = right - third;
        if (f(middle_left) < f(middle_right)) {
            left = middle_left + 1;
        } else {
            right = middle_right;
        }
    }

    Int best = left;
    auto best_value = f(best);
    for (Int x = left + 1; x < right; ++x) {
        auto value = f(x);
        if (best_value < value) {
            best = x;
            best_value = value;
        }
    }
    return best;
}

template <class F>
double real_ternary_search_argmin(double left, double right, F f, int iterations = 100) {
    assert(left <= right);
    assert(0 <= iterations);
    for (int i = 0; i < iterations; ++i) {
        const double middle_left = std::lerp(left, right, 1.0 / 3.0);
        const double middle_right = std::lerp(right, left, 1.0 / 3.0);
        if (f(middle_right) < f(middle_left)) {
            left = middle_left;
        } else {
            right = middle_right;
        }
    }
    return std::midpoint(left, right);
}

template <class F>
double real_ternary_search_argmax(double left, double right, F f, int iterations = 100) {
    assert(left <= right);
    assert(0 <= iterations);
    for (int i = 0; i < iterations; ++i) {
        const double middle_left = std::lerp(left, right, 1.0 / 3.0);
        const double middle_right = std::lerp(right, left, 1.0 / 3.0);
        if (f(middle_left) < f(middle_right)) {
            left = middle_left;
        } else {
            right = middle_right;
        }
    }
    return std::midpoint(left, right);
}

}  // namespace algo
}  // namespace m1une

#endif  // M1UNE_ALGO_SEARCH_TERNARY_SEARCH_HPP
