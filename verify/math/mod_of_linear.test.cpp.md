---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: math/generalized_floor_sum.hpp
    title: Generalized Floor Sum
  - icon: ':heavy_check_mark:'
    path: math/mod_of_linear.hpp
    title: Mod of Linear
  - icon: ':heavy_check_mark:'
    path: math/number_theory.hpp
    title: Number Theory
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
    PROBLEM: https://judge.yosupo.jp/problem/min_of_mod_of_linear
    links:
    - https://judge.yosupo.jp/problem/min_of_mod_of_linear
  bundledCode: "#line 1 \"verify/math/mod_of_linear.test.cpp\"\n#define PROBLEM \"\
    https://judge.yosupo.jp/problem/min_of_mod_of_linear\"\n\n#line 1 \"math/mod_of_linear.hpp\"\
    \n\n\n\n#include <algorithm>\n#include <cassert>\n#include <cstdint>\n#include\
    \ <numeric>\n#include <optional>\n#include <vector>\n\n#line 1 \"math/generalized_floor_sum.hpp\"\
    \n\n\n\n#include <array>\n#line 7 \"math/generalized_floor_sum.hpp\"\n#include\
    \ <type_traits>\n#include <utility>\n\nnamespace m1une {\nnamespace math {\n\n\
    template <class T, int MaxPower, int MaxFloorPower>\nusing GeneralizedFloorSumTable\
    \ =\n    std::array<std::array<T, MaxFloorPower + 1>, MaxPower + 1>;\n\nnamespace\
    \ generalized_floor_sum_detail {\n\nusing SignedWide = __int128_t;\nusing UnsignedWide\
    \ = __uint128_t;\n\ntemplate <class T>\nT from_wide(SignedWide value) {\n    bool\
    \ negative = value < 0;\n    UnsignedWide magnitude;\n    if (negative) {\n  \
    \      magnitude = static_cast<UnsignedWide>(-(value + 1));\n        ++magnitude;\n\
    \    } else {\n        magnitude = static_cast<UnsignedWide>(value);\n    }\n\n\
    \    T result = T();\n    T binary_place = T(1);\n    while (magnitude > 0) {\n\
    \        if ((magnitude & 1) != 0) result += binary_place;\n        magnitude\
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
    \n\n#line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line 6 \"utilities/fast_io.hpp\"\
    \n#include <cerrno>\n#include <charconv>\n#include <cstddef>\n#include <cstdio>\n\
    #include <cstdlib>\n#line 12 \"utilities/fast_io.hpp\"\n#include <cstring>\n#include\
    \ <iterator>\n#include <string>\n#include <sys/stat.h>\n#line 18 \"utilities/fast_io.hpp\"\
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
    \ m1une\n\n\n#line 5 \"verify/math/mod_of_linear.test.cpp\"\n\n#line 8 \"verify/math/mod_of_linear.test.cpp\"\
    \n#include <climits>\n#line 11 \"verify/math/mod_of_linear.test.cpp\"\n#include\
    \ <random>\n#line 14 \"verify/math/mod_of_linear.test.cpp\"\n\nusing namespace\
    \ m1une::math;\nusing ll = long long;\n\nvoid check(int n, ll m, ll a, ll b, ll\
    \ l, ll r) {\n    std::vector<ll> values;\n    const ModOfLinear seq(n, m, a,\
    \ b);\n    assert(seq.size() == n && seq.modulus() == m);\n    __int128_t sum\
    \ = 0, selected = 0, index_sum = 0;\n    std::vector<ll> distinct;\n    int count\
    \ = 0, first = -1, last = -1;\n    for (int i = 0; i < n; ++i) {\n        ll x\
    \ = (__int128_t(i) * a + b) % m;\n        if (x < 0) x += m;\n        assert(seq[i]\
    \ == x);\n        values.push_back(x);\n        sum += x;\n        if (l <= x\
    \ && x < r) {\n            assert(seq.kth_index(l, r, count) == i);\n        \
    \    ++count;\n            index_sum += i;\n            if (std::find(distinct.begin(),\
    \ distinct.end(), x) == distinct.end()) distinct.push_back(x);\n            selected\
    \ += x;\n            if (first == -1) first = i;\n            last = i;\n    \
    \    }\n    }\n    assert(seq.kth_index(l, r, count) == -1 && seq.kth_index(l,\
    \ r, LLONG_MAX) == -1);\n    assert(seq.distinct_count(l, r) == ll(distinct.size()));\n\
    \    assert(count_distinct_mod_of_linear(n, m, a, b, l, r) == ll(distinct.size()));\n\
    \    assert(seq.first(l, r) == first && seq.last(l, r) == last && seq.count(l,\
    \ r) == count);\n    const auto stats = seq.stats(l, r);\n    assert(stats.sum\
    \ == selected && stats.index_sum == index_sum && stats.count == count);\n    assert(seq.sum()\
    \ == sum && seq.sum(l, r) == selected);\n    assert(sum_of_mod_of_linear(n, m,\
    \ a, b) == sum);\n    assert(range_sum_mod_of_linear(n, m, a, b, l, r) == selected);\n\
    \    assert(count_mod_of_linear(n, m, a, b, l, r) == count);\n    assert(first_mod_of_linear(n,\
    \ m, a, b, l, r) == first);\n    assert(last_mod_of_linear(n, m, a, b, l, r) ==\
    \ last);\n    assert(sum_k_smallest_mod_of_linear(n, m, a, b, 0) == 0);\n    assert(sum_k_largest_mod_of_linear(n,\
    \ m, a, b, n) == sum);\n    if (!n) return;\n    auto lo = std::min_element(values.begin(),\
    \ values.end());\n    auto hi = std::max_element(values.begin(), values.end());\n\
    \    assert(min_of_mod_of_linear(n, m, a, b) == *lo);\n    assert(max_of_mod_of_linear(n,\
    \ m, a, b) == *hi);\n    assert(argmin_of_mod_of_linear(n, m, a, b) == lo - values.begin());\n\
    \    assert(argmax_of_mod_of_linear(n, m, a, b) == hi - values.begin());\n   \
    \ std::sort(values.begin(), values.end());\n    __int128_t prefix = 0;\n    for\
    \ (int k = 0; k < n; ++k) {\n        prefix += values[k];\n        if ((l == 0\
    \ && r == m) || k == n / 2) {\n            assert(sum_k_smallest_mod_of_linear(n,\
    \ m, a, b, k + 1) == prefix);\n            assert(sum_k_largest_mod_of_linear(n,\
    \ m, a, b, n - k - 1) == sum - prefix);\n        }\n        assert(kth_smallest_mod_of_linear(n,\
    \ m, a, b, k) == values[k]);\n    }\n}\n\nvoid check_records(const ModOfLinear&\
    \ seq, const std::vector<ll>& values, bool maxima) {\n    const auto runs = maxima\
    \ ? seq.prefix_maxima() : seq.prefix_minima();\n    std::vector<std::pair<ll,\
    \ ll>> expected, actual;\n    __int128_t sum = 0;\n    ll best = 0;\n    for (ll\
    \ i = 0; i < seq.size(); ++i) {\n        if (!i || (maxima ? values[i] > best\
    \ : values[i] < best)) {\n            best = values[i];\n            expected.emplace_back(i,\
    \ best);\n        }\n        sum += best;\n    }\n    for (const auto& run : runs)\
    \ {\n        assert(1 <= run.count && run.count <= seq.size());\n        for (ll\
    \ i = 0; i < run.count; ++i) {\n            actual.emplace_back(run.index + i\
    \ * run.index_step, run.value + i * run.value_step);\n        }\n    }\n    assert(actual\
    \ == expected);\n    assert((maxima ? seq.sum_prefix_max() : seq.sum_prefix_min())\
    \ == sum);\n}\n\nvoid check_sequence(int n, ll m, ll a, ll b) {\n    const ModOfLinear\
    \ seq(n, m, a, b);\n    std::vector<ll> values;\n    ll inversions = 0;\n    for\
    \ (int i = 0; i < n; ++i) {\n        ll y = (__int128_t(a) * i + b) % m;\n   \
    \     if (y < 0) y += m;\n        for (ll x : values) inversions += x > y;\n \
    \       values.push_back(y);\n    }\n    assert(seq.inversion_count() == inversions);\n\
    \    check_records(seq, values, false);\n    check_records(seq, values, true);\n\
    \    const auto minima = prefix_minima_mod_of_linear(n, m, a, b);\n    const auto\
    \ maxima = prefix_maxima_mod_of_linear(n, m, a, b);\n    assert(minima.size()\
    \ == seq.prefix_minima().size() && maxima.size() == seq.prefix_maxima().size());\n\
    \n    auto view = seq.slice(n / 3, n);\n    assert(view.size() == n - n / 3 &&\
    \ seq.slice(n, n).size() == 0);\n    for (int i = 0; i < view.size(); ++i) assert(view[i]\
    \ == values[n / 3 + i]);\n    if (n) {\n        assert(view.argmin() == std::min_element(values.begin()\
    \ + n / 3, values.end()) - (values.begin() + n / 3));\n        assert(seq.argmin()\
    \ == std::min_element(values.begin(), values.end()) - values.begin());\n     \
    \   assert(seq.argmax() == std::max_element(values.begin(), values.end()) - values.begin());\n\
    \        assert(seq.min() == values[seq.argmin()] && seq.max() == values[seq.argmax()]);\n\
    \    }\n\n    std::vector<int> order(n);\n    std::iota(order.begin(), order.end(),\
    \ 0);\n    std::stable_sort(order.begin(), order.end(), [&](int i, int j) { return\
    \ values[i] < values[j]; });\n    std::sort(values.begin(), values.end());\n \
    \   for (int k = 0; k < n; ++k) {\n        assert(seq.kth_smallest(k) == values[k]\
    \ && seq.kth_largest(k) == values[n - k - 1]);\n        assert(seq.kth_smallest_index(k)\
    \ == order[k]);\n    }\n    auto check_at = [&](ll x) {\n        const auto it\
    \ = std::lower_bound(values.begin(), values.end(), x);\n        std::optional<ll>\
    \ prev, next;\n        if (it != values.begin()) prev = *(it - 1);\n        if\
    \ (it != values.end()) next = *it;\n        assert(seq.prev_value(x) == prev &&\
    \ seq.next_value(x) == next);\n        if (x < m) assert(seq.frequency(x) == std::count(values.begin(),\
    \ values.end(), x));\n    };\n    if (m < 30) {\n        for (ll x = 0; x <= m;\
    \ ++x) check_at(x);\n    } else {\n        for (ll x : {0LL, m / 2, m - 1, m})\
    \ check_at(x);\n        for (ll x : values) check_at(x);\n    }\n    assert(seq.period()\
    \ == m / std::gcd(a % m, m));\n    const ll distinct = std::unique(values.begin(),\
    \ values.end()) - values.begin();\n    assert(seq.distinct_count() == distinct\
    \ && count_distinct_mod_of_linear(n, m, a, b) == distinct);\n}\n\nvoid check_large(std::mt19937_64&\
    \ rng) {\n    for (int t = 0; t < 100; ++t) {\n        const ll n = LLONG_MAX\
    \ - ll(rng() % 1000);\n        const ll m = t % 2 ? LLONG_MAX - ll(rng() % 1000)\
    \ : ll(rng() % 100000) + 1;\n        const ll a = ll(rng()), b = ll(rng());\n\
    \        const ModOfLinear seq(n, m, a, b);\n        const ModOfLinear rev(n,\
    \ m, -(a % m), seq[n - 1]);\n        const ll period = seq.period();\n       \
    \ const __int128_t ties = __int128_t(n / period) * (n - period + n % period) /\
    \ 2;\n        assert(seq.inversion_count() + rev.inversion_count() + ties == __int128_t(n)\
    \ * (n - 1) / 2);\n\n        ll l = rng() % m, r = rng() % m;\n        if (l >\
    \ r) std::swap(l, r);\n        ++r;\n        const auto stats = seq.stats(l, r);\n\
    \        assert(stats.count == seq.count(l, r));\n        assert(stats.index_sum\
    \ + rev.stats(l, r).index_sum == __int128_t(n - 1) * stats.count);\n        if\
    \ (stats.count) {\n            const ll k = rng() % stats.count;\n           \
    \ const ll pos = seq.kth_index(l, r, k);\n            assert(0 <= pos && pos <\
    \ n && l <= seq[pos] && seq[pos] < r);\n            assert(seq.slice(0, pos).count(l,\
    \ r) == k);\n        }\n        assert(seq.kth_index(l, r, stats.count) == -1);\n\
    \        for (bool maxima : {false, true}) {\n            const auto runs = maxima\
    \ ? seq.prefix_maxima() : seq.prefix_minima();\n            for (const auto& run\
    \ : runs) {\n                const ll i = run.index + (run.count - 1) * run.index_step;\n\
    \                const ll x = run.value + (run.count - 1) * run.value_step;\n\
    \                assert(seq[i] == x);\n                const auto prefix = seq.slice(0,\
    \ i + 1);\n                assert((maxima ? prefix.argmax() : prefix.argmin())\
    \ == i);\n            }\n            const auto& last = runs.back();\n       \
    \     assert(last.index + (last.count - 1) * last.index_step == (maxima ? seq.argmax()\
    \ : seq.argmin()));\n        }\n    }\n}\n\nvoid test_mod_of_linear() {\n    for\
    \ (int m = 1; m <= 7; ++m) {\n        for (int a = 0; a < m; ++a) for (int b =\
    \ 0; b < m; ++b) {\n            for (int n = 0; n <= m + 2; ++n) {\n         \
    \       check_sequence(n, m, a, b);\n                for (int l = 0; l <= m; ++l)\
    \ for (int r = l; r <= m; ++r) {\n                    check(n, m, a, b, l, r);\n\
    \                }\n            }\n        }\n    }\n    std::mt19937_64 rng(213);\n\
    \    for (int t = 0; t < 300; ++t) {\n        const ll m = t % 2 ? ll(rng() %\
    \ LLONG_MAX) + 1 : ll(rng() % 100 + 1);\n        ll l = rng() % m, r = rng() %\
    \ m;\n        if (l > r) std::swap(l, r);\n        const ll a = ll(rng()), b =\
    \ ll(rng());\n        const int n = rng() % 23;\n        check(n, m, a, b, l,\
    \ r + 1);\n        check_sequence(n, m, a, b);\n    }\n    check_large(rng);\n\
    \    const ll m = LLONG_MAX;\n    check_sequence(29, m, LLONG_MIN, LLONG_MIN);\n\
    \    check_sequence(29, 1, LLONG_MIN, LLONG_MIN);\n    check_sequence(50, 12,\
    \ -8, 7);\n    check(29, m, LLONG_MIN, LLONG_MIN, 0, m);\n    check(10, m, 0,\
    \ LLONG_MIN, m - 1, m);\n    check(30, m - 1, LLONG_MIN, LLONG_MAX, 1, m - 2);\n\
    \    // One full descending period. The unreduced arithmetic sum exceeds 128 bits.\n\
    \    assert(sum_of_mod_of_linear(m, m, -1, -1) == __int128_t(m) * (m - 1) / 2);\n\
    \    const ll k = m / 2;\n    assert(range_sum_mod_of_linear(m, m, -1, -1, k,\
    \ m) == __int128_t(m - k) * (m - 1 + __int128_t(k)) / 2);\n    assert(sum_k_smallest_mod_of_linear(m,\
    \ m, -1, -1, k) == __int128_t(k) * (k - 1) / 2);\n    assert(sum_k_largest_mod_of_linear(m,\
    \ m, 0, -1, k) == __int128_t(k) * (m - 1));\n    const ModOfLinear desc(m, m,\
    \ -1, -1);\n    const __int128_t triangle = __int128_t(m) * (m - 1) / 2;\n   \
    \ const auto mins = desc.prefix_minima();\n    assert(mins.size() == 1 && mins[0].count\
    \ == m && mins[0].value_step == -1);\n    assert(desc.sum_prefix_min() == triangle\
    \ && desc.sum_prefix_max() == 2 * triangle);\n    assert(desc.inversion_count()\
    \ == triangle && desc.distinct_count() == m);\n    assert(desc.stats(k, m).index_sum\
    \ == __int128_t(m - k) * (m - k - 1) / 2);\n    assert(desc.kth_index(1, m, m\
    \ - 2) == m - 2 && desc.kth_index(1, m, m - 1) == -1);\n    assert(desc.kth_smallest_index(k)\
    \ == m - 1 - k && desc.frequency(0) == 1);\n    assert(desc.slice(m - 2, m).sum()\
    \ == 1);\n    assert(desc.prev_value(m) == m - 1 && desc.next_value(m - 1) ==\
    \ m - 1);\n    assert(desc.sum_k_smallest(k) + desc.sum_k_largest(m - k) == triangle);\n\
    \    const ModOfLinear asc(m, m, 1, 0);\n    assert(asc.inversion_count() == 0\
    \ && asc.sum_prefix_max() == triangle);\n    assert(asc.prefix_maxima().size()\
    \ == 1 && asc.prefix_maxima()[0].count == m);\n    const ModOfLinear constant(m,\
    \ m, 0, -1);\n    assert(constant.period() == 1 && constant.frequency(m - 1) ==\
    \ m);\n    assert(constant.kth_index(m - 1, m, m - 1) == m - 1);\n    assert(constant.kth_smallest_index(m\
    \ - 1) == m - 1);\n    assert(constant.sum_prefix_min() == 2 * triangle && constant.inversion_count()\
    \ == 0);\n    assert(ModOfLinear(m, 2, 1, 0).inversion_count() == __int128_t(k)\
    \ * (k + 1) / 2);\n    assert(argmin_of_mod_of_linear(m, m, -1, -1) == m - 1);\n\
    \    assert(first_mod_of_linear(m, m, -1, -1, 0, 2) == m - 2);\n    assert(last_mod_of_linear(m,\
    \ m, -1, -1, 0, 2) == m - 1);\n    assert(count_mod_of_linear(m, m, -1, -1, 1,\
    \ m) == m - 1);\n    assert(kth_smallest_mod_of_linear(m, m, -1, -1, m - 1) ==\
    \ m - 1);\n}\n\nint main() {\n    test_mod_of_linear();\n    m1une::utilities::FastInput\
    \ in;\n    m1une::utilities::FastOutput out;\n    int t;\n    in >> t;\n    while\
    \ (t--) {\n        ll n, m, a, b;\n        in >> n >> m >> a >> b;\n        const\
    \ ModOfLinear seq(n, m, a, b);\n        const auto last = seq.prefix_minima().back();\n\
    \        assert(last.value + (last.count - 1) * last.value_step == seq.min());\n\
    \        out << seq.min() << '\\n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/min_of_mod_of_linear\"\n\
    \n#include \"../../math/mod_of_linear.hpp\"\n#include \"../../utilities/fast_io.hpp\"\
    \n\n#include <algorithm>\n#include <cassert>\n#include <climits>\n#include <numeric>\n\
    #include <optional>\n#include <random>\n#include <utility>\n#include <vector>\n\
    \nusing namespace m1une::math;\nusing ll = long long;\n\nvoid check(int n, ll\
    \ m, ll a, ll b, ll l, ll r) {\n    std::vector<ll> values;\n    const ModOfLinear\
    \ seq(n, m, a, b);\n    assert(seq.size() == n && seq.modulus() == m);\n    __int128_t\
    \ sum = 0, selected = 0, index_sum = 0;\n    std::vector<ll> distinct;\n    int\
    \ count = 0, first = -1, last = -1;\n    for (int i = 0; i < n; ++i) {\n     \
    \   ll x = (__int128_t(i) * a + b) % m;\n        if (x < 0) x += m;\n        assert(seq[i]\
    \ == x);\n        values.push_back(x);\n        sum += x;\n        if (l <= x\
    \ && x < r) {\n            assert(seq.kth_index(l, r, count) == i);\n        \
    \    ++count;\n            index_sum += i;\n            if (std::find(distinct.begin(),\
    \ distinct.end(), x) == distinct.end()) distinct.push_back(x);\n            selected\
    \ += x;\n            if (first == -1) first = i;\n            last = i;\n    \
    \    }\n    }\n    assert(seq.kth_index(l, r, count) == -1 && seq.kth_index(l,\
    \ r, LLONG_MAX) == -1);\n    assert(seq.distinct_count(l, r) == ll(distinct.size()));\n\
    \    assert(count_distinct_mod_of_linear(n, m, a, b, l, r) == ll(distinct.size()));\n\
    \    assert(seq.first(l, r) == first && seq.last(l, r) == last && seq.count(l,\
    \ r) == count);\n    const auto stats = seq.stats(l, r);\n    assert(stats.sum\
    \ == selected && stats.index_sum == index_sum && stats.count == count);\n    assert(seq.sum()\
    \ == sum && seq.sum(l, r) == selected);\n    assert(sum_of_mod_of_linear(n, m,\
    \ a, b) == sum);\n    assert(range_sum_mod_of_linear(n, m, a, b, l, r) == selected);\n\
    \    assert(count_mod_of_linear(n, m, a, b, l, r) == count);\n    assert(first_mod_of_linear(n,\
    \ m, a, b, l, r) == first);\n    assert(last_mod_of_linear(n, m, a, b, l, r) ==\
    \ last);\n    assert(sum_k_smallest_mod_of_linear(n, m, a, b, 0) == 0);\n    assert(sum_k_largest_mod_of_linear(n,\
    \ m, a, b, n) == sum);\n    if (!n) return;\n    auto lo = std::min_element(values.begin(),\
    \ values.end());\n    auto hi = std::max_element(values.begin(), values.end());\n\
    \    assert(min_of_mod_of_linear(n, m, a, b) == *lo);\n    assert(max_of_mod_of_linear(n,\
    \ m, a, b) == *hi);\n    assert(argmin_of_mod_of_linear(n, m, a, b) == lo - values.begin());\n\
    \    assert(argmax_of_mod_of_linear(n, m, a, b) == hi - values.begin());\n   \
    \ std::sort(values.begin(), values.end());\n    __int128_t prefix = 0;\n    for\
    \ (int k = 0; k < n; ++k) {\n        prefix += values[k];\n        if ((l == 0\
    \ && r == m) || k == n / 2) {\n            assert(sum_k_smallest_mod_of_linear(n,\
    \ m, a, b, k + 1) == prefix);\n            assert(sum_k_largest_mod_of_linear(n,\
    \ m, a, b, n - k - 1) == sum - prefix);\n        }\n        assert(kth_smallest_mod_of_linear(n,\
    \ m, a, b, k) == values[k]);\n    }\n}\n\nvoid check_records(const ModOfLinear&\
    \ seq, const std::vector<ll>& values, bool maxima) {\n    const auto runs = maxima\
    \ ? seq.prefix_maxima() : seq.prefix_minima();\n    std::vector<std::pair<ll,\
    \ ll>> expected, actual;\n    __int128_t sum = 0;\n    ll best = 0;\n    for (ll\
    \ i = 0; i < seq.size(); ++i) {\n        if (!i || (maxima ? values[i] > best\
    \ : values[i] < best)) {\n            best = values[i];\n            expected.emplace_back(i,\
    \ best);\n        }\n        sum += best;\n    }\n    for (const auto& run : runs)\
    \ {\n        assert(1 <= run.count && run.count <= seq.size());\n        for (ll\
    \ i = 0; i < run.count; ++i) {\n            actual.emplace_back(run.index + i\
    \ * run.index_step, run.value + i * run.value_step);\n        }\n    }\n    assert(actual\
    \ == expected);\n    assert((maxima ? seq.sum_prefix_max() : seq.sum_prefix_min())\
    \ == sum);\n}\n\nvoid check_sequence(int n, ll m, ll a, ll b) {\n    const ModOfLinear\
    \ seq(n, m, a, b);\n    std::vector<ll> values;\n    ll inversions = 0;\n    for\
    \ (int i = 0; i < n; ++i) {\n        ll y = (__int128_t(a) * i + b) % m;\n   \
    \     if (y < 0) y += m;\n        for (ll x : values) inversions += x > y;\n \
    \       values.push_back(y);\n    }\n    assert(seq.inversion_count() == inversions);\n\
    \    check_records(seq, values, false);\n    check_records(seq, values, true);\n\
    \    const auto minima = prefix_minima_mod_of_linear(n, m, a, b);\n    const auto\
    \ maxima = prefix_maxima_mod_of_linear(n, m, a, b);\n    assert(minima.size()\
    \ == seq.prefix_minima().size() && maxima.size() == seq.prefix_maxima().size());\n\
    \n    auto view = seq.slice(n / 3, n);\n    assert(view.size() == n - n / 3 &&\
    \ seq.slice(n, n).size() == 0);\n    for (int i = 0; i < view.size(); ++i) assert(view[i]\
    \ == values[n / 3 + i]);\n    if (n) {\n        assert(view.argmin() == std::min_element(values.begin()\
    \ + n / 3, values.end()) - (values.begin() + n / 3));\n        assert(seq.argmin()\
    \ == std::min_element(values.begin(), values.end()) - values.begin());\n     \
    \   assert(seq.argmax() == std::max_element(values.begin(), values.end()) - values.begin());\n\
    \        assert(seq.min() == values[seq.argmin()] && seq.max() == values[seq.argmax()]);\n\
    \    }\n\n    std::vector<int> order(n);\n    std::iota(order.begin(), order.end(),\
    \ 0);\n    std::stable_sort(order.begin(), order.end(), [&](int i, int j) { return\
    \ values[i] < values[j]; });\n    std::sort(values.begin(), values.end());\n \
    \   for (int k = 0; k < n; ++k) {\n        assert(seq.kth_smallest(k) == values[k]\
    \ && seq.kth_largest(k) == values[n - k - 1]);\n        assert(seq.kth_smallest_index(k)\
    \ == order[k]);\n    }\n    auto check_at = [&](ll x) {\n        const auto it\
    \ = std::lower_bound(values.begin(), values.end(), x);\n        std::optional<ll>\
    \ prev, next;\n        if (it != values.begin()) prev = *(it - 1);\n        if\
    \ (it != values.end()) next = *it;\n        assert(seq.prev_value(x) == prev &&\
    \ seq.next_value(x) == next);\n        if (x < m) assert(seq.frequency(x) == std::count(values.begin(),\
    \ values.end(), x));\n    };\n    if (m < 30) {\n        for (ll x = 0; x <= m;\
    \ ++x) check_at(x);\n    } else {\n        for (ll x : {0LL, m / 2, m - 1, m})\
    \ check_at(x);\n        for (ll x : values) check_at(x);\n    }\n    assert(seq.period()\
    \ == m / std::gcd(a % m, m));\n    const ll distinct = std::unique(values.begin(),\
    \ values.end()) - values.begin();\n    assert(seq.distinct_count() == distinct\
    \ && count_distinct_mod_of_linear(n, m, a, b) == distinct);\n}\n\nvoid check_large(std::mt19937_64&\
    \ rng) {\n    for (int t = 0; t < 100; ++t) {\n        const ll n = LLONG_MAX\
    \ - ll(rng() % 1000);\n        const ll m = t % 2 ? LLONG_MAX - ll(rng() % 1000)\
    \ : ll(rng() % 100000) + 1;\n        const ll a = ll(rng()), b = ll(rng());\n\
    \        const ModOfLinear seq(n, m, a, b);\n        const ModOfLinear rev(n,\
    \ m, -(a % m), seq[n - 1]);\n        const ll period = seq.period();\n       \
    \ const __int128_t ties = __int128_t(n / period) * (n - period + n % period) /\
    \ 2;\n        assert(seq.inversion_count() + rev.inversion_count() + ties == __int128_t(n)\
    \ * (n - 1) / 2);\n\n        ll l = rng() % m, r = rng() % m;\n        if (l >\
    \ r) std::swap(l, r);\n        ++r;\n        const auto stats = seq.stats(l, r);\n\
    \        assert(stats.count == seq.count(l, r));\n        assert(stats.index_sum\
    \ + rev.stats(l, r).index_sum == __int128_t(n - 1) * stats.count);\n        if\
    \ (stats.count) {\n            const ll k = rng() % stats.count;\n           \
    \ const ll pos = seq.kth_index(l, r, k);\n            assert(0 <= pos && pos <\
    \ n && l <= seq[pos] && seq[pos] < r);\n            assert(seq.slice(0, pos).count(l,\
    \ r) == k);\n        }\n        assert(seq.kth_index(l, r, stats.count) == -1);\n\
    \        for (bool maxima : {false, true}) {\n            const auto runs = maxima\
    \ ? seq.prefix_maxima() : seq.prefix_minima();\n            for (const auto& run\
    \ : runs) {\n                const ll i = run.index + (run.count - 1) * run.index_step;\n\
    \                const ll x = run.value + (run.count - 1) * run.value_step;\n\
    \                assert(seq[i] == x);\n                const auto prefix = seq.slice(0,\
    \ i + 1);\n                assert((maxima ? prefix.argmax() : prefix.argmin())\
    \ == i);\n            }\n            const auto& last = runs.back();\n       \
    \     assert(last.index + (last.count - 1) * last.index_step == (maxima ? seq.argmax()\
    \ : seq.argmin()));\n        }\n    }\n}\n\nvoid test_mod_of_linear() {\n    for\
    \ (int m = 1; m <= 7; ++m) {\n        for (int a = 0; a < m; ++a) for (int b =\
    \ 0; b < m; ++b) {\n            for (int n = 0; n <= m + 2; ++n) {\n         \
    \       check_sequence(n, m, a, b);\n                for (int l = 0; l <= m; ++l)\
    \ for (int r = l; r <= m; ++r) {\n                    check(n, m, a, b, l, r);\n\
    \                }\n            }\n        }\n    }\n    std::mt19937_64 rng(213);\n\
    \    for (int t = 0; t < 300; ++t) {\n        const ll m = t % 2 ? ll(rng() %\
    \ LLONG_MAX) + 1 : ll(rng() % 100 + 1);\n        ll l = rng() % m, r = rng() %\
    \ m;\n        if (l > r) std::swap(l, r);\n        const ll a = ll(rng()), b =\
    \ ll(rng());\n        const int n = rng() % 23;\n        check(n, m, a, b, l,\
    \ r + 1);\n        check_sequence(n, m, a, b);\n    }\n    check_large(rng);\n\
    \    const ll m = LLONG_MAX;\n    check_sequence(29, m, LLONG_MIN, LLONG_MIN);\n\
    \    check_sequence(29, 1, LLONG_MIN, LLONG_MIN);\n    check_sequence(50, 12,\
    \ -8, 7);\n    check(29, m, LLONG_MIN, LLONG_MIN, 0, m);\n    check(10, m, 0,\
    \ LLONG_MIN, m - 1, m);\n    check(30, m - 1, LLONG_MIN, LLONG_MAX, 1, m - 2);\n\
    \    // One full descending period. The unreduced arithmetic sum exceeds 128 bits.\n\
    \    assert(sum_of_mod_of_linear(m, m, -1, -1) == __int128_t(m) * (m - 1) / 2);\n\
    \    const ll k = m / 2;\n    assert(range_sum_mod_of_linear(m, m, -1, -1, k,\
    \ m) == __int128_t(m - k) * (m - 1 + __int128_t(k)) / 2);\n    assert(sum_k_smallest_mod_of_linear(m,\
    \ m, -1, -1, k) == __int128_t(k) * (k - 1) / 2);\n    assert(sum_k_largest_mod_of_linear(m,\
    \ m, 0, -1, k) == __int128_t(k) * (m - 1));\n    const ModOfLinear desc(m, m,\
    \ -1, -1);\n    const __int128_t triangle = __int128_t(m) * (m - 1) / 2;\n   \
    \ const auto mins = desc.prefix_minima();\n    assert(mins.size() == 1 && mins[0].count\
    \ == m && mins[0].value_step == -1);\n    assert(desc.sum_prefix_min() == triangle\
    \ && desc.sum_prefix_max() == 2 * triangle);\n    assert(desc.inversion_count()\
    \ == triangle && desc.distinct_count() == m);\n    assert(desc.stats(k, m).index_sum\
    \ == __int128_t(m - k) * (m - k - 1) / 2);\n    assert(desc.kth_index(1, m, m\
    \ - 2) == m - 2 && desc.kth_index(1, m, m - 1) == -1);\n    assert(desc.kth_smallest_index(k)\
    \ == m - 1 - k && desc.frequency(0) == 1);\n    assert(desc.slice(m - 2, m).sum()\
    \ == 1);\n    assert(desc.prev_value(m) == m - 1 && desc.next_value(m - 1) ==\
    \ m - 1);\n    assert(desc.sum_k_smallest(k) + desc.sum_k_largest(m - k) == triangle);\n\
    \    const ModOfLinear asc(m, m, 1, 0);\n    assert(asc.inversion_count() == 0\
    \ && asc.sum_prefix_max() == triangle);\n    assert(asc.prefix_maxima().size()\
    \ == 1 && asc.prefix_maxima()[0].count == m);\n    const ModOfLinear constant(m,\
    \ m, 0, -1);\n    assert(constant.period() == 1 && constant.frequency(m - 1) ==\
    \ m);\n    assert(constant.kth_index(m - 1, m, m - 1) == m - 1);\n    assert(constant.kth_smallest_index(m\
    \ - 1) == m - 1);\n    assert(constant.sum_prefix_min() == 2 * triangle && constant.inversion_count()\
    \ == 0);\n    assert(ModOfLinear(m, 2, 1, 0).inversion_count() == __int128_t(k)\
    \ * (k + 1) / 2);\n    assert(argmin_of_mod_of_linear(m, m, -1, -1) == m - 1);\n\
    \    assert(first_mod_of_linear(m, m, -1, -1, 0, 2) == m - 2);\n    assert(last_mod_of_linear(m,\
    \ m, -1, -1, 0, 2) == m - 1);\n    assert(count_mod_of_linear(m, m, -1, -1, 1,\
    \ m) == m - 1);\n    assert(kth_smallest_mod_of_linear(m, m, -1, -1, m - 1) ==\
    \ m - 1);\n}\n\nint main() {\n    test_mod_of_linear();\n    m1une::utilities::FastInput\
    \ in;\n    m1une::utilities::FastOutput out;\n    int t;\n    in >> t;\n    while\
    \ (t--) {\n        ll n, m, a, b;\n        in >> n >> m >> a >> b;\n        const\
    \ ModOfLinear seq(n, m, a, b);\n        const auto last = seq.prefix_minima().back();\n\
    \        assert(last.value + (last.count - 1) * last.value_step == seq.min());\n\
    \        out << seq.min() << '\\n';\n    }\n}\n"
  dependsOn:
  - math/mod_of_linear.hpp
  - math/generalized_floor_sum.hpp
  - math/number_theory.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/math/mod_of_linear.test.cpp
  requiredBy: []
  timestamp: '2026-12-24 16:05:29+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/math/mod_of_linear.test.cpp
layout: document
redirect_from:
- /verify/verify/math/mod_of_linear.test.cpp
- /verify/verify/math/mod_of_linear.test.cpp.html
title: verify/math/mod_of_linear.test.cpp
---
