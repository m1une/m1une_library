---
title: Solve Formal Power Series Equation
documentation_of: ../../../math/fps/solve_fps_equation.hpp
---

## Overview

Use `m1une::fps::solve_fps_equation` when you know an equation for a
generating function $y(x)$ and want its first $n$ coefficients. For example,
the generating function for the Catalan numbers satisfies $y=1+xy^2$.
You can use this equation directly
without first finding a closed form for $y$.

## Catalan numbers

To call `solve_fps_equation(n, c, G, dG)`, work out three things on paper.

1. Move all terms to the left so that $G(x,y)=0$. Here $G(x,y)=y-1-xy^2$.
2. Differentiate with respect to $y$, treating $x$ as a constant.
   This gives $\partial_y G(x,y)=1-2xy$.
3. Set $x=0$ in the original equation. This gives $c=y(0)=1$.

**Why does the code call `G(y, m)` when the formula says $G(x,y)$?**
The series $x=0+1x+0x^2+\cdots$ is fixed. Define it once as
`Fps x = {0, 1}` and capture it in both lambdas. The solver supplies the
current guess `y` and the number of coefficients `m` it needs.
Return the first $m$ coefficients of each expression with `.pre(m)`.

```cpp
#include "math/fps/solve_fps_equation.hpp"
#include "math/modint.hpp"

#include <iostream>

using mint = m1une::math::modint998244353;
using Fps = m1une::fps::FormalPowerSeries<mint>;

int main() {
    const int n = 8;
    const Fps x = {0, 1};

    auto G = [&](const Fps& y, int m) {
        return (y - Fps{1} - x * y * y).pre(m);
    };
    auto dG = [&](const Fps& y, int m) {
        return (Fps{1} - mint(2) * x * y).pre(m);
    };

    Fps ans = m1une::fps::solve_fps_equation(n, mint(1), G, dG);
    for (mint a : ans) std::cout << a << ' ';
    // 1 1 2 5 14 42 132 429
}
```

For $n=8$ the solver calls both lambdas with `m` equal to 2, 4, then 8.
The first step evaluates $G(x,1)=-x$ and $\partial_y G(x,1)=1-2x$
modulo $x^2$. The solver uses these values to obtain $y=1+x$ modulo
$x^2$ and continues until it has all eight coefficients.
In the result, `ans[k]` is the coefficient of $x^k$, so `ans[4]` is 14.

If you only need $[x^4]y$, set $w=y-1$ to obtain $w=x(1+w)^2$.
Then $[x^4]y=[x^4]w$, which you can compute directly with
[Lagrange inversion](https://m1une.github.io/m1une_library/math/fps/lagrange_inversion.hpp#coefficient-of-w).

## Interface

```cpp
template <class Mint, class Function, class Derivative>
FormalPowerSeries<Mint> solve_fps_equation(
    int degree,
    Mint constant_solution,
    Function function,
    Derivative derivative
);

template <class Mint, class Function, class Derivative>
FormalPowerSeries<Mint> solve_fps_equation(
    FormalPowerSeries<Mint> initial,
    int degree,
    Function function,
    Derivative derivative
);
```

Both overloads return $n$ coefficients of a series satisfying
$G(x,y(x))=0\pmod{x^n}$, where $n$ is `degree`.

| Function | Starting point | Time |
| --- | --- | --- |
| `solve_fps_equation(n, c, G, dG)` | The constant term $c=y(0)$ with $G(0,c)=0$. | $O(C_G(n)+C_{dG}(n)+M(n))$ |
| `solve_fps_equation(initial, n, G, dG)` | A nonempty prefix of length $k$ satisfying $G(x,\mathrm{initial})=0\pmod{x^k}$. | $O(C_G(n)+C_{dG}(n)+M(n))$ |

* `G(y, m)` evaluates $G(x,y)$ modulo $x^m$.
* `dG(y, m)` evaluates $\partial_y G(x,y)$ modulo $x^m$. Calling
  `y.derivative()` would differentiate the series with respect to $x$.
* The constant term $\partial_y G(0,c)$ must be invertible. Over a field,
  check that it is nonzero. In the Catalan example it is $1$.
* $n$ must be nonnegative. For $n=0$ the result is empty. The solver copies
  `initial`. If it already contains at least $n$ coefficients, the solver
  returns its first $n$ coefficients without calling either lambda.

Each Newton step doubles the precision up to $n$. The time bounds assume
that the costs of evaluating `G` and `dG` and multiplying series
($C_G$, $C_{dG}$ and $M$, respectively) sum over these steps to at most a
constant times their final costs. The Catalan example takes $O(n\log n)$
time and $O(n)$ auxiliary space with NTT multiplication.

For equations whose derivative is a general linear operator, use the custom
quotient overload of [`newton_method`](https://m1une.github.io/m1une_library/math/newton_method.hpp).

<a id="example"></a>

## Square roots

The constant term can select between multiple solutions. For a known series
$a(x)$ with $a(0)=1$, solve $G(x,y)=y^2-a(x)=0$ with $\partial_y G=2y$.
Passing $c=1$ selects the square root starting with $1$. Passing $c=-1$
selects its negative.

<!-- verify-run -->
```cpp
#include "math/fps/solve_fps_equation.hpp"
#include "math/modint.hpp"

#include <cassert>

using mint = m1une::math::modint998244353;
using Fps = m1une::fps::FormalPowerSeries<mint>;

int main() {
    const int n = 8;
    Fps a = {1, 2, 3, 4};
    a.resize(n);

    auto G = [&](const Fps& y, int m) {
        return (y * y).pre(m) - a.pre(m);
    };
    auto dG = [](const Fps& y, int m) {
        return (mint(2) * y).pre(m);
    };

    Fps root = m1une::fps::solve_fps_equation(n, mint(1), G, dG);
    assert(root[0] == mint(1));
    assert((root * root).pre(n) == a);
}
```
