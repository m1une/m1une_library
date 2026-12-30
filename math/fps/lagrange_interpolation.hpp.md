---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: math/combinatorics.hpp
    title: Combinatorics
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: math/all.hpp
    title: Math All
  - icon: ':heavy_check_mark:'
    path: math/all.hpp
    title: Math All
  - icon: ':heavy_check_mark:'
    path: math/exponential_polynomial_sum.hpp
    title: Exponential Polynomial Sums
  - icon: ':heavy_check_mark:'
    path: math/factorial_large.hpp
    title: Large Factorials and Binomial Coefficients
  - icon: ':heavy_check_mark:'
    path: math/fps/all.hpp
    title: Formal Power Series All
  - icon: ':heavy_check_mark:'
    path: math/fps/shift_sampling_points.hpp
    title: Shift of Sampling Points of a Polynomial
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/math/exponential_polynomial_sum.test.cpp
    title: verify/math/exponential_polynomial_sum.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/math/exponential_polynomial_sum_limit.test.cpp
    title: verify/math/exponential_polynomial_sum_limit.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/math/factorial_large.test.cpp
    title: verify/math/factorial_large.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/math/fps/fps_algorithms.test.cpp
    title: verify/math/fps/fps_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/math/fps/shift_of_sampling_points_of_polynomial.test.cpp
    title: verify/math/fps/shift_of_sampling_points_of_polynomial.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/math/many_factorials.test.cpp
    title: verify/math/many_factorials.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/math/math_algorithms.test.cpp
    title: verify/math/math_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/math/math_algorithms.test.cpp
    title: verify/math/math_algorithms.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"math/fps/lagrange_interpolation.hpp\"\n\n\n\n#include <cassert>\n\
    #include <type_traits>\n#include <utility>\n#include <vector>\n\n#line 1 \"math/combinatorics.hpp\"\
    \n\n\n\n#line 5 \"math/combinatorics.hpp\"\n#include <cstdint>\n#line 7 \"math/combinatorics.hpp\"\
    \n\nnamespace m1une {\nnamespace math {\n\ntemplate <class Mint>\nstruct Combinatorics\
    \ {\n   private:\n    std::vector<Mint> _factorial;\n    std::vector<Mint> _inverse_factorial;\n\
    \n   public:\n    explicit Combinatorics(int maximum = 0) : _factorial(1, Mint(1)),\
    \ _inverse_factorial(1, Mint(1)) {\n        ensure(maximum);\n    }\n\n    int\
    \ maximum() const {\n        return int(_factorial.size()) - 1;\n    }\n\n   \
    \ void ensure(int maximum) {\n        assert(maximum >= 0);\n        assert(static_cast<uint64_t>(maximum)\
    \ < Mint::mod());\n        if (maximum <= this->maximum()) return;\n\n       \
    \ const int old_maximum = this->maximum();\n        _factorial.resize(maximum\
    \ + 1);\n        _inverse_factorial.resize(maximum + 1);\n        for (int i =\
    \ old_maximum + 1; i <= maximum; i++) {\n            _factorial[i] = _factorial[i\
    \ - 1] * Mint(i);\n        }\n        _inverse_factorial[maximum] = _factorial[maximum].inv();\n\
    \        for (int i = maximum; i > old_maximum; i--) {\n            _inverse_factorial[i\
    \ - 1] = _inverse_factorial[i] * Mint(i);\n        }\n    }\n\n    const std::vector<Mint>&\
    \ factorials() const {\n        return _factorial;\n    }\n\n    const std::vector<Mint>&\
    \ inverse_factorials() const {\n        return _inverse_factorial;\n    }\n\n\
    \    Mint factorial(int n) const {\n        assert(0 <= n && n <= maximum());\n\
    \        return _factorial[n];\n    }\n\n    Mint inverse_factorial(int n) const\
    \ {\n        assert(0 <= n && n <= maximum());\n        return _inverse_factorial[n];\n\
    \    }\n\n    Mint inverse(int n) const {\n        assert(1 <= n && n <= maximum());\n\
    \        return _factorial[n - 1] * _inverse_factorial[n];\n    }\n\n    Mint\
    \ binom(int n, int k) const {\n        if (k < 0 || k > n) return Mint(0);\n \
    \       assert(n <= maximum());\n        return _factorial[n] * _inverse_factorial[k]\
    \ * _inverse_factorial[n - k];\n    }\n\n    Mint perm(int n, int k) const {\n\
    \        if (k < 0 || k > n) return Mint(0);\n        assert(n <= maximum());\n\
    \        return _factorial[n] * _inverse_factorial[n - k];\n    }\n\n    Mint\
    \ multiset(int types, int count) const {\n        if (types < 0 || count < 0)\
    \ return Mint(0);\n        if (types == 0) return Mint(count == 0);\n        const\
    \ long long total = static_cast<long long>(types) + count - 1;\n        assert(total\
    \ <= maximum());\n        return binom(static_cast<int>(total), count);\n    }\n\
    \n    Mint catalan(int n) const {\n        assert(n >= 0);\n        const long\
    \ long doubled = 2LL * n;\n        assert(doubled <= maximum());\n        return\
    \ binom(int(doubled), n) - binom(int(doubled), n + 1);\n    }\n};\n\n}  // namespace\
    \ math\n}  // namespace m1une\n\n\n#line 10 \"math/fps/lagrange_interpolation.hpp\"\
    \n\nnamespace m1une::fps {\n\nnamespace internal {\n\n// Reuse the samples as\
    \ prefix-product storage. The backward pass includes\n// the sign (-1)^(d-i) of\
    \ the denominator in the suffix product.\ntemplate <class Mint>\nMint lagrange_at_consecutive(std::vector<Mint>&\
    \ values, Mint x,\n                             const math::Combinatorics<Mint>&\
    \ comb) {\n    const int d = int(values.size()) - 1;\n    assert(d >= 0 && comb.maximum()\
    \ >= d);\n    if (x.val() < values.size()) return values[x.val()];\n    Mint prefix\
    \ = 1;\n    for (int i = 0; i <= d; ++i) {\n        values[i] *= prefix * comb.inverse_factorial(i)\
    \ * comb.inverse_factorial(d - i);\n        prefix *= x - Mint(i);\n    }\n  \
    \  Mint result = 0, suffix = 1;\n    for (int i = d; i >= 0; --i) {\n        result\
    \ += suffix * values[i];\n        suffix *= Mint(i) - x;\n    }\n    return result;\n\
    }\n\n}  // namespace internal\n\n// Given values[i] = f(start + i*step), return\
    \ f(x) for deg f < values.size().\ntemplate <class Mint>\nMint lagrange_interpolate(const\
    \ std::vector<Mint>& values, std::type_identity_t<Mint> x,\n                 \
    \         std::type_identity_t<Mint> start = 0,\n                          std::type_identity_t<Mint>\
    \ step = 1) {\n    assert(!values.empty() && values.size() <= Mint::mod());\n\
    \    if (values.size() == 1) return values[0];\n    assert(step != Mint(0));\n\
    \    x -= start;\n    if (step != Mint(1)) x /= step;\n    if (x.val() < values.size())\
    \ return values[x.val()];\n    math::Combinatorics<Mint> comb(int(values.size())\
    \ - 1);\n    auto work = values;\n    return internal::lagrange_at_consecutive(work,\
    \ x, comb);\n}\n\n}  // namespace m1une::fps\n\n\n"
  code: "#ifndef M1UNE_FPS_LAGRANGE_INTERPOLATION_HPP\n#define M1UNE_FPS_LAGRANGE_INTERPOLATION_HPP\
    \ 1\n\n#include <cassert>\n#include <type_traits>\n#include <utility>\n#include\
    \ <vector>\n\n#include \"../combinatorics.hpp\"\n\nnamespace m1une::fps {\n\n\
    namespace internal {\n\n// Reuse the samples as prefix-product storage. The backward\
    \ pass includes\n// the sign (-1)^(d-i) of the denominator in the suffix product.\n\
    template <class Mint>\nMint lagrange_at_consecutive(std::vector<Mint>& values,\
    \ Mint x,\n                             const math::Combinatorics<Mint>& comb)\
    \ {\n    const int d = int(values.size()) - 1;\n    assert(d >= 0 && comb.maximum()\
    \ >= d);\n    if (x.val() < values.size()) return values[x.val()];\n    Mint prefix\
    \ = 1;\n    for (int i = 0; i <= d; ++i) {\n        values[i] *= prefix * comb.inverse_factorial(i)\
    \ * comb.inverse_factorial(d - i);\n        prefix *= x - Mint(i);\n    }\n  \
    \  Mint result = 0, suffix = 1;\n    for (int i = d; i >= 0; --i) {\n        result\
    \ += suffix * values[i];\n        suffix *= Mint(i) - x;\n    }\n    return result;\n\
    }\n\n}  // namespace internal\n\n// Given values[i] = f(start + i*step), return\
    \ f(x) for deg f < values.size().\ntemplate <class Mint>\nMint lagrange_interpolate(const\
    \ std::vector<Mint>& values, std::type_identity_t<Mint> x,\n                 \
    \         std::type_identity_t<Mint> start = 0,\n                          std::type_identity_t<Mint>\
    \ step = 1) {\n    assert(!values.empty() && values.size() <= Mint::mod());\n\
    \    if (values.size() == 1) return values[0];\n    assert(step != Mint(0));\n\
    \    x -= start;\n    if (step != Mint(1)) x /= step;\n    if (x.val() < values.size())\
    \ return values[x.val()];\n    math::Combinatorics<Mint> comb(int(values.size())\
    \ - 1);\n    auto work = values;\n    return internal::lagrange_at_consecutive(work,\
    \ x, comb);\n}\n\n}  // namespace m1une::fps\n\n#endif  // M1UNE_FPS_LAGRANGE_INTERPOLATION_HPP\n"
  dependsOn:
  - math/combinatorics.hpp
  isVerificationFile: false
  path: math/fps/lagrange_interpolation.hpp
  requiredBy:
  - math/fps/all.hpp
  - math/fps/shift_sampling_points.hpp
  - math/all.hpp
  - math/all.hpp
  - math/factorial_large.hpp
  - math/exponential_polynomial_sum.hpp
  timestamp: '2026-12-30 21:51:28+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/math/fps/fps_algorithms.test.cpp
  - verify/math/fps/shift_of_sampling_points_of_polynomial.test.cpp
  - verify/math/exponential_polynomial_sum.test.cpp
  - verify/math/math_algorithms.test.cpp
  - verify/math/math_algorithms.test.cpp
  - verify/math/factorial_large.test.cpp
  - verify/math/many_factorials.test.cpp
  - verify/math/exponential_polynomial_sum_limit.test.cpp
documentation_of: math/fps/lagrange_interpolation.hpp
layout: document
title: Lagrange Interpolation on an Arithmetic Progression
---

## Overview

Given $N$ samples `values[i]` of a polynomial of degree less than $N$, find
its value at one point $x$. The samples lie at $s,s+d,\ldots,s+(N-1)d$.
By default they start at zero with step one.

## Interface

| Function in `m1une::fps` | Result | Time |
| --- | --- | --- |
| `template <class Mint> Mint lagrange_interpolate(const std::vector<Mint>& values, std::type_identity_t<Mint> x, std::type_identity_t<Mint> start = 0, std::type_identity_t<Mint> step = 1)` | Return $f(x)$ from `values[i] = f(start + i*step)`. | $O(N)$ |

Use modular integers over a prime field of order $p$. Require $1\le N\le p$
and a nonzero step in the field for $N>1$. The input stays unchanged.
The algorithm takes $O(N)$ extra space. It evaluates the Lagrange sum at
$(x-s)/d$ using prefix and suffix products and inverse factorials.
A point coinciding with a sample returns its value directly.

For many consecutive target points, use
[`shift_sampling_points`](https://m1une.github.io/m1une_library/math/fps/shift_sampling_points.hpp).
To recover the coefficients from arbitrary distinct points, use
[`polynomial_interpolate`](https://m1une.github.io/m1une_library/math/fps/multipoint_evaluation.hpp).

## Example

<!-- verify-run -->
```cpp
#include "math/fps/lagrange_interpolation.hpp"
#include "math/modint.hpp"
#include <cassert>
#include <vector>

int main() {
    using Mint = m1une::math::modint998244353;
    using m1une::fps::lagrange_interpolate;
    std::vector<Mint> squares = {0, 1, 4};
    assert(lagrange_interpolate(squares, 10) == 100);
    std::vector<Mint> odd_squares = {1, 9, 25};
    assert(lagrange_interpolate(odd_squares, 8, 1, 2) == 64);
}
```
