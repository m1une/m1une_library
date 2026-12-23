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
    \ <cassert>\n#include <cstdint>\n\n#line 1 \"math/generalized_floor_sum.hpp\"\n\
    \n\n\n#include <array>\n#line 7 \"math/generalized_floor_sum.hpp\"\n#include <type_traits>\n\
    #include <utility>\n\nnamespace m1une {\nnamespace math {\n\ntemplate <class T,\
    \ int MaxPower, int MaxFloorPower>\nusing GeneralizedFloorSumTable =\n    std::array<std::array<T,\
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
    \ 9 \"math/number_theory.hpp\"\n#include <vector>\n\nnamespace m1une {\nnamespace\
    \ math {\n\nnamespace internal {\n\ninline long long safe_mod(long long x, long\
    \ long mod) {\n    x %= mod;\n    if (x < 0) x += mod;\n    return x;\n}\n\ninline\
    \ unsigned __int128 floor_sum_unsigned(unsigned long long n, unsigned long long\
    \ mod, unsigned long long a,\n                                            unsigned\
    \ long long b) {\n    unsigned __int128 answer = 0;\n    while (true) {\n    \
    \    if (a >= mod) {\n            answer += static_cast<unsigned __int128>(n)\
    \ * (n - 1) / 2 * (a / mod);\n            a %= mod;\n        }\n        if (b\
    \ >= mod) {\n            answer += static_cast<unsigned __int128>(n) * (b / mod);\n\
    \            b %= mod;\n        }\n\n        const unsigned __int128 y_max = static_cast<unsigned\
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
    \ namespace m1une\n\n\n#line 10 \"math/mod_of_linear.hpp\"\n\nnamespace m1une::math\
    \ {\n\nnamespace mod_of_linear_detail {\n\n// a and b are canonical residues.\
    \ For each positive quotient q, the first\n// term in its block has remainder\
    \ (b - q * m) mod a. Visit the quotients\n// in descending order to get step m\
    \ mod a, as in Euclid's algorithm.\ninline long long minimum(long long n, long\
    \ long m, long long a, long long b) {\n    long long best = b;\n    while (best\
    \ && a) {\n        const __int128_t end = __int128_t(a) * (n - 1) + b;\n     \
    \   if (end < m) break;\n        n = static_cast<long long>(end / m);\n      \
    \  b = static_cast<long long>(end % m) % a;\n        best = std::min(best, b);\n\
    \        const long long next = m % a;\n        m = a;\n        a = next;\n  \
    \  }\n    return best;\n}\n\n// Reachable residues have the form b % g + j*g.\
    \ Their earliest indices\n// form another modular progression, this time modulo\
    \ the period m/g.\ninline long long first(long long n, long long m, long long\
    \ a, long long b,\n                       long long l, long long r) {\n    if\
    \ (n == 0 || l == r) return -1;\n    if (l <= b && b < r) return 0;\n    const\
    \ auto [g, inv] = inv_gcd(a, m);\n    auto below = [&](long long x) { return x\
    \ / g + (x % g > b % g); };\n    const long long lo = below(l), hi = below(r);\n\
    \    if (lo == hi) return -1;\n    const long long period = m / g;\n    const\
    \ auto start = static_cast<long long>(__int128_t(lo - b / g) * inv % period);\n\
    \    const long long i = minimum(hi - lo, period, inv, internal::safe_mod(start,\
    \ period));\n    return i < n ? i : -1;\n}\n\n}  // namespace mod_of_linear_detail\n\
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
    \ m, a, base - r));\n}\n\ninline long long kth_smallest_mod_of_linear(long long\
    \ n, long long m, long long a, long long b,\n                                \
    \            long long k) {\n    assert(m > 0 && 0 <= k && k < n);\n    a = internal::safe_mod(a,\
    \ m);\n    b = internal::safe_mod(b, m);\n    const auto base = internal::floor_sum_unsigned(n,\
    \ m, a, b);\n    long long lo = 0, hi = m - 1;\n    while (lo < hi) {\n      \
    \  const long long mid = lo + (hi - lo) / 2;\n        const auto shift = static_cast<unsigned\
    \ long long>(b) + (m - 1 - mid);\n        const auto greater = internal::floor_sum_unsigned(n,\
    \ m, a, shift) - base;\n        if (greater < __uint128_t(n - k)) hi = mid;\n\
    \        else lo = mid + 1;\n    }\n    return lo;\n}\n\n// Sum residues in the\
    \ value interval [l, r), with multiplicity.\ninline __int128_t range_sum_mod_of_linear(long\
    \ long n, long long m, long long a, long long b,\n                           \
    \               long long l, long long r) {\n    assert(n >= 0 && m > 0 && 0 <=\
    \ l && l <= r && r <= m);\n    if (!n || l == r) return 0;\n    if (l == 0 &&\
    \ r == m) return sum_of_mod_of_linear(n, m, a, b);\n    a = internal::safe_mod(a,\
    \ m);\n    b = internal::safe_mod(b, m);\n    // Write ai+b = mq+y. The two floors\
    \ differ only for l <= y < r,\n    // where they are q and q-1. The difference\
    \ of their squares is 2q-1.\n    using U = __uint128_t;\n    const auto left =\
    \ generalized_floor_sum_table<U, 1, 2>(n, m, a, b - l);\n    const auto right\
    \ = generalized_floor_sum_table<U, 1, 2>(n, m, a, b - r);\n    const U count =\
    \ left[0][1] - right[0][1];\n    const U indices = left[1][1] - right[1][1];\n\
    \    // Take differences modulo 2^128 before dividing. Since 0 <= q <= i,\n  \
    \  // twice the selected quotient sum fits exactly, even if the moments wrap.\n\
    \    const U quotients = (left[0][2] - right[0][2] + count) / 2;\n    return __int128_t(a\
    \ * indices + b * count - m * quotients);\n}\n\ninline __int128_t sum_k_smallest_mod_of_linear(long\
    \ long n, long long m, long long a,\n                                        \
    \       long long b, long long k) {\n    assert(m > 0 && 0 <= k && k <= n);\n\
    \    if (!k) return 0;\n    if (k == n) return sum_of_mod_of_linear(n, m, a, b);\n\
    \    const long long x = kth_smallest_mod_of_linear(n, m, a, b, k - 1);\n    const\
    \ long long below = count_mod_of_linear(n, m, a, b, 0, x);\n    return range_sum_mod_of_linear(n,\
    \ m, a, b, 0, x) + __int128_t(x) * (k - below);\n}\n\ninline __int128_t sum_k_largest_mod_of_linear(long\
    \ long n, long long m, long long a,\n                                        \
    \      long long b, long long k) {\n    assert(m > 0 && 0 <= k && k <= n);\n \
    \   if (!k) return 0;\n    return sum_of_mod_of_linear(n, m, a, b) - sum_k_smallest_mod_of_linear(n,\
    \ m, a, b, n - k);\n}\n\n}  // namespace m1une::math\n\n\n"
  code: "#ifndef M1UNE_MATH_MOD_OF_LINEAR_HPP\n#define M1UNE_MATH_MOD_OF_LINEAR_HPP\
    \ 1\n\n#include <algorithm>\n#include <cassert>\n#include <cstdint>\n\n#include\
    \ \"generalized_floor_sum.hpp\"\n#include \"number_theory.hpp\"\n\nnamespace m1une::math\
    \ {\n\nnamespace mod_of_linear_detail {\n\n// a and b are canonical residues.\
    \ For each positive quotient q, the first\n// term in its block has remainder\
    \ (b - q * m) mod a. Visit the quotients\n// in descending order to get step m\
    \ mod a, as in Euclid's algorithm.\ninline long long minimum(long long n, long\
    \ long m, long long a, long long b) {\n    long long best = b;\n    while (best\
    \ && a) {\n        const __int128_t end = __int128_t(a) * (n - 1) + b;\n     \
    \   if (end < m) break;\n        n = static_cast<long long>(end / m);\n      \
    \  b = static_cast<long long>(end % m) % a;\n        best = std::min(best, b);\n\
    \        const long long next = m % a;\n        m = a;\n        a = next;\n  \
    \  }\n    return best;\n}\n\n// Reachable residues have the form b % g + j*g.\
    \ Their earliest indices\n// form another modular progression, this time modulo\
    \ the period m/g.\ninline long long first(long long n, long long m, long long\
    \ a, long long b,\n                       long long l, long long r) {\n    if\
    \ (n == 0 || l == r) return -1;\n    if (l <= b && b < r) return 0;\n    const\
    \ auto [g, inv] = inv_gcd(a, m);\n    auto below = [&](long long x) { return x\
    \ / g + (x % g > b % g); };\n    const long long lo = below(l), hi = below(r);\n\
    \    if (lo == hi) return -1;\n    const long long period = m / g;\n    const\
    \ auto start = static_cast<long long>(__int128_t(lo - b / g) * inv % period);\n\
    \    const long long i = minimum(hi - lo, period, inv, internal::safe_mod(start,\
    \ period));\n    return i < n ? i : -1;\n}\n\n}  // namespace mod_of_linear_detail\n\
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
    \ m, a, base - r));\n}\n\ninline long long kth_smallest_mod_of_linear(long long\
    \ n, long long m, long long a, long long b,\n                                \
    \            long long k) {\n    assert(m > 0 && 0 <= k && k < n);\n    a = internal::safe_mod(a,\
    \ m);\n    b = internal::safe_mod(b, m);\n    const auto base = internal::floor_sum_unsigned(n,\
    \ m, a, b);\n    long long lo = 0, hi = m - 1;\n    while (lo < hi) {\n      \
    \  const long long mid = lo + (hi - lo) / 2;\n        const auto shift = static_cast<unsigned\
    \ long long>(b) + (m - 1 - mid);\n        const auto greater = internal::floor_sum_unsigned(n,\
    \ m, a, shift) - base;\n        if (greater < __uint128_t(n - k)) hi = mid;\n\
    \        else lo = mid + 1;\n    }\n    return lo;\n}\n\n// Sum residues in the\
    \ value interval [l, r), with multiplicity.\ninline __int128_t range_sum_mod_of_linear(long\
    \ long n, long long m, long long a, long long b,\n                           \
    \               long long l, long long r) {\n    assert(n >= 0 && m > 0 && 0 <=\
    \ l && l <= r && r <= m);\n    if (!n || l == r) return 0;\n    if (l == 0 &&\
    \ r == m) return sum_of_mod_of_linear(n, m, a, b);\n    a = internal::safe_mod(a,\
    \ m);\n    b = internal::safe_mod(b, m);\n    // Write ai+b = mq+y. The two floors\
    \ differ only for l <= y < r,\n    // where they are q and q-1. The difference\
    \ of their squares is 2q-1.\n    using U = __uint128_t;\n    const auto left =\
    \ generalized_floor_sum_table<U, 1, 2>(n, m, a, b - l);\n    const auto right\
    \ = generalized_floor_sum_table<U, 1, 2>(n, m, a, b - r);\n    const U count =\
    \ left[0][1] - right[0][1];\n    const U indices = left[1][1] - right[1][1];\n\
    \    // Take differences modulo 2^128 before dividing. Since 0 <= q <= i,\n  \
    \  // twice the selected quotient sum fits exactly, even if the moments wrap.\n\
    \    const U quotients = (left[0][2] - right[0][2] + count) / 2;\n    return __int128_t(a\
    \ * indices + b * count - m * quotients);\n}\n\ninline __int128_t sum_k_smallest_mod_of_linear(long\
    \ long n, long long m, long long a,\n                                        \
    \       long long b, long long k) {\n    assert(m > 0 && 0 <= k && k <= n);\n\
    \    if (!k) return 0;\n    if (k == n) return sum_of_mod_of_linear(n, m, a, b);\n\
    \    const long long x = kth_smallest_mod_of_linear(n, m, a, b, k - 1);\n    const\
    \ long long below = count_mod_of_linear(n, m, a, b, 0, x);\n    return range_sum_mod_of_linear(n,\
    \ m, a, b, 0, x) + __int128_t(x) * (k - below);\n}\n\ninline __int128_t sum_k_largest_mod_of_linear(long\
    \ long n, long long m, long long a,\n                                        \
    \      long long b, long long k) {\n    assert(m > 0 && 0 <= k && k <= n);\n \
    \   if (!k) return 0;\n    return sum_of_mod_of_linear(n, m, a, b) - sum_k_smallest_mod_of_linear(n,\
    \ m, a, b, n - k);\n}\n\n}  // namespace m1une::math\n\n#endif  // M1UNE_MATH_MOD_OF_LINEAR_HPP\n"
  dependsOn:
  - math/generalized_floor_sum.hpp
  - math/number_theory.hpp
  isVerificationFile: false
  path: math/mod_of_linear.hpp
  requiredBy:
  - math/all.hpp
  timestamp: '2026-12-23 16:23:01+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/math/mod_of_linear.test.cpp
  - verify/math/math_algorithms.test.cpp
documentation_of: math/mod_of_linear.hpp
layout: document
title: Mod of Linear
---

## Overview

For $0\le i<n$, let $y_i=(ai+b)\bmod m$ be the least nonnegative
remainder. The functions in `m1une::math` work directly on the four
parameters without enumerating the sequence. Negative `a` and `b` are
allowed. All functions take $O(1)$ extra space.

Use `min_of_mod_of_linear` and `max_of_mod_of_linear` for values, or
`argmin_of_mod_of_linear` and `argmax_of_mod_of_linear` for their first
positions. To find an occurrence of a specific value $v$, search the
residue interval $[v,v+1)$.

## Functions

The common arguments satisfy `n >= 0` and `m > 0`. Extrema and their
positions require `n > 0`. Bounds `0 <= l <= r <= m` refer to **residues**.
The count includes every occurrence. Both position searches return `-1`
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
| `long long first_mod_of_linear(long long n, long long m, long long a, long long b, long long l, long long r)` | First matching index. | $O(\log m)$ |
| `long long last_mod_of_linear(long long n, long long m, long long a, long long b, long long l, long long r)` | Last matching index. | $O(\log m)$ |
| `long long kth_smallest_mod_of_linear(long long n, long long m, long long a, long long b, long long k)` | Value at zero-based rank `k` after sorting with duplicates. Requires `0 <= k < n`. | $O(\log^2 m)$ |

For an **index** interval $[L,R)$, use `n = R - L` and replace `b` by
`(__int128_t(a) * L + b) % m`. Add `L` to each successful index result.
The length must fit in `long long`.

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
