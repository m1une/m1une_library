---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: math/subset_convolution.hpp
    title: Subset Convolution
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: math/all.hpp
    title: Math All
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/math/chromatic_polynomial.test.cpp
    title: verify/math/chromatic_polynomial.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/math/math_algorithms.test.cpp
    title: verify/math/math_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/math/set_power_series_compose.test.cpp
    title: verify/math/set_power_series_compose.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/math/set_power_series_exp.test.cpp
    title: verify/math/set_power_series_exp.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/math/set_power_series_log.test.cpp
    title: verify/math/set_power_series_log.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/math/set_power_series_power_projection.test.cpp
    title: verify/math/set_power_series_power_projection.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"math/set_power_series.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <bit>\n#include <cassert>\n#include <cstddef>\n#include <iterator>\n\
    #include <utility>\n#include <vector>\n\n#line 1 \"math/subset_convolution.hpp\"\
    \n\n\n\n#line 10 \"math/subset_convolution.hpp\"\n\nnamespace m1une {\nnamespace\
    \ math {\n\ntemplate <typename T>\nstd::vector<T> subset_convolution(\n    std::vector<T>\
    \ first,\n    std::vector<T> second\n) {\n    assert(first.size() == second.size());\n\
    \    if (first.empty()) return {};\n    assert((first.size() & (first.size() -\
    \ 1)) == 0);\n\n    const std::size_t size = first.size();\n    const std::size_t\
    \ bit_count = std::countr_zero(size);\n    const std::size_t rank_count = bit_count\
    \ + 1;\n\n    std::vector<T> first_ranked(size * rank_count);\n    std::vector<T>\
    \ second_ranked(size * rank_count);\n    for (std::size_t mask = 0; mask < size;\
    \ ++mask) {\n        const std::size_t rank = std::popcount(mask);\n        first_ranked[mask\
    \ * rank_count + rank] = std::move(first[mask]);\n        second_ranked[mask *\
    \ rank_count + rank] = std::move(second[mask]);\n    }\n\n    for (std::size_t\
    \ bit = 1; bit < size; bit <<= 1) {\n        for (std::size_t mask = 0; mask <\
    \ size; ++mask) {\n            if ((mask & bit) == 0) continue;\n            const\
    \ std::size_t destination = mask * rank_count;\n            const std::size_t\
    \ source = (mask ^ bit) * rank_count;\n            for (std::size_t rank = 0;\
    \ rank < rank_count; ++rank) {\n                first_ranked[destination + rank]\
    \ +=\n                    first_ranked[source + rank];\n                second_ranked[destination\
    \ + rank] +=\n                    second_ranked[source + rank];\n            }\n\
    \        }\n    }\n\n    std::vector<T> product(rank_count);\n    for (std::size_t\
    \ mask = 0; mask < size; ++mask) {\n        for (T& value : product) value = T{};\n\
    \        const std::size_t offset = mask * rank_count;\n        const std::size_t\
    \ rank_limit = std::popcount(mask);\n        for (std::size_t left = 0; left <=\
    \ rank_limit; ++left) {\n            const std::size_t right_limit =\n       \
    \         std::min(rank_limit, bit_count - left);\n            for (std::size_t\
    \ right = 0; right <= right_limit; ++right) {\n                product[left +\
    \ right] +=\n                    first_ranked[offset + left] *\n             \
    \       second_ranked[offset + right];\n            }\n        }\n        for\
    \ (std::size_t rank = 0; rank < rank_count; ++rank) {\n            first_ranked[offset\
    \ + rank] = std::move(product[rank]);\n        }\n    }\n\n    for (std::size_t\
    \ bit = 1; bit < size; bit <<= 1) {\n        for (std::size_t mask = 0; mask <\
    \ size; ++mask) {\n            if ((mask & bit) == 0) continue;\n            const\
    \ std::size_t destination = mask * rank_count;\n            const std::size_t\
    \ source = (mask ^ bit) * rank_count;\n            for (std::size_t rank = 0;\
    \ rank < rank_count; ++rank) {\n                first_ranked[destination + rank]\
    \ -=\n                    first_ranked[source + rank];\n            }\n      \
    \  }\n    }\n\n    std::vector<T> result(size);\n    for (std::size_t mask = 0;\
    \ mask < size; ++mask) {\n        result[mask] = std::move(\n            first_ranked[mask\
    \ * rank_count + std::popcount(mask)]\n        );\n    }\n    return result;\n\
    }\n\n}  // namespace math\n}  // namespace m1une\n\n\n#line 13 \"math/set_power_series.hpp\"\
    \n\nnamespace m1une {\nnamespace math {\n\nnamespace set_power_series_detail {\n\
    \ninline bool is_power_of_two(std::size_t size) {\n    return size != 0 && (size\
    \ & (size - 1)) == 0;\n}\n\ntemplate <class T>\nstd::vector<T> divide(\n    const\
    \ std::vector<T>& numerator,\n    const std::vector<T>& denominator\n) {\n   \
    \ assert(numerator.size() == denominator.size());\n    assert(is_power_of_two(numerator.size()));\n\
    \    assert(denominator[0] != T{});\n\n    const std::size_t size = numerator.size();\n\
    \    const int bit_count = std::countr_zero(size);\n    const std::size_t rank_count\
    \ = std::size_t(bit_count) + 1;\n    std::vector<T> denominator_ranked(size *\
    \ rank_count);\n    std::vector<T> quotient_ranked(size * rank_count);\n\n   \
    \ for (std::size_t mask = 0; mask < size; mask++) {\n        std::size_t rank\
    \ = std::popcount(mask);\n        denominator_ranked[mask * rank_count + rank]\
    \ = denominator[mask];\n    }\n    for (std::size_t bit = 1; bit < size; bit <<=\
    \ 1) {\n        for (std::size_t mask = 0; mask < size; mask++) {\n          \
    \  if ((mask & bit) == 0) continue;\n            std::size_t source_mask = mask\
    \ ^ bit;\n            std::size_t source = source_mask * rank_count;\n       \
    \     std::size_t destination = mask * rank_count;\n            std::size_t rank_limit\
    \ = std::popcount(source_mask);\n            for (std::size_t rank = 0; rank <=\
    \ rank_limit; rank++) {\n                denominator_ranked[destination + rank]\
    \ +=\n                    denominator_ranked[source + rank];\n            }\n\
    \        }\n    }\n\n    const T inverse_constant = T(1) / denominator[0];\n \
    \   std::vector<T> transformed_product(size);\n    std::vector<T> quotient(size);\n\
    \    for (int rank = 0; rank <= bit_count; rank++) {\n        std::fill(\n   \
    \         transformed_product.begin(),\n            transformed_product.end(),\n\
    \            T{}\n        );\n        for (std::size_t mask = 0; mask < size;\
    \ mask++) {\n            std::size_t offset = mask * rank_count;\n           \
    \ for (int left_rank = 0; left_rank <= rank; left_rank++) {\n                transformed_product[mask]\
    \ +=\n                    denominator_ranked[offset + left_rank] *\n         \
    \           quotient_ranked[offset + rank - left_rank];\n            }\n     \
    \   }\n\n        for (std::size_t bit = 1; bit < size; bit <<= 1) {\n        \
    \    for (std::size_t mask = 0; mask < size; mask++) {\n                if (mask\
    \ & bit) {\n                    transformed_product[mask] -=\n               \
    \         transformed_product[mask ^ bit];\n                }\n            }\n\
    \        }\n\n        for (std::size_t mask = 0; mask < size; mask++) {\n    \
    \        if (int(std::popcount(mask)) != rank) continue;\n            quotient[mask]\
    \ =\n                (numerator[mask] - transformed_product[mask]) *\n       \
    \         inverse_constant;\n            quotient_ranked[mask * rank_count + rank]\
    \ = quotient[mask];\n        }\n\n        for (std::size_t bit = 1; bit < size;\
    \ bit <<= 1) {\n            for (std::size_t mask = 0; mask < size; mask++) {\n\
    \                if (mask & bit) {\n                    quotient_ranked[mask *\
    \ rank_count + rank] +=\n                        quotient_ranked[(mask ^ bit)\
    \ * rank_count + rank];\n                }\n            }\n        }\n    }\n\
    \    return quotient;\n}\n\ntemplate <class T>\nstd::vector<T> normalized_power(std::vector<T>\
    \ series, T exponent) {\n    assert(is_power_of_two(series.size()));\n    assert(series[0]\
    \ == T(1));\n    std::vector<T> logarithm(series.size());\n    logarithm[0] =\
    \ T{};\n    for (std::size_t half = 1; half < series.size(); half <<= 1) {\n \
    \       std::vector<T> low(series.begin(), series.begin() + half);\n        std::vector<T>\
    \ high(\n            series.begin() + half,\n            series.begin() + 2 *\
    \ half\n        );\n        std::vector<T> next = divide(high, low);\n       \
    \ std::move(next.begin(), next.end(), logarithm.begin() + half);\n    }\n    for\
    \ (T& value : logarithm) value *= exponent;\n\n    std::vector<T> result(1, T(1));\n\
    \    result.reserve(series.size());\n    for (std::size_t half = 1; half < series.size();\
    \ half <<= 1) {\n        std::vector<T> high(\n            logarithm.begin() +\
    \ half,\n            logarithm.begin() + 2 * half\n        );\n        std::vector<T>\
    \ next = subset_convolution(std::move(high), result);\n        result.insert(\n\
    \            result.end(),\n            std::make_move_iterator(next.begin()),\n\
    \            std::make_move_iterator(next.end())\n        );\n    }\n    return\
    \ result;\n}\n\n}  // namespace set_power_series_detail\n\n// Returns numerator\
    \ / denominator under subset convolution.\ntemplate <class T>\nstd::vector<T>\
    \ set_power_series_divide(\n    const std::vector<T>& numerator,\n    const std::vector<T>&\
    \ denominator\n) {\n    return set_power_series_detail::divide(numerator, denominator);\n\
    }\n\ntemplate <class T>\nstd::vector<T> set_power_series_inverse(const std::vector<T>&\
    \ series) {\n    assert(set_power_series_detail::is_power_of_two(series.size()));\n\
    \    std::vector<T> identity(series.size());\n    identity[0] = T(1);\n    return\
    \ set_power_series_divide(identity, series);\n}\n\ntemplate <class T>\nstd::vector<T>\
    \ set_power_series_exp(const std::vector<T>& series) {\n    assert(set_power_series_detail::is_power_of_two(series.size()));\n\
    \    assert(series[0] == T{});\n    std::vector<T> result(1, T(1));\n    result.reserve(series.size());\n\
    \    for (std::size_t half = 1; half < series.size(); half <<= 1) {\n        std::vector<T>\
    \ high(\n            series.begin() + half,\n            series.begin() + 2 *\
    \ half\n        );\n        std::vector<T> next = subset_convolution(std::move(high),\
    \ result);\n        result.insert(\n            result.end(),\n            std::make_move_iterator(next.begin()),\n\
    \            std::make_move_iterator(next.end())\n        );\n    }\n    return\
    \ result;\n}\n\ntemplate <class T>\nstd::vector<T> set_power_series_log(const\
    \ std::vector<T>& series) {\n    assert(set_power_series_detail::is_power_of_two(series.size()));\n\
    \    assert(series[0] == T(1));\n    std::vector<T> result(series.size());\n \
    \   for (std::size_t half = 1; half < series.size(); half <<= 1) {\n        std::vector<T>\
    \ low(series.begin(), series.begin() + half);\n        std::vector<T> high(\n\
    \            series.begin() + half,\n            series.begin() + 2 * half\n \
    \       );\n        std::vector<T> next = set_power_series_divide(high, low);\n\
    \        std::move(next.begin(), next.end(), result.begin() + half);\n    }\n\
    \    return result;\n}\n\ntemplate <class T>\nstd::vector<T> set_power_series_pow(\n\
    \    const std::vector<T>& series,\n    long long exponent\n) {\n    return set_power_series_detail::normalized_power(\n\
    \        series,\n        T(exponent)\n    );\n}\n\ntemplate <class T>\nstd::vector<T>\
    \ set_power_series_sqrt(const std::vector<T>& series) {\n    return set_power_series_detail::normalized_power(\n\
    \        series,\n        T(1) / T(2)\n    );\n}\n\n// Evaluate an ordinary polynomial\
    \ at a set series. Derivatives above order\n// n cannot contribute because a product\
    \ of n+1 nonconstant terms vanishes.\ntemplate <class T>\nstd::vector<T> set_power_series_compose(\n\
    \    const std::vector<T>& polynomial, const std::vector<T>& series\n) {\n   \
    \ assert(set_power_series_detail::is_power_of_two(series.size()));\n    if (polynomial.empty())\
    \ return std::vector<T>(series.size());\n    const int n = std::countr_zero(series.size());\n\
    \    const int degree = int(std::min<std::size_t>(n, polynomial.size() - 1));\n\
    \    std::vector<T> shifted(degree + 1);\n    if (series[0] == T{}) {\n      \
    \  std::copy_n(polynomial.begin(), degree + 1, shifted.begin());\n    } else {\n\
    \        // Truncated Horner evaluation of f(c+x), including high outer terms.\n\
    \        for (auto it = polynomial.rbegin(); it != polynomial.rend(); ++it) {\n\
    \            for (int j = degree; j > 0; --j) {\n                shifted[j] =\
    \ shifted[j] * series[0] + shifted[j - 1];\n            }\n            shifted[0]\
    \ = shifted[0] * series[0] + *it;\n        }\n    }\n\n    std::vector<std::vector<T>>\
    \ derivatives(degree + 1);\n    T factorial = 1;\n    for (int j = 0; j <= degree;\
    \ ++j) {\n        if (j) factorial *= T(j);\n        derivatives[j].push_back(shifted[j]\
    \ * factorial);\n    }\n    // f^(j)(a + x_i b) = f^(j)(a) + x_i b f^(j+1)(a).\n\
    \    for (int i = 0; i < n; ++i) {\n        const std::size_t half = std::size_t(1)\
    \ << i;\n        std::vector<T> high(series.begin() + half, series.begin() + 2\
    \ * half);\n        for (int j = 0; j <= std::min(degree, n - i - 1); ++j) {\n\
    \            auto& row = derivatives[j];\n            if (j == degree) {\n   \
    \             row.resize(2 * half);\n            } else {\n                auto\
    \ next = subset_convolution(high, derivatives[j + 1]);\n                row.insert(row.end(),\
    \ next.begin(), next.end());\n            }\n        }\n    }\n    return std::move(derivatives[0]);\n\
    }\n\n// Return the dot products of weights with series^k, 0 <= k < count.\ntemplate\
    \ <class T>\nstd::vector<T> set_power_series_power_projection(\n    const std::vector<T>&\
    \ series, std::vector<T> weights, int count\n) {\n    assert(set_power_series_detail::is_power_of_two(series.size()));\n\
    \    assert(weights.size() == series.size() && count >= 0);\n    if (!count) return\
    \ {};\n    const int n = std::countr_zero(series.size());\n    const int degree\
    \ = std::min(n, count - 1);\n    std::vector<std::vector<T>> rows(degree + 1);\n\
    \    rows[0] = std::move(weights);\n    // Transpose each derivative update in\
    \ reverse order. Complementing\n    // every mask before and after a subset product\
    \ transposes it.\n    for (int i = n - 1; i >= 0; --i) {\n        const std::size_t\
    \ half = std::size_t(1) << i;\n        std::vector<T> high(series.begin() + half,\
    \ series.begin() + 2 * half);\n        for (int j = std::min(degree, n - 1 - i);\
    \ j >= 0; --j) {\n            auto& row = rows[j];\n            if (j < degree)\
    \ {\n                std::vector<T> top(row.rbegin(), row.rbegin() + half);\n\
    \                auto next = subset_convolution(high, std::move(top));\n     \
    \           auto& dest = rows[j + 1];\n                if (dest.empty()) dest.resize(half);\n\
    \                for (std::size_t mask = 0; mask < half; ++mask) {\n         \
    \           dest[mask] += next[half - 1 - mask];\n                }\n        \
    \    }\n            row.resize(half);\n        }\n    }\n    std::vector<T> answer(count);\n\
    \    if (series[0] == T{}) {\n        T factorial = 1;\n        for (int j = 0;\
    \ j <= degree; ++j) {\n            if (j) factorial *= T(j);\n            answer[j]\
    \ = rows[j][0] * factorial;\n        }\n        return answer;\n    }\n    //\
    \ The j-th derivative of x^k at c evolves by the product rule.\n    std::vector<T>\
    \ derivative(degree + 1);\n    derivative[0] = 1;\n    for (int k = 0; k < count;\
    \ ++k) {\n        for (int j = std::min(k, degree); j >= 0; --j) {\n         \
    \   answer[k] += rows[j][0] * derivative[j];\n        }\n        for (int j =\
    \ std::min(k + 1, degree); j > 0; --j) {\n            derivative[j] = series[0]\
    \ * derivative[j] + T(j) * derivative[j - 1];\n        }\n        derivative[0]\
    \ *= series[0];\n    }\n    return answer;\n}\n\n// Special case for the coefficient\
    \ of the full set.\ntemplate <class T>\nstd::vector<T> set_power_series_power_projection(const\
    \ std::vector<T>& series, int count) {\n    assert(set_power_series_detail::is_power_of_two(series.size()));\n\
    \    std::vector<T> weights(series.size());\n    weights.back() = T(1);\n    return\
    \ set_power_series_power_projection(series, std::move(weights), count);\n}\n\n\
    }  // namespace math\n}  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_MATH_SET_POWER_SERIES_HPP\n#define M1UNE_MATH_SET_POWER_SERIES_HPP\
    \ 1\n\n#include <algorithm>\n#include <bit>\n#include <cassert>\n#include <cstddef>\n\
    #include <iterator>\n#include <utility>\n#include <vector>\n\n#include \"subset_convolution.hpp\"\
    \n\nnamespace m1une {\nnamespace math {\n\nnamespace set_power_series_detail {\n\
    \ninline bool is_power_of_two(std::size_t size) {\n    return size != 0 && (size\
    \ & (size - 1)) == 0;\n}\n\ntemplate <class T>\nstd::vector<T> divide(\n    const\
    \ std::vector<T>& numerator,\n    const std::vector<T>& denominator\n) {\n   \
    \ assert(numerator.size() == denominator.size());\n    assert(is_power_of_two(numerator.size()));\n\
    \    assert(denominator[0] != T{});\n\n    const std::size_t size = numerator.size();\n\
    \    const int bit_count = std::countr_zero(size);\n    const std::size_t rank_count\
    \ = std::size_t(bit_count) + 1;\n    std::vector<T> denominator_ranked(size *\
    \ rank_count);\n    std::vector<T> quotient_ranked(size * rank_count);\n\n   \
    \ for (std::size_t mask = 0; mask < size; mask++) {\n        std::size_t rank\
    \ = std::popcount(mask);\n        denominator_ranked[mask * rank_count + rank]\
    \ = denominator[mask];\n    }\n    for (std::size_t bit = 1; bit < size; bit <<=\
    \ 1) {\n        for (std::size_t mask = 0; mask < size; mask++) {\n          \
    \  if ((mask & bit) == 0) continue;\n            std::size_t source_mask = mask\
    \ ^ bit;\n            std::size_t source = source_mask * rank_count;\n       \
    \     std::size_t destination = mask * rank_count;\n            std::size_t rank_limit\
    \ = std::popcount(source_mask);\n            for (std::size_t rank = 0; rank <=\
    \ rank_limit; rank++) {\n                denominator_ranked[destination + rank]\
    \ +=\n                    denominator_ranked[source + rank];\n            }\n\
    \        }\n    }\n\n    const T inverse_constant = T(1) / denominator[0];\n \
    \   std::vector<T> transformed_product(size);\n    std::vector<T> quotient(size);\n\
    \    for (int rank = 0; rank <= bit_count; rank++) {\n        std::fill(\n   \
    \         transformed_product.begin(),\n            transformed_product.end(),\n\
    \            T{}\n        );\n        for (std::size_t mask = 0; mask < size;\
    \ mask++) {\n            std::size_t offset = mask * rank_count;\n           \
    \ for (int left_rank = 0; left_rank <= rank; left_rank++) {\n                transformed_product[mask]\
    \ +=\n                    denominator_ranked[offset + left_rank] *\n         \
    \           quotient_ranked[offset + rank - left_rank];\n            }\n     \
    \   }\n\n        for (std::size_t bit = 1; bit < size; bit <<= 1) {\n        \
    \    for (std::size_t mask = 0; mask < size; mask++) {\n                if (mask\
    \ & bit) {\n                    transformed_product[mask] -=\n               \
    \         transformed_product[mask ^ bit];\n                }\n            }\n\
    \        }\n\n        for (std::size_t mask = 0; mask < size; mask++) {\n    \
    \        if (int(std::popcount(mask)) != rank) continue;\n            quotient[mask]\
    \ =\n                (numerator[mask] - transformed_product[mask]) *\n       \
    \         inverse_constant;\n            quotient_ranked[mask * rank_count + rank]\
    \ = quotient[mask];\n        }\n\n        for (std::size_t bit = 1; bit < size;\
    \ bit <<= 1) {\n            for (std::size_t mask = 0; mask < size; mask++) {\n\
    \                if (mask & bit) {\n                    quotient_ranked[mask *\
    \ rank_count + rank] +=\n                        quotient_ranked[(mask ^ bit)\
    \ * rank_count + rank];\n                }\n            }\n        }\n    }\n\
    \    return quotient;\n}\n\ntemplate <class T>\nstd::vector<T> normalized_power(std::vector<T>\
    \ series, T exponent) {\n    assert(is_power_of_two(series.size()));\n    assert(series[0]\
    \ == T(1));\n    std::vector<T> logarithm(series.size());\n    logarithm[0] =\
    \ T{};\n    for (std::size_t half = 1; half < series.size(); half <<= 1) {\n \
    \       std::vector<T> low(series.begin(), series.begin() + half);\n        std::vector<T>\
    \ high(\n            series.begin() + half,\n            series.begin() + 2 *\
    \ half\n        );\n        std::vector<T> next = divide(high, low);\n       \
    \ std::move(next.begin(), next.end(), logarithm.begin() + half);\n    }\n    for\
    \ (T& value : logarithm) value *= exponent;\n\n    std::vector<T> result(1, T(1));\n\
    \    result.reserve(series.size());\n    for (std::size_t half = 1; half < series.size();\
    \ half <<= 1) {\n        std::vector<T> high(\n            logarithm.begin() +\
    \ half,\n            logarithm.begin() + 2 * half\n        );\n        std::vector<T>\
    \ next = subset_convolution(std::move(high), result);\n        result.insert(\n\
    \            result.end(),\n            std::make_move_iterator(next.begin()),\n\
    \            std::make_move_iterator(next.end())\n        );\n    }\n    return\
    \ result;\n}\n\n}  // namespace set_power_series_detail\n\n// Returns numerator\
    \ / denominator under subset convolution.\ntemplate <class T>\nstd::vector<T>\
    \ set_power_series_divide(\n    const std::vector<T>& numerator,\n    const std::vector<T>&\
    \ denominator\n) {\n    return set_power_series_detail::divide(numerator, denominator);\n\
    }\n\ntemplate <class T>\nstd::vector<T> set_power_series_inverse(const std::vector<T>&\
    \ series) {\n    assert(set_power_series_detail::is_power_of_two(series.size()));\n\
    \    std::vector<T> identity(series.size());\n    identity[0] = T(1);\n    return\
    \ set_power_series_divide(identity, series);\n}\n\ntemplate <class T>\nstd::vector<T>\
    \ set_power_series_exp(const std::vector<T>& series) {\n    assert(set_power_series_detail::is_power_of_two(series.size()));\n\
    \    assert(series[0] == T{});\n    std::vector<T> result(1, T(1));\n    result.reserve(series.size());\n\
    \    for (std::size_t half = 1; half < series.size(); half <<= 1) {\n        std::vector<T>\
    \ high(\n            series.begin() + half,\n            series.begin() + 2 *\
    \ half\n        );\n        std::vector<T> next = subset_convolution(std::move(high),\
    \ result);\n        result.insert(\n            result.end(),\n            std::make_move_iterator(next.begin()),\n\
    \            std::make_move_iterator(next.end())\n        );\n    }\n    return\
    \ result;\n}\n\ntemplate <class T>\nstd::vector<T> set_power_series_log(const\
    \ std::vector<T>& series) {\n    assert(set_power_series_detail::is_power_of_two(series.size()));\n\
    \    assert(series[0] == T(1));\n    std::vector<T> result(series.size());\n \
    \   for (std::size_t half = 1; half < series.size(); half <<= 1) {\n        std::vector<T>\
    \ low(series.begin(), series.begin() + half);\n        std::vector<T> high(\n\
    \            series.begin() + half,\n            series.begin() + 2 * half\n \
    \       );\n        std::vector<T> next = set_power_series_divide(high, low);\n\
    \        std::move(next.begin(), next.end(), result.begin() + half);\n    }\n\
    \    return result;\n}\n\ntemplate <class T>\nstd::vector<T> set_power_series_pow(\n\
    \    const std::vector<T>& series,\n    long long exponent\n) {\n    return set_power_series_detail::normalized_power(\n\
    \        series,\n        T(exponent)\n    );\n}\n\ntemplate <class T>\nstd::vector<T>\
    \ set_power_series_sqrt(const std::vector<T>& series) {\n    return set_power_series_detail::normalized_power(\n\
    \        series,\n        T(1) / T(2)\n    );\n}\n\n// Evaluate an ordinary polynomial\
    \ at a set series. Derivatives above order\n// n cannot contribute because a product\
    \ of n+1 nonconstant terms vanishes.\ntemplate <class T>\nstd::vector<T> set_power_series_compose(\n\
    \    const std::vector<T>& polynomial, const std::vector<T>& series\n) {\n   \
    \ assert(set_power_series_detail::is_power_of_two(series.size()));\n    if (polynomial.empty())\
    \ return std::vector<T>(series.size());\n    const int n = std::countr_zero(series.size());\n\
    \    const int degree = int(std::min<std::size_t>(n, polynomial.size() - 1));\n\
    \    std::vector<T> shifted(degree + 1);\n    if (series[0] == T{}) {\n      \
    \  std::copy_n(polynomial.begin(), degree + 1, shifted.begin());\n    } else {\n\
    \        // Truncated Horner evaluation of f(c+x), including high outer terms.\n\
    \        for (auto it = polynomial.rbegin(); it != polynomial.rend(); ++it) {\n\
    \            for (int j = degree; j > 0; --j) {\n                shifted[j] =\
    \ shifted[j] * series[0] + shifted[j - 1];\n            }\n            shifted[0]\
    \ = shifted[0] * series[0] + *it;\n        }\n    }\n\n    std::vector<std::vector<T>>\
    \ derivatives(degree + 1);\n    T factorial = 1;\n    for (int j = 0; j <= degree;\
    \ ++j) {\n        if (j) factorial *= T(j);\n        derivatives[j].push_back(shifted[j]\
    \ * factorial);\n    }\n    // f^(j)(a + x_i b) = f^(j)(a) + x_i b f^(j+1)(a).\n\
    \    for (int i = 0; i < n; ++i) {\n        const std::size_t half = std::size_t(1)\
    \ << i;\n        std::vector<T> high(series.begin() + half, series.begin() + 2\
    \ * half);\n        for (int j = 0; j <= std::min(degree, n - i - 1); ++j) {\n\
    \            auto& row = derivatives[j];\n            if (j == degree) {\n   \
    \             row.resize(2 * half);\n            } else {\n                auto\
    \ next = subset_convolution(high, derivatives[j + 1]);\n                row.insert(row.end(),\
    \ next.begin(), next.end());\n            }\n        }\n    }\n    return std::move(derivatives[0]);\n\
    }\n\n// Return the dot products of weights with series^k, 0 <= k < count.\ntemplate\
    \ <class T>\nstd::vector<T> set_power_series_power_projection(\n    const std::vector<T>&\
    \ series, std::vector<T> weights, int count\n) {\n    assert(set_power_series_detail::is_power_of_two(series.size()));\n\
    \    assert(weights.size() == series.size() && count >= 0);\n    if (!count) return\
    \ {};\n    const int n = std::countr_zero(series.size());\n    const int degree\
    \ = std::min(n, count - 1);\n    std::vector<std::vector<T>> rows(degree + 1);\n\
    \    rows[0] = std::move(weights);\n    // Transpose each derivative update in\
    \ reverse order. Complementing\n    // every mask before and after a subset product\
    \ transposes it.\n    for (int i = n - 1; i >= 0; --i) {\n        const std::size_t\
    \ half = std::size_t(1) << i;\n        std::vector<T> high(series.begin() + half,\
    \ series.begin() + 2 * half);\n        for (int j = std::min(degree, n - 1 - i);\
    \ j >= 0; --j) {\n            auto& row = rows[j];\n            if (j < degree)\
    \ {\n                std::vector<T> top(row.rbegin(), row.rbegin() + half);\n\
    \                auto next = subset_convolution(high, std::move(top));\n     \
    \           auto& dest = rows[j + 1];\n                if (dest.empty()) dest.resize(half);\n\
    \                for (std::size_t mask = 0; mask < half; ++mask) {\n         \
    \           dest[mask] += next[half - 1 - mask];\n                }\n        \
    \    }\n            row.resize(half);\n        }\n    }\n    std::vector<T> answer(count);\n\
    \    if (series[0] == T{}) {\n        T factorial = 1;\n        for (int j = 0;\
    \ j <= degree; ++j) {\n            if (j) factorial *= T(j);\n            answer[j]\
    \ = rows[j][0] * factorial;\n        }\n        return answer;\n    }\n    //\
    \ The j-th derivative of x^k at c evolves by the product rule.\n    std::vector<T>\
    \ derivative(degree + 1);\n    derivative[0] = 1;\n    for (int k = 0; k < count;\
    \ ++k) {\n        for (int j = std::min(k, degree); j >= 0; --j) {\n         \
    \   answer[k] += rows[j][0] * derivative[j];\n        }\n        for (int j =\
    \ std::min(k + 1, degree); j > 0; --j) {\n            derivative[j] = series[0]\
    \ * derivative[j] + T(j) * derivative[j - 1];\n        }\n        derivative[0]\
    \ *= series[0];\n    }\n    return answer;\n}\n\n// Special case for the coefficient\
    \ of the full set.\ntemplate <class T>\nstd::vector<T> set_power_series_power_projection(const\
    \ std::vector<T>& series, int count) {\n    assert(set_power_series_detail::is_power_of_two(series.size()));\n\
    \    std::vector<T> weights(series.size());\n    weights.back() = T(1);\n    return\
    \ set_power_series_power_projection(series, std::move(weights), count);\n}\n\n\
    }  // namespace math\n}  // namespace m1une\n\n#endif  // M1UNE_MATH_SET_POWER_SERIES_HPP\n"
  dependsOn:
  - math/subset_convolution.hpp
  isVerificationFile: false
  path: math/set_power_series.hpp
  requiredBy:
  - math/all.hpp
  timestamp: '2026-12-30 22:09:21+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/math/set_power_series_log.test.cpp
  - verify/math/set_power_series_power_projection.test.cpp
  - verify/math/chromatic_polynomial.test.cpp
  - verify/math/math_algorithms.test.cpp
  - verify/math/set_power_series_exp.test.cpp
  - verify/math/set_power_series_compose.test.cpp
documentation_of: math/set_power_series.hpp
layout: document
title: Set Power Series
---

## Overview

A set power series stores one coefficient for every subset of an `n`-element
ground set. Subsets are represented by masks, so a series has exactly `2^n`
coefficients. Multiplication is defined by subset convolution.

$$
(fg)[S] = \sum_{T \subseteq S} f[T]g[S \setminus T].
$$

This header provides division, inverse, exponential, logarithm, integer power,
normalized square root, [polynomial composition and power projection](https://m1une.github.io/m1une_library/math/set_power_series.hpp#composition-and-power-projection)
under that multiplication. The exponential and
logarithm are mutually inverse on series with constant coefficients zero and
one, respectively.

## Requirements and Behavior

Every set series must be nonempty and have power-of-two size. The outer
polynomial in a composition can have any length. Invalid sizes assert.

`T` must provide ordinary construction, equality, addition, subtraction, and
multiplication. Division and inverse additionally require division in `T` and a
nonzero denominator constant. `set_power_series_sqrt` requires that `2` be
invertible.

The normalized operations have these constant-term requirements:

* `set_power_series_exp(f)` requires `f[0] == 0`.
* `set_power_series_log(f)`, `set_power_series_pow(f, k)`, and
  `set_power_series_sqrt(f)` require `f[0] == 1`.

`set_power_series_sqrt` returns the square root whose constant coefficient is
one. `set_power_series_pow` accepts negative exponents because a series with
constant coefficient one is invertible.

## Interface

| Function | Exact signature | Description | Complexity |
| --- | --- | --- | --- |
| Division | `template <class T> std::vector<T> set_power_series_divide(const std::vector<T>& numerator, const std::vector<T>& denominator)` | Returns `numerator / denominator` under subset convolution. | $O(n^2 2^n)$ time, $O(n2^n)$ memory |
| Inverse | `template <class T> std::vector<T> set_power_series_inverse(const std::vector<T>& series)` | Returns the subset-convolution inverse. | $O(n^2 2^n)$ time, $O(n2^n)$ memory |
| Exponential | `template <class T> std::vector<T> set_power_series_exp(const std::vector<T>& series)` | Returns the normalized set-series exponential. | $O(n^2 2^n)$ time, $O(n2^n)$ memory |
| Logarithm | `template <class T> std::vector<T> set_power_series_log(const std::vector<T>& series)` | Returns the normalized set-series logarithm. | $O(n^2 2^n)$ time, $O(n2^n)$ memory |
| Integer power | `template <class T> std::vector<T> set_power_series_pow(const std::vector<T>& series, long long exponent)` | Returns the integer power under subset convolution. | $O(n^2 2^n)$ time, $O(n2^n)$ memory |
| Square root | `template <class T> std::vector<T> set_power_series_sqrt(const std::vector<T>& series)` | Returns the normalized square root. | $O(n^2 2^n)$ time, $O(n2^n)$ memory |

The implementation uses ranked subset-zeta transforms for division. The
exponential builds one variable at a time, and the logarithm solves the inverse
subset-convolution problem at each level. Geometrically increasing levels keep
the total bound at $O(n^2 2^n)$.

## Composition and power projection

Use `m1une::math::set_power_series_compose(f, s)` to evaluate an ordinary
polynomial $f$ at a set series $s$. For example, $f(x)=x^3$ returns the
subset convolution of three copies of $s$.

Power projection computes a weighted sum for each power $0\le k<M$.

$$
r_k=\sum_S w[S]\, (s^k)[S].
$$

The two-argument overload returns $(s^k)[U]$ for the full set $U$.
The zeroth power is $1$ at the empty set and $0$ everywhere else.
All three functions accept arbitrary `s[0]` and work over a commutative
ring with integer conversion. They require no division. Use modular
integers for counts that may overflow a machine integer.

Here $M$ is the length of `polynomial` or the nonnegative `count`. The
namespace is `m1une::math`.

| Signature | Result | Time |
| --- | --- | --- |
| `template <class T> std::vector<T> set_power_series_compose(const std::vector<T>& polynomial, const std::vector<T>& series)` | All $2^n$ coefficients of $f(s)$. An empty polynomial gives all zeroes. | $O((n+1)^2 2^n+(n+1)M)$ |
| `template <class T> std::vector<T> set_power_series_power_projection(const std::vector<T>& series, std::vector<T> weights, int count)` | The first $M$ weighted powers. Require `weights.size() == series.size()`. | $O((n+1)^2 2^n+(n+1)M)$ |
| `template <class T> std::vector<T> set_power_series_power_projection(const std::vector<T>& series, int count)` | The first $M$ full-set coefficients. | $O((n+1)^2 2^n+(n+1)M)$ |

Working memory is $O((n+1)2^n)$ excluding the output. The input series
and polynomial stay unchanged. Projection takes the weights by value so
`std::move(weights)` can transfer their buffer. A count of zero gives an empty
vector. When `s[0] == 0`, powers above $n$ vanish. Composition then reads
at most $n+1$ outer coefficients and projection can fill the remaining
outputs with zeroes.

For a new variable $u$ with $u^2=0$, the update
$f(a+ub)=f(a)+ubf'(a)$ uses a single subset convolution for its high
half. Keeping the remaining derivatives allows the same step for each
variable. Power projection applies the transposed updates in reverse order.

### Counting colorings

If $s[S]$ indicates that $S$ is a nonempty independent vertex set,
$(s^k)[U]$ counts partitions into $k$ ordered color classes. Divide by
$k!$ to get the coefficients of the chromatic polynomial in the
[falling factorial basis](https://m1une.github.io/m1une_library/math/fps/multipoint_evaluation.hpp#newton-basis-conversion).

<!-- verify-run -->
```cpp
#include "math/set_power_series.hpp"
#include "math/modint.hpp"
#include <cassert>

int main() {
    using namespace m1une::math;
    using Mint = modint998244353;
    // Independent sets of one edge, excluding the empty set.
    std::vector<Mint> s = {0, 1, 1, 0};
    auto ways = set_power_series_power_projection(s, 4);
    assert(ways[1] == 0 && ways[2] == 2 && ways[3] == 0);
    std::vector<Mint> weights = {1, 2, 3, 4};
    auto weighted = set_power_series_power_projection(s, weights, 3);
    assert(weighted[0] == 1 && weighted[1] == 5 && weighted[2] == 8);
    std::vector<Mint> f = {1, 2, 3};
    assert(set_power_series_compose(f, s)[3] == 6);
}
```

## Example

<!-- verify-run -->
```cpp
#include "math/modint.hpp"
#include "math/set_power_series.hpp"

#include <cassert>
#include <vector>

int main() {
    using Mint = m1une::math::modint998244353;

    std::vector<Mint> logarithm(8);
    logarithm[1] = 2;
    logarithm[2] = 3;
    logarithm[4] = 5;

    auto series = m1une::math::set_power_series_exp(logarithm);
    auto restored = m1une::math::set_power_series_log(series);
    assert(restored == logarithm);
}
```
