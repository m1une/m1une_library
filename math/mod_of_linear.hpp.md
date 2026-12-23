---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: math/generalized_floor_sum.hpp
    title: Generalized Floor Sum
  - icon: ':heavy_check_mark:'
    path: math/number_theory.hpp
    title: Number Theory
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: math/all.hpp
    title: Math All
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/math/math_algorithms.test.cpp
    title: verify/math/math_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/math/mod_of_linear.test.cpp
    title: verify/math/mod_of_linear.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"math/mod_of_linear.hpp\"\n\n\n\n#include <algorithm>\n#include\
    \ <cassert>\n#include <cstdint>\n#include <numeric>\n#include <optional>\n#include\
    \ <vector>\n\n#line 1 \"math/generalized_floor_sum.hpp\"\n\n\n\n#include <array>\n\
    #line 7 \"math/generalized_floor_sum.hpp\"\n#include <type_traits>\n#include <utility>\n\
    \nnamespace m1une {\nnamespace math {\n\ntemplate <class T, int MaxPower, int\
    \ MaxFloorPower>\nusing GeneralizedFloorSumTable =\n    std::array<std::array<T,\
    \ MaxFloorPower + 1>, MaxPower + 1>;\n\nnamespace generalized_floor_sum_detail\
    \ {\n\nusing SignedWide = __int128_t;\nusing UnsignedWide = __uint128_t;\n\ntemplate\
    \ <class T>\nT from_wide(SignedWide value) {\n    bool negative = value < 0;\n\
    \    UnsignedWide magnitude;\n    if (negative) {\n        magnitude = static_cast<UnsignedWide>(-(value\
    \ + 1));\n        ++magnitude;\n    } else {\n        magnitude = static_cast<UnsignedWide>(value);\n\
    \    }\n\n    T result = T();\n    T binary_place = T(1);\n    while (magnitude\
    \ > 0) {\n        if ((magnitude & 1) != 0) result += binary_place;\n        magnitude\
    \ >>= 1;\n        if (magnitude > 0) binary_place += binary_place;\n    }\n  \
    \  return negative ? T() - result : result;\n}\n\ninline SignedWide floor_div(SignedWide\
    \ numerator, SignedWide denominator) {\n    assert(denominator > 0);\n    SignedWide\
    \ quotient = numerator / denominator;\n    if (numerator % denominator < 0) --quotient;\n\
    \    return quotient;\n}\n\ntemplate <class T, int MaxPower, int MaxFloorPower>\n\
    class MomentMonoid {\n   public:\n    using Table = GeneralizedFloorSumTable<T,\
    \ MaxPower, MaxFloorPower>;\n\n    struct Data {\n        Table sums{};\n    \
    \    T delta_x = T();\n        T delta_y = T();\n    };\n\n    static constexpr\
    \ int MaximumDegree =\n        MaxPower > MaxFloorPower ? MaxPower : MaxFloorPower;\n\
    \n    MomentMonoid() {\n        binomial_[0][0] = T(1);\n        for (int degree\
    \ = 0; degree < MaximumDegree; ++degree) {\n            for (int index = 0; index\
    \ <= degree; ++index) {\n                binomial_[degree + 1][index] += binomial_[degree][index];\n\
    \                binomial_[degree + 1][index + 1] +=\n                    binomial_[degree][index];\n\
    \            }\n        }\n    }\n\n    const T& binomial(int n, int k) const\
    \ {\n        assert(0 <= k && k <= n && n <= MaximumDegree);\n        return binomial_[n][k];\n\
    \    }\n\n    Data unit() const {\n        return Data();\n    }\n\n    Data x_step()\
    \ const {\n        Data result;\n        result.sums[0][0] = T(1);\n        result.delta_x\
    \ = T(1);\n        return result;\n    }\n\n    Data y_step() const {\n      \
    \  Data result;\n        result.delta_y = T(1);\n        return result;\n    }\n\
    \n    Data concatenate(Data left, Data right) const {\n        std::array<T, MaxPower\
    \ + 1> x_powers{};\n        std::array<T, MaxFloorPower + 1> y_powers{};\n   \
    \     x_powers[0] = T(1);\n        y_powers[0] = T(1);\n        for (int power\
    \ = 0; power < MaxPower; ++power) {\n            x_powers[power + 1] = x_powers[power]\
    \ * left.delta_x;\n        }\n        for (int power = 0; power < MaxFloorPower;\
    \ ++power) {\n            y_powers[power + 1] = y_powers[power] * left.delta_y;\n\
    \        }\n\n        // Shift the y-coordinate of every sampled x-step in the\
    \ right path.\n        for (int x_power = 0; x_power <= MaxPower; ++x_power) {\n\
    \            for (int old_power = MaxFloorPower; old_power >= 0; --old_power)\
    \ {\n                T source = right.sums[x_power][old_power];\n            \
    \    for (int new_power = old_power + 1;\n                     new_power <= MaxFloorPower;\n\
    \                     ++new_power) {\n                    right.sums[x_power][new_power]\
    \ +=\n                        binomial_[new_power][old_power] *\n            \
    \            y_powers[new_power - old_power] * source;\n                }\n  \
    \          }\n        }\n\n        // Shift x, then append all samples from the\
    \ right path.\n        for (int y_power = 0; y_power <= MaxFloorPower; ++y_power)\
    \ {\n            for (int old_power = 0; old_power <= MaxPower; ++old_power) {\n\
    \                T source = right.sums[old_power][y_power];\n                for\
    \ (int new_power = old_power;\n                     new_power <= MaxPower;\n \
    \                    ++new_power) {\n                    left.sums[new_power][y_power]\
    \ +=\n                        binomial_[new_power][old_power] *\n            \
    \            x_powers[new_power - old_power] * source;\n                }\n  \
    \          }\n        }\n\n        left.delta_x += right.delta_x;\n        left.delta_y\
    \ += right.delta_y;\n        return left;\n    }\n\n   private:\n    std::array<std::array<T,\
    \ MaximumDegree + 1>, MaximumDegree + 1>\n        binomial_{};\n};\n\ntemplate\
    \ <class Monoid>\ntypename Monoid::Data monoid_power(\n    const Monoid& monoid,\n\
    \    typename Monoid::Data base,\n    UnsignedWide exponent\n) {\n    typename\
    \ Monoid::Data result = monoid.unit();\n    while (exponent > 0) {\n        if\
    \ ((exponent & 1) != 0) {\n            result = monoid.concatenate(std::move(result),\
    \ base);\n        }\n        exponent >>= 1;\n        if (exponent > 0) {\n  \
    \          base = monoid.concatenate(base, base);\n        }\n    }\n    return\
    \ result;\n}\n\ntemplate <class Monoid>\ntypename Monoid::Data floor_path_product(\n\
    \    const Monoid& monoid,\n    UnsignedWide n,\n    UnsignedWide a,\n    UnsignedWide\
    \ b,\n    UnsignedWide modulus\n) {\n    assert(modulus > 0);\n    UnsignedWide\
    \ height = (a * n + b) / modulus;\n    typename Monoid::Data x = monoid.x_step();\n\
    \    typename Monoid::Data y = monoid.y_step();\n    typename Monoid::Data prefix\
    \ = monoid.unit();\n    typename Monoid::Data suffix = monoid.unit();\n\n    while\
    \ (true) {\n        UnsignedWide slope_quotient = a / modulus;\n        UnsignedWide\
    \ intercept_quotient = b / modulus;\n        a %= modulus;\n        b %= modulus;\n\
    \n        x = monoid.concatenate(\n            std::move(x),\n            monoid_power(monoid,\
    \ y, slope_quotient)\n        );\n        prefix = monoid.concatenate(\n     \
    \       std::move(prefix),\n            monoid_power(monoid, y, intercept_quotient)\n\
    \        );\n        height -= slope_quotient * n + intercept_quotient;\n    \
    \    if (height == 0) break;\n\n        assert(a > 0);\n        UnsignedWide boundary\
    \ =\n            (modulus * height - b - 1) / a + 1;\n        suffix = monoid.concatenate(\n\
    \            y,\n            monoid.concatenate(\n                monoid_power(monoid,\
    \ x, n - boundary),\n                std::move(suffix)\n            )\n      \
    \  );\n        b = modulus - b - 1 + a;\n        n = height - 1;\n        height\
    \ = boundary;\n        std::swap(modulus, a);\n        std::swap(x, y);\n    }\n\
    \n    x = monoid_power(monoid, x, n);\n    return monoid.concatenate(\n      \
    \  monoid.concatenate(std::move(prefix), std::move(x)),\n        std::move(suffix)\n\
    \    );\n}\n\ntemplate <class T, int MaxPower, int MaxFloorPower>\nGeneralizedFloorSumTable<T,\
    \ MaxPower, MaxFloorPower>\nnonnegative_slope_table(\n    const MomentMonoid<T,\
    \ MaxPower, MaxFloorPower>& monoid,\n    SignedWide n,\n    SignedWide modulus,\n\
    \    SignedWide a,\n    SignedWide b\n) {\n    assert(n >= 0 && modulus > 0 &&\
    \ a >= 0);\n    SignedWide y_offset = floor_div(b, modulus);\n    SignedWide normalized_b\
    \ = b - y_offset * modulus;\n\n    auto path = floor_path_product(\n        monoid,\n\
    \        static_cast<UnsignedWide>(n),\n        static_cast<UnsignedWide>(a),\n\
    \        static_cast<UnsignedWide>(normalized_b),\n        static_cast<UnsignedWide>(modulus)\n\
    \    );\n\n    std::array<T, MaxFloorPower + 1> offset_powers{};\n    offset_powers[0]\
    \ = T(1);\n    T offset = from_wide<T>(y_offset);\n    for (int power = 0; power\
    \ < MaxFloorPower; ++power) {\n        offset_powers[power + 1] = offset_powers[power]\
    \ * offset;\n    }\n\n    GeneralizedFloorSumTable<T, MaxPower, MaxFloorPower>\
    \ result{};\n    for (int x_power = 0; x_power <= MaxPower; ++x_power) {\n   \
    \     for (int y_power = 0; y_power <= MaxFloorPower; ++y_power) {\n         \
    \   for (int inner_power = 0;\n                 inner_power <= y_power;\n    \
    \             ++inner_power) {\n                result[x_power][y_power] +=\n\
    \                    monoid.binomial(y_power, inner_power) *\n               \
    \     offset_powers[y_power - inner_power] *\n                    path.sums[x_power][inner_power];\n\
    \            }\n        }\n    }\n    return result;\n}\n\n}  // namespace generalized_floor_sum_detail\n\
    \n// Returns every sum of x^p * floor((a*x+b)/mod)^q for 0 <= x < n,\n// 0 <=\
    \ p <= MaxPower, and 0 <= q <= MaxFloorPower.\ntemplate <class T, int MaxPower,\
    \ int MaxFloorPower, class I>\nGeneralizedFloorSumTable<T, MaxPower, MaxFloorPower>\n\
    generalized_floor_sum_table(I n, I mod, I a, I b) {\n    static_assert(MaxPower\
    \ >= 0 && MaxFloorPower >= 0);\n    static_assert(\n        std::is_integral_v<I>\
    \ && std::is_signed_v<I> && sizeof(I) <= 8,\n        \"generalized_floor_sum_table\
    \ requires signed integer arguments\"\n    );\n    assert(n >= 0);\n    assert(mod\
    \ > 0);\n\n    namespace detail = generalized_floor_sum_detail;\n    using Monoid\
    \ = detail::MomentMonoid<T, MaxPower, MaxFloorPower>;\n    static const Monoid\
    \ monoid;\n\n    detail::SignedWide wide_n = n;\n    detail::SignedWide wide_mod\
    \ = mod;\n    detail::SignedWide wide_a = a;\n    detail::SignedWide wide_b =\
    \ b;\n    if (wide_n == 0) {\n        return GeneralizedFloorSumTable<T, MaxPower,\
    \ MaxFloorPower>();\n    }\n    if (wide_a >= 0) {\n        return detail::nonnegative_slope_table(\n\
    \            monoid,\n            wide_n,\n            wide_mod,\n           \
    \ wide_a,\n            wide_b\n        );\n    }\n\n    // Substitute x = n -\
    \ 1 - t to make the slope nonnegative.\n    auto reflected = detail::nonnegative_slope_table(\n\
    \        monoid,\n        wide_n,\n        wide_mod,\n        -wide_a,\n     \
    \   wide_a * (wide_n - 1) + wide_b\n    );\n    std::array<T, MaxPower + 1> offset_powers{};\n\
    \    offset_powers[0] = T(1);\n    T offset = detail::from_wide<T>(wide_n - 1);\n\
    \    for (int power = 0; power < MaxPower; ++power) {\n        offset_powers[power\
    \ + 1] = offset_powers[power] * offset;\n    }\n\n    GeneralizedFloorSumTable<T,\
    \ MaxPower, MaxFloorPower> result{};\n    for (int x_power = 0; x_power <= MaxPower;\
    \ ++x_power) {\n        for (int y_power = 0; y_power <= MaxFloorPower; ++y_power)\
    \ {\n            for (int inner_power = 0;\n                 inner_power <= x_power;\n\
    \                 ++inner_power) {\n                T coefficient =\n        \
    \            monoid.binomial(x_power, inner_power) *\n                    offset_powers[x_power\
    \ - inner_power];\n                if ((inner_power & 1) != 0) coefficient = T()\
    \ - coefficient;\n                result[x_power][y_power] +=\n              \
    \      coefficient * reflected[inner_power][y_power];\n            }\n       \
    \ }\n    }\n    return result;\n}\n\ntemplate <class T, int Power, int FloorPower,\
    \ class I>\nT generalized_floor_sum(I n, I mod, I a, I b) {\n    return generalized_floor_sum_table<T,\
    \ Power, FloorPower>(n, mod, a, b)\n        [Power][FloorPower];\n}\n\n}  // namespace\
    \ math\n}  // namespace m1une\n\n\n#line 1 \"math/number_theory.hpp\"\n\n\n\n\
    #line 6 \"math/number_theory.hpp\"\n#include <limits>\n#include <tuple>\n#line\
    \ 10 \"math/number_theory.hpp\"\n\nnamespace m1une {\nnamespace math {\n\nnamespace\
    \ internal {\n\ninline long long safe_mod(long long x, long long mod) {\n    x\
    \ %= mod;\n    if (x < 0) x += mod;\n    return x;\n}\n\ninline unsigned __int128\
    \ floor_sum_unsigned(unsigned long long n, unsigned long long mod, unsigned long\
    \ long a,\n                                            unsigned long long b) {\n\
    \    unsigned __int128 answer = 0;\n    while (true) {\n        if (a >= mod)\
    \ {\n            answer += static_cast<unsigned __int128>(n) * (n - 1) / 2 * (a\
    \ / mod);\n            a %= mod;\n        }\n        if (b >= mod) {\n       \
    \     answer += static_cast<unsigned __int128>(n) * (b / mod);\n            b\
    \ %= mod;\n        }\n\n        const unsigned __int128 y_max = static_cast<unsigned\
    \ __int128>(a) * n + b;\n        if (y_max < mod) break;\n        n = static_cast<unsigned\
    \ long long>(y_max / mod);\n        b = static_cast<unsigned long long>(y_max\
    \ % mod);\n        unsigned long long tmp = mod;\n        mod = a;\n        a\
    \ = tmp;\n    }\n    return answer;\n}\n\n}  // namespace internal\n\n// Returns\
    \ (g, x, y), where g = gcd(a, b) is nonnegative and\n// a * x + b * y = g. Returns\
    \ (0, 0, 0) when a = b = 0.\ninline std::tuple<long long, long long, long long>\
    \ extended_gcd(long long a,\n                                                \
    \               long long b) {\n    using i128 = __int128;\n    if (a == 0 &&\
    \ b == 0) return {0, 0, 0};\n\n    i128 old_remainder = a;\n    i128 remainder\
    \ = b;\n    if (old_remainder < 0) old_remainder = -old_remainder;\n    if (remainder\
    \ < 0) remainder = -remainder;\n    i128 old_x = 1;\n    i128 x = 0;\n    i128\
    \ old_y = 0;\n    i128 y = 1;\n\n    while (remainder != 0) {\n        i128 quotient\
    \ = old_remainder / remainder;\n\n        i128 next = old_remainder - quotient\
    \ * remainder;\n        old_remainder = remainder;\n        remainder = next;\n\
    \n        next = old_x - quotient * x;\n        old_x = x;\n        x = next;\n\
    \n        next = old_y - quotient * y;\n        old_y = y;\n        y = next;\n\
    \    }\n\n    if (a < 0) old_x = -old_x;\n    if (b < 0) old_y = -old_y;\n\n#ifndef\
    \ NDEBUG\n    const i128 minimum = std::numeric_limits<long long>::min();\n  \
    \  const i128 maximum = std::numeric_limits<long long>::max();\n    assert(old_remainder\
    \ <= maximum);\n    assert(minimum <= old_x && old_x <= maximum);\n    assert(minimum\
    \ <= old_y && old_y <= maximum);\n#endif\n    return {static_cast<long long>(old_remainder),\
    \ static_cast<long long>(old_x),\n            static_cast<long long>(old_y)};\n\
    }\n\ninline long long pow_mod(long long x, unsigned long long exponent, long long\
    \ mod) {\n    assert(mod >= 1);\n    if (mod == 1) return 0;\n\n    unsigned long\
    \ long base = static_cast<unsigned long long>(internal::safe_mod(x, mod));\n \
    \   unsigned long long result = 1;\n    const unsigned long long unsigned_mod\
    \ = static_cast<unsigned long long>(mod);\n    while (exponent > 0) {\n      \
    \  if (exponent & 1) {\n            result = static_cast<unsigned long long>(static_cast<unsigned\
    \ __int128>(result) * base % unsigned_mod);\n        }\n        base = static_cast<unsigned\
    \ long long>(static_cast<unsigned __int128>(base) * base % unsigned_mod);\n  \
    \      exponent >>= 1;\n    }\n    return static_cast<long long>(result);\n}\n\
    \n// Returns gcd(a, mod) and x such that a * x is congruent to gcd(a, mod)\n//\
    \ modulo mod. The returned x is in [0, mod / gcd(a, mod)).\ninline std::pair<long\
    \ long, long long> inv_gcd(long long a, long long mod) {\n    assert(mod >= 1);\n\
    \    a = internal::safe_mod(a, mod);\n    if (a == 0) return {mod, 0};\n\n   \
    \ long long s = mod;\n    long long t = a;\n    long long m0 = 0;\n    long long\
    \ m1 = 1;\n    while (t > 0) {\n        const long long quotient = s / t;\n  \
    \      s -= t * quotient;\n        m0 -= m1 * quotient;\n\n        long long tmp\
    \ = s;\n        s = t;\n        t = tmp;\n        tmp = m0;\n        m0 = m1;\n\
    \        m1 = tmp;\n    }\n    if (m0 < 0) m0 += mod / s;\n    return {s, m0};\n\
    }\n\ninline long long inv_mod(long long x, long long mod) {\n    const auto result\
    \ = inv_gcd(x, mod);\n    assert(result.first == 1);\n    return result.second;\n\
    }\n\n// Returns the smallest nonnegative solution and the least common multiple\
    \ of\n// the moduli. Returns {0, 0} when the system is inconsistent.\ninline std::pair<long\
    \ long, long long> crt(const std::vector<long long>& remainders,\n           \
    \                                const std::vector<long long>& moduli) {\n   \
    \ assert(remainders.size() == moduli.size());\n\n    long long r0 = 0;\n    long\
    \ long m0 = 1;\n    for (int i = 0; i < int(remainders.size()); i++) {\n     \
    \   assert(moduli[i] >= 1);\n        long long r1 = internal::safe_mod(remainders[i],\
    \ moduli[i]);\n        long long m1 = moduli[i];\n\n        if (m0 < m1) {\n \
    \           long long tmp = r0;\n            r0 = r1;\n            r1 = tmp;\n\
    \            tmp = m0;\n            m0 = m1;\n            m1 = tmp;\n        }\n\
    \        if (m0 % m1 == 0) {\n            if (r0 % m1 != r1) return {0, 0};\n\
    \            continue;\n        }\n\n        const auto inverse = inv_gcd(m0,\
    \ m1);\n        const long long gcd = inverse.first;\n        const long long\
    \ reduced_modulus = m1 / gcd;\n        const __int128 difference = static_cast<__int128>(r1)\
    \ - r0;\n        if (difference % gcd != 0) return {0, 0};\n\n        __int128\
    \ multiplier = difference / gcd % reduced_modulus;\n        multiplier = multiplier\
    \ * inverse.second % reduced_modulus;\n        if (multiplier < 0) multiplier\
    \ += reduced_modulus;\n\n        const __int128 new_modulus = static_cast<__int128>(m0)\
    \ * reduced_modulus;\n        assert(new_modulus <= std::numeric_limits<long long>::max());\n\
    \        __int128 new_remainder = static_cast<__int128>(r0) + multiplier * m0;\n\
    \        new_remainder %= new_modulus;\n        if (new_remainder < 0) new_remainder\
    \ += new_modulus;\n        r0 = static_cast<long long>(new_remainder);\n     \
    \   m0 = static_cast<long long>(new_modulus);\n    }\n    return {r0, m0};\n}\n\
    \n// Returns sum_{i=0}^{n-1} floor((a * i + b) / mod).\ninline long long floor_sum(long\
    \ long n, long long mod, long long a, long long b) {\n    assert(n >= 0);\n  \
    \  assert(mod >= 1);\n\n    const long long normalized_a = internal::safe_mod(a,\
    \ mod);\n    const long long normalized_b = internal::safe_mod(b, mod);\n    __int128\
    \ answer = (static_cast<__int128>(a) - normalized_a) / mod * n * (n - 1) / 2;\n\
    \    answer += (static_cast<__int128>(b) - normalized_b) / mod * n;\n    answer\
    \ += internal::floor_sum_unsigned(static_cast<unsigned long long>(n), static_cast<unsigned\
    \ long long>(mod),\n                                           static_cast<unsigned\
    \ long long>(normalized_a),\n                                           static_cast<unsigned\
    \ long long>(normalized_b));\n\n    assert(answer >= std::numeric_limits<long\
    \ long>::min());\n    assert(answer <= std::numeric_limits<long long>::max());\n\
    \    return static_cast<long long>(answer);\n}\n\n}  // namespace math\n}  //\
    \ namespace m1une\n\n\n#line 13 \"math/mod_of_linear.hpp\"\n\nnamespace m1une::math\
    \ {\n\nnamespace mod_of_linear_detail {\n\n// a and b are canonical residues.\
    \ For each positive quotient q, the first\n// term in its block has remainder\
    \ (b - q * m) mod a. Visit the quotients\n// in descending order to get step m\
    \ mod a, as in Euclid's algorithm.\ninline long long minimum(long long n, long\
    \ long m, long long a, long long b) {\n    long long best = b;\n    while (best\
    \ && a) {\n        const __int128_t end = __int128_t(a) * (n - 1) + b;\n     \
    \   if (end < m) break;\n        n = static_cast<long long>(end / m);\n      \
    \  b = static_cast<long long>(end % m) % a;\n        best = std::min(best, b);\n\
    \        const long long next = m % a;\n        m = a;\n        a = next;\n  \
    \  }\n    return best;\n}\n\n// All indices hitting [l, r) in one period form\
    \ a modular progression\n// when listed in order of residue, not necessarily in\
    \ order of index.\nstruct Hits {\n    long long count, period, step, start;\n\
    };\n\ninline Hits hits(long long m, long long a, long long b, long long l, long\
    \ long r) {\n    const auto [g, inv] = inv_gcd(a, m);\n    auto below = [&](long\
    \ long x) { return x / g + (x % g > b % g); };\n    const long long lo = below(l),\
    \ hi = below(r);\n    const long long period = m / g;\n    const auto start =\
    \ static_cast<long long>(__int128_t(lo - b / g) * inv % period);\n    return {hi\
    \ - lo, period, inv, internal::safe_mod(start, period)};\n}\n\ninline long long\
    \ first(long long n, long long m, long long a, long long b,\n                \
    \       long long l, long long r) {\n    if (n == 0 || l == r) return -1;\n  \
    \  if (l <= b && b < r) return 0;\n    const auto h = hits(m, a, b, l, r);\n \
    \   if (!h.count) return -1;\n    const long long i = minimum(h.count, h.period,\
    \ h.step, h.start);\n    return i < n ? i : -1;\n}\n\n}  // namespace mod_of_linear_detail\n\
    \n// All functions use indices 0 <= i < n and least nonnegative residues.\ninline\
    \ long long min_of_mod_of_linear(long long n, long long m, long long a, long long\
    \ b) {\n    assert(n > 0 && m > 0);\n    return mod_of_linear_detail::minimum(n,\
    \ m, internal::safe_mod(a, m), internal::safe_mod(b, m));\n}\n\ninline long long\
    \ max_of_mod_of_linear(long long n, long long m, long long a, long long b) {\n\
    \    assert(n > 0 && m > 0);\n    // Reflect each residue y to m-1-y without negating\
    \ LLONG_MIN.\n    return m - 1 - mod_of_linear_detail::minimum(\n        n, m,\
    \ internal::safe_mod(-(a % m), m), m - 1 - internal::safe_mod(b, m));\n}\n\ninline\
    \ long long first_mod_of_linear(long long n, long long m, long long a, long long\
    \ b,\n                                     long long l, long long r) {\n    assert(n\
    \ >= 0 && m > 0 && 0 <= l && l <= r && r <= m);\n    return mod_of_linear_detail::first(n,\
    \ m, internal::safe_mod(a, m), internal::safe_mod(b, m), l, r);\n}\n\ninline long\
    \ long last_mod_of_linear(long long n, long long m, long long a, long long b,\n\
    \                                    long long l, long long r) {\n    assert(n\
    \ >= 0 && m > 0 && 0 <= l && l <= r && r <= m);\n    if (n == 0) return -1;\n\
    \    const auto end = static_cast<long long>((__int128_t(a) * (n - 1) + b) % m);\n\
    \    const long long i = first_mod_of_linear(n, m, -(a % m), end, l, r);\n   \
    \ return i < 0 ? -1 : n - 1 - i;\n}\n\ninline long long argmin_of_mod_of_linear(long\
    \ long n, long long m, long long a, long long b) {\n    const long long x = min_of_mod_of_linear(n,\
    \ m, a, b);\n    return first_mod_of_linear(n, m, a, b, x, x + 1);\n}\n\ninline\
    \ long long argmax_of_mod_of_linear(long long n, long long m, long long a, long\
    \ long b) {\n    const long long x = max_of_mod_of_linear(n, m, a, b);\n    return\
    \ first_mod_of_linear(n, m, a, b, x, x + 1);\n}\n\ninline __int128_t sum_of_mod_of_linear(long\
    \ long n, long long m, long long a, long long b) {\n    assert(n >= 0 && m > 0);\n\
    \    if (n == 0) return 0;\n    a = internal::safe_mod(a, m);\n    b = internal::safe_mod(b,\
    \ m);\n    // Both terms may exceed 128 bits. Their difference lies in [0, n*m),\n\
    \    // so computing modulo 2^128 recovers the exact sum.\n    const __uint128_t\
    \ raw = __uint128_t(n) * (n - 1) / 2 * a + __uint128_t(n) * b;\n    return __int128_t(raw\
    \ - internal::floor_sum_unsigned(n, m, a, b) * m);\n}\n\ninline long long count_mod_of_linear(long\
    \ long n, long long m, long long a, long long b,\n                           \
    \          long long l, long long r) {\n    assert(n >= 0 && m > 0 && 0 <= l &&\
    \ l <= r && r <= m);\n    if (n == 0 || l == r) return 0;\n    a = internal::safe_mod(a,\
    \ m);\n    const auto base = static_cast<unsigned long long>(internal::safe_mod(b,\
    \ m)) + m;\n    // Shifting by m-x adds one to the quotient exactly for residues\
    \ >= x.\n    return static_cast<long long>(internal::floor_sum_unsigned(n, m,\
    \ a, base - l)\n                                - internal::floor_sum_unsigned(n,\
    \ m, a, base - r));\n}\n\ninline long long count_distinct_mod_of_linear(long long\
    \ n, long long m, long long a, long long /*b*/) {\n    assert(n >= 0 && m > 0);\n\
    \    return std::min(n, m / std::gcd(internal::safe_mod(a, m), m));\n}\n\ninline\
    \ long long count_distinct_mod_of_linear(long long n, long long m, long long a,\
    \ long long b,\n                                              long long l, long\
    \ long r) {\n    const long long len = count_distinct_mod_of_linear(n, m, a, b);\n\
    \    return count_mod_of_linear(len, m, a, b, l, r);\n}\n\ninline long long frequency_mod_of_linear(long\
    \ long n, long long m, long long a,\n                                        \
    \ long long b, long long x) {\n    assert(n >= 0 && m > 0 && 0 <= x && x < m);\n\
    \    if (!n) return 0;\n    const auto h = mod_of_linear_detail::hits(m, a, internal::safe_mod(b,\
    \ m), x, x + 1);\n    return !h.count || n <= h.start ? 0 : 1 + (n - 1 - h.start)\
    \ / h.period;\n}\n\ninline long long kth_smallest_mod_of_linear(long long n, long\
    \ long m, long long a, long long b,\n                                        \
    \    long long k) {\n    assert(m > 0 && 0 <= k && k < n);\n    a = internal::safe_mod(a,\
    \ m);\n    b = internal::safe_mod(b, m);\n    if (a == 0 || n == 1) return b;\n\
    \    if (k == 0) return mod_of_linear_detail::minimum(n, m, a, b);\n    if (k\
    \ == n - 1) return max_of_mod_of_linear(n, m, a, b);\n    const auto base = internal::floor_sum_unsigned(n,\
    \ m, a, b);\n    long long lo = 0, hi = m - 1;\n    while (lo < hi) {\n      \
    \  const long long mid = lo + (hi - lo) / 2;\n        const auto shift = static_cast<unsigned\
    \ long long>(b) + (m - 1 - mid);\n        const auto greater = internal::floor_sum_unsigned(n,\
    \ m, a, shift) - base;\n        if (greater < __uint128_t(n - k)) hi = mid;\n\
    \        else lo = mid + 1;\n    }\n    return lo;\n}\n\n// Select by index among\
    \ matches, with k counted from zero.\ninline long long kth_index_mod_of_linear(long\
    \ long n, long long m, long long a, long long b,\n                           \
    \             long long l, long long r, long long k) {\n    assert(n >= 0 && m\
    \ > 0 && 0 <= l && l <= r && r <= m && k >= 0);\n    if (k >= n || l == r) return\
    \ -1;\n    if (l == 0 && r == m) return k;\n    if (!k) return first_mod_of_linear(n,\
    \ m, a, b, l, r);\n    const auto h = mod_of_linear_detail::hits(m, a, internal::safe_mod(b,\
    \ m), l, r);\n    if (!h.count) return -1;\n    const __int128_t offset = __int128_t(k\
    \ / h.count) * h.period;\n    if (offset >= n) return -1;\n    const long long\
    \ pos = kth_smallest_mod_of_linear(\n        h.count, h.period, h.step, h.start,\
    \ k % h.count);\n    return offset + pos < n ? static_cast<long long>(offset +\
    \ pos) : -1;\n}\n\nstruct ModOfLinearStats {\n    long long count;\n    __int128_t\
    \ sum, index_sum;\n};\n\ninline ModOfLinearStats range_stats_mod_of_linear(long\
    \ long n, long long m, long long a,\n                                        \
    \          long long b, long long l, long long r) {\n    assert(n >= 0 && m >\
    \ 0 && 0 <= l && l <= r && r <= m);\n    if (!n || l == r) return {};\n    if\
    \ (l == 0 && r == m) {\n        return {n, sum_of_mod_of_linear(n, m, a, b), __int128_t(n)\
    \ * (n - 1) / 2};\n    }\n    a = internal::safe_mod(a, m);\n    b = internal::safe_mod(b,\
    \ m);\n    // Write ai+b = mq+y. The two floors differ only for l <= y < r,\n\
    \    // where they are q and q-1. The difference of their squares is 2q-1.\n \
    \   using U = __uint128_t;\n    const auto left = generalized_floor_sum_table<U,\
    \ 1, 2>(n, m, a, b - l);\n    const auto right = generalized_floor_sum_table<U,\
    \ 1, 2>(n, m, a, b - r);\n    const U count = left[0][1] - right[0][1];\n    const\
    \ U indices = left[1][1] - right[1][1];\n    // Take differences modulo 2^128\
    \ before dividing. Since 0 <= q <= i,\n    // twice the selected quotient sum\
    \ fits exactly, even if the moments wrap.\n    const U quotients = (left[0][2]\
    \ - right[0][2] + count) / 2;\n    return {static_cast<long long>(count), __int128_t(a\
    \ * indices + b * count - m * quotients),\n            __int128_t(indices)};\n\
    }\n\ninline __int128_t range_sum_mod_of_linear(long long n, long long m, long\
    \ long a, long long b,\n                                          long long l,\
    \ long long r) {\n    return range_stats_mod_of_linear(n, m, a, b, l, r).sum;\n\
    }\n\ninline __int128_t inversion_count_mod_of_linear(long long n, long long m,\
    \ long long a, long long b) {\n    assert(n >= 0 && m > 0);\n    a = internal::safe_mod(a,\
    \ m);\n    if (n <= 1 || !a) return 0;\n    b = internal::safe_mod(b, m);\n  \
    \  // For i < j, the carry q(j)-q(i)-floor(a*(j-i)/m) is exactly [y_i > y_j].\n\
    \    // Sum by endpoint and by distance. Only the final count needs to fit.\n\
    \    using U = __uint128_t;\n    const auto q = generalized_floor_sum_table<U,\
    \ 1, 1>(n, m, a, b);\n    const auto d = b ? generalized_floor_sum_table<U, 1,\
    \ 1>(n, m, a, 0LL) : q;\n    return __int128_t(2 * q[1][1] - (n - 1) * q[0][1]\
    \ - n * d[0][1] + d[1][1]);\n}\n\ninline __int128_t sum_k_smallest_mod_of_linear(long\
    \ long n, long long m, long long a,\n                                        \
    \       long long b, long long k) {\n    assert(m > 0 && 0 <= k && k <= n);\n\
    \    if (!k) return 0;\n    if (k == n) return sum_of_mod_of_linear(n, m, a, b);\n\
    \    const long long x = kth_smallest_mod_of_linear(n, m, a, b, k - 1);\n    const\
    \ auto below = range_stats_mod_of_linear(n, m, a, b, 0, x);\n    return below.sum\
    \ + __int128_t(x) * (k - below.count);\n}\n\ninline __int128_t sum_k_largest_mod_of_linear(long\
    \ long n, long long m, long long a,\n                                        \
    \      long long b, long long k) {\n    assert(m > 0 && 0 <= k && k <= n);\n \
    \   if (!k) return 0;\n    return sum_of_mod_of_linear(n, m, a, b) - sum_k_smallest_mod_of_linear(n,\
    \ m, a, b, n - k);\n}\n\n// A run represents (index + t*index_step, value + t*value_step),\
    \ 0 <= t < count.\nstruct ModOfLinearRun {\n    long long index, value, index_step,\
    \ value_step, count;\n};\n\nnamespace mod_of_linear_detail {\n\n// After a record\
    \ at i of value x, the next improvement needs a step\n// (time, change) with -x\
    \ <= change < 0. The two steps (p, up), (q, -down)\n// generate all possible steps,\
    \ with p*down + q*up = m. When down > x,\n// any improving step must combine both\
    \ with positive coefficients.\n// Batch Euclidean subtractions, stopping as soon\
    \ as down <= x.\ntemplate <class F>\nvoid for_each_drop(long long n, long long\
    \ m, long long a, long long x, F emit) {\n    long long p = 1, q = 1, up = a,\
    \ down = m - a;\n    long long i = 0;\n    while (up && down && x && q < n - i)\
    \ {\n        if (down <= x) {\n            // Repeat the earliest feasible drop\
    \ until it can no longer fit.\n            const long long count = std::min(x\
    \ / down, (n - 1 - i) / q);\n            emit(i, x, q, down, count);\n       \
    \     i += count * q;\n            x -= count * down;\n        } else if (up >=\
    \ down) {\n            p += (up / down) * q;\n            up %= down;\n      \
    \  } else {\n            const long long steps = std::min(down / up, 1 + (down\
    \ - x - 1) / up);\n            q += steps * p;\n            down -= steps * up;\n\
    \        }\n    }\n}\n\ninline std::vector<ModOfLinearRun> records(long long n,\
    \ long long m, long long a,\n                                           long long\
    \ b, bool maxima) {\n    if (!n) return {};\n    std::vector<ModOfLinearRun> result;\n\
    \    // Reflect maxima into minima. The first run includes index zero.\n    for_each_drop(n,\
    \ m, maxima && a ? m - a : a, maxima ? m - 1 - b : b,\n                  [&](long\
    \ long i, long long x, long long q, long long drop, long long count) {\n     \
    \   const long long skip = i != 0;\n        const long long value = maxima ? m\
    \ - 1 - x : x;\n        const long long step = maxima ? drop : -drop;\n      \
    \  result.push_back({i + skip * q, value + skip * step, q, step, count + 1 - skip});\n\
    \    });\n    if (result.empty()) result.push_back({0, b, 0, 0, 1});\n    return\
    \ result;\n}\n\ninline __int128_t prefix_min_sum(long long n, long long m, long\
    \ long a, long long b) {\n    __int128_t result = __int128_t(n) * b;\n    for_each_drop(n,\
    \ m, a, b, [&](long long i, long long, long long q, long long drop, long long\
    \ count) {\n        // The t-th drop reduces the sum by drop * (n - i - t*q).\n\
    \        const __int128_t twice_average = __int128_t(2) * (n - i) - __int128_t(count\
    \ + 1) * q;\n        result -= __int128_t(drop) * count * twice_average / 2;\n\
    \    });\n    return result;\n}\n\n}  // namespace mod_of_linear_detail\n\ninline\
    \ std::vector<ModOfLinearRun> prefix_minima_mod_of_linear(long long n, long long\
    \ m,\n                                                              long long\
    \ a, long long b) {\n    assert(n >= 0 && m > 0);\n    return mod_of_linear_detail::records(n,\
    \ m, internal::safe_mod(a, m), internal::safe_mod(b, m), false);\n}\n\ninline\
    \ std::vector<ModOfLinearRun> prefix_maxima_mod_of_linear(long long n, long long\
    \ m,\n                                                              long long\
    \ a, long long b) {\n    assert(n >= 0 && m > 0);\n    return mod_of_linear_detail::records(n,\
    \ m, internal::safe_mod(a, m), internal::safe_mod(b, m), true);\n}\n\n// A constant-size\
    \ view of y[i] = (a*i + b) mod m, with local indices in [0, n).\nclass ModOfLinear\
    \ {\n    long long _n, _m, _a, _b;\n\n    long long term(long long i) const {\n\
    \        return static_cast<long long>((__int128_t(_a) * i + _b) % _m);\n    }\n\
    \n   public:\n    ModOfLinear(long long n, long long m, long long a, long long\
    \ b) : _n(n), _m(m) {\n        assert(n >= 0 && m > 0);\n        _a = internal::safe_mod(a,\
    \ m);\n        _b = internal::safe_mod(b, m);\n    }\n\n    long long size() const\
    \ { return _n; }\n    long long modulus() const { return _m; }\n    long long\
    \ period() const { return _m / std::gcd(_a, _m); }\n\n    long long operator[](long\
    \ long i) const {\n        assert(0 <= i && i < _n);\n        return term(i);\n\
    \    }\n\n    ModOfLinear slice(long long l, long long r) const {\n        assert(0\
    \ <= l && l <= r && r <= _n);\n        return ModOfLinear(r - l, _m, _a, term(l));\n\
    \    }\n\n    long long min() const {\n        assert(_n > 0);\n        return\
    \ mod_of_linear_detail::minimum(_n, _m, _a, _b);\n    }\n    long long max() const\
    \ { return max_of_mod_of_linear(_n, _m, _a, _b); }\n    long long argmin() const\
    \ { return argmin_of_mod_of_linear(_n, _m, _a, _b); }\n    long long argmax()\
    \ const { return argmax_of_mod_of_linear(_n, _m, _a, _b); }\n\n    long long distinct_count()\
    \ const { return count_distinct_mod_of_linear(_n, _m, _a, _b); }\n    long long\
    \ distinct_count(long long l, long long r) const {\n        return count_distinct_mod_of_linear(_n,\
    \ _m, _a, _b, l, r);\n    }\n    long long frequency(long long x) const {\n  \
    \      return frequency_mod_of_linear(_n, _m, _a, _b, x);\n    }\n    long long\
    \ count(long long l, long long r) const {\n        return count_mod_of_linear(_n,\
    \ _m, _a, _b, l, r);\n    }\n    long long first(long long l, long long r) const\
    \ {\n        return first_mod_of_linear(_n, _m, _a, _b, l, r);\n    }\n    long\
    \ long last(long long l, long long r) const {\n        return last_mod_of_linear(_n,\
    \ _m, _a, _b, l, r);\n    }\n    long long kth_index(long long l, long long r,\
    \ long long k) const {\n        return kth_index_mod_of_linear(_n, _m, _a, _b,\
    \ l, r, k);\n    }\n\n    // Rotating residues by -x puts the two neighbors at\
    \ opposite ends.\n    std::optional<long long> next_value(long long x) const {\n\
    \        assert(0 <= x && x <= _m);\n        if (!_n || x == _m) return std::nullopt;\n\
    \        const long long d = min_of_mod_of_linear(_n, _m, _a, _b - x);\n     \
    \   if (d >= _m - x) return std::nullopt;\n        return x + d;\n    }\n    std::optional<long\
    \ long> prev_value(long long x) const {\n        assert(0 <= x && x <= _m);\n\
    \        if (!_n || x == 0) return std::nullopt;\n        const long long d =\
    \ max_of_mod_of_linear(_n, _m, _a, _b - x);\n        if (d < _m - x) return std::nullopt;\n\
    \        return d - (_m - x);\n    }\n\n    long long kth_smallest(long long k)\
    \ const {\n        return kth_smallest_mod_of_linear(_n, _m, _a, _b, k);\n   \
    \ }\n    long long kth_largest(long long k) const {\n        assert(0 <= k &&\
    \ k < _n);\n        return kth_smallest(_n - 1 - k);\n    }\n    // The k-th index\
    \ after sorting by (value, index).\n    long long kth_smallest_index(long long\
    \ k) const {\n        const long long x = kth_smallest(k);\n        return kth_index(x,\
    \ x + 1, k - count(0, x));\n    }\n\n    __int128_t sum() const { return sum_of_mod_of_linear(_n,\
    \ _m, _a, _b); }\n    __int128_t sum(long long l, long long r) const { return\
    \ stats(l, r).sum; }\n    ModOfLinearStats stats(long long l, long long r) const\
    \ {\n        return range_stats_mod_of_linear(_n, _m, _a, _b, l, r);\n    }\n\
    \    __int128_t sum_k_smallest(long long k) const {\n        return sum_k_smallest_mod_of_linear(_n,\
    \ _m, _a, _b, k);\n    }\n    __int128_t sum_k_largest(long long k) const {\n\
    \        return sum_k_largest_mod_of_linear(_n, _m, _a, _b, k);\n    }\n    __int128_t\
    \ inversion_count() const {\n        return inversion_count_mod_of_linear(_n,\
    \ _m, _a, _b);\n    }\n\n    std::vector<ModOfLinearRun> prefix_minima() const\
    \ {\n        return mod_of_linear_detail::records(_n, _m, _a, _b, false);\n  \
    \  }\n    std::vector<ModOfLinearRun> prefix_maxima() const {\n        return\
    \ mod_of_linear_detail::records(_n, _m, _a, _b, true);\n    }\n    __int128_t\
    \ sum_prefix_min() const {\n        return mod_of_linear_detail::prefix_min_sum(_n,\
    \ _m, _a, _b);\n    }\n    __int128_t sum_prefix_max() const {\n        return\
    \ __int128_t(_n) * (_m - 1) -\n               mod_of_linear_detail::prefix_min_sum(_n,\
    \ _m, _a ? _m - _a : 0, _m - 1 - _b);\n    }\n};\n\n}  // namespace m1une::math\n\
    \n\n"
  code: "#ifndef M1UNE_MATH_MOD_OF_LINEAR_HPP\n#define M1UNE_MATH_MOD_OF_LINEAR_HPP\
    \ 1\n\n#include <algorithm>\n#include <cassert>\n#include <cstdint>\n#include\
    \ <numeric>\n#include <optional>\n#include <vector>\n\n#include \"generalized_floor_sum.hpp\"\
    \n#include \"number_theory.hpp\"\n\nnamespace m1une::math {\n\nnamespace mod_of_linear_detail\
    \ {\n\n// a and b are canonical residues. For each positive quotient q, the first\n\
    // term in its block has remainder (b - q * m) mod a. Visit the quotients\n//\
    \ in descending order to get step m mod a, as in Euclid's algorithm.\ninline long\
    \ long minimum(long long n, long long m, long long a, long long b) {\n    long\
    \ long best = b;\n    while (best && a) {\n        const __int128_t end = __int128_t(a)\
    \ * (n - 1) + b;\n        if (end < m) break;\n        n = static_cast<long long>(end\
    \ / m);\n        b = static_cast<long long>(end % m) % a;\n        best = std::min(best,\
    \ b);\n        const long long next = m % a;\n        m = a;\n        a = next;\n\
    \    }\n    return best;\n}\n\n// All indices hitting [l, r) in one period form\
    \ a modular progression\n// when listed in order of residue, not necessarily in\
    \ order of index.\nstruct Hits {\n    long long count, period, step, start;\n\
    };\n\ninline Hits hits(long long m, long long a, long long b, long long l, long\
    \ long r) {\n    const auto [g, inv] = inv_gcd(a, m);\n    auto below = [&](long\
    \ long x) { return x / g + (x % g > b % g); };\n    const long long lo = below(l),\
    \ hi = below(r);\n    const long long period = m / g;\n    const auto start =\
    \ static_cast<long long>(__int128_t(lo - b / g) * inv % period);\n    return {hi\
    \ - lo, period, inv, internal::safe_mod(start, period)};\n}\n\ninline long long\
    \ first(long long n, long long m, long long a, long long b,\n                \
    \       long long l, long long r) {\n    if (n == 0 || l == r) return -1;\n  \
    \  if (l <= b && b < r) return 0;\n    const auto h = hits(m, a, b, l, r);\n \
    \   if (!h.count) return -1;\n    const long long i = minimum(h.count, h.period,\
    \ h.step, h.start);\n    return i < n ? i : -1;\n}\n\n}  // namespace mod_of_linear_detail\n\
    \n// All functions use indices 0 <= i < n and least nonnegative residues.\ninline\
    \ long long min_of_mod_of_linear(long long n, long long m, long long a, long long\
    \ b) {\n    assert(n > 0 && m > 0);\n    return mod_of_linear_detail::minimum(n,\
    \ m, internal::safe_mod(a, m), internal::safe_mod(b, m));\n}\n\ninline long long\
    \ max_of_mod_of_linear(long long n, long long m, long long a, long long b) {\n\
    \    assert(n > 0 && m > 0);\n    // Reflect each residue y to m-1-y without negating\
    \ LLONG_MIN.\n    return m - 1 - mod_of_linear_detail::minimum(\n        n, m,\
    \ internal::safe_mod(-(a % m), m), m - 1 - internal::safe_mod(b, m));\n}\n\ninline\
    \ long long first_mod_of_linear(long long n, long long m, long long a, long long\
    \ b,\n                                     long long l, long long r) {\n    assert(n\
    \ >= 0 && m > 0 && 0 <= l && l <= r && r <= m);\n    return mod_of_linear_detail::first(n,\
    \ m, internal::safe_mod(a, m), internal::safe_mod(b, m), l, r);\n}\n\ninline long\
    \ long last_mod_of_linear(long long n, long long m, long long a, long long b,\n\
    \                                    long long l, long long r) {\n    assert(n\
    \ >= 0 && m > 0 && 0 <= l && l <= r && r <= m);\n    if (n == 0) return -1;\n\
    \    const auto end = static_cast<long long>((__int128_t(a) * (n - 1) + b) % m);\n\
    \    const long long i = first_mod_of_linear(n, m, -(a % m), end, l, r);\n   \
    \ return i < 0 ? -1 : n - 1 - i;\n}\n\ninline long long argmin_of_mod_of_linear(long\
    \ long n, long long m, long long a, long long b) {\n    const long long x = min_of_mod_of_linear(n,\
    \ m, a, b);\n    return first_mod_of_linear(n, m, a, b, x, x + 1);\n}\n\ninline\
    \ long long argmax_of_mod_of_linear(long long n, long long m, long long a, long\
    \ long b) {\n    const long long x = max_of_mod_of_linear(n, m, a, b);\n    return\
    \ first_mod_of_linear(n, m, a, b, x, x + 1);\n}\n\ninline __int128_t sum_of_mod_of_linear(long\
    \ long n, long long m, long long a, long long b) {\n    assert(n >= 0 && m > 0);\n\
    \    if (n == 0) return 0;\n    a = internal::safe_mod(a, m);\n    b = internal::safe_mod(b,\
    \ m);\n    // Both terms may exceed 128 bits. Their difference lies in [0, n*m),\n\
    \    // so computing modulo 2^128 recovers the exact sum.\n    const __uint128_t\
    \ raw = __uint128_t(n) * (n - 1) / 2 * a + __uint128_t(n) * b;\n    return __int128_t(raw\
    \ - internal::floor_sum_unsigned(n, m, a, b) * m);\n}\n\ninline long long count_mod_of_linear(long\
    \ long n, long long m, long long a, long long b,\n                           \
    \          long long l, long long r) {\n    assert(n >= 0 && m > 0 && 0 <= l &&\
    \ l <= r && r <= m);\n    if (n == 0 || l == r) return 0;\n    a = internal::safe_mod(a,\
    \ m);\n    const auto base = static_cast<unsigned long long>(internal::safe_mod(b,\
    \ m)) + m;\n    // Shifting by m-x adds one to the quotient exactly for residues\
    \ >= x.\n    return static_cast<long long>(internal::floor_sum_unsigned(n, m,\
    \ a, base - l)\n                                - internal::floor_sum_unsigned(n,\
    \ m, a, base - r));\n}\n\ninline long long count_distinct_mod_of_linear(long long\
    \ n, long long m, long long a, long long /*b*/) {\n    assert(n >= 0 && m > 0);\n\
    \    return std::min(n, m / std::gcd(internal::safe_mod(a, m), m));\n}\n\ninline\
    \ long long count_distinct_mod_of_linear(long long n, long long m, long long a,\
    \ long long b,\n                                              long long l, long\
    \ long r) {\n    const long long len = count_distinct_mod_of_linear(n, m, a, b);\n\
    \    return count_mod_of_linear(len, m, a, b, l, r);\n}\n\ninline long long frequency_mod_of_linear(long\
    \ long n, long long m, long long a,\n                                        \
    \ long long b, long long x) {\n    assert(n >= 0 && m > 0 && 0 <= x && x < m);\n\
    \    if (!n) return 0;\n    const auto h = mod_of_linear_detail::hits(m, a, internal::safe_mod(b,\
    \ m), x, x + 1);\n    return !h.count || n <= h.start ? 0 : 1 + (n - 1 - h.start)\
    \ / h.period;\n}\n\ninline long long kth_smallest_mod_of_linear(long long n, long\
    \ long m, long long a, long long b,\n                                        \
    \    long long k) {\n    assert(m > 0 && 0 <= k && k < n);\n    a = internal::safe_mod(a,\
    \ m);\n    b = internal::safe_mod(b, m);\n    if (a == 0 || n == 1) return b;\n\
    \    if (k == 0) return mod_of_linear_detail::minimum(n, m, a, b);\n    if (k\
    \ == n - 1) return max_of_mod_of_linear(n, m, a, b);\n    const auto base = internal::floor_sum_unsigned(n,\
    \ m, a, b);\n    long long lo = 0, hi = m - 1;\n    while (lo < hi) {\n      \
    \  const long long mid = lo + (hi - lo) / 2;\n        const auto shift = static_cast<unsigned\
    \ long long>(b) + (m - 1 - mid);\n        const auto greater = internal::floor_sum_unsigned(n,\
    \ m, a, shift) - base;\n        if (greater < __uint128_t(n - k)) hi = mid;\n\
    \        else lo = mid + 1;\n    }\n    return lo;\n}\n\n// Select by index among\
    \ matches, with k counted from zero.\ninline long long kth_index_mod_of_linear(long\
    \ long n, long long m, long long a, long long b,\n                           \
    \             long long l, long long r, long long k) {\n    assert(n >= 0 && m\
    \ > 0 && 0 <= l && l <= r && r <= m && k >= 0);\n    if (k >= n || l == r) return\
    \ -1;\n    if (l == 0 && r == m) return k;\n    if (!k) return first_mod_of_linear(n,\
    \ m, a, b, l, r);\n    const auto h = mod_of_linear_detail::hits(m, a, internal::safe_mod(b,\
    \ m), l, r);\n    if (!h.count) return -1;\n    const __int128_t offset = __int128_t(k\
    \ / h.count) * h.period;\n    if (offset >= n) return -1;\n    const long long\
    \ pos = kth_smallest_mod_of_linear(\n        h.count, h.period, h.step, h.start,\
    \ k % h.count);\n    return offset + pos < n ? static_cast<long long>(offset +\
    \ pos) : -1;\n}\n\nstruct ModOfLinearStats {\n    long long count;\n    __int128_t\
    \ sum, index_sum;\n};\n\ninline ModOfLinearStats range_stats_mod_of_linear(long\
    \ long n, long long m, long long a,\n                                        \
    \          long long b, long long l, long long r) {\n    assert(n >= 0 && m >\
    \ 0 && 0 <= l && l <= r && r <= m);\n    if (!n || l == r) return {};\n    if\
    \ (l == 0 && r == m) {\n        return {n, sum_of_mod_of_linear(n, m, a, b), __int128_t(n)\
    \ * (n - 1) / 2};\n    }\n    a = internal::safe_mod(a, m);\n    b = internal::safe_mod(b,\
    \ m);\n    // Write ai+b = mq+y. The two floors differ only for l <= y < r,\n\
    \    // where they are q and q-1. The difference of their squares is 2q-1.\n \
    \   using U = __uint128_t;\n    const auto left = generalized_floor_sum_table<U,\
    \ 1, 2>(n, m, a, b - l);\n    const auto right = generalized_floor_sum_table<U,\
    \ 1, 2>(n, m, a, b - r);\n    const U count = left[0][1] - right[0][1];\n    const\
    \ U indices = left[1][1] - right[1][1];\n    // Take differences modulo 2^128\
    \ before dividing. Since 0 <= q <= i,\n    // twice the selected quotient sum\
    \ fits exactly, even if the moments wrap.\n    const U quotients = (left[0][2]\
    \ - right[0][2] + count) / 2;\n    return {static_cast<long long>(count), __int128_t(a\
    \ * indices + b * count - m * quotients),\n            __int128_t(indices)};\n\
    }\n\ninline __int128_t range_sum_mod_of_linear(long long n, long long m, long\
    \ long a, long long b,\n                                          long long l,\
    \ long long r) {\n    return range_stats_mod_of_linear(n, m, a, b, l, r).sum;\n\
    }\n\ninline __int128_t inversion_count_mod_of_linear(long long n, long long m,\
    \ long long a, long long b) {\n    assert(n >= 0 && m > 0);\n    a = internal::safe_mod(a,\
    \ m);\n    if (n <= 1 || !a) return 0;\n    b = internal::safe_mod(b, m);\n  \
    \  // For i < j, the carry q(j)-q(i)-floor(a*(j-i)/m) is exactly [y_i > y_j].\n\
    \    // Sum by endpoint and by distance. Only the final count needs to fit.\n\
    \    using U = __uint128_t;\n    const auto q = generalized_floor_sum_table<U,\
    \ 1, 1>(n, m, a, b);\n    const auto d = b ? generalized_floor_sum_table<U, 1,\
    \ 1>(n, m, a, 0LL) : q;\n    return __int128_t(2 * q[1][1] - (n - 1) * q[0][1]\
    \ - n * d[0][1] + d[1][1]);\n}\n\ninline __int128_t sum_k_smallest_mod_of_linear(long\
    \ long n, long long m, long long a,\n                                        \
    \       long long b, long long k) {\n    assert(m > 0 && 0 <= k && k <= n);\n\
    \    if (!k) return 0;\n    if (k == n) return sum_of_mod_of_linear(n, m, a, b);\n\
    \    const long long x = kth_smallest_mod_of_linear(n, m, a, b, k - 1);\n    const\
    \ auto below = range_stats_mod_of_linear(n, m, a, b, 0, x);\n    return below.sum\
    \ + __int128_t(x) * (k - below.count);\n}\n\ninline __int128_t sum_k_largest_mod_of_linear(long\
    \ long n, long long m, long long a,\n                                        \
    \      long long b, long long k) {\n    assert(m > 0 && 0 <= k && k <= n);\n \
    \   if (!k) return 0;\n    return sum_of_mod_of_linear(n, m, a, b) - sum_k_smallest_mod_of_linear(n,\
    \ m, a, b, n - k);\n}\n\n// A run represents (index + t*index_step, value + t*value_step),\
    \ 0 <= t < count.\nstruct ModOfLinearRun {\n    long long index, value, index_step,\
    \ value_step, count;\n};\n\nnamespace mod_of_linear_detail {\n\n// After a record\
    \ at i of value x, the next improvement needs a step\n// (time, change) with -x\
    \ <= change < 0. The two steps (p, up), (q, -down)\n// generate all possible steps,\
    \ with p*down + q*up = m. When down > x,\n// any improving step must combine both\
    \ with positive coefficients.\n// Batch Euclidean subtractions, stopping as soon\
    \ as down <= x.\ntemplate <class F>\nvoid for_each_drop(long long n, long long\
    \ m, long long a, long long x, F emit) {\n    long long p = 1, q = 1, up = a,\
    \ down = m - a;\n    long long i = 0;\n    while (up && down && x && q < n - i)\
    \ {\n        if (down <= x) {\n            // Repeat the earliest feasible drop\
    \ until it can no longer fit.\n            const long long count = std::min(x\
    \ / down, (n - 1 - i) / q);\n            emit(i, x, q, down, count);\n       \
    \     i += count * q;\n            x -= count * down;\n        } else if (up >=\
    \ down) {\n            p += (up / down) * q;\n            up %= down;\n      \
    \  } else {\n            const long long steps = std::min(down / up, 1 + (down\
    \ - x - 1) / up);\n            q += steps * p;\n            down -= steps * up;\n\
    \        }\n    }\n}\n\ninline std::vector<ModOfLinearRun> records(long long n,\
    \ long long m, long long a,\n                                           long long\
    \ b, bool maxima) {\n    if (!n) return {};\n    std::vector<ModOfLinearRun> result;\n\
    \    // Reflect maxima into minima. The first run includes index zero.\n    for_each_drop(n,\
    \ m, maxima && a ? m - a : a, maxima ? m - 1 - b : b,\n                  [&](long\
    \ long i, long long x, long long q, long long drop, long long count) {\n     \
    \   const long long skip = i != 0;\n        const long long value = maxima ? m\
    \ - 1 - x : x;\n        const long long step = maxima ? drop : -drop;\n      \
    \  result.push_back({i + skip * q, value + skip * step, q, step, count + 1 - skip});\n\
    \    });\n    if (result.empty()) result.push_back({0, b, 0, 0, 1});\n    return\
    \ result;\n}\n\ninline __int128_t prefix_min_sum(long long n, long long m, long\
    \ long a, long long b) {\n    __int128_t result = __int128_t(n) * b;\n    for_each_drop(n,\
    \ m, a, b, [&](long long i, long long, long long q, long long drop, long long\
    \ count) {\n        // The t-th drop reduces the sum by drop * (n - i - t*q).\n\
    \        const __int128_t twice_average = __int128_t(2) * (n - i) - __int128_t(count\
    \ + 1) * q;\n        result -= __int128_t(drop) * count * twice_average / 2;\n\
    \    });\n    return result;\n}\n\n}  // namespace mod_of_linear_detail\n\ninline\
    \ std::vector<ModOfLinearRun> prefix_minima_mod_of_linear(long long n, long long\
    \ m,\n                                                              long long\
    \ a, long long b) {\n    assert(n >= 0 && m > 0);\n    return mod_of_linear_detail::records(n,\
    \ m, internal::safe_mod(a, m), internal::safe_mod(b, m), false);\n}\n\ninline\
    \ std::vector<ModOfLinearRun> prefix_maxima_mod_of_linear(long long n, long long\
    \ m,\n                                                              long long\
    \ a, long long b) {\n    assert(n >= 0 && m > 0);\n    return mod_of_linear_detail::records(n,\
    \ m, internal::safe_mod(a, m), internal::safe_mod(b, m), true);\n}\n\n// A constant-size\
    \ view of y[i] = (a*i + b) mod m, with local indices in [0, n).\nclass ModOfLinear\
    \ {\n    long long _n, _m, _a, _b;\n\n    long long term(long long i) const {\n\
    \        return static_cast<long long>((__int128_t(_a) * i + _b) % _m);\n    }\n\
    \n   public:\n    ModOfLinear(long long n, long long m, long long a, long long\
    \ b) : _n(n), _m(m) {\n        assert(n >= 0 && m > 0);\n        _a = internal::safe_mod(a,\
    \ m);\n        _b = internal::safe_mod(b, m);\n    }\n\n    long long size() const\
    \ { return _n; }\n    long long modulus() const { return _m; }\n    long long\
    \ period() const { return _m / std::gcd(_a, _m); }\n\n    long long operator[](long\
    \ long i) const {\n        assert(0 <= i && i < _n);\n        return term(i);\n\
    \    }\n\n    ModOfLinear slice(long long l, long long r) const {\n        assert(0\
    \ <= l && l <= r && r <= _n);\n        return ModOfLinear(r - l, _m, _a, term(l));\n\
    \    }\n\n    long long min() const {\n        assert(_n > 0);\n        return\
    \ mod_of_linear_detail::minimum(_n, _m, _a, _b);\n    }\n    long long max() const\
    \ { return max_of_mod_of_linear(_n, _m, _a, _b); }\n    long long argmin() const\
    \ { return argmin_of_mod_of_linear(_n, _m, _a, _b); }\n    long long argmax()\
    \ const { return argmax_of_mod_of_linear(_n, _m, _a, _b); }\n\n    long long distinct_count()\
    \ const { return count_distinct_mod_of_linear(_n, _m, _a, _b); }\n    long long\
    \ distinct_count(long long l, long long r) const {\n        return count_distinct_mod_of_linear(_n,\
    \ _m, _a, _b, l, r);\n    }\n    long long frequency(long long x) const {\n  \
    \      return frequency_mod_of_linear(_n, _m, _a, _b, x);\n    }\n    long long\
    \ count(long long l, long long r) const {\n        return count_mod_of_linear(_n,\
    \ _m, _a, _b, l, r);\n    }\n    long long first(long long l, long long r) const\
    \ {\n        return first_mod_of_linear(_n, _m, _a, _b, l, r);\n    }\n    long\
    \ long last(long long l, long long r) const {\n        return last_mod_of_linear(_n,\
    \ _m, _a, _b, l, r);\n    }\n    long long kth_index(long long l, long long r,\
    \ long long k) const {\n        return kth_index_mod_of_linear(_n, _m, _a, _b,\
    \ l, r, k);\n    }\n\n    // Rotating residues by -x puts the two neighbors at\
    \ opposite ends.\n    std::optional<long long> next_value(long long x) const {\n\
    \        assert(0 <= x && x <= _m);\n        if (!_n || x == _m) return std::nullopt;\n\
    \        const long long d = min_of_mod_of_linear(_n, _m, _a, _b - x);\n     \
    \   if (d >= _m - x) return std::nullopt;\n        return x + d;\n    }\n    std::optional<long\
    \ long> prev_value(long long x) const {\n        assert(0 <= x && x <= _m);\n\
    \        if (!_n || x == 0) return std::nullopt;\n        const long long d =\
    \ max_of_mod_of_linear(_n, _m, _a, _b - x);\n        if (d < _m - x) return std::nullopt;\n\
    \        return d - (_m - x);\n    }\n\n    long long kth_smallest(long long k)\
    \ const {\n        return kth_smallest_mod_of_linear(_n, _m, _a, _b, k);\n   \
    \ }\n    long long kth_largest(long long k) const {\n        assert(0 <= k &&\
    \ k < _n);\n        return kth_smallest(_n - 1 - k);\n    }\n    // The k-th index\
    \ after sorting by (value, index).\n    long long kth_smallest_index(long long\
    \ k) const {\n        const long long x = kth_smallest(k);\n        return kth_index(x,\
    \ x + 1, k - count(0, x));\n    }\n\n    __int128_t sum() const { return sum_of_mod_of_linear(_n,\
    \ _m, _a, _b); }\n    __int128_t sum(long long l, long long r) const { return\
    \ stats(l, r).sum; }\n    ModOfLinearStats stats(long long l, long long r) const\
    \ {\n        return range_stats_mod_of_linear(_n, _m, _a, _b, l, r);\n    }\n\
    \    __int128_t sum_k_smallest(long long k) const {\n        return sum_k_smallest_mod_of_linear(_n,\
    \ _m, _a, _b, k);\n    }\n    __int128_t sum_k_largest(long long k) const {\n\
    \        return sum_k_largest_mod_of_linear(_n, _m, _a, _b, k);\n    }\n    __int128_t\
    \ inversion_count() const {\n        return inversion_count_mod_of_linear(_n,\
    \ _m, _a, _b);\n    }\n\n    std::vector<ModOfLinearRun> prefix_minima() const\
    \ {\n        return mod_of_linear_detail::records(_n, _m, _a, _b, false);\n  \
    \  }\n    std::vector<ModOfLinearRun> prefix_maxima() const {\n        return\
    \ mod_of_linear_detail::records(_n, _m, _a, _b, true);\n    }\n    __int128_t\
    \ sum_prefix_min() const {\n        return mod_of_linear_detail::prefix_min_sum(_n,\
    \ _m, _a, _b);\n    }\n    __int128_t sum_prefix_max() const {\n        return\
    \ __int128_t(_n) * (_m - 1) -\n               mod_of_linear_detail::prefix_min_sum(_n,\
    \ _m, _a ? _m - _a : 0, _m - 1 - _b);\n    }\n};\n\n}  // namespace m1une::math\n\
    \n#endif  // M1UNE_MATH_MOD_OF_LINEAR_HPP\n"
  dependsOn:
  - math/generalized_floor_sum.hpp
  - math/number_theory.hpp
  isVerificationFile: false
  path: math/mod_of_linear.hpp
  requiredBy:
  - math/all.hpp
  timestamp: '2026-12-24 00:40:15+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/math/mod_of_linear.test.cpp
  - verify/math/math_algorithms.test.cpp
documentation_of: math/mod_of_linear.hpp
layout: document
title: Mod of Linear
---

## Overview

`m1une::math::ModOfLinear` represents the sequence
$y_i=(ai+b)\bmod m$ for $0\le i<n$, taking remainders in $[0,m)$.
It stores four integers, so even a sequence of length $10^{18}$ can be
queried directly. The [free functions](https://m1une.github.io/m1une_library/math/mod_of_linear.hpp#functions)
are also available for one-off queries.

Use `slice(L, R)` to select an **index interval** and `count(l, r)` or
`stats(l, r)` to filter by a **value interval**. Positions returned by a
slice start at zero. Add `L` to a successful position to recover its
original index.

<!-- verify-run -->
```cpp
#include "math/mod_of_linear.hpp"
#include <cassert>

int main() {
    using m1une::math::ModOfLinear;
    ModOfLinear seq(8, 10, 4, 1); // 1, 5, 9, 3, 7, 1, 5, 9
    assert(seq.period() == 5 && seq.distinct_count() == 5);
    assert(seq.frequency(5) == 2);
    auto hits = seq.stats(3, 8); // Positions 1, 3, 4, 6
    assert(hits.count == 4 && hits.sum == 20 && hits.index_sum == 14);
    assert(seq.kth_index(3, 8, 2) == 4);  // Third hit in index order
    assert(seq.kth_smallest_index(1) == 5); // Second 1 in sorted order
    assert(seq.prev_value(5) == 3 && seq.next_value(5) == 5);

    auto part = seq.slice(2, 6); // 9, 3, 7, 1
    assert(part.first(3, 8) == 1 && part.sum(3, 8) == 10);
    assert(part.inversion_count() == 5);
    assert(part.sum_prefix_min() == 16); // 9 + 3 + 3 + 1
}
```

## Methods

Require `n >= 0` and `m > 0`. Both `a` and `b` may be any signed 64-bit
integers. All ranks are zero-based. Queries leave the sequence unchanged
and use $O(1)$ space apart from returned vectors. Sums and inversion counts
are exact signed 128-bit integers. In the bounds below, $C=2+n+m$ and
$\log m$ stands for $\log_2(m+1)$.

| Method | Result | Time |
| --- | --- | --- |
| `ModOfLinear(long long n, long long m, long long a, long long b)` | Stores the length, modulus and normalized coefficients. | $O(1)$ |
| `long long size() const` | Number of terms. | $O(1)$ |
| `long long modulus() const` | Modulus `m`. | $O(1)$ |
| `long long period() const` | Least positive period of the infinite progression, even if `n` is smaller. | $O(\log m)$ |
| `long long operator[](long long i) const` | Term at `0 <= i < n`. | $O(1)$ |
| `ModOfLinear slice(long long l, long long r) const` | Independent sequence with terms from indices `[l, r)`. Requires `0 <= l <= r <= n`. | $O(1)$ |

### Values and positions

The four extrema queries require `n > 0`. For all methods below taking
`l, r`, require `0 <= l <= r <= m`. An empty range contains no matches.

| Method | Result | Time |
| --- | --- | --- |
| `long long min() const` | Minimum value. | $O(\log m)$ |
| `long long max() const` | Maximum value. | $O(\log m)$ |
| `long long argmin() const` | First index of the minimum. | $O(\log m)$ |
| `long long argmax() const` | First index of the maximum. | $O(\log m)$ |
| `long long distinct_count() const` | Number of different values. | $O(\log m)$ |
| `long long distinct_count(long long l, long long r) const` | Number of different values in `[l, r)`. | $O(\log m)$ |
| `long long frequency(long long x) const` | Number of occurrences of `x`, for `0 <= x < m`. | $O(\log m)$ |
| `long long count(long long l, long long r) const` | Number of terms in `[l, r)`, counting duplicates. | $O(\log m)$ |
| `long long first(long long l, long long r) const` | First matching index, or `-1`. | $O(\log m)$ |
| `long long last(long long l, long long r) const` | Last matching index, or `-1`. | $O(\log m)$ |
| `long long kth_index(long long l, long long r, long long k) const` | Matching index of rank `k` in **index order**, or `-1` if absent. Requires `k >= 0`. | $O(\log^2 m)$ |
| `std::optional<long long> prev_value(long long x) const` | Largest value strictly below `x`, or `std::nullopt`. Requires `0 <= x <= m`. | $O(\log m)$ |
| `std::optional<long long> next_value(long long x) const` | Smallest value at least `x`, or `std::nullopt`. Requires `0 <= x <= m`. | $O(\log m)$ |

### Ranks and sums

Ranks require `0 <= k < n`. The two sums of `k` terms accept `0 <= k <= n`.
Equal values contribute separately. `ModOfLinearStats` contains `long long count`,
`__int128_t sum` and `__int128_t index_sum`. For a slice starting at `L`, add
`__int128_t(L) * count` to `index_sum` to obtain the original index sum.

| Method | Result | Time |
| --- | --- | --- |
| `long long kth_smallest(long long k) const` | Value of rank `k` in ascending order. | $O(\log^2 m)$ |
| `long long kth_largest(long long k) const` | Value of rank `k` in descending order. | $O(\log^2 m)$ |
| `long long kth_smallest_index(long long k) const` | Original index of rank `k` after sorting by `(value, index)`. | $O(\log^2 m)$ |
| `__int128_t sum() const` | Sum of all terms. | $O(\log m)$ |
| `__int128_t sum(long long l, long long r) const` | Sum of terms in `[l, r)`. | $O(\log C)$ |
| `ModOfLinearStats stats(long long l, long long r) const` | Count, value sum and index sum of matches in `[l, r)`. | $O(\log C)$ |
| `__int128_t sum_k_smallest(long long k) const` | Sum of the smallest `k` terms. | $O(\log^2 m+\log C)$ |
| `__int128_t sum_k_largest(long long k) const` | Sum of the largest `k` terms. | $O(\log^2 m+\log C)$ |
| `__int128_t inversion_count() const` | Number of pairs $i<j$ with $y_i>y_j$. | $O(\log C)$ |

## Prefix records

A minimum record occurs at index zero and whenever a value is strictly
smaller than every preceding value. Maximum records use the opposite
inequality. Each `ModOfLinearRun` describes `count` consecutive records
in increasing index order. Its five fields are `long long`. For
`0 <= t < count` the record is at `index + t * index_step` and its
value is `value + t * value_step`. Runs never share a record. The vector
contains $O(\log m)$ runs even when every index sets a record.

The two sums include **every nonempty prefix**, including those where the
extremum stays unchanged. They do not allocate a vector. An empty sequence
gives empty vectors and zero sums.

| Method | Result | Time |
| --- | --- | --- |
| `std::vector<ModOfLinearRun> prefix_minima() const` | Compressed minimum records. | $O(\log m)$ |
| `std::vector<ModOfLinearRun> prefix_maxima() const` | Compressed maximum records. | $O(\log m)$ |
| `__int128_t sum_prefix_min() const` | Sum of the running minima. | $O(\log m)$ |
| `__int128_t sum_prefix_max() const` | Sum of the running maxima. | $O(\log m)$ |

<!-- verify-run -->
```cpp
#include "math/mod_of_linear.hpp"
#include <cassert>

int main() {
    constexpr long long n = 1'000'000'000'000'000'000LL;
    m1une::math::ModOfLinear descending(n, n, -1, -1);
    auto runs = descending.prefix_minima();
    assert(runs.size() == 1 && runs[0].count == n);
    assert(runs[0].index_step == 1 && runs[0].value_step == -1);
    assert(descending.sum_prefix_min() == __int128_t(n) * (n - 1) / 2);
}
```

## Functions

The common arguments satisfy `n >= 0` and `m > 0`. Extrema and their
positions require `n > 0`. Bounds `0 <= l <= r <= m` refer to **residues**.
The count includes every occurrence. Position searches by value interval return `-1`
if no index matches. An empty sequence has count and sum zero.
In the two sums of `k` terms, `0 <= k <= n` is a count. Equal residues are
taken as many times as needed. All sums are exact. Let $C=2+n+m$ in the
complexity bounds for the conditional and ranked sums.

| Function | Result | Time |
| --- | --- | --- |
| `long long min_of_mod_of_linear(long long n, long long m, long long a, long long b)` | Minimum residue. | $O(\log m)$ |
| `long long max_of_mod_of_linear(long long n, long long m, long long a, long long b)` | Maximum residue. | $O(\log m)$ |
| `long long argmin_of_mod_of_linear(long long n, long long m, long long a, long long b)` | First index of the minimum. | $O(\log m)$ |
| `long long argmax_of_mod_of_linear(long long n, long long m, long long a, long long b)` | First index of the maximum. | $O(\log m)$ |
| `__int128_t sum_of_mod_of_linear(long long n, long long m, long long a, long long b)` | Exact sum of the residues. | $O(\log m)$ |
| `long long count_mod_of_linear(long long n, long long m, long long a, long long b, long long l, long long r)` | Number of indices with $l\le y_i<r$. | $O(\log m)$ |
| `__int128_t range_sum_mod_of_linear(long long n, long long m, long long a, long long b, long long l, long long r)` | Sum of all residues in `[l, r)`. | $O(\log C)$ |
| `__int128_t sum_k_smallest_mod_of_linear(long long n, long long m, long long a, long long b, long long k)` | Sum of the smallest `k` residues. | $O(\log^2 m + \log C)$ |
| `__int128_t sum_k_largest_mod_of_linear(long long n, long long m, long long a, long long b, long long k)` | Sum of the largest `k` residues. | $O(\log^2 m + \log C)$ |
| `long long count_distinct_mod_of_linear(long long n, long long m, long long a, long long b)` | Number of distinct residues. | $O(\log m)$ |
| `long long count_distinct_mod_of_linear(long long n, long long m, long long a, long long b, long long l, long long r)` | Number of distinct residues in `[l, r)`. | $O(\log m)$ |
| `long long frequency_mod_of_linear(long long n, long long m, long long a, long long b, long long x)` | Occurrences of `0 <= x < m`. | $O(\log m)$ |
| `long long kth_index_mod_of_linear(long long n, long long m, long long a, long long b, long long l, long long r, long long k)` | Matching index of zero-based rank `k >= 0`, or `-1`. | $O(\log^2 m)$ |
| `ModOfLinearStats range_stats_mod_of_linear(long long n, long long m, long long a, long long b, long long l, long long r)` | Count, value sum and index sum for `[l, r)`. | $O(\log C)$ |
| `__int128_t inversion_count_mod_of_linear(long long n, long long m, long long a, long long b)` | Strict inversion count. | $O(\log C)$ |
| `std::vector<ModOfLinearRun> prefix_minima_mod_of_linear(long long n, long long m, long long a, long long b)` | Compressed minimum records. | $O(\log m)$ |
| `std::vector<ModOfLinearRun> prefix_maxima_mod_of_linear(long long n, long long m, long long a, long long b)` | Compressed maximum records. | $O(\log m)$ |
| `long long first_mod_of_linear(long long n, long long m, long long a, long long b, long long l, long long r)` | First matching index. | $O(\log m)$ |
| `long long last_mod_of_linear(long long n, long long m, long long a, long long b, long long l, long long r)` | Last matching index. | $O(\log m)$ |
| `long long kth_smallest_mod_of_linear(long long n, long long m, long long a, long long b, long long k)` | Value at zero-based rank `k` after sorting with duplicates. Requires `0 <= k < n`. | $O(\log^2 m)$ |

For an **index** interval `[L, R)`, use `ModOfLinear(n, m, a, b).slice(L, R)`.

## Example

<!-- verify-run -->
```cpp
#include "math/mod_of_linear.hpp"
#include <cassert>

int main() {
    using namespace m1une::math;
    // 4, 1, 8, 5, 2, 9, 6
    assert(min_of_mod_of_linear(7, 10, -3, 4) == 1);
    assert(argmax_of_mod_of_linear(7, 10, -3, 4) == 5);
    assert(sum_of_mod_of_linear(7, 10, -3, 4) == 35);
    assert(count_mod_of_linear(7, 10, -3, 4, 2, 6) == 3);
    assert(range_sum_mod_of_linear(7, 10, -3, 4, 2, 6) == 11);
    assert(sum_k_smallest_mod_of_linear(7, 10, -3, 4, 3) == 7);
    assert(sum_k_largest_mod_of_linear(7, 10, -3, 4, 2) == 17);
    assert(first_mod_of_linear(7, 10, -3, 4, 2, 6) == 0);
    assert(last_mod_of_linear(7, 10, -3, 4, 2, 6) == 4);
    assert(kth_smallest_mod_of_linear(7, 10, -3, 4, 2) == 4);
}
```

## How it works

After normalizing $a,b$ into $[0,m)$, the minimum is either $b$ or the
first residue after crossing a multiple $qm$. For $a>0$, that residue
is $(b-qm)\bmod a$. Traversing the positive quotients in reverse gives
a new progression with step $m\bmod a$ and modulus $a$. The moduli
therefore decrease as in Euclid's algorithm.

Let $g=\gcd(a,m)$. Reachable residues over a full period differ by $g$.
Their first indices form a modular progression modulo $m/g$, using the
inverse of $a/g$ for the step. Minimizing this progression finds the first
hit of a residue interval. Reversing the input gives the last hit.
Each period of length $m/g$ visits each reachable residue once. For `kth_index`,
skip whole periods, select the remaining rank among hit positions in a
single period and check that the result is inside the finite sequence.

For counts, shifting $ai+b$ by $m-x$ increases its quotient by one exactly
when $y_i\ge x$. Two
[floor sums](https://m1une.github.io/m1une_library/math/number_theory.hpp#floor-sum)
give an interval count. Binary search on the residue gives the requested
rank. The sum uses unsigned 128-bit arithmetic for cancellation and fits
in signed 128 bits because it is at most $n(m-1)$.

For conditional sums, write $ai+b=mq_i+y_i$ and let
$h_i(x)=\lfloor(ai+b-x)/m\rfloor$. The difference $h_i(l)-h_i(r)$
is the indicator of $l\le y_i<r$. On that interval the two terms are
$q_i$ and $q_i-1$, so the difference of their squares is $2q_i-1$.
Two [floor moment tables](https://m1une.github.io/m1une_library/math/generalized_floor_sum.hpp)
therefore give the selected count, index sum and quotient sum. A rank query
finds the cutoff for the smallest `k` terms. Sum strictly smaller values,
then fill any remaining places with the cutoff itself.

### Inversions

For $i<j$, adding $a(j-i)$ to $ai+b$ produces an extra carry exactly when
$y_i>y_j$. With $q_i=\lfloor(ai+b)/m\rfloor$, the indicator is
$q_j-q_i-\lfloor a(j-i)/m\rfloor$. Summing by endpoint and by distance
reduces the count to two floor moment tables of degree one.

### Compressing records

For $0<a<m$, start with steps $(1,a)$ and $(1,-(m-a))$. Write the
current steps as $(p,u)$ and $(q,-d)$ with $pd+qu=m$. These steps generate every pair of index and value changes
consistent with the progression. At a minimum record of value $x$, a
better value requires a change in $[-x,0)$.

If $d>x$, an improving step must combine both steps with positive
integer coefficients. Add whole multiples of one step to the other,
as in the Euclidean algorithm, stopping as soon as $d\le x$. Now the
earliest improvement is $q$ positions away. Repeat that drop until it no
longer fits, then continue the reduction. A quotient interrupted by a
drop leaves $x<u$, so it finishes in at most one further batch. This
bounds the run count by $O(\log m)$. For prefix sums, a drop of $d$ at
index $i$ reduces the total by $d(n-i)$. The contributions within a run
form an arithmetic progression. Applying the reflection
$y\mapsto m-1-y$ gives the maximum queries.
