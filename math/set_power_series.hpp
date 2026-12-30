#ifndef M1UNE_MATH_SET_POWER_SERIES_HPP
#define M1UNE_MATH_SET_POWER_SERIES_HPP 1

#include <algorithm>
#include <bit>
#include <cassert>
#include <cstddef>
#include <iterator>
#include <utility>
#include <vector>

#include "subset_convolution.hpp"

namespace m1une {
namespace math {

namespace set_power_series_detail {

inline bool is_power_of_two(std::size_t size) {
    return size != 0 && (size & (size - 1)) == 0;
}

template <class T>
std::vector<T> divide(
    const std::vector<T>& numerator,
    const std::vector<T>& denominator
) {
    assert(numerator.size() == denominator.size());
    assert(is_power_of_two(numerator.size()));
    assert(denominator[0] != T{});

    const std::size_t size = numerator.size();
    const int bit_count = std::countr_zero(size);
    const std::size_t rank_count = std::size_t(bit_count) + 1;
    std::vector<T> denominator_ranked(size * rank_count);
    std::vector<T> quotient_ranked(size * rank_count);

    for (std::size_t mask = 0; mask < size; mask++) {
        std::size_t rank = std::popcount(mask);
        denominator_ranked[mask * rank_count + rank] = denominator[mask];
    }
    for (std::size_t bit = 1; bit < size; bit <<= 1) {
        for (std::size_t mask = 0; mask < size; mask++) {
            if ((mask & bit) == 0) continue;
            std::size_t source_mask = mask ^ bit;
            std::size_t source = source_mask * rank_count;
            std::size_t destination = mask * rank_count;
            std::size_t rank_limit = std::popcount(source_mask);
            for (std::size_t rank = 0; rank <= rank_limit; rank++) {
                denominator_ranked[destination + rank] +=
                    denominator_ranked[source + rank];
            }
        }
    }

    const T inverse_constant = T(1) / denominator[0];
    std::vector<T> transformed_product(size);
    std::vector<T> quotient(size);
    for (int rank = 0; rank <= bit_count; rank++) {
        std::fill(
            transformed_product.begin(),
            transformed_product.end(),
            T{}
        );
        for (std::size_t mask = 0; mask < size; mask++) {
            std::size_t offset = mask * rank_count;
            for (int left_rank = 0; left_rank <= rank; left_rank++) {
                transformed_product[mask] +=
                    denominator_ranked[offset + left_rank] *
                    quotient_ranked[offset + rank - left_rank];
            }
        }

        for (std::size_t bit = 1; bit < size; bit <<= 1) {
            for (std::size_t mask = 0; mask < size; mask++) {
                if (mask & bit) {
                    transformed_product[mask] -=
                        transformed_product[mask ^ bit];
                }
            }
        }

        for (std::size_t mask = 0; mask < size; mask++) {
            if (int(std::popcount(mask)) != rank) continue;
            quotient[mask] =
                (numerator[mask] - transformed_product[mask]) *
                inverse_constant;
            quotient_ranked[mask * rank_count + rank] = quotient[mask];
        }

        for (std::size_t bit = 1; bit < size; bit <<= 1) {
            for (std::size_t mask = 0; mask < size; mask++) {
                if (mask & bit) {
                    quotient_ranked[mask * rank_count + rank] +=
                        quotient_ranked[(mask ^ bit) * rank_count + rank];
                }
            }
        }
    }
    return quotient;
}

template <class T>
std::vector<T> normalized_power(std::vector<T> series, T exponent) {
    assert(is_power_of_two(series.size()));
    assert(series[0] == T(1));
    std::vector<T> logarithm(series.size());
    logarithm[0] = T{};
    for (std::size_t half = 1; half < series.size(); half <<= 1) {
        std::vector<T> low(series.begin(), series.begin() + half);
        std::vector<T> high(
            series.begin() + half,
            series.begin() + 2 * half
        );
        std::vector<T> next = divide(high, low);
        std::move(next.begin(), next.end(), logarithm.begin() + half);
    }
    for (T& value : logarithm) value *= exponent;

    std::vector<T> result(1, T(1));
    result.reserve(series.size());
    for (std::size_t half = 1; half < series.size(); half <<= 1) {
        std::vector<T> high(
            logarithm.begin() + half,
            logarithm.begin() + 2 * half
        );
        std::vector<T> next = subset_convolution(std::move(high), result);
        result.insert(
            result.end(),
            std::make_move_iterator(next.begin()),
            std::make_move_iterator(next.end())
        );
    }
    return result;
}

}  // namespace set_power_series_detail

// Returns numerator / denominator under subset convolution.
template <class T>
std::vector<T> set_power_series_divide(
    const std::vector<T>& numerator,
    const std::vector<T>& denominator
) {
    return set_power_series_detail::divide(numerator, denominator);
}

template <class T>
std::vector<T> set_power_series_inverse(const std::vector<T>& series) {
    assert(set_power_series_detail::is_power_of_two(series.size()));
    std::vector<T> identity(series.size());
    identity[0] = T(1);
    return set_power_series_divide(identity, series);
}

template <class T>
std::vector<T> set_power_series_exp(const std::vector<T>& series) {
    assert(set_power_series_detail::is_power_of_two(series.size()));
    assert(series[0] == T{});
    std::vector<T> result(1, T(1));
    result.reserve(series.size());
    for (std::size_t half = 1; half < series.size(); half <<= 1) {
        std::vector<T> high(
            series.begin() + half,
            series.begin() + 2 * half
        );
        std::vector<T> next = subset_convolution(std::move(high), result);
        result.insert(
            result.end(),
            std::make_move_iterator(next.begin()),
            std::make_move_iterator(next.end())
        );
    }
    return result;
}

template <class T>
std::vector<T> set_power_series_log(const std::vector<T>& series) {
    assert(set_power_series_detail::is_power_of_two(series.size()));
    assert(series[0] == T(1));
    std::vector<T> result(series.size());
    for (std::size_t half = 1; half < series.size(); half <<= 1) {
        std::vector<T> low(series.begin(), series.begin() + half);
        std::vector<T> high(
            series.begin() + half,
            series.begin() + 2 * half
        );
        std::vector<T> next = set_power_series_divide(high, low);
        std::move(next.begin(), next.end(), result.begin() + half);
    }
    return result;
}

template <class T>
std::vector<T> set_power_series_pow(
    const std::vector<T>& series,
    long long exponent
) {
    return set_power_series_detail::normalized_power(
        series,
        T(exponent)
    );
}

template <class T>
std::vector<T> set_power_series_sqrt(const std::vector<T>& series) {
    return set_power_series_detail::normalized_power(
        series,
        T(1) / T(2)
    );
}

// Evaluate an ordinary polynomial at a set series. Derivatives above order
// n cannot contribute because a product of n+1 nonconstant terms vanishes.
template <class T>
std::vector<T> set_power_series_compose(
    const std::vector<T>& polynomial, const std::vector<T>& series
) {
    assert(set_power_series_detail::is_power_of_two(series.size()));
    if (polynomial.empty()) return std::vector<T>(series.size());
    const int n = std::countr_zero(series.size());
    const int degree = int(std::min<std::size_t>(n, polynomial.size() - 1));
    std::vector<T> shifted(degree + 1);
    if (series[0] == T{}) {
        std::copy_n(polynomial.begin(), degree + 1, shifted.begin());
    } else {
        // Truncated Horner evaluation of f(c+x), including high outer terms.
        for (auto it = polynomial.rbegin(); it != polynomial.rend(); ++it) {
            for (int j = degree; j > 0; --j) {
                shifted[j] = shifted[j] * series[0] + shifted[j - 1];
            }
            shifted[0] = shifted[0] * series[0] + *it;
        }
    }

    std::vector<std::vector<T>> derivatives(degree + 1);
    T factorial = 1;
    for (int j = 0; j <= degree; ++j) {
        if (j) factorial *= T(j);
        derivatives[j].push_back(shifted[j] * factorial);
    }
    // f^(j)(a + x_i b) = f^(j)(a) + x_i b f^(j+1)(a).
    for (int i = 0; i < n; ++i) {
        const std::size_t half = std::size_t(1) << i;
        std::vector<T> high(series.begin() + half, series.begin() + 2 * half);
        for (int j = 0; j <= std::min(degree, n - i - 1); ++j) {
            auto& row = derivatives[j];
            if (j == degree) {
                row.resize(2 * half);
            } else {
                auto next = subset_convolution(high, derivatives[j + 1]);
                row.insert(row.end(), next.begin(), next.end());
            }
        }
    }
    return std::move(derivatives[0]);
}

// Return the dot products of weights with series^k, 0 <= k < count.
template <class T>
std::vector<T> set_power_series_power_projection(
    const std::vector<T>& series, std::vector<T> weights, int count
) {
    assert(set_power_series_detail::is_power_of_two(series.size()));
    assert(weights.size() == series.size() && count >= 0);
    if (!count) return {};
    const int n = std::countr_zero(series.size());
    const int degree = std::min(n, count - 1);
    std::vector<std::vector<T>> rows(degree + 1);
    rows[0] = std::move(weights);
    // Transpose each derivative update in reverse order. Complementing
    // every mask before and after a subset product transposes it.
    for (int i = n - 1; i >= 0; --i) {
        const std::size_t half = std::size_t(1) << i;
        std::vector<T> high(series.begin() + half, series.begin() + 2 * half);
        for (int j = std::min(degree, n - 1 - i); j >= 0; --j) {
            auto& row = rows[j];
            if (j < degree) {
                std::vector<T> top(row.rbegin(), row.rbegin() + half);
                auto next = subset_convolution(high, std::move(top));
                auto& dest = rows[j + 1];
                if (dest.empty()) dest.resize(half);
                for (std::size_t mask = 0; mask < half; ++mask) {
                    dest[mask] += next[half - 1 - mask];
                }
            }
            row.resize(half);
        }
    }
    std::vector<T> answer(count);
    if (series[0] == T{}) {
        T factorial = 1;
        for (int j = 0; j <= degree; ++j) {
            if (j) factorial *= T(j);
            answer[j] = rows[j][0] * factorial;
        }
        return answer;
    }
    // The j-th derivative of x^k at c evolves by the product rule.
    std::vector<T> derivative(degree + 1);
    derivative[0] = 1;
    for (int k = 0; k < count; ++k) {
        for (int j = std::min(k, degree); j >= 0; --j) {
            answer[k] += rows[j][0] * derivative[j];
        }
        for (int j = std::min(k + 1, degree); j > 0; --j) {
            derivative[j] = series[0] * derivative[j] + T(j) * derivative[j - 1];
        }
        derivative[0] *= series[0];
    }
    return answer;
}

// Special case for the coefficient of the full set.
template <class T>
std::vector<T> set_power_series_power_projection(const std::vector<T>& series, int count) {
    assert(set_power_series_detail::is_power_of_two(series.size()));
    std::vector<T> weights(series.size());
    weights.back() = T(1);
    return set_power_series_power_projection(series, std::move(weights), count);
}

}  // namespace math
}  // namespace m1une

#endif  // M1UNE_MATH_SET_POWER_SERIES_HPP
