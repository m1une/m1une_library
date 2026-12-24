---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: math/all.hpp
    title: Math All
  - icon: ':heavy_check_mark:'
    path: math/binomial_coefficient_mod.hpp
    title: Binomial Coefficient Modulo an Arbitrary Modulus
  - icon: ':heavy_check_mark:'
    path: math/mod_of_linear.hpp
    title: Mod of Linear
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/math/binomial_coefficient_mod.test.cpp
    title: verify/math/binomial_coefficient_mod.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/math/extended_gcd.test.cpp
    title: verify/math/extended_gcd.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/math/floor_sum.test.cpp
    title: verify/math/floor_sum.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/math/generalized_floor_sum.test.cpp
    title: verify/math/generalized_floor_sum.test.cpp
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
  bundledCode: "#line 1 \"math/number_theory.hpp\"\n\n\n\n#include <cassert>\n#include\
    \ <cstdint>\n#include <limits>\n#include <tuple>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace m1une {\nnamespace math {\n\nnamespace internal {\n\n\
    inline long long safe_mod(long long x, long long mod) {\n    x %= mod;\n    if\
    \ (x < 0) x += mod;\n    return x;\n}\n\ninline unsigned __int128 floor_sum_unsigned(unsigned\
    \ long long n, unsigned long long mod, unsigned long long a,\n               \
    \                             unsigned long long b) {\n    unsigned __int128 answer\
    \ = 0;\n    while (true) {\n        if (a >= mod) {\n            answer += static_cast<unsigned\
    \ __int128>(n) * (n - 1) / 2 * (a / mod);\n            a %= mod;\n        }\n\
    \        if (b >= mod) {\n            answer += static_cast<unsigned __int128>(n)\
    \ * (b / mod);\n            b %= mod;\n        }\n\n        const unsigned __int128\
    \ y_max = static_cast<unsigned __int128>(a) * n + b;\n        if (y_max < mod)\
    \ break;\n        n = static_cast<unsigned long long>(y_max / mod);\n        b\
    \ = static_cast<unsigned long long>(y_max % mod);\n        unsigned long long\
    \ tmp = mod;\n        mod = a;\n        a = tmp;\n    }\n    return answer;\n\
    }\n\n}  // namespace internal\n\n// Returns (g, x, y), where g = gcd(a, b) is\
    \ nonnegative and\n// a * x + b * y = g. Returns (0, 0, 0) when a = b = 0.\ninline\
    \ std::tuple<long long, long long, long long> extended_gcd(long long a,\n    \
    \                                                           long long b) {\n \
    \   using i128 = __int128;\n    if (a == 0 && b == 0) return {0, 0, 0};\n\n  \
    \  i128 old_remainder = a;\n    i128 remainder = b;\n    if (old_remainder < 0)\
    \ old_remainder = -old_remainder;\n    if (remainder < 0) remainder = -remainder;\n\
    \    i128 old_x = 1;\n    i128 x = 0;\n    i128 old_y = 0;\n    i128 y = 1;\n\n\
    \    while (remainder != 0) {\n        i128 quotient = old_remainder / remainder;\n\
    \n        i128 next = old_remainder - quotient * remainder;\n        old_remainder\
    \ = remainder;\n        remainder = next;\n\n        next = old_x - quotient *\
    \ x;\n        old_x = x;\n        x = next;\n\n        next = old_y - quotient\
    \ * y;\n        old_y = y;\n        y = next;\n    }\n\n    if (a < 0) old_x =\
    \ -old_x;\n    if (b < 0) old_y = -old_y;\n\n#ifndef NDEBUG\n    const i128 minimum\
    \ = std::numeric_limits<long long>::min();\n    const i128 maximum = std::numeric_limits<long\
    \ long>::max();\n    assert(old_remainder <= maximum);\n    assert(minimum <=\
    \ old_x && old_x <= maximum);\n    assert(minimum <= old_y && old_y <= maximum);\n\
    #endif\n    return {static_cast<long long>(old_remainder), static_cast<long long>(old_x),\n\
    \            static_cast<long long>(old_y)};\n}\n\ninline long long pow_mod(long\
    \ long x, unsigned long long exponent, long long mod) {\n    assert(mod >= 1);\n\
    \    if (mod == 1) return 0;\n\n    unsigned long long base = static_cast<unsigned\
    \ long long>(internal::safe_mod(x, mod));\n    unsigned long long result = 1;\n\
    \    const unsigned long long unsigned_mod = static_cast<unsigned long long>(mod);\n\
    \    while (exponent > 0) {\n        if (exponent & 1) {\n            result =\
    \ static_cast<unsigned long long>(static_cast<unsigned __int128>(result) * base\
    \ % unsigned_mod);\n        }\n        base = static_cast<unsigned long long>(static_cast<unsigned\
    \ __int128>(base) * base % unsigned_mod);\n        exponent >>= 1;\n    }\n  \
    \  return static_cast<long long>(result);\n}\n\n// Returns gcd(a, mod) and x such\
    \ that a * x is congruent to gcd(a, mod)\n// modulo mod. The returned x is in\
    \ [0, mod / gcd(a, mod)).\ninline std::pair<long long, long long> inv_gcd(long\
    \ long a, long long mod) {\n    assert(mod >= 1);\n    a = internal::safe_mod(a,\
    \ mod);\n    if (a == 0) return {mod, 0};\n\n    long long s = mod;\n    long\
    \ long t = a;\n    long long m0 = 0;\n    long long m1 = 1;\n    while (t > 0)\
    \ {\n        const long long quotient = s / t;\n        s -= t * quotient;\n \
    \       m0 -= m1 * quotient;\n\n        long long tmp = s;\n        s = t;\n \
    \       t = tmp;\n        tmp = m0;\n        m0 = m1;\n        m1 = tmp;\n   \
    \ }\n    if (m0 < 0) m0 += mod / s;\n    return {s, m0};\n}\n\ninline long long\
    \ inv_mod(long long x, long long mod) {\n    const auto result = inv_gcd(x, mod);\n\
    \    assert(result.first == 1);\n    return result.second;\n}\n\n// Returns the\
    \ smallest nonnegative solution and the least common multiple of\n// the moduli.\
    \ Returns {0, 0} when the system is inconsistent.\ninline std::pair<long long,\
    \ long long> crt(const std::vector<long long>& remainders,\n                 \
    \                          const std::vector<long long>& moduli) {\n    assert(remainders.size()\
    \ == moduli.size());\n\n    long long r0 = 0;\n    long long m0 = 1;\n    for\
    \ (int i = 0; i < int(remainders.size()); i++) {\n        assert(moduli[i] >=\
    \ 1);\n        long long r1 = internal::safe_mod(remainders[i], moduli[i]);\n\
    \        long long m1 = moduli[i];\n\n        if (m0 < m1) {\n            long\
    \ long tmp = r0;\n            r0 = r1;\n            r1 = tmp;\n            tmp\
    \ = m0;\n            m0 = m1;\n            m1 = tmp;\n        }\n        if (m0\
    \ % m1 == 0) {\n            if (r0 % m1 != r1) return {0, 0};\n            continue;\n\
    \        }\n\n        const auto inverse = inv_gcd(m0, m1);\n        const long\
    \ long gcd = inverse.first;\n        const long long reduced_modulus = m1 / gcd;\n\
    \        const __int128 difference = static_cast<__int128>(r1) - r0;\n       \
    \ if (difference % gcd != 0) return {0, 0};\n\n        __int128 multiplier = difference\
    \ / gcd % reduced_modulus;\n        multiplier = multiplier * inverse.second %\
    \ reduced_modulus;\n        if (multiplier < 0) multiplier += reduced_modulus;\n\
    \n        const __int128 new_modulus = static_cast<__int128>(m0) * reduced_modulus;\n\
    \        assert(new_modulus <= std::numeric_limits<long long>::max());\n     \
    \   __int128 new_remainder = static_cast<__int128>(r0) + multiplier * m0;\n  \
    \      new_remainder %= new_modulus;\n        if (new_remainder < 0) new_remainder\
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
    \ namespace m1une\n\n\n"
  code: "#ifndef M1UNE_MATH_NUMBER_THEORY_HPP\n#define M1UNE_MATH_NUMBER_THEORY_HPP\
    \ 1\n\n#include <cassert>\n#include <cstdint>\n#include <limits>\n#include <tuple>\n\
    #include <utility>\n#include <vector>\n\nnamespace m1une {\nnamespace math {\n\
    \nnamespace internal {\n\ninline long long safe_mod(long long x, long long mod)\
    \ {\n    x %= mod;\n    if (x < 0) x += mod;\n    return x;\n}\n\ninline unsigned\
    \ __int128 floor_sum_unsigned(unsigned long long n, unsigned long long mod, unsigned\
    \ long long a,\n                                            unsigned long long\
    \ b) {\n    unsigned __int128 answer = 0;\n    while (true) {\n        if (a >=\
    \ mod) {\n            answer += static_cast<unsigned __int128>(n) * (n - 1) /\
    \ 2 * (a / mod);\n            a %= mod;\n        }\n        if (b >= mod) {\n\
    \            answer += static_cast<unsigned __int128>(n) * (b / mod);\n      \
    \      b %= mod;\n        }\n\n        const unsigned __int128 y_max = static_cast<unsigned\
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
    \ namespace m1une\n\n#endif  // M1UNE_MATH_NUMBER_THEORY_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: math/number_theory.hpp
  requiredBy:
  - math/mod_of_linear.hpp
  - math/all.hpp
  - math/binomial_coefficient_mod.hpp
  timestamp: '2026-07-01 22:14:13+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/math/binomial_coefficient_mod.test.cpp
  - verify/math/floor_sum.test.cpp
  - verify/math/mod_of_linear.test.cpp
  - verify/math/generalized_floor_sum.test.cpp
  - verify/math/extended_gcd.test.cpp
  - verify/math/math_algorithms.test.cpp
documentation_of: math/number_theory.hpp
layout: document
title: Number Theory
---

## Overview

These functions are in `m1une::math`. Use a positive modulus $m$.
For a simultaneous system, each modulus $m_i$ must be positive.

## Choosing a Number Theory Function

| Equation or quantity | Call | Result |
| --- | --- | --- |
| $ax+by=\gcd(a,b)$ | `extended_gcd(a, b)` | $(g,x,y)$ with $g=\gcd(a,b)$ |
| $a^e\bmod m$ | `pow_mod(a, e, m)` | Least nonnegative residue for $e\ge 0$ |
| $ax\equiv 1\pmod m$ | `inv_mod(a, m)` | $x$ in $[0,m)$, requires $\gcd(a,m)=1$ |
| $ax\equiv b\pmod m$ | `inv_gcd(a, m)` | $(g,u)$, then check $g\mid b$ and scale $u$ as below |
| $x\equiv r_i\pmod{m_i}$ for every $i$ | `crt(remainders, moduli)` | $(r,L)$ for $x=r+Lt$, or `(0, 0)` if inconsistent |
| $(ai+b)\bmod m$ for $0\le i<n$ | [Mod of Linear](https://m1une.github.io/m1une_library/math/mod_of_linear.hpp) | Extrema and indices, sum, range counts and selection |
| $\sum_{i=0}^{n-1}\lfloor(ai+b)/m\rfloor$ | `floor_sum(n, m, a, b)` | Signed sum for $n\ge 0$ |
{: .choice-list}

### Solving a linear congruence

For $ax\equiv b\pmod m$, let $(g,u)$ be the result of `inv_gcd(a, m)`.
It satisfies $g=\gcd(a,m)$ and $au\equiv g\pmod m$.

1. If $g$ does not divide $b$, there is no solution.
2. Otherwise the solutions are $x\equiv u(b/g)\pmod{m/g}$.
   Reduce the product modulo $m/g$ using a wide intermediate.

For $6x\equiv 9\pmod{15}$ the call returns $(3,3)$.
Hence $x\equiv 3\cdot 3\equiv4\pmod 5$. The three solutions in $[0,15)$
are $4,9,14$. Changing the right-hand side to $8$ makes the equation
inconsistent.

```cpp
#include "math/number_theory.hpp"
#include <cassert>
#include <optional>
#include <utility>

using ll = long long;

// Return the smallest nonnegative solution and the period, if any.
std::optional<std::pair<ll, ll>> solve(ll a, ll b, ll m) {
    auto [g, u] = m1une::math::inv_gcd(a, m);
    if (b % g != 0) return std::nullopt;
    ll period = m / g;
    ll r = static_cast<__int128>(u) * (b / g) % period;
    if (r < 0) r += period;
    return std::pair{r, period};
}

int main() {
    auto result = solve(6, 9, 15);
    assert(result && result->first == 4 && result->second == 5);
    assert(!solve(6, 8, 15));
    assert(solve(6, -9, 15)->first == 1);
}
```

## Extended Greatest Common Divisor

`extended_gcd(a, b)` returns $(g,x,y)$ satisfying Bézout's identity

$$
g=\gcd(a,b)=ax+by.
$$

The gcd is nonnegative and must fit in `long long`. Both inputs may be
negative or zero. For $a=b=0$ the result is `(0, 0, 0)`. Otherwise the
returned coefficients give one possible solution.

For $ax+by=c$ with $g>0$, check $g\mid c$ and multiply both returned
coefficients by $c/g$. If $a=b=0$, a solution exists exactly when $c=0$.

## Congruences and Modular Arithmetic

### Modular Power

`pow_mod(a, e, m)` uses binary exponentiation. It accepts a negative base
and an unsigned 64-bit exponent. For $e=0$ it returns $1\bmod m$,
including $0$ when $m=1$.

### Modular Inverse

`inv_mod(a, m)` requires $\gcd(a,m)=1$. For example, `inv_mod(3, 11)`
returns $4$ because $3\cdot4\equiv1\pmod{11}$.
When coprimality is unknown, call `inv_gcd(a, m)` and check $g=1$.
Its second result is always normalized to $[0,m/g)$.

## Chinese Remainder Theorem

`crt({2, 3, 2}, {3, 5, 7})` solves

$$
x\equiv 2\pmod 3,\qquad x\equiv 3\pmod 5,\qquad x\equiv 2\pmod 7.
$$

The result is `(23, 105)`. Every solution is $23+105t$ for an integer $t$.
The moduli may share factors. Two congruences are compatible exactly when
their remainders agree modulo the gcd of their moduli.

| Remainders | Moduli | Result | Meaning |
| --- | --- | --- | --- |
| `{2, 4}` | `{6, 8}` | `(20, 24)` | $20$ is the least nonnegative solution, with period $24$. |
| `{0, 1}` | `{2, 4}` | `(0, 0)` | No solution. |
| `{0, 0}` | `{2, 4}` | `(0, 4)` | Zero is a valid solution. |
| `{}` | `{}` | `(0, 1)` | Every integer is a solution. |

Check the **second** result for zero. Supply equally long vectors.
For a consistent system the period $L$ is the least common multiple of
the moduli, and $0\le r<L$. The least common multiple must fit in `long long`.

## Floor Sum

`floor_sum(n, m, a, b)` computes

$$
\sum_{i=0}^{n-1}\left\lfloor\frac{ai+b}{m}\right\rfloor.
$$

For `floor_sum(4, 10, 6, 3)`, the four terms are $0+0+1+2=3$.
Negative $a$ and $b$ are allowed. For `floor_sum(3, 4, 1, -1)`, the
terms are $-1+0+0=-1$ because $\lfloor-1/4\rfloor=-1$.
Use $n\ge0$ and ensure the answer fits in `long long`.

## Interface

```cpp
std::tuple<long long, long long, long long> extended_gcd(
    long long a,
    long long b
);

long long pow_mod(
    long long x,
    unsigned long long exponent,
    long long mod
);

std::pair<long long, long long> inv_gcd(
    long long x,
    long long mod
);

long long inv_mod(long long x, long long mod);

std::pair<long long, long long> crt(
    const std::vector<long long>& remainders,
    const std::vector<long long>& moduli
);

long long floor_sum(
    long long n,
    long long mod,
    long long a,
    long long b
);
```

Let $k$ be the number of congruences and $M$ the largest input modulus
(or $1$ for an empty system). All bounds count fixed-width arithmetic.

| Function | Time |
| --- | --- |
| `extended_gcd(a, b)` | $O(\log \max(\lvert a\rvert,\lvert b\rvert))$ |
| `pow_mod(a, e, m)` | $O(\log e)$ |
| `inv_gcd(a, m)` | $O(\log m)$ |
| `inv_mod(a, m)` | $O(\log m)$ |
| `crt(remainders, moduli)` | $O(k\log M)$ |
| `floor_sum(n, m, a, b)` | $O(\log m)$ |

Each call uses $O(1)$ auxiliary space. `crt` reads both input vectors by
const reference.

## Example

```cpp
#include "math/number_theory.hpp"

#include <iostream>
#include <vector>

int main() {
    auto [gcd, x, y] = m1une::math::extended_gcd(30, 18);
    std::cout << gcd << " " << x << " " << y << "\n"; // 6 -1 2

    auto solution = m1une::math::crt(
        std::vector<long long>{2, 3, 2},
        std::vector<long long>{3, 5, 7}
    );
    std::cout << solution.first << " " << solution.second << "\n";  // 23 105

    std::cout << m1une::math::inv_mod(3, 11) << "\n";  // 4
    std::cout << m1une::math::floor_sum(4, 10, 6, 3) << "\n";  // 3
}
```
