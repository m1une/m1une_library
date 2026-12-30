---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: math/modint.hpp
    title: ModInt
  - icon: ':heavy_check_mark:'
    path: math/set_power_series.hpp
    title: Set Power Series
  - icon: ':heavy_check_mark:'
    path: math/subset_convolution.hpp
    title: Subset Convolution
  - icon: ':heavy_check_mark:'
    path: utilities/fast_io.hpp
    title: Fast IO
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/exp_of_set_power_series
    links:
    - https://judge.yosupo.jp/problem/exp_of_set_power_series
  bundledCode: "#line 1 \"verify/math/set_power_series_exp.test.cpp\"\n#define PROBLEM\
    \ \"https://judge.yosupo.jp/problem/exp_of_set_power_series\"\n\n#line 1 \"math/modint.hpp\"\
    \n\n\n\n#include <array>\n#include <cassert>\n#include <cstdint>\n#include <iostream>\n\
    #include <type_traits>\n#include <utility>\n\nnamespace m1une {\nnamespace math\
    \ {\nnamespace modint_detail {\n\n// Some standard libraries exclude the 128-bit\
    \ extension in strict C++ mode.\ntemplate <class T>\nconcept IntegerInput = std::is_integral_v<T>\
    \ || std::is_same_v<T, __int128_t>\n                    || std::is_same_v<T, __uint128_t>;\n\
    \ntemplate <IntegerInput T>\nconstexpr uint32_t normalize(T value, uint32_t mod)\
    \ noexcept {\n    if constexpr (std::is_signed_v<T> || std::is_same_v<T, __int128_t>)\
    \ {\n        using Wide = std::conditional_t<(sizeof(T) > sizeof(int64_t)), T,\
    \ int64_t>;\n        Wide x = static_cast<Wide>(value) % static_cast<Wide>(mod);\n\
    \        if (x < 0) x += mod;\n        return static_cast<uint32_t>(x);\n    }\
    \ else {\n        return static_cast<uint32_t>(value % mod);\n    }\n}\n\n}  //\
    \ namespace modint_detail\n\ntemplate <uint32_t Modulus>\nstruct ModInt {\n  \
    \  static_assert(0 < Modulus, \"Modulus must be positive\");\n\n   private:\n\
    \    uint32_t _v;\n\n    // For moduli greater than one, zero marks a missing\
    \ inverse.\n    static constexpr uint32_t inverse_or_zero(uint32_t value) noexcept\
    \ {\n        int64_t a = Modulus, b = value, u = 0, v = 1;\n        while (b)\
    \ {\n            const int64_t t = a / b;\n            a -= t * b;\n         \
    \   std::swap(a, b);\n            u -= t * v;\n            std::swap(u, v);\n\
    \        }\n        if (a != 1) return 0;\n        if (u < 0) u += Modulus;\n\
    \        return static_cast<uint32_t>(u);\n    }\n\n    static constexpr auto\
    \ small_inverses = [] {\n        std::array<uint32_t, 16> table{};\n        for\
    \ (uint32_t i = 1; i <= table.size() && i < Modulus; ++i) {\n            table[i\
    \ - 1] = inverse_or_zero(i);\n        }\n        return table;\n    }();\n\n \
    \  public:\n    static constexpr uint32_t mod() {\n        return Modulus;\n \
    \   }\n\n    static constexpr ModInt raw(uint32_t v) noexcept {\n        ModInt\
    \ x;\n        x._v = v;\n        return x;\n    }\n\n    constexpr ModInt() noexcept\
    \ : _v(0) {}\n\n    template <modint_detail::IntegerInput Integer>\n    constexpr\
    \ ModInt(Integer v) noexcept : _v(modint_detail::normalize(v, Modulus)) {}\n\n\
    \    constexpr uint32_t val() const noexcept {\n        return _v;\n    }\n\n\
    \    constexpr ModInt& operator++() noexcept {\n        _v++;\n        if (_v\
    \ == Modulus) _v = 0;\n        return *this;\n    }\n\n    constexpr ModInt& operator--()\
    \ noexcept {\n        if (_v == 0) _v = Modulus;\n        _v--;\n        return\
    \ *this;\n    }\n\n    constexpr ModInt operator++(int) noexcept {\n        ModInt\
    \ res = *this;\n        ++*this;\n        return res;\n    }\n\n    constexpr\
    \ ModInt operator--(int) noexcept {\n        ModInt res = *this;\n        --*this;\n\
    \        return res;\n    }\n\n    constexpr ModInt& operator+=(const ModInt&\
    \ rhs) noexcept {\n        if constexpr (Modulus <= (uint32_t(1) << 31)) {\n \
    \           _v += rhs._v;\n            if (_v >= Modulus) _v -= Modulus;\n   \
    \     } else {\n            const uint64_t sum = uint64_t(_v) + rhs._v;\n    \
    \        _v = static_cast<uint32_t>(sum >= Modulus ? sum - Modulus : sum);\n \
    \       }\n        return *this;\n    }\n\n    constexpr ModInt& operator-=(const\
    \ ModInt& rhs) noexcept {\n        const bool borrow = _v < rhs._v;\n        _v\
    \ -= rhs._v;\n        if (borrow) _v += Modulus;\n        return *this;\n    }\n\
    \n    constexpr ModInt& operator*=(const ModInt& rhs) noexcept {\n        uint64_t\
    \ z = _v;\n        z *= rhs._v;\n        _v = static_cast<uint32_t>(z % Modulus);\n\
    \        return *this;\n    }\n\n    constexpr ModInt& operator/=(const ModInt&\
    \ rhs) noexcept {\n        return *this *= rhs.inv();\n    }\n\n    constexpr\
    \ ModInt operator-() const noexcept {\n        return raw(_v == 0 ? 0 : Modulus\
    \ - _v);\n    }\n\n    constexpr ModInt operator+(const ModInt& rhs) const noexcept\
    \ {\n        return ModInt(*this) += rhs;\n    }\n    constexpr ModInt operator-(const\
    \ ModInt& rhs) const noexcept {\n        return ModInt(*this) -= rhs;\n    }\n\
    \    constexpr ModInt operator*(const ModInt& rhs) const noexcept {\n        return\
    \ ModInt(*this) *= rhs;\n    }\n    constexpr ModInt operator/(const ModInt& rhs)\
    \ const noexcept {\n        return ModInt(*this) /= rhs;\n    }\n\n    constexpr\
    \ bool operator==(const ModInt& rhs) const noexcept {\n        return _v == rhs._v;\n\
    \    }\n    constexpr bool operator!=(const ModInt& rhs) const noexcept {\n  \
    \      return _v != rhs._v;\n    }\n\n    constexpr ModInt pow(long long n) const\
    \ noexcept {\n        ModInt res = raw(1 % Modulus);\n        ModInt x = n < 0\
    \ ? inv() : *this;\n        uint64_t exponent = n < 0 ? uint64_t(-(n + 1)) + 1\
    \ : uint64_t(n);\n        while (exponent > 0) {\n            if (exponent & 1)\
    \ res *= x;\n            x *= x;\n            exponent >>= 1;\n        }\n   \
    \     return res;\n    }\n\n    constexpr ModInt inv() const noexcept {\n    \
    \    const uint32_t index = _v - 1;\n        const uint32_t result = index < small_inverses.size()\n\
    \            ? small_inverses[index]\n            : inverse_or_zero(_v);\n   \
    \     assert(result != 0 || Modulus == 1);\n        return raw(result);\n    }\n\
    \n    friend std::ostream& operator<<(std::ostream& os, const ModInt& rhs) {\n\
    \        return os << rhs._v;\n    }\n\n    friend std::istream& operator>>(std::istream&\
    \ is, ModInt& rhs) {\n        long long v;\n        is >> v;\n        rhs = ModInt(v);\n\
    \        return is;\n    }\n};\n\nusing modint998244353 = ModInt<998244353>;\n\
    using modint1000000007 = ModInt<1000000007>;\n\ntemplate <int Id = 0>\nstruct\
    \ DynamicModInt {\n   private:\n    uint32_t _v;\n    inline static uint32_t _mod\
    \ = 1;\n\n   public:\n    static uint32_t mod() noexcept {\n        return _mod;\n\
    \    }\n\n    static void set_mod(uint32_t modulus) noexcept {\n        assert(modulus\
    \ > 0);\n        assert(modulus <= uint32_t(1) << 31);\n        _mod = modulus;\n\
    \    }\n\n    static DynamicModInt raw(uint32_t v) noexcept {\n        assert(v\
    \ < _mod);\n        DynamicModInt x;\n        x._v = v;\n        return x;\n \
    \   }\n\n    DynamicModInt() noexcept : _v(0) {}\n\n    template <modint_detail::IntegerInput\
    \ Integer>\n    DynamicModInt(Integer v) noexcept : _v(modint_detail::normalize(v,\
    \ _mod)) {}\n\n    uint32_t val() const noexcept {\n        return _v;\n    }\n\
    \n    DynamicModInt& operator++() noexcept {\n        _v++;\n        if (_v ==\
    \ _mod) _v = 0;\n        return *this;\n    }\n\n    DynamicModInt& operator--()\
    \ noexcept {\n        if (_v == 0) _v = _mod;\n        _v--;\n        return *this;\n\
    \    }\n\n    DynamicModInt operator++(int) noexcept {\n        DynamicModInt\
    \ result = *this;\n        ++*this;\n        return result;\n    }\n\n    DynamicModInt\
    \ operator--(int) noexcept {\n        DynamicModInt result = *this;\n        --*this;\n\
    \        return result;\n    }\n\n    DynamicModInt& operator+=(const DynamicModInt&\
    \ rhs) noexcept {\n        _v += rhs._v;\n        if (_v >= _mod) _v -= _mod;\n\
    \        return *this;\n    }\n\n    DynamicModInt& operator-=(const DynamicModInt&\
    \ rhs) noexcept {\n        _v -= rhs._v;\n        if (_v >= _mod) _v += _mod;\n\
    \        return *this;\n    }\n\n    DynamicModInt& operator*=(const DynamicModInt&\
    \ rhs) noexcept {\n        _v = static_cast<uint32_t>(uint64_t(_v) * rhs._v %\
    \ _mod);\n        return *this;\n    }\n\n    DynamicModInt& operator/=(const\
    \ DynamicModInt& rhs) noexcept {\n        return *this *= rhs.inv();\n    }\n\n\
    \    DynamicModInt operator-() const noexcept {\n        return raw(_v == 0 ?\
    \ 0 : _mod - _v);\n    }\n\n    DynamicModInt operator+(const DynamicModInt& rhs)\
    \ const noexcept {\n        return DynamicModInt(*this) += rhs;\n    }\n\n   \
    \ DynamicModInt operator-(const DynamicModInt& rhs) const noexcept {\n       \
    \ return DynamicModInt(*this) -= rhs;\n    }\n\n    DynamicModInt operator*(const\
    \ DynamicModInt& rhs) const noexcept {\n        return DynamicModInt(*this) *=\
    \ rhs;\n    }\n\n    DynamicModInt operator/(const DynamicModInt& rhs) const noexcept\
    \ {\n        return DynamicModInt(*this) /= rhs;\n    }\n\n    bool operator==(const\
    \ DynamicModInt& rhs) const noexcept {\n        return _v == rhs._v;\n    }\n\n\
    \    bool operator!=(const DynamicModInt& rhs) const noexcept {\n        return\
    \ _v != rhs._v;\n    }\n\n    DynamicModInt pow(long long exponent) const noexcept\
    \ {\n        DynamicModInt result = raw(1 % _mod);\n        DynamicModInt base\
    \ = exponent < 0 ? inv() : *this;\n        uint64_t magnitude =\n            exponent\
    \ < 0 ? uint64_t(-(exponent + 1)) + 1 : uint64_t(exponent);\n        while (magnitude\
    \ > 0) {\n            if (magnitude & 1) result *= base;\n            base *=\
    \ base;\n            magnitude >>= 1;\n        }\n        return result;\n   \
    \ }\n\n    DynamicModInt inv() const noexcept {\n        int64_t a = _v, b = _mod,\
    \ u = 1, v = 0;\n        while (b) {\n            int64_t quotient = a / b;\n\
    \            a -= quotient * b;\n            std::swap(a, b);\n            u -=\
    \ quotient * v;\n            std::swap(u, v);\n        }\n        assert(a ==\
    \ 1);\n        u %= _mod;\n        if (u < 0) u += _mod;\n        return raw(static_cast<uint32_t>(u));\n\
    \    }\n\n    friend std::ostream& operator<<(std::ostream& os, const DynamicModInt&\
    \ rhs) {\n        return os << rhs._v;\n    }\n\n    friend std::istream& operator>>(std::istream&\
    \ is, DynamicModInt& rhs) {\n        long long value;\n        is >> value;\n\
    \        rhs = DynamicModInt(value);\n        return is;\n    }\n};\n\n}  // namespace\
    \ math\n}  // namespace m1une\n\n\n#line 1 \"math/set_power_series.hpp\"\n\n\n\
    \n#include <algorithm>\n#include <bit>\n#line 7 \"math/set_power_series.hpp\"\n\
    #include <cstddef>\n#include <iterator>\n#line 10 \"math/set_power_series.hpp\"\
    \n#include <vector>\n\n#line 1 \"math/subset_convolution.hpp\"\n\n\n\n#line 10\
    \ \"math/subset_convolution.hpp\"\n\nnamespace m1une {\nnamespace math {\n\ntemplate\
    \ <typename T>\nstd::vector<T> subset_convolution(\n    std::vector<T> first,\n\
    \    std::vector<T> second\n) {\n    assert(first.size() == second.size());\n\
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
    }  // namespace math\n}  // namespace m1une\n\n\n#line 1 \"utilities/fast_io.hpp\"\
    \n\n\n\n#line 6 \"utilities/fast_io.hpp\"\n#include <cerrno>\n#include <charconv>\n\
    #line 9 \"utilities/fast_io.hpp\"\n#include <cstdio>\n#include <cstdlib>\n#line\
    \ 12 \"utilities/fast_io.hpp\"\n#include <cstring>\n#line 14 \"utilities/fast_io.hpp\"\
    \n#include <string>\n#include <sys/stat.h>\n#line 18 \"utilities/fast_io.hpp\"\
    \n#include <unistd.h>\n#line 20 \"utilities/fast_io.hpp\"\n\nnamespace m1une {\n\
    namespace utilities {\n\nstruct FastOutput;\n\nnamespace internal {\n\n// Shared\
    \ with the convenience helpers in template.hpp.\ninline FastOutput* standard_output_instance\
    \ = nullptr;\n\n// Detect std::begin(x), std::end(x).\ntemplate <class T, class\
    \ = void>\nstruct is_range : std::false_type {};\n\ntemplate <class T>\nstruct\
    \ is_range<T, std::void_t<\n    decltype(std::begin(std::declval<T&>())),\n  \
    \  decltype(std::end(std::declval<T&>()))\n>> : std::true_type {};\n\ntemplate\
    \ <class T>\ninline constexpr bool is_range_v = is_range<T>::value;\n\ntemplate\
    \ <class T>\nusing range_reference_t = decltype(*std::begin(std::declval<T&>()));\n\
    \ntemplate <class T>\nusing range_value_t = std::remove_cv_t<std::remove_reference_t<range_reference_t<T>>>;\n\
    \ntemplate <class T, class = void>\nstruct range_stored_value {\n    using type\
    \ = range_value_t<T>;\n};\n\ntemplate <class T>\nstruct range_stored_value<T,\
    \ std::void_t<typename std::remove_cv_t<std::remove_reference_t<T>>::value_type>>\
    \ {\n    using type = typename std::remove_cv_t<std::remove_reference_t<T>>::value_type;\n\
    };\n\ntemplate <class T>\nusing range_stored_value_t = typename range_stored_value<T>::type;\n\
    \n// Treat strings and C strings as scalar output objects, not as ranges.\ntemplate\
    \ <class T>\nstruct is_char_array : std::false_type {};\n\ntemplate <class T,\
    \ std::size_t N>\nstruct is_char_array<T[N]>\n    : std::bool_constant<std::is_same_v<std::remove_cv_t<T>,\
    \ char>> {};\n\ntemplate <class T>\nstruct is_string_like\n    : std::bool_constant<\n\
    \          std::is_same_v<std::decay_t<T>, std::string>\n          || std::is_same_v<std::decay_t<T>,\
    \ const char*>\n          || std::is_same_v<std::decay_t<T>, char*>\n        \
    \  || is_char_array<std::remove_reference_t<T>>::value\n      > {};\n\ntemplate\
    \ <class T>\ninline constexpr bool is_string_like_v = is_string_like<T>::value;\n\
    \n// ModInt-like type: x.val() is printable, and x can be assigned from long long.\n\
    template <class T, class = void>\nstruct has_val_method : std::false_type {};\n\
    \ntemplate <class T>\nstruct has_val_method<T, std::void_t<decltype(std::declval<const\
    \ T&>().val())>>\n    : std::true_type {};\n\ntemplate <class T>\ninline constexpr\
    \ bool has_val_method_v = has_val_method<T>::value;\n\ntemplate <class T, class\
    \ = void>\nstruct has_static_mod_raw : std::false_type {};\n\ntemplate <class\
    \ T>\nstruct has_static_mod_raw<\n    T, std::void_t<decltype(T::mod()), decltype(T::raw(std::declval<uint32_t>()))>>\n\
    \    : std::true_type {};\n\ntemplate <class T>\ninline constexpr bool has_static_mod_raw_v\
    \ = has_static_mod_raw<T>::value;\n\n// libstdc++ before GCC 16 does not classify\
    \ __int128 as an integral type in\n// strict ISO modes such as -std=c++23. Keep\
    \ the fast-I/O interface independent\n// of that implementation detail.\ntemplate\
    \ <class T>\ninline constexpr bool is_integral_v =\n    std::is_integral_v<T>\n\
    \    || std::is_same_v<std::remove_cv_t<T>, __int128_t>\n    || std::is_same_v<std::remove_cv_t<T>,\
    \ __uint128_t>;\n\ntemplate <class T>\ninline constexpr bool is_signed_v =\n \
    \   std::is_signed_v<T>\n    || std::is_same_v<std::remove_cv_t<T>, __int128_t>;\n\
    \ntemplate <class T>\nstruct make_unsigned {\n    using type = std::make_unsigned_t<T>;\n\
    };\n\ntemplate <>\nstruct make_unsigned<__int128_t> {\n    using type = __uint128_t;\n\
    };\n\ntemplate <>\nstruct make_unsigned<__uint128_t> {\n    using type = __uint128_t;\n\
    };\n\ntemplate <class T>\nusing make_unsigned_t = typename make_unsigned<std::remove_cv_t<T>>::type;\n\
    \n}  // namespace internal\n\nstruct FastInput {\n    static constexpr int buffer_size\
    \ = 1 << 20;\n\n   private:\n    std::FILE* _stream;\n    char _buffer[buffer_size];\n\
    \    int _position;\n    int _length;\n    int _file_descriptor;\n    bool _streaming;\n\
    \n    bool refill() {\n        _position = 0;\n        if (_streaming) {\n   \
    \         ssize_t length;\n            do {\n                length = ::read(_file_descriptor,\
    \ _buffer, buffer_size);\n            } while (length < 0 && errno == EINTR);\n\
    \            if (length <= 0) {\n                _length = 0;\n              \
    \  return false;\n            }\n            _length = int(length);\n        }\
    \ else {\n            _length = int(std::fread(_buffer, 1, buffer_size, _stream));\n\
    \        }\n        return _length != 0;\n    }\n\n   public:\n    explicit FastInput(std::FILE*\
    \ stream = stdin)\n        : _stream(stream),\n          _position(0),\n     \
    \     _length(0),\n          _file_descriptor(::fileno(stream)),\n          _streaming([&]\
    \ {\n              struct stat status;\n              return _file_descriptor\
    \ >= 0\n                     && ::fstat(_file_descriptor, &status) == 0\n    \
    \                 && !S_ISREG(status.st_mode);\n          }()) {}\n\n    FastInput(const\
    \ FastInput&) = delete;\n    FastInput& operator=(const FastInput&) = delete;\n\
    \n    int read_char_raw() {\n        if (_position == _length && !refill()) return\
    \ EOF;\n        return static_cast<unsigned char>(_buffer[_position++]);\n   \
    \ }\n\n    bool skip_spaces() {\n        int c = read_char_raw();\n        while\
    \ (c != EOF && c <= ' ') c = read_char_raw();\n        if (c == EOF) return false;\n\
    \        --_position;\n        return true;\n    }\n\n    bool read(char& value)\
    \ {\n        if (!skip_spaces()) return false;\n        value = char(read_char_raw());\n\
    \        return true;\n    }\n\n    bool read(std::string& value) {\n        if\
    \ (!skip_spaces()) return false;\n        value.clear();\n        while (true)\
    \ {\n            const int begin = _position;\n            while (_position <\
    \ _length &&\n                   static_cast<unsigned char>(_buffer[_position])\
    \ > ' ') {\n                ++_position;\n            }\n            value.append(_buffer\
    \ + begin, _position - begin);\n            if (_position < _length) {\n     \
    \           ++_position;\n                return true;\n            }\n      \
    \      if (!refill()) return true;\n        }\n    }\n\n    bool read(bool& value)\
    \ {\n        int x;\n        if (!read(x)) return false;\n        value = x !=\
    \ 0;\n        return true;\n    }\n\n    template <class T>\n    std::enable_if_t<\n\
    \        internal::is_integral_v<T>\n            && !std::is_same_v<std::remove_cv_t<T>,\
    \ bool>\n            && !std::is_same_v<std::remove_cv_t<T>, char>,\n        bool\n\
    \    >\n    read(T& value) {\n        if (!skip_spaces()) return false;\n    \
    \    int c = read_char_raw();\n        const bool negative = c == '-';\n     \
    \   if (negative || c == '+') c = read_char_raw();\n\n        // Accumulate the\
    \ magnitude unsigned so the signed minimum fits too.\n        using U = internal::make_unsigned_t<T>;\n\
    \        U result = 0;\n        const bool has_digits = '0' <= c && c <= '9';\n\
    \        while ('0' <= c && c <= '9') {\n            const int first = c - '0';\n\
    \            if (_position < _length && '0' <= _buffer[_position] && _buffer[_position]\
    \ <= '9') {\n                const int second = _buffer[_position++] - '0';\n\
    \                result = result * 100 + (first * 10 + second);\n            }\
    \ else {\n                result = result * 10 + first;\n            }\n     \
    \       c = read_char_raw();\n        }\n        if (!has_digits || c > ' ') {\n\
    \            while (c > ' ') c = read_char_raw();\n            return false;\n\
    \        }\n        value = static_cast<T>(negative ? U(0) - result : result);\n\
    \        return true;\n    }\n\n    template <class T>\n    std::enable_if_t<std::is_floating_point_v<T>,\
    \ bool>\n    read(T& value) {\n        if (!skip_spaces()) return false;\n   \
    \     // Parse in place for ordinary tokens. Only a split token needs copying.\n\
    \        const int begin = _position;\n        while (_position < _length && static_cast<unsigned\
    \ char>(_buffer[_position]) > ' ') {\n            ++_position;\n        }\n  \
    \      std::string token;\n        const char* first = _buffer + begin;\n    \
    \    const char* last = _buffer + _position;\n        if (_position == _length)\
    \ {\n            _position = begin;\n            if (!read(token)) return false;\n\
    \            first = token.data();\n            last = first + token.size();\n\
    \        } else {\n            ++_position;\n        }\n        if (*first ==\
    \ '+') {\n            if (++first == last || *first == '-' || *first == '+') return\
    \ false;\n        }\n\n        T parsed;\n        if constexpr (requires { std::from_chars(first,\
    \ last, parsed, std::chars_format::general); }) {\n            const auto [end,\
    \ ec] = std::from_chars(first, last, parsed, std::chars_format::general);\n  \
    \          if (end != last || ec == std::errc::invalid_argument) return false;\n\
    \            if (ec == std::errc()) {\n                value = parsed;\n     \
    \           return true;\n            }\n        }\n        // Preserve signed\
    \ underflow and overflow on range errors. Some\n        // standard libraries\
    \ also lack floating-point from_chars overloads.\n        const std::string terminated(first,\
    \ last);\n        char* end;\n        if constexpr (std::is_same_v<T, float>)\
    \ parsed = std::strtof(terminated.c_str(), &end);\n        else if constexpr (std::is_same_v<T,\
    \ double>) parsed = std::strtod(terminated.c_str(), &end);\n        else parsed\
    \ = std::strtold(terminated.c_str(), &end);\n        if (end != terminated.data()\
    \ + terminated.size()) return false;\n        value = parsed;\n        return\
    \ true;\n    }\n\n    template <class T>\n    std::enable_if_t<\n        internal::has_val_method_v<T>\n\
    \            && !internal::is_integral_v<T>\n            && !internal::is_range_v<T>,\n\
    \        bool\n    >\n    read(T& value) {\n        long long x;\n        if (!read(x))\
    \ return false;\n        if constexpr (internal::has_static_mod_raw_v<T>) {\n\
    \            if (x >= 0 && uint64_t(x) < uint64_t(T::mod())) {\n             \
    \   value = T::raw(uint32_t(x));\n            } else {\n                value\
    \ = T(x);\n            }\n        } else {\n            value = T(x);\n      \
    \  }\n        return true;\n    }\n\n    template <class First, class Second>\n\
    \    bool read(std::pair<First, Second>& value) {\n        if (!read(value.first))\
    \ return false;\n        return read(value.second);\n    }\n\n    template <class\
    \ Range>\n    std::enable_if_t<\n        internal::is_range_v<Range>\n       \
    \     && !internal::is_string_like_v<Range>,\n        bool\n    >\n    read(Range&\
    \ range) {\n        using StoredValue = internal::range_stored_value_t<Range>;\n\
    \        constexpr bool nested = internal::is_range_v<StoredValue>\n         \
    \                       && !internal::is_string_like_v<StoredValue>;\n\n     \
    \   for (auto&& value : range) {\n            if constexpr (std::is_same_v<StoredValue,\
    \ bool> && !nested) {\n                bool x;\n                if (!read(x))\
    \ return false;\n                value = x;\n            } else {\n          \
    \      if (!read(value)) return false;\n            }\n        }\n        return\
    \ true;\n    }\n\n    template <class First, class Second, class... Rest>\n  \
    \  bool read(First& first, Second& second, Rest&... rest) {\n        if (!read(first))\
    \ return false;\n        return read(second, rest...);\n    }\n\n    template\
    \ <class T>\n    FastInput& operator>>(T& value) {\n        if (!read(value))\
    \ std::abort();\n        return *this;\n    }\n};\n\nstruct FastOutput {\n   \
    \ static constexpr int buffer_size = 1 << 20;\n\n   private:\n    inline static\
    \ const auto digit_quads = [] {\n        std::array<char, 40000> result{};\n \
    \       for (int i = 0; i < 10000; i++) {\n            int value = i;\n      \
    \      for (int j = 3; j >= 0; j--) {\n                result[4 * i + j] = char('0'\
    \ + value % 10);\n                value /= 10;\n            }\n        }\n   \
    \     return result;\n    }();\n\n    std::FILE* _stream;\n    char _buffer[buffer_size];\n\
    \    int _position;\n    int _precision;\n    std::chars_format _float_format;\n\
    \    char _range_separator;\n    std::string* _capture = nullptr;\n\n    template\
    \ <class T>\n    std::string format_cell(const T& value) {\n        std::string\
    \ result;\n        struct CaptureGuard {\n            std::string*& target;\n\
    \            std::string* previous;\n            ~CaptureGuard() { target = previous;\
    \ }\n        } guard{_capture, _capture};\n        _capture = &result;\n     \
    \   write(value);\n        return result;\n    }\n\n    template <class Matrix>\n\
    \    void write_aligned_matrix(const Matrix& matrix) {\n        std::vector<std::vector<std::string>>\
    \ rows;\n        std::vector<std::size_t> widths;\n        for (const auto& row\
    \ : matrix) {\n            auto& cells = rows.emplace_back();\n            std::size_t\
    \ column = 0;\n            for (const auto& value : row) {\n                cells.push_back(format_cell(value));\n\
    \                if (column == widths.size()) widths.push_back(0);\n         \
    \       widths[column] = std::max(widths[column], cells.back().size());\n    \
    \            ++column;\n            }\n        }\n        bool first = true;\n\
    \        for (const auto& row : rows) {\n            if (!first) write_char('\\\
    n');\n            first = false;\n            for (std::size_t column = 0; column\
    \ < row.size(); ++column) {\n                if (column != 0) write_char(_range_separator);\n\
    \                for (std::size_t padding = row[column].size();\n            \
    \         padding < widths[column]; ++padding) {\n                    write_char('\
    \ ');\n                }\n                write(row[column]);\n            }\n\
    \        }\n    }\n\n   public:\n    explicit FastOutput(std::FILE* stream = stdout)\n\
    \        : _stream(stream),\n          _position(0),\n          _precision(6),\n\
    \          _float_format(std::chars_format::general),\n          _range_separator('\
    \ ') {\n        if (_stream == stdout\n            && internal::standard_output_instance\
    \ == nullptr) {\n            internal::standard_output_instance = this;\n    \
    \    }\n    }\n\n    FastOutput(const FastOutput&) = delete;\n    FastOutput&\
    \ operator=(const FastOutput&) = delete;\n\n    ~FastOutput() {\n        flush();\n\
    \        if (internal::standard_output_instance == this) {\n            internal::standard_output_instance\
    \ = nullptr;\n        }\n    }\n\n    void flush() {\n        if (_position !=\
    \ 0) {\n            std::fwrite(_buffer, 1, _position, _stream);\n           \
    \ _position = 0;\n        }\n        std::fflush(_stream);\n    }\n\n    void\
    \ write_char(char c) {\n        if (_capture != nullptr) {\n            _capture->push_back(c);\n\
    \            return;\n        }\n        if (_position == buffer_size) flush();\n\
    \        _buffer[_position++] = c;\n    }\n\n    void write(const char* s) {\n\
    \        while (*s != '\\0') write_char(*s++);\n    }\n\n    void write(const\
    \ std::string& s) {\n        if (_capture != nullptr) {\n            _capture->append(s);\n\
    \            return;\n        }\n        std::size_t position = 0;\n        while\
    \ (position < s.size()) {\n            if (_position == buffer_size) flush();\n\
    \            const std::size_t copied =\n                std::min<std::size_t>(buffer_size\
    \ - _position, s.size() - position);\n            std::memcpy(_buffer + _position,\
    \ s.data() + position, copied);\n            _position += int(copied);\n     \
    \       position += copied;\n        }\n    }\n\n    void write(char c) {\n  \
    \      write_char(c);\n    }\n\n    void write(bool value) {\n        write_char(value\
    \ ? '1' : '0');\n    }\n\n    template <class T>\n    std::enable_if_t<std::is_floating_point_v<T>>\n\
    \    write(T value) {\n        char digits[128];\n        auto [end, error] =\
    \ std::to_chars(\n            digits,\n            digits + sizeof(digits),\n\
    \            value,\n            _float_format,\n            _precision\n    \
    \    );\n        if (error == std::errc::value_too_large) {\n            std::string\
    \ large(2 * sizeof(digits), '\\0');\n            for (;;) {\n                auto\
    \ [ptr, ec] = std::to_chars(large.data(), large.data() + large.size(),\n     \
    \                                          value, _float_format, _precision);\n\
    \                if (ec == std::errc()) {\n                    large.resize(ptr\
    \ - large.data());\n                    write(large);\n                    return;\n\
    \                }\n                if (ec != std::errc::value_too_large) std::abort();\n\
    \                large.resize(large.size() * 2);\n            }\n        }\n \
    \       if (error != std::errc()) std::abort();\n        for (const char* pointer\
    \ = digits; pointer != end; pointer++) {\n            write_char(*pointer);\n\
    \        }\n    }\n\n    template <class T>\n    std::enable_if_t<\n        internal::is_integral_v<T>\n\
    \            && !std::is_same_v<std::remove_cv_t<T>, bool>\n            && !std::is_same_v<std::remove_cv_t<T>,\
    \ char>\n    >\n    write(T value) {\n        using Raw = std::remove_cv_t<T>;\n\
    \        using Unsigned = internal::make_unsigned_t<Raw>;\n\n        Unsigned\
    \ magnitude;\n        if constexpr (internal::is_signed_v<Raw>) {\n          \
    \  if (value < 0) {\n                write_char('-');\n                magnitude\
    \ = Unsigned(0) - Unsigned(value);\n            } else {\n                magnitude\
    \ = Unsigned(value);\n            }\n        } else {\n            magnitude =\
    \ value;\n        }\n\n        if (magnitude == 0) {\n            write_char('0');\n\
    \            return;\n        }\n\n        unsigned chunks[16];\n        int count\
    \ = 0;\n        while (magnitude >= 10000) {\n            const Unsigned quotient\
    \ = magnitude / 10000;\n            chunks[count++] = unsigned(magnitude - quotient\
    \ * 10000);\n            magnitude = quotient;\n        }\n        if (_capture\
    \ == nullptr && _position > buffer_size - 64) flush();\n        char captured[64];\n\
    \        char* const begin = _capture != nullptr ? captured : _buffer + _position;\n\
    \        char* destination = begin;\n        const unsigned leading = unsigned(magnitude);\n\
    \        const char* first = digit_quads.data() + 4 * leading;\n        int skip\
    \ = leading < 10 ? 3 : leading < 100 ? 2 : leading < 1000 ? 1 : 0;\n        for\
    \ (; skip < 4; skip++) *destination++ = first[skip];\n        while (count--)\
    \ {\n            const char* digits = digit_quads.data() + 4 * chunks[count];\n\
    \            std::memcpy(destination, digits, 4);\n            destination +=\
    \ 4;\n        }\n        if (_capture != nullptr) {\n            _capture->append(begin,\
    \ destination - begin);\n        } else {\n            _position += int(destination\
    \ - begin);\n        }\n    }\n\n    template <class T>\n    std::enable_if_t<\n\
    \        internal::has_val_method_v<T>\n            && !internal::is_integral_v<T>\n\
    \            && !internal::is_range_v<T>\n    >\n    write(const T& value) {\n\
    \        write(value.val());\n    }\n\n    template <class First, class Second>\n\
    \    void write(const std::pair<First, Second>& value) {\n        write(value.first);\n\
    \        write_char(' ');\n        write(value.second);\n    }\n\n    template\
    \ <class Range>\n    std::enable_if_t<\n        internal::is_range_v<Range>\n\
    \            && !internal::is_string_like_v<Range>\n    >\n    write(const Range&\
    \ range) {\n        using StoredValue = internal::range_stored_value_t<const Range>;\n\
    \        constexpr bool nested = internal::is_range_v<StoredValue>\n         \
    \                       && !internal::is_string_like_v<StoredValue>;\n\n     \
    \   bool first = true;\n        for (const auto& value : range) {\n          \
    \  if (!first) write_char(nested ? '\\n' : _range_separator);\n            first\
    \ = false;\n            if constexpr (std::is_same_v<StoredValue, bool> && !nested)\
    \ {\n                write(static_cast<bool>(value));\n            } else {\n\
    \                write(value);\n            }\n        }\n    }\n\n    template\
    \ <class First, class... Rest>\n    void print(const First& first, const Rest&...\
    \ rest) {\n        write(first);\n        ((write_char(' '), write(rest)), ...);\n\
    \    }\n\n    void println() {\n        write_char('\\n');\n    }\n\n    void\
    \ set_precision(int precision) {\n        _precision = precision;\n    }\n\n \
    \   void set_fixed(int precision = 6) {\n        _float_format = std::chars_format::fixed;\n\
    \        _precision = precision;\n    }\n\n    void set_general(int precision\
    \ = 6) {\n        _float_format = std::chars_format::general;\n        _precision\
    \ = precision;\n    }\n\n    void set_range_separator(char separator) {\n    \
    \    _range_separator = separator;\n    }\n\n    template <class Matrix>\n   \
    \ void write_aligned(const Matrix& matrix) {\n        using Row = internal::range_stored_value_t<const\
    \ Matrix>;\n        using Cell = internal::range_stored_value_t<const Row>;\n\
    \        static_assert(internal::is_range_v<Row> && !internal::is_string_like_v<Row>,\n\
    \                      \"write_aligned requires a two-dimensional range\");\n\
    \        static_assert(!internal::is_range_v<Cell> || internal::is_string_like_v<Cell>,\n\
    \                      \"write_aligned requires scalar cells\");\n        write_aligned_matrix(matrix);\n\
    \    }\n\n    template <class Matrix>\n    void println_aligned(const Matrix&\
    \ matrix) {\n        write_aligned(matrix);\n        write_char('\\n');\n    }\n\
    \n    template <class... Args>\n    void println(const Args&... args) {\n    \
    \    print(args...);\n        write_char('\\n');\n    }\n\n    template <class\
    \ T>\n    FastOutput& operator<<(const T& value) {\n        write(value);\n  \
    \      return *this;\n    }\n};\n\n}  // namespace utilities\n}  // namespace\
    \ m1une\n\n\n#line 6 \"verify/math/set_power_series_exp.test.cpp\"\n\n#line 11\
    \ \"verify/math/set_power_series_exp.test.cpp\"\n\nnamespace {\n\nusing Mint =\
    \ m1une::math::modint998244353;\n\nstd::vector<Mint> naive_product(\n    const\
    \ std::vector<Mint>& first,\n    const std::vector<Mint>& second\n) {\n    assert(first.size()\
    \ == second.size());\n    std::vector<Mint> result(first.size());\n    for (int\
    \ mask = 0; mask < int(first.size()); mask++) {\n        int submask = mask;\n\
    \        while (true) {\n            result[mask] += first[submask] * second[mask\
    \ ^ submask];\n            if (submask == 0) break;\n            submask = (submask\
    \ - 1) & mask;\n        }\n    }\n    return result;\n}\n\nstd::vector<Mint> naive_exp(const\
    \ std::vector<Mint>& series) {\n    int bit_count = std::countr_zero(series.size());\n\
    \    std::vector<Mint> result(series.size());\n    std::vector<Mint> power(series.size());\n\
    \    power[0] = 1;\n    Mint factorial = 1;\n    for (int exponent = 0; exponent\
    \ <= bit_count; exponent++) {\n        if (exponent > 0) factorial *= exponent;\n\
    \        Mint inverse_factorial = Mint(1) / factorial;\n        for (int mask\
    \ = 0; mask < int(series.size()); mask++) {\n            result[mask] += power[mask]\
    \ * inverse_factorial;\n        }\n        power = naive_product(power, series);\n\
    \    }\n    return result;\n}\n\nvoid test_randomized() {\n    std::uint64_t state\
    \ = 0x9e3779b97f4a7c15ULL;\n    auto random = [&]() {\n        state ^= state\
    \ << 7;\n        state ^= state >> 9;\n        return state;\n    };\n\n    for\
    \ (int trial = 0; trial < 300; trial++) {\n        int bit_count = int(random()\
    \ % 6);\n        int size = 1 << bit_count;\n        std::vector<Mint> logarithm(size);\n\
    \        logarithm[0] = 0;\n        for (int mask = 1; mask < size; mask++) logarithm[mask]\
    \ = random();\n\n        std::vector<Mint> series =\n            m1une::math::set_power_series_exp(logarithm);\n\
    \        assert(series == naive_exp(logarithm));\n        assert(m1une::math::set_power_series_log(series)\
    \ == logarithm);\n\n        std::vector<Mint> quotient(size), denominator(size);\n\
    \        denominator[0] = Mint(random() % 998244352ULL + 1);\n        for (int\
    \ mask = 0; mask < size; mask++) quotient[mask] = random();\n        for (int\
    \ mask = 1; mask < size; mask++) denominator[mask] = random();\n        std::vector<Mint>\
    \ numerator = naive_product(quotient, denominator);\n        assert(\n       \
    \     m1une::math::set_power_series_divide(numerator, denominator) ==\n      \
    \      quotient\n        );\n        std::vector<Mint> inverse =\n           \
    \ m1une::math::set_power_series_inverse(denominator);\n        std::vector<Mint>\
    \ identity(size);\n        identity[0] = 1;\n        assert(naive_product(denominator,\
    \ inverse) == identity);\n\n        std::vector<Mint> normalized = series;\n \
    \       std::vector<Mint> cube = naive_product(\n            naive_product(normalized,\
    \ normalized),\n            normalized\n        );\n        assert(m1une::math::set_power_series_pow(normalized,\
    \ 3) == cube);\n        assert(\n            naive_product(\n                normalized,\n\
    \                m1une::math::set_power_series_pow(normalized, -1)\n         \
    \   ) == identity\n        );\n        assert(m1une::math::set_power_series_pow(normalized,\
    \ 0) == identity);\n        std::vector<Mint> square = naive_product(normalized,\
    \ normalized);\n        std::vector<Mint> root =\n            m1une::math::set_power_series_sqrt(square);\n\
    \        assert(naive_product(root, root) == square);\n    }\n}\n\n}  // namespace\n\
    \nint main() {\n    m1une::utilities::FastInput fast_input;\n    m1une::utilities::FastOutput\
    \ fast_output;\n\n    test_randomized();\n\n    int bit_count = 0;\n    fast_input\
    \ >> bit_count;\n    int size = 1 << bit_count;\n    std::vector<Mint> series(size);\n\
    \    for (Mint& value : series) fast_input >> value;\n    std::vector<Mint> result\
    \ = m1une::math::set_power_series_exp(series);\n    for (int mask = 0; mask <\
    \ size; mask++) {\n        if (mask != 0) fast_output << ' ';\n        fast_output\
    \ << result[mask].val();\n    }\n    fast_output << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/exp_of_set_power_series\"\
    \n\n#include \"../../math/modint.hpp\"\n#include \"../../math/set_power_series.hpp\"\
    \n#include \"../../utilities/fast_io.hpp\"\n\n#include <bit>\n#include <cassert>\n\
    #include <cstdint>\n#include <vector>\n\nnamespace {\n\nusing Mint = m1une::math::modint998244353;\n\
    \nstd::vector<Mint> naive_product(\n    const std::vector<Mint>& first,\n    const\
    \ std::vector<Mint>& second\n) {\n    assert(first.size() == second.size());\n\
    \    std::vector<Mint> result(first.size());\n    for (int mask = 0; mask < int(first.size());\
    \ mask++) {\n        int submask = mask;\n        while (true) {\n           \
    \ result[mask] += first[submask] * second[mask ^ submask];\n            if (submask\
    \ == 0) break;\n            submask = (submask - 1) & mask;\n        }\n    }\n\
    \    return result;\n}\n\nstd::vector<Mint> naive_exp(const std::vector<Mint>&\
    \ series) {\n    int bit_count = std::countr_zero(series.size());\n    std::vector<Mint>\
    \ result(series.size());\n    std::vector<Mint> power(series.size());\n    power[0]\
    \ = 1;\n    Mint factorial = 1;\n    for (int exponent = 0; exponent <= bit_count;\
    \ exponent++) {\n        if (exponent > 0) factorial *= exponent;\n        Mint\
    \ inverse_factorial = Mint(1) / factorial;\n        for (int mask = 0; mask <\
    \ int(series.size()); mask++) {\n            result[mask] += power[mask] * inverse_factorial;\n\
    \        }\n        power = naive_product(power, series);\n    }\n    return result;\n\
    }\n\nvoid test_randomized() {\n    std::uint64_t state = 0x9e3779b97f4a7c15ULL;\n\
    \    auto random = [&]() {\n        state ^= state << 7;\n        state ^= state\
    \ >> 9;\n        return state;\n    };\n\n    for (int trial = 0; trial < 300;\
    \ trial++) {\n        int bit_count = int(random() % 6);\n        int size = 1\
    \ << bit_count;\n        std::vector<Mint> logarithm(size);\n        logarithm[0]\
    \ = 0;\n        for (int mask = 1; mask < size; mask++) logarithm[mask] = random();\n\
    \n        std::vector<Mint> series =\n            m1une::math::set_power_series_exp(logarithm);\n\
    \        assert(series == naive_exp(logarithm));\n        assert(m1une::math::set_power_series_log(series)\
    \ == logarithm);\n\n        std::vector<Mint> quotient(size), denominator(size);\n\
    \        denominator[0] = Mint(random() % 998244352ULL + 1);\n        for (int\
    \ mask = 0; mask < size; mask++) quotient[mask] = random();\n        for (int\
    \ mask = 1; mask < size; mask++) denominator[mask] = random();\n        std::vector<Mint>\
    \ numerator = naive_product(quotient, denominator);\n        assert(\n       \
    \     m1une::math::set_power_series_divide(numerator, denominator) ==\n      \
    \      quotient\n        );\n        std::vector<Mint> inverse =\n           \
    \ m1une::math::set_power_series_inverse(denominator);\n        std::vector<Mint>\
    \ identity(size);\n        identity[0] = 1;\n        assert(naive_product(denominator,\
    \ inverse) == identity);\n\n        std::vector<Mint> normalized = series;\n \
    \       std::vector<Mint> cube = naive_product(\n            naive_product(normalized,\
    \ normalized),\n            normalized\n        );\n        assert(m1une::math::set_power_series_pow(normalized,\
    \ 3) == cube);\n        assert(\n            naive_product(\n                normalized,\n\
    \                m1une::math::set_power_series_pow(normalized, -1)\n         \
    \   ) == identity\n        );\n        assert(m1une::math::set_power_series_pow(normalized,\
    \ 0) == identity);\n        std::vector<Mint> square = naive_product(normalized,\
    \ normalized);\n        std::vector<Mint> root =\n            m1une::math::set_power_series_sqrt(square);\n\
    \        assert(naive_product(root, root) == square);\n    }\n}\n\n}  // namespace\n\
    \nint main() {\n    m1une::utilities::FastInput fast_input;\n    m1une::utilities::FastOutput\
    \ fast_output;\n\n    test_randomized();\n\n    int bit_count = 0;\n    fast_input\
    \ >> bit_count;\n    int size = 1 << bit_count;\n    std::vector<Mint> series(size);\n\
    \    for (Mint& value : series) fast_input >> value;\n    std::vector<Mint> result\
    \ = m1une::math::set_power_series_exp(series);\n    for (int mask = 0; mask <\
    \ size; mask++) {\n        if (mask != 0) fast_output << ' ';\n        fast_output\
    \ << result[mask].val();\n    }\n    fast_output << '\\n';\n}\n"
  dependsOn:
  - math/modint.hpp
  - math/set_power_series.hpp
  - math/subset_convolution.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/math/set_power_series_exp.test.cpp
  requiredBy: []
  timestamp: '2026-12-30 22:09:21+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/math/set_power_series_exp.test.cpp
layout: document
redirect_from:
- /verify/verify/math/set_power_series_exp.test.cpp
- /verify/verify/math/set_power_series_exp.test.cpp.html
title: verify/math/set_power_series_exp.test.cpp
---
