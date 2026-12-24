---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: geometry/circle.hpp
    title: Circles
  - icon: ':heavy_check_mark:'
    path: geometry/convex_decomposition.hpp
    title: Convex Decomposition
  - icon: ':heavy_check_mark:'
    path: geometry/convex_hull.hpp
    title: Convex Hull
  - icon: ':heavy_check_mark:'
    path: geometry/convex_polygon.hpp
    title: Convex Polygons
  - icon: ':heavy_check_mark:'
    path: geometry/detail/convex_polygon_normalize.hpp
    title: geometry/detail/convex_polygon_normalize.hpp
  - icon: ':heavy_check_mark:'
    path: geometry/detail/floating_predicate.hpp
    title: geometry/detail/floating_predicate.hpp
  - icon: ':heavy_check_mark:'
    path: geometry/half_plane_intersection.hpp
    title: Half-Plane Intersection
  - icon: ':heavy_check_mark:'
    path: geometry/linear.hpp
    title: Linear Objects
  - icon: ':heavy_check_mark:'
    path: geometry/minkowski_sum.hpp
    title: Minkowski Sum
  - icon: ':heavy_check_mark:'
    path: geometry/point.hpp
    title: 2D Point and Predicates
  - icon: ':heavy_check_mark:'
    path: geometry/point.hpp
    title: 2D Point and Predicates
  - icon: ':heavy_check_mark:'
    path: geometry/polygon.hpp
    title: Polygons
  - icon: ':heavy_check_mark:'
    path: utilities/detail/fixed_int.hpp
    title: utilities/detail/fixed_int.hpp
  - icon: ':heavy_check_mark:'
    path: utilities/fast_io.hpp
    title: Fast IO
  - icon: ':heavy_check_mark:'
    path: utilities/int256.hpp
    title: Int256
  - icon: ':heavy_check_mark:'
    path: utilities/int512.hpp
    title: Int512
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_3_B
    links:
    - https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_3_B
  bundledCode: "#line 1 \"verify/geometry/convex_decomposition.test.cpp\"\n#define\
    \ PROBLEM \"https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_3_B\"\
    \n\n#line 1 \"geometry/convex_decomposition.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <cassert>\n#include <cmath>\n#include <cstddef>\n#include <cstdint>\n\
    #include <deque>\n#include <limits>\n#include <map>\n#include <memory>\n#include\
    \ <optional>\n#include <type_traits>\n#include <utility>\n#include <vector>\n\n\
    #line 1 \"utilities/int256.hpp\"\n\n\n\n#include <string>\n#include <string_view>\n\
    \n#line 1 \"utilities/detail/fixed_int.hpp\"\n\n\n\n#line 5 \"utilities/detail/fixed_int.hpp\"\
    \n#include <array>\n#include <concepts>\n#line 9 \"utilities/detail/fixed_int.hpp\"\
    \n#include <istream>\n#include <ostream>\n#include <stdexcept>\n#line 16 \"utilities/detail/fixed_int.hpp\"\
    \n\nnamespace m1une {\nnamespace utilities {\nnamespace detail {\n\n// A signed\
    \ two's-complement integer whose arithmetic wraps modulo 2^Bits.\n// Public aliases\
    \ select contest-friendly fixed widths in int*.hpp.\ntemplate <std::size_t Bits>\n\
    class FixedInt {\n    static_assert(Bits >= 64);\n    static_assert(Bits % 64\
    \ == 0);\n\n   private:\n    static constexpr std::size_t limb_count = Bits /\
    \ 64;\n    using LimbArray = std::array<std::uint64_t, limb_count>;\n\n   public:\n\
    \    static constexpr std::size_t bit_width = Bits;\n\n    constexpr FixedInt()\
    \ = default;\n\n    template <std::integral Integer>\n    constexpr FixedInt(Integer\
    \ value) {\n        static_assert(sizeof(Integer) <= sizeof(std::uint64_t));\n\
    \        if constexpr (std::signed_integral<Integer>) {\n            const std::uint64_t\
    \ extension =\n                value < 0 ? ~std::uint64_t(0) : std::uint64_t(0);\n\
    \            limbs_.fill(extension);\n            limbs_[0] = static_cast<std::uint64_t>(\n\
    \                static_cast<std::int64_t>(value)\n            );\n        } else\
    \ {\n            limbs_[0] = static_cast<std::uint64_t>(value);\n        }\n \
    \   }\n\n    explicit FixedInt(std::string_view text) { read(text); }\n\n    FixedInt&\
    \ operator=(std::string_view text) {\n        read(text);\n        return *this;\n\
    \    }\n\n    void read(std::string_view text) {\n        if (text.empty()) {\n\
    \            throw std::invalid_argument(\"empty fixed-width integer\");\n   \
    \     }\n        const bool negative = text.front() == '-';\n        std::size_t\
    \ position =\n            (text.front() == '-' || text.front() == '+') ? 1 : 0;\n\
    \        if (position == text.size()) {\n            throw std::invalid_argument(\"\
    invalid fixed-width integer\");\n        }\n\n        FixedInt result;\n     \
    \   for (; position < text.size(); ++position) {\n            const char digit\
    \ = text[position];\n            if (digit < '0' || digit > '9') {\n         \
    \       throw std::invalid_argument(\"invalid fixed-width integer\");\n      \
    \      }\n            result.multiply_unsigned_small(10);\n            result\
    \ += FixedInt(static_cast<unsigned>(digit - '0'));\n        }\n        *this =\
    \ negative ? -result : result;\n    }\n\n    constexpr bool is_zero() const {\n\
    \        for (const std::uint64_t limb : limbs_) {\n            if (limb != 0)\
    \ return false;\n        }\n        return true;\n    }\n\n    constexpr bool\
    \ is_negative() const {\n        return (limbs_.back() >> 63) != 0;\n    }\n\n\
    \    constexpr int sign() const {\n        if (is_zero()) return 0;\n        return\
    \ is_negative() ? -1 : 1;\n    }\n\n    constexpr FixedInt operator+() const {\
    \ return *this; }\n\n    constexpr FixedInt operator-() const {\n        FixedInt\
    \ result;\n        result.limbs_ = limbs_;\n        negate_unsigned(result.limbs_);\n\
    \        return result;\n    }\n\n    constexpr FixedInt& operator+=(const FixedInt&\
    \ other) {\n        __uint128_t carry = 0;\n        for (std::size_t index = 0;\
    \ index < limb_count; ++index) {\n            const __uint128_t current =\n  \
    \              __uint128_t(limbs_[index]) + other.limbs_[index] + carry;\n   \
    \         limbs_[index] = static_cast<std::uint64_t>(current);\n            carry\
    \ = current >> 64;\n        }\n        return *this;\n    }\n\n    constexpr FixedInt&\
    \ operator-=(const FixedInt& other) {\n        return *this += -other;\n    }\n\
    \n    constexpr FixedInt& operator*=(const FixedInt& other) {\n        LimbArray\
    \ product{};\n        for (std::size_t first = 0; first < limb_count; ++first)\
    \ {\n            __uint128_t carry = 0;\n            for (\n                std::size_t\
    \ second = 0;\n                first + second < limb_count;\n                ++second\n\
    \            ) {\n                const std::size_t position = first + second;\n\
    \                const __uint128_t current =\n                    __uint128_t(limbs_[first])\
    \ * other.limbs_[second] +\n                    product[position] + carry;\n \
    \               product[position] = static_cast<std::uint64_t>(current);\n   \
    \             carry = current >> 64;\n            }\n        }\n        limbs_\
    \ = product;\n        return *this;\n    }\n\n    constexpr FixedInt& multiply_small(std::uint64_t\
    \ value) {\n        multiply_unsigned_small(value);\n        return *this;\n \
    \   }\n\n    constexpr FixedInt& operator/=(const FixedInt& other) {\n       \
    \ return *this = divmod(*this, other).first;\n    }\n\n    constexpr FixedInt&\
    \ operator%=(const FixedInt& other) {\n        return *this = divmod(*this, other).second;\n\
    \    }\n\n    std::string to_string() const {\n        if (is_zero()) return \"\
    0\";\n        const bool negative = is_negative();\n        LimbArray magnitude\
    \ = unsigned_magnitude();\n\n        constexpr std::size_t chunk_capacity =\n\
    \            (Bits * 30103 / 100000 + 9) / 9;\n        std::array<std::uint32_t,\
    \ chunk_capacity> chunks{};\n        std::size_t chunk_count = 0;\n        while\
    \ (!magnitude_is_zero(magnitude)) {\n            chunks[chunk_count++] = static_cast<std::uint32_t>(\n\
    \                divide_unsigned_by_small(magnitude, 1000000000)\n           \
    \ );\n        }\n\n        std::string result;\n        result.reserve(chunk_count\
    \ * 9 + negative);\n        if (negative) result.push_back('-');\n        result\
    \ += std::to_string(chunks[chunk_count - 1]);\n        char digits[9];\n     \
    \   while (--chunk_count != 0) {\n            std::uint32_t chunk = chunks[chunk_count\
    \ - 1];\n            for (int index = 8; index >= 0; --index) {\n            \
    \    digits[index] = static_cast<char>('0' + chunk % 10);\n                chunk\
    \ /= 10;\n            }\n            result.append(digits, 9);\n        }\n  \
    \      return result;\n    }\n\n    friend constexpr std::pair<FixedInt, FixedInt>\
    \ divmod(\n        const FixedInt& dividend,\n        const FixedInt& divisor\n\
    \    ) {\n        if (divisor.is_zero()) {\n            throw std::domain_error(\"\
    fixed-width integer division by zero\");\n        }\n\n        const bool quotient_negative\
    \ =\n            dividend.is_negative() != divisor.is_negative();\n        const\
    \ bool remainder_negative = dividend.is_negative();\n        auto [quotient_limbs,\
    \ remainder_limbs] = divide_unsigned(\n            dividend.unsigned_magnitude(),\
    \ divisor.unsigned_magnitude()\n        );\n\n        FixedInt quotient;\n   \
    \     FixedInt remainder;\n        quotient.limbs_ = quotient_limbs;\n       \
    \ remainder.limbs_ = remainder_limbs;\n        if (quotient_negative) quotient\
    \ = -quotient;\n        if (remainder_negative) remainder = -remainder;\n    \
    \    return std::make_pair(quotient, remainder);\n    }\n\n    friend constexpr\
    \ std::pair<FixedInt, std::int64_t> divmod_small(\n        const FixedInt& dividend,\n\
    \        std::uint32_t divisor\n    ) {\n        if (divisor == 0) {\n       \
    \     throw std::domain_error(\"fixed-width integer division by zero\");\n   \
    \     }\n\n        LimbArray quotient_limbs = dividend.unsigned_magnitude();\n\
    \        const std::uint64_t unsigned_remainder =\n            divide_unsigned_by_small(quotient_limbs,\
    \ divisor);\n        FixedInt quotient;\n        quotient.limbs_ = quotient_limbs;\n\
    \        if (dividend.is_negative()) quotient = -quotient;\n        const std::int64_t\
    \ remainder = dividend.is_negative()\n                                       \
    \    ? -std::int64_t(unsigned_remainder)\n                                   \
    \        : std::int64_t(unsigned_remainder);\n        return std::make_pair(quotient,\
    \ remainder);\n    }\n\n    friend constexpr std::int64_t mod_small(\n       \
    \ const FixedInt& dividend,\n        std::uint32_t divisor\n    ) {\n        if\
    \ (divisor == 0) {\n            throw std::domain_error(\"fixed-width integer\
    \ division by zero\");\n        }\n        const bool negative = dividend.is_negative();\n\
    \        const std::uint64_t remainder = negative\n                          \
    \                  ? remainder_unsigned_by_small(\n                          \
    \                        dividend.unsigned_magnitude(),\n                    \
    \                              divisor\n                                     \
    \         )\n                                            : remainder_unsigned_by_small(\n\
    \                                                  dividend.limbs_, divisor\n\
    \                                              );\n        return negative ? -std::int64_t(remainder)\n\
    \                        : std::int64_t(remainder);\n    }\n\n    friend constexpr\
    \ FixedInt operator+(\n        FixedInt first,\n        const FixedInt& second\n\
    \    ) {\n        return first += second;\n    }\n\n    friend constexpr FixedInt\
    \ operator-(\n        FixedInt first,\n        const FixedInt& second\n    ) {\n\
    \        return first -= second;\n    }\n\n    friend constexpr FixedInt operator*(\n\
    \        FixedInt first,\n        const FixedInt& second\n    ) {\n        return\
    \ first *= second;\n    }\n\n    friend constexpr FixedInt operator/(\n      \
    \  FixedInt first,\n        const FixedInt& second\n    ) {\n        return first\
    \ /= second;\n    }\n\n    friend constexpr FixedInt operator%(\n        FixedInt\
    \ first,\n        const FixedInt& second\n    ) {\n        return first %= second;\n\
    \    }\n\n    friend constexpr bool operator==(\n        const FixedInt& first,\n\
    \        const FixedInt& second\n    ) = default;\n\n    friend constexpr bool\
    \ operator<(\n        const FixedInt& first,\n        const FixedInt& second\n\
    \    ) {\n        const bool first_negative = first.is_negative();\n        const\
    \ bool second_negative = second.is_negative();\n        if (first_negative !=\
    \ second_negative) return first_negative;\n        return compare_unsigned(first.limbs_,\
    \ second.limbs_) < 0;\n    }\n\n    friend constexpr bool operator!=(\n      \
    \  const FixedInt& first,\n        const FixedInt& second\n    ) {\n        return\
    \ !(first == second);\n    }\n\n    friend constexpr bool operator>(\n       \
    \ const FixedInt& first,\n        const FixedInt& second\n    ) {\n        return\
    \ second < first;\n    }\n\n    friend constexpr bool operator<=(\n        const\
    \ FixedInt& first,\n        const FixedInt& second\n    ) {\n        return !(second\
    \ < first);\n    }\n\n    friend constexpr bool operator>=(\n        const FixedInt&\
    \ first,\n        const FixedInt& second\n    ) {\n        return !(first < second);\n\
    \    }\n\n    friend std::ostream& operator<<(\n        std::ostream& output,\n\
    \        const FixedInt& value\n    ) {\n        return output << value.to_string();\n\
    \    }\n\n    friend std::istream& operator>>(\n        std::istream& input,\n\
    \        FixedInt& value\n    ) {\n        std::string text;\n        if (input\
    \ >> text) value.read(text);\n        return input;\n    }\n\n   private:\n  \
    \  LimbArray limbs_{};\n\n    constexpr LimbArray unsigned_magnitude() const {\n\
    \        LimbArray result = limbs_;\n        if (is_negative()) negate_unsigned(result);\n\
    \        return result;\n    }\n\n    constexpr void multiply_unsigned_small(std::uint64_t\
    \ value) {\n        __uint128_t carry = 0;\n        for (std::size_t index = 0;\
    \ index < limb_count; ++index) {\n            const __uint128_t current =\n  \
    \              __uint128_t(limbs_[index]) * value + carry;\n            limbs_[index]\
    \ = static_cast<std::uint64_t>(current);\n            carry = current >> 64;\n\
    \        }\n    }\n\n    static constexpr void negate_unsigned(LimbArray& value)\
    \ {\n        for (std::uint64_t& limb : value) limb = ~limb;\n        for (std::size_t\
    \ index = 0; index < limb_count; ++index) {\n            if (++value[index] !=\
    \ 0) break;\n        }\n    }\n\n    static constexpr int compare_unsigned(\n\
    \        const LimbArray& first,\n        const LimbArray& second\n    ) {\n \
    \       for (std::size_t offset = 0; offset < limb_count; ++offset) {\n      \
    \      const std::size_t index = limb_count - 1 - offset;\n            if (first[index]\
    \ != second[index]) {\n                return first[index] < second[index] ? -1\
    \ : 1;\n            }\n        }\n        return 0;\n    }\n\n    static constexpr\
    \ void subtract_unsigned(\n        LimbArray& first,\n        const LimbArray&\
    \ second\n    ) {\n        std::uint64_t borrow = 0;\n        for (std::size_t\
    \ index = 0; index < limb_count; ++index) {\n            const std::uint64_t previous\
    \ = first[index];\n            first[index] -= second[index] + borrow;\n     \
    \       const bool addition_overflow =\n                borrow != 0 && second[index]\
    \ == ~std::uint64_t(0);\n            borrow = addition_overflow ||\n         \
    \            previous < second[index] + borrow;\n        }\n    }\n\n    static\
    \ constexpr void shift_left_one(LimbArray& value) {\n        std::uint64_t carry\
    \ = 0;\n        for (std::size_t index = 0; index < limb_count; ++index) {\n \
    \           const std::uint64_t next_carry = value[index] >> 63;\n           \
    \ value[index] = (value[index] << 1) | carry;\n            carry = next_carry;\n\
    \        }\n    }\n\n    static constexpr std::pair<LimbArray, LimbArray> divide_unsigned(\n\
    \        const LimbArray& dividend,\n        const LimbArray& divisor\n    ) {\n\
    \        LimbArray quotient{};\n        LimbArray remainder{};\n        for (std::size_t\
    \ offset = 0; offset < Bits; ++offset) {\n            const std::size_t bit =\
    \ Bits - 1 - offset;\n            shift_left_one(remainder);\n            remainder[0]\
    \ |=\n                (dividend[bit / 64] >> (bit % 64)) & std::uint64_t(1);\n\
    \            if (compare_unsigned(remainder, divisor) >= 0) {\n              \
    \  subtract_unsigned(remainder, divisor);\n                quotient[bit / 64]\
    \ |= std::uint64_t(1) << (bit % 64);\n            }\n        }\n        return\
    \ std::make_pair(quotient, remainder);\n    }\n\n    static bool magnitude_is_zero(const\
    \ LimbArray& value) {\n        for (const std::uint64_t limb : value) {\n    \
    \        if (limb != 0) return false;\n        }\n        return true;\n    }\n\
    \n    static constexpr std::uint64_t divide_unsigned_by_small(\n        LimbArray&\
    \ value,\n        std::uint32_t divisor\n    ) {\n        std::uint64_t remainder\
    \ = 0;\n        for (std::size_t offset = 0; offset < limb_count; ++offset) {\n\
    \            const std::size_t index = limb_count - 1 - offset;\n            const\
    \ std::uint64_t high =\n                (remainder << 32) | (value[index] >> 32);\n\
    \            const std::uint64_t quotient_high = high / divisor;\n           \
    \ remainder = high % divisor;\n            const std::uint64_t low =\n       \
    \         (remainder << 32) | std::uint32_t(value[index]);\n            const\
    \ std::uint64_t quotient_low = low / divisor;\n            remainder = low % divisor;\n\
    \            value[index] = (quotient_high << 32) | quotient_low;\n        }\n\
    \        return remainder;\n    }\n\n    static constexpr std::uint64_t remainder_unsigned_by_small(\n\
    \        const LimbArray& value,\n        std::uint32_t divisor\n    ) {\n   \
    \     std::uint64_t remainder = 0;\n        for (std::size_t offset = 0; offset\
    \ < limb_count; ++offset) {\n            const std::size_t index = limb_count\
    \ - 1 - offset;\n            remainder = ((remainder << 32) | (value[index] >>\
    \ 32)) % divisor;\n            remainder =\n                ((remainder << 32)\
    \ | std::uint32_t(value[index])) % divisor;\n        }\n        return remainder;\n\
    \    }\n\n};\n\n}  // namespace detail\n}  // namespace utilities\n}  // namespace\
    \ m1une\n\n\n#line 8 \"utilities/int256.hpp\"\n\nnamespace m1une {\nnamespace\
    \ utilities {\n\nusing Int256 = detail::FixedInt<256>;\nusing i256 = Int256;\n\
    \ninline Int256 parse_int256(std::string_view text) {\n    return Int256(text);\n\
    }\n\ninline std::string to_string(const Int256& value) {\n    return value.to_string();\n\
    }\n\n}  // namespace utilities\n}  // namespace m1une\n\n\n#line 1 \"utilities/int512.hpp\"\
    \n\n\n\n#line 6 \"utilities/int512.hpp\"\n\n#line 8 \"utilities/int512.hpp\"\n\
    \nnamespace m1une {\nnamespace utilities {\n\nusing Int512 = detail::FixedInt<512>;\n\
    using i512 = Int512;\n\ninline Int512 parse_int512(std::string_view text) {\n\
    \    return Int512(text);\n}\n\ninline std::string to_string(const Int512& value)\
    \ {\n    return value.to_string();\n}\n\n}  // namespace utilities\n}  // namespace\
    \ m1une\n\n\n#line 1 \"geometry/polygon.hpp\"\n\n\n\n#line 9 \"geometry/polygon.hpp\"\
    \n#include <iterator>\n#line 11 \"geometry/polygon.hpp\"\n#include <numeric>\n\
    #include <numbers>\n#line 14 \"geometry/polygon.hpp\"\n#include <set>\n#line 17\
    \ \"geometry/polygon.hpp\"\n\n#line 1 \"geometry/circle.hpp\"\n\n\n\n#line 13\
    \ \"geometry/circle.hpp\"\n\n#line 1 \"geometry/linear.hpp\"\n\n\n\n#line 7 \"\
    geometry/linear.hpp\"\n\n#line 1 \"geometry/point.hpp\"\n\n\n\n#line 10 \"geometry/point.hpp\"\
    \n\n#line 1 \"geometry/detail/floating_predicate.hpp\"\n\n\n\nnamespace m1une\
    \ {\nnamespace geometry {\nnamespace predicate_detail {\n\ntemplate <typename\
    \ T>\nconstexpr T absolute(T value) {\n    return value < T(0) ? -value : value;\n\
    }\n\ntemplate <typename T>\nconstexpr T max_value(T first, T second) {\n    return\
    \ first < second ? second : first;\n}\n\ntemplate <typename T>\nconstexpr T vector_scale(T\
    \ x, T y) {\n    return max_value(absolute(x), absolute(y));\n}\n\ntemplate <bool\
    \ Exact, typename T>\nconstexpr int scaled_sign(T value, T scale, long double\
    \ eps) {\n    if constexpr (Exact) {\n        return (value > T(0)) - (value <\
    \ T(0));\n    } else {\n        const T tolerance = T(eps) * scale;\n        return\
    \ (value > tolerance) - (value < -tolerance);\n    }\n}\n\ntemplate <bool Exact,\
    \ typename T>\nconstexpr T determinant_scale(T ax, T ay, T bx, T by) {\n    if\
    \ constexpr (Exact) {\n        return T(0);\n    } else {\n        return vector_scale(ax,\
    \ ay) * vector_scale(bx, by);\n    }\n}\n\ntemplate <bool Exact, typename T>\n\
    constexpr int determinant_sign(\n    T ax,\n    T ay,\n    T bx,\n    T by,\n\
    \    long double eps\n) {\n    const T determinant = ax * by - ay * bx;\n    return\
    \ scaled_sign<Exact>(\n        determinant,\n        determinant_scale<Exact>(ax,\
    \ ay, bx, by),\n        eps\n    );\n}\n\ntemplate <bool Exact, typename T>\n\
    constexpr int orientation_sign(\n    T direction_x,\n    T direction_y,\n    T\
    \ offset_x,\n    T offset_y,\n    long double eps\n) {\n    const T determinant\
    \ =\n        direction_x * offset_y - direction_y * offset_x;\n    T scale = T(0);\n\
    \    if constexpr (!Exact) {\n        const T direction_scale =\n            vector_scale(direction_x,\
    \ direction_y);\n        scale = direction_scale * max_value(\n            direction_scale,\n\
    \            vector_scale(offset_x, offset_y)\n        );\n    }\n    return scaled_sign<Exact>(determinant,\
    \ scale, eps);\n}\n\ntemplate <bool Exact, typename T>\nconstexpr int dot_sign(\n\
    \    T ax,\n    T ay,\n    T bx,\n    T by,\n    long double eps\n) {\n    const\
    \ T value = ax * bx + ay * by;\n    T scale = T(0);\n    if constexpr (!Exact)\
    \ {\n        scale = vector_scale(ax, ay) * vector_scale(bx, by);\n    }\n   \
    \ return scaled_sign<Exact>(value, scale, eps);\n}\n\n}  // namespace predicate_detail\n\
    }  // namespace geometry\n}  // namespace m1une\n\n\n#line 12 \"geometry/point.hpp\"\
    \n\nnamespace m1une {\nnamespace geometry {\n\ntemplate <typename T>\nconcept\
    \ Coordinate = !std::same_as<std::remove_cv_t<T>, bool> &&\n    (std::is_arithmetic_v<T>\
    \ ||\n     (std::copyable<T> && std::totally_ordered<T> && requires(T a, T b)\
    \ {\n         T(0);\n         T(1);\n         static_cast<long double>(a);\n \
    \        { +a } -> std::same_as<T>;\n         { -a } -> std::same_as<T>;\n   \
    \      { a + b } -> std::same_as<T>;\n         { a - b } -> std::same_as<T>;\n\
    \         { a * b } -> std::same_as<T>;\n         { a / b } -> std::same_as<T>;\n\
    \         { a += b } -> std::same_as<T&>;\n         { a -= b } -> std::same_as<T&>;\n\
    \     }));\n\n// Custom coordinate types keep their own exact arithmetic.\ntemplate\
    \ <typename T>\nconcept ExactCoordinate = Coordinate<T> && !std::floating_point<T>;\n\
    \ntemplate <Coordinate T>\nusing wide_type = std::conditional_t<std::integral<T>,\
    \ __int128_t,\n    std::conditional_t<std::floating_point<T>, long double, T>>;\n\
    \ntemplate <Coordinate T>\nstruct Point {\n    using coordinate_type = T;\n\n\
    \    T x;\n    T y;\n\n    constexpr Point() : x(0), y(0) {}\n    constexpr Point(T\
    \ x_value, T y_value) : x(x_value), y(y_value) {}\n\n    template <Coordinate\
    \ U>\n    explicit constexpr Point(const Point<U>& other)\n        : x(static_cast<T>(other.x)),\
    \ y(static_cast<T>(other.y)) {}\n\n    constexpr Point& operator+=(const Point&\
    \ other) {\n        x += other.x;\n        y += other.y;\n        return *this;\n\
    \    }\n\n    constexpr Point& operator-=(const Point& other) {\n        x -=\
    \ other.x;\n        y -= other.y;\n        return *this;\n    }\n\n    constexpr\
    \ Point operator+() const {\n        return *this;\n    }\n\n    constexpr Point\
    \ operator-() const {\n        return Point(-x, -y);\n    }\n\n    friend constexpr\
    \ Point operator+(Point left, const Point& right) {\n        return left += right;\n\
    \    }\n\n    friend constexpr Point operator-(Point left, const Point& right)\
    \ {\n        return left -= right;\n    }\n\n    friend constexpr bool operator==(const\
    \ Point&, const Point&) = default;\n\n    friend constexpr bool operator<(const\
    \ Point& left, const Point& right) {\n        if (left.x != right.x) return left.x\
    \ < right.x;\n        return left.y < right.y;\n    }\n};\n\n// Attach arbitrary\
    \ metadata without changing coordinate semantics.\n// Arithmetic and conversions\
    \ inherited from Point return ordinary points.\ntemplate <Coordinate T, typename\
    \ Data>\nstruct PointWithData : Point<T> {\n    Data data;\n\n    constexpr PointWithData()\
    \ requires std::default_initializable<Data>\n        : Point<T>(), data() {}\n\
    \n    constexpr PointWithData(T x, T y)\n        requires std::default_initializable<Data>\n\
    \        : Point<T>(x, y), data() {}\n\n    constexpr PointWithData(T x, T y,\
    \ Data value)\n        : Point<T>(x, y), data(std::move(value)) {}\n\n    constexpr\
    \ PointWithData(Point<T> point, Data value)\n        : Point<T>(std::move(point)),\
    \ data(std::move(value)) {}\n};\n\n// User-defined records may publicly derive\
    \ from Point<T> as well.\ntemplate <typename P>\nconcept PointRecord = requires\
    \ {\n    typename P::coordinate_type;\n    requires Coordinate<typename P::coordinate_type>;\n\
    \    requires std::derived_from<P, Point<typename P::coordinate_type>>;\n};\n\n\
    // Explicitly discard metadata for APIs that construct new geometric objects.\n\
    template <PointRecord P>\nstd::vector<Point<typename P::coordinate_type>> to_points(\n\
    \    const std::vector<P>& records\n) {\n    using T = typename P::coordinate_type;\n\
    \    std::vector<Point<T>> result;\n    result.reserve(records.size());\n    for\
    \ (const Point<T>& point : records) result.push_back(point);\n    return result;\n\
    }\n\ntemplate <Coordinate T>\nconstexpr Point<long double> centroid(const Point<T>&\
    \ point) {\n    return Point<long double>(point);\n}\n\ntemplate <Coordinate T,\
    \ typename Scalar>\nrequires (std::is_arithmetic_v<Scalar> || Coordinate<Scalar>)\n\
    constexpr auto operator*(const Point<T>& point, Scalar scalar) {\n    using Result\
    \ = std::common_type_t<T, Scalar>;\n    return Point<Result>(\n        Result(point.x)\
    \ * Result(scalar),\n        Result(point.y) * Result(scalar)\n    );\n}\n\ntemplate\
    \ <typename Scalar, Coordinate T>\nrequires (std::is_arithmetic_v<Scalar> || Coordinate<Scalar>)\n\
    constexpr auto operator*(Scalar scalar, const Point<T>& point) {\n    return point\
    \ * scalar;\n}\n\ntemplate <Coordinate T, typename Scalar>\nrequires (std::is_arithmetic_v<Scalar>\
    \ || Coordinate<Scalar>)\nconstexpr auto operator/(const Point<T>& point, Scalar\
    \ scalar) {\n    using Result = std::common_type_t<T, Scalar>;\n    return Point<Result>(\n\
    \        Result(point.x) / Result(scalar),\n        Result(point.y) / Result(scalar)\n\
    \    );\n}\n\ntemplate <Coordinate T>\nconstexpr wide_type<T> dot(const Point<T>&\
    \ a, const Point<T>& b) {\n    using W = wide_type<T>;\n    return W(a.x) * W(b.x)\
    \ + W(a.y) * W(b.y);\n}\n\ntemplate <Coordinate T>\nconstexpr wide_type<T> cross(const\
    \ Point<T>& a, const Point<T>& b) {\n    using W = wide_type<T>;\n    return W(a.x)\
    \ * W(b.y) - W(a.y) * W(b.x);\n}\n\ntemplate <Coordinate T>\nconstexpr wide_type<T>\
    \ cross(\n    const Point<T>& origin,\n    const Point<T>& a,\n    const Point<T>&\
    \ b\n) {\n    using W = wide_type<T>;\n    W ax = W(a.x) - W(origin.x);\n    W\
    \ ay = W(a.y) - W(origin.y);\n    W bx = W(b.x) - W(origin.x);\n    W by = W(b.y)\
    \ - W(origin.y);\n    return ax * by - ay * bx;\n}\n\ntemplate <Coordinate T>\n\
    constexpr wide_type<T> norm2(const Point<T>& point) {\n    return dot(point, point);\n\
    }\n\ntemplate <Coordinate T>\nconstexpr wide_type<T> distance2(const Point<T>&\
    \ a, const Point<T>& b) {\n    using W = wide_type<T>;\n    W dx = W(a.x) - W(b.x);\n\
    \    W dy = W(a.y) - W(b.y);\n    return dx * dx + dy * dy;\n}\n\ntemplate <Coordinate\
    \ T>\nlong double norm(const Point<T>& point) {\n    return std::hypot(\n    \
    \    static_cast<long double>(point.x),\n        static_cast<long double>(point.y)\n\
    \    );\n}\n\ntemplate <Coordinate T>\nlong double distance(const Point<T>& a,\
    \ const Point<T>& b) {\n    return std::hypot(\n        static_cast<long double>(a.x)\
    \ - static_cast<long double>(b.x),\n        static_cast<long double>(a.y) - static_cast<long\
    \ double>(b.y)\n    );\n}\n\ntemplate <Coordinate T, typename M, typename N>\n\
    requires (std::is_arithmetic_v<M> || Coordinate<M>) &&\n         (std::is_arithmetic_v<N>\
    \ || Coordinate<N>)\nconstexpr Point<long double> internal_division_point(\n \
    \   const Point<T>& a,\n    const Point<T>& b,\n    M m,\n    N n\n) {\n    long\
    \ double first_ratio = static_cast<long double>(m);\n    long double second_ratio\
    \ = static_cast<long double>(n);\n    long double denominator = first_ratio +\
    \ second_ratio;\n    assert(denominator != 0);\n    Point<long double> first(a);\n\
    \    Point<long double> direction = Point<long double>(b) - first;\n    return\
    \ first + direction * (first_ratio / denominator);\n}\n\ntemplate <Coordinate\
    \ T, typename M, typename N>\nrequires (std::is_arithmetic_v<M> || Coordinate<M>)\
    \ &&\n         (std::is_arithmetic_v<N> || Coordinate<N>)\nconstexpr Point<long\
    \ double> external_division_point(\n    const Point<T>& a,\n    const Point<T>&\
    \ b,\n    M m,\n    N n\n) {\n    long double first_ratio = static_cast<long double>(m);\n\
    \    long double second_ratio = static_cast<long double>(n);\n    long double\
    \ denominator = first_ratio - second_ratio;\n    assert(denominator != 0);\n \
    \   Point<long double> first(a);\n    Point<long double> direction = Point<long\
    \ double>(b) - first;\n    return first + direction * (first_ratio / denominator);\n\
    }\n\ntemplate <Coordinate T>\nconstexpr int sign(wide_type<T> value, long double\
    \ eps = 1e-12L) {\n    return predicate_detail::scaled_sign<ExactCoordinate<T>>(\n\
    \        value,\n        wide_type<T>(1),\n        eps\n    );\n}\n\ntemplate\
    \ <Coordinate T>\nconstexpr int orientation(\n    const Point<T>& a,\n    const\
    \ Point<T>& b,\n    const Point<T>& c,\n    long double eps = 1e-12L\n) {\n  \
    \  using W = wide_type<T>;\n    const W first_x = W(b.x) - W(a.x);\n    const\
    \ W first_y = W(b.y) - W(a.y);\n    const W second_x = W(c.x) - W(a.x);\n    const\
    \ W second_y = W(c.y) - W(a.y);\n    return predicate_detail::orientation_sign<ExactCoordinate<T>>(\n\
    \        first_x,\n        first_y,\n        second_x,\n        second_y,\n  \
    \      eps\n    );\n}\n\ntemplate <Coordinate T>\nconstexpr bool collinear(\n\
    \    const Point<T>& a,\n    const Point<T>& b,\n    const Point<T>& c,\n    long\
    \ double eps = 1e-12L\n) {\n    return orientation(a, b, c, eps) == 0;\n}\n\n\
    template <Coordinate T>\nPoint<long double> rotate(const Point<T>& point, long\
    \ double angle) {\n    long double cosine = std::cos(angle);\n    long double\
    \ sine = std::sin(angle);\n    return Point<long double>(\n        static_cast<long\
    \ double>(point.x) * cosine -\n            static_cast<long double>(point.y) *\
    \ sine,\n        static_cast<long double>(point.x) * sine +\n            static_cast<long\
    \ double>(point.y) * cosine\n    );\n}\n\ntemplate <Coordinate T>\nPoint<long\
    \ double> normalized(const Point<T>& point) {\n    long double length = norm(point);\n\
    \    assert(length != 0);\n    return Point<long double>(\n        static_cast<long\
    \ double>(point.x) / length,\n        static_cast<long double>(point.y) / length\n\
    \    );\n}\n\n}  // namespace geometry\n}  // namespace m1une\n\n\n#line 9 \"\
    geometry/linear.hpp\"\n\nnamespace m1une {\nnamespace geometry {\n\ntemplate <Coordinate\
    \ T>\nstruct Line {\n    Point<T> a;\n    Point<T> b;\n};\n\ntemplate <Coordinate\
    \ T>\nstruct Segment {\n    Point<T> a;\n    Point<T> b;\n};\n\ntemplate <Coordinate\
    \ T>\nstruct Ray {\n    Point<T> origin;\n    Point<T> through;\n};\n\nenum class\
    \ LinearIntersectionKind {\n    Empty,\n    Point,\n    Segment,\n    Ray,\n \
    \   Line,\n};\n\nstruct LinearIntersection {\n    LinearIntersectionKind kind;\n\
    \    Point<long double> first;\n    Point<long double> second;\n};\n\nstruct ClosestPoints\
    \ {\n    Point<long double> first;\n    Point<long double> second;\n};\n\nnamespace\
    \ linear_intersection_detail {\n\ninline LinearIntersection make_empty() {\n \
    \   const Point<long double> zero;\n    return LinearIntersection{\n        LinearIntersectionKind::Empty,\n\
    \        zero,\n        zero,\n    };\n}\n\ntemplate <Coordinate T>\nLinearIntersection\
    \ make_point(const Point<T>& point) {\n    const Point<long double> converted(point);\n\
    \    return LinearIntersection{\n        LinearIntersectionKind::Point,\n    \
    \    converted,\n        converted,\n    };\n}\n\ntemplate <Coordinate T>\nLinearIntersection\
    \ make_object(\n    LinearIntersectionKind kind,\n    const Point<T>& first,\n\
    \    const Point<T>& second\n) {\n    return LinearIntersection{\n        kind,\n\
    \        Point<long double>(first),\n        Point<long double>(second),\n   \
    \ };\n}\n\n}  // namespace linear_intersection_detail\n\ntemplate <Coordinate\
    \ T>\nconstexpr Point<long double> centroid(const Segment<T>& segment) {\n   \
    \ return Point<long double>(\n        (\n            static_cast<long double>(segment.a.x)\
    \ +\n            static_cast<long double>(segment.b.x)\n        ) / 2,\n     \
    \   (\n            static_cast<long double>(segment.a.y) +\n            static_cast<long\
    \ double>(segment.b.y)\n        ) / 2\n    );\n}\n\ntemplate <Coordinate T>\n\
    bool on_line(\n    const Line<T>& line,\n    const Point<T>& point,\n    long\
    \ double eps = 1e-12L\n) {\n    assert(line.a != line.b);\n    return orientation(line.a,\
    \ line.b, point, eps) == 0;\n}\n\ntemplate <Coordinate T>\nbool parallel(const\
    \ Line<T>& first, const Line<T>& second, long double eps = 1e-12L) {\n    using\
    \ W = wide_type<T>;\n    W first_x = W(first.b.x) - W(first.a.x);\n    W first_y\
    \ = W(first.b.y) - W(first.a.y);\n    W second_x = W(second.b.x) - W(second.a.x);\n\
    \    W second_y = W(second.b.y) - W(second.a.y);\n    return predicate_detail::determinant_sign<ExactCoordinate<T>>(\n\
    \        first_x,\n        first_y,\n        second_x,\n        second_y,\n  \
    \      eps\n    ) == 0;\n}\n\ntemplate <Coordinate T>\nbool orthogonal(const Line<T>&\
    \ first, const Line<T>& second, long double eps = 1e-12L) {\n    using W = wide_type<T>;\n\
    \    W first_x = W(first.b.x) - W(first.a.x);\n    W first_y = W(first.b.y) -\
    \ W(first.a.y);\n    W second_x = W(second.b.x) - W(second.a.x);\n    W second_y\
    \ = W(second.b.y) - W(second.a.y);\n    return predicate_detail::dot_sign<ExactCoordinate<T>>(\n\
    \        first_x,\n        first_y,\n        second_x,\n        second_y,\n  \
    \      eps\n    ) == 0;\n}\n\ntemplate <Coordinate T>\nPoint<long double> projection(const\
    \ Line<T>& line, const Point<T>& point) {\n    assert(line.a != line.b);\n   \
    \ Point<long double> a(line.a);\n    Point<long double> direction(\n        static_cast<long\
    \ double>(line.b.x) - static_cast<long double>(line.a.x),\n        static_cast<long\
    \ double>(line.b.y) - static_cast<long double>(line.a.y)\n    );\n    Point<long\
    \ double> offset(\n        static_cast<long double>(point.x) - a.x,\n        static_cast<long\
    \ double>(point.y) - a.y\n    );\n    long double ratio = dot(offset, direction)\
    \ / dot(direction, direction);\n    return a + direction * ratio;\n}\n\ntemplate\
    \ <Coordinate T>\nPoint<long double> reflection(const Line<T>& line, const Point<T>&\
    \ point) {\n    Point<long double> projected = projection(line, point);\n    return\
    \ projected * 2.0L - Point<long double>(point);\n}\n\ntemplate <Coordinate T>\n\
    bool intersects(\n    const Line<T>& first,\n    const Line<T>& second,\n    long\
    \ double eps = 1e-12L\n) {\n    return !parallel(first, second, eps) || on_line(first,\
    \ second.a, eps);\n}\n\ntemplate <Coordinate T>\nbool on_segment(\n    const Segment<T>&\
    \ segment,\n    const Point<T>& point,\n    long double eps = 1e-12L\n) {\n  \
    \  if (orientation(segment.a, segment.b, point, eps) != 0) return false;\n   \
    \ using W = wide_type<T>;\n    const W direction_x = W(segment.b.x) - W(segment.a.x);\n\
    \    const W direction_y = W(segment.b.y) - W(segment.a.y);\n    if (direction_x\
    \ == W(0) && direction_y == W(0)) {\n        if constexpr (ExactCoordinate<T>)\
    \ {\n            return point == segment.a;\n        } else {\n            return\n\
    \                predicate_detail::absolute(W(point.x) - W(segment.a.x)) <= eps\
    \ &&\n                predicate_detail::absolute(W(point.y) - W(segment.a.y))\
    \ <= eps;\n        }\n    }\n    const W offset_x = W(point.x) - W(segment.a.x);\n\
    \    const W offset_y = W(point.y) - W(segment.a.y);\n    const W projection =\n\
    \        offset_x * direction_x + offset_y * direction_y;\n    const W length_squared\
    \ =\n        direction_x * direction_x + direction_y * direction_y;\n    return\n\
    \        predicate_detail::scaled_sign<ExactCoordinate<T>>(\n            projection,\n\
    \            length_squared,\n            eps\n        ) >= 0 &&\n        predicate_detail::scaled_sign<ExactCoordinate<T>>(\n\
    \            projection - length_squared,\n            length_squared,\n     \
    \       eps\n        ) <= 0;\n}\n\ntemplate <Coordinate T>\nPoint<long double>\
    \ projection(\n    const Segment<T>& segment,\n    const Point<T>& point\n) {\n\
    \    const Point<long double> first(segment.a);\n    const Point<long double>\
    \ direction =\n        Point<long double>(segment.b) - first;\n    const long\
    \ double length_squared = dot(direction, direction);\n    if (length_squared ==\
    \ 0) return first;\n    const long double ratio = std::clamp(\n        dot(Point<long\
    \ double>(point) - first, direction) / length_squared,\n        0.0L,\n      \
    \  1.0L\n    );\n    return first + direction * ratio;\n}\n\ntemplate <Coordinate\
    \ T>\nbool intersects(\n    const Segment<T>& first,\n    const Segment<T>& second,\n\
    \    long double eps = 1e-12L\n) {\n    int abc = orientation(first.a, first.b,\
    \ second.a, eps);\n    int abd = orientation(first.a, first.b, second.b, eps);\n\
    \    int cda = orientation(second.a, second.b, first.a, eps);\n    int cdb = orientation(second.a,\
    \ second.b, first.b, eps);\n\n    if (abc == 0 && on_segment(first, second.a,\
    \ eps)) return true;\n    if (abd == 0 && on_segment(first, second.b, eps)) return\
    \ true;\n    if (cda == 0 && on_segment(second, first.a, eps)) return true;\n\
    \    if (cdb == 0 && on_segment(second, first.b, eps)) return true;\n    return\
    \ abc * abd < 0 && cda * cdb < 0;\n}\n\ntemplate <Coordinate T>\nbool intersects(\n\
    \    const Line<T>& line,\n    const Segment<T>& segment,\n    long double eps\
    \ = 1e-12L\n) {\n    int first_side = orientation(line.a, line.b, segment.a, eps);\n\
    \    int second_side = orientation(line.a, line.b, segment.b, eps);\n    return\
    \ first_side == 0 || second_side == 0 || first_side != second_side;\n}\n\ntemplate\
    \ <Coordinate T>\nbool intersects(\n    const Segment<T>& segment,\n    const\
    \ Line<T>& line,\n    long double eps = 1e-12L\n) {\n    return intersects(line,\
    \ segment, eps);\n}\n\nnamespace linear_parameter_detail {\n\ntemplate <Coordinate\
    \ T>\nstruct Parameters {\n    wide_type<T> denominator;\n    wide_type<T> denominator_scale;\n\
    \    wide_type<T> first_numerator;\n    wide_type<T> second_numerator;\n};\n\n\
    template <Coordinate T>\nParameters<T> parameters(\n    const Point<T>& first_origin,\n\
    \    const Point<T>& first_through,\n    const Point<T>& second_origin,\n    const\
    \ Point<T>& second_through\n) {\n    using W = wide_type<T>;\n    W first_x =\
    \ W(first_through.x) - W(first_origin.x);\n    W first_y = W(first_through.y)\
    \ - W(first_origin.y);\n    W second_x = W(second_through.x) - W(second_origin.x);\n\
    \    W second_y = W(second_through.y) - W(second_origin.y);\n    W offset_x =\
    \ W(second_origin.x) - W(first_origin.x);\n    W offset_y = W(second_origin.y)\
    \ - W(first_origin.y);\n    return Parameters<T>{\n        first_x * second_y\
    \ - first_y * second_x,\n        predicate_detail::determinant_scale<ExactCoordinate<T>>(\n\
    \            first_x,\n            first_y,\n            second_x,\n         \
    \   second_y\n        ),\n        offset_x * second_y - offset_y * second_x,\n\
    \        offset_x * first_y - offset_y * first_x\n    };\n}\n\ntemplate <Coordinate\
    \ T>\nint denominator_sign(const Parameters<T>& values, long double eps) {\n \
    \   return predicate_detail::scaled_sign<ExactCoordinate<T>>(\n        values.denominator,\n\
    \        values.denominator_scale,\n        eps\n    );\n}\n\ntemplate <Coordinate\
    \ T>\nbool ratio_nonnegative(\n    wide_type<T> numerator,\n    wide_type<T> denominator,\n\
    \    long double eps\n) {\n    const int numerator_sign =\n        predicate_detail::scaled_sign<ExactCoordinate<T>>(\n\
    \            numerator,\n            predicate_detail::absolute(denominator),\n\
    \            eps\n        );\n    const int denominator_direction =\n        (denominator\
    \ > 0) - (denominator < 0);\n    return\n        numerator_sign == 0 ||\n    \
    \    numerator_sign == denominator_direction;\n}\n\ntemplate <Coordinate T>\n\
    bool ratio_in_unit_interval(\n    wide_type<T> numerator,\n    wide_type<T> denominator,\n\
    \    long double eps\n) {\n    const auto scale = predicate_detail::absolute(denominator);\n\
    \    const int start_sign =\n        predicate_detail::scaled_sign<ExactCoordinate<T>>(\n\
    \            numerator,\n            scale,\n            eps\n        );\n   \
    \ const int finish_sign =\n        predicate_detail::scaled_sign<ExactCoordinate<T>>(\n\
    \            numerator - denominator,\n            scale,\n            eps\n \
    \       );\n    if (denominator > 0) {\n        return start_sign >= 0 && finish_sign\
    \ <= 0;\n    }\n    return start_sign <= 0 && finish_sign >= 0;\n}\n\n}  // namespace\
    \ linear_parameter_detail\n\ntemplate <Coordinate T>\nbool on_ray(\n    const\
    \ Ray<T>& ray,\n    const Point<T>& point,\n    long double eps = 1e-12L\n) {\n\
    \    assert(ray.origin != ray.through);\n    if (orientation(ray.origin, ray.through,\
    \ point, eps) != 0) return false;\n    using W = wide_type<T>;\n    W direction_x\
    \ = W(ray.through.x) - W(ray.origin.x);\n    W direction_y = W(ray.through.y)\
    \ - W(ray.origin.y);\n    W offset_x = W(point.x) - W(ray.origin.x);\n    W offset_y\
    \ = W(point.y) - W(ray.origin.y);\n    const W projection =\n        direction_x\
    \ * offset_x + direction_y * offset_y;\n    const W length_squared =\n       \
    \ direction_x * direction_x + direction_y * direction_y;\n    return predicate_detail::scaled_sign<ExactCoordinate<T>>(\n\
    \        projection,\n        length_squared,\n        eps\n    ) >= 0;\n}\n\n\
    template <Coordinate T>\nPoint<long double> projection(const Ray<T>& ray, const\
    \ Point<T>& point) {\n    assert(ray.origin != ray.through);\n    Point<long double>\
    \ origin(ray.origin);\n    Point<long double> direction =\n        Point<long\
    \ double>(ray.through) - origin;\n    Point<long double> offset = Point<long double>(point)\
    \ - origin;\n    long double ratio = dot(offset, direction) / dot(direction, direction);\n\
    \    if (ratio < 0) ratio = 0;\n    return origin + direction * ratio;\n}\n\n\
    template <Coordinate T>\nRay<long double> reflection(const Line<T>& line, const\
    \ Ray<T>& ray) {\n    assert(ray.origin != ray.through);\n    return Ray<long\
    \ double>{\n        reflection(line, ray.origin),\n        reflection(line, ray.through)\n\
    \    };\n}\n\ntemplate <Coordinate T>\nRay<long double> reflected_ray(\n    const\
    \ Ray<T>& incoming,\n    const Point<T>& hit,\n    const Line<T>& mirror,\n  \
    \  long double eps = 1e-12L\n) {\n    assert(incoming.origin != incoming.through);\n\
    \    assert(on_line(mirror, hit, eps));\n    Point<T> translated = hit + (incoming.through\
    \ - incoming.origin);\n    return Ray<long double>{\n        Point<long double>(hit),\n\
    \        reflection(mirror, translated)\n    };\n}\n\ntemplate <Coordinate T>\n\
    bool intersects(\n    const Ray<T>& ray,\n    const Line<T>& line,\n    long double\
    \ eps = 1e-12L\n) {\n    assert(ray.origin != ray.through);\n    assert(line.a\
    \ != line.b);\n    linear_parameter_detail::Parameters<T> values =\n        linear_parameter_detail::parameters(\n\
    \        ray.origin,\n        ray.through,\n        line.a,\n        line.b\n\
    \    );\n    if (linear_parameter_detail::denominator_sign(values, eps) == 0)\
    \ {\n        return on_line(line, ray.origin, eps);\n    }\n    return linear_parameter_detail::ratio_nonnegative<T>(\n\
    \        values.first_numerator,\n        values.denominator,\n        eps\n \
    \   );\n}\n\ntemplate <Coordinate T>\nbool intersects(\n    const Line<T>& line,\n\
    \    const Ray<T>& ray,\n    long double eps = 1e-12L\n) {\n    return intersects(ray,\
    \ line, eps);\n}\n\ntemplate <Coordinate T>\nbool intersects(\n    const Ray<T>&\
    \ ray,\n    const Segment<T>& segment,\n    long double eps = 1e-12L\n) {\n  \
    \  assert(ray.origin != ray.through);\n    if (segment.a == segment.b) return\
    \ on_ray(ray, segment.a, eps);\n\n    linear_parameter_detail::Parameters<T> values\
    \ =\n        linear_parameter_detail::parameters(\n        ray.origin,\n     \
    \   ray.through,\n        segment.a,\n        segment.b\n    );\n    if (linear_parameter_detail::denominator_sign(values,\
    \ eps) == 0) {\n        if (orientation(ray.origin, ray.through, segment.a, eps)\
    \ != 0) {\n            return false;\n        }\n        return on_ray(ray, segment.a,\
    \ eps) ||\n               on_ray(ray, segment.b, eps) ||\n               on_segment(segment,\
    \ ray.origin, eps);\n    }\n    return linear_parameter_detail::ratio_nonnegative<T>(\n\
    \               values.first_numerator,\n               values.denominator,\n\
    \               eps\n           ) &&\n           linear_parameter_detail::ratio_in_unit_interval<T>(\n\
    \               values.second_numerator,\n               values.denominator,\n\
    \               eps\n           );\n}\n\ntemplate <Coordinate T>\nbool intersects(\n\
    \    const Segment<T>& segment,\n    const Ray<T>& ray,\n    long double eps =\
    \ 1e-12L\n) {\n    return intersects(ray, segment, eps);\n}\n\ntemplate <Coordinate\
    \ T>\nbool intersects(\n    const Ray<T>& first,\n    const Ray<T>& second,\n\
    \    long double eps = 1e-12L\n) {\n    assert(first.origin != first.through);\n\
    \    assert(second.origin != second.through);\n    linear_parameter_detail::Parameters<T>\
    \ values =\n        linear_parameter_detail::parameters(\n        first.origin,\n\
    \        first.through,\n        second.origin,\n        second.through\n    );\n\
    \    if (linear_parameter_detail::denominator_sign(values, eps) == 0) {\n    \
    \    if (orientation(first.origin, first.through, second.origin, eps) != 0) {\n\
    \            return false;\n        }\n        return on_ray(first, second.origin,\
    \ eps) ||\n               on_ray(second, first.origin, eps);\n    }\n    return\
    \ linear_parameter_detail::ratio_nonnegative<T>(\n               values.first_numerator,\n\
    \               values.denominator,\n               eps\n           ) &&\n   \
    \        linear_parameter_detail::ratio_nonnegative<T>(\n               values.second_numerator,\n\
    \               values.denominator,\n               eps\n           );\n}\n\n\
    namespace linear_intersection_detail {\n\nenum class Domain {\n    Line,\n   \
    \ Segment,\n    Ray,\n};\n\ntemplate <Coordinate T>\nstruct ParametricObject {\n\
    \    Point<T> origin;\n    Point<T> through;\n    Domain domain;\n};\n\ntemplate\
    \ <Coordinate T>\nParametricObject<T> parametric_object(const Line<T>& line) {\n\
    \    assert(line.a != line.b);\n    return ParametricObject<T>{line.a, line.b,\
    \ Domain::Line};\n}\n\ntemplate <Coordinate T>\nParametricObject<T> parametric_object(const\
    \ Segment<T>& segment) {\n    return ParametricObject<T>{segment.a, segment.b,\
    \ Domain::Segment};\n}\n\ntemplate <Coordinate T>\nParametricObject<T> parametric_object(const\
    \ Ray<T>& ray) {\n    assert(ray.origin != ray.through);\n    return ParametricObject<T>{ray.origin,\
    \ ray.through, Domain::Ray};\n}\n\ntemplate <Coordinate T>\nbool contains(\n \
    \   const ParametricObject<T>& object,\n    const Point<T>& point,\n    long double\
    \ eps\n) {\n    if (object.domain == Domain::Line) {\n        return on_line(Line<T>{object.origin,\
    \ object.through}, point, eps);\n    }\n    if (object.domain == Domain::Segment)\
    \ {\n        return on_segment(\n            Segment<T>{object.origin, object.through},\n\
    \            point,\n            eps\n        );\n    }\n    return on_ray(Ray<T>{object.origin,\
    \ object.through}, point, eps);\n}\n\ntemplate <Coordinate T>\nbool accepts_parameter(\n\
    \    Domain domain,\n    wide_type<T> numerator,\n    wide_type<T> denominator,\n\
    \    long double eps\n) {\n    if (domain == Domain::Line) return true;\n    if\
    \ (domain == Domain::Ray) {\n        return linear_parameter_detail::ratio_nonnegative<T>(\n\
    \            numerator,\n            denominator,\n            eps\n        );\n\
    \    }\n    return linear_parameter_detail::ratio_in_unit_interval<T>(\n     \
    \   numerator,\n        denominator,\n        eps\n    );\n}\n\ntemplate <Coordinate\
    \ T>\nPoint<long double> point_at_ratio(\n    const ParametricObject<T>& object,\n\
    \    wide_type<T> numerator,\n    wide_type<T> denominator\n) {\n    const long\
    \ double ratio =\n        static_cast<long double>(numerator) /\n        static_cast<long\
    \ double>(denominator);\n    const Point<long double> origin(object.origin);\n\
    \    const Point<long double> direction =\n        Point<long double>(object.through)\
    \ - origin;\n    return origin + direction * ratio;\n}\n\ntemplate <Coordinate\
    \ T>\nstruct AxisProjection {\n    bool use_x;\n    bool negate;\n\n    wide_type<T>\
    \ operator()(const Point<T>& point) const {\n        const wide_type<T> value\
    \ = use_x\n            ? wide_type<T>(point.x)\n            : wide_type<T>(point.y);\n\
    \        return negate ? -value : value;\n    }\n};\n\ntemplate <Coordinate T>\n\
    AxisProjection<T> axis_projection(const ParametricObject<T>& object) {\n    using\
    \ W = wide_type<T>;\n    const W direction_x = W(object.through.x) - W(object.origin.x);\n\
    \    const W direction_y = W(object.through.y) - W(object.origin.y);\n    const\
    \ bool use_x =\n        predicate_detail::absolute(direction_x) >=\n        predicate_detail::absolute(direction_y);\n\
    \    const W component = use_x ? direction_x : direction_y;\n    assert(component\
    \ != W(0));\n    return AxisProjection<T>{use_x, component < W(0)};\n}\n\ntemplate\
    \ <Coordinate T>\nstruct ParameterInterval {\n    bool has_lower;\n    bool has_upper;\n\
    \    wide_type<T> lower;\n    wide_type<T> upper;\n};\n\ntemplate <Coordinate\
    \ T>\nParameterInterval<T> parameter_interval(\n    const ParametricObject<T>&\
    \ object,\n    const AxisProjection<T>& projection\n) {\n    using W = wide_type<T>;\n\
    \    const W origin = projection(object.origin);\n    const W through = projection(object.through);\n\
    \    if (object.domain == Domain::Line) {\n        return ParameterInterval<T>{false,\
    \ false, W(0), W(0)};\n    }\n    if (object.domain == Domain::Segment) {\n  \
    \      return ParameterInterval<T>{\n            true,\n            true,\n  \
    \          std::min(origin, through),\n            std::max(origin, through),\n\
    \        };\n    }\n    if (origin < through) {\n        return ParameterInterval<T>{true,\
    \ false, origin, W(0)};\n    }\n    return ParameterInterval<T>{false, true, W(0),\
    \ origin};\n}\n\ntemplate <Coordinate T>\nParameterInterval<T> intersect_intervals(\n\
    \    ParameterInterval<T> first,\n    const ParameterInterval<T>& second\n) {\n\
    \    if (\n        second.has_lower &&\n        (!first.has_lower || first.lower\
    \ < second.lower)\n    ) {\n        first.has_lower = true;\n        first.lower\
    \ = second.lower;\n    }\n    if (\n        second.has_upper &&\n        (!first.has_upper\
    \ || second.upper < first.upper)\n    ) {\n        first.has_upper = true;\n \
    \       first.upper = second.upper;\n    }\n    return first;\n}\n\ntemplate <Coordinate\
    \ T>\nPoint<long double> point_at_projection(\n    const ParametricObject<T>&\
    \ object,\n    const AxisProjection<T>& projection,\n    long double target\n\
    ) {\n    const long double origin =\n        static_cast<long double>(projection(object.origin));\n\
    \    const long double through =\n        static_cast<long double>(projection(object.through));\n\
    \    const long double ratio = (target - origin) / (through - origin);\n    const\
    \ Point<long double> point(object.origin);\n    const Point<long double> direction\
    \ =\n        Point<long double>(object.through) - point;\n    return point + direction\
    \ * ratio;\n}\n\ntemplate <Coordinate T>\nLinearIntersection collinear_intersection(\n\
    \    const ParametricObject<T>& first,\n    const ParametricObject<T>& second,\n\
    \    long double eps\n) {\n    using W = wide_type<T>;\n    const AxisProjection<T>\
    \ projection = axis_projection(first);\n    const ParameterInterval<T> first_interval\
    \ =\n        parameter_interval(first, projection);\n    const ParameterInterval<T>\
    \ second_interval =\n        parameter_interval(second, projection);\n    const\
    \ ParameterInterval<T> common =\n        intersect_intervals(first_interval, second_interval);\n\
    \n    W scale = predicate_detail::absolute(\n        projection(first.through)\
    \ - projection(first.origin)\n    );\n    scale = std::max(\n        scale,\n\
    \        predicate_detail::absolute(\n            projection(second.through) -\
    \ projection(second.origin)\n        )\n    );\n\n    if (common.has_lower &&\
    \ common.has_upper) {\n        const int order = predicate_detail::scaled_sign<ExactCoordinate<T>>(\n\
    \            common.lower - common.upper,\n            scale,\n            eps\n\
    \        );\n        if (order > 0) return make_empty();\n        if (order ==\
    \ 0) {\n            const long double coordinate =\n                (\n      \
    \              static_cast<long double>(common.lower) +\n                    static_cast<long\
    \ double>(common.upper)\n                ) / 2.0L;\n            return make_point(\n\
    \                point_at_projection(first, projection, coordinate)\n        \
    \    );\n        }\n        return make_object(\n            LinearIntersectionKind::Segment,\n\
    \            point_at_projection(\n                first,\n                projection,\n\
    \                static_cast<long double>(common.lower)\n            ),\n    \
    \        point_at_projection(\n                first,\n                projection,\n\
    \                static_cast<long double>(common.upper)\n            )\n     \
    \   );\n    }\n\n    const Point<long double> direction =\n        Point<long\
    \ double>(first.through) -\n        Point<long double>(first.origin);\n    if\
    \ (common.has_lower) {\n        const Point<long double> origin = point_at_projection(\n\
    \            first,\n            projection,\n            static_cast<long double>(common.lower)\n\
    \        );\n        return make_object(\n            LinearIntersectionKind::Ray,\n\
    \            origin,\n            origin + direction\n        );\n    }\n    if\
    \ (common.has_upper) {\n        const Point<long double> origin = point_at_projection(\n\
    \            first,\n            projection,\n            static_cast<long double>(common.upper)\n\
    \        );\n        return make_object(\n            LinearIntersectionKind::Ray,\n\
    \            origin,\n            origin - direction\n        );\n    }\n    return\
    \ make_object(\n        LinearIntersectionKind::Line,\n        first.origin,\n\
    \        first.through\n    );\n}\n\ntemplate <Coordinate T>\nLinearIntersection\
    \ intersect(\n    const ParametricObject<T>& first,\n    const ParametricObject<T>&\
    \ second,\n    long double eps\n) {\n    const bool first_degenerate = first.origin\
    \ == first.through;\n    const bool second_degenerate = second.origin == second.through;\n\
    \    if (first_degenerate) {\n        assert(first.domain == Domain::Segment);\n\
    \        if (contains(second, first.origin, eps)) {\n            return make_point(first.origin);\n\
    \        }\n        return make_empty();\n    }\n    if (second_degenerate) {\n\
    \        assert(second.domain == Domain::Segment);\n        if (contains(first,\
    \ second.origin, eps)) {\n            return make_point(second.origin);\n    \
    \    }\n        return make_empty();\n    }\n\n    const linear_parameter_detail::Parameters<T>\
    \ values =\n        linear_parameter_detail::parameters(\n        first.origin,\n\
    \        first.through,\n        second.origin,\n        second.through\n    );\n\
    \    if (linear_parameter_detail::denominator_sign(values, eps) != 0) {\n    \
    \    if (\n            !accepts_parameter<T>(\n                first.domain,\n\
    \                values.first_numerator,\n                values.denominator,\n\
    \                eps\n            ) ||\n            !accepts_parameter<T>(\n \
    \               second.domain,\n                values.second_numerator,\n   \
    \             values.denominator,\n                eps\n            )\n      \
    \  ) {\n            return make_empty();\n        }\n        return make_point(\n\
    \            point_at_ratio(\n                first,\n                values.first_numerator,\n\
    \                values.denominator\n            )\n        );\n    }\n    if\
    \ (\n        orientation(\n            first.origin,\n            first.through,\n\
    \            second.origin,\n            eps\n        ) != 0\n    ) {\n      \
    \  return make_empty();\n    }\n    return collinear_intersection(first, second,\
    \ eps);\n}\n\n}  // namespace linear_intersection_detail\n\ntemplate <Coordinate\
    \ T>\nLinearIntersection linear_intersection(\n    const Line<T>& first,\n   \
    \ const Line<T>& second,\n    long double eps = 1e-12L\n) {\n    return linear_intersection_detail::intersect(\n\
    \        linear_intersection_detail::parametric_object(first),\n        linear_intersection_detail::parametric_object(second),\n\
    \        eps\n    );\n}\n\ntemplate <Coordinate T>\nLinearIntersection linear_intersection(\n\
    \    const Line<T>& line,\n    const Segment<T>& segment,\n    long double eps\
    \ = 1e-12L\n) {\n    return linear_intersection_detail::intersect(\n        linear_intersection_detail::parametric_object(line),\n\
    \        linear_intersection_detail::parametric_object(segment),\n        eps\n\
    \    );\n}\n\ntemplate <Coordinate T>\nLinearIntersection linear_intersection(\n\
    \    const Segment<T>& segment,\n    const Line<T>& line,\n    long double eps\
    \ = 1e-12L\n) {\n    return linear_intersection_detail::intersect(\n        linear_intersection_detail::parametric_object(segment),\n\
    \        linear_intersection_detail::parametric_object(line),\n        eps\n \
    \   );\n}\n\ntemplate <Coordinate T>\nLinearIntersection linear_intersection(\n\
    \    const Segment<T>& first,\n    const Segment<T>& second,\n    long double\
    \ eps = 1e-12L\n) {\n    return linear_intersection_detail::intersect(\n     \
    \   linear_intersection_detail::parametric_object(first),\n        linear_intersection_detail::parametric_object(second),\n\
    \        eps\n    );\n}\n\ntemplate <Coordinate T>\nLinearIntersection linear_intersection(\n\
    \    const Ray<T>& ray,\n    const Line<T>& line,\n    long double eps = 1e-12L\n\
    ) {\n    return linear_intersection_detail::intersect(\n        linear_intersection_detail::parametric_object(ray),\n\
    \        linear_intersection_detail::parametric_object(line),\n        eps\n \
    \   );\n}\n\ntemplate <Coordinate T>\nLinearIntersection linear_intersection(\n\
    \    const Line<T>& line,\n    const Ray<T>& ray,\n    long double eps = 1e-12L\n\
    ) {\n    return linear_intersection_detail::intersect(\n        linear_intersection_detail::parametric_object(line),\n\
    \        linear_intersection_detail::parametric_object(ray),\n        eps\n  \
    \  );\n}\n\ntemplate <Coordinate T>\nLinearIntersection linear_intersection(\n\
    \    const Ray<T>& ray,\n    const Segment<T>& segment,\n    long double eps =\
    \ 1e-12L\n) {\n    return linear_intersection_detail::intersect(\n        linear_intersection_detail::parametric_object(ray),\n\
    \        linear_intersection_detail::parametric_object(segment),\n        eps\n\
    \    );\n}\n\ntemplate <Coordinate T>\nLinearIntersection linear_intersection(\n\
    \    const Segment<T>& segment,\n    const Ray<T>& ray,\n    long double eps =\
    \ 1e-12L\n) {\n    return linear_intersection_detail::intersect(\n        linear_intersection_detail::parametric_object(segment),\n\
    \        linear_intersection_detail::parametric_object(ray),\n        eps\n  \
    \  );\n}\n\ntemplate <Coordinate T>\nLinearIntersection linear_intersection(\n\
    \    const Ray<T>& first,\n    const Ray<T>& second,\n    long double eps = 1e-12L\n\
    ) {\n    return linear_intersection_detail::intersect(\n        linear_intersection_detail::parametric_object(first),\n\
    \        linear_intersection_detail::parametric_object(second),\n        eps\n\
    \    );\n}\n\nnamespace closest_points_detail {\n\ninline ClosestPoints reversed(const\
    \ ClosestPoints& result) {\n    return ClosestPoints{result.second, result.first};\n\
    }\n\ninline bool point_less(\n    const Point<long double>& first,\n    const\
    \ Point<long double>& second\n) {\n    if (first.x != second.x) return first.x\
    \ < second.x;\n    return first.y < second.y;\n}\n\ninline ClosestPoints common_point(const\
    \ LinearIntersection& intersection) {\n    assert(intersection.kind != LinearIntersectionKind::Empty);\n\
    \    Point<long double> point = intersection.first;\n    if (intersection.kind\
    \ == LinearIntersectionKind::Segment) {\n        if (point_less(intersection.second,\
    \ point)) {\n            point = intersection.second;\n        }\n    } else if\
    \ (intersection.kind == LinearIntersectionKind::Line) {\n        const Line<long\
    \ double> line{\n            intersection.first,\n            intersection.second\n\
    \        };\n        point = projection(line, Point<long double>(0, 0));\n   \
    \ }\n    return ClosestPoints{point, point};\n}\n\ninline long double separation2(const\
    \ ClosestPoints& result) {\n    return distance2(result.first, result.second);\n\
    }\n\ninline bool canonical_less(\n    const ClosestPoints& first,\n    const ClosestPoints&\
    \ second\n) {\n    Point<long double> first_start = first.first;\n    Point<long\
    \ double> first_finish = first.second;\n    if (point_less(first_finish, first_start))\
    \ {\n        std::swap(first_start, first_finish);\n    }\n    Point<long double>\
    \ second_start = second.first;\n    Point<long double> second_finish = second.second;\n\
    \    if (point_less(second_finish, second_start)) {\n        std::swap(second_start,\
    \ second_finish);\n    }\n    if (point_less(first_start, second_start)) return\
    \ true;\n    if (point_less(second_start, first_start)) return false;\n    return\
    \ point_less(first_finish, second_finish);\n}\n\ninline void consider(ClosestPoints&\
    \ best, const ClosestPoints& candidate) {\n    const long double best_distance\
    \ = separation2(best);\n    const long double candidate_distance = separation2(candidate);\n\
    \    if (\n        candidate_distance < best_distance ||\n        (\n        \
    \    candidate_distance == best_distance &&\n            canonical_less(candidate,\
    \ best)\n        )\n    ) {\n        best = candidate;\n    }\n}\n\n}  // namespace\
    \ closest_points_detail\n\ntemplate <Coordinate T>\nClosestPoints closest_points(\n\
    \    const Point<T>& first,\n    const Point<T>& second\n) {\n    return ClosestPoints{\n\
    \        Point<long double>(first),\n        Point<long double>(second),\n   \
    \ };\n}\n\ntemplate <Coordinate T>\nClosestPoints closest_points(\n    const Line<T>&\
    \ line,\n    const Point<T>& point\n) {\n    return ClosestPoints{\n        projection(line,\
    \ point),\n        Point<long double>(point),\n    };\n}\n\ntemplate <Coordinate\
    \ T>\nClosestPoints closest_points(\n    const Point<T>& point,\n    const Line<T>&\
    \ line\n) {\n    return closest_points_detail::reversed(closest_points(line, point));\n\
    }\n\ntemplate <Coordinate T>\nClosestPoints closest_points(\n    const Segment<T>&\
    \ segment,\n    const Point<T>& point\n) {\n    return ClosestPoints{\n      \
    \  projection(segment, point),\n        Point<long double>(point),\n    };\n}\n\
    \ntemplate <Coordinate T>\nClosestPoints closest_points(\n    const Point<T>&\
    \ point,\n    const Segment<T>& segment\n) {\n    return closest_points_detail::reversed(closest_points(segment,\
    \ point));\n}\n\ntemplate <Coordinate T>\nClosestPoints closest_points(\n    const\
    \ Ray<T>& ray,\n    const Point<T>& point\n) {\n    return ClosestPoints{\n  \
    \      projection(ray, point),\n        Point<long double>(point),\n    };\n}\n\
    \ntemplate <Coordinate T>\nClosestPoints closest_points(\n    const Point<T>&\
    \ point,\n    const Ray<T>& ray\n) {\n    return closest_points_detail::reversed(closest_points(ray,\
    \ point));\n}\n\ntemplate <Coordinate T>\nClosestPoints closest_points(\n    const\
    \ Line<T>& first,\n    const Line<T>& second,\n    long double eps = 1e-12L\n\
    ) {\n    const LinearIntersection intersection =\n        linear_intersection(first,\
    \ second, eps);\n    if (intersection.kind != LinearIntersectionKind::Empty) {\n\
    \        return closest_points_detail::common_point(intersection);\n    }\n  \
    \  ClosestPoints result = closest_points(first, second.a);\n    closest_points_detail::consider(\n\
    \        result,\n        closest_points(first.a, second)\n    );\n    return\
    \ result;\n}\n\ntemplate <Coordinate T>\nClosestPoints closest_points(\n    const\
    \ Line<T>& line,\n    const Segment<T>& segment,\n    long double eps = 1e-12L\n\
    ) {\n    const LinearIntersection intersection =\n        linear_intersection(line,\
    \ segment, eps);\n    if (intersection.kind != LinearIntersectionKind::Empty)\
    \ {\n        return closest_points_detail::common_point(intersection);\n    }\n\
    \    ClosestPoints result = closest_points(line, segment.a);\n    closest_points_detail::consider(\n\
    \        result,\n        closest_points(line, segment.b)\n    );\n    return\
    \ result;\n}\n\ntemplate <Coordinate T>\nClosestPoints closest_points(\n    const\
    \ Segment<T>& segment,\n    const Line<T>& line,\n    long double eps = 1e-12L\n\
    ) {\n    return closest_points_detail::reversed(\n        closest_points(line,\
    \ segment, eps)\n    );\n}\n\ntemplate <Coordinate T>\nClosestPoints closest_points(\n\
    \    const Segment<T>& first,\n    const Segment<T>& second,\n    long double\
    \ eps = 1e-12L\n) {\n    const LinearIntersection intersection =\n        linear_intersection(first,\
    \ second, eps);\n    if (intersection.kind != LinearIntersectionKind::Empty) {\n\
    \        return closest_points_detail::common_point(intersection);\n    }\n  \
    \  ClosestPoints result = closest_points(first, second.a);\n    closest_points_detail::consider(\n\
    \        result,\n        closest_points(first, second.b)\n    );\n    closest_points_detail::consider(\n\
    \        result,\n        closest_points(first.a, second)\n    );\n    closest_points_detail::consider(\n\
    \        result,\n        closest_points(first.b, second)\n    );\n    return\
    \ result;\n}\n\ntemplate <Coordinate T>\nClosestPoints closest_points(\n    const\
    \ Line<T>& line,\n    const Ray<T>& ray,\n    long double eps = 1e-12L\n) {\n\
    \    const LinearIntersection intersection =\n        linear_intersection(line,\
    \ ray, eps);\n    if (intersection.kind != LinearIntersectionKind::Empty) {\n\
    \        return closest_points_detail::common_point(intersection);\n    }\n  \
    \  return closest_points(line, ray.origin);\n}\n\ntemplate <Coordinate T>\nClosestPoints\
    \ closest_points(\n    const Ray<T>& ray,\n    const Line<T>& line,\n    long\
    \ double eps = 1e-12L\n) {\n    return closest_points_detail::reversed(closest_points(line,\
    \ ray, eps));\n}\n\ntemplate <Coordinate T>\nClosestPoints closest_points(\n \
    \   const Ray<T>& ray,\n    const Segment<T>& segment,\n    long double eps =\
    \ 1e-12L\n) {\n    const LinearIntersection intersection =\n        linear_intersection(ray,\
    \ segment, eps);\n    if (intersection.kind != LinearIntersectionKind::Empty)\
    \ {\n        return closest_points_detail::common_point(intersection);\n    }\n\
    \    ClosestPoints result = closest_points(ray, segment.a);\n    closest_points_detail::consider(\n\
    \        result,\n        closest_points(ray, segment.b)\n    );\n    closest_points_detail::consider(\n\
    \        result,\n        closest_points(ray.origin, segment)\n    );\n    return\
    \ result;\n}\n\ntemplate <Coordinate T>\nClosestPoints closest_points(\n    const\
    \ Segment<T>& segment,\n    const Ray<T>& ray,\n    long double eps = 1e-12L\n\
    ) {\n    return closest_points_detail::reversed(\n        closest_points(ray,\
    \ segment, eps)\n    );\n}\n\ntemplate <Coordinate T>\nClosestPoints closest_points(\n\
    \    const Ray<T>& first,\n    const Ray<T>& second,\n    long double eps = 1e-12L\n\
    ) {\n    const LinearIntersection intersection =\n        linear_intersection(first,\
    \ second, eps);\n    if (intersection.kind != LinearIntersectionKind::Empty) {\n\
    \        return closest_points_detail::common_point(intersection);\n    }\n  \
    \  ClosestPoints result = closest_points(first, second.origin);\n    closest_points_detail::consider(\n\
    \        result,\n        closest_points(first.origin, second)\n    );\n    return\
    \ result;\n}\n\ntemplate <Coordinate T>\nlong double distance(const Line<T>& line,\
    \ const Point<T>& point) {\n    const ClosestPoints result = closest_points(line,\
    \ point);\n    return geometry::distance(result.first, result.second);\n}\n\n\
    template <Coordinate T>\nlong double distance(const Point<T>& point, const Line<T>&\
    \ line) {\n    return distance(line, point);\n}\n\ntemplate <Coordinate T>\nlong\
    \ double distance(const Segment<T>& segment, const Point<T>& point) {\n    const\
    \ ClosestPoints result = closest_points(segment, point);\n    return geometry::distance(result.first,\
    \ result.second);\n}\n\ntemplate <Coordinate T>\nlong double distance(const Point<T>&\
    \ point, const Segment<T>& segment) {\n    return distance(segment, point);\n\
    }\n\ntemplate <Coordinate T>\nlong double distance(const Ray<T>& ray, const Point<T>&\
    \ point) {\n    const ClosestPoints result = closest_points(ray, point);\n   \
    \ return geometry::distance(result.first, result.second);\n}\n\ntemplate <Coordinate\
    \ T>\nlong double distance(const Point<T>& point, const Ray<T>& ray) {\n    return\
    \ distance(ray, point);\n}\n\ntemplate <Coordinate T>\nlong double distance(const\
    \ Line<T>& first, const Line<T>& second) {\n    const ClosestPoints result = closest_points(first,\
    \ second);\n    return geometry::distance(result.first, result.second);\n}\n\n\
    template <Coordinate T>\nlong double distance(const Line<T>& line, const Segment<T>&\
    \ segment) {\n    const ClosestPoints result = closest_points(line, segment);\n\
    \    return geometry::distance(result.first, result.second);\n}\n\ntemplate <Coordinate\
    \ T>\nlong double distance(const Segment<T>& segment, const Line<T>& line) {\n\
    \    return distance(line, segment);\n}\n\ntemplate <Coordinate T>\nlong double\
    \ distance(const Segment<T>& first, const Segment<T>& second) {\n    const ClosestPoints\
    \ result = closest_points(first, second);\n    return geometry::distance(result.first,\
    \ result.second);\n}\n\ntemplate <Coordinate T>\nlong double distance(const Line<T>&\
    \ line, const Ray<T>& ray) {\n    const ClosestPoints result = closest_points(line,\
    \ ray);\n    return geometry::distance(result.first, result.second);\n}\n\ntemplate\
    \ <Coordinate T>\nlong double distance(const Ray<T>& ray, const Line<T>& line)\
    \ {\n    return distance(line, ray);\n}\n\ntemplate <Coordinate T>\nlong double\
    \ distance(const Ray<T>& ray, const Segment<T>& segment) {\n    const ClosestPoints\
    \ result = closest_points(ray, segment);\n    return geometry::distance(result.first,\
    \ result.second);\n}\n\ntemplate <Coordinate T>\nlong double distance(const Segment<T>&\
    \ segment, const Ray<T>& ray) {\n    return distance(ray, segment);\n}\n\ntemplate\
    \ <Coordinate T>\nlong double distance(const Ray<T>& first, const Ray<T>& second)\
    \ {\n    const ClosestPoints result = closest_points(first, second);\n    return\
    \ geometry::distance(result.first, result.second);\n}\n\n}  // namespace geometry\n\
    }  // namespace m1une\n\n\n#line 15 \"geometry/circle.hpp\"\n\nnamespace m1une\
    \ {\nnamespace geometry {\n\ntemplate <Coordinate T>\nstruct Circle {\n    Point<T>\
    \ center;\n    T radius;\n    bool filled = true;\n};\n\nenum class PointInCircle\
    \ {\n    Outside = 0,\n    Boundary = 1,\n    Inside = 2,\n};\n\nenum class CircleRelation\
    \ {\n    Separate,\n    ExternallyTangent,\n    Intersecting,\n    InternallyTangent,\n\
    \    Contained,\n    Coincident,\n};\n\nenum class AngularCoverageKind {\n   \
    \ Empty,\n    Point,\n    Arc,\n    Full,\n};\n\nstruct AngularCoverage {\n  \
    \  AngularCoverageKind kind = AngularCoverageKind::Empty;\n    long double begin\
    \ = 0.0L;\n    long double end = 0.0L;\n};\n\nstruct CircleContact {\n    Point<long\
    \ double> point;\n    long double first_argument = 0.0L;\n    long double second_argument\
    \ = 0.0L;\n};\n\nenum class CircleContactKind {\n    Empty,\n    Point,\n    TwoPoints,\n\
    \    Coincident,\n};\n\nstruct CircleCircleIntersection {\n    CircleRelation\
    \ relation = CircleRelation::Separate;\n    CircleContactKind contact_kind = CircleContactKind::Empty;\n\
    \    std::array<CircleContact, 2> contacts;\n    AngularCoverage first_inside_second;\n\
    \    AngularCoverage second_inside_first;\n\n    constexpr int contact_count()\
    \ const noexcept {\n        if (contact_kind == CircleContactKind::Point) return\
    \ 1;\n        if (contact_kind == CircleContactKind::TwoPoints) return 2;\n  \
    \      return 0;\n    }\n};\n\nstruct CircleLinearContact {\n    Point<long double>\
    \ point;\n    long double circle_argument = 0.0L;\n    long double linear_parameter\
    \ = 0.0L;\n};\n\nstruct CircleLinearIntersection {\n    int contact_count = 0;\n\
    \    std::array<CircleLinearContact, 2> contacts;\n};\n\nnamespace circle_detail\
    \ {\n\ninline int compare(long double first, long double second, long double eps)\
    \ {\n    if (first < second - eps) return -1;\n    if (first > second + eps) return\
    \ 1;\n    return 0;\n}\n\ninline bool close(\n    const Point<long double>& first,\n\
    \    const Point<long double>& second,\n    long double eps\n) {\n    return geometry::distance(first,\
    \ second) <= eps;\n}\n\ninline void push_unique(\n    std::vector<Point<long double>>&\
    \ points,\n    const Point<long double>& point,\n    long double eps\n) {\n  \
    \  for (const Point<long double>& existing : points) {\n        if (close(existing,\
    \ point, eps)) return;\n    }\n    points.push_back(point);\n}\n\ninline bool\
    \ same_line(\n    const Line<long double>& first,\n    const Line<long double>&\
    \ second,\n    long double eps\n) {\n    Point<long double> first_direction =\
    \ first.b - first.a;\n    Point<long double> second_direction = second.b - second.a;\n\
    \    if (std::fabs(cross(first_direction, second_direction)) > eps) {\n      \
    \  return false;\n    }\n    return std::fabs(cross(first_direction, second.a\
    \ - first.a)) <= eps;\n}\n\ninline Line<long double> tangent_line(\n    const\
    \ Point<long double>& contact,\n    Point<long double> normal,\n    long double\
    \ eps\n) {\n    Point<long double> direction(-normal.y, normal.x);\n    if (\n\
    \        direction.x < -eps ||\n        (std::fabs(direction.x) <= eps && direction.y\
    \ < 0)\n    ) {\n        direction = -direction;\n    }\n    return Line<long\
    \ double>{contact, contact + direction};\n}\n\ninline long double circular_segment_angle_term(\n\
    \    long double angle,\n    long double sine,\n    long double cosine\n) {\n\
    \    if (angle >= 0.01L) return angle - sine * cosine;\n    const long double\
    \ squared = angle * angle;\n    return angle * squared * (\n        2.0L / 3.0L\
    \ +\n        squared * (\n            -2.0L / 15.0L +\n            squared * (4.0L\
    \ / 315.0L - squared * 2.0L / 2835.0L)\n        )\n    );\n}\n\ninline long double\
    \ segment_disk_signed_area(\n    const Point<long double>& first,\n    const Point<long\
    \ double>& second,\n    long double radius,\n    long double eps\n) {\n    const\
    \ Point<long double> direction = second - first;\n    const long double quadratic\
    \ = dot(direction, direction);\n    if (quadratic == 0.0L || radius == 0.0L) return\
    \ 0.0L;\n\n    std::vector<long double> cuts = {0.0L, 1.0L};\n    const long double\
    \ linear = 2.0L * dot(first, direction);\n    const long double constant = dot(first,\
    \ first) - radius * radius;\n    const long double discriminant =\n        linear\
    \ * linear - 4.0L * quadratic * constant;\n    const long double tolerance = eps\
    \ * std::max({\n        1.0L,\n        std::fabs(linear * linear),\n        std::fabs(4.0L\
    \ * quadratic * constant)\n    });\n    if (discriminant >= -tolerance) {\n  \
    \      const long double root = std::sqrt(std::max(0.0L, discriminant));\n   \
    \     const long double first_ratio =\n            (-linear - root) / (2.0L *\
    \ quadratic);\n        const long double second_ratio =\n            (-linear\
    \ + root) / (2.0L * quadratic);\n        if (eps < first_ratio && first_ratio\
    \ < 1.0L - eps) {\n            cuts.push_back(first_ratio);\n        }\n     \
    \   if (eps < second_ratio && second_ratio < 1.0L - eps) {\n            cuts.push_back(second_ratio);\n\
    \        }\n    }\n    std::sort(cuts.begin(), cuts.end());\n    cuts.erase(\n\
    \        std::unique(\n            cuts.begin(),\n            cuts.end(),\n  \
    \          [eps](long double left, long double right) {\n                return\
    \ std::fabs(left - right) <= eps;\n            }\n        ),\n        cuts.end()\n\
    \    );\n\n    long double result = 0.0L;\n    for (std::size_t index = 1; index\
    \ < cuts.size(); ++index) {\n        const long double left = cuts[index - 1];\n\
    \        const long double right = cuts[index];\n        const Point<long double>\
    \ a = first + direction * left;\n        const Point<long double> b = first +\
    \ direction * right;\n        const Point<long double> middle =\n            first\
    \ + direction * ((left + right) / 2.0L);\n        if (norm(middle) <= radius +\
    \ eps) {\n            result += cross(a, b) / 2.0L;\n        } else {\n      \
    \      result +=\n                radius * radius * std::atan2(cross(a, b), dot(a,\
    \ b)) /\n                2.0L;\n        }\n    }\n    return result;\n}\n\n} \
    \ // namespace circle_detail\n\ntemplate <Coordinate T>\nconstexpr Point<long\
    \ double> centroid(const Circle<T>& circle) {\n    assert(circle.radius >= 0);\n\
    \    return Point<long double>(circle.center);\n}\n\ntemplate <Coordinate T>\n\
    constexpr long double circle_circumference(const Circle<T>& circle) {\n    assert(circle.radius\
    \ >= 0);\n    return\n        2.0L * std::numbers::pi_v<long double> *\n     \
    \   static_cast<long double>(circle.radius);\n}\n\ntemplate <Coordinate T>\nconstexpr\
    \ long double circle_area(const Circle<T>& circle) {\n    assert(circle.radius\
    \ >= 0);\n    const long double radius = static_cast<long double>(circle.radius);\n\
    \    return std::numbers::pi_v<long double> * radius * radius;\n}\n\ninline long\
    \ double normalize_circle_argument(long double argument) {\n    const long double\
    \ full = 2.0L * std::numbers::pi_v<long double>;\n    argument = std::fmod(argument,\
    \ full);\n    if (argument < 0.0L) argument += full;\n    if (argument == full)\
    \ argument = 0.0L;\n    return argument;\n}\n\ntemplate <Coordinate T>\nPoint<long\
    \ double> circle_point_at(\n    const Circle<T>& circle,\n    long double argument\n\
    ) {\n    assert(circle.radius >= 0);\n    const long double radius = static_cast<long\
    \ double>(circle.radius);\n    return Point<long double>(circle.center) + Point<long\
    \ double>(\n        radius * std::cos(argument),\n        radius * std::sin(argument)\n\
    \    );\n}\n\ninline long double angular_measure(const AngularCoverage& coverage)\
    \ {\n    if (\n        coverage.kind == AngularCoverageKind::Empty ||\n      \
    \  coverage.kind == AngularCoverageKind::Point\n    ) {\n        return 0.0L;\n\
    \    }\n    if (coverage.kind == AngularCoverageKind::Full) {\n        return\
    \ 2.0L * std::numbers::pi_v<long double>;\n    }\n    assert(coverage.kind ==\
    \ AngularCoverageKind::Arc);\n    assert(coverage.begin <= coverage.end);\n  \
    \  return coverage.end - coverage.begin;\n}\n\ntemplate <Coordinate T>\nlong double\
    \ circle_arc_length(\n    const Circle<T>& circle,\n    const AngularCoverage&\
    \ coverage\n) {\n    assert(circle.radius >= 0);\n    return static_cast<long\
    \ double>(circle.radius) * angular_measure(coverage);\n}\n\ntemplate <Coordinate\
    \ C, Coordinate P>\nPointInCircle point_in_circle(\n    const Circle<C>& circle,\n\
    \    const Point<P>& point,\n    long double eps = 1e-12L\n) {\n    assert(circle.radius\
    \ >= 0);\n    assert(eps >= 0.0L);\n    if constexpr (ExactCoordinate<C> && ExactCoordinate<P>)\
    \ {\n        using W = std::common_type_t<wide_type<C>, wide_type<P>>;\n     \
    \   const W dx = W(point.x) - W(circle.center.x);\n        const W dy = W(point.y)\
    \ - W(circle.center.y);\n        const W radius = W(circle.radius);\n        const\
    \ W squared_distance = dx * dx + dy * dy;\n        const W squared_radius = radius\
    \ * radius;\n        if (squared_distance < squared_radius) return PointInCircle::Inside;\n\
    \        if (squared_distance > squared_radius) return PointInCircle::Outside;\n\
    \        return PointInCircle::Boundary;\n    } else {\n        const int relation\
    \ = circle_detail::compare(\n            geometry::distance(\n               \
    \ Point<long double>(circle.center),\n                Point<long double>(point)\n\
    \            ),\n            static_cast<long double>(circle.radius),\n      \
    \      eps\n        );\n        if (relation < 0) return PointInCircle::Inside;\n\
    \        if (relation > 0) return PointInCircle::Outside;\n        return PointInCircle::Boundary;\n\
    \    }\n}\n\ntemplate <Coordinate C, Coordinate P>\nbool contains(\n    const\
    \ Circle<C>& circle,\n    const Point<P>& point,\n    long double eps = 1e-12L\n\
    ) {\n    const PointInCircle relation = point_in_circle(circle, point, eps);\n\
    \    return circle.filled\n        ? relation != PointInCircle::Outside\n    \
    \    : relation == PointInCircle::Boundary;\n}\n\ntemplate <Coordinate C, Coordinate\
    \ P>\nbool on_circle(\n    const Circle<C>& circle,\n    const Point<P>& point,\n\
    \    long double eps = 1e-12L\n) {\n    assert(circle.radius >= 0);\n    assert(eps\
    \ >= 0.0L);\n    if constexpr (ExactCoordinate<C> && ExactCoordinate<P>) {\n \
    \       using W = std::common_type_t<wide_type<C>, wide_type<P>>;\n        const\
    \ W dx = W(point.x) - W(circle.center.x);\n        const W dy = W(point.y) - W(circle.center.y);\n\
    \        const W radius = W(circle.radius);\n        return dx * dx + dy * dy\
    \ == radius * radius;\n    } else {\n        return circle_detail::compare(\n\
    \            geometry::distance(\n                Point<long double>(circle.center),\n\
    \                Point<long double>(point)\n            ),\n            static_cast<long\
    \ double>(circle.radius),\n            eps\n        ) == 0;\n    }\n}\n\ntemplate\
    \ <Coordinate C, Coordinate P>\nlong double circle_argument(\n    const Circle<C>&\
    \ circle,\n    const Point<P>& point\n) {\n    assert(circle.radius >= 0);\n \
    \   return normalize_circle_argument(std::atan2(\n        static_cast<long double>(point.y)\
    \ -\n            static_cast<long double>(circle.center.y),\n        static_cast<long\
    \ double>(point.x) -\n            static_cast<long double>(circle.center.x)\n\
    \    ));\n}\n\ntemplate <Coordinate C, Coordinate P>\nbool intersects(\n    const\
    \ Circle<C>& circle,\n    const Point<P>& point,\n    long double eps = 1e-12L\n\
    ) {\n    return contains(circle, point, eps);\n}\n\ntemplate <Coordinate P, Coordinate\
    \ C>\nbool intersects(\n    const Point<P>& point,\n    const Circle<C>& circle,\n\
    \    long double eps = 1e-12L\n) {\n    return intersects(circle, point, eps);\n\
    }\n\ntemplate <Coordinate A, Coordinate B>\nCircle<long double> circle_from_diameter(\n\
    \    const Point<A>& first,\n    const Point<B>& second\n) {\n    Point<long double>\
    \ a(first);\n    Point<long double> b(second);\n    Point<long double> center\
    \ = (a + b) / 2.0L;\n    return Circle<long double>{center, geometry::distance(a,\
    \ b) / 2.0L};\n}\n\ntemplate <Coordinate T>\nstd::optional<Circle<long double>>\
    \ incircle(\n    const Point<T>& first,\n    const Point<T>& second,\n    const\
    \ Point<T>& third,\n    long double eps = 1e-12L\n) {\n    assert(eps >= 0.0L);\n\
    \    if (orientation(first, second, third, eps) == 0) return std::nullopt;\n\n\
    \    long double opposite_first = geometry::distance(second, third);\n    long\
    \ double opposite_second = geometry::distance(third, first);\n    long double\
    \ opposite_third = geometry::distance(first, second);\n    long double perimeter\
    \ =\n        opposite_first + opposite_second + opposite_third;\n    Point<long\
    \ double> center =\n        (Point<long double>(first) * opposite_first +\n  \
    \       Point<long double>(second) * opposite_second +\n         Point<long double>(third)\
    \ * opposite_third) /\n        perimeter;\n    long double doubled_area = std::fabs(\n\
    \        static_cast<long double>(cross(first, second, third))\n    );\n    return\
    \ Circle<long double>{center, doubled_area / perimeter};\n}\n\ntemplate <Coordinate\
    \ T>\nstd::optional<Circle<long double>> circumcircle(\n    const Point<T>& first,\n\
    \    const Point<T>& second,\n    const Point<T>& third,\n    long double eps\
    \ = 1e-12L\n) {\n    assert(eps >= 0.0L);\n    if (orientation(first, second,\
    \ third, eps) == 0) return std::nullopt;\n\n    Point<long double> origin(first);\n\
    \    Point<long double> u = Point<long double>(second) - origin;\n    Point<long\
    \ double> v = Point<long double>(third) - origin;\n    long double denominator\
    \ = 2.0L * cross(u, v);\n    long double u_norm = norm2(u);\n    long double v_norm\
    \ = norm2(v);\n    Point<long double> offset(\n        (u_norm * v.y - v_norm\
    \ * u.y) / denominator,\n        (u.x * v_norm - v.x * u_norm) / denominator\n\
    \    );\n    Point<long double> center = origin + offset;\n    return Circle<long\
    \ double>{center, norm(offset)};\n}\n\ntemplate <Coordinate A, Coordinate B>\n\
    CircleRelation circle_relation(\n    const Circle<A>& first,\n    const Circle<B>&\
    \ second,\n    long double eps = 1e-12L\n) {\n    assert(first.radius >= 0);\n\
    \    assert(second.radius >= 0);\n    assert(eps >= 0.0L);\n    if constexpr (ExactCoordinate<A>\
    \ && ExactCoordinate<B>) {\n        using W = std::common_type_t<wide_type<A>,\
    \ wide_type<B>>;\n        W dx = W(second.center.x) - W(first.center.x);\n   \
    \     W dy = W(second.center.y) - W(first.center.y);\n        W squared_distance\
    \ = dx * dx + dy * dy;\n        W first_radius = W(first.radius);\n        W second_radius\
    \ = W(second.radius);\n        W sum = first_radius + second_radius;\n       \
    \ W difference = first_radius - second_radius;\n        if (difference < 0) difference\
    \ = -difference;\n        if (squared_distance == 0 && difference == 0) {\n  \
    \          return CircleRelation::Coincident;\n        }\n        if (squared_distance\
    \ > sum * sum) return CircleRelation::Separate;\n        if (squared_distance\
    \ == sum * sum) {\n            return CircleRelation::ExternallyTangent;\n   \
    \     }\n        if (squared_distance < difference * difference) {\n         \
    \   return CircleRelation::Contained;\n        }\n        if (squared_distance\
    \ == difference * difference) {\n            return CircleRelation::InternallyTangent;\n\
    \        }\n        return CircleRelation::Intersecting;\n    } else {\n     \
    \   long double center_distance = geometry::distance(\n            Point<long\
    \ double>(first.center),\n            Point<long double>(second.center)\n    \
    \    );\n        long double first_radius = static_cast<long double>(first.radius);\n\
    \        long double second_radius = static_cast<long double>(second.radius);\n\
    \        long double sum = first_radius + second_radius;\n        long double\
    \ difference = std::fabs(first_radius - second_radius);\n        if (\n      \
    \      center_distance <= eps &&\n            difference <= eps\n        ) {\n\
    \            return CircleRelation::Coincident;\n        }\n        int outer\
    \ = circle_detail::compare(center_distance, sum, eps);\n        if (outer > 0)\
    \ return CircleRelation::Separate;\n        if (outer == 0) return CircleRelation::ExternallyTangent;\n\
    \        int inner = circle_detail::compare(center_distance, difference, eps);\n\
    \        if (inner < 0) return CircleRelation::Contained;\n        if (inner ==\
    \ 0) return CircleRelation::InternallyTangent;\n        return CircleRelation::Intersecting;\n\
    \    }\n}\n\ntemplate <Coordinate C, Coordinate L>\nCircleLinearIntersection circle_boundary_intersection(\n\
    \    const Circle<C>& circle,\n    const Line<L>& line,\n    long double eps =\
    \ 1e-12L\n) {\n    assert(circle.radius >= 0);\n    assert(line.a != line.b);\n\
    \    assert(eps >= 0.0L);\n\n    const Point<long double> center(circle.center);\n\
    \    const Point<long double> origin(line.a);\n    const Point<long double> direction\
    \ =\n        Point<long double>(line.b) - origin;\n    const long double squared_length\
    \ = dot(direction, direction);\n    const long double length = std::sqrt(squared_length);\n\
    \    const long double foot_parameter =\n        dot(center - origin, direction)\
    \ / squared_length;\n    const Point<long double> foot =\n        origin + direction\
    \ * foot_parameter;\n    const long double distance_to_line = geometry::distance(center,\
    \ foot);\n    const long double radius = static_cast<long double>(circle.radius);\n\
    \    const int relation =\n        circle_detail::compare(distance_to_line, radius,\
    \ eps);\n\n    CircleLinearIntersection result;\n    if (relation > 0) return\
    \ result;\n    if (relation == 0) {\n        result.contact_count = 1;\n     \
    \   result.contacts[0] = CircleLinearContact{\n            foot,\n           \
    \ circle_argument(circle, foot),\n            foot_parameter\n        };\n   \
    \     return result;\n    }\n\n    const long double offset = std::sqrt(std::max(\n\
    \        0.0L,\n        radius * radius - distance_to_line * distance_to_line\n\
    \    ));\n    const long double parameter_offset = offset / length;\n    result.contact_count\
    \ = 2;\n    for (int index = 0; index < 2; ++index) {\n        const long double\
    \ parameter = foot_parameter +\n            (index == 0 ? -parameter_offset :\
    \ parameter_offset);\n        const Point<long double> point = origin + direction\
    \ * parameter;\n        result.contacts[index] = CircleLinearContact{\n      \
    \      point,\n            circle_argument(circle, point),\n            parameter\n\
    \        };\n    }\n    return result;\n}\n\ntemplate <Coordinate L, Coordinate\
    \ C>\nCircleLinearIntersection circle_boundary_intersection(\n    const Line<L>&\
    \ line,\n    const Circle<C>& circle,\n    long double eps = 1e-12L\n) {\n   \
    \ return circle_boundary_intersection(circle, line, eps);\n}\n\ntemplate <Coordinate\
    \ C, Coordinate R>\nCircleLinearIntersection circle_boundary_intersection(\n \
    \   const Circle<C>& circle,\n    const Ray<R>& ray,\n    long double eps = 1e-12L\n\
    ) {\n    assert(ray.origin != ray.through);\n    const Line<R> line{ray.origin,\
    \ ray.through};\n    const CircleLinearIntersection line_result =\n        circle_boundary_intersection(circle,\
    \ line, eps);\n    CircleLinearIntersection result;\n    for (int index = 0; index\
    \ < line_result.contact_count; ++index) {\n        CircleLinearContact contact\
    \ = line_result.contacts[index];\n        if (contact.linear_parameter < -eps)\
    \ continue;\n        if (std::fabs(contact.linear_parameter) <= eps) {\n     \
    \       contact.linear_parameter = 0.0L;\n            contact.point = Point<long\
    \ double>(ray.origin);\n            contact.circle_argument = circle_argument(circle,\
    \ contact.point);\n        }\n        result.contacts[result.contact_count++]\
    \ = contact;\n    }\n    return result;\n}\n\ntemplate <Coordinate R, Coordinate\
    \ C>\nCircleLinearIntersection circle_boundary_intersection(\n    const Ray<R>&\
    \ ray,\n    const Circle<C>& circle,\n    long double eps = 1e-12L\n) {\n    return\
    \ circle_boundary_intersection(circle, ray, eps);\n}\n\ntemplate <Coordinate C,\
    \ Coordinate S>\nCircleLinearIntersection circle_boundary_intersection(\n    const\
    \ Circle<C>& circle,\n    const Segment<S>& segment,\n    long double eps = 1e-12L\n\
    ) {\n    assert(circle.radius >= 0);\n    assert(eps >= 0.0L);\n    CircleLinearIntersection\
    \ result;\n    if (segment.a == segment.b) {\n        if (on_circle(circle, segment.a,\
    \ eps)) {\n            const Point<long double> point(segment.a);\n          \
    \  result.contact_count = 1;\n            result.contacts[0] = CircleLinearContact{\n\
    \                point,\n                circle_argument(circle, point),\n   \
    \             0.0L\n            };\n        }\n        return result;\n    }\n\
    \n    const Line<S> line{segment.a, segment.b};\n    const CircleLinearIntersection\
    \ line_result =\n        circle_boundary_intersection(circle, line, eps);\n  \
    \  for (int index = 0; index < line_result.contact_count; ++index) {\n       \
    \ CircleLinearContact contact = line_result.contacts[index];\n        if (\n \
    \           contact.linear_parameter < -eps ||\n            contact.linear_parameter\
    \ > 1.0L + eps\n        ) {\n            continue;\n        }\n        if (std::fabs(contact.linear_parameter)\
    \ <= eps) {\n            contact.linear_parameter = 0.0L;\n            contact.point\
    \ = Point<long double>(segment.a);\n        } else if (std::fabs(contact.linear_parameter\
    \ - 1.0L) <= eps) {\n            contact.linear_parameter = 1.0L;\n          \
    \  contact.point = Point<long double>(segment.b);\n        }\n        contact.circle_argument\
    \ = circle_argument(circle, contact.point);\n        result.contacts[result.contact_count++]\
    \ = contact;\n    }\n    return result;\n}\n\ntemplate <Coordinate S, Coordinate\
    \ C>\nCircleLinearIntersection circle_boundary_intersection(\n    const Segment<S>&\
    \ segment,\n    const Circle<C>& circle,\n    long double eps = 1e-12L\n) {\n\
    \    return circle_boundary_intersection(circle, segment, eps);\n}\n\ntemplate\
    \ <Coordinate A, Coordinate B>\nCircleCircleIntersection circle_boundary_intersection(\n\
    \    const Circle<A>& first,\n    const Circle<B>& second,\n    long double eps\
    \ = 1e-12L\n) {\n    assert(first.radius >= 0);\n    assert(second.radius >= 0);\n\
    \    assert(eps >= 0.0L);\n    const long double full = 2.0L * std::numbers::pi_v<long\
    \ double>;\n    const long double first_radius = static_cast<long double>(first.radius);\n\
    \    const long double second_radius = static_cast<long double>(second.radius);\n\
    \    CircleCircleIntersection result;\n    result.relation = circle_relation(first,\
    \ second, eps);\n\n    auto point_coverage = [](long double argument) {\n    \
    \    return AngularCoverage{\n            AngularCoverageKind::Point,\n      \
    \      argument,\n            argument\n        };\n    };\n    auto full_coverage\
    \ = [full]() {\n        return AngularCoverage{AngularCoverageKind::Full, 0.0L,\
    \ full};\n    };\n\n    if (result.relation == CircleRelation::Coincident) {\n\
    \        if (first_radius == 0.0L) {\n            const Point<long double> point(first.center);\n\
    \            result.contact_kind = CircleContactKind::Point;\n            result.contacts[0]\
    \ = CircleContact{point, 0.0L, 0.0L};\n            result.first_inside_second\
    \ = point_coverage(0.0L);\n            result.second_inside_first = point_coverage(0.0L);\n\
    \        } else {\n            result.contact_kind = CircleContactKind::Coincident;\n\
    \            result.first_inside_second = full_coverage();\n            result.second_inside_first\
    \ = full_coverage();\n        }\n        return result;\n    }\n\n    if (result.relation\
    \ == CircleRelation::Separate) return result;\n    if (result.relation == CircleRelation::Contained)\
    \ {\n        if (first_radius < second_radius) {\n            result.first_inside_second\
    \ = first_radius == 0.0L\n                ? point_coverage(0.0L)\n           \
    \     : full_coverage();\n        } else {\n            result.second_inside_first\
    \ = second_radius == 0.0L\n                ? point_coverage(0.0L)\n          \
    \      : full_coverage();\n        }\n        return result;\n    }\n\n    const\
    \ Point<long double> first_center(first.center);\n    const Point<long double>\
    \ second_center(second.center);\n    const Point<long double> center_direction\
    \ = second_center - first_center;\n    const long double center_distance = norm(center_direction);\n\
    \    const Point<long double> unit = center_direction / center_distance;\n   \
    \ const long double along =\n        (first_radius * first_radius - second_radius\
    \ * second_radius +\n         center_distance * center_distance) /\n        (2.0L\
    \ * center_distance);\n    const Point<long double> base = first_center + unit\
    \ * along;\n\n    if (\n        result.relation == CircleRelation::ExternallyTangent\
    \ ||\n        result.relation == CircleRelation::InternallyTangent\n    ) {\n\
    \        const long double first_argument =\n            circle_argument(first,\
    \ base);\n        const long double second_argument =\n            circle_argument(second,\
    \ base);\n        result.contact_kind = CircleContactKind::Point;\n        result.contacts[0]\
    \ = CircleContact{\n            base,\n            first_argument,\n         \
    \   second_argument\n        };\n        result.first_inside_second = point_coverage(first_argument);\n\
    \        result.second_inside_first = point_coverage(second_argument);\n     \
    \   if (result.relation == CircleRelation::InternallyTangent) {\n            if\
    \ (first_radius < second_radius && first_radius > 0.0L) {\n                result.first_inside_second\
    \ = full_coverage();\n            } else if (\n                second_radius <\
    \ first_radius && second_radius > 0.0L\n            ) {\n                result.second_inside_first\
    \ = full_coverage();\n            }\n        }\n        return result;\n    }\n\
    \n    assert(result.relation == CircleRelation::Intersecting);\n    const long\
    \ double height = std::sqrt(std::max(\n        0.0L,\n        first_radius * first_radius\
    \ - along * along\n    ));\n    const Point<long double> perpendicular(-unit.y,\
    \ unit.x);\n    const Point<long double> first_point = base - perpendicular *\
    \ height;\n    const Point<long double> second_point = base + perpendicular *\
    \ height;\n    result.contact_kind = CircleContactKind::TwoPoints;\n    result.contacts[0]\
    \ = CircleContact{\n        first_point,\n        circle_argument(first, first_point),\n\
    \        circle_argument(second, first_point)\n    };\n    result.contacts[1]\
    \ = CircleContact{\n        second_point,\n        circle_argument(first, second_point),\n\
    \        circle_argument(second, second_point)\n    };\n\n    const long double\
    \ first_begin = result.contacts[0].first_argument;\n    long double first_end\
    \ = result.contacts[1].first_argument;\n    if (first_end <= first_begin) first_end\
    \ += full;\n    result.first_inside_second = AngularCoverage{\n        AngularCoverageKind::Arc,\n\
    \        first_begin,\n        first_end\n    };\n\n    const long double second_begin\
    \ = result.contacts[1].second_argument;\n    long double second_end = result.contacts[0].second_argument;\n\
    \    if (second_end <= second_begin) second_end += full;\n    result.second_inside_first\
    \ = AngularCoverage{\n        AngularCoverageKind::Arc,\n        second_begin,\n\
    \        second_end\n    };\n    return result;\n}\n\ntemplate <Coordinate C,\
    \ Coordinate L>\nbool intersects(\n    const Circle<C>& circle,\n    const Line<L>&\
    \ line,\n    long double eps = 1e-12L\n) {\n    if (circle.filled) {\n       \
    \ const Line<long double> converted{\n            Point<long double>(line.a),\n\
    \            Point<long double>(line.b)\n        };\n        return contains(\n\
    \            circle,\n            projection(converted, Point<long double>(circle.center)),\n\
    \            eps\n        );\n    }\n    return circle_boundary_intersection(circle,\
    \ line, eps).contact_count > 0;\n}\n\ntemplate <Coordinate C, Coordinate L>\n\
    bool intersects(\n    const Line<L>& line,\n    const Circle<C>& circle,\n   \
    \ long double eps = 1e-12L\n) {\n    return intersects(circle, line, eps);\n}\n\
    \ntemplate <Coordinate C, Coordinate R>\nbool intersects(\n    const Circle<C>&\
    \ circle,\n    const Ray<R>& ray,\n    long double eps = 1e-12L\n) {\n    if (circle.filled)\
    \ {\n        const Ray<long double> converted{\n            Point<long double>(ray.origin),\n\
    \            Point<long double>(ray.through)\n        };\n        return contains(\n\
    \            circle,\n            projection(converted, Point<long double>(circle.center)),\n\
    \            eps\n        );\n    }\n    return circle_boundary_intersection(circle,\
    \ ray, eps).contact_count > 0;\n}\n\ntemplate <Coordinate C, Coordinate R>\nbool\
    \ intersects(\n    const Ray<R>& ray,\n    const Circle<C>& circle,\n    long\
    \ double eps = 1e-12L\n) {\n    return intersects(circle, ray, eps);\n}\n\ntemplate\
    \ <Coordinate C, Coordinate S>\nbool intersects(\n    const Circle<C>& circle,\n\
    \    const Segment<S>& segment,\n    long double eps = 1e-12L\n) {\n    if (circle.filled)\
    \ {\n        const Segment<long double> converted{\n            Point<long double>(segment.a),\n\
    \            Point<long double>(segment.b)\n        };\n        return contains(\n\
    \            circle,\n            projection(converted, Point<long double>(circle.center)),\n\
    \            eps\n        );\n    }\n    return\n        circle_boundary_intersection(circle,\
    \ segment, eps).contact_count > 0;\n}\n\ntemplate <Coordinate C, Coordinate S>\n\
    bool intersects(\n    const Segment<S>& segment,\n    const Circle<C>& circle,\n\
    \    long double eps = 1e-12L\n) {\n    return intersects(circle, segment, eps);\n\
    }\n\ntemplate <Coordinate A, Coordinate B>\nbool intersects(\n    const Circle<A>&\
    \ first,\n    const Circle<B>& second,\n    long double eps = 1e-12L\n) {\n  \
    \  assert(first.radius >= 0);\n    assert(second.radius >= 0);\n    assert(eps\
    \ >= 0.0L);\n    if (first.filled && second.filled) {\n        if constexpr (ExactCoordinate<A>\
    \ && ExactCoordinate<B>) {\n            using W = std::common_type_t<wide_type<A>,\
    \ wide_type<B>>;\n            const W dx = W(second.center.x) - W(first.center.x);\n\
    \            const W dy = W(second.center.y) - W(first.center.y);\n          \
    \  const W radius = W(first.radius) + W(second.radius);\n            return dx\
    \ * dx + dy * dy <= radius * radius;\n        } else {\n            const long\
    \ double center_distance = geometry::distance(\n                Point<long double>(first.center),\n\
    \                Point<long double>(second.center)\n            );\n         \
    \   const long double radius_sum =\n                static_cast<long double>(first.radius)\
    \ +\n                static_cast<long double>(second.radius);\n            return\
    \ circle_detail::compare(\n                center_distance,\n                radius_sum,\n\
    \                eps\n            ) <= 0;\n        }\n    }\n    if (first.filled\
    \ != second.filled) {\n        const long double center_distance = geometry::distance(\n\
    \            Point<long double>(first.center),\n            Point<long double>(second.center)\n\
    \        );\n        const long double boundary_radius = first.filled\n      \
    \      ? static_cast<long double>(second.radius)\n            : static_cast<long\
    \ double>(first.radius);\n        const long double filled_radius = first.filled\n\
    \            ? static_cast<long double>(first.radius)\n            : static_cast<long\
    \ double>(second.radius);\n        return circle_detail::compare(\n          \
    \  std::fabs(center_distance - boundary_radius),\n            filled_radius,\n\
    \            eps\n        ) <= 0;\n    }\n    CircleRelation relation = circle_relation(first,\
    \ second, eps);\n    return\n        relation == CircleRelation::ExternallyTangent\
    \ ||\n        relation == CircleRelation::Intersecting ||\n        relation ==\
    \ CircleRelation::InternallyTangent ||\n        relation == CircleRelation::Coincident;\n\
    }\n\ntemplate <Coordinate R, Coordinate H, Coordinate C>\nRay<long double> reflected_ray(\n\
    \    const Ray<R>& incoming,\n    const Point<H>& hit,\n    const Circle<C>& circle,\n\
    \    long double eps = 1e-12L\n) {\n    assert(incoming.origin != incoming.through);\n\
    \    assert(eps >= 0.0L);\n    assert(static_cast<long double>(circle.radius)\
    \ > eps);\n    assert(\n        std::fabs(\n            geometry::distance(\n\
    \                Point<long double>(hit),\n                Point<long double>(circle.center)\n\
    \            ) -\n            static_cast<long double>(circle.radius)\n      \
    \  ) <= eps\n    );\n\n    Point<long double> hit_point(hit);\n    Point<long\
    \ double> normal = normalized(\n        hit_point - Point<long double>(circle.center)\n\
    \    );\n    Point<long double> incoming_direction =\n        Point<long double>(incoming.through)\
    \ -\n        Point<long double>(incoming.origin);\n    Point<long double> outgoing_direction\
    \ =\n        incoming_direction - normal * (2.0L * dot(incoming_direction, normal));\n\
    \    return Ray<long double>{hit_point, hit_point + outgoing_direction};\n}\n\n\
    template <Coordinate C, Coordinate P>\nstd::vector<Point<long double>> tangent_points(\n\
    \    const Circle<C>& circle,\n    const Point<P>& point,\n    long double eps\
    \ = 1e-12L\n) {\n    assert(circle.radius >= 0);\n    assert(eps >= 0.0L);\n \
    \   Point<long double> center(circle.center);\n    Point<long double> external(point);\n\
    \    Point<long double> direction = external - center;\n    long double squared_distance\
    \ = dot(direction, direction);\n    long double radius = static_cast<long double>(circle.radius);\n\
    \    if (radius == 0.0L) return {center};\n\n    long double center_distance =\
    \ std::sqrt(squared_distance);\n    int relation = circle_detail::compare(center_distance,\
    \ radius, eps);\n    if (relation < 0) return {};\n    if (relation == 0) {\n\
    \        return {center + direction * (radius / center_distance)};\n    }\n\n\
    \    Point<long double> base =\n        center + direction * (radius * radius\
    \ / squared_distance);\n    long double scale =\n        radius * std::sqrt(std::max(\n\
    \            0.0L,\n            squared_distance - radius * radius\n        ))\
    \ /\n        squared_distance;\n    Point<long double> perpendicular(-direction.y,\
    \ direction.x);\n    Point<long double> first = base - perpendicular * scale;\n\
    \    Point<long double> second = base + perpendicular * scale;\n    if (second\
    \ < first) std::swap(first, second);\n    return {first, second};\n}\n\ntemplate\
    \ <Coordinate A, Coordinate B>\nstd::vector<Line<long double>> common_tangents(\n\
    \    const Circle<A>& first,\n    const Circle<B>& second,\n    long double eps\
    \ = 1e-12L\n) {\n    assert(first.radius >= 0);\n    assert(second.radius >= 0);\n\
    \    assert(eps >= 0.0L);\n    Point<long double> first_center(first.center);\n\
    \    Point<long double> second_center(second.center);\n    Point<long double>\
    \ direction = second_center - first_center;\n    long double squared_distance\
    \ = dot(direction, direction);\n    long double center_distance = std::sqrt(squared_distance);\n\
    \    if (center_distance <= eps) return {};\n\n    long double first_radius =\
    \ static_cast<long double>(first.radius);\n    long double second_radius = static_cast<long\
    \ double>(second.radius);\n    std::vector<Line<long double>> result;\n    for\
    \ (int second_side : {1, -1}) {\n        long double difference =\n          \
    \  first_radius - second_side * second_radius;\n        int relation = circle_detail::compare(\n\
    \            std::fabs(difference),\n            center_distance,\n          \
    \  eps\n        );\n        if (relation > 0) continue;\n        long double perpendicular_length\
    \ = relation == 0 ? 0.0L : std::sqrt(\n            std::max(0.0L, squared_distance\
    \ - difference * difference)\n        );\n        int choices = perpendicular_length\
    \ <= eps ? 1 : 2;\n        for (int choice = 0; choice < choices; ++choice) {\n\
    \            long double side = choice == 0 ? -1.0L : 1.0L;\n            Point<long\
    \ double> normal =\n                direction * (difference / squared_distance)\
    \ +\n                Point<long double>(-direction.y, direction.x) *\n       \
    \             (side * perpendicular_length / squared_distance);\n            normal\
    \ = normalized(normal);\n            Point<long double> contact =\n          \
    \      first_center + normal * first_radius;\n            Line<long double> tangent\
    \ =\n                circle_detail::tangent_line(contact, normal, eps);\n    \
    \        bool duplicate = false;\n            for (const Line<long double>& existing\
    \ : result) {\n                if (circle_detail::same_line(existing, tangent,\
    \ eps)) {\n                    duplicate = true;\n                    break;\n\
    \                }\n            }\n            if (!duplicate) result.push_back(tangent);\n\
    \        }\n    }\n    std::sort(\n        result.begin(),\n        result.end(),\n\
    \        [](const Line<long double>& left, const Line<long double>& right) {\n\
    \            if (left.a != right.a) return left.a < right.a;\n            return\
    \ left.b < right.b;\n        }\n    );\n    return result;\n}\n\ntemplate <Coordinate\
    \ A, Coordinate B>\nstd::vector<Point<long double>> common_tangent_points(\n \
    \   const Circle<A>& first,\n    const Circle<B>& second,\n    long double eps\
    \ = 1e-12L\n) {\n    std::vector<Point<long double>> result;\n    for (const Line<long\
    \ double>& line : common_tangents(first, second, eps)) {\n        circle_detail::push_unique(result,\
    \ line.a, eps);\n    }\n    std::sort(result.begin(), result.end());\n    return\
    \ result;\n}\n\n// These area functions use the enclosed disks, independent of\
    \ `filled`.\ntemplate <Coordinate A, Coordinate B>\nlong double circle_circle_intersection_area(\n\
    \    const Circle<A>& first,\n    const Circle<B>& second,\n    long double eps\
    \ = 1e-12L\n) {\n    assert(first.radius >= 0);\n    assert(second.radius >= 0);\n\
    \    assert(eps >= 0.0L);\n    const long double first_radius = static_cast<long\
    \ double>(first.radius);\n    const long double second_radius = static_cast<long\
    \ double>(second.radius);\n    const CircleRelation relation = circle_relation(first,\
    \ second, eps);\n    if (\n        relation == CircleRelation::Separate ||\n \
    \       relation == CircleRelation::ExternallyTangent\n    ) {\n        return\
    \ 0.0L;\n    }\n    if (\n        relation == CircleRelation::Contained ||\n \
    \       relation == CircleRelation::InternallyTangent ||\n        relation ==\
    \ CircleRelation::Coincident\n    ) {\n        const long double radius = std::min(first_radius,\
    \ second_radius);\n        return std::numbers::pi_v<long double> * radius * radius;\n\
    \    }\n\n    const long double center_distance = geometry::distance(\n      \
    \  Point<long double>(first.center),\n        Point<long double>(second.center)\n\
    \    );\n    const long double first_cosine = std::clamp(\n        (\n       \
    \     (center_distance - second_radius) *\n                (center_distance +\
    \ second_radius) +\n            first_radius * first_radius\n        ) / (2.0L\
    \ * center_distance * first_radius),\n        -1.0L,\n        1.0L\n    );\n \
    \   const long double second_cosine = std::clamp(\n        (\n            (center_distance\
    \ - first_radius) *\n                (center_distance + first_radius) +\n    \
    \        second_radius * second_radius\n        ) / (2.0L * center_distance *\
    \ second_radius),\n        -1.0L,\n        1.0L\n    );\n    const long double\
    \ radicand =\n        (-center_distance + first_radius + second_radius) *\n  \
    \      (center_distance + first_radius - second_radius) *\n        (center_distance\
    \ - first_radius + second_radius) *\n        (center_distance + first_radius +\
    \ second_radius);\n    const long double height =\n        std::sqrt(std::max(0.0L,\
    \ radicand)) / (2.0L * center_distance);\n    const long double first_sine =\n\
    \        std::clamp(height / first_radius, 0.0L, 1.0L);\n    const long double\
    \ second_sine =\n        std::clamp(height / second_radius, 0.0L, 1.0L);\n   \
    \ const long double first_angle = std::atan2(first_sine, first_cosine);\n    const\
    \ long double second_angle = std::atan2(second_sine, second_cosine);\n    return\n\
    \        first_radius * first_radius *\n            circle_detail::circular_segment_angle_term(\n\
    \                first_angle,\n                first_sine,\n                first_cosine\n\
    \            ) +\n        second_radius * second_radius *\n            circle_detail::circular_segment_angle_term(\n\
    \                second_angle,\n                second_sine,\n               \
    \ second_cosine\n            );\n}\n\ntemplate <Coordinate C, Coordinate P>\n\
    long double circle_polygon_intersection_area(\n    const Circle<C>& circle,\n\
    \    const std::vector<Point<P>>& polygon,\n    long double eps = 1e-12L\n) {\n\
    \    assert(circle.radius >= 0);\n    assert(eps >= 0.0L);\n    if (polygon.empty()\
    \ || circle.radius == 0) return 0.0L;\n\n    const Point<long double> center(circle.center);\n\
    \    const long double radius = static_cast<long double>(circle.radius);\n   \
    \ long double result = 0.0L;\n    for (std::size_t index = 0; index < polygon.size();\
    \ ++index) {\n        const Point<long double> first =\n            Point<long\
    \ double>(polygon[index]) - center;\n        const Point<long double> second =\n\
    \            Point<long double>(polygon[(index + 1) % polygon.size()]) - center;\n\
    \        result += circle_detail::segment_disk_signed_area(\n            first,\n\
    \            second,\n            radius,\n            eps\n        );\n    }\n\
    \    return std::fabs(result);\n}\n\nnamespace circle_detail {\n\ntemplate <Coordinate\
    \ T>\nPoint<long double> point_toward(\n    const Circle<T>& circle,\n    const\
    \ Point<long double>& target\n) {\n    assert(circle.radius >= 0);\n    const\
    \ Point<long double> center(circle.center);\n    const long double radius = static_cast<long\
    \ double>(circle.radius);\n    const Point<long double> direction = target - center;\n\
    \    const long double length = norm(direction);\n    if (length == 0.0L) {\n\
    \        return center + Point<long double>(-radius, 0.0L);\n    }\n    return\
    \ center + direction * (radius / length);\n}\n\ninline void consider(\n    ClosestPoints&\
    \ best,\n    const ClosestPoints& candidate\n) {\n    closest_points_detail::consider(best,\
    \ candidate);\n}\n\n}  // namespace circle_detail\n\ntemplate <Coordinate C, Coordinate\
    \ P>\nClosestPoints closest_points(\n    const Circle<C>& circle,\n    const Point<P>&\
    \ point,\n    long double eps = 1e-12L\n) {\n    const Point<long double> converted(point);\n\
    \    if (circle.filled && contains(circle, converted, eps)) {\n        return\
    \ ClosestPoints{converted, converted};\n    }\n    return ClosestPoints{\n   \
    \     circle_detail::point_toward(circle, converted),\n        converted\n   \
    \ };\n}\n\ntemplate <Coordinate P, Coordinate C>\nClosestPoints closest_points(\n\
    \    const Point<P>& point,\n    const Circle<C>& circle,\n    long double eps\
    \ = 1e-12L\n) {\n    return closest_points_detail::reversed(\n        closest_points(circle,\
    \ point, eps)\n    );\n}\n\ntemplate <Coordinate C, Coordinate L>\nClosestPoints\
    \ closest_points(\n    const Circle<C>& circle,\n    const Line<L>& line,\n  \
    \  long double eps = 1e-12L\n) {\n    const Line<long double> converted{\n   \
    \     Point<long double>(line.a),\n        Point<long double>(line.b)\n    };\n\
    \    const Point<long double> point = projection(\n        converted,\n      \
    \  Point<long double>(circle.center)\n    );\n    if (circle.filled) return closest_points(circle,\
    \ point, eps);\n\n    const CircleLinearIntersection common =\n        circle_boundary_intersection(circle,\
    \ line, eps);\n    if (common.contact_count > 0) {\n        return ClosestPoints{\n\
    \            common.contacts[0].point,\n            common.contacts[0].point\n\
    \        };\n    }\n    return ClosestPoints{\n        circle_detail::point_toward(circle,\
    \ point),\n        point\n    };\n}\n\ntemplate <Coordinate L, Coordinate C>\n\
    ClosestPoints closest_points(\n    const Line<L>& line,\n    const Circle<C>&\
    \ circle,\n    long double eps = 1e-12L\n) {\n    return closest_points_detail::reversed(closest_points(circle,\
    \ line, eps));\n}\n\ntemplate <Coordinate C, Coordinate R>\nClosestPoints closest_points(\n\
    \    const Circle<C>& circle,\n    const Ray<R>& ray,\n    long double eps = 1e-12L\n\
    ) {\n    const Ray<long double> converted{\n        Point<long double>(ray.origin),\n\
    \        Point<long double>(ray.through)\n    };\n    const Point<long double>\
    \ point = projection(\n        converted,\n        Point<long double>(circle.center)\n\
    \    );\n    if (circle.filled) return closest_points(circle, point, eps);\n\n\
    \    const CircleLinearIntersection common =\n        circle_boundary_intersection(circle,\
    \ ray, eps);\n    if (common.contact_count > 0) {\n        return ClosestPoints{\n\
    \            common.contacts[0].point,\n            common.contacts[0].point\n\
    \        };\n    }\n    return ClosestPoints{\n        circle_detail::point_toward(circle,\
    \ point),\n        point\n    };\n}\n\ntemplate <Coordinate R, Coordinate C>\n\
    ClosestPoints closest_points(\n    const Ray<R>& ray,\n    const Circle<C>& circle,\n\
    \    long double eps = 1e-12L\n) {\n    return closest_points_detail::reversed(closest_points(circle,\
    \ ray, eps));\n}\n\ntemplate <Coordinate C, Coordinate S>\nClosestPoints closest_points(\n\
    \    const Circle<C>& circle,\n    const Segment<S>& segment,\n    long double\
    \ eps = 1e-12L\n) {\n    const Segment<long double> converted{\n        Point<long\
    \ double>(segment.a),\n        Point<long double>(segment.b)\n    };\n    const\
    \ Point<long double> center(circle.center);\n    const Point<long double> projected\
    \ = projection(converted, center);\n    if (circle.filled) return closest_points(circle,\
    \ projected, eps);\n\n    const CircleLinearIntersection common =\n        circle_boundary_intersection(circle,\
    \ segment, eps);\n    if (common.contact_count > 0) {\n        return ClosestPoints{\n\
    \            common.contacts[0].point,\n            common.contacts[0].point\n\
    \        };\n    }\n    ClosestPoints result{\n        circle_detail::point_toward(circle,\
    \ projected),\n        projected\n    };\n    for (const Point<long double>& point\
    \ : {converted.a, converted.b}) {\n        circle_detail::consider(\n        \
    \    result,\n            ClosestPoints{circle_detail::point_toward(circle, point),\
    \ point}\n        );\n    }\n    return result;\n}\n\ntemplate <Coordinate S,\
    \ Coordinate C>\nClosestPoints closest_points(\n    const Segment<S>& segment,\n\
    \    const Circle<C>& circle,\n    long double eps = 1e-12L\n) {\n    return closest_points_detail::reversed(\n\
    \        closest_points(circle, segment, eps)\n    );\n}\n\ntemplate <Coordinate\
    \ A, Coordinate B>\nClosestPoints closest_points(\n    const Circle<A>& first,\n\
    \    const Circle<B>& second,\n    long double eps = 1e-12L\n) {\n    if (first.filled\
    \ && !second.filled) {\n        return closest_points_detail::reversed(\n    \
    \        closest_points(second, first, eps)\n        );\n    }\n\n    if (!first.filled\
    \ && second.filled) {\n        const ClosestPoints center_result =\n         \
    \   closest_points(first, second.center, eps);\n        if (contains(second, center_result.first,\
    \ eps)) {\n            return ClosestPoints{center_result.first, center_result.first};\n\
    \        }\n        const ClosestPoints filled_result =\n            closest_points(second,\
    \ center_result.first, eps);\n        return ClosestPoints{center_result.first,\
    \ filled_result.first};\n    }\n\n    if (first.filled && second.filled) {\n \
    \       assert(first.radius >= 0);\n        assert(second.radius >= 0);\n    \
    \    const Point<long double> first_center(first.center);\n        const Point<long\
    \ double> second_center(second.center);\n        Point<long double> direction\
    \ = second_center - first_center;\n        const long double center_distance =\
    \ norm(direction);\n        if (center_distance == 0.0L) {\n            return\
    \ ClosestPoints{first_center, first_center};\n        }\n        direction = direction\
    \ / center_distance;\n        const long double first_radius =\n            static_cast<long\
    \ double>(first.radius);\n        const long double second_radius =\n        \
    \    static_cast<long double>(second.radius);\n        if (intersects(first, second,\
    \ eps)) {\n            const long double left = std::max(\n                -first_radius,\n\
    \                center_distance - second_radius\n            );\n           \
    \ const long double right = std::min(\n                first_radius,\n       \
    \         center_distance + second_radius\n            );\n            const Point<long\
    \ double> common =\n                first_center + direction * ((left + right)\
    \ / 2.0L);\n            return ClosestPoints{common, common};\n        }\n   \
    \     return ClosestPoints{\n            first_center + direction * first_radius,\n\
    \            second_center - direction * second_radius\n        };\n    }\n\n\
    \    const CircleCircleIntersection common =\n        circle_boundary_intersection(first,\
    \ second, eps);\n    if (common.contact_count() > 0) {\n        return ClosestPoints{\n\
    \            common.contacts[0].point,\n            common.contacts[0].point\n\
    \        };\n    }\n\n    const Point<long double> first_center(first.center);\n\
    \    const Point<long double> second_center(second.center);\n    if (circle_relation(first,\
    \ second, eps) == CircleRelation::Coincident) {\n        const Point<long double>\
    \ point =\n            circle_detail::point_toward(first, first_center);\n   \
    \     return ClosestPoints{point, point};\n    }\n    Point<long double> direction\
    \ = second_center - first_center;\n    const long double center_distance = norm(direction);\n\
    \    if (center_distance == 0.0L) {\n        const Point<long double> first_point\
    \ =\n            circle_detail::point_toward(first, first_center);\n        const\
    \ Point<long double> second_point =\n            circle_detail::point_toward(second,\
    \ second_center);\n        return ClosestPoints{first_point, second_point};\n\
    \    }\n    direction = direction / center_distance;\n    const long double first_radius\
    \ = static_cast<long double>(first.radius);\n    const long double second_radius\
    \ = static_cast<long double>(second.radius);\n    ClosestPoints result{\n    \
    \    first_center + direction * first_radius,\n        second_center + direction\
    \ * second_radius\n    };\n    for (const long double first_sign : {-1.0L, 1.0L})\
    \ {\n        for (const long double second_sign : {-1.0L, 1.0L}) {\n         \
    \   circle_detail::consider(\n                result,\n                ClosestPoints{\n\
    \                    first_center + direction * (first_sign * first_radius),\n\
    \                    second_center + direction * (second_sign * second_radius)\n\
    \                }\n            );\n        }\n    }\n    return result;\n}\n\n\
    template <Coordinate C, Coordinate P>\nlong double distance(const Circle<C>& circle,\
    \ const Point<P>& point) {\n    const ClosestPoints result = closest_points(circle,\
    \ point);\n    return geometry::distance(result.first, result.second);\n}\n\n\
    template <Coordinate P, Coordinate C>\nlong double distance(const Point<P>& point,\
    \ const Circle<C>& circle) {\n    return distance(circle, point);\n}\n\ntemplate\
    \ <Coordinate C, Coordinate L>\nlong double distance(const Circle<C>& circle,\
    \ const Line<L>& line) {\n    const ClosestPoints result = closest_points(circle,\
    \ line);\n    return geometry::distance(result.first, result.second);\n}\n\ntemplate\
    \ <Coordinate L, Coordinate C>\nlong double distance(const Line<L>& line, const\
    \ Circle<C>& circle) {\n    return distance(circle, line);\n}\n\ntemplate <Coordinate\
    \ C, Coordinate R>\nlong double distance(const Circle<C>& circle, const Ray<R>&\
    \ ray) {\n    const ClosestPoints result = closest_points(circle, ray);\n    return\
    \ geometry::distance(result.first, result.second);\n}\n\ntemplate <Coordinate\
    \ R, Coordinate C>\nlong double distance(const Ray<R>& ray, const Circle<C>& circle)\
    \ {\n    return distance(circle, ray);\n}\n\ntemplate <Coordinate C, Coordinate\
    \ S>\nlong double distance(const Circle<C>& circle, const Segment<S>& segment)\
    \ {\n    const ClosestPoints result = closest_points(circle, segment);\n    return\
    \ geometry::distance(result.first, result.second);\n}\n\ntemplate <Coordinate\
    \ S, Coordinate C>\nlong double distance(const Segment<S>& segment, const Circle<C>&\
    \ circle) {\n    return distance(circle, segment);\n}\n\ntemplate <Coordinate\
    \ A, Coordinate B>\nlong double distance(const Circle<A>& first, const Circle<B>&\
    \ second) {\n    const ClosestPoints result = closest_points(first, second);\n\
    \    return geometry::distance(result.first, result.second);\n}\n\n}  // namespace\
    \ geometry\n}  // namespace m1une\n\n\n#line 19 \"geometry/polygon.hpp\"\n\nnamespace\
    \ m1une {\nnamespace geometry {\n\nenum class PointInPolygon {\n    Outside =\
    \ 0,\n    Boundary = 1,\n    Inside = 2,\n};\n\ntemplate <Coordinate T>\nstruct\
    \ Polygon {\n    std::vector<Point<T>> vertices;\n    bool filled = true;\n};\n\
    \ntemplate <Coordinate T, typename Scalar>\nrequires (std::is_arithmetic_v<Scalar>\
    \ || Coordinate<Scalar>)\nPolygon<std::common_type_t<T, Scalar>> operator*(\n\
    \    const Polygon<T>& polygon,\n    Scalar scalar\n) {\n    using Result = std::common_type_t<T,\
    \ Scalar>;\n    Polygon<Result> scaled;\n    scaled.vertices.reserve(polygon.vertices.size());\n\
    \    for (const Point<T>& point : polygon.vertices) {\n        scaled.vertices.push_back(point\
    \ * scalar);\n    }\n    scaled.filled = polygon.filled;\n    return scaled;\n\
    }\n\ntemplate <typename Scalar, Coordinate T>\nrequires (std::is_arithmetic_v<Scalar>\
    \ || Coordinate<Scalar>)\nPolygon<std::common_type_t<T, Scalar>> operator*(\n\
    \    Scalar scalar,\n    const Polygon<T>& polygon\n) {\n    return polygon *\
    \ scalar;\n}\n\nstruct ParameterInterval {\n    long double begin = 0.0L;\n  \
    \  long double end = 0.0L;\n};\n\ntemplate <Coordinate T>\nconstexpr Point<long\
    \ double> centroid(\n    const std::array<Point<T>, 3>& triangle\n) {\n    return\
    \ Point<long double>(\n        (\n            static_cast<long double>(triangle[0].x)\
    \ +\n            static_cast<long double>(triangle[1].x) +\n            static_cast<long\
    \ double>(triangle[2].x)\n        ) / 3,\n        (\n            static_cast<long\
    \ double>(triangle[0].y) +\n            static_cast<long double>(triangle[1].y)\
    \ +\n            static_cast<long double>(triangle[2].y)\n        ) / 3\n    );\n\
    }\n\nnamespace polygon_detail {\n\ntemplate <Coordinate T>\nstd::vector<Point<T>>\
    \ clean_polygon_vertices(\n    std::vector<Point<T>> polygon,\n    long double\
    \ eps\n) {\n    if (\n        polygon.size() >= 2 &&\n        polygon.front()\
    \ == polygon.back()\n    ) {\n        polygon.pop_back();\n    }\n\n    std::vector<Point<T>>\
    \ deduplicated;\n    for (const Point<T>& point : polygon) {\n        if (deduplicated.empty()\
    \ || deduplicated.back() != point) {\n            deduplicated.push_back(point);\n\
    \        }\n    }\n    if (\n        deduplicated.size() >= 2 &&\n        deduplicated.front()\
    \ == deduplicated.back()\n    ) {\n        deduplicated.pop_back();\n    }\n\n\
    \    bool changed = true;\n    while (changed && deduplicated.size() >= 3) {\n\
    \        changed = false;\n        std::vector<Point<T>> cleaned;\n        std::size_t\
    \ size = deduplicated.size();\n        for (std::size_t index = 0; index < size;\
    \ ++index) {\n            const Point<T>& previous =\n                deduplicated[(index\
    \ + size - 1) % size];\n            const Point<T>& current = deduplicated[index];\n\
    \            const Point<T>& next =\n                deduplicated[(index + 1)\
    \ % size];\n            if (\n                orientation(previous, current, next,\
    \ eps) == 0 &&\n                sign<T>(dot(current - previous, next - current),\
    \ eps) >= 0\n            ) {\n                changed = true;\n            } else\
    \ {\n                cleaned.push_back(current);\n            }\n        }\n \
    \       deduplicated = std::move(cleaned);\n    }\n    return deduplicated;\n\
    }\n\ntemplate <Coordinate T>\nbool in_ccw_triangle(\n    const Point<T>& point,\n\
    \    const Point<T>& first,\n    const Point<T>& second,\n    const Point<T>&\
    \ third,\n    long double eps\n) {\n    return\n        orientation(first, second,\
    \ point, eps) >= 0 &&\n        orientation(second, third, point, eps) >= 0 &&\n\
    \        orientation(third, first, point, eps) >= 0;\n}\n\n}  // namespace polygon_detail\n\
    \ntemplate <PointRecord P>\nwide_type<typename P::coordinate_type> polygon_area2(const\
    \ std::vector<P>& polygon) {\n    using T = typename P::coordinate_type;\n   \
    \ wide_type<T> result = 0;\n    std::size_t n = polygon.size();\n    for (std::size_t\
    \ i = 0; i < n; i++) {\n        result += cross(polygon[i], polygon[(i + 1) %\
    \ n]);\n    }\n    return result;\n}\n\ntemplate <Coordinate T>\nwide_type<T>\
    \ polygon_area2(const std::vector<Point<T>>& polygon) {\n    return polygon_area2<Point<T>>(polygon);\n\
    }\n\ntemplate <PointRecord P>\nlong double polygon_area(const std::vector<P>&\
    \ polygon) {\n    return std::fabs(static_cast<long double>(polygon_area2(polygon)))\
    \ / 2;\n}\n\ntemplate <Coordinate T>\nlong double polygon_area(const std::vector<Point<T>>&\
    \ polygon) {\n    return polygon_area<Point<T>>(polygon);\n}\n\ntemplate <PointRecord\
    \ P>\nstd::optional<Point<long double>> polygon_centroid(\n    const std::vector<P>&\
    \ polygon,\n    long double eps = 1e-12L\n) {\n    using T = typename P::coordinate_type;\n\
    \    if (polygon.size() < 3) return std::nullopt;\n\n    wide_type<T> signed_area2\
    \ = polygon_area2(polygon);\n    if (sign<T>(signed_area2, eps) == 0) return std::nullopt;\n\
    \n    long double x_numerator = 0;\n    long double y_numerator = 0;\n    std::size_t\
    \ size = polygon.size();\n    for (std::size_t index = 0; index < size; ++index)\
    \ {\n        const Point<T>& current = polygon[index];\n        const Point<T>&\
    \ next = polygon[(index + 1) % size];\n        long double weight = static_cast<long\
    \ double>(cross(current, next));\n        x_numerator +=\n            (static_cast<long\
    \ double>(current.x) +\n             static_cast<long double>(next.x)) *\n   \
    \         weight;\n        y_numerator +=\n            (static_cast<long double>(current.y)\
    \ +\n             static_cast<long double>(next.y)) *\n            weight;\n \
    \   }\n    long double denominator =\n        3.0L * static_cast<long double>(signed_area2);\n\
    \    return Point<long double>(\n        x_numerator / denominator,\n        y_numerator\
    \ / denominator\n    );\n}\n\ntemplate <Coordinate T>\nstd::optional<Point<long\
    \ double>> polygon_centroid(\n    const std::vector<Point<T>>& polygon,\n    long\
    \ double eps = 1e-12L\n) {\n    return polygon_centroid<Point<T>>(polygon, eps);\n\
    }\n\ntemplate <Coordinate T>\nstd::optional<Point<long double>> centroid(\n  \
    \  const std::vector<Point<T>>& polygon,\n    long double eps = 1e-12L\n) {\n\
    \    return polygon_centroid(polygon, eps);\n}\n\ntemplate <Coordinate T>\nstd::optional<Point<long\
    \ double>> polygon_center_of_gravity(\n    const std::vector<Point<T>>& polygon,\n\
    \    long double eps = 1e-12L\n) {\n    return polygon_centroid(polygon, eps);\n\
    }\n\nnamespace polygon_detail {\n\n// Lexicographic event order is an infinitesimal\
    \ shear of the plane.\n// Vertical edges need no special events or division.\n\
    template <PointRecord P>\nbool simple_sweep(const std::vector<P>& polygon) {\n\
    \    using T = typename P::coordinate_type;\n    const std::size_t n = polygon.size();\n\
    \    auto point = [&](std::size_t i) -> const Point<T>& { return polygon[i]; };\n\
    \    std::vector<std::size_t> order(n);\n    std::iota(order.begin(), order.end(),\
    \ std::size_t(0));\n    std::sort(order.begin(), order.end(), [&](auto a, auto\
    \ b) { return point(a) < point(b); });\n    for (std::size_t i = 1; i < n; ++i)\
    \ {\n        if (point(order[i - 1]) == point(order[i])) return false;\n    }\n\
    \n    auto ends = [&](std::size_t i) {\n        return std::minmax(point(i), point((i\
    \ + 1) % n));\n    };\n    // Compare at the later left endpoint. Active edges\
    \ keep this order\n    // up to the first intersection, which is tested as soon\
    \ as its two\n    // edges become neighbors. At a shared start compare outgoing\
    \ slopes.\n    auto below = [&](std::size_t i, std::size_t j) {\n        auto\
    \ [a, b] = ends(i);\n        auto [c, d] = ends(j);\n        if (a < c) return\
    \ orientation(a, b, c) >= 0;\n        if (c < a) return orientation(c, d, a) <\
    \ 0;\n        return orientation(a, b, d) > 0;\n    };\n    auto conflict = [&](std::size_t\
    \ i, std::size_t j) {\n        std::size_t u = (i + 1) % n, v = (j + 1) % n;\n\
    \        if (u == j || v == i) return false;\n        return intersects(Segment<T>{point(i),\
    \ point(u)}, Segment<T>{point(j), point(v)});\n    };\n    std::set<std::size_t,\
    \ decltype(below)> active(below);\n    std::vector<typename decltype(active)::iterator>\
    \ position(n);\n    for (auto v : order) {\n        std::size_t prev = (v + n\
    \ - 1) % n;\n        for (auto i : {prev, v}) {\n            if (ends(i).second\
    \ != point(v)) continue;\n            auto next = active.erase(position[i]);\n\
    \            if (next != active.begin() && next != active.end() &&\n         \
    \       conflict(*std::prev(next), *next)) return false;\n        }\n        for\
    \ (auto i : {prev, v}) {\n            if (ends(i).first != point(v)) continue;\n\
    \            auto [it, inserted] = active.insert(i);\n            if (!inserted)\
    \ return false;\n            position[i] = it;\n            if (it != active.begin()\
    \ && conflict(*std::prev(it), i)) return false;\n            if (std::next(it)\
    \ != active.end() && conflict(i, *std::next(it))) return false;\n        }\n \
    \   }\n    return true;\n}\n\n}  // namespace polygon_detail\n\ntemplate <PointRecord\
    \ P>\nbool is_simple_polygon(\n    const std::vector<P>& polygon,\n    long double\
    \ eps = 1e-12L\n) {\n    using T = typename P::coordinate_type;\n    if (polygon.size()\
    \ < 3) return false;\n    std::size_t size = polygon.size();\n    for (std::size_t\
    \ index = 0; index < size; ++index) {\n        const Point<T>& previous = polygon[(index\
    \ + size - 1) % size];\n        const Point<T>& current = polygon[index];\n  \
    \      const Point<T>& next = polygon[(index + 1) % size];\n        if (current\
    \ == next) return false;\n        if (orientation(previous, current, next, eps)\
    \ == 0) {\n            if constexpr (ExactCoordinate<T>) {\n                if\
    \ ((previous < current) == (next < current)) return false;\n            } else\
    \ if (sign<T>(dot(current - previous, next - current), eps) < 0) {\n         \
    \       return false;\n            }\n        }\n    }\n    if constexpr (ExactCoordinate<T>)\
    \ return polygon_detail::simple_sweep(polygon);\n    // Epsilon comparisons do\
    \ not give a strict ordering for the sweep.\n    for (std::size_t first_index\
    \ = 0; first_index < size; ++first_index) {\n        Segment<T> first{\n     \
    \       polygon[first_index],\n            polygon[(first_index + 1) % size]\n\
    \        };\n        for (\n            std::size_t second_index = first_index\
    \ + 1;\n            second_index < size;\n            ++second_index\n       \
    \ ) {\n            bool adjacent =\n                second_index == first_index\
    \ + 1 ||\n                (first_index == 0 && second_index + 1 == size);\n  \
    \          if (adjacent) continue;\n\n            Segment<T> second{\n       \
    \         polygon[second_index],\n                polygon[(second_index + 1) %\
    \ size]\n            };\n            if (intersects(first, second, eps)) return\
    \ false;\n        }\n    }\n    return true;\n}\n\ntemplate <Coordinate T>\nbool\
    \ is_simple_polygon(\n    const std::vector<Point<T>>& polygon,\n    long double\
    \ eps = 1e-12L\n) {\n    return is_simple_polygon<Point<T>>(polygon, eps);\n}\n\
    \ntemplate <Coordinate T>\nstd::optional<std::vector<std::array<Point<T>, 3>>>\
    \ triangulate_polygon(\n    std::vector<Point<T>> polygon,\n    long double eps\
    \ = 1e-12L\n) {\n    polygon =\n        polygon_detail::clean_polygon_vertices(std::move(polygon),\
    \ eps);\n    if (polygon.size() < 3) return std::nullopt;\n\n    wide_type<T>\
    \ signed_area2 = polygon_area2(polygon);\n    if (sign<T>(signed_area2, eps) ==\
    \ 0) return std::nullopt;\n    if (!is_simple_polygon(polygon, eps)) return std::nullopt;\n\
    \    if (sign<T>(signed_area2, eps) < 0) {\n        std::reverse(polygon.begin(),\
    \ polygon.end());\n    }\n\n    std::vector<std::size_t> remaining(polygon.size());\n\
    \    for (std::size_t index = 0; index < polygon.size(); ++index) {\n        remaining[index]\
    \ = index;\n    }\n\n    std::vector<std::array<Point<T>, 3>> result;\n    result.reserve(polygon.size()\
    \ - 2);\n    while (remaining.size() > 3) {\n        bool found_ear = false;\n\
    \        std::size_t size = remaining.size();\n        for (std::size_t position\
    \ = 0; position < size; ++position) {\n            std::size_t previous_index\
    \ =\n                remaining[(position + size - 1) % size];\n            std::size_t\
    \ current_index = remaining[position];\n            std::size_t next_index =\n\
    \                remaining[(position + 1) % size];\n            const Point<T>&\
    \ previous = polygon[previous_index];\n            const Point<T>& current = polygon[current_index];\n\
    \            const Point<T>& next = polygon[next_index];\n            if (orientation(previous,\
    \ current, next, eps) <= 0) continue;\n\n            bool contains_vertex = false;\n\
    \            for (std::size_t other_index : remaining) {\n                if (\n\
    \                    other_index == previous_index ||\n                    other_index\
    \ == current_index ||\n                    other_index == next_index\n       \
    \         ) {\n                    continue;\n                }\n            \
    \    if (\n                    polygon_detail::in_ccw_triangle(\n            \
    \            polygon[other_index],\n                        previous,\n      \
    \                  current,\n                        next,\n                 \
    \       eps\n                    )\n                ) {\n                    contains_vertex\
    \ = true;\n                    break;\n                }\n            }\n    \
    \        if (contains_vertex) continue;\n\n            std::array<Point<T>, 3>\
    \ triangle;\n            triangle[0] = previous;\n            triangle[1] = current;\n\
    \            triangle[2] = next;\n            result.push_back(std::move(triangle));\n\
    \            remaining.erase(\n                remaining.begin() +\n         \
    \       static_cast<std::ptrdiff_t>(position)\n            );\n            found_ear\
    \ = true;\n            break;\n        }\n        if (!found_ear) return std::nullopt;\n\
    \    }\n\n    std::array<Point<T>, 3> triangle;\n    triangle[0] = polygon[remaining[0]];\n\
    \    triangle[1] = polygon[remaining[1]];\n    triangle[2] = polygon[remaining[2]];\n\
    \    if (orientation(triangle[0], triangle[1], triangle[2], eps) <= 0) {\n   \
    \     return std::nullopt;\n    }\n    result.push_back(std::move(triangle));\n\
    \    return result;\n}\n\ntemplate <PointRecord P>\nPointInPolygon point_in_polygon(\n\
    \    const std::vector<P>& polygon,\n    const Point<typename P::coordinate_type>&\
    \ point,\n    long double eps = 1e-12L\n) {\n    using T = typename P::coordinate_type;\n\
    \    bool inside = false;\n    std::size_t n = polygon.size();\n    for (std::size_t\
    \ i = 0; i < n; i++) {\n        const Point<T>& a = polygon[i];\n        const\
    \ Point<T>& b = polygon[(i + 1) % n];\n        if (on_segment(Segment<T>{a, b},\
    \ point, eps)) {\n            return PointInPolygon::Boundary;\n        }\n\n\
    \        if (a.y <= point.y) {\n            if (point.y < b.y && orientation(a,\
    \ b, point, eps) > 0) {\n                inside = !inside;\n            }\n  \
    \      } else if (b.y <= point.y && orientation(a, b, point, eps) < 0) {\n   \
    \         inside = !inside;\n        }\n    }\n    return inside ? PointInPolygon::Inside\
    \ : PointInPolygon::Outside;\n}\n\ntemplate <Coordinate T>\nPointInPolygon point_in_polygon(\n\
    \    const std::vector<Point<T>>& polygon,\n    const Point<T>& point,\n    long\
    \ double eps = 1e-12L\n) {\n    return point_in_polygon<Point<T>>(polygon, point,\
    \ eps);\n}\n\ntemplate <Coordinate T, Coordinate P>\nPointInPolygon point_in_polygon(\n\
    \    const Polygon<T>& polygon,\n    const Point<P>& point,\n    long double eps\
    \ = 1e-12L\n) {\n    assert(polygon.vertices.size() >= 3);\n    if constexpr (std::is_same_v<T,\
    \ P>) {\n        return point_in_polygon(polygon.vertices, point, eps);\n    }\
    \ else {\n        std::vector<Point<long double>> vertices;\n        vertices.reserve(polygon.vertices.size());\n\
    \        for (const Point<T>& vertex : polygon.vertices) {\n            vertices.emplace_back(vertex);\n\
    \        }\n        return point_in_polygon(vertices, Point<long double>(point),\
    \ eps);\n    }\n}\n\ntemplate <Coordinate T, Coordinate P>\nbool contains(\n \
    \   const Polygon<T>& polygon,\n    const Point<P>& point,\n    long double eps\
    \ = 1e-12L\n) {\n    const PointInPolygon relation = point_in_polygon(polygon,\
    \ point, eps);\n    return polygon.filled\n        ? relation != PointInPolygon::Outside\n\
    \        : relation == PointInPolygon::Boundary;\n}\n\nnamespace polygon_clip_detail\
    \ {\n\nstruct Event {\n    long double parameter;\n    bool toggle;\n};\n\ninline\
    \ bool close_parameter(\n    long double first,\n    long double second,\n   \
    \ long double eps\n) {\n    return std::fabs(first - second) <= eps * std::max({\n\
    \        1.0L,\n        std::fabs(first),\n        std::fabs(second)\n    });\n\
    }\n\ninline long double parameter_on_line(\n    const Point<long double>& origin,\n\
    \    const Point<long double>& direction,\n    const Point<long double>& point\n\
    ) {\n    return dot(point - origin, direction) / dot(direction, direction);\n\
    }\n\ninline std::vector<Event> grouped_events(\n    std::vector<Event> events,\n\
    \    long double eps\n) {\n    std::sort(\n        events.begin(),\n        events.end(),\n\
    \        [](const Event& first, const Event& second) {\n            return first.parameter\
    \ < second.parameter;\n        }\n    );\n    std::vector<Event> result;\n   \
    \ for (const Event& event : events) {\n        if (\n            result.empty()\
    \ ||\n            !close_parameter(result.back().parameter, event.parameter, eps)\n\
    \        ) {\n            result.push_back(event);\n        } else {\n       \
    \     result.back().toggle = result.back().toggle != event.toggle;\n        }\n\
    \    }\n    return result;\n}\n\ninline std::vector<ParameterInterval> merge_intervals(\n\
    \    std::vector<ParameterInterval> intervals,\n    long double eps\n) {\n   \
    \ for (ParameterInterval& interval : intervals) {\n        if (interval.end <\
    \ interval.begin) {\n            std::swap(interval.begin, interval.end);\n  \
    \      }\n    }\n    std::sort(\n        intervals.begin(),\n        intervals.end(),\n\
    \        [](const ParameterInterval& first, const ParameterInterval& second) {\n\
    \            if (first.begin != second.begin) return first.begin < second.begin;\n\
    \            return first.end < second.end;\n        }\n    );\n    std::vector<ParameterInterval>\
    \ result;\n    for (const ParameterInterval& interval : intervals) {\n       \
    \ if (\n            result.empty() ||\n            interval.begin > result.back().end\
    \ + eps * std::max({\n                1.0L,\n                std::fabs(interval.begin),\n\
    \                std::fabs(result.back().end)\n            })\n        ) {\n \
    \           result.push_back(interval);\n        } else if (result.back().end\
    \ < interval.end) {\n            result.back().end = interval.end;\n        }\n\
    \    }\n    return result;\n}\n\ntemplate <Coordinate T>\nstd::vector<ParameterInterval>\
    \ clip_line(\n    const Point<long double>& origin,\n    const Point<long double>&\
    \ direction,\n    const Polygon<T>& polygon,\n    long double eps\n) {\n    assert(polygon.vertices.size()\
    \ >= 3);\n    assert(direction != Point<long double>());\n    std::vector<Event>\
    \ events;\n    std::vector<ParameterInterval> intervals;\n    events.reserve(polygon.vertices.size()\
    \ * 2);\n    intervals.reserve(polygon.vertices.size());\n\n    const Line<long\
    \ double> line{origin, origin + direction};\n    for (std::size_t index = 0; index\
    \ < polygon.vertices.size(); ++index) {\n        const Point<long double> first(polygon.vertices[index]);\n\
    \        const Point<long double> second(\n            polygon.vertices[(index\
    \ + 1) % polygon.vertices.size()]\n        );\n        assert(first != second);\n\
    \        const Segment<long double> edge{first, second};\n        const LinearIntersection\
    \ intersection =\n            linear_intersection(line, edge, eps);\n        if\
    \ (intersection.kind == LinearIntersectionKind::Empty) continue;\n        if (intersection.kind\
    \ == LinearIntersectionKind::Segment) {\n            intervals.push_back(ParameterInterval{\n\
    \                parameter_on_line(origin, direction, intersection.first),\n \
    \               parameter_on_line(origin, direction, intersection.second)\n  \
    \          });\n            continue;\n        }\n        assert(intersection.kind\
    \ == LinearIntersectionKind::Point);\n        const Point<long double> point =\
    \ intersection.first;\n        const Point<long double> edge_direction = second\
    \ - first;\n        const long double edge_parameter =\n            dot(point\
    \ - first, edge_direction) /\n            dot(edge_direction, edge_direction);\n\
    \        bool toggle = false;\n        if (edge_parameter <= eps) {\n        \
    \    toggle = orientation(line.a, line.b, second, eps) > 0;\n        } else if\
    \ (edge_parameter >= 1.0L - eps) {\n            toggle = orientation(line.a, line.b,\
    \ first, eps) > 0;\n        } else {\n            toggle = true;\n        }\n\
    \        events.push_back(Event{\n            parameter_on_line(origin, direction,\
    \ point),\n            toggle\n        });\n    }\n\n    const std::vector<Event>\
    \ grouped = grouped_events(std::move(events), eps);\n    if (polygon.filled) {\n\
    \        bool inside = false;\n        for (std::size_t index = 0; index < grouped.size();\
    \ ++index) {\n            if (index > 0 && inside) {\n                intervals.push_back(ParameterInterval{\n\
    \                    grouped[index - 1].parameter,\n                    grouped[index].parameter\n\
    \                });\n            }\n            intervals.push_back(ParameterInterval{\n\
    \                grouped[index].parameter,\n                grouped[index].parameter\n\
    \            });\n            inside = inside != grouped[index].toggle;\n    \
    \    }\n    } else {\n        for (const Event& event : grouped) {\n         \
    \   intervals.push_back(ParameterInterval{\n                event.parameter,\n\
    \                event.parameter\n            });\n        }\n    }\n    return\
    \ merge_intervals(std::move(intervals), eps);\n}\n\ninline std::vector<ParameterInterval>\
    \ restrict_domain(\n    const std::vector<ParameterInterval>& intervals,\n   \
    \ long double lower,\n    long double upper,\n    long double eps\n) {\n    std::vector<ParameterInterval>\
    \ result;\n    result.reserve(intervals.size());\n    for (const ParameterInterval&\
    \ interval : intervals) {\n        long double begin = std::max(interval.begin,\
    \ lower);\n        long double end = std::min(interval.end, upper);\n        if\
    \ (\n            end < begin &&\n            !close_parameter(begin, end, eps)\n\
    \        ) {\n            continue;\n        }\n        if (end < begin) {\n \
    \           const long double middle = (begin + end) / 2.0L;\n            begin\
    \ = middle;\n            end = middle;\n        }\n        result.push_back(ParameterInterval{begin,\
    \ end});\n    }\n    return merge_intervals(std::move(result), eps);\n}\n\ninline\
    \ std::vector<Event> grouped_circle_events(\n    std::vector<Event> events,\n\
    \    long double eps\n) {\n    std::vector<Event> result = grouped_events(std::move(events),\
    \ eps);\n    const long double full = 2.0L * std::numbers::pi_v<long double>;\n\
    \    if (\n        result.size() >= 2 &&\n        close_parameter(result.front().parameter\
    \ + full,\n                        result.back().parameter, eps)\n    ) {\n  \
    \      result.front().parameter = 0.0L;\n        result.front().toggle =\n   \
    \         result.front().toggle != result.back().toggle;\n        result.pop_back();\n\
    \    }\n    return result;\n}\n\ntemplate <Coordinate C, Coordinate T>\nstd::vector<AngularCoverage>\
    \ clip_circle(\n    const Circle<C>& circle,\n    const Polygon<T>& polygon,\n\
    \    long double eps\n) {\n    assert(circle.radius >= 0);\n    assert(polygon.vertices.size()\
    \ >= 3);\n    if (circle.radius == 0) {\n        return contains(polygon, circle.center,\
    \ eps)\n            ? std::vector<AngularCoverage>{AngularCoverage{\n        \
    \          AngularCoverageKind::Point,\n                  0.0L,\n            \
    \      0.0L\n              }}\n            : std::vector<AngularCoverage>();\n\
    \    }\n\n    std::vector<Event> events;\n    events.reserve(polygon.vertices.size()\
    \ * 2);\n    for (std::size_t index = 0; index < polygon.vertices.size(); ++index)\
    \ {\n        const Point<long double> first(polygon.vertices[index]);\n      \
    \  const Point<long double> second(\n            polygon.vertices[(index + 1)\
    \ % polygon.vertices.size()]\n        );\n        assert(first != second);\n \
    \       const Point<long double> direction = second - first;\n        const Segment<long\
    \ double> edge{first, second};\n        const CircleLinearIntersection intersection\
    \ =\n            circle_boundary_intersection(circle, edge, eps);\n        for\
    \ (\n            int contact_index = 0;\n            contact_index < intersection.contact_count;\n\
    \            ++contact_index\n        ) {\n            const CircleLinearContact&\
    \ contact =\n                intersection.contacts[contact_index];\n         \
    \   const Point<long double> radial =\n                contact.point - Point<long\
    \ double>(circle.center);\n            bool toggle = false;\n            if (contact.linear_parameter\
    \ <= eps) {\n                toggle = predicate_detail::dot_sign<false>(\n   \
    \                 radial.x,\n                    radial.y,\n                 \
    \   direction.x,\n                    direction.y,\n                    eps\n\
    \                ) < 0;\n            } else if (contact.linear_parameter >= 1.0L\
    \ - eps) {\n                toggle = predicate_detail::dot_sign<false>(\n    \
    \                radial.x,\n                    radial.y,\n                  \
    \  -direction.x,\n                    -direction.y,\n                    eps\n\
    \                ) < 0;\n            } else {\n                toggle = predicate_detail::dot_sign<false>(\n\
    \                    radial.x,\n                    radial.y,\n              \
    \      direction.x,\n                    direction.y,\n                    eps\n\
    \                ) != 0;\n            }\n            events.push_back(Event{contact.circle_argument,\
    \ toggle});\n        }\n    }\n\n    const std::vector<Event> grouped =\n    \
    \    grouped_circle_events(std::move(events), eps);\n    const long double full\
    \ = 2.0L * std::numbers::pi_v<long double>;\n    if (grouped.empty()) {\n    \
    \    return contains(polygon, circle_point_at(circle, 0.0L), eps)\n          \
    \  ? std::vector<AngularCoverage>{AngularCoverage{\n                  AngularCoverageKind::Full,\n\
    \                  0.0L,\n                  full\n              }}\n         \
    \   : std::vector<AngularCoverage>();\n    }\n\n    std::vector<bool> inside_gap(grouped.size(),\
    \ false);\n    if (polygon.filled) {\n        const long double wrap_middle =\
    \ normalize_circle_argument(\n            (grouped.back().parameter + grouped.front().parameter\
    \ + full) /\n            2.0L\n        );\n        bool inside = point_in_polygon(\n\
    \            polygon,\n            circle_point_at(circle, wrap_middle),\n   \
    \         eps\n        ) != PointInPolygon::Outside;\n        for (std::size_t\
    \ index = 0; index < grouped.size(); ++index) {\n            inside = inside !=\
    \ grouped[index].toggle;\n            inside_gap[index] = inside;\n        }\n\
    \    }\n\n    if (\n        polygon.filled &&\n        std::all_of(\n        \
    \    inside_gap.begin(),\n            inside_gap.end(),\n            [](bool inside)\
    \ { return inside; }\n        )\n    ) {\n        return {AngularCoverage{AngularCoverageKind::Full,\
    \ 0.0L, full}};\n    }\n\n    std::vector<AngularCoverage> result;\n    for (std::size_t\
    \ index = 0; index < grouped.size(); ++index) {\n        const std::size_t previous\
    \ =\n            (index + grouped.size() - 1) % grouped.size();\n        if (!inside_gap[previous]\
    \ && !inside_gap[index]) {\n            result.push_back(AngularCoverage{\n  \
    \              AngularCoverageKind::Point,\n                grouped[index].parameter,\n\
    \                grouped[index].parameter\n            });\n        }\n      \
    \  if (!inside_gap[previous] && inside_gap[index]) {\n            std::size_t\
    \ finish = index;\n            while (inside_gap[finish]) {\n                finish\
    \ = (finish + 1) % grouped.size();\n            }\n            long double end\
    \ = grouped[finish].parameter;\n            if (end <= grouped[index].parameter)\
    \ end += full;\n            result.push_back(AngularCoverage{\n              \
    \  AngularCoverageKind::Arc,\n                grouped[index].parameter,\n    \
    \            end\n            });\n        }\n    }\n    std::sort(\n        result.begin(),\n\
    \        result.end(),\n        [](const AngularCoverage& first, const AngularCoverage&\
    \ second) {\n            return first.begin < second.begin;\n        }\n    );\n\
    \    return result;\n}\n\n}  // namespace polygon_clip_detail\n\ntemplate <Coordinate\
    \ L, Coordinate T>\nstd::vector<ParameterInterval> clip(\n    const Line<L>& line,\n\
    \    const Polygon<T>& polygon,\n    long double eps = 1e-12L\n) {\n    assert(line.a\
    \ != line.b);\n    assert(eps >= 0.0L);\n    const Point<long double> origin(line.a);\n\
    \    const Point<long double> direction =\n        Point<long double>(line.b)\
    \ - origin;\n    return polygon_clip_detail::clip_line(\n        origin,\n   \
    \     direction,\n        polygon,\n        eps\n    );\n}\n\ntemplate <Coordinate\
    \ R, Coordinate T>\nstd::vector<ParameterInterval> clip(\n    const Ray<R>& ray,\n\
    \    const Polygon<T>& polygon,\n    long double eps = 1e-12L\n) {\n    assert(ray.origin\
    \ != ray.through);\n    assert(eps >= 0.0L);\n    const Point<long double> origin(ray.origin);\n\
    \    const Point<long double> direction =\n        Point<long double>(ray.through)\
    \ - origin;\n    return polygon_clip_detail::restrict_domain(\n        polygon_clip_detail::clip_line(origin,\
    \ direction, polygon, eps),\n        0.0L,\n        std::numeric_limits<long double>::infinity(),\n\
    \        eps\n    );\n}\n\ntemplate <Coordinate S, Coordinate T>\nstd::vector<ParameterInterval>\
    \ clip(\n    const Segment<S>& segment,\n    const Polygon<T>& polygon,\n    long\
    \ double eps = 1e-12L\n) {\n    assert(eps >= 0.0L);\n    if (segment.a == segment.b)\
    \ {\n        return contains(polygon, segment.a, eps)\n            ? std::vector<ParameterInterval>{ParameterInterval{0.0L,\
    \ 0.0L}}\n            : std::vector<ParameterInterval>();\n    }\n    const Point<long\
    \ double> origin(segment.a);\n    const Point<long double> direction =\n     \
    \   Point<long double>(segment.b) - origin;\n    return polygon_clip_detail::restrict_domain(\n\
    \        polygon_clip_detail::clip_line(origin, direction, polygon, eps),\n  \
    \      0.0L,\n        1.0L,\n        eps\n    );\n}\n\ntemplate <Coordinate C,\
    \ Coordinate T>\nstd::vector<AngularCoverage> clip(\n    const Circle<C>& circle,\n\
    \    const Polygon<T>& polygon,\n    long double eps = 1e-12L\n) {\n    assert(eps\
    \ >= 0.0L);\n    return polygon_clip_detail::clip_circle(circle, polygon, eps);\n\
    }\n\ntemplate <Coordinate T>\nbool intersects(\n    const Ray<T>& ray,\n    const\
    \ std::vector<Point<T>>& polygon,\n    long double eps = 1e-12L\n) {\n    assert(polygon.size()\
    \ >= 3);\n    if (point_in_polygon(polygon, ray.origin, eps) != PointInPolygon::Outside)\
    \ {\n        return true;\n    }\n    Polygon<T> region{polygon};\n    return\
    \ !clip(ray, region, eps).empty();\n}\n\ntemplate <Coordinate T>\nbool intersects(\n\
    \    const std::vector<Point<T>>& polygon,\n    const Ray<T>& ray,\n    long double\
    \ eps = 1e-12L\n) {\n    return intersects(ray, polygon, eps);\n}\n\ntemplate\
    \ <Coordinate T>\nlong double distance(\n    const Ray<T>& ray,\n    const std::vector<Point<T>>&\
    \ polygon\n) {\n    assert(polygon.size() >= 3);\n    if (intersects(ray, polygon))\
    \ return 0;\n    long double result = std::numeric_limits<long double>::infinity();\n\
    \    std::size_t size = polygon.size();\n    for (std::size_t index = 0; index\
    \ < size; ++index) {\n        result = std::min(\n            result,\n      \
    \      distance(\n                ray,\n                Segment<T>{\n        \
    \            polygon[index],\n                    polygon[(index + 1) % size]\n\
    \                }\n            )\n        );\n    }\n    return result;\n}\n\n\
    template <Coordinate T>\nlong double distance(\n    const std::vector<Point<T>>&\
    \ polygon,\n    const Ray<T>& ray\n) {\n    return distance(ray, polygon);\n}\n\
    \ntemplate <Coordinate T>\nbool intersects(\n    const std::vector<Point<T>>&\
    \ first,\n    const std::vector<Point<T>>& second,\n    long double eps = 1e-12L\n\
    ) {\n    assert(first.size() >= 3);\n    assert(second.size() >= 3);\n    std::size_t\
    \ first_size = first.size();\n    std::size_t second_size = second.size();\n \
    \   for (\n        std::size_t first_index = 0;\n        first_index < first_size;\n\
    \        ++first_index\n    ) {\n        Segment<T> first_edge{\n            first[first_index],\n\
    \            first[(first_index + 1) % first_size]\n        };\n        for (\n\
    \            std::size_t second_index = 0;\n            second_index < second_size;\n\
    \            ++second_index\n        ) {\n            Segment<T> second_edge{\n\
    \                second[second_index],\n                second[(second_index +\
    \ 1) % second_size]\n            };\n            if (intersects(first_edge, second_edge,\
    \ eps)) return true;\n        }\n    }\n    return\n        point_in_polygon(first,\
    \ second.front(), eps) !=\n            PointInPolygon::Outside ||\n        point_in_polygon(second,\
    \ first.front(), eps) !=\n            PointInPolygon::Outside;\n}\n\ntemplate\
    \ <Coordinate T>\nlong double distance(\n    const std::vector<Point<T>>& first,\n\
    \    const std::vector<Point<T>>& second\n) {\n    assert(first.size() >= 3);\n\
    \    assert(second.size() >= 3);\n    if (intersects(first, second)) return 0;\n\
    \n    long double result = std::numeric_limits<long double>::infinity();\n   \
    \ std::size_t first_size = first.size();\n    std::size_t second_size = second.size();\n\
    \    for (\n        std::size_t first_index = 0;\n        first_index < first_size;\n\
    \        ++first_index\n    ) {\n        Segment<T> first_edge{\n            first[first_index],\n\
    \            first[(first_index + 1) % first_size]\n        };\n        for (\n\
    \            std::size_t second_index = 0;\n            second_index < second_size;\n\
    \            ++second_index\n        ) {\n            Segment<T> second_edge{\n\
    \                second[second_index],\n                second[(second_index +\
    \ 1) % second_size]\n            };\n            result = std::min(result, distance(first_edge,\
    \ second_edge));\n        }\n    }\n    return result;\n}\n\ntemplate <Coordinate\
    \ T>\nwide_type<T> polygon_area2(const Polygon<T>& polygon) {\n    return polygon_area2(polygon.vertices);\n\
    }\n\ntemplate <Coordinate T>\nlong double polygon_area(const Polygon<T>& polygon)\
    \ {\n    return polygon_area(polygon.vertices);\n}\n\ntemplate <Coordinate T>\n\
    std::optional<Point<long double>> polygon_centroid(\n    const Polygon<T>& polygon,\n\
    \    long double eps = 1e-12L\n) {\n    return polygon_centroid(polygon.vertices,\
    \ eps);\n}\n\ntemplate <Coordinate T>\nstd::optional<Point<long double>> centroid(\n\
    \    const Polygon<T>& polygon,\n    long double eps = 1e-12L\n) {\n    return\
    \ polygon_centroid(polygon.vertices, eps);\n}\n\nnamespace polygon_detail {\n\n\
    template <Coordinate T>\nSegment<long double> edge(const Polygon<T>& polygon,\
    \ std::size_t index) {\n    return Segment<long double>{\n        Point<long double>(polygon.vertices[index]),\n\
    \        Point<long double>(\n            polygon.vertices[(index + 1) % polygon.vertices.size()]\n\
    \        )\n    };\n}\n\ntemplate <Coordinate T>\nClosestPoints closest_boundary_point(\n\
    \    const Polygon<T>& polygon,\n    const Point<long double>& point\n) {\n  \
    \  assert(polygon.vertices.size() >= 3);\n    ClosestPoints result = closest_points(edge(polygon,\
    \ 0), point);\n    for (std::size_t index = 1; index < polygon.vertices.size();\
    \ ++index) {\n        closest_points_detail::consider(\n            result,\n\
    \            closest_points(edge(polygon, index), point)\n        );\n    }\n\
    \    return result;\n}\n\ntemplate <Coordinate T, class Object>\nClosestPoints\
    \ closest_boundary_object(\n    const Polygon<T>& polygon,\n    const Object&\
    \ object\n) {\n    assert(polygon.vertices.size() >= 3);\n    ClosestPoints result\
    \ = closest_points(edge(polygon, 0), object);\n    for (std::size_t index = 1;\
    \ index < polygon.vertices.size(); ++index) {\n        closest_points_detail::consider(\n\
    \            result,\n            closest_points(edge(polygon, index), object)\n\
    \        );\n    }\n    return result;\n}\n\ntemplate <Coordinate A, Coordinate\
    \ B>\nClosestPoints closest_boundaries(\n    const Polygon<A>& first,\n    const\
    \ Polygon<B>& second\n) {\n    assert(first.vertices.size() >= 3);\n    assert(second.vertices.size()\
    \ >= 3);\n    ClosestPoints result = closest_points(edge(first, 0), edge(second,\
    \ 0));\n    for (\n        std::size_t first_index = 0;\n        first_index <\
    \ first.vertices.size();\n        ++first_index\n    ) {\n        for (\n    \
    \        std::size_t second_index = 0;\n            second_index < second.vertices.size();\n\
    \            ++second_index\n        ) {\n            closest_points_detail::consider(\n\
    \                result,\n                closest_points(\n                  \
    \  edge(first, first_index),\n                    edge(second, second_index)\n\
    \                )\n            );\n        }\n    }\n    return result;\n}\n\n\
    }  // namespace polygon_detail\n\ntemplate <Coordinate T, Coordinate P>\nClosestPoints\
    \ closest_points(\n    const Polygon<T>& polygon,\n    const Point<P>& point,\n\
    \    long double eps = 1e-12L\n) {\n    assert(polygon.vertices.size() >= 3);\n\
    \    const Point<long double> converted(point);\n    if (polygon.filled && contains(polygon,\
    \ point, eps)) {\n        return ClosestPoints{converted, converted};\n    }\n\
    \    return polygon_detail::closest_boundary_point(polygon, converted);\n}\n\n\
    template <Coordinate P, Coordinate T>\nClosestPoints closest_points(\n    const\
    \ Point<P>& point,\n    const Polygon<T>& polygon,\n    long double eps = 1e-12L\n\
    ) {\n    return closest_points_detail::reversed(\n        closest_points(polygon,\
    \ point, eps)\n    );\n}\n\ntemplate <Coordinate T, Coordinate S>\nClosestPoints\
    \ closest_points(\n    const Polygon<T>& polygon,\n    const Segment<S>& segment,\n\
    \    long double eps = 1e-12L\n) {\n    assert(polygon.vertices.size() >= 3);\n\
    \    const Segment<long double> converted{\n        Point<long double>(segment.a),\n\
    \        Point<long double>(segment.b)\n    };\n    if (polygon.filled) {\n  \
    \      if (contains(polygon, segment.a, eps)) {\n            const Point<long\
    \ double> point(segment.a);\n            return ClosestPoints{point, point};\n\
    \        }\n        if (contains(polygon, segment.b, eps)) {\n            const\
    \ Point<long double> point(segment.b);\n            return ClosestPoints{point,\
    \ point};\n        }\n    }\n    return polygon_detail::closest_boundary_object(polygon,\
    \ converted);\n}\n\ntemplate <Coordinate S, Coordinate T>\nClosestPoints closest_points(\n\
    \    const Segment<S>& segment,\n    const Polygon<T>& polygon,\n    long double\
    \ eps = 1e-12L\n) {\n    return closest_points_detail::reversed(\n        closest_points(polygon,\
    \ segment, eps)\n    );\n}\n\ntemplate <Coordinate T, Coordinate R>\nClosestPoints\
    \ closest_points(\n    const Polygon<T>& polygon,\n    const Ray<R>& ray,\n  \
    \  long double eps = 1e-12L\n) {\n    assert(polygon.vertices.size() >= 3);\n\
    \    const Ray<long double> converted{\n        Point<long double>(ray.origin),\n\
    \        Point<long double>(ray.through)\n    };\n    if (polygon.filled && contains(polygon,\
    \ ray.origin, eps)) {\n        const Point<long double> point(ray.origin);\n \
    \       return ClosestPoints{point, point};\n    }\n    return polygon_detail::closest_boundary_object(polygon,\
    \ converted);\n}\n\ntemplate <Coordinate R, Coordinate T>\nClosestPoints closest_points(\n\
    \    const Ray<R>& ray,\n    const Polygon<T>& polygon,\n    long double eps =\
    \ 1e-12L\n) {\n    return closest_points_detail::reversed(\n        closest_points(polygon,\
    \ ray, eps)\n    );\n}\n\ntemplate <Coordinate A, Coordinate B>\nClosestPoints\
    \ closest_points(\n    const Polygon<A>& first,\n    const Polygon<B>& second,\n\
    \    long double eps = 1e-12L\n) {\n    assert(first.vertices.size() >= 3);\n\
    \    assert(second.vertices.size() >= 3);\n    ClosestPoints result = polygon_detail::closest_boundaries(first,\
    \ second);\n    if (geometry::distance(result.first, result.second) <= eps) return\
    \ result;\n\n    if (first.filled) {\n        for (const Point<B>& vertex : second.vertices)\
    \ {\n            if (contains(first, vertex, eps)) {\n                const Point<long\
    \ double> point(vertex);\n                return ClosestPoints{point, point};\n\
    \            }\n        }\n    }\n    if (second.filled) {\n        for (const\
    \ Point<A>& vertex : first.vertices) {\n            if (contains(second, vertex,\
    \ eps)) {\n                const Point<long double> point(vertex);\n         \
    \       return ClosestPoints{point, point};\n            }\n        }\n    }\n\
    \    return result;\n}\n\ntemplate <Coordinate C, Coordinate T>\nClosestPoints\
    \ closest_points(\n    const Circle<C>& circle,\n    const Polygon<T>& polygon,\n\
    \    long double eps = 1e-12L\n) {\n    assert(polygon.vertices.size() >= 3);\n\
    \    ClosestPoints result = closest_points(\n        circle,\n        polygon_detail::edge(polygon,\
    \ 0),\n        eps\n    );\n    for (std::size_t index = 1; index < polygon.vertices.size();\
    \ ++index) {\n        closest_points_detail::consider(\n            result,\n\
    \            closest_points(circle, polygon_detail::edge(polygon, index), eps)\n\
    \        );\n    }\n    if (geometry::distance(result.first, result.second) <=\
    \ eps) return result;\n\n    if (polygon.filled) {\n        Point<long double>\
    \ member(circle.center);\n        if (!circle.filled) {\n            member =\
    \ circle_detail::point_toward(circle, member);\n        }\n        if (contains(polygon,\
    \ member, eps)) {\n            return ClosestPoints{member, member};\n       \
    \ }\n    }\n    return result;\n}\n\ntemplate <Coordinate T, Coordinate C>\nClosestPoints\
    \ closest_points(\n    const Polygon<T>& polygon,\n    const Circle<C>& circle,\n\
    \    long double eps = 1e-12L\n) {\n    return closest_points_detail::reversed(\n\
    \        closest_points(circle, polygon, eps)\n    );\n}\n\ntemplate <Coordinate\
    \ T, Coordinate P>\nbool intersects(\n    const Polygon<T>& polygon,\n    const\
    \ Point<P>& point,\n    long double eps = 1e-12L\n) {\n    return contains(polygon,\
    \ point, eps);\n}\n\ntemplate <Coordinate P, Coordinate T>\nbool intersects(\n\
    \    const Point<P>& point,\n    const Polygon<T>& polygon,\n    long double eps\
    \ = 1e-12L\n) {\n    return intersects(polygon, point, eps);\n}\n\ntemplate <Coordinate\
    \ T, Coordinate S>\nbool intersects(\n    const Polygon<T>& polygon,\n    const\
    \ Segment<S>& segment,\n    long double eps = 1e-12L\n) {\n    const ClosestPoints\
    \ result = closest_points(polygon, segment, eps);\n    return geometry::distance(result.first,\
    \ result.second) <= eps;\n}\n\ntemplate <Coordinate S, Coordinate T>\nbool intersects(\n\
    \    const Segment<S>& segment,\n    const Polygon<T>& polygon,\n    long double\
    \ eps = 1e-12L\n) {\n    return intersects(polygon, segment, eps);\n}\n\ntemplate\
    \ <Coordinate T, Coordinate R>\nbool intersects(\n    const Polygon<T>& polygon,\n\
    \    const Ray<R>& ray,\n    long double eps = 1e-12L\n) {\n    const ClosestPoints\
    \ result = closest_points(polygon, ray, eps);\n    return geometry::distance(result.first,\
    \ result.second) <= eps;\n}\n\ntemplate <Coordinate R, Coordinate T>\nbool intersects(\n\
    \    const Ray<R>& ray,\n    const Polygon<T>& polygon,\n    long double eps =\
    \ 1e-12L\n) {\n    return intersects(polygon, ray, eps);\n}\n\ntemplate <Coordinate\
    \ A, Coordinate B>\nbool intersects(\n    const Polygon<A>& first,\n    const\
    \ Polygon<B>& second,\n    long double eps = 1e-12L\n) {\n    const ClosestPoints\
    \ result = closest_points(first, second, eps);\n    return geometry::distance(result.first,\
    \ result.second) <= eps;\n}\n\ntemplate <Coordinate C, Coordinate T>\nbool intersects(\n\
    \    const Circle<C>& circle,\n    const Polygon<T>& polygon,\n    long double\
    \ eps = 1e-12L\n) {\n    const ClosestPoints result = closest_points(circle, polygon,\
    \ eps);\n    return geometry::distance(result.first, result.second) <= eps;\n\
    }\n\ntemplate <Coordinate T, Coordinate C>\nbool intersects(\n    const Polygon<T>&\
    \ polygon,\n    const Circle<C>& circle,\n    long double eps = 1e-12L\n) {\n\
    \    return intersects(circle, polygon, eps);\n}\n\ntemplate <Coordinate A, Coordinate\
    \ B>\nlong double distance(\n    const Polygon<A>& first,\n    const Polygon<B>&\
    \ second\n) {\n    const ClosestPoints result = closest_points(first, second);\n\
    \    return geometry::distance(result.first, result.second);\n}\n\ntemplate <Coordinate\
    \ C, Coordinate T>\nlong double distance(\n    const Circle<C>& circle,\n    const\
    \ Polygon<T>& polygon\n) {\n    const ClosestPoints result = closest_points(circle,\
    \ polygon);\n    return geometry::distance(result.first, result.second);\n}\n\n\
    template <Coordinate T, Coordinate C>\nlong double distance(\n    const Polygon<T>&\
    \ polygon,\n    const Circle<C>& circle\n) {\n    return distance(circle, polygon);\n\
    }\n\ntemplate <Coordinate C, Coordinate T>\nlong double circle_polygon_intersection_area(\n\
    \    const Circle<C>& circle,\n    const Polygon<T>& polygon,\n    long double\
    \ eps = 1e-12L\n) {\n    return circle_polygon_intersection_area(circle, polygon.vertices,\
    \ eps);\n}\n\ntemplate <Coordinate T, Coordinate P>\nlong double distance(\n \
    \   const Polygon<T>& polygon,\n    const Point<P>& point\n) {\n    const ClosestPoints\
    \ result = closest_points(polygon, point);\n    return geometry::distance(result.first,\
    \ result.second);\n}\n\ntemplate <Coordinate P, Coordinate T>\nlong double distance(\n\
    \    const Point<P>& point,\n    const Polygon<T>& polygon\n) {\n    return distance(polygon,\
    \ point);\n}\n\ntemplate <Coordinate T, Coordinate S>\nlong double distance(\n\
    \    const Polygon<T>& polygon,\n    const Segment<S>& segment\n) {\n    const\
    \ ClosestPoints result = closest_points(polygon, segment);\n    return geometry::distance(result.first,\
    \ result.second);\n}\n\ntemplate <Coordinate S, Coordinate T>\nlong double distance(\n\
    \    const Segment<S>& segment,\n    const Polygon<T>& polygon\n) {\n    return\
    \ distance(polygon, segment);\n}\n\ntemplate <Coordinate T, Coordinate R>\nlong\
    \ double distance(\n    const Polygon<T>& polygon,\n    const Ray<R>& ray\n) {\n\
    \    const ClosestPoints result = closest_points(polygon, ray);\n    return geometry::distance(result.first,\
    \ result.second);\n}\n\ntemplate <Coordinate R, Coordinate T>\nlong double distance(\n\
    \    const Ray<R>& ray,\n    const Polygon<T>& polygon\n) {\n    return distance(polygon,\
    \ ray);\n}\n\ntemplate <PointRecord P>\nrequires (!std::same_as<P, Point<typename\
    \ P::coordinate_type>>)\nstd::optional<Point<long double>> centroid(\n    const\
    \ std::vector<P>& polygon,\n    long double eps = 1e-12L\n) {\n    return polygon_centroid(polygon,\
    \ eps);\n}\n\ntemplate <PointRecord P>\nrequires (!std::same_as<P, Point<typename\
    \ P::coordinate_type>>)\nstd::optional<Point<long double>> polygon_center_of_gravity(\n\
    \    const std::vector<P>& polygon,\n    long double eps = 1e-12L\n) {\n    return\
    \ polygon_centroid(polygon, eps);\n}\n\n}  // namespace geometry\n}  // namespace\
    \ m1une\n\n\n#line 21 \"geometry/convex_decomposition.hpp\"\n\nnamespace m1une\
    \ {\nnamespace geometry {\n\nnamespace convex_decomposition_detail {\n\nusing\
    \ Index = std::size_t;\nusing IndexPolygon = std::vector<Index>;\n\nenum class\
    \ ExactPredicateWidth { Int128, Int256, Int512 };\n\ntemplate <std::integral T>\n\
    std::size_t coordinate_magnitude_bits(\n    const std::vector<Point<T>>& polygon\n\
    ) {\n    using Unsigned = std::make_unsigned_t<T>;\n    std::size_t result = 0;\n\
    \    auto update = [&](T coordinate) {\n        Unsigned magnitude = static_cast<Unsigned>(coordinate);\n\
    \        if constexpr (std::signed_integral<T>) {\n            if (coordinate\
    \ < 0) magnitude = Unsigned(0) - magnitude;\n        }\n        std::size_t bits\
    \ = 0;\n        while (magnitude != 0) {\n            ++bits;\n            magnitude\
    \ >>= 1;\n        }\n        result = std::max(result, bits);\n    };\n    for\
    \ (const Point<T>& point : polygon) {\n        update(point.x);\n        update(point.y);\n\
    \    }\n    return result;\n}\n\ntemplate <std::integral T>\nExactPredicateWidth\
    \ select_exact_predicate_width(\n    const std::vector<Point<T>>& polygon\n) {\n\
    \    static_assert(sizeof(T) <= sizeof(std::uint64_t));\n    const std::size_t\
    \ coordinate_bits =\n        coordinate_magnitude_bits(polygon);\n    // Cross-multiplied\
    \ ray parameters and projective visibility\n    // determinants have magnitude\
    \ below 2^(4 * coordinate_bits + 6).\n    const std::size_t required_bits = 4\
    \ * coordinate_bits + 7;\n    if (required_bits <= 128) return ExactPredicateWidth::Int128;\n\
    \    if (required_bits <= 256) return ExactPredicateWidth::Int256;\n    assert(required_bits\
    \ <= 512);\n    return ExactPredicateWidth::Int512;\n}\n\ntemplate <typename Number,\
    \ Coordinate T>\nNumber predicate_number(T value) {\n    return static_cast<Number>(value);\n\
    }\n\ntemplate <Coordinate T, typename Number>\nint predicate_sign(const Number&\
    \ value, long double eps) {\n    if constexpr (ExactCoordinate<T>) {\n       \
    \ return (value > 0) - (value < 0);\n    } else {\n        return (value > eps)\
    \ - (value < -eps);\n    }\n}\n\ntemplate <Coordinate T>\nstd::optional<std::vector<Point<T>>>\
    \ prepare_polygon(\n    std::vector<Point<T>> polygon,\n    long double eps\n\
    ) {\n    polygon =\n        polygon_detail::clean_polygon_vertices(std::move(polygon),\
    \ eps);\n    if (polygon.size() < 3) return std::nullopt;\n    const int area_sign\
    \ = sign<T>(polygon_area2(polygon), eps);\n    if (area_sign == 0 || !is_simple_polygon(polygon,\
    \ eps)) {\n        return std::nullopt;\n    }\n    if (area_sign < 0) std::reverse(polygon.begin(),\
    \ polygon.end());\n    return polygon;\n}\n\ntemplate <Coordinate T>\nbool is_weakly_convex(\n\
    \    const std::vector<Point<T>>& polygon,\n    long double eps\n) {\n    if (polygon.size()\
    \ < 3) return false;\n    for (Index index = 0; index < polygon.size(); ++index)\
    \ {\n        if (\n            orientation(\n                polygon[index],\n\
    \                polygon[(index + 1) % polygon.size()],\n                polygon[(index\
    \ + 2) % polygon.size()],\n                eps\n            ) < 0\n        ) {\n\
    \            return false;\n        }\n    }\n    return true;\n}\n\ntemplate\
    \ <Coordinate T>\nstd::optional<std::vector<IndexPolygon>> triangulate_indices(\n\
    \    const std::vector<Point<T>>& polygon,\n    long double eps\n) {\n    const\
    \ Index size = polygon.size();\n    std::vector<Index> previous(size), next(size);\n\
    \    std::vector<bool> active(size, true);\n    for (Index index = 0; index <\
    \ size; ++index) {\n        previous[index] = (index + size - 1) % size;\n   \
    \     next[index] = (index + 1) % size;\n    }\n\n    auto is_ear = [&](Index\
    \ index) {\n        if (!active[index]) return false;\n        const Index first\
    \ = previous[index];\n        const Index third = next[index];\n        if (\n\
    \            orientation(\n                polygon[first], polygon[index], polygon[third],\
    \ eps\n            ) <= 0\n        ) {\n            return false;\n        }\n\
    \        for (Index other = 0; other < size; ++other) {\n            if (\n  \
    \              !active[other] || other == first || other == index ||\n       \
    \         other == third\n            ) {\n                continue;\n       \
    \     }\n            if (\n                polygon_detail::in_ccw_triangle(\n\
    \                    polygon[other],\n                    polygon[first],\n  \
    \                  polygon[index],\n                    polygon[third],\n    \
    \                eps\n                )\n            ) {\n                return\
    \ false;\n            }\n        }\n        return true;\n    };\n\n    std::deque<Index>\
    \ ears;\n    for (Index index = 0; index < size; ++index) {\n        if (is_ear(index))\
    \ ears.push_back(index);\n    }\n\n    std::vector<IndexPolygon> triangles;\n\
    \    triangles.reserve(size - 2);\n    Index remaining = size;\n    while (remaining\
    \ > 3) {\n        while (!ears.empty() && !is_ear(ears.front())) {\n         \
    \   ears.pop_front();\n        }\n        if (ears.empty()) return std::nullopt;\n\
    \n        const Index ear = ears.front();\n        ears.pop_front();\n       \
    \ const Index first = previous[ear];\n        const Index third = next[ear];\n\
    \        triangles.push_back(IndexPolygon{first, ear, third});\n\n        active[ear]\
    \ = false;\n        next[first] = third;\n        previous[third] = first;\n \
    \       --remaining;\n        if (is_ear(first)) ears.push_back(first);\n    \
    \    if (is_ear(third)) ears.push_back(third);\n    }\n\n    Index first = 0;\n\
    \    while (first < size && !active[first]) ++first;\n    if (first == size) return\
    \ std::nullopt;\n    const Index second = next[first];\n    const Index third\
    \ = next[second];\n    if (\n        third == first || next[third] != first ||\n\
    \        orientation(\n            polygon[first], polygon[second], polygon[third],\
    \ eps\n        ) <= 0\n    ) {\n        return std::nullopt;\n    }\n    triangles.push_back(IndexPolygon{first,\
    \ second, third});\n    return triangles;\n}\n\ninline Index find_root(std::vector<Index>&\
    \ parent, Index index) {\n    Index root = index;\n    while (parent[root] !=\
    \ root) root = parent[root];\n    while (parent[index] != index) {\n        const\
    \ Index next = parent[index];\n        parent[index] = root;\n        index =\
    \ next;\n    }\n    return root;\n}\n\ninline std::optional<IndexPolygon> merge_across_edge(\n\
    \    const IndexPolygon& first,\n    const IndexPolygon& second,\n    Index edge_first,\n\
    \    Index edge_second\n) {\n    for (Index first_position = 0;\n         first_position\
    \ < first.size();\n         ++first_position) {\n        const Index first_next\
    \ = (first_position + 1) % first.size();\n        const Index from = first[first_position];\n\
    \        const Index to = first[first_next];\n        if (\n            !(\n \
    \               (from == edge_first && to == edge_second) ||\n               \
    \ (from == edge_second && to == edge_first)\n            )\n        ) {\n    \
    \        continue;\n        }\n\n        for (Index second_position = 0;\n   \
    \          second_position < second.size();\n             ++second_position) {\n\
    \            const Index second_next =\n                (second_position + 1)\
    \ % second.size();\n            if (\n                second[second_position]\
    \ != to ||\n                second[second_next] != from\n            ) {\n   \
    \             continue;\n            }\n\n            IndexPolygon merged;\n \
    \           merged.reserve(first.size() + second.size() - 2);\n            for\
    \ (Index position = first_next;\n                 position != first_position;\n\
    \                 position = (position + 1) % first.size()) {\n              \
    \  merged.push_back(first[position]);\n            }\n            for (Index position\
    \ = second_next;\n                 position != second_position;\n            \
    \     position = (position + 1) % second.size()) {\n                merged.push_back(second[position]);\n\
    \            }\n            return merged;\n        }\n    }\n    return std::nullopt;\n\
    }\n\ntemplate <Coordinate T>\nbool is_weakly_convex(\n    const IndexPolygon&\
    \ polygon,\n    const std::vector<Point<T>>& points,\n    long double eps\n) {\n\
    \    for (Index index = 0; index < polygon.size(); ++index) {\n        if (\n\
    \            orientation(\n                points[polygon[index]],\n         \
    \       points[polygon[(index + 1) % polygon.size()]],\n                points[polygon[(index\
    \ + 2) % polygon.size()]],\n                eps\n            ) < 0\n        )\
    \ {\n            return false;\n        }\n    }\n    return true;\n}\n\ntemplate\
    \ <Coordinate T>\nstd::vector<Point<T>> materialize(\n    const IndexPolygon&\
    \ indices,\n    const std::vector<Point<T>>& points,\n    long double eps\n) {\n\
    \    std::vector<Point<T>> polygon;\n    polygon.reserve(indices.size());\n  \
    \  for (const Index index : indices) polygon.push_back(points[index]);\n    return\
    \ polygon_detail::clean_polygon_vertices(std::move(polygon), eps);\n}\n\nstruct\
    \ Diagonal {\n    Index first;\n    Index second;\n};\n\ntemplate <Coordinate\
    \ T>\nstd::optional<std::vector<Point<T>>> prepare_minimum_polygon(\n    std::vector<Point<T>>\
    \ polygon,\n    long double eps\n) {\n    if (polygon.size() >= 2 && polygon.front()\
    \ == polygon.back()) {\n        polygon.pop_back();\n    }\n    std::vector<Point<T>>\
    \ distinct;\n    distinct.reserve(polygon.size());\n    for (const Point<T>& point\
    \ : polygon) {\n        if (distinct.empty() || distinct.back() != point) {\n\
    \            distinct.push_back(point);\n        }\n    }\n    if (distinct.size()\
    \ >= 2 && distinct.front() == distinct.back()) {\n        distinct.pop_back();\n\
    \    }\n    if (distinct.size() < 3) return std::nullopt;\n\n    const int original_size\
    \ = static_cast<int>(distinct.size());\n    std::vector<int> previous(original_size),\
    \ next(original_size);\n    std::vector<bool> removed(original_size, false);\n\
    \    std::deque<int> candidates;\n    for (int index = 0; index < original_size;\
    \ ++index) {\n        previous[index] = (index + original_size - 1) % original_size;\n\
    \        next[index] = (index + 1) % original_size;\n        candidates.push_back(index);\n\
    \    }\n    int remaining = original_size;\n    while (!candidates.empty() &&\
    \ remaining >= 3) {\n        const int index = candidates.front();\n        candidates.pop_front();\n\
    \        if (removed[index]) continue;\n        const int before = previous[index];\n\
    \        const int after = next[index];\n        if (\n            orientation(\n\
    \                distinct[before], distinct[index], distinct[after], eps\n   \
    \         ) != 0 ||\n            sign<T>(\n                dot(\n            \
    \        distinct[index] - distinct[before],\n                    distinct[after]\
    \ - distinct[index]\n                ),\n                eps\n            ) <\
    \ 0\n        ) {\n            continue;\n        }\n        removed[index] = true;\n\
    \        next[before] = after;\n        previous[after] = before;\n        --remaining;\n\
    \        candidates.push_back(before);\n        candidates.push_back(after);\n\
    \    }\n    if (remaining < 3) return std::nullopt;\n\n    std::vector<Point<T>>\
    \ cleaned;\n    cleaned.reserve(static_cast<Index>(remaining));\n    int first\
    \ = 0;\n    while (removed[first]) ++first;\n    int index = first;\n    do {\n\
    \        cleaned.push_back(distinct[index]);\n        index = next[index];\n \
    \   } while (index != first);\n\n    const int area_sign = sign<T>(polygon_area2(cleaned),\
    \ eps);\n    if (area_sign == 0) return std::nullopt;\n    if (area_sign < 0)\
    \ std::reverse(cleaned.begin(), cleaned.end());\n    return cleaned;\n}\n\ntemplate\
    \ <Coordinate T, typename Number>\nclass BiasedPolygonReduction {\n   private:\n\
    \    struct Vector {\n        Number x;\n        Number y;\n    };\n\n    struct\
    \ Fraction {\n        Number numerator;\n        Number denominator;\n    };\n\
    \n    struct Chain {\n        int first_edge;\n        int edge_count;\n    };\n\
    \n   public:\n    struct Result {\n        std::vector<Point<T>> polygon;\n  \
    \      std::vector<Index> original_index;\n    };\n\n    BiasedPolygonReduction(\n\
    \        const std::vector<Point<T>>& polygon,\n        long double eps\n    )\n\
    \        : polygon_(polygon),\n          eps_(eps),\n          size_(static_cast<int>(polygon.size())),\n\
    \          marked_edge_(polygon.size(), false) {\n        for (int index = 0;\
    \ index < size_; ++index) {\n            if (\n                orientation(\n\
    \                    polygon_[(index + size_ - 1) % size_],\n                \
    \    polygon_[index],\n                    polygon_[(index + 1) % size_],\n  \
    \                  eps_\n                ) < 0\n            ) {\n            \
    \    reflex_vertices_.push_back(index);\n            }\n        }\n        build_chains();\n\
    \    }\n\n    Result run() {\n        for (const int reflex : reflex_vertices_)\
    \ {\n            marked_edge_[(reflex + size_ - 1) % size_] = true;\n        \
    \    marked_edge_[reflex] = true;\n        }\n\n        std::vector<std::vector<int>>\
    \ extension_endpoints(size_);\n        for (const int reflex : reflex_vertices_)\
    \ {\n            const Vector direction = vector_between(\n                reflex,\
    \ (reflex + 1) % size_\n            );\n            for (const int edge : ray_shoot(reflex,\
    \ direction)) {\n                marked_edge_[edge] = true;\n                extension_endpoints[reflex].push_back(edge);\n\
    \                extension_endpoints[reflex].push_back((edge + 1) % size_);\n\
    \            }\n        }\n\n        for (Index first = 0; first < reflex_vertices_.size();\
    \ ++first) {\n            for (Index second = first + 1;\n                 second\
    \ < reflex_vertices_.size();\n                 ++second) {\n                const\
    \ int first_vertex = reflex_vertices_[first];\n                const int second_vertex\
    \ = reflex_vertices_[second];\n                mark_ray(\n                   \
    \ first_vertex,\n                    vector_between(first_vertex, second_vertex)\n\
    \                );\n                mark_ray(\n                    second_vertex,\n\
    \                    vector_between(second_vertex, first_vertex)\n           \
    \     );\n            }\n        }\n        for (const int reflex : reflex_vertices_)\
    \ {\n            auto& endpoints = extension_endpoints[reflex];\n            std::sort(endpoints.begin(),\
    \ endpoints.end());\n            endpoints.erase(\n                std::unique(endpoints.begin(),\
    \ endpoints.end()),\n                endpoints.end()\n            );\n       \
    \     for (const int endpoint : endpoints) {\n                if (endpoint ==\
    \ reflex) continue;\n                mark_ray(\n                    reflex, vector_between(reflex,\
    \ endpoint)\n                );\n            }\n        }\n\n        Result result;\n\
    \        for (int index = 0; index < size_; ++index) {\n            if (\n   \
    \             marked_edge_[index] ||\n                marked_edge_[(index + size_\
    \ - 1) % size_]\n            ) {\n                result.polygon.push_back(polygon_[index]);\n\
    \                result.original_index.push_back(static_cast<Index>(index));\n\
    \            }\n        }\n        return result;\n    }\n\n   private:\n    const\
    \ std::vector<Point<T>>& polygon_;\n    long double eps_;\n    int size_;\n  \
    \  std::vector<int> reflex_vertices_;\n    std::vector<Chain> chains_;\n    std::vector<bool>\
    \ marked_edge_;\n\n    Vector vector_between(int first, int second) const {\n\
    \        return {\n            predicate_number<Number>(polygon_[first].x) -\n\
    \                predicate_number<Number>(polygon_[second].x),\n            predicate_number<Number>(polygon_[first].y)\
    \ -\n                predicate_number<Number>(polygon_[second].y)\n        };\n\
    \    }\n\n    Number vector_cross(const Vector& first, const Vector& second) const\
    \ {\n        return first.x * second.y - first.y * second.x;\n    }\n\n    Number\
    \ vector_dot(const Vector& first, const Vector& second) const {\n        return\
    \ first.x * second.x + first.y * second.y;\n    }\n\n    int vector_sign(const\
    \ Number& value) const {\n        return predicate_sign<T>(value, eps_);\n   \
    \ }\n\n    int quadrant(const Vector& direction) const {\n        const int x_sign\
    \ = vector_sign(direction.x);\n        const int y_sign = vector_sign(direction.y);\n\
    \        if (y_sign >= 0) return x_sign >= 0 ? 0 : 1;\n        return x_sign <\
    \ 0 ? 2 : 3;\n    }\n\n    void build_chains() {\n        // Within one quadrant,\
    \ monotonically turning edge directions span at\n        // most pi/2. This gives\
    \ the bitonic sidedness needed by ray shooting\n        // without evaluating\
    \ an angle.\n        int first_edge = 0;\n        Vector previous_direction =\
    \ vector_between(1, 0);\n        int current_quadrant = quadrant(previous_direction);\n\
    \        for (int edge = 1; edge < size_; ++edge) {\n            const Vector\
    \ direction = vector_between(\n                (edge + 1) % size_, edge\n    \
    \        );\n            const int direction_quadrant = quadrant(direction);\n\
    \            if (\n                vector_sign(vector_cross(previous_direction,\
    \ direction)) <\n                    0 ||\n                direction_quadrant\
    \ != current_quadrant\n            ) {\n                chains_.push_back(Chain{\n\
    \                    first_edge, edge - first_edge\n                });\n    \
    \            first_edge = edge;\n                current_quadrant = direction_quadrant;\n\
    \            }\n            previous_direction = direction;\n        }\n     \
    \   chains_.push_back(Chain{first_edge, size_ - first_edge});\n    }\n\n    int\
    \ side(\n        int origin,\n        const Vector& direction,\n        int vertex\n\
    \    ) const {\n        return vector_sign(\n            vector_cross(\n     \
    \           direction,\n                vector_between(vertex % size_, origin)\n\
    \            )\n        );\n    }\n\n    int edge_side(const Vector& direction,\
    \ int edge) const {\n        return vector_sign(\n            vector_cross(\n\
    \                direction,\n                vector_between((edge + 1) % size_,\
    \ edge)\n            )\n        );\n    }\n\n    void crossing_on_monotone_part(\n\
    \        const Chain& chain,\n        int origin,\n        const Vector& direction,\n\
    \        int first_position,\n        int last_position,\n        std::vector<int>&\
    \ candidates\n    ) const {\n        if (first_position >= last_position) return;\n\
    \        const int first_sign = side(\n            origin,\n            direction,\n\
    \            chain.first_edge + first_position\n        );\n        const int\
    \ last_sign = side(\n            origin,\n            direction,\n           \
    \ chain.first_edge + last_position\n        );\n        if (first_sign == 0) {\n\
    \            candidates.push_back(\n                chain.first_edge + first_position\n\
    \            );\n        }\n        if (last_sign == 0) {\n            candidates.push_back(\n\
    \                chain.first_edge + last_position - 1\n            );\n      \
    \  }\n        if (first_sign == 0 || last_sign == 0 || first_sign == last_sign)\
    \ {\n            return;\n        }\n        int low = first_position;\n     \
    \   int high = last_position;\n        while (high - low > 1) {\n            const\
    \ int middle = (low + high) / 2;\n            const int middle_sign = side(\n\
    \                origin,\n                direction,\n                chain.first_edge\
    \ + middle\n            );\n            if (middle_sign == 0 || middle_sign !=\
    \ first_sign) {\n                high = middle;\n            } else {\n      \
    \          low = middle;\n            }\n        }\n        candidates.push_back(chain.first_edge\
    \ + high - 1);\n    }\n\n    void chain_candidates(\n        const Chain& chain,\n\
    \        int origin,\n        const Vector& direction,\n        std::vector<int>&\
    \ candidates\n    ) const {\n        int split = 0;\n        const int first_derivative\
    \ =\n            edge_side(direction, chain.first_edge);\n        const int last_derivative\
    \ = edge_side(\n            direction,\n            chain.first_edge + chain.edge_count\
    \ - 1\n        );\n        if (\n            first_derivative != 0 && last_derivative\
    \ != 0 &&\n            first_derivative != last_derivative\n        ) {\n    \
    \        int low = 0;\n            int high = chain.edge_count - 1;\n        \
    \    while (high - low > 1) {\n                const int middle = (low + high)\
    \ / 2;\n                const int middle_sign = edge_side(\n                 \
    \   direction, chain.first_edge + middle\n                );\n               \
    \ if (\n                    middle_sign == 0 ||\n                    middle_sign\
    \ != first_derivative\n                ) {\n                    high = middle;\n\
    \                } else {\n                    low = middle;\n               \
    \ }\n            }\n            split = high;\n        }\n        if (split ==\
    \ 0) {\n            crossing_on_monotone_part(\n                chain,\n     \
    \           origin,\n                direction,\n                0,\n        \
    \        chain.edge_count,\n                candidates\n            );\n     \
    \   } else {\n            crossing_on_monotone_part(\n                chain, origin,\
    \ direction, 0, split, candidates\n            );\n            crossing_on_monotone_part(\n\
    \                chain,\n                origin,\n                direction,\n\
    \                split,\n                chain.edge_count,\n                candidates\n\
    \            );\n        }\n    }\n\n    std::vector<int> ray_shoot(\n       \
    \ int origin,\n        const Vector& direction\n    ) const {\n        std::vector<int>\
    \ candidates;\n        for (const Chain& chain : chains_) {\n            chain_candidates(chain,\
    \ origin, direction, candidates);\n        }\n        std::sort(candidates.begin(),\
    \ candidates.end());\n        candidates.erase(\n            std::unique(candidates.begin(),\
    \ candidates.end()),\n            candidates.end()\n        );\n\n        if constexpr\
    \ (ExactCoordinate<T>) {\n            return exact_ray_shoot(origin, direction,\
    \ candidates);\n        } else {\n            return floating_ray_shoot(origin,\
    \ direction, candidates);\n        }\n    }\n\n    std::vector<int> exact_ray_shoot(\n\
    \        int origin,\n        const Vector& direction,\n        const std::vector<int>&\
    \ candidates\n    ) const {\n        // Intersections are rational parameters\
    \ along the ray. Keep their\n        // numerators and denominators and compare\
    \ them by cross products.\n        std::optional<Fraction> best;\n        std::vector<int>\
    \ result;\n        const Number direction_norm2 = vector_dot(direction, direction);\n\
    \        for (int edge : candidates) {\n            edge %= size_;\n         \
    \   const Vector first = vector_between(edge, origin);\n            const Vector\
    \ second = vector_between(\n                (edge + 1) % size_, origin\n     \
    \       );\n            const Vector edge_direction = vector_between(\n      \
    \          (edge + 1) % size_, edge\n            );\n            Number denominator\
    \ = vector_cross(direction, edge_direction);\n            Fraction parameter{0,\
    \ 1};\n            bool valid = false;\n            if (denominator == 0) {\n\
    \                if (vector_cross(direction, first) != 0) continue;\n        \
    \        const Number first_parameter =\n                    vector_dot(first,\
    \ direction);\n                const Number second_parameter =\n             \
    \       vector_dot(second, direction);\n                if (first_parameter >\
    \ 0) {\n                    parameter = Fraction{\n                        first_parameter,\
    \ direction_norm2\n                    };\n                    valid = true;\n\
    \                }\n                if (\n                    second_parameter\
    \ > 0 &&\n                    (!valid || second_parameter < parameter.numerator)\n\
    \                ) {\n                    parameter = Fraction{\n            \
    \            second_parameter, direction_norm2\n                    };\n     \
    \               valid = true;\n                }\n            } else {\n     \
    \           Number numerator = vector_cross(first, edge_direction);\n        \
    \        Number segment_numerator = vector_cross(first, direction);\n        \
    \        if (denominator < 0) {\n                    denominator = -denominator;\n\
    \                    numerator = -numerator;\n                    segment_numerator\
    \ = -segment_numerator;\n                }\n                if (\n           \
    \         numerator <= 0 || segment_numerator < 0 ||\n                    segment_numerator\
    \ > denominator\n                ) {\n                    continue;\n        \
    \        }\n                parameter = Fraction{numerator, denominator};\n  \
    \              valid = true;\n            }\n            if (!valid) continue;\n\
    \            if (!best.has_value()) {\n                best = parameter;\n   \
    \             result.assign(1, edge);\n                continue;\n           \
    \ }\n            const Number left =\n                parameter.numerator * best->denominator;\n\
    \            const Number right =\n                best->numerator * parameter.denominator;\n\
    \            if (left < right) {\n                best = parameter;\n        \
    \        result.assign(1, edge);\n            } else if (left == right) {\n  \
    \              result.push_back(edge);\n            }\n        }\n        return\
    \ result;\n    }\n\n    std::vector<int> floating_ray_shoot(\n        int origin,\n\
    \        const Vector& direction,\n        const std::vector<int>& candidates\n\
    \    ) const {\n        long double best = std::numeric_limits<long double>::infinity();\n\
    \        std::vector<int> result;\n        const long double direction_norm2 =\
    \ vector_dot(\n            direction, direction\n        );\n        for (int\
    \ edge : candidates) {\n            edge %= size_;\n            const Vector first\
    \ = vector_between(edge, origin);\n            const Vector second = vector_between(\n\
    \                (edge + 1) % size_, origin\n            );\n            const\
    \ Vector edge_direction = vector_between(\n                (edge + 1) % size_,\
    \ edge\n            );\n            const long double denominator = vector_cross(\n\
    \                direction, edge_direction\n            );\n            long double\
    \ parameter = -1;\n            if (std::fabs(denominator) <= eps_) {\n       \
    \         if (std::fabs(vector_cross(direction, first)) > eps_) {\n          \
    \          continue;\n                }\n                const long double first_parameter\
    \ =\n                    vector_dot(first, direction) / direction_norm2;\n   \
    \             const long double second_parameter =\n                    vector_dot(second,\
    \ direction) / direction_norm2;\n                if (first_parameter > eps_) parameter\
    \ = first_parameter;\n                if (\n                    second_parameter\
    \ > eps_ &&\n                    (parameter < 0 || second_parameter < parameter)\n\
    \                ) {\n                    parameter = second_parameter;\n    \
    \            }\n            } else {\n                parameter =\n          \
    \          vector_cross(first, edge_direction) / denominator;\n              \
    \  const long double segment_parameter =\n                    vector_cross(first,\
    \ direction) / denominator;\n                if (\n                    parameter\
    \ <= eps_ || segment_parameter < -eps_ ||\n                    segment_parameter\
    \ > 1 + eps_\n                ) {\n                    continue;\n           \
    \     }\n            }\n            if (parameter < 0) continue;\n           \
    \ if (parameter + eps_ < best) {\n                best = parameter;\n        \
    \        result.assign(1, edge);\n            } else if (std::fabs(parameter -\
    \ best) <= eps_) {\n                result.push_back(edge);\n            }\n \
    \       }\n        return result;\n    }\n\n    void mark_ray(int origin, const\
    \ Vector& direction) {\n        for (const int edge : ray_shoot(origin, direction))\
    \ {\n            marked_edge_[edge] = true;\n        }\n    }\n};\n\ntemplate\
    \ <Coordinate T, typename Number>\nclass KeilSnoeyinkDecomposition {\n   private:\n\
    \    static constexpr int infinity = 100000000;\n    static constexpr int bad\
    \ = 1000000000;\n\n    struct SolutionNode;\n    using NodePointer = std::shared_ptr<const\
    \ SolutionNode>;\n\n    struct SolutionNode {\n        NodePointer first;\n  \
    \      NodePointer second;\n        Diagonal diagonal{0, 0};\n        bool is_diagonal\
    \ = false;\n    };\n\n    struct NarrowPair {\n        int first;\n        int\
    \ second;\n        NodePointer solution;\n    };\n\n    // Two independently popped\
    \ views of the same narrowest-pair stack.\n    // Pairs are appended from back\
    \ to front in the terminology of the\n    // Keil--Snoeyink paper.\n    struct\
    \ PairDeque {\n        std::vector<NarrowPair> pairs;\n        int front = -1;\n\
    \        int back = 0;\n\n        bool empty_front() const { return front < 0;\
    \ }\n        bool more_front() const { return front > 0; }\n        bool empty_back()\
    \ const {\n            return back >= static_cast<int>(pairs.size());\n      \
    \  }\n        bool more_back() const {\n            return back + 1 < static_cast<int>(pairs.size());\n\
    \        }\n\n        const NarrowPair& front_pair() const { return pairs[front];\
    \ }\n        const NarrowPair& under_front() const {\n            return pairs[front\
    \ - 1];\n        }\n        const NarrowPair& back_pair() const { return pairs[back];\
    \ }\n        const NarrowPair& under_back() const {\n            return pairs[back\
    \ + 1];\n        }\n\n        void pop_front() { --front; }\n        void pop_back()\
    \ { ++back; }\n        void restore() {\n            front = static_cast<int>(pairs.size())\
    \ - 1;\n            back = 0;\n        }\n        void clear() {\n           \
    \ pairs.clear();\n            restore();\n        }\n        void push(int first,\
    \ int second, NodePointer solution = nullptr) {\n            pairs.push_back(NarrowPair{first,\
    \ second, std::move(solution)});\n            restore();\n        }\n        void\
    \ push_narrow(\n            int first,\n            int second,\n            NodePointer\
    \ solution\n        ) {\n            if (!empty_front() && first <= front_pair().first)\
    \ return;\n            while (!empty_front() && front_pair().second >= second)\
    \ {\n                pairs.pop_back();\n                --front;\n           \
    \ }\n            push(first, second, std::move(solution));\n        }\n    };\n\
    \n    struct State {\n        int weight = bad;\n        PairDeque pairs;\n  \
    \  };\n\n    using ProjectiveNumber = Number;\n\n    struct Homogeneous {\n  \
    \      ProjectiveNumber w;\n        ProjectiveNumber x;\n        ProjectiveNumber\
    \ y;\n\n        Homogeneous negated() const { return {-w, -x, -y}; }\n\n     \
    \   ProjectiveNumber side(const Point<T>& point) const {\n            return w\
    \ + x * predicate_number<ProjectiveNumber>(point.x) +\n                   y *\
    \ predicate_number<ProjectiveNumber>(point.y);\n        }\n\n        static Homogeneous\
    \ line(\n            const Point<T>& first,\n            const Point<T>& second\n\
    \        ) {\n            const ProjectiveNumber ax =\n                predicate_number<ProjectiveNumber>(first.x);\n\
    \            const ProjectiveNumber ay =\n                predicate_number<ProjectiveNumber>(first.y);\n\
    \            const ProjectiveNumber bx =\n                predicate_number<ProjectiveNumber>(second.x);\n\
    \            const ProjectiveNumber by =\n                predicate_number<ProjectiveNumber>(second.y);\n\
    \            return {ax * by - ay * bx, ay - by, bx - ax};\n        }\n\n    \
    \    static ProjectiveNumber determinant(\n            const Homogeneous& first,\n\
    \            const Homogeneous& second,\n            const Homogeneous& third\n\
    \        ) {\n            return\n                first.w *\n                \
    \    (second.x * third.y - second.y * third.x) -\n                second.w *\n\
    \                    (first.x * third.y - first.y * third.x) +\n             \
    \   third.w *\n                    (first.x * second.y - first.y * second.x);\n\
    \        }\n    };\n\n    // ElGindy--Avis visibility-polygon scan, specialized\
    \ to a polygon\n    // vertex. Only original polygon vertices are returned; artificial\
    \ lid\n    // intersections are discarded.\n    class VisibilityPolygon {\n  \
    \     private:\n        enum VertexType { right_lid, left_lid, right_wall, left_wall\
    \ };\n\n       public:\n        VisibilityPolygon(\n            const std::vector<Point<T>>&\
    \ polygon,\n            long double eps\n        )\n            : polygon_(polygon),\
    \ eps_(eps), size_(polygon.size()) {}\n\n        std::vector<Index> build(Index\
    \ origin_index) {\n            origin_ = &polygon_[origin_index];\n          \
    \  vertices_.clear();\n            types_.clear();\n            left_lid_index_\
    \ = not_saved;\n            right_lid_index_ = not_saved;\n\n            int vertex\
    \ = static_cast<int>(origin_index);\n            push(vertex++, right_wall);\n\
    \            do {\n                push(vertex++, right_wall);\n             \
    \   if (vertex >= static_cast<int>(size_ + origin_index)) {\n                \
    \    break;\n                }\n                Homogeneous edge = line(vertex\
    \ - 1, vertex);\n                if (left(edge, *origin_)) continue;\n\n     \
    \           if (!left(edge, point(vertex - 2))) {\n                    vertex\
    \ = exit_right_bay(\n                        vertex,\n                       \
    \ top(),\n                        Homogeneous{1, 0, 0}\n                    );\n\
    \                    push(vertex++, right_lid);\n                    continue;\n\
    \                }\n\n                save_lid();\n                for (;;) {\n\
    \                    if (\n                        orientation(\n            \
    \                *origin_, top(), point(vertex), eps_\n                      \
    \  ) > 0\n                    ) {\n                        if (\n            \
    \                orientation(\n                                point(vertex),\n\
    \                                point(vertex + 1),\n                        \
    \        *origin_,\n                                eps_\n                   \
    \         ) < 0\n                        ) {\n                            ++vertex;\n\
    \                        } else if (left(edge, point(vertex + 1))) {\n       \
    \                     vertex = exit_left_bay(\n                              \
    \  vertex,\n                                point(vertex),\n                 \
    \               line(left_lid_index_, left_lid_index_ - 1)\n                 \
    \           ) + 1;\n                        } else {\n                       \
    \     restore_lid();\n                            push(vertex++, left_wall);\n\
    \                            break;\n                        }\n             \
    \           edge = line(vertex - 1, vertex);\n                    } else if (!left(edge,\
    \ top())) {\n                        if (right_lid_index_ == not_saved) break;\n\
    \                        vertex = exit_right_bay(\n                          \
    \  vertex, top(), edge.negated()\n                        );\n               \
    \         push(vertex++, right_lid);\n                        break;\n       \
    \             } else {\n                        save_lid();\n                \
    \    }\n                }\n            } while (vertex < static_cast<int>(size_\
    \ + origin_index));\n\n            std::vector<Index> result;\n            while\
    \ (!vertices_.empty()) {\n                while (\n                    !vertices_.empty()\
    \ &&\n                    (types_.back() == right_lid ||\n                   \
    \  types_.back() == left_lid)\n                ) {\n                    vertices_.pop_back();\n\
    \                    types_.pop_back();\n                }\n                if\
    \ (vertices_.empty()) break;\n                result.push_back(\n            \
    \        static_cast<Index>(vertices_.back()) % size_\n                );\n  \
    \              vertices_.pop_back();\n                types_.pop_back();\n   \
    \         }\n            return result;\n        }\n\n       private:\n      \
    \  static constexpr int not_saved = -1;\n\n        const std::vector<Point<T>>&\
    \ polygon_;\n        long double eps_;\n        Index size_;\n        const Point<T>*\
    \ origin_ = nullptr;\n        std::vector<int> vertices_;\n        std::vector<VertexType>\
    \ types_;\n        int left_lid_index_ = not_saved;\n        int right_lid_index_\
    \ = not_saved;\n\n        const Point<T>& point(int index) const {\n         \
    \   int reduced = index % static_cast<int>(size_);\n            if (reduced <\
    \ 0) reduced += static_cast<int>(size_);\n            return polygon_[static_cast<Index>(reduced)];\n\
    \        }\n        const Point<T>& top() const { return point(vertices_.back());\
    \ }\n        Homogeneous line(int first, int second) const {\n            return\
    \ Homogeneous::line(point(first), point(second));\n        }\n        bool left(\n\
    \            const Homogeneous& line_value,\n            const Point<T>& point_value\n\
    \        ) const {\n            return\n                predicate_sign<T>(line_value.side(point_value),\
    \ eps_) > 0;\n        }\n        bool right(\n            const Homogeneous& line_value,\n\
    \            const Point<T>& point_value\n        ) const {\n            return\n\
    \                predicate_sign<T>(line_value.side(point_value), eps_) < 0;\n\
    \        }\n        bool clockwise(\n            const Homogeneous& first,\n \
    \           const Homogeneous& second,\n            const Homogeneous& third\n\
    \        ) const {\n            return predicate_sign<T>(\n                Homogeneous::determinant(first,\
    \ second, third), eps_\n            ) < 0;\n        }\n        void push(int index,\
    \ VertexType type) {\n            vertices_.push_back(index);\n            types_.push_back(type);\n\
    \        }\n\n        void save_lid() {\n            if (types_.back() == left_wall)\
    \ {\n                vertices_.pop_back();\n                types_.pop_back();\n\
    \            }\n            left_lid_index_ = vertices_.back();\n            vertices_.pop_back();\n\
    \            types_.pop_back();\n            if (types_.back() == right_lid) {\n\
    \                right_lid_index_ = vertices_.back();\n                vertices_.pop_back();\n\
    \                types_.pop_back();\n            } else {\n                right_lid_index_\
    \ = not_saved;\n            }\n        }\n\n        void restore_lid() {\n   \
    \         if (right_lid_index_ != not_saved) {\n                push(right_lid_index_,\
    \ right_lid);\n            }\n            push(left_lid_index_, left_lid);\n \
    \       }\n\n        int exit_right_bay(\n            int vertex,\n          \
    \  const Point<T>& bottom,\n            const Homogeneous& lid\n        ) const\
    \ {\n            int winding = 0;\n            const Homogeneous mouth = Homogeneous::line(*origin_,\
    \ bottom);\n            bool current_left = false;\n            while (++vertex\
    \ < 3 * static_cast<int>(size_)) {\n                const bool last_left = current_left;\n\
    \                current_left = left(mouth, point(vertex));\n                if\
    \ (\n                    current_left != last_left &&\n                    (orientation(\n\
    \                         point(vertex - 1),\n                         point(vertex),\n\
    \                         *origin_,\n                         eps_\n         \
    \            ) > 0) == current_left\n                ) {\n                   \
    \ if (!current_left) {\n                        --winding;\n                 \
    \   } else if (winding++ == 0) {\n                        const Homogeneous edge\
    \ = line(vertex - 1, vertex);\n                        if (\n                \
    \            left(edge, bottom) &&\n                            !clockwise(mouth,\
    \ edge, lid)\n                        ) {\n                            return\
    \ vertex - 1;\n                        }\n                    }\n            \
    \    }\n            }\n            return vertex;\n        }\n\n        int exit_left_bay(\n\
    \            int vertex,\n            const Point<T>& bottom,\n            const\
    \ Homogeneous& lid\n        ) const {\n            int winding = 0;\n        \
    \    const Homogeneous mouth = Homogeneous::line(*origin_, bottom);\n        \
    \    bool current_right = false;\n            while (++vertex < 3 * static_cast<int>(size_))\
    \ {\n                const bool last_right = current_right;\n                current_right\
    \ = right(mouth, point(vertex));\n                if (\n                    current_right\
    \ != last_right &&\n                    (orientation(\n                      \
    \   point(vertex - 1),\n                         point(vertex),\n            \
    \             *origin_,\n                         eps_\n                     )\
    \ < 0) == current_right\n                ) {\n                    if (!current_right)\
    \ {\n                        ++winding;\n                    } else if (winding--\
    \ == 0) {\n                        const Homogeneous edge = line(vertex - 1, vertex);\n\
    \                        if (\n                            right(edge, bottom)\
    \ &&\n                            !clockwise(mouth, edge, lid)\n             \
    \           ) {\n                            return vertex - 1;\n            \
    \            }\n                    }\n                }\n            }\n    \
    \        return vertex;\n        }\n    };\n\n   public:\n    KeilSnoeyinkDecomposition(\n\
    \        const std::vector<Point<T>>& polygon,\n        long double eps\n    )\n\
    \        : polygon_(polygon),\n          eps_(eps),\n          size_(polygon.size()),\n\
    \          reflex_(size_, false),\n          remapped_(size_) {}\n\n    std::optional<std::vector<Diagonal>>\
    \ run() {\n        initialize_reflex_vertices();\n        allocate_states();\n\
    \        initialize_visibility();\n        initialize_base_subproblems();\n\n\
    \        for (int span = 3; span < static_cast<int>(size_); ++span) {\n      \
    \      for (const int first : reflex_vertices_) {\n                const int last\
    \ = first + span;\n                if (last >= static_cast<int>(size_)) break;\n\
    \                if (!visible(first, last)) continue;\n                initialize_pairs(first,\
    \ last);\n                if (reflex_[last]) {\n                    for (int middle\
    \ = first + 1; middle < last; ++middle) {\n                        type_a(first,\
    \ middle, last);\n                    }\n                } else {\n          \
    \          for (const int middle : reflex_vertices_) {\n                     \
    \   if (middle <= first) continue;\n                        if (middle >= last\
    \ - 1) break;\n                        type_a(first, middle, last);\n        \
    \            }\n                    type_a(first, last - 1, last);\n         \
    \       }\n            }\n\n            for (const int last : reflex_vertices_)\
    \ {\n                if (last < span) continue;\n                const int first\
    \ = last - span;\n                if (reflex_[first] || !visible(first, last))\
    \ continue;\n                initialize_pairs(first, last);\n                type_b(first,\
    \ first + 1, last);\n                for (const int middle : reflex_vertices_)\
    \ {\n                    if (middle <= first + 1) continue;\n                \
    \    if (middle >= last) break;\n                    type_b(first, middle, last);\n\
    \                }\n            }\n        }\n\n        if (weight(0, static_cast<int>(size_)\
    \ - 1) >= infinity) {\n            return std::nullopt;\n        }\n        std::vector<Diagonal>\
    \ diagonals;\n        const PairDeque& root = state(0, static_cast<int>(size_)\
    \ - 1).pairs;\n        if (root.pairs.empty()) return std::nullopt;\n        flatten(root.pairs.front().solution,\
    \ diagonals);\n        for (Diagonal& diagonal : diagonals) {\n            if\
    \ (diagonal.second < diagonal.first) {\n                std::swap(diagonal.first,\
    \ diagonal.second);\n            }\n        }\n        std::sort(\n          \
    \  diagonals.begin(),\n            diagonals.end(),\n            [](const Diagonal&\
    \ first, const Diagonal& second) {\n                return std::pair(first.first,\
    \ first.second) <\n                       std::pair(second.first, second.second);\n\
    \            }\n        );\n        diagonals.erase(\n            std::unique(\n\
    \                diagonals.begin(),\n                diagonals.end(),\n      \
    \          [](const Diagonal& first, const Diagonal& second) {\n             \
    \       return\n                        first.first == second.first &&\n     \
    \                   first.second == second.second;\n                }\n      \
    \      ),\n            diagonals.end()\n        );\n        if (\n           \
    \ static_cast<int>(diagonals.size()) !=\n            weight(0, static_cast<int>(size_)\
    \ - 1)\n        ) {\n            return std::nullopt;\n        }\n        return\
    \ diagonals;\n    }\n\n   private:\n    const std::vector<Point<T>>& polygon_;\n\
    \    long double eps_;\n    Index size_;\n    std::vector<bool> reflex_;\n   \
    \ std::vector<int> reflex_vertices_;\n    std::vector<int> remapped_;\n    std::vector<std::vector<State>>\
    \ states_;\n\n    void initialize_reflex_vertices() {\n        for (int index\
    \ = 0; index < static_cast<int>(size_); ++index) {\n            reflex_[index]\
    \ = index == 0 || orientation(\n                polygon_[(index + static_cast<int>(size_)\
    \ - 1) % size_],\n                polygon_[index],\n                polygon_[(index\
    \ + 1) % size_],\n                eps_\n            ) < 0;\n            if (reflex_[index])\
    \ reflex_vertices_.push_back(index);\n        }\n    }\n\n    void allocate_states()\
    \ {\n        int next = 0;\n        for (const int index : reflex_vertices_) remapped_[index]\
    \ = next++;\n        for (int index = 0; index < static_cast<int>(size_); ++index)\
    \ {\n            if (!reflex_[index]) remapped_[index] = next++;\n        }\n\
    \        const int reflex_count = static_cast<int>(reflex_vertices_.size());\n\
    \        states_.resize(size_);\n        for (int index = 0; index < static_cast<int>(size_);\
    \ ++index) {\n            states_[index].resize(reflex_[index] ? size_ : reflex_count);\n\
    \        }\n    }\n\n    State& state(int first, int last) {\n        assert(first\
    \ <= last);\n        assert(reflex_[first] || reflex_[last]);\n        return\
    \ states_[first][remapped_[last]];\n    }\n    const State& state(int first, int\
    \ last) const {\n        assert(first <= last);\n        assert(reflex_[first]\
    \ || reflex_[last]);\n        return states_[first][remapped_[last]];\n    }\n\
    \    int weight(int first, int last) const {\n        return state(first, last).weight;\n\
    \    }\n    bool visible(int first, int last) const {\n        return weight(first,\
    \ last) < bad;\n    }\n\n    void initialize_visibility() {\n        VisibilityPolygon\
    \ visibility_polygon(polygon_, eps_);\n        for (const int reflex : reflex_vertices_)\
    \ {\n            for (const Index visible_vertex :\n                 visibility_polygon.build(static_cast<Index>(reflex)))\
    \ {\n                int first = reflex;\n                int last = static_cast<int>(visible_vertex);\n\
    \                if (last < first) std::swap(first, last);\n                if\
    \ (first == last) continue;\n                state(first, last).weight = infinity;\n\
    \            }\n        }\n        // The visibility scan treats the closing edge\
    \ like every other\n        // boundary edge, but make the DP convention explicit.\n\
    \        state(0, static_cast<int>(size_) - 1).weight = infinity;\n    }\n\n \
    \   void initialize_base_subproblems() {\n        const int size = static_cast<int>(size_);\n\
    \        for (const int index : reflex_vertices_) {\n            if (index + 1\
    \ < size) state(index, index + 1).weight = 0;\n            if (index > 0) state(index\
    \ - 1, index).weight = 0;\n            if (index + 2 < size && visible(index,\
    \ index + 2)) {\n                State& base = state(index, index + 2);\n    \
    \            base.weight = 0;\n                base.pairs.clear();\n         \
    \       base.pairs.push(index + 1, index + 1, nullptr);\n            }\n     \
    \       if (index >= 2 && visible(index - 2, index)) {\n                State&\
    \ base = state(index - 2, index);\n                base.weight = 0;\n        \
    \        base.pairs.clear();\n                base.pairs.push(index - 1, index\
    \ - 1, nullptr);\n            }\n        }\n    }\n\n    void initialize_pairs(int\
    \ first, int last) {\n        state(first, last).pairs.clear();\n    }\n\n   \
    \ void update(\n        int first,\n        int last,\n        int new_weight,\n\
    \        int pair_first,\n        int pair_second,\n        NodePointer solution\n\
    \    ) {\n        State& subproblem = state(first, last);\n        if (new_weight\
    \ > subproblem.weight) return;\n        if (new_weight < subproblem.weight) {\n\
    \            subproblem.weight = new_weight;\n            subproblem.pairs.clear();\n\
    \        }\n        subproblem.pairs.push_narrow(\n            pair_first, pair_second,\
    \ std::move(solution)\n        );\n    }\n\n    NodePointer concatenate(NodePointer\
    \ first, NodePointer second) const {\n        if (!first) return second;\n   \
    \     if (!second) return first;\n        SolutionNode node;\n        node.first\
    \ = std::move(first);\n        node.second = std::move(second);\n        return\
    \ std::make_shared<const SolutionNode>(std::move(node));\n    }\n\n    NodePointer\
    \ append_diagonal(\n        NodePointer solution,\n        int first,\n      \
    \  int last\n    ) const {\n        SolutionNode leaf;\n        leaf.diagonal\
    \ = Diagonal{\n            static_cast<Index>(first), static_cast<Index>(last)\n\
    \        };\n        leaf.is_diagonal = true;\n        return concatenate(\n \
    \           std::move(solution),\n            std::make_shared<const SolutionNode>(std::move(leaf))\n\
    \        );\n    }\n\n    NodePointer any_solution(int first, int last) const\
    \ {\n        const PairDeque& pairs = state(first, last).pairs;\n        assert(!pairs.pairs.empty());\n\
    \        return pairs.pairs.front().solution;\n    }\n\n    void type_a(int first,\
    \ int middle, int last) {\n        if (!visible(first, middle)) return;\n    \
    \    int top = middle;\n        int new_weight = weight(first, middle);\n    \
    \    NodePointer solution;\n        if (last - middle > 1) {\n            if (!visible(middle,\
    \ last)) return;\n            new_weight += weight(middle, last) + 1;\n      \
    \      solution = any_solution(middle, last);\n            solution = append_diagonal(\n\
    \                std::move(solution), middle, last\n            );\n        }\n\
    \        bool use_first_diagonal = false;\n        if (middle - first > 1) {\n\
    \            PairDeque& pairs = state(first, middle).pairs;\n            if (pairs.empty_back())\
    \ return;\n            if (\n                orientation(\n                  \
    \  polygon_[last],\n                    polygon_[middle],\n                  \
    \  polygon_[pairs.back_pair().second],\n                    eps_\n           \
    \     ) <= 0\n            ) {\n                while (\n                    pairs.more_back()\
    \ &&\n                    orientation(\n                        polygon_[last],\n\
    \                        polygon_[middle],\n                        polygon_[pairs.under_back().second],\n\
    \                        eps_\n                    ) <= 0\n                ) {\n\
    \                    pairs.pop_back();\n                }\n                if\
    \ (\n                    !pairs.empty_back() &&\n                    orientation(\n\
    \                        polygon_[last],\n                        polygon_[first],\n\
    \                        polygon_[pairs.back_pair().first],\n                \
    \        eps_\n                    ) >= 0\n                ) {\n             \
    \       top = pairs.back_pair().first;\n                } else {\n           \
    \         ++new_weight;\n                    use_first_diagonal = true;\n    \
    \            }\n            } else {\n                ++new_weight;\n        \
    \        use_first_diagonal = true;\n            }\n            solution = concatenate(\n\
    \                pairs.back_pair().solution, std::move(solution)\n           \
    \ );\n            if (use_first_diagonal) {\n                solution = append_diagonal(\n\
    \                    std::move(solution), first, middle\n                );\n\
    \            }\n        }\n        update(\n            first,\n            last,\n\
    \            new_weight,\n            top,\n            middle,\n            std::move(solution)\n\
    \        );\n    }\n\n    void type_b(int first, int middle, int last) {\n   \
    \     if (!visible(middle, last)) return;\n        int top = middle;\n       \
    \ int new_weight = weight(middle, last);\n        NodePointer solution;\n    \
    \    if (middle - first > 1) {\n            if (!visible(first, middle)) return;\n\
    \            new_weight += weight(first, middle) + 1;\n            solution =\
    \ any_solution(first, middle);\n            solution = append_diagonal(\n    \
    \            std::move(solution), first, middle\n            );\n        }\n \
    \       bool use_second_diagonal = false;\n        if (last - middle > 1) {\n\
    \            PairDeque& pairs = state(middle, last).pairs;\n            if (pairs.empty_front())\
    \ return;\n            if (\n                orientation(\n                  \
    \  polygon_[first],\n                    polygon_[middle],\n                 \
    \   polygon_[pairs.front_pair().first],\n                    eps_\n          \
    \      ) >= 0\n            ) {\n                while (\n                    pairs.more_front()\
    \ &&\n                    orientation(\n                        polygon_[first],\n\
    \                        polygon_[middle],\n                        polygon_[pairs.under_front().first],\n\
    \                        eps_\n                    ) >= 0\n                ) {\n\
    \                    pairs.pop_front();\n                }\n                if\
    \ (\n                    !pairs.empty_front() &&\n                    orientation(\n\
    \                        polygon_[first],\n                        polygon_[last],\n\
    \                        polygon_[pairs.front_pair().second],\n              \
    \          eps_\n                    ) <= 0\n                ) {\n           \
    \         top = pairs.front_pair().second;\n                } else {\n       \
    \             ++new_weight;\n                    use_second_diagonal = true;\n\
    \                }\n            } else {\n                ++new_weight;\n    \
    \            use_second_diagonal = true;\n            }\n            solution\
    \ = concatenate(\n                std::move(solution), pairs.front_pair().solution\n\
    \            );\n            if (use_second_diagonal) {\n                solution\
    \ = append_diagonal(\n                    std::move(solution), middle, last\n\
    \                );\n            }\n        }\n        update(\n            first,\n\
    \            last,\n            new_weight,\n            middle,\n           \
    \ top,\n            std::move(solution)\n        );\n    }\n\n    void flatten(\n\
    \        const NodePointer& node,\n        std::vector<Diagonal>& diagonals\n\
    \    ) const {\n        if (!node) return;\n        if (node->is_diagonal) {\n\
    \            diagonals.push_back(node->diagonal);\n            return;\n     \
    \   }\n        flatten(node->first, diagonals);\n        flatten(node->second,\
    \ diagonals);\n    }\n\n};\n\ntemplate <Coordinate T>\nstd::optional<std::vector<IndexPolygon>>\
    \ faces_from_diagonals(\n    const std::vector<Point<T>>& polygon,\n    const\
    \ std::vector<Diagonal>& diagonals,\n    long double eps\n) {\n    const Index\
    \ size = polygon.size();\n    std::vector<std::vector<Index>> adjacent(size);\n\
    \    auto add_edge = [&](Index first, Index second) {\n        adjacent[first].push_back(second);\n\
    \        adjacent[second].push_back(first);\n    };\n    for (Index index = 0;\
    \ index < size; ++index) {\n        add_edge(index, (index + 1) % size);\n   \
    \ }\n    for (const Diagonal& diagonal : diagonals) {\n        if (\n        \
    \    diagonal.first >= size || diagonal.second >= size ||\n            diagonal.first\
    \ == diagonal.second\n        ) {\n            return std::nullopt;\n        }\n\
    \        add_edge(diagonal.first, diagonal.second);\n    }\n\n    for (Index origin\
    \ = 0; origin < size; ++origin) {\n        auto upper_half = [&](Index target)\
    \ {\n            const auto direction = polygon[target] - polygon[origin];\n \
    \           const int y_sign = sign<T>(direction.y, eps);\n            return\n\
    \                y_sign > 0 ||\n                (y_sign == 0 && sign<T>(direction.x,\
    \ eps) >= 0);\n        };\n        std::sort(\n            adjacent[origin].begin(),\n\
    \            adjacent[origin].end(),\n            [&](Index first, Index second)\
    \ {\n                const bool first_upper = upper_half(first);\n           \
    \     const bool second_upper = upper_half(second);\n                if (first_upper\
    \ != second_upper) return first_upper;\n                const auto first_direction\
    \ =\n                    polygon[first] - polygon[origin];\n                const\
    \ auto second_direction =\n                    polygon[second] - polygon[origin];\n\
    \                const int turn = sign<T>(\n                    cross(first_direction,\
    \ second_direction), eps\n                );\n                if (turn != 0) return\
    \ turn > 0;\n                return\n                    norm2(first_direction)\
    \ < norm2(second_direction);\n            }\n        );\n        adjacent[origin].erase(\n\
    \            std::unique(\n                adjacent[origin].begin(), adjacent[origin].end()\n\
    \            ),\n            adjacent[origin].end()\n        );\n    }\n\n   \
    \ std::vector<std::vector<bool>> visited(size);\n    Index directed_edge_count\
    \ = 0;\n    for (Index index = 0; index < size; ++index) {\n        visited[index].assign(adjacent[index].size(),\
    \ false);\n        directed_edge_count += adjacent[index].size();\n    }\n\n \
    \   std::vector<IndexPolygon> result;\n    for (Index start = 0; start < size;\
    \ ++start) {\n        for (Index start_position = 0;\n             start_position\
    \ < adjacent[start].size();\n             ++start_position) {\n            if\
    \ (visited[start][start_position]) continue;\n            IndexPolygon face;\n\
    \            Index current = start;\n            Index position = start_position;\n\
    \            for (Index guard = 0;; ++guard) {\n                if (guard > directed_edge_count)\
    \ return std::nullopt;\n                if (visited[current][position]) {\n  \
    \                  if (current != start || position != start_position) {\n   \
    \                     return std::nullopt;\n                    }\n          \
    \          break;\n                }\n                visited[current][position]\
    \ = true;\n                face.push_back(current);\n                const Index\
    \ next = adjacent[current][position];\n                const auto reverse = std::find(\n\
    \                    adjacent[next].begin(), adjacent[next].end(), current\n \
    \               );\n                if (reverse == adjacent[next].end()) return\
    \ std::nullopt;\n                const Index reverse_position =\n            \
    \        static_cast<Index>(reverse - adjacent[next].begin());\n             \
    \   current = next;\n                position =\n                    (reverse_position\
    \ + adjacent[current].size() - 1) %\n                    adjacent[current].size();\n\
    \            }\n            if (face.size() < 3) continue;\n            std::vector<Point<T>>\
    \ points;\n            points.reserve(face.size());\n            for (const Index\
    \ index : face) points.push_back(polygon[index]);\n            if (sign<T>(polygon_area2(points),\
    \ eps) > 0) {\n                if (!is_weakly_convex(face, polygon, eps)) {\n\
    \                    return std::nullopt;\n                }\n               \
    \ result.push_back(std::move(face));\n            }\n        }\n    }\n    if\
    \ (result.size() != diagonals.size() + 1) return std::nullopt;\n    return result;\n\
    }\n\n}  // namespace convex_decomposition_detail\n\ntemplate <Coordinate T>\n\
    std::optional<std::vector<std::vector<Point<T>>>>\nconvex_decomposition(\n   \
    \ std::vector<Point<T>> polygon,\n    long double eps = 1e-12L\n) {\n    auto\
    \ prepared = convex_decomposition_detail::prepare_polygon(\n        std::move(polygon),\
    \ eps\n    );\n    if (!prepared.has_value()) return std::nullopt;\n    polygon\
    \ = std::move(*prepared);\n    if (convex_decomposition_detail::is_weakly_convex(polygon,\
    \ eps)) {\n        return std::vector<std::vector<Point<T>>>{std::move(polygon)};\n\
    \    }\n\n    auto triangulation =\n        convex_decomposition_detail::triangulate_indices(polygon,\
    \ eps);\n    if (!triangulation.has_value()) return std::nullopt;\n\n    using\
    \ convex_decomposition_detail::Index;\n    using convex_decomposition_detail::IndexPolygon;\n\
    \    const Index triangle_count = triangulation->size();\n    const Index absent\
    \ = std::numeric_limits<Index>::max();\n    struct Owners {\n        Index first\
    \ = std::numeric_limits<Index>::max();\n        Index second = std::numeric_limits<Index>::max();\n\
    \    };\n    std::map<std::pair<Index, Index>, Owners> edge_owners;\n    for (Index\
    \ triangle = 0; triangle < triangle_count; ++triangle) {\n        for (Index edge\
    \ = 0; edge < 3; ++edge) {\n            Index first = (*triangulation)[triangle][edge];\n\
    \            Index second = (*triangulation)[triangle][(edge + 1) % 3];\n    \
    \        if (second < first) std::swap(first, second);\n            Owners& owners\
    \ = edge_owners[{first, second}];\n            if (owners.first == absent) {\n\
    \                owners.first = triangle;\n            } else {\n            \
    \    owners.second = triangle;\n            }\n        }\n    }\n\n    std::vector<Index>\
    \ parent(triangle_count);\n    std::vector<IndexPolygon> pieces = std::move(*triangulation);\n\
    \    for (Index index = 0; index < triangle_count; ++index) {\n        parent[index]\
    \ = index;\n    }\n    for (const auto& [edge, owners] : edge_owners) {\n    \
    \    if (owners.second == absent) continue;\n        Index first_root =\n    \
    \        convex_decomposition_detail::find_root(parent, owners.first);\n     \
    \   Index second_root =\n            convex_decomposition_detail::find_root(parent,\
    \ owners.second);\n        if (first_root == second_root) continue;\n\n      \
    \  auto merged = convex_decomposition_detail::merge_across_edge(\n           \
    \ pieces[first_root],\n            pieces[second_root],\n            edge.first,\n\
    \            edge.second\n        );\n        if (\n            !merged.has_value()\
    \ ||\n            !convex_decomposition_detail::is_weakly_convex(\n          \
    \      *merged, polygon, eps\n            )\n        ) {\n            continue;\n\
    \        }\n        pieces[first_root] = std::move(*merged);\n        pieces[second_root].clear();\n\
    \        parent[second_root] = first_root;\n    }\n\n    std::vector<std::vector<Point<T>>>\
    \ result;\n    for (Index index = 0; index < triangle_count; ++index) {\n    \
    \    if (convex_decomposition_detail::find_root(parent, index) != index) {\n \
    \           continue;\n        }\n        result.push_back(convex_decomposition_detail::materialize(\n\
    \            pieces[index], polygon, eps\n        ));\n    }\n    return result;\n\
    }\n\ntemplate <Coordinate T>\nstd::optional<std::vector<std::vector<Point<T>>>>\n\
    minimum_convex_decomposition(\n    std::vector<Point<T>> polygon,\n    long double\
    \ eps = 1e-12L\n) {\n    auto prepared = convex_decomposition_detail::prepare_minimum_polygon(\n\
    \        std::move(polygon), eps\n    );\n    if (!prepared.has_value()) return\
    \ std::nullopt;\n    polygon = std::move(*prepared);\n    if (convex_decomposition_detail::is_weakly_convex(polygon,\
    \ eps)) {\n        return std::vector<std::vector<Point<T>>>{std::move(polygon)};\n\
    \    }\n\n    std::size_t first_reflex = polygon.size();\n    for (std::size_t\
    \ index = 0; index < polygon.size(); ++index) {\n        if (\n            orientation(\n\
    \                polygon[(index + polygon.size() - 1) % polygon.size()],\n   \
    \             polygon[index],\n                polygon[(index + 1) % polygon.size()],\n\
    \                eps\n            ) < 0\n        ) {\n            first_reflex\
    \ = index;\n            break;\n        }\n    }\n    assert(first_reflex < polygon.size());\n\
    \    std::rotate(\n        polygon.begin(), polygon.begin() + first_reflex, polygon.end()\n\
    \    );\n\n    std::size_t reflex_count = 0;\n    for (std::size_t index = 0;\
    \ index < polygon.size(); ++index) {\n        if (\n            orientation(\n\
    \                polygon[(index + polygon.size() - 1) % polygon.size()],\n   \
    \             polygon[index],\n                polygon[(index + 1) % polygon.size()],\n\
    \                eps\n            ) < 0\n        ) {\n            ++reflex_count;\n\
    \        }\n    }\n\n    auto solve = [&]<typename Number>()\n        -> std::optional<std::vector<std::vector<Point<T>>>>\
    \ {\n        std::vector<Point<T>> dynamic_polygon = polygon;\n        std::vector<convex_decomposition_detail::Index>\
    \ original_index(\n            polygon.size()\n        );\n        for (std::size_t\
    \ index = 0; index < polygon.size(); ++index) {\n            original_index[index]\
    \ = index;\n        }\n        if (\n            reflex_count > 0 &&\n       \
    \     polygon.size() / reflex_count > reflex_count\n        ) {\n            convex_decomposition_detail::BiasedPolygonReduction<T,\
    \ Number>\n                reduction(polygon, eps);\n            auto reduced\
    \ = reduction.run();\n            dynamic_polygon = std::move(reduced.polygon);\n\
    \            original_index = std::move(reduced.original_index);\n        }\n\n\
    \        convex_decomposition_detail::KeilSnoeyinkDecomposition<T, Number>\n \
    \           solver(dynamic_polygon, eps);\n        auto diagonals = solver.run();\n\
    \        if (!diagonals.has_value()) return std::nullopt;\n        for (auto&\
    \ diagonal : *diagonals) {\n            diagonal.first = original_index[diagonal.first];\n\
    \            diagonal.second = original_index[diagonal.second];\n        }\n \
    \       auto index_decomposition =\n            convex_decomposition_detail::faces_from_diagonals(\n\
    \                polygon, *diagonals, eps\n            );\n        if (!index_decomposition.has_value())\
    \ return std::nullopt;\n\n        std::vector<std::vector<Point<T>>> result;\n\
    \        result.reserve(index_decomposition->size());\n        for (const auto&\
    \ indices : *index_decomposition) {\n            result.push_back(convex_decomposition_detail::materialize(\n\
    \                indices, polygon, eps\n            ));\n        }\n        return\
    \ result;\n    };\n\n    if constexpr (std::integral<T>) {\n        using convex_decomposition_detail::ExactPredicateWidth;\n\
    \        switch (\n            convex_decomposition_detail::select_exact_predicate_width(\n\
    \                polygon\n            )\n        ) {\n            case ExactPredicateWidth::Int128:\n\
    \                return solve.template operator()<__int128_t>();\n           \
    \ case ExactPredicateWidth::Int256:\n                return solve.template operator()<\n\
    \                    m1une::utilities::Int256\n                >();\n        \
    \    case ExactPredicateWidth::Int512:\n                return solve.template\
    \ operator()<\n                    m1une::utilities::Int512\n                >();\n\
    \        }\n        assert(false);\n        return std::nullopt;\n    } else {\n\
    \        return solve.template operator()<wide_type<T>>();\n    }\n}\n\n}  //\
    \ namespace geometry\n}  // namespace m1une\n\n\n#line 1 \"geometry/convex_polygon.hpp\"\
    \n\n\n\n#line 17 \"geometry/convex_polygon.hpp\"\n\n#line 1 \"geometry/convex_hull.hpp\"\
    \n\n\n\n#line 8 \"geometry/convex_hull.hpp\"\n\n#line 10 \"geometry/convex_hull.hpp\"\
    \n\nnamespace m1une {\nnamespace geometry {\n\n// Returns the convex hull counterclockwise\
    \ from its lexicographically smallest\n// point. The first point is not repeated\
    \ at the end. Equal coordinates retain\n// the first input record, independently\
    \ of metadata.\ntemplate <PointRecord P>\nstd::vector<P> convex_hull(\n    std::vector<P>\
    \ points,\n    bool include_collinear = false\n) {\n    using T = typename P::coordinate_type;\n\
    \    auto less = [](const Point<T>& a, const Point<T>& b) { return a < b; };\n\
    \    if constexpr (std::same_as<P, Point<T>>) {\n        std::sort(points.begin(),\
    \ points.end(), less);\n    } else {\n        std::stable_sort(points.begin(),\
    \ points.end(), less);\n    }\n    points.erase(\n        std::unique(points.begin(),\
    \ points.end(),\n            [](const Point<T>& a, const Point<T>& b) { return\
    \ a == b; }),\n        points.end()\n    );\n    std::size_t size = points.size();\n\
    \    if (size <= 1) return points;\n\n    std::vector<P> hull;\n    hull.reserve(2\
    \ * size);\n    auto should_pop = [include_collinear](\n        const Point<T>&\
    \ first,\n        const Point<T>& second,\n        const Point<T>& third\n   \
    \ ) {\n        int turn = orientation(first, second, third);\n        return include_collinear\
    \ ? turn < 0 : turn <= 0;\n    };\n\n    for (const P& point : points) {\n   \
    \     while (\n            hull.size() >= 2 &&\n            should_pop(hull[hull.size()\
    \ - 2], hull.back(), point)\n        ) {\n            hull.pop_back();\n     \
    \   }\n        hull.push_back(point);\n    }\n\n    std::size_t lower_size = hull.size();\n\
    \    for (std::size_t index = size - 1; index-- > 0;) {\n        const P& point\
    \ = points[index];\n        while (\n            hull.size() > lower_size &&\n\
    \            should_pop(hull[hull.size() - 2], hull.back(), point)\n        )\
    \ {\n            hull.pop_back();\n        }\n        hull.push_back(point);\n\
    \    }\n    hull.pop_back();\n\n    if (include_collinear && hull.size() == 2\
    \ * points.size() - 2) {\n        hull = std::move(points);\n    }\n    return\
    \ hull;\n}\n\ntemplate <Coordinate T>\nstd::vector<Point<T>> convex_hull(\n  \
    \  std::vector<Point<T>> points,\n    bool include_collinear = false\n) {\n  \
    \  return convex_hull<Point<T>>(std::move(points), include_collinear);\n}\n\n\
    }  // namespace geometry\n}  // namespace m1une\n\n\n#line 1 \"geometry/half_plane_intersection.hpp\"\
    \n\n\n\n#line 12 \"geometry/half_plane_intersection.hpp\"\n#include <random>\n\
    #line 15 \"geometry/half_plane_intersection.hpp\"\n\n#line 17 \"geometry/half_plane_intersection.hpp\"\
    \n\nnamespace m1une {\nnamespace geometry {\n\nenum class HalfPlaneIntersectionStatus\
    \ {\n    Empty,\n    Unbounded,\n    Degenerate,\n    Bounded,\n};\n\nstruct HalfPlaneIntersectionResult\
    \ {\n    HalfPlaneIntersectionStatus status;\n    std::vector<Point<long double>>\
    \ polygon;\n};\n\nnamespace half_plane_intersection_detail {\n\nstruct HalfPlane\
    \ {\n    Point<long double> point;\n    Point<long double> direction;\n    long\
    \ double angle;\n\n    HalfPlane(\n        const Point<long double>& point_value,\n\
    \        const Point<long double>& direction_value\n    ) : point(point_value),\
    \ direction(direction_value) {\n        angle = std::atan2(direction.y, direction.x);\n\
    \        if (angle < 0) angle += 2 * std::numbers::pi_v<long double>;\n    }\n\
    };\n\ninline bool direction_less(const HalfPlane& first, const HalfPlane& second)\
    \ {\n    return first.angle < second.angle;\n}\n\ninline bool parallel(\n    const\
    \ HalfPlane& first,\n    const HalfPlane& second,\n    long double eps\n) {\n\
    \    return std::fabs(cross(first.direction, second.direction)) <= eps;\n}\n\n\
    inline bool same_direction(\n    const HalfPlane& first,\n    const HalfPlane&\
    \ second,\n    long double eps\n) {\n    return parallel(first, second, eps) &&\n\
    \           dot(first.direction, second.direction) > 0;\n}\n\ninline bool outside(\n\
    \    const HalfPlane& half_plane,\n    const Point<long double>& point,\n    long\
    \ double eps\n) {\n    return cross(half_plane.direction, point - half_plane.point)\
    \ < -eps;\n}\n\ninline bool more_restrictive(\n    const HalfPlane& candidate,\n\
    \    const HalfPlane& current,\n    long double eps\n) {\n    return cross(\n\
    \        current.direction,\n        candidate.point - current.point\n    ) >\
    \ eps;\n}\n\ninline std::optional<Point<long double>> intersection(\n    const\
    \ HalfPlane& first,\n    const HalfPlane& second,\n    long double eps\n) {\n\
    \    long double denominator = cross(first.direction, second.direction);\n   \
    \ if (std::fabs(denominator) <= eps) return std::nullopt;\n    long double ratio\
    \ = cross(\n        second.point - first.point,\n        second.direction\n  \
    \  ) / denominator;\n    return first.point + first.direction * ratio;\n}\n\n\
    inline void merge_same_direction(\n    std::vector<HalfPlane>& half_planes,\n\
    \    const HalfPlane& half_plane,\n    long double eps\n) {\n    if (\n      \
    \  half_planes.empty() ||\n        !same_direction(half_planes.back(), half_plane,\
    \ eps)\n    ) {\n        half_planes.push_back(half_plane);\n        return;\n\
    \    }\n    if (more_restrictive(half_plane, half_planes.back(), eps)) {\n   \
    \     half_planes.back() = half_plane;\n    }\n}\n\ninline void merge_cyclic_ends(\n\
    \    std::vector<HalfPlane>& half_planes,\n    long double eps\n) {\n    if (\n\
    \        half_planes.size() < 2 ||\n        !same_direction(half_planes.front(),\
    \ half_planes.back(), eps)\n    ) {\n        return;\n    }\n    if (more_restrictive(half_planes.back(),\
    \ half_planes.front(), eps)) {\n        half_planes.front() = half_planes.back();\n\
    \    }\n    half_planes.pop_back();\n}\n\ninline bool has_feasible_point(\n  \
    \  std::vector<HalfPlane> half_planes,\n    long double eps\n) {\n    std::mt19937_64\
    \ generator(0x6a09e667f3bcc909ULL);\n    std::shuffle(half_planes.begin(), half_planes.end(),\
    \ generator);\n\n    Point<long double> feasible(0, 0);\n    for (std::size_t\
    \ index = 0; index < half_planes.size(); ++index) {\n        const HalfPlane&\
    \ current = half_planes[index];\n        if (!outside(current, feasible, eps))\
    \ continue;\n\n        Point<long double> normal(\n            -current.direction.y,\n\
    \            current.direction.x\n        );\n        Point<long double> base\
    \ = normal * dot(normal, current.point);\n        long double lower = -std::numeric_limits<long\
    \ double>::infinity();\n        long double upper = std::numeric_limits<long double>::infinity();\n\
    \        for (std::size_t previous_index = 0;\n             previous_index < index;\n\
    \             ++previous_index) {\n            const HalfPlane& previous = half_planes[previous_index];\n\
    \            long double coefficient = cross(\n                previous.direction,\n\
    \                current.direction\n            );\n            long double constant\
    \ = cross(\n                previous.direction,\n                base - previous.point\n\
    \            );\n            if (std::fabs(coefficient) <= eps) {\n          \
    \      if (constant < -eps) return false;\n                continue;\n       \
    \     }\n\n            long double bound = (-eps - constant) / coefficient;\n\
    \            if (coefficient > 0) {\n                lower = std::max(lower, bound);\n\
    \            } else {\n                upper = std::min(upper, bound);\n     \
    \       }\n            if (lower > upper) return false;\n        }\n\n       \
    \ long double parameter = 0;\n        if (parameter < lower) parameter = lower;\n\
    \        if (parameter > upper) parameter = upper;\n        feasible = base +\
    \ current.direction * parameter;\n    }\n    return true;\n}\n\ninline bool has_bounded_recession_cone(\n\
    \    const std::vector<HalfPlane>& half_planes,\n    long double eps\n) {\n  \
    \  if (half_planes.empty()) return false;\n\n    constexpr long double pi = std::numbers::pi_v<long\
    \ double>;\n    long double maximum_gap =\n        half_planes.front().angle +\
    \ 2 * pi - half_planes.back().angle;\n    for (std::size_t index = 1; index <\
    \ half_planes.size(); ++index) {\n        maximum_gap = std::max(\n          \
    \  maximum_gap,\n            half_planes[index].angle - half_planes[index - 1].angle\n\
    \        );\n    }\n    return maximum_gap < pi - eps;\n}\n\n}  // namespace half_plane_intersection_detail\n\
    \n// Each directed line keeps its closed left half-plane. Returns the vertices\
    \ of\n// a bounded intersection with positive area in counterclockwise order.\
    \ Empty,\n// unbounded, and bounded zero-area intersections have distinct statuses.\n\
    template <Coordinate T>\nHalfPlaneIntersectionResult half_plane_intersection(\n\
    \    const std::vector<Line<T>>& half_planes,\n    long double eps = 1e-12L\n\
    ) {\n    using half_plane_intersection_detail::HalfPlane;\n    namespace detail\
    \ = half_plane_intersection_detail;\n\n    assert(eps >= 0);\n    std::vector<HalfPlane>\
    \ sorted;\n    sorted.reserve(half_planes.size());\n    for (const Line<T>& line\
    \ : half_planes) {\n        assert(line.a != line.b);\n        Point<long double>\
    \ point(line.a);\n        Point<long double> direction = Point<long double>(line.b)\
    \ - point;\n        long double length = norm(direction);\n        direction =\
    \ direction / length;\n        sorted.push_back(HalfPlane{point, direction});\n\
    \    }\n    if (!detail::has_feasible_point(sorted, eps)) {\n        return HalfPlaneIntersectionResult{\n\
    \            HalfPlaneIntersectionStatus::Empty,\n            {},\n        };\n\
    \    }\n    std::sort(sorted.begin(), sorted.end(), detail::direction_less);\n\
    \    if (!detail::has_bounded_recession_cone(sorted, eps)) {\n        return HalfPlaneIntersectionResult{\n\
    \            HalfPlaneIntersectionStatus::Unbounded,\n            {},\n      \
    \  };\n    }\n    if (sorted.size() < 3) {\n        return HalfPlaneIntersectionResult{\n\
    \            HalfPlaneIntersectionStatus::Degenerate,\n            {},\n     \
    \   };\n    }\n\n    std::vector<HalfPlane> unique;\n    unique.reserve(sorted.size());\n\
    \    for (const HalfPlane& half_plane : sorted) {\n        detail::merge_same_direction(unique,\
    \ half_plane, eps);\n    }\n    detail::merge_cyclic_ends(unique, eps);\n    if\
    \ (unique.size() < 3) {\n        return HalfPlaneIntersectionResult{\n       \
    \     HalfPlaneIntersectionStatus::Degenerate,\n            {},\n        };\n\
    \    }\n\n    std::deque<HalfPlane> deque;\n    for (const HalfPlane& half_plane\
    \ : unique) {\n        while (deque.size() >= 2) {\n            auto point = detail::intersection(\n\
    \                deque[deque.size() - 2],\n                deque.back(),\n   \
    \             eps\n            );\n            if (!point.has_value()) {\n   \
    \             return HalfPlaneIntersectionResult{\n                    HalfPlaneIntersectionStatus::Degenerate,\n\
    \                    {},\n                };\n            }\n            if (!detail::outside(half_plane,\
    \ *point, eps)) break;\n            deque.pop_back();\n        }\n        while\
    \ (deque.size() >= 2) {\n            auto point = detail::intersection(deque[0],\
    \ deque[1], eps);\n            if (!point.has_value()) {\n                return\
    \ HalfPlaneIntersectionResult{\n                    HalfPlaneIntersectionStatus::Degenerate,\n\
    \                    {},\n                };\n            }\n            if (!detail::outside(half_plane,\
    \ *point, eps)) break;\n            deque.pop_front();\n        }\n        deque.push_back(half_plane);\n\
    \    }\n\n    while (deque.size() >= 3) {\n        auto point = detail::intersection(\n\
    \            deque[deque.size() - 2],\n            deque.back(),\n           \
    \ eps\n        );\n        if (!point.has_value()) {\n            return HalfPlaneIntersectionResult{\n\
    \                HalfPlaneIntersectionStatus::Degenerate,\n                {},\n\
    \            };\n        }\n        if (!detail::outside(deque.front(), *point,\
    \ eps)) break;\n        deque.pop_back();\n    }\n    while (deque.size() >= 3)\
    \ {\n        auto point = detail::intersection(deque[0], deque[1], eps);\n   \
    \     if (!point.has_value()) {\n            return HalfPlaneIntersectionResult{\n\
    \                HalfPlaneIntersectionStatus::Degenerate,\n                {},\n\
    \            };\n        }\n        if (!detail::outside(deque.back(), *point,\
    \ eps)) break;\n        deque.pop_front();\n    }\n    if (deque.size() < 3) {\n\
    \        return HalfPlaneIntersectionResult{\n            HalfPlaneIntersectionStatus::Degenerate,\n\
    \            {},\n        };\n    }\n\n    std::vector<Point<long double>> polygon;\n\
    \    polygon.reserve(deque.size());\n    for (std::size_t index = 0; index < deque.size();\
    \ ++index) {\n        auto point = detail::intersection(\n            deque[index],\n\
    \            deque[(index + 1) % deque.size()],\n            eps\n        );\n\
    \        if (!point.has_value()) {\n            return HalfPlaneIntersectionResult{\n\
    \                HalfPlaneIntersectionStatus::Degenerate,\n                {},\n\
    \            };\n        }\n        if (\n            polygon.empty() ||\n   \
    \         distance(polygon.back(), *point) > eps\n        ) {\n            polygon.push_back(*point);\n\
    \        }\n    }\n    if (\n        polygon.size() >= 2 &&\n        distance(polygon.front(),\
    \ polygon.back()) <= eps\n    ) {\n        polygon.pop_back();\n    }\n    if\
    \ (polygon.size() < 3) {\n        return HalfPlaneIntersectionResult{\n      \
    \      HalfPlaneIntersectionStatus::Degenerate,\n            {},\n        };\n\
    \    }\n\n    long double signed_area2 = 0;\n    Point<long double> origin = polygon.front();\n\
    \    for (std::size_t index = 1; index + 1 < polygon.size(); ++index) {\n    \
    \    signed_area2 += cross(\n            polygon[index] - origin,\n          \
    \  polygon[index + 1] - origin\n        );\n    }\n    if (signed_area2 <= eps)\
    \ {\n        return HalfPlaneIntersectionResult{\n            HalfPlaneIntersectionStatus::Degenerate,\n\
    \            {},\n        };\n    }\n\n    auto first = std::min_element(polygon.begin(),\
    \ polygon.end());\n    std::rotate(polygon.begin(), first, polygon.end());\n \
    \   return HalfPlaneIntersectionResult{\n        HalfPlaneIntersectionStatus::Bounded,\n\
    \        std::move(polygon),\n    };\n}\n\n}  // namespace geometry\n}  // namespace\
    \ m1une\n\n\n#line 1 \"geometry/minkowski_sum.hpp\"\n\n\n\n#line 8 \"geometry/minkowski_sum.hpp\"\
    \n\n#line 1 \"geometry/detail/convex_polygon_normalize.hpp\"\n\n\n\n#line 8 \"\
    geometry/detail/convex_polygon_normalize.hpp\"\n\n#line 10 \"geometry/detail/convex_polygon_normalize.hpp\"\
    \n\nnamespace m1une {\nnamespace geometry {\nnamespace convex_polygon_detail {\n\
    \ntemplate <PointRecord P>\nwide_type<typename P::coordinate_type> boundary_area2(const\
    \ std::vector<P>& polygon) {\n    using T = typename P::coordinate_type;\n   \
    \ wide_type<T> result = 0;\n    for (std::size_t index = 0; index < polygon.size();\
    \ ++index) {\n        result += cross(\n            polygon[index],\n        \
    \    polygon[(index + 1) % polygon.size()]\n        );\n    }\n    return result;\n\
    }\n\ntemplate <PointRecord P>\nstd::vector<P> normalize_convex_boundary(\n   \
    \ std::vector<P> polygon,\n    long double eps\n) {\n    using T = typename P::coordinate_type;\n\
    \    if (polygon.size() >= 2 && static_cast<const Point<T>&>(polygon.front())\
    \ ==\n            static_cast<const Point<T>&>(polygon.back())) {\n        polygon.pop_back();\n\
    \    }\n    polygon.erase(\n        std::unique(polygon.begin(), polygon.end(),\n\
    \            [](const Point<T>& a, const Point<T>& b) { return a == b; }),\n \
    \       polygon.end()\n    );\n    if (polygon.size() >= 2 && static_cast<const\
    \ Point<T>&>(polygon.front()) ==\n            static_cast<const Point<T>&>(polygon.back()))\
    \ {\n        polygon.pop_back();\n    }\n    if (polygon.size() <= 1) return polygon;\n\
    \    if (\n        polygon.size() >= 3 &&\n        sign<T>(boundary_area2(polygon),\
    \ eps) < 0\n    ) {\n        std::reverse(polygon.begin(), polygon.end());\n \
    \   }\n\n    const auto start = std::min_element(\n        polygon.begin(),\n\
    \        polygon.end(),\n        [](const Point<T>& first, const Point<T>& second)\
    \ {\n            if (first.y != second.y) return first.y < second.y;\n       \
    \     return first.x < second.x;\n        }\n    );\n    std::rotate(polygon.begin(),\
    \ start, polygon.end());\n\n    if (polygon.size() >= 3) {\n        std::vector<P>\
    \ cleaned;\n        const std::size_t size = polygon.size();\n        cleaned.reserve(size);\n\
    \        for (std::size_t index = 0; index < size; ++index) {\n            const\
    \ Point<T>& previous = polygon[(index + size - 1) % size];\n            const\
    \ Point<T>& current = polygon[index];\n            const Point<T>& next = polygon[(index\
    \ + 1) % size];\n            if (\n                orientation(previous, current,\
    \ next, eps) != 0 ||\n                sign<T>(dot(current - previous, next - current),\
    \ eps) < 0\n            ) {\n                cleaned.push_back(polygon[index]);\n\
    \            }\n        }\n        polygon = std::move(cleaned);\n    }\n    return\
    \ polygon;\n}\n\n}  // namespace convex_polygon_detail\n}  // namespace geometry\n\
    }  // namespace m1une\n\n\n#line 10 \"geometry/minkowski_sum.hpp\"\n\nnamespace\
    \ m1une {\nnamespace geometry {\n\n// Returns the normalized boundary of the Minkowski\
    \ sum of two nonempty\n// ordered convex polygons.\ntemplate <Coordinate T>\n\
    std::vector<Point<T>> minkowski_sum(\n    std::vector<Point<T>> first,\n    std::vector<Point<T>>\
    \ second,\n    long double eps = 1e-12L\n) {\n    assert(!first.empty());\n  \
    \  assert(!second.empty());\n    first = convex_polygon_detail::normalize_convex_boundary(\n\
    \        std::move(first),\n        eps\n    );\n    second = convex_polygon_detail::normalize_convex_boundary(\n\
    \        std::move(second),\n        eps\n    );\n\n    if (first.size() == 1\
    \ || second.size() == 1) {\n        if (second.size() == 1) std::swap(first, second);\n\
    \        for (Point<T>& point : second) point += first[0];\n        return convex_polygon_detail::normalize_convex_boundary(\n\
    \            std::move(second),\n            eps\n        );\n    }\n\n    std::vector<Point<T>>\
    \ first_edges;\n    std::vector<Point<T>> second_edges;\n    first_edges.reserve(first.size());\n\
    \    second_edges.reserve(second.size());\n    for (std::size_t index = 0; index\
    \ < first.size(); ++index) {\n        first_edges.push_back(\n            first[(index\
    \ + 1) % first.size()] - first[index]\n        );\n    }\n    for (std::size_t\
    \ index = 0; index < second.size(); ++index) {\n        second_edges.push_back(\n\
    \            second[(index + 1) % second.size()] - second[index]\n        );\n\
    \    }\n\n    Point<T> current = first.front() + second.front();\n    std::vector<Point<T>>\
    \ result;\n    result.reserve(first.size() + second.size());\n    result.push_back(current);\n\
    \    std::size_t first_index = 0;\n    std::size_t second_index = 0;\n    while\
    \ (\n        first_index < first_edges.size() ||\n        second_index < second_edges.size()\n\
    \    ) {\n        Point<T> step;\n        if (first_index == first_edges.size())\
    \ {\n            step = second_edges[second_index++];\n        } else if (second_index\
    \ == second_edges.size()) {\n            step = first_edges[first_index++];\n\
    \        } else {\n            const auto turn = cross(\n                first_edges[first_index],\n\
    \                second_edges[second_index]\n            );\n            if (turn\
    \ > 0) {\n                step = first_edges[first_index++];\n            } else\
    \ if (turn < 0) {\n                step = second_edges[second_index++];\n    \
    \        } else {\n                step = first_edges[first_index++] +\n     \
    \                  second_edges[second_index++];\n            }\n        }\n \
    \       current += step;\n        if (\n            first_index < first_edges.size()\
    \ ||\n            second_index < second_edges.size()\n        ) {\n          \
    \  result.push_back(current);\n        }\n    }\n    return convex_polygon_detail::normalize_convex_boundary(\n\
    \        std::move(result),\n        eps\n    );\n}\n\n}  // namespace geometry\n\
    }  // namespace m1une\n\n\n#line 22 \"geometry/convex_polygon.hpp\"\n\nnamespace\
    \ m1une {\nnamespace geometry {\n\nnamespace convex_polygon_detail {\n\ninline\
    \ bool points_close(\n    const Point<long double>& first,\n    const Point<long\
    \ double>& second,\n    long double eps\n) {\n    return geometry::distance(first,\
    \ second) <= eps;\n}\n\ninline std::vector<Point<long double>> clean_polygon(\n\
    \    std::vector<Point<long double>> polygon,\n    long double eps\n) {\n    if\
    \ (polygon.empty()) return polygon;\n\n    std::vector<Point<long double>> deduplicated;\n\
    \    for (const Point<long double>& point : polygon) {\n        if (\n       \
    \     deduplicated.empty() ||\n            !points_close(deduplicated.back(),\
    \ point, eps)\n        ) {\n            deduplicated.push_back(point);\n     \
    \   }\n    }\n    if (\n        deduplicated.size() >= 2 &&\n        points_close(\n\
    \            deduplicated.front(),\n            deduplicated.back(),\n       \
    \     eps\n        )\n    ) {\n        deduplicated.pop_back();\n    }\n    if\
    \ (deduplicated.size() <= 2) return deduplicated;\n    std::vector<Point<long\
    \ double>> cleaned;\n    const std::size_t size = deduplicated.size();\n    cleaned.reserve(size);\n\
    \    for (std::size_t index = 0; index < size; ++index) {\n        const Point<long\
    \ double>& previous =\n            deduplicated[(index + size - 1) % size];\n\
    \        const Point<long double>& current = deduplicated[index];\n        const\
    \ Point<long double>& next =\n            deduplicated[(index + 1) % size];\n\
    \        if (\n            orientation(previous, current, next, eps) != 0 ||\n\
    \            dot(current - previous, next - current) < -eps\n        ) {\n   \
    \         cleaned.push_back(current);\n        }\n    }\n    return cleaned;\n\
    }\n\n}  // namespace convex_polygon_detail\n\ntemplate <PointRecord P>\nbool is_convex_polygon(\n\
    \    const std::vector<P>& polygon,\n    bool strict = false,\n    long double\
    \ eps = 1e-12L\n) {\n    using T = typename P::coordinate_type;\n    std::size_t\
    \ size = polygon.size();\n    if (size >= 2 &&\n        static_cast<const Point<T>&>(polygon.front())\
    \ ==\n            static_cast<const Point<T>&>(polygon.back())) size--;\n    if\
    \ (size < 3) return false;\n\n    int direction = 0;\n    for (std::size_t index\
    \ = 0; index < size; ++index) {\n        const Point<T>& current = polygon[index];\n\
    \        const Point<T>& next = polygon[(index + 1) % size];\n        const Point<T>&\
    \ after = polygon[(index + 2) % size];\n        if (current == next) return false;\n\
    \        const int turn = orientation(current, next, after, eps);\n        if\
    \ (turn == 0) {\n            if (strict) return false;\n            continue;\n\
    \        }\n        if (direction != 0 && direction != turn) return false;\n \
    \       direction = turn;\n    }\n    return !strict || direction != 0;\n}\n\n\
    template <Coordinate T>\nbool is_convex_polygon(\n    const std::vector<Point<T>>&\
    \ polygon,\n    bool strict = false,\n    long double eps = 1e-12L\n) {\n    return\
    \ is_convex_polygon<Point<T>>(polygon, strict, eps);\n}\n\ntemplate <PointRecord\
    \ P>\nstd::vector<P> normalize_convex_polygon(\n    std::vector<P> polygon,\n\
    \    long double eps = 1e-12L\n) {\n    return convex_polygon_detail::normalize_convex_boundary(\n\
    \        std::move(polygon),\n        eps\n    );\n}\n\ntemplate <Coordinate T>\n\
    std::vector<Point<T>> normalize_convex_polygon(\n    std::vector<Point<T>> polygon,\n\
    \    long double eps = 1e-12L\n) {\n    return normalize_convex_polygon<Point<T>>(std::move(polygon),\
    \ eps);\n}\n\ntemplate <PointRecord P>\nPointInPolygon point_in_convex_polygon(\n\
    \    const std::vector<P>& polygon,\n    const Point<typename P::coordinate_type>&\
    \ point,\n    long double eps = 1e-12L\n) {\n    using T = typename P::coordinate_type;\n\
    \    const std::size_t size = polygon.size();\n    if (size == 0) return PointInPolygon::Outside;\n\
    \    if (size == 1) {\n        return distance(polygon[0], point) <= eps\n   \
    \         ? PointInPolygon::Boundary\n            : PointInPolygon::Outside;\n\
    \    }\n    if (size == 2) {\n        return on_segment(Segment<T>{polygon[0],\
    \ polygon[1]}, point, eps)\n            ? PointInPolygon::Boundary\n         \
    \   : PointInPolygon::Outside;\n    }\n\n    const int order = orientation(\n\
    \        polygon[0],\n        polygon[1],\n        polygon[size - 1],\n      \
    \  eps\n    );\n    if (order == 0) return point_in_polygon(polygon, point, eps);\n\
    \    auto vertex = [&](std::size_t index) -> const Point<T>& {\n        if (order\
    \ > 0 || index == 0) return polygon[index];\n        return polygon[size - index];\n\
    \    };\n\n    const int first_side = orientation(vertex(0), vertex(1), point,\
    \ eps);\n    const int last_side =\n        orientation(vertex(0), vertex(size\
    \ - 1), point, eps);\n    if (first_side < 0 || last_side > 0) {\n        return\
    \ PointInPolygon::Outside;\n    }\n    if (first_side == 0) {\n        return\
    \ on_segment(Segment<T>{vertex(0), vertex(1)}, point, eps)\n            ? PointInPolygon::Boundary\n\
    \            : PointInPolygon::Outside;\n    }\n    if (last_side == 0) {\n  \
    \      return on_segment(\n            Segment<T>{vertex(0), vertex(size - 1)},\n\
    \            point,\n            eps\n        )\n            ? PointInPolygon::Boundary\n\
    \            : PointInPolygon::Outside;\n    }\n\n    std::size_t left = 1;\n\
    \    std::size_t right = size - 1;\n    while (right - left >= 2) {\n        const\
    \ std::size_t middle = (left + right) / 2;\n        if (orientation(vertex(0),\
    \ vertex(middle), point, eps) >= 0) {\n            left = middle;\n        } else\
    \ {\n            right = middle;\n        }\n    }\n    const int triangle_side\
    \ =\n        orientation(vertex(left), vertex(right), point, eps);\n    if (triangle_side\
    \ < 0) return PointInPolygon::Outside;\n    if (triangle_side == 0) return PointInPolygon::Boundary;\n\
    \    return PointInPolygon::Inside;\n}\n\ntemplate <Coordinate T>\nPointInPolygon\
    \ point_in_convex_polygon(\n    const std::vector<Point<T>>& polygon,\n    const\
    \ Point<T>& point,\n    long double eps = 1e-12L\n) {\n    return point_in_convex_polygon<Point<T>>(polygon,\
    \ point, eps);\n}\n\ntemplate <Coordinate T>\nclass ConvexPolygon {\n   public:\n\
    \    using Wide = wide_type<T>;\n\n   private:\n    std::vector<Point<T>> points;\n\
    \    std::vector<Wide> area_prefix;\n    long double epsilon;\n\n    template\
    \ <class Compare>\n    int periodic_best(Compare better) const {\n        const\
    \ int size = int(points.size());\n        int left = 0;\n        int middle =\
    \ size;\n        int right = 2 * size;\n        while (right - left > 2) {\n \
    \           const int left_middle = (left + middle) / 2;\n            const int\
    \ right_middle = (middle + right + 1) / 2;\n            if (better(left_middle\
    \ % size, middle % size)) {\n                right = middle;\n               \
    \ middle = left_middle;\n            } else if (better(right_middle % size, middle\
    \ % size)) {\n                left = middle;\n                middle = right_middle;\n\
    \            } else {\n                left = left_middle;\n                right\
    \ = right_middle;\n            }\n        }\n        return middle % size;\n \
    \   }\n\n    int previous(int index) const {\n        return index == 0 ? int(points.size())\
    \ - 1 : index - 1;\n    }\n\n    int next(int index) const {\n        return index\
    \ + 1 == int(points.size()) ? 0 : index + 1;\n    }\n\n   public:\n    explicit\
    \ ConvexPolygon(\n        std::vector<Point<T>> polygon,\n        long double\
    \ eps = 1e-12L\n    )\n        : points(normalize_convex_polygon(std::move(polygon),\
    \ eps)),\n          epsilon(eps) {\n        assert(\n            points.size()\
    \ <=\n            static_cast<std::size_t>(\n                std::numeric_limits<int>::max()\
    \ / 2\n            )\n        );\n        assert(\n            points.size() <\
    \ 3 ||\n            is_convex_polygon(points, true, epsilon)\n        );\n   \
    \     area_prefix.resize(2 * points.size() + 1, Wide(0));\n        for (std::size_t\
    \ index = 0; index < 2 * points.size(); ++index) {\n            area_prefix[index\
    \ + 1] =\n                area_prefix[index] +\n                cross(\n     \
    \               points[index % points.size()],\n                    points[(index\
    \ + 1) % points.size()]\n                );\n        }\n    }\n\n    int size()\
    \ const noexcept {\n        return int(points.size());\n    }\n\n    bool empty()\
    \ const noexcept {\n        return points.empty();\n    }\n\n    const std::vector<Point<T>>&\
    \ vertices() const noexcept {\n        return points;\n    }\n\n    const Point<T>&\
    \ operator[](int index) const {\n        assert(0 <= index && index < size());\n\
    \        return points[index];\n    }\n\n    ConvexPolygon operator+(const ConvexPolygon&\
    \ other) const {\n        const long double eps = std::max(epsilon, other.epsilon);\n\
    \        return ConvexPolygon(\n            minkowski_sum(points, other.points,\
    \ eps),\n            eps\n        );\n    }\n\n    template <typename Scalar>\n\
    \    requires (std::is_arithmetic_v<Scalar> || Coordinate<Scalar>)\n    ConvexPolygon<std::common_type_t<T,\
    \ Scalar>> operator*(Scalar scalar) const {\n        using Result = std::common_type_t<T,\
    \ Scalar>;\n        std::vector<Point<Result>> scaled;\n        scaled.reserve(points.size());\n\
    \        for (const Point<T>& point : points) {\n            scaled.push_back(point\
    \ * scalar);\n        }\n        return ConvexPolygon<Result>(std::move(scaled),\
    \ epsilon);\n    }\n\n    template <typename Scalar>\n    requires (std::is_arithmetic_v<Scalar>\
    \ || Coordinate<Scalar>)\n    friend ConvexPolygon<std::common_type_t<T, Scalar>>\
    \ operator*(\n        Scalar scalar,\n        const ConvexPolygon& polygon\n \
    \   ) {\n        return polygon * scalar;\n    }\n\n    Wide area2() const {\n\
    \        if (points.empty()) return Wide(0);\n        return area_prefix[points.size()];\n\
    \    }\n\n    Wide chain_area2(int first, int last) const {\n        assert(0\
    \ <= first && first < size());\n        assert(0 <= last && last < size());\n\
    \        int extended_last = last;\n        if (extended_last < first) extended_last\
    \ += size();\n        return\n            area_prefix[extended_last] - area_prefix[first]\
    \ +\n            cross(points[last], points[first]);\n    }\n\n    PointInPolygon\
    \ contains(const Point<T>& point) const {\n        return point_in_convex_polygon(points,\
    \ point, epsilon);\n    }\n\n    std::pair<Wide, int> min_dot(const Point<T>&\
    \ direction) const {\n        assert(!points.empty());\n        const int index\
    \ = periodic_best([&](int first, int second) {\n            return dot(points[first],\
    \ direction) <\n                   dot(points[second], direction);\n        });\n\
    \        return std::pair<Wide, int>(dot(points[index], direction), index);\n\
    \    }\n\n    std::pair<Wide, int> max_dot(const Point<T>& direction) const {\n\
    \        assert(!points.empty());\n        const int index = periodic_best([&](int\
    \ first, int second) {\n            return dot(points[first], direction) >\n \
    \                  dot(points[second], direction);\n        });\n        return\
    \ std::pair<Wide, int>(dot(points[index], direction), index);\n    }\n\n    std::pair<int,\
    \ int> tangent_vertices(const Point<T>& point) const {\n        assert(points.size()\
    \ >= 3);\n        assert(contains(point) == PointInPolygon::Outside);\n      \
    \  int first = periodic_best([&](int left, int right) {\n            return orientation(point,\
    \ points[left], points[right], epsilon) < 0;\n        });\n        int second\
    \ = periodic_best([&](int left, int right) {\n            return orientation(point,\
    \ points[left], points[right], epsilon) > 0;\n        });\n        if (\n    \
    \        orientation(\n                point,\n                points[first],\n\
    \                points[previous(first)],\n                epsilon\n         \
    \   ) == 0\n        ) {\n            first = previous(first);\n        }\n   \
    \     if (\n            orientation(\n                point,\n               \
    \ points[second],\n                points[next(second)],\n                epsilon\n\
    \            ) == 0\n        ) {\n            second = next(second);\n       \
    \ }\n        return std::pair<int, int>(first, second);\n    }\n};\n\ntemplate\
    \ <Coordinate T>\nstd::optional<Point<long double>> centroid(\n    const ConvexPolygon<T>&\
    \ polygon,\n    long double eps = 1e-12L\n) {\n    return polygon_centroid(polygon.vertices(),\
    \ eps);\n}\n\nnamespace convex_polygon_detail {\n\ntemplate <Coordinate T>\nclass\
    \ MinkowskiDifferenceView {\n   private:\n    struct Cycle {\n        const ConvexPolygon<T>*\
    \ polygon;\n        int start;\n        bool negate;\n\n        int edge_count()\
    \ const {\n            return polygon->size() >= 2 ? polygon->size() : 0;\n  \
    \      }\n\n        Point<T> point(int index) const {\n            const int size\
    \ = polygon->size();\n            const Point<T>& result = (*polygon)[(start +\
    \ index) % size];\n            return negate ? -result : result;\n        }\n\n\
    \        Point<T> edge(int index) const {\n            return point((index + 1)\
    \ % polygon->size()) - point(index);\n        }\n    };\n\n    Cycle first;\n\
    \    Cycle second;\n\n    std::pair<int, int> prefixes(int rank) const {\n   \
    \     const int first_size = first.edge_count();\n        const int second_size\
    \ = second.edge_count();\n        if (first_size + second_size == 0) {\n     \
    \       return std::pair<int, int>(0, 0);\n        }\n\n        int low = std::max(0,\
    \ rank - second_size);\n        int high = std::min(rank, first_size);\n     \
    \   while (low <= high) {\n            const int first_prefix = (low + high) /\
    \ 2;\n            const int second_prefix = rank - first_prefix;\n           \
    \ if (\n                first_prefix > 0 &&\n                second_prefix < second_size\
    \ &&\n                entry_less(\n                    second.edge(second_prefix),\n\
    \                    1,\n                    first.edge(first_prefix - 1),\n \
    \                   0\n                )\n            ) {\n                high\
    \ = first_prefix - 1;\n                continue;\n            }\n            if\
    \ (\n                second_prefix > 0 &&\n                first_prefix < first_size\
    \ &&\n                entry_less(\n                    first.edge(first_prefix),\n\
    \                    0,\n                    second.edge(second_prefix - 1),\n\
    \                    1\n                )\n            ) {\n                low\
    \ = first_prefix + 1;\n                continue;\n            }\n            return\
    \ std::pair<int, int>(first_prefix, second_prefix);\n        }\n        assert(false);\n\
    \        return std::pair<int, int>(0, 0);\n    }\n\n    static int direction_half(const\
    \ Point<T>& direction) {\n        return\n            direction.y > 0 ||\n   \
    \         (direction.y == 0 && direction.x >= 0)\n            ? 0\n          \
    \  : 1;\n    }\n\n    static bool entry_less(\n        const Point<T>& left,\n\
    \        int left_cycle,\n        const Point<T>& right,\n        int right_cycle\n\
    \    ) {\n        if constexpr (std::floating_point<T>) {\n            long double\
    \ left_angle = std::atan2(\n                static_cast<long double>(left.y),\n\
    \                static_cast<long double>(left.x)\n            );\n          \
    \  long double right_angle = std::atan2(\n                static_cast<long double>(right.y),\n\
    \                static_cast<long double>(right.x)\n            );\n         \
    \   if (left_angle < 0) {\n                left_angle += 2 * std::numbers::pi_v<long\
    \ double>;\n            }\n            if (right_angle < 0) {\n              \
    \  right_angle += 2 * std::numbers::pi_v<long double>;\n            }\n      \
    \      if (left_angle != right_angle) return left_angle < right_angle;\n     \
    \       return left_cycle < right_cycle;\n        }\n        const int left_half\
    \ = direction_half(left);\n        const int right_half = direction_half(right);\n\
    \        if (left_half != right_half) return left_half < right_half;\n       \
    \ const auto turn = cross(left, right);\n        if (turn != 0) return turn >\
    \ 0;\n        return left_cycle < right_cycle;\n    }\n\n    static int negated_start(const\
    \ ConvexPolygon<T>& polygon) {\n        if (polygon.size() <= 1) return 0;\n \
    \       int result = polygon.max_dot(Point<T>(0, 1)).second;\n        const int\
    \ previous = result == 0 ? polygon.size() - 1 : result - 1;\n        const int\
    \ next = result + 1 == polygon.size() ? 0 : result + 1;\n        for (const int\
    \ candidate : {previous, next}) {\n            if (\n                polygon[candidate].y\
    \ == polygon[result].y &&\n                polygon[candidate].x > polygon[result].x\n\
    \            ) {\n                result = candidate;\n            }\n       \
    \ }\n        return result;\n    }\n\n   public:\n    MinkowskiDifferenceView(\n\
    \        const ConvexPolygon<T>& minuend,\n        const ConvexPolygon<T>& subtrahend\n\
    \    )\n        : first{&minuend, 0, false},\n          second{&subtrahend, negated_start(subtrahend),\
    \ true} {\n        assert(!minuend.empty());\n        assert(!subtrahend.empty());\n\
    \    }\n\n    int size() const {\n        const int edge_count =\n           \
    \ first.edge_count() + second.edge_count();\n        return edge_count == 0 ?\
    \ 1 : edge_count;\n    }\n\n    Point<T> operator[](int rank) const {\n      \
    \  assert(0 <= rank && rank < size());\n        const auto [first_prefix, second_prefix]\
    \ = prefixes(rank);\n        return\n            first.point(first_prefix % first.polygon->size())\
    \ +\n            second.point(second_prefix % second.polygon->size());\n    }\n\
    \n    std::pair<Point<T>, Point<T>> components(int rank) const {\n        assert(0\
    \ <= rank && rank < size());\n        const auto [first_prefix, second_prefix]\
    \ = prefixes(rank);\n        return std::pair<Point<T>, Point<T>>(\n         \
    \   first.point(first_prefix % first.polygon->size()),\n            -second.point(second_prefix\
    \ % second.polygon->size())\n        );\n    }\n};\n\nstruct OriginLocation {\n\
    \    PointInPolygon location;\n    int outside_edge;\n    std::array<int, 3> simplex;\n\
    \    int simplex_size;\n};\n\ntemplate <Coordinate T, class Polygon>\nOriginLocation\
    \ locate_origin(\n    const Polygon& polygon,\n    long double eps\n) {\n    const\
    \ int size = polygon.size();\n    assert(size >= 3);\n    const Point<T> origin;\n\
    \    const Point<T> base = polygon[0];\n    int first = 1;\n    if (\n       \
    \ size >= 4 &&\n        orientation(base, polygon[1], polygon[2], eps) == 0 &&\n\
    \        dot(polygon[1] - base, polygon[2] - polygon[1]) > 0\n    ) {\n      \
    \  first = 2;\n    }\n    const int last = size - 1;\n\n    const int first_side\
    \ = orientation(base, polygon[first], origin, eps);\n    const int last_side =\
    \ orientation(base, polygon[last], origin, eps);\n    if (first_side < 0) {\n\
    \        return OriginLocation{\n            PointInPolygon::Outside,\n      \
    \      0,\n            std::array<int, 3>{0, 0, 0},\n            0,\n        };\n\
    \    }\n    if (last_side > 0) {\n        return OriginLocation{\n           \
    \ PointInPolygon::Outside,\n            last,\n            std::array<int, 3>{0,\
    \ 0, 0},\n            0,\n        };\n    }\n    if (first_side == 0) {\n    \
    \    if (on_segment(Segment<T>{base, polygon[first]}, origin, eps)) {\n      \
    \      return OriginLocation{\n                PointInPolygon::Boundary,\n   \
    \             -1,\n                std::array<int, 3>{0, first, 0},\n        \
    \        2,\n            };\n        }\n        return OriginLocation{\n     \
    \       PointInPolygon::Outside,\n            first,\n            std::array<int,\
    \ 3>{0, 0, 0},\n            0,\n        };\n    }\n    if (last_side == 0) {\n\
    \        if (on_segment(Segment<T>{base, polygon[last]}, origin, eps)) {\n   \
    \         return OriginLocation{\n                PointInPolygon::Boundary,\n\
    \                -1,\n                std::array<int, 3>{0, last, 0},\n      \
    \          2,\n            };\n        }\n        return OriginLocation{\n   \
    \         PointInPolygon::Outside,\n            last - 1,\n            std::array<int,\
    \ 3>{0, 0, 0},\n            0,\n        };\n    }\n\n    int left = first;\n \
    \   int right = last;\n    while (right - left >= 2) {\n        const int middle\
    \ = (left + right) / 2;\n        if (orientation(base, polygon[middle], origin,\
    \ eps) >= 0) {\n            left = middle;\n        } else {\n            right\
    \ = middle;\n        }\n    }\n    const int side = orientation(polygon[left],\
    \ polygon[right], origin, eps);\n    if (side < 0) {\n        return OriginLocation{\n\
    \            PointInPolygon::Outside,\n            left,\n            std::array<int,\
    \ 3>{0, 0, 0},\n            0,\n        };\n    }\n    if (side == 0) {\n    \
    \    const bool boundary = on_segment(\n            Segment<T>{polygon[left],\
    \ polygon[right]},\n            origin,\n            eps\n        );\n       \
    \ return OriginLocation{\n            boundary ? PointInPolygon::Boundary : PointInPolygon::Outside,\n\
    \            boundary ? -1 : left,\n            std::array<int, 3>{left, right,\
    \ 0},\n            boundary ? 2 : 0,\n        };\n    }\n    return OriginLocation{\n\
    \        PointInPolygon::Inside,\n        -1,\n        std::array<int, 3>{0, left,\
    \ right},\n        3,\n    };\n}\n\ntemplate <class Compare>\nint periodic_best(int\
    \ size, Compare better) {\n    int left = 0;\n    int middle = size;\n    int\
    \ right = 2 * size;\n    while (right - left > 2) {\n        const int left_middle\
    \ = (left + middle) / 2;\n        const int right_middle = (middle + right + 1)\
    \ / 2;\n        if (better(left_middle % size, middle % size)) {\n           \
    \ right = middle;\n            middle = left_middle;\n        } else if (better(right_middle\
    \ % size, middle % size)) {\n            left = middle;\n            middle =\
    \ right_middle;\n        } else {\n            left = left_middle;\n         \
    \   right = right_middle;\n        }\n    }\n    return middle % size;\n}\n\n\
    template <Coordinate T, class Polygon>\nstd::pair<int, int> tangent_vertices_from_origin(\n\
    \    const Polygon& polygon,\n    long double eps\n) {\n    const int size = polygon.size();\n\
    \    const Point<T> origin;\n    int first = periodic_best(size, [&](int left,\
    \ int right) {\n        return orientation(origin, polygon[left], polygon[right],\
    \ eps) < 0;\n    });\n    int second = periodic_best(size, [&](int left, int right)\
    \ {\n        return orientation(origin, polygon[left], polygon[right], eps) >\
    \ 0;\n    });\n    const int previous = first == 0 ? size - 1 : first - 1;\n \
    \   if (orientation(origin, polygon[first], polygon[previous], eps) == 0) {\n\
    \        first = previous;\n    }\n    const int next = second + 1 == size ? 0\
    \ : second + 1;\n    if (orientation(origin, polygon[second], polygon[next], eps)\
    \ == 0) {\n        second = next;\n    }\n    return std::pair<int, int>(first,\
    \ second);\n}\n\nstruct ClosestBoundaryFeature {\n    int first;\n    int second;\n\
    \    long double ratio;\n    long double distance;\n};\n\ntemplate <Coordinate\
    \ T, class Polygon>\nClosestBoundaryFeature closest_boundary_feature(\n    const\
    \ Polygon& polygon,\n    const OriginLocation& location,\n    long double eps\n\
    ) {\n    const int size = polygon.size();\n    assert(size >= 3);\n    assert(location.location\
    \ == PointInPolygon::Outside);\n    const Point<T> origin;\n\n    const auto tangents\
    \ = tangent_vertices_from_origin<T>(polygon, eps);\n    auto visible = [&](int\
    \ index) {\n        return orientation(\n            polygon[index],\n       \
    \     polygon[(index + 1) % size],\n            origin,\n            eps\n   \
    \     ) < 0;\n    };\n    auto forward_edges = [&](int start, int finish) {\n\
    \        return finish >= start ? finish - start : finish + size - start;\n  \
    \  };\n\n    int witness = location.outside_edge;\n    if (!visible(witness))\
    \ {\n        const int previous = witness == 0 ? size - 1 : witness - 1;\n   \
    \     const int next = witness + 1 == size ? 0 : witness + 1;\n        if (visible(previous))\
    \ {\n            witness = previous;\n        } else if (visible(next)) {\n  \
    \          witness = next;\n        }\n    }\n\n    int start = tangents.first;\n\
    \    int finish = tangents.second;\n    if (forward_edges(start, witness) >= forward_edges(start,\
    \ finish)) {\n        std::swap(start, finish);\n    }\n    int edge_count = forward_edges(start,\
    \ finish);\n    if (edge_count == 0) {\n        start = location.outside_edge;\n\
    \        finish = (start + 1) % size;\n        edge_count = 1;\n    }\n\n    auto\
    \ vertex = [&](int offset) {\n        return polygon[(start + offset) % size];\n\
    \    };\n    int left = 0;\n    int right = edge_count;\n    while (left < right)\
    \ {\n        const int middle = (left + right) / 2;\n        if (norm2(vertex(middle))\
    \ <= norm2(vertex(middle + 1))) {\n            right = middle;\n        } else\
    \ {\n            left = middle + 1;\n        }\n    }\n\n    ClosestBoundaryFeature\
    \ result{\n        (start + left) % size,\n        (start + left) % size,\n  \
    \      0,\n        norm(vertex(left)),\n    };\n    auto consider_edge = [&](int\
    \ first_offset, int second_offset) {\n        const Point<long double> first_point(vertex(first_offset));\n\
    \        const Point<long double> second_point(vertex(second_offset));\n     \
    \   const Point<long double> direction = second_point - first_point;\n       \
    \ long double ratio =\n            -dot(first_point, direction) / dot(direction,\
    \ direction);\n        ratio = std::clamp(ratio, 0.0L, 1.0L);\n        const long\
    \ double candidate_distance =\n            norm(first_point + direction * ratio);\n\
    \        if (candidate_distance < result.distance) {\n            result = ClosestBoundaryFeature{\n\
    \                (start + first_offset) % size,\n                (start + second_offset)\
    \ % size,\n                ratio,\n                candidate_distance,\n     \
    \       };\n        }\n    };\n    if (left > 0) {\n        consider_edge(left\
    \ - 1, left);\n    }\n    if (left < edge_count) {\n        consider_edge(left,\
    \ left + 1);\n    }\n    return result;\n}\n\ntemplate <Coordinate T, class Polygon>\n\
    long double distance_from_origin(\n    const Polygon& polygon,\n    long double\
    \ eps\n) {\n    const OriginLocation location = locate_origin<T>(polygon, eps);\n\
    \    if (location.location != PointInPolygon::Outside) return 0;\n    return closest_boundary_feature<T>(polygon,\
    \ location, eps).distance;\n}\n\ninline Point<long double> interpolate(\n    const\
    \ Point<long double>& first,\n    const Point<long double>& second,\n    long\
    \ double ratio\n) {\n    return first + (second - first) * ratio;\n}\n\ntemplate\
    \ <Coordinate T>\nClosestPoints\nclosest_points_from_difference(\n    const MinkowskiDifferenceView<T>&\
    \ difference,\n    long double eps\n) {\n    const OriginLocation location = locate_origin<T>(difference,\
    \ eps);\n    if (location.location == PointInPolygon::Outside) {\n        const\
    \ ClosestBoundaryFeature feature =\n            closest_boundary_feature<T>(difference,\
    \ location, eps);\n        const auto first_components = difference.components(feature.first);\n\
    \        const auto second_components = difference.components(feature.second);\n\
    \        return ClosestPoints{\n            interpolate(\n                Point<long\
    \ double>(first_components.first),\n                Point<long double>(second_components.first),\n\
    \                feature.ratio\n            ),\n            interpolate(\n   \
    \             Point<long double>(first_components.second),\n                Point<long\
    \ double>(second_components.second),\n                feature.ratio\n        \
    \    )\n        };\n    }\n\n    assert(location.simplex_size == 2 || location.simplex_size\
    \ == 3);\n    std::array<long double, 3> weight{0, 0, 0};\n    if (location.simplex_size\
    \ == 2) {\n        const Point<long double> first(difference[location.simplex[0]]);\n\
    \        const Point<long double> second(difference[location.simplex[1]]);\n \
    \       const Point<long double> direction = second - first;\n        weight[1]\
    \ = -dot(first, direction) / dot(direction, direction);\n        weight[1] = std::clamp(weight[1],\
    \ 0.0L, 1.0L);\n        weight[0] = 1 - weight[1];\n    } else {\n        const\
    \ Point<long double> first(difference[location.simplex[0]]);\n        const Point<long\
    \ double> second(difference[location.simplex[1]]);\n        const Point<long double>\
    \ third(difference[location.simplex[2]]);\n        const long double denominator\
    \ = cross(\n            second - first,\n            third - first\n        );\n\
    \        weight[0] = cross(second, third) / denominator;\n        weight[1] =\
    \ cross(third, first) / denominator;\n        weight[2] = cross(first, second)\
    \ / denominator;\n    }\n\n    Point<long double> first_result;\n    Point<long\
    \ double> second_result;\n    for (int index = 0; index < location.simplex_size;\
    \ ++index) {\n        const auto components = difference.components(\n       \
    \     location.simplex[index]\n        );\n        first_result += Point<long\
    \ double>(components.first) * weight[index];\n        second_result +=\n     \
    \       Point<long double>(components.second) * weight[index];\n    }\n    return\
    \ ClosestPoints{\n        first_result,\n        second_result\n    };\n}\n\n\
    }  // namespace convex_polygon_detail\n\ntemplate <Coordinate T>\nstd::vector<std::array<Point<T>,\
    \ 3>> triangulate_convex_polygon(\n    std::vector<Point<T>> polygon,\n    long\
    \ double eps = 1e-12L\n) {\n    polygon = normalize_convex_polygon(std::move(polygon),\
    \ eps);\n    if (polygon.size() < 3) return {};\n\n    std::vector<std::array<Point<T>,\
    \ 3>> result;\n    result.reserve(polygon.size() - 2);\n    for (std::size_t index\
    \ = 1; index + 1 < polygon.size(); ++index) {\n        std::array<Point<T>, 3>\
    \ triangle;\n        triangle[0] = polygon[0];\n        triangle[1] = polygon[index];\n\
    \        triangle[2] = polygon[index + 1];\n        result.push_back(std::move(triangle));\n\
    \    }\n    return result;\n}\n\ntemplate <PointRecord P>\nwide_type<typename\
    \ P::coordinate_type> convex_diameter2(\n    std::vector<P> polygon,\n    long\
    \ double eps = 1e-12L\n) {\n    using T = typename P::coordinate_type;\n    polygon\
    \ = normalize_convex_polygon(std::move(polygon), eps);\n    const std::size_t\
    \ size = polygon.size();\n    if (size <= 1) return 0;\n    if (size == 2) return\
    \ distance2(polygon[1], polygon[0]);\n\n    wide_type<T> result = 0;\n    std::size_t\
    \ opposite = 1;\n    for (std::size_t index = 0; index < size; ++index) {\n  \
    \      const std::size_t next = (index + 1) % size;\n        while (true) {\n\
    \            const std::size_t candidate = (opposite + 1) % size;\n          \
    \  const auto current_area =\n                cross(polygon[index], polygon[next],\
    \ polygon[opposite]);\n            const auto candidate_area =\n             \
    \   cross(polygon[index], polygon[next], polygon[candidate]);\n            if\
    \ (candidate_area <= current_area) break;\n            opposite = candidate;\n\
    \        }\n        result = std::max(\n            result,\n            distance2(polygon[index],\
    \ polygon[opposite])\n        );\n        result = std::max(\n            result,\n\
    \            distance2(polygon[next], polygon[opposite])\n        );\n    }\n\
    \    return result;\n}\n\ntemplate <Coordinate T>\nwide_type<T> convex_diameter2(\n\
    \    std::vector<Point<T>> polygon,\n    long double eps = 1e-12L\n) {\n    return\
    \ convex_diameter2<Point<T>>(std::move(polygon), eps);\n}\n\ntemplate <Coordinate\
    \ T>\nstd::vector<Point<long double>> convex_cut(\n    const std::vector<Point<T>>&\
    \ polygon,\n    const Line<T>& boundary,\n    long double eps = 1e-12L\n) {\n\
    \    assert(boundary.a != boundary.b);\n    std::vector<Point<long double>> input;\n\
    \    input.reserve(polygon.size());\n    for (const Point<T>& point : polygon)\
    \ input.emplace_back(point);\n    if (input.empty()) return input;\n\n    const\
    \ Point<long double> line_start(boundary.a);\n    const Point<long double> line_end(boundary.b);\n\
    \    const Line<long double> line{line_start, line_end};\n    std::vector<Point<long\
    \ double>> result;\n    Point<long double> previous = input.back();\n    int previous_side\
    \ = orientation(line_start, line_end, previous, eps);\n    for (const Point<long\
    \ double>& current : input) {\n        const int current_side =\n            orientation(line_start,\
    \ line_end, current, eps);\n        const bool previous_inside = previous_side\
    \ >= 0;\n        const bool current_inside = current_side >= 0;\n        if (previous_inside\
    \ != current_inside) {\n            const Line<long double> crossing{previous,\
    \ current};\n            const LinearIntersection intersection =\n           \
    \     linear_intersection(line, crossing, eps);\n            if (intersection.kind\
    \ == LinearIntersectionKind::Point) {\n                result.push_back(intersection.first);\n\
    \            }\n        }\n        if (current_inside) result.push_back(current);\n\
    \        previous = current;\n        previous_side = current_side;\n    }\n \
    \   return convex_polygon_detail::clean_polygon(std::move(result), eps);\n}\n\n\
    template <Coordinate T>\nbool convex_polygons_intersect(\n    const ConvexPolygon<T>&\
    \ first,\n    const ConvexPolygon<T>& second,\n    long double eps = 1e-12L\n\
    ) {\n    assert(!first.empty());\n    assert(!second.empty());\n    if (first.size()\
    \ <= 2 && second.size() <= 2) {\n        if (first.size() == 1 && second.size()\
    \ == 1) {\n            return distance(first[0], second[0]) <= eps;\n        }\n\
    \        if (first.size() == 1) {\n            return on_segment(\n          \
    \      Segment<T>{second[0], second[1]},\n                first[0],\n        \
    \        eps\n            );\n        }\n        if (second.size() == 1) {\n \
    \           return on_segment(\n                Segment<T>{first[0], first[1]},\n\
    \                second[0],\n                eps\n            );\n        }\n\
    \        return intersects(\n            Segment<T>{first[0], first[1]},\n   \
    \         Segment<T>{second[0], second[1]},\n            eps\n        );\n   \
    \ }\n\n    const convex_polygon_detail::MinkowskiDifferenceView<T> difference(\n\
    \        first,\n        second\n    );\n    return\n        convex_polygon_detail::locate_origin<T>(difference,\
    \ eps).location !=\n        PointInPolygon::Outside;\n}\n\ntemplate <Coordinate\
    \ T>\nbool convex_polygons_intersect(\n    const std::vector<Point<T>>& first,\n\
    \    const std::vector<Point<T>>& second,\n    long double eps = 1e-12L\n) {\n\
    \    assert(!first.empty());\n    assert(!second.empty());\n    std::vector<Point<T>>\
    \ negated;\n    negated.reserve(second.size());\n    for (const Point<T>& point\
    \ : second) negated.push_back(-point);\n    const std::vector<Point<T>> difference\
    \ =\n        minkowski_sum(first, std::move(negated), eps);\n    return\n    \
    \    point_in_convex_polygon(difference, Point<T>(), eps) !=\n        PointInPolygon::Outside;\n\
    }\n\ntemplate <Coordinate T>\nClosestPoints\nconvex_polygons_closest_points(\n\
    \    const ConvexPolygon<T>& first,\n    const ConvexPolygon<T>& second,\n   \
    \ long double eps = 1e-12L\n) {\n    assert(!first.empty());\n    assert(!second.empty());\n\
    \    if (first.size() <= 2 && second.size() <= 2) {\n        return closest_points(\n\
    \            Segment<T>{first[0], first[first.size() - 1]},\n            Segment<T>{second[0],\
    \ second[second.size() - 1]},\n            eps\n        );\n    }\n    const convex_polygon_detail::MinkowskiDifferenceView<T>\
    \ difference(\n        first,\n        second\n    );\n    return convex_polygon_detail::closest_points_from_difference(\n\
    \        difference,\n        eps\n    );\n}\n\ntemplate <Coordinate T>\nClosestPoints\n\
    convex_polygons_closest_points(\n    const std::vector<Point<T>>& first,\n   \
    \ const std::vector<Point<T>>& second,\n    long double eps = 1e-12L\n) {\n  \
    \  assert(!first.empty());\n    assert(!second.empty());\n    const ConvexPolygon<T>\
    \ first_query(first, eps);\n    const ConvexPolygon<T> second_query(second, eps);\n\
    \    return convex_polygons_closest_points(first_query, second_query, eps);\n\
    }\n\ntemplate <Coordinate T>\nlong double convex_polygons_distance(\n    const\
    \ ConvexPolygon<T>& first,\n    const ConvexPolygon<T>& second,\n    long double\
    \ eps = 1e-12L\n) {\n    assert(!first.empty());\n    assert(!second.empty());\n\
    \    if (first.size() <= 2 && second.size() <= 2) {\n        if (convex_polygons_intersect(first,\
    \ second, eps)) return 0;\n        if (first.size() == 1 && second.size() == 1)\
    \ {\n            return distance(first[0], second[0]);\n        }\n        if\
    \ (first.size() == 1) {\n            return distance(\n                Segment<T>{second[0],\
    \ second[1]},\n                first[0]\n            );\n        }\n        if\
    \ (second.size() == 1) {\n            return distance(\n                Segment<T>{first[0],\
    \ first[1]},\n                second[0]\n            );\n        }\n        return\
    \ distance(\n            Segment<T>{first[0], first[1]},\n            Segment<T>{second[0],\
    \ second[1]}\n        );\n    }\n\n    const convex_polygon_detail::MinkowskiDifferenceView<T>\
    \ difference(\n        first,\n        second\n    );\n    return convex_polygon_detail::distance_from_origin<T>(difference,\
    \ eps);\n}\n\ntemplate <Coordinate T>\nstd::vector<Point<long double>> convex_polygon_intersection(\n\
    \    const std::vector<Point<T>>& first,\n    const std::vector<Point<T>>& second,\n\
    \    long double eps = 1e-12L\n) {\n    using HalfPlane = half_plane_intersection_detail::HalfPlane;\n\
    \    namespace detail = half_plane_intersection_detail;\n\n    const std::vector<Point<T>>\
    \ normalized_first =\n        normalize_convex_polygon(first, eps);\n    const\
    \ std::vector<Point<T>> normalized_second =\n        normalize_convex_polygon(second,\
    \ eps);\n    assert(normalized_first.size() >= 3);\n    assert(normalized_second.size()\
    \ >= 3);\n    assert(is_convex_polygon(normalized_first, true, eps));\n    assert(is_convex_polygon(normalized_second,\
    \ true, eps));\n    if (!convex_polygons_intersect(\n            normalized_first,\n\
    \            normalized_second,\n            eps\n        )) {\n        return\
    \ {};\n    }\n\n    auto boundaries = [](const std::vector<Point<T>>& polygon)\
    \ {\n        std::vector<HalfPlane> result;\n        result.reserve(polygon.size());\n\
    \        for (std::size_t index = 0; index < polygon.size(); ++index) {\n    \
    \        const Point<long double> point(polygon[index]);\n            Point<long\
    \ double> direction =\n                Point<long double>(polygon[(index + 1)\
    \ % polygon.size()]) -\n                point;\n            direction = direction\
    \ / norm(direction);\n            result.push_back(HalfPlane{point, direction});\n\
    \        }\n        return result;\n    };\n    const std::vector<HalfPlane> first_boundaries\
    \ =\n        boundaries(normalized_first);\n    const std::vector<HalfPlane> second_boundaries\
    \ =\n        boundaries(normalized_second);\n\n    std::vector<HalfPlane> merged;\n\
    \    merged.reserve(first_boundaries.size() + second_boundaries.size());\n   \
    \ std::size_t first_index = 0;\n    std::size_t second_index = 0;\n    while (\n\
    \        first_index < first_boundaries.size() ||\n        second_index < second_boundaries.size()\n\
    \    ) {\n        const bool take_first =\n            second_index == second_boundaries.size()\
    \ ||\n            (\n                first_index < first_boundaries.size() &&\n\
    \                detail::direction_less(\n                    first_boundaries[first_index],\n\
    \                    second_boundaries[second_index]\n                )\n    \
    \        );\n        if (take_first) {\n            detail::merge_same_direction(\n\
    \                merged,\n                first_boundaries[first_index++],\n \
    \               eps\n            );\n        } else {\n            detail::merge_same_direction(\n\
    \                merged,\n                second_boundaries[second_index++],\n\
    \                eps\n            );\n        }\n    }\n    detail::merge_cyclic_ends(merged,\
    \ eps);\n\n    std::deque<HalfPlane> active;\n    for (const HalfPlane& half_plane\
    \ : merged) {\n        while (active.size() >= 2) {\n            const std::optional<Point<long\
    \ double>> point =\n                detail::intersection(\n                  \
    \  active[active.size() - 2],\n                    active.back(),\n          \
    \          eps\n                );\n            if (\n                !point.has_value()\
    \ ||\n                !detail::outside(half_plane, *point, eps)\n            )\
    \ {\n                break;\n            }\n            active.pop_back();\n \
    \       }\n        while (active.size() >= 2) {\n            const std::optional<Point<long\
    \ double>> point =\n                detail::intersection(active[0], active[1],\
    \ eps);\n            if (\n                !point.has_value() ||\n           \
    \     !detail::outside(half_plane, *point, eps)\n            ) {\n           \
    \     break;\n            }\n            active.pop_front();\n        }\n    \
    \    active.push_back(half_plane);\n    }\n    while (active.size() >= 3) {\n\
    \        const std::optional<Point<long double>> point =\n            detail::intersection(\n\
    \                active[active.size() - 2],\n                active.back(),\n\
    \                eps\n            );\n        if (\n            !point.has_value()\
    \ ||\n            !detail::outside(active.front(), *point, eps)\n        ) {\n\
    \            break;\n        }\n        active.pop_back();\n    }\n    while (active.size()\
    \ >= 3) {\n        const std::optional<Point<long double>> point =\n         \
    \   detail::intersection(active[0], active[1], eps);\n        if (\n         \
    \   !point.has_value() ||\n            !detail::outside(active.back(), *point,\
    \ eps)\n        ) {\n            break;\n        }\n        active.pop_front();\n\
    \    }\n\n    std::vector<Point<long double>> result;\n    result.reserve(active.size());\n\
    \    for (std::size_t index = 0; index < active.size(); ++index) {\n        const\
    \ std::optional<Point<long double>> point =\n            detail::intersection(\n\
    \                active[index],\n                active[(index + 1) % active.size()],\n\
    \                eps\n            );\n        if (point.has_value()) result.push_back(*point);\n\
    \    }\n    return convex_polygon_detail::clean_polygon(std::move(result), eps);\n\
    }\n\ntemplate <Coordinate T>\nlong double convex_polygons_distance(\n    const\
    \ std::vector<Point<T>>& first,\n    const std::vector<Point<T>>& second,\n  \
    \  long double eps = 1e-12L\n) {\n    assert(!first.empty());\n    assert(!second.empty());\n\
    \    std::vector<Point<T>> negated;\n    negated.reserve(second.size());\n   \
    \ for (const Point<T>& point : second) negated.push_back(-point);\n    const std::vector<Point<T>>\
    \ difference =\n        minkowski_sum(first, std::move(negated), eps);\n    const\
    \ Point<T> origin;\n    if (\n        point_in_convex_polygon(difference, origin,\
    \ eps) !=\n        PointInPolygon::Outside\n    ) {\n        return 0;\n    }\n\
    \    if (difference.size() == 1) return distance(difference[0], origin);\n\n \
    \   long double result = std::numeric_limits<long double>::infinity();\n    for\
    \ (std::size_t index = 0; index < difference.size(); ++index) {\n        if (difference.size()\
    \ == 2 && index == 1) break;\n        result = std::min(\n            result,\n\
    \            distance(\n                Segment<T>{\n                    difference[index],\n\
    \                    difference[(index + 1) % difference.size()]\n           \
    \     },\n                origin\n            )\n        );\n    }\n    return\
    \ result;\n}\n\n}  // namespace geometry\n}  // namespace m1une\n\n\n#line 5 \"\
    verify/geometry/convex_decomposition.test.cpp\"\n\n#line 13 \"verify/geometry/convex_decomposition.test.cpp\"\
    \n\n#line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line 6 \"utilities/fast_io.hpp\"\
    \n#include <cerrno>\n#include <charconv>\n#line 9 \"utilities/fast_io.hpp\"\n\
    #include <cstdio>\n#include <cstdlib>\n#line 12 \"utilities/fast_io.hpp\"\n#include\
    \ <cstring>\n#line 15 \"utilities/fast_io.hpp\"\n#include <sys/stat.h>\n#line\
    \ 18 \"utilities/fast_io.hpp\"\n#include <unistd.h>\n#line 20 \"utilities/fast_io.hpp\"\
    \n\nnamespace m1une {\nnamespace utilities {\n\nstruct FastOutput;\n\nnamespace\
    \ internal {\n\n// Shared with the convenience helpers in template.hpp.\ninline\
    \ FastOutput* standard_output_instance = nullptr;\n\n// Detect std::begin(x),\
    \ std::end(x).\ntemplate <class T, class = void>\nstruct is_range : std::false_type\
    \ {};\n\ntemplate <class T>\nstruct is_range<T, std::void_t<\n    decltype(std::begin(std::declval<T&>())),\n\
    \    decltype(std::end(std::declval<T&>()))\n>> : std::true_type {};\n\ntemplate\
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
    \ m1une\n\n\n#line 15 \"verify/geometry/convex_decomposition.test.cpp\"\n\nnamespace\
    \ {\n\nusing namespace m1une::geometry;\nusing P = Point<long long>;\n\nstd::vector<P>\
    \ points_from_indices(\n    const std::vector<P>& polygon,\n    const std::vector<int>&\
    \ indices\n) {\n    std::vector<P> result;\n    result.reserve(indices.size());\n\
    \    for (const int index : indices) result.push_back(polygon[index]);\n    return\
    \ result;\n}\n\nstd::vector<int> canonical_cycle(std::vector<int> cycle) {\n \
    \   const auto start = std::min_element(cycle.begin(), cycle.end());\n    std::rotate(cycle.begin(),\
    \ start, cycle.end());\n    return cycle;\n}\n\nint brute_minimum_decomposition(\n\
    \    const std::vector<P>& polygon,\n    std::vector<int> region,\n    std::map<std::vector<int>,\
    \ int>& memo\n) {\n    region = canonical_cycle(std::move(region));\n    const\
    \ auto found = memo.find(region);\n    if (found != memo.end()) return found->second;\n\
    \n    const std::vector<P> points = points_from_indices(polygon, region);\n  \
    \  if (is_convex_polygon(points)) return memo[region] = 1;\n\n    const int size\
    \ = static_cast<int>(region.size());\n    int answer = std::numeric_limits<int>::max()\
    \ / 4;\n    for (int first = 0; first < size; ++first) {\n        for (int last\
    \ = first + 2; last < size; ++last) {\n            if (first == 0 && last + 1\
    \ == size) continue;\n\n            std::vector<int> left;\n            for (int\
    \ index = first; index <= last; ++index) {\n                left.push_back(region[index]);\n\
    \            }\n            std::vector<int> right;\n            for (int index\
    \ = last; index < size; ++index) {\n                right.push_back(region[index]);\n\
    \            }\n            for (int index = 0; index <= first; ++index) {\n \
    \               right.push_back(region[index]);\n            }\n\n           \
    \ const std::vector<P> left_points =\n                points_from_indices(polygon,\
    \ left);\n            const std::vector<P> right_points =\n                points_from_indices(polygon,\
    \ right);\n            if (\n                polygon_area2(left_points) <= 0 ||\n\
    \                polygon_area2(right_points) <= 0 ||\n                !is_simple_polygon(left_points)\
    \ ||\n                !is_simple_polygon(right_points)\n            ) {\n    \
    \            continue;\n            }\n            answer = std::min(\n      \
    \          answer,\n                brute_minimum_decomposition(polygon, left,\
    \ memo) +\n                    brute_minimum_decomposition(polygon, right, memo)\n\
    \            );\n        }\n    }\n    assert(answer < std::numeric_limits<int>::max()\
    \ / 4);\n    return memo[region] = answer;\n}\n\nint brute_minimum_decomposition(const\
    \ std::vector<P>& polygon) {\n    std::vector<int> indices(polygon.size());\n\
    \    std::iota(indices.begin(), indices.end(), 0);\n    std::map<std::vector<int>,\
    \ int> memo;\n    return brute_minimum_decomposition(polygon, indices, memo);\n\
    }\n\nvoid assert_valid_decomposition(\n    const std::vector<P>& polygon,\n  \
    \  const std::vector<std::vector<P>>& decomposition\n) {\n    assert(!decomposition.empty());\n\
    \    long double area_sum = 0;\n    std::vector<Point<long double>> floating_polygon;\n\
    \    floating_polygon.reserve(polygon.size());\n    for (const P& point : polygon)\
    \ floating_polygon.emplace_back(point);\n\n    for (const auto& part : decomposition)\
    \ {\n        assert(part.size() >= 3);\n        assert(polygon_area2(part) > 0);\n\
    \        assert(is_convex_polygon(part));\n        area_sum += polygon_area(part);\n\
    \        for (const P& point : part) {\n            assert(\n                point_in_polygon(polygon,\
    \ point) != PointInPolygon::Outside\n            );\n        }\n        for (std::size_t\
    \ index = 0; index < part.size(); ++index) {\n            const P& first = part[index];\n\
    \            const P& second = part[(index + 1) % part.size()];\n            const\
    \ Point<long double> midpoint(\n                (\n                    static_cast<long\
    \ double>(first.x) +\n                    static_cast<long double>(second.x)\n\
    \                ) / 2,\n                (\n                    static_cast<long\
    \ double>(first.y) +\n                    static_cast<long double>(second.y)\n\
    \                ) / 2\n            );\n            assert(\n                point_in_polygon(floating_polygon,\
    \ midpoint) !=\n                PointInPolygon::Outside\n            );\n    \
    \    }\n    }\n    assert(std::fabs(area_sum - polygon_area(polygon)) <= 1e-9L);\n\
    }\n\nvoid test_predicate_width_selection() {\n    using PredicateWidth =\n   \
    \     convex_decomposition_detail::ExactPredicateWidth;\n    auto selected_for\
    \ = [](long long coordinate) {\n        std::vector<P> points;\n        points.emplace_back(coordinate,\
    \ 0);\n        return convex_decomposition_detail::select_exact_predicate_width(\n\
    \            points\n        );\n    };\n\n    assert(selected_for(1LL << 29)\
    \ == PredicateWidth::Int128);\n    assert(selected_for(1LL << 30) == PredicateWidth::Int256);\n\
    \    assert(selected_for(1LL << 61) == PredicateWidth::Int256);\n    assert(selected_for(1LL\
    \ << 62) == PredicateWidth::Int512);\n    assert(\n        selected_for(std::numeric_limits<long\
    \ long>::min()) ==\n        PredicateWidth::Int512\n    );\n}\n\nvoid test_fixed()\
    \ {\n    std::vector<P> convex;\n    convex.emplace_back(0, 0);\n    convex.emplace_back(5,\
    \ 0);\n    convex.emplace_back(6, 3);\n    convex.emplace_back(2, 5);\n    convex.emplace_back(-1,\
    \ 2);\n    const auto convex_fast = convex_decomposition(convex);\n    const auto\
    \ convex_exact = minimum_convex_decomposition(convex);\n    assert(convex_fast.has_value()\
    \ && convex_fast->size() == 1);\n    assert(convex_exact.has_value() && convex_exact->size()\
    \ == 1);\n\n    std::vector<P> l_shape;\n    l_shape.emplace_back(0, 0);\n   \
    \ l_shape.emplace_back(5, 0);\n    l_shape.emplace_back(5, 2);\n    l_shape.emplace_back(2,\
    \ 2);\n    l_shape.emplace_back(2, 5);\n    l_shape.emplace_back(0, 5);\n    const\
    \ auto l_fast = convex_decomposition(l_shape);\n    const auto l_exact = minimum_convex_decomposition(l_shape);\n\
    \    assert(l_fast.has_value());\n    assert(l_exact.has_value() && l_exact->size()\
    \ == 2);\n    assert_valid_decomposition(l_shape, *l_fast);\n    assert_valid_decomposition(l_shape,\
    \ *l_exact);\n\n    std::vector<P> reconstruction_regression;\n    reconstruction_regression.emplace_back(50,\
    \ 0);\n    reconstruction_regression.emplace_back(12, 16);\n    reconstruction_regression.emplace_back(-2,\
    \ 10);\n    reconstruction_regression.emplace_back(-45, 20);\n    reconstruction_regression.emplace_back(-9,\
    \ -5);\n    reconstruction_regression.emplace_back(-8, -40);\n    reconstruction_regression.emplace_back(14,\
    \ -14);\n    const auto reconstructed =\n        minimum_convex_decomposition(reconstruction_regression);\n\
    \    assert(reconstructed.has_value() && reconstructed->size() == 3);\n    assert_valid_decomposition(reconstruction_regression,\
    \ *reconstructed);\n    using PredicateWidth =\n        convex_decomposition_detail::ExactPredicateWidth;\n\
    \    assert(\n        convex_decomposition_detail::select_exact_predicate_width(\n\
    \            reconstruction_regression\n        ) == PredicateWidth::Int128\n\
    \    );\n\n    std::reverse(l_shape.begin(), l_shape.end());\n    l_shape.push_back(l_shape.front());\n\
    \    const auto clockwise = minimum_convex_decomposition(l_shape);\n    assert(clockwise.has_value()\
    \ && clockwise->size() == 2);\n\n    std::vector<P> redundant;\n    redundant.emplace_back(0,\
    \ 0);\n    redundant.emplace_back(2, 0);\n    redundant.emplace_back(4, 0);\n\
    \    redundant.emplace_back(4, 3);\n    redundant.emplace_back(0, 3);\n    redundant.emplace_back(0,\
    \ 0);\n    const auto cleaned = minimum_convex_decomposition(redundant);\n   \
    \ assert(cleaned.has_value() && cleaned->size() == 1);\n\n    std::vector<P> bow_tie;\n\
    \    bow_tie.emplace_back(0, 0);\n    bow_tie.emplace_back(4, 4);\n    bow_tie.emplace_back(0,\
    \ 4);\n    bow_tie.emplace_back(4, 0);\n    assert(!convex_decomposition(bow_tie).has_value());\n\
    \    assert(!minimum_convex_decomposition(bow_tie).has_value());\n\n    std::vector<Point<double>>\
    \ floating;\n    floating.emplace_back(0.0, 0.0);\n    floating.emplace_back(5.0,\
    \ 0.0);\n    floating.emplace_back(5.0, 2.0);\n    floating.emplace_back(2.0,\
    \ 2.0);\n    floating.emplace_back(2.0, 5.0);\n    floating.emplace_back(0.0,\
    \ 5.0);\n    const auto floating_exact = minimum_convex_decomposition(floating);\n\
    \    assert(floating_exact.has_value() && floating_exact->size() == 2);\n\n  \
    \  constexpr long long medium_shift = 1'000'000'000'000'000'000LL;\n    std::vector<P>\
    \ medium_translated = reconstruction_regression;\n    for (P& point : medium_translated)\
    \ {\n        point.x += medium_shift;\n        point.y += medium_shift;\n    }\n\
    \    assert(\n        convex_decomposition_detail::select_exact_predicate_width(\n\
    \            medium_translated\n        ) == PredicateWidth::Int256\n    );\n\
    \    const auto medium_exact =\n        minimum_convex_decomposition(medium_translated);\n\
    \    assert(medium_exact.has_value());\n    assert(medium_exact->size() == reconstructed->size());\n\
    \    assert_valid_decomposition(medium_translated, *medium_exact);\n\n    constexpr\
    \ long long shift = 8'000'000'000'000'000'000LL;\n    std::vector<P> translated\
    \ = reconstruction_regression;\n    for (P& point : translated) {\n        point.x\
    \ += shift;\n        point.y += shift;\n    }\n    const auto translated_exact\
    \ = minimum_convex_decomposition(translated);\n    assert(\n        convex_decomposition_detail::select_exact_predicate_width(\n\
    \            translated\n        ) == PredicateWidth::Int512\n    );\n    assert(translated_exact.has_value());\n\
    \    assert(translated_exact->size() == reconstructed->size());\n    assert_valid_decomposition(translated,\
    \ *translated_exact);\n}\n\nvoid test_exhaustive_small_polygons() {\n    std::vector<P>\
    \ point_set;\n    point_set.emplace_back(-5, -1);\n    point_set.emplace_back(-3,\
    \ 5);\n    point_set.emplace_back(-1, 1);\n    point_set.emplace_back(1, -5);\n\
    \    point_set.emplace_back(2, 3);\n    point_set.emplace_back(5, 1);\n\n    std::vector<int>\
    \ permutation(point_set.size());\n    std::iota(permutation.begin(), permutation.end(),\
    \ 0);\n    int checked = 0;\n    do {\n        if (permutation.front() != 0) continue;\n\
    \        std::vector<P> polygon;\n        polygon.reserve(point_set.size());\n\
    \        for (const int index : permutation) {\n            polygon.push_back(point_set[index]);\n\
    \        }\n        if (polygon_area2(polygon) <= 0 || !is_simple_polygon(polygon))\
    \ {\n            continue;\n        }\n\n        const int expected = brute_minimum_decomposition(polygon);\n\
    \        const auto exact = minimum_convex_decomposition(polygon);\n        const\
    \ auto fast = convex_decomposition(polygon);\n        assert(exact.has_value());\n\
    \        assert(fast.has_value());\n        assert(static_cast<int>(exact->size())\
    \ == expected);\n        assert(fast->size() <= 4 * exact->size());\n        assert_valid_decomposition(polygon,\
    \ *exact);\n        assert_valid_decomposition(polygon, *fast);\n        ++checked;\n\
    \    } while (std::next_permutation(permutation.begin(), permutation.end()));\n\
    \    assert(checked >= 1);\n}\n\nvoid test_random_radial_polygons() {\n    std::vector<P>\
    \ directions;\n    directions.emplace_back(10, 0);\n    directions.emplace_back(6,\
    \ 8);\n    directions.emplace_back(-2, 10);\n    directions.emplace_back(-9, 4);\n\
    \    directions.emplace_back(-9, -5);\n    directions.emplace_back(-2, -10);\n\
    \n    unsigned long long state = 0x9e3779b97f4a7c15ULL;\n    auto random = [&state]()\
    \ {\n        state ^= state << 7;\n        state ^= state >> 9;\n        return\
    \ state;\n    };\n    for (int trial = 0; trial < 500; ++trial) {\n        std::vector<P>\
    \ polygon;\n        for (const P& direction : directions) {\n            const\
    \ long long radius =\n                1 + static_cast<long long>(random() % 5);\n\
    \            polygon.emplace_back(\n                direction.x * radius,\n  \
    \              direction.y * radius\n            );\n        }\n        assert(polygon_area2(polygon)\
    \ > 0);\n        assert(is_simple_polygon(polygon));\n\n        const int expected\
    \ = brute_minimum_decomposition(polygon);\n        const auto exact = minimum_convex_decomposition(polygon);\n\
    \        const auto fast = convex_decomposition(polygon);\n        assert(exact.has_value());\n\
    \        assert(fast.has_value());\n        assert(static_cast<int>(exact->size())\
    \ == expected);\n        assert(fast->size() <= 4 * exact->size());\n        assert_valid_decomposition(polygon,\
    \ *exact);\n        assert_valid_decomposition(polygon, *fast);\n    }\n}\n\n\
    void test_reflex_sensitive_reduction() {\n    std::vector<P> polygon;\n    polygon.emplace_back(10,\
    \ 0);\n    polygon.emplace_back(8, 6);\n    polygon.emplace_back(3, 10);\n   \
    \ polygon.emplace_back(0, 0);\n    polygon.emplace_back(-8, 6);\n    polygon.emplace_back(-10,\
    \ 0);\n    polygon.emplace_back(-8, -6);\n    polygon.emplace_back(-3, -10);\n\
    \    polygon.emplace_back(3, -10);\n    polygon.emplace_back(8, -6);\n    assert(polygon_area2(polygon)\
    \ > 0);\n    assert(is_simple_polygon(polygon));\n\n    int reflex_count = 0;\n\
    \    for (std::size_t index = 0; index < polygon.size(); ++index) {\n        if\
    \ (\n            orientation(\n                polygon[(index + polygon.size()\
    \ - 1) % polygon.size()],\n                polygon[index],\n                polygon[(index\
    \ + 1) % polygon.size()]\n            ) < 0\n        ) {\n            ++reflex_count;\n\
    \        }\n    }\n    assert(reflex_count == 1);\n    assert(\n        polygon.size()\
    \ >\n        static_cast<std::size_t>(reflex_count * reflex_count)\n    );\n\n\
    \    const auto exact = minimum_convex_decomposition(polygon);\n    assert(exact.has_value()\
    \ && exact->size() == 2);\n    assert_valid_decomposition(polygon, *exact);\n\n\
    \    std::vector<P> two_reflex;\n    two_reflex.emplace_back(10, 0);\n    two_reflex.emplace_back(8,\
    \ 5);\n    two_reflex.emplace_back(1, 2);\n    two_reflex.emplace_back(0, 10);\n\
    \    two_reflex.emplace_back(-5, 8);\n    two_reflex.emplace_back(-8, 5);\n  \
    \  two_reflex.emplace_back(-10, 0);\n    two_reflex.emplace_back(-8, -5);\n  \
    \  two_reflex.emplace_back(-1, -2);\n    two_reflex.emplace_back(0, -10);\n  \
    \  two_reflex.emplace_back(5, -8);\n    two_reflex.emplace_back(8, -5);\n    assert(is_simple_polygon(two_reflex));\n\
    \    int second_reflex_count = 0;\n    for (std::size_t index = 0; index < two_reflex.size();\
    \ ++index) {\n        if (\n            orientation(\n                two_reflex[\n\
    \                    (index + two_reflex.size() - 1) % two_reflex.size()\n   \
    \             ],\n                two_reflex[index],\n                two_reflex[(index\
    \ + 1) % two_reflex.size()]\n            ) < 0\n        ) {\n            ++second_reflex_count;\n\
    \        }\n    }\n    assert(second_reflex_count == 2);\n    assert(\n      \
    \  two_reflex.size() >\n        static_cast<std::size_t>(\n            second_reflex_count\
    \ * second_reflex_count\n        )\n    );\n\n    convex_decomposition_detail::KeilSnoeyinkDecomposition<\n\
    \        long long, __int128_t\n    > direct_solver(two_reflex, 1e-12L);\n   \
    \ const auto direct_diagonals = direct_solver.run();\n    const auto reduced_solution\
    \ =\n        minimum_convex_decomposition(two_reflex);\n    assert(direct_diagonals.has_value());\n\
    \    assert(reduced_solution.has_value());\n    assert(reduced_solution->size()\
    \ == direct_diagonals->size() + 1);\n    assert_valid_decomposition(two_reflex,\
    \ *reduced_solution);\n}\n\n}  // namespace\n\nint main() {\n    test_predicate_width_selection();\n\
    \    test_fixed();\n    test_exhaustive_small_polygons();\n    test_random_radial_polygons();\n\
    \    test_reflex_sensitive_reduction();\n\n    m1une::utilities::FastInput fast_input;\n\
    \    m1une::utilities::FastOutput fast_output;\n    int size;\n    fast_input\
    \ >> size;\n    std::vector<P> polygon(size);\n    for (P& point : polygon) fast_input\
    \ >> point.x >> point.y;\n    fast_output << (is_convex_polygon(polygon) ? 1 :\
    \ 0) << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_3_B\"\
    \n\n#include \"../../geometry/convex_decomposition.hpp\"\n#include \"../../geometry/convex_polygon.hpp\"\
    \n\n#include <algorithm>\n#include <cassert>\n#include <cmath>\n#include <limits>\n\
    #include <map>\n#include <numeric>\n#include <vector>\n\n#include \"../../utilities/fast_io.hpp\"\
    \n\nnamespace {\n\nusing namespace m1une::geometry;\nusing P = Point<long long>;\n\
    \nstd::vector<P> points_from_indices(\n    const std::vector<P>& polygon,\n  \
    \  const std::vector<int>& indices\n) {\n    std::vector<P> result;\n    result.reserve(indices.size());\n\
    \    for (const int index : indices) result.push_back(polygon[index]);\n    return\
    \ result;\n}\n\nstd::vector<int> canonical_cycle(std::vector<int> cycle) {\n \
    \   const auto start = std::min_element(cycle.begin(), cycle.end());\n    std::rotate(cycle.begin(),\
    \ start, cycle.end());\n    return cycle;\n}\n\nint brute_minimum_decomposition(\n\
    \    const std::vector<P>& polygon,\n    std::vector<int> region,\n    std::map<std::vector<int>,\
    \ int>& memo\n) {\n    region = canonical_cycle(std::move(region));\n    const\
    \ auto found = memo.find(region);\n    if (found != memo.end()) return found->second;\n\
    \n    const std::vector<P> points = points_from_indices(polygon, region);\n  \
    \  if (is_convex_polygon(points)) return memo[region] = 1;\n\n    const int size\
    \ = static_cast<int>(region.size());\n    int answer = std::numeric_limits<int>::max()\
    \ / 4;\n    for (int first = 0; first < size; ++first) {\n        for (int last\
    \ = first + 2; last < size; ++last) {\n            if (first == 0 && last + 1\
    \ == size) continue;\n\n            std::vector<int> left;\n            for (int\
    \ index = first; index <= last; ++index) {\n                left.push_back(region[index]);\n\
    \            }\n            std::vector<int> right;\n            for (int index\
    \ = last; index < size; ++index) {\n                right.push_back(region[index]);\n\
    \            }\n            for (int index = 0; index <= first; ++index) {\n \
    \               right.push_back(region[index]);\n            }\n\n           \
    \ const std::vector<P> left_points =\n                points_from_indices(polygon,\
    \ left);\n            const std::vector<P> right_points =\n                points_from_indices(polygon,\
    \ right);\n            if (\n                polygon_area2(left_points) <= 0 ||\n\
    \                polygon_area2(right_points) <= 0 ||\n                !is_simple_polygon(left_points)\
    \ ||\n                !is_simple_polygon(right_points)\n            ) {\n    \
    \            continue;\n            }\n            answer = std::min(\n      \
    \          answer,\n                brute_minimum_decomposition(polygon, left,\
    \ memo) +\n                    brute_minimum_decomposition(polygon, right, memo)\n\
    \            );\n        }\n    }\n    assert(answer < std::numeric_limits<int>::max()\
    \ / 4);\n    return memo[region] = answer;\n}\n\nint brute_minimum_decomposition(const\
    \ std::vector<P>& polygon) {\n    std::vector<int> indices(polygon.size());\n\
    \    std::iota(indices.begin(), indices.end(), 0);\n    std::map<std::vector<int>,\
    \ int> memo;\n    return brute_minimum_decomposition(polygon, indices, memo);\n\
    }\n\nvoid assert_valid_decomposition(\n    const std::vector<P>& polygon,\n  \
    \  const std::vector<std::vector<P>>& decomposition\n) {\n    assert(!decomposition.empty());\n\
    \    long double area_sum = 0;\n    std::vector<Point<long double>> floating_polygon;\n\
    \    floating_polygon.reserve(polygon.size());\n    for (const P& point : polygon)\
    \ floating_polygon.emplace_back(point);\n\n    for (const auto& part : decomposition)\
    \ {\n        assert(part.size() >= 3);\n        assert(polygon_area2(part) > 0);\n\
    \        assert(is_convex_polygon(part));\n        area_sum += polygon_area(part);\n\
    \        for (const P& point : part) {\n            assert(\n                point_in_polygon(polygon,\
    \ point) != PointInPolygon::Outside\n            );\n        }\n        for (std::size_t\
    \ index = 0; index < part.size(); ++index) {\n            const P& first = part[index];\n\
    \            const P& second = part[(index + 1) % part.size()];\n            const\
    \ Point<long double> midpoint(\n                (\n                    static_cast<long\
    \ double>(first.x) +\n                    static_cast<long double>(second.x)\n\
    \                ) / 2,\n                (\n                    static_cast<long\
    \ double>(first.y) +\n                    static_cast<long double>(second.y)\n\
    \                ) / 2\n            );\n            assert(\n                point_in_polygon(floating_polygon,\
    \ midpoint) !=\n                PointInPolygon::Outside\n            );\n    \
    \    }\n    }\n    assert(std::fabs(area_sum - polygon_area(polygon)) <= 1e-9L);\n\
    }\n\nvoid test_predicate_width_selection() {\n    using PredicateWidth =\n   \
    \     convex_decomposition_detail::ExactPredicateWidth;\n    auto selected_for\
    \ = [](long long coordinate) {\n        std::vector<P> points;\n        points.emplace_back(coordinate,\
    \ 0);\n        return convex_decomposition_detail::select_exact_predicate_width(\n\
    \            points\n        );\n    };\n\n    assert(selected_for(1LL << 29)\
    \ == PredicateWidth::Int128);\n    assert(selected_for(1LL << 30) == PredicateWidth::Int256);\n\
    \    assert(selected_for(1LL << 61) == PredicateWidth::Int256);\n    assert(selected_for(1LL\
    \ << 62) == PredicateWidth::Int512);\n    assert(\n        selected_for(std::numeric_limits<long\
    \ long>::min()) ==\n        PredicateWidth::Int512\n    );\n}\n\nvoid test_fixed()\
    \ {\n    std::vector<P> convex;\n    convex.emplace_back(0, 0);\n    convex.emplace_back(5,\
    \ 0);\n    convex.emplace_back(6, 3);\n    convex.emplace_back(2, 5);\n    convex.emplace_back(-1,\
    \ 2);\n    const auto convex_fast = convex_decomposition(convex);\n    const auto\
    \ convex_exact = minimum_convex_decomposition(convex);\n    assert(convex_fast.has_value()\
    \ && convex_fast->size() == 1);\n    assert(convex_exact.has_value() && convex_exact->size()\
    \ == 1);\n\n    std::vector<P> l_shape;\n    l_shape.emplace_back(0, 0);\n   \
    \ l_shape.emplace_back(5, 0);\n    l_shape.emplace_back(5, 2);\n    l_shape.emplace_back(2,\
    \ 2);\n    l_shape.emplace_back(2, 5);\n    l_shape.emplace_back(0, 5);\n    const\
    \ auto l_fast = convex_decomposition(l_shape);\n    const auto l_exact = minimum_convex_decomposition(l_shape);\n\
    \    assert(l_fast.has_value());\n    assert(l_exact.has_value() && l_exact->size()\
    \ == 2);\n    assert_valid_decomposition(l_shape, *l_fast);\n    assert_valid_decomposition(l_shape,\
    \ *l_exact);\n\n    std::vector<P> reconstruction_regression;\n    reconstruction_regression.emplace_back(50,\
    \ 0);\n    reconstruction_regression.emplace_back(12, 16);\n    reconstruction_regression.emplace_back(-2,\
    \ 10);\n    reconstruction_regression.emplace_back(-45, 20);\n    reconstruction_regression.emplace_back(-9,\
    \ -5);\n    reconstruction_regression.emplace_back(-8, -40);\n    reconstruction_regression.emplace_back(14,\
    \ -14);\n    const auto reconstructed =\n        minimum_convex_decomposition(reconstruction_regression);\n\
    \    assert(reconstructed.has_value() && reconstructed->size() == 3);\n    assert_valid_decomposition(reconstruction_regression,\
    \ *reconstructed);\n    using PredicateWidth =\n        convex_decomposition_detail::ExactPredicateWidth;\n\
    \    assert(\n        convex_decomposition_detail::select_exact_predicate_width(\n\
    \            reconstruction_regression\n        ) == PredicateWidth::Int128\n\
    \    );\n\n    std::reverse(l_shape.begin(), l_shape.end());\n    l_shape.push_back(l_shape.front());\n\
    \    const auto clockwise = minimum_convex_decomposition(l_shape);\n    assert(clockwise.has_value()\
    \ && clockwise->size() == 2);\n\n    std::vector<P> redundant;\n    redundant.emplace_back(0,\
    \ 0);\n    redundant.emplace_back(2, 0);\n    redundant.emplace_back(4, 0);\n\
    \    redundant.emplace_back(4, 3);\n    redundant.emplace_back(0, 3);\n    redundant.emplace_back(0,\
    \ 0);\n    const auto cleaned = minimum_convex_decomposition(redundant);\n   \
    \ assert(cleaned.has_value() && cleaned->size() == 1);\n\n    std::vector<P> bow_tie;\n\
    \    bow_tie.emplace_back(0, 0);\n    bow_tie.emplace_back(4, 4);\n    bow_tie.emplace_back(0,\
    \ 4);\n    bow_tie.emplace_back(4, 0);\n    assert(!convex_decomposition(bow_tie).has_value());\n\
    \    assert(!minimum_convex_decomposition(bow_tie).has_value());\n\n    std::vector<Point<double>>\
    \ floating;\n    floating.emplace_back(0.0, 0.0);\n    floating.emplace_back(5.0,\
    \ 0.0);\n    floating.emplace_back(5.0, 2.0);\n    floating.emplace_back(2.0,\
    \ 2.0);\n    floating.emplace_back(2.0, 5.0);\n    floating.emplace_back(0.0,\
    \ 5.0);\n    const auto floating_exact = minimum_convex_decomposition(floating);\n\
    \    assert(floating_exact.has_value() && floating_exact->size() == 2);\n\n  \
    \  constexpr long long medium_shift = 1'000'000'000'000'000'000LL;\n    std::vector<P>\
    \ medium_translated = reconstruction_regression;\n    for (P& point : medium_translated)\
    \ {\n        point.x += medium_shift;\n        point.y += medium_shift;\n    }\n\
    \    assert(\n        convex_decomposition_detail::select_exact_predicate_width(\n\
    \            medium_translated\n        ) == PredicateWidth::Int256\n    );\n\
    \    const auto medium_exact =\n        minimum_convex_decomposition(medium_translated);\n\
    \    assert(medium_exact.has_value());\n    assert(medium_exact->size() == reconstructed->size());\n\
    \    assert_valid_decomposition(medium_translated, *medium_exact);\n\n    constexpr\
    \ long long shift = 8'000'000'000'000'000'000LL;\n    std::vector<P> translated\
    \ = reconstruction_regression;\n    for (P& point : translated) {\n        point.x\
    \ += shift;\n        point.y += shift;\n    }\n    const auto translated_exact\
    \ = minimum_convex_decomposition(translated);\n    assert(\n        convex_decomposition_detail::select_exact_predicate_width(\n\
    \            translated\n        ) == PredicateWidth::Int512\n    );\n    assert(translated_exact.has_value());\n\
    \    assert(translated_exact->size() == reconstructed->size());\n    assert_valid_decomposition(translated,\
    \ *translated_exact);\n}\n\nvoid test_exhaustive_small_polygons() {\n    std::vector<P>\
    \ point_set;\n    point_set.emplace_back(-5, -1);\n    point_set.emplace_back(-3,\
    \ 5);\n    point_set.emplace_back(-1, 1);\n    point_set.emplace_back(1, -5);\n\
    \    point_set.emplace_back(2, 3);\n    point_set.emplace_back(5, 1);\n\n    std::vector<int>\
    \ permutation(point_set.size());\n    std::iota(permutation.begin(), permutation.end(),\
    \ 0);\n    int checked = 0;\n    do {\n        if (permutation.front() != 0) continue;\n\
    \        std::vector<P> polygon;\n        polygon.reserve(point_set.size());\n\
    \        for (const int index : permutation) {\n            polygon.push_back(point_set[index]);\n\
    \        }\n        if (polygon_area2(polygon) <= 0 || !is_simple_polygon(polygon))\
    \ {\n            continue;\n        }\n\n        const int expected = brute_minimum_decomposition(polygon);\n\
    \        const auto exact = minimum_convex_decomposition(polygon);\n        const\
    \ auto fast = convex_decomposition(polygon);\n        assert(exact.has_value());\n\
    \        assert(fast.has_value());\n        assert(static_cast<int>(exact->size())\
    \ == expected);\n        assert(fast->size() <= 4 * exact->size());\n        assert_valid_decomposition(polygon,\
    \ *exact);\n        assert_valid_decomposition(polygon, *fast);\n        ++checked;\n\
    \    } while (std::next_permutation(permutation.begin(), permutation.end()));\n\
    \    assert(checked >= 1);\n}\n\nvoid test_random_radial_polygons() {\n    std::vector<P>\
    \ directions;\n    directions.emplace_back(10, 0);\n    directions.emplace_back(6,\
    \ 8);\n    directions.emplace_back(-2, 10);\n    directions.emplace_back(-9, 4);\n\
    \    directions.emplace_back(-9, -5);\n    directions.emplace_back(-2, -10);\n\
    \n    unsigned long long state = 0x9e3779b97f4a7c15ULL;\n    auto random = [&state]()\
    \ {\n        state ^= state << 7;\n        state ^= state >> 9;\n        return\
    \ state;\n    };\n    for (int trial = 0; trial < 500; ++trial) {\n        std::vector<P>\
    \ polygon;\n        for (const P& direction : directions) {\n            const\
    \ long long radius =\n                1 + static_cast<long long>(random() % 5);\n\
    \            polygon.emplace_back(\n                direction.x * radius,\n  \
    \              direction.y * radius\n            );\n        }\n        assert(polygon_area2(polygon)\
    \ > 0);\n        assert(is_simple_polygon(polygon));\n\n        const int expected\
    \ = brute_minimum_decomposition(polygon);\n        const auto exact = minimum_convex_decomposition(polygon);\n\
    \        const auto fast = convex_decomposition(polygon);\n        assert(exact.has_value());\n\
    \        assert(fast.has_value());\n        assert(static_cast<int>(exact->size())\
    \ == expected);\n        assert(fast->size() <= 4 * exact->size());\n        assert_valid_decomposition(polygon,\
    \ *exact);\n        assert_valid_decomposition(polygon, *fast);\n    }\n}\n\n\
    void test_reflex_sensitive_reduction() {\n    std::vector<P> polygon;\n    polygon.emplace_back(10,\
    \ 0);\n    polygon.emplace_back(8, 6);\n    polygon.emplace_back(3, 10);\n   \
    \ polygon.emplace_back(0, 0);\n    polygon.emplace_back(-8, 6);\n    polygon.emplace_back(-10,\
    \ 0);\n    polygon.emplace_back(-8, -6);\n    polygon.emplace_back(-3, -10);\n\
    \    polygon.emplace_back(3, -10);\n    polygon.emplace_back(8, -6);\n    assert(polygon_area2(polygon)\
    \ > 0);\n    assert(is_simple_polygon(polygon));\n\n    int reflex_count = 0;\n\
    \    for (std::size_t index = 0; index < polygon.size(); ++index) {\n        if\
    \ (\n            orientation(\n                polygon[(index + polygon.size()\
    \ - 1) % polygon.size()],\n                polygon[index],\n                polygon[(index\
    \ + 1) % polygon.size()]\n            ) < 0\n        ) {\n            ++reflex_count;\n\
    \        }\n    }\n    assert(reflex_count == 1);\n    assert(\n        polygon.size()\
    \ >\n        static_cast<std::size_t>(reflex_count * reflex_count)\n    );\n\n\
    \    const auto exact = minimum_convex_decomposition(polygon);\n    assert(exact.has_value()\
    \ && exact->size() == 2);\n    assert_valid_decomposition(polygon, *exact);\n\n\
    \    std::vector<P> two_reflex;\n    two_reflex.emplace_back(10, 0);\n    two_reflex.emplace_back(8,\
    \ 5);\n    two_reflex.emplace_back(1, 2);\n    two_reflex.emplace_back(0, 10);\n\
    \    two_reflex.emplace_back(-5, 8);\n    two_reflex.emplace_back(-8, 5);\n  \
    \  two_reflex.emplace_back(-10, 0);\n    two_reflex.emplace_back(-8, -5);\n  \
    \  two_reflex.emplace_back(-1, -2);\n    two_reflex.emplace_back(0, -10);\n  \
    \  two_reflex.emplace_back(5, -8);\n    two_reflex.emplace_back(8, -5);\n    assert(is_simple_polygon(two_reflex));\n\
    \    int second_reflex_count = 0;\n    for (std::size_t index = 0; index < two_reflex.size();\
    \ ++index) {\n        if (\n            orientation(\n                two_reflex[\n\
    \                    (index + two_reflex.size() - 1) % two_reflex.size()\n   \
    \             ],\n                two_reflex[index],\n                two_reflex[(index\
    \ + 1) % two_reflex.size()]\n            ) < 0\n        ) {\n            ++second_reflex_count;\n\
    \        }\n    }\n    assert(second_reflex_count == 2);\n    assert(\n      \
    \  two_reflex.size() >\n        static_cast<std::size_t>(\n            second_reflex_count\
    \ * second_reflex_count\n        )\n    );\n\n    convex_decomposition_detail::KeilSnoeyinkDecomposition<\n\
    \        long long, __int128_t\n    > direct_solver(two_reflex, 1e-12L);\n   \
    \ const auto direct_diagonals = direct_solver.run();\n    const auto reduced_solution\
    \ =\n        minimum_convex_decomposition(two_reflex);\n    assert(direct_diagonals.has_value());\n\
    \    assert(reduced_solution.has_value());\n    assert(reduced_solution->size()\
    \ == direct_diagonals->size() + 1);\n    assert_valid_decomposition(two_reflex,\
    \ *reduced_solution);\n}\n\n}  // namespace\n\nint main() {\n    test_predicate_width_selection();\n\
    \    test_fixed();\n    test_exhaustive_small_polygons();\n    test_random_radial_polygons();\n\
    \    test_reflex_sensitive_reduction();\n\n    m1une::utilities::FastInput fast_input;\n\
    \    m1une::utilities::FastOutput fast_output;\n    int size;\n    fast_input\
    \ >> size;\n    std::vector<P> polygon(size);\n    for (P& point : polygon) fast_input\
    \ >> point.x >> point.y;\n    fast_output << (is_convex_polygon(polygon) ? 1 :\
    \ 0) << '\\n';\n}\n"
  dependsOn:
  - geometry/convex_decomposition.hpp
  - utilities/int256.hpp
  - utilities/detail/fixed_int.hpp
  - utilities/int512.hpp
  - geometry/polygon.hpp
  - geometry/circle.hpp
  - geometry/linear.hpp
  - geometry/point.hpp
  - geometry/detail/floating_predicate.hpp
  - geometry/convex_polygon.hpp
  - geometry/convex_hull.hpp
  - geometry/half_plane_intersection.hpp
  - geometry/minkowski_sum.hpp
  - geometry/detail/convex_polygon_normalize.hpp
  - geometry/point.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/geometry/convex_decomposition.test.cpp
  requiredBy: []
  timestamp: '2026-12-25 01:10:31+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/geometry/convex_decomposition.test.cpp
layout: document
redirect_from:
- /verify/verify/geometry/convex_decomposition.test.cpp
- /verify/verify/geometry/convex_decomposition.test.cpp.html
title: verify/geometry/convex_decomposition.test.cpp
---
