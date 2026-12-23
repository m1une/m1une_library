---
title: Number Theory
documentation_of: ../../math/number_theory.hpp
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
