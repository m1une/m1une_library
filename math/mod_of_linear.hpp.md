---
data:
  _extendedDependsOn:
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
    \ <cassert>\n#include <cstdint>\n\n#line 1 \"math/number_theory.hpp\"\n\n\n\n\
    #line 6 \"math/number_theory.hpp\"\n#include <limits>\n#include <tuple>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace m1une {\nnamespace math {\n\nnamespace\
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
    \ namespace m1une\n\n\n#line 9 \"math/mod_of_linear.hpp\"\n\nnamespace m1une::math\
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
    \        else lo = mid + 1;\n    }\n    return lo;\n}\n\n}  // namespace m1une::math\n\
    \n\n"
  code: "#ifndef M1UNE_MATH_MOD_OF_LINEAR_HPP\n#define M1UNE_MATH_MOD_OF_LINEAR_HPP\
    \ 1\n\n#include <algorithm>\n#include <cassert>\n#include <cstdint>\n\n#include\
    \ \"number_theory.hpp\"\n\nnamespace m1une::math {\n\nnamespace mod_of_linear_detail\
    \ {\n\n// a and b are canonical residues. For each positive quotient q, the first\n\
    // term in its block has remainder (b - q * m) mod a. Visit the quotients\n//\
    \ in descending order to get step m mod a, as in Euclid's algorithm.\ninline long\
    \ long minimum(long long n, long long m, long long a, long long b) {\n    long\
    \ long best = b;\n    while (best && a) {\n        const __int128_t end = __int128_t(a)\
    \ * (n - 1) + b;\n        if (end < m) break;\n        n = static_cast<long long>(end\
    \ / m);\n        b = static_cast<long long>(end % m) % a;\n        best = std::min(best,\
    \ b);\n        const long long next = m % a;\n        m = a;\n        a = next;\n\
    \    }\n    return best;\n}\n\n// Reachable residues have the form b % g + j*g.\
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
    \        else lo = mid + 1;\n    }\n    return lo;\n}\n\n}  // namespace m1une::math\n\
    \n#endif  // M1UNE_MATH_MOD_OF_LINEAR_HPP\n"
  dependsOn:
  - math/number_theory.hpp
  isVerificationFile: false
  path: math/mod_of_linear.hpp
  requiredBy:
  - math/all.hpp
  timestamp: '2026-12-23 15:15:07+09:00'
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

| Function | Result | Time |
| --- | --- | --- |
| `long long min_of_mod_of_linear(long long n, long long m, long long a, long long b)` | Minimum residue. | $O(\log m)$ |
| `long long max_of_mod_of_linear(long long n, long long m, long long a, long long b)` | Maximum residue. | $O(\log m)$ |
| `long long argmin_of_mod_of_linear(long long n, long long m, long long a, long long b)` | First index of the minimum. | $O(\log m)$ |
| `long long argmax_of_mod_of_linear(long long n, long long m, long long a, long long b)` | First index of the maximum. | $O(\log m)$ |
| `__int128_t sum_of_mod_of_linear(long long n, long long m, long long a, long long b)` | Exact sum of the residues. | $O(\log m)$ |
| `long long count_mod_of_linear(long long n, long long m, long long a, long long b, long long l, long long r)` | Number of indices with $l\le y_i<r$. | $O(\log m)$ |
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
