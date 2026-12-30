---
title: Multipoint Evaluation and Interpolation
documentation_of: ../../../math/fps/multipoint_evaluation.hpp
---

## Overview

Use a subproduct tree to evaluate and interpolate polynomials or change basis.

* Multipoint evaluation computes $f(x_i)$ for many points $x_i$.
* Interpolation constructs the unique polynomial $f$ of degree less than $N$
  such that $f(x_i) = y_i$ for every point-value pair.
* [Newton basis conversion](https://m1une.github.io/m1une_library/math/fps/multipoint_evaluation.hpp#newton-basis-conversion)
  rewrites the coefficients in the basis determined by the ordered points.

Building `SubproductTree` once is useful when several polynomials are evaluated
at the same points. The free functions provide the same operations when the
tree is needed only once.

## Complexity Notation

* $N$ is the number of points.
* $D$ is the number of coefficients in the polynomial being evaluated.

Polynomial multiplication uses the NTT-based convolution from
`math/fps/convolution.hpp`.

## Subproduct Tree

For each point $x_i$, a leaf stores the polynomial

$$
P_i(x) = x - x_i.
$$

Each internal node stores the product of its two children. Therefore, the root
contains

$$
P(x) = \prod_{i=0}^{N-1}(x - x_i).
$$

The tree stores $O(N \log N)$ coefficients in total.

### Multipoint Evaluation

Evaluation propagates polynomial remainders from the root toward the leaves.
If a node represents polynomial $P_v(x)$, it receives

$$
f(x) \bmod P_v(x).
$$

The remainder is reduced modulo each child polynomial and passed downward. At
leaf $i$, the modulus is $x - x_i$, so the constant remainder is exactly
$f(x_i)$.

This evaluates all points together instead of applying Horner's method
independently at every point.

### Interpolation

Interpolation requires the points to be distinct. Let

$$
P(x) = \prod_{i=0}^{N-1}(x - x_i).
$$

The tree first evaluates $P'(x)$ at every point and computes the leaf weights

$$
w_i = \frac{y_i}{P'(x_i)}.
$$

For an internal node with left and right product polynomials $P_L$ and $P_R$,
the corresponding interpolation polynomials are combined as

$$
F = F_L P_R + F_R P_L.
$$

At the root, this is the Lagrange interpolation polynomial through all
$(x_i, y_i)$. Distinct points guarantee that every $P'(x_i)$ is nonzero and
invertible.

## Interface

```cpp
template <class Mint>
struct SubproductTree {
    explicit SubproductTree(const std::vector<Mint>& points);

    int size() const;
    const FormalPowerSeries<Mint>& product() const;
    std::vector<Mint> evaluate(
        const FormalPowerSeries<Mint>& polynomial) const;
    FormalPowerSeries<Mint> interpolate(
        const std::vector<Mint>& values) const;
    std::vector<Mint> monomial_to_newton(
        const std::vector<Mint>& coefficients) const;
    FormalPowerSeries<Mint> newton_to_monomial(
        const std::vector<Mint>& coefficients) const;
};
```

| Method | Description | Complexity |
| --- | --- | --- |
| `explicit SubproductTree(const std::vector<Mint>& points)` | Builds the product tree for `points`. | $O(N \log^2 N)$ |
| `int size() const` | Returns the number of points. | $O(1)$ |
| `const Fps& product() const` | Returns $\prod_i (x - x_i)$. For no points, returns the constant polynomial $1$. | $O(1)$ |
| `std::vector<Mint> evaluate(const Fps& polynomial) const` | Returns `polynomial(points[i])` for every point. | $O(D \log D + N \log^2 N)$ |
| `Fps interpolate(const std::vector<Mint>& values) const` | Returns the polynomial of degree less than $N$ whose value at `points[i]` is `values[i]`. | $O(N \log^2 N)$ |
| `std::vector<Mint> monomial_to_newton(const std::vector<Mint>& coefficients) const` | Convert ordinary coefficients to Newton coefficients. | $O(N\log^2 N)$ |
| `Fps newton_to_monomial(const std::vector<Mint>& coefficients) const` | Convert Newton coefficients to ordinary coefficients. | $O(N\log^2 N)$ |

If $D \le N$, evaluation simplifies to $O(N \log^2 N)$. The tree itself uses
$O(N \log N)$ memory. Evaluation and interpolation use
$O(N \log N + D)$ auxiliary memory.

`interpolate` requires `values.size() == size()` and pairwise distinct points.
For an empty point set, evaluation returns an empty vector and interpolation
returns an empty polynomial.

## Free Functions

```cpp
template <class Mint>
std::vector<Mint> multipoint_evaluate(
    const FormalPowerSeries<Mint>& polynomial,
    const std::vector<Mint>& points);

template <class Mint>
FormalPowerSeries<Mint> polynomial_interpolate(
    const std::vector<Mint>& points,
    const std::vector<Mint>& values);
```

Each free function constructs a temporary `SubproductTree` and performs the
corresponding operation. Their bounds are therefore:

| Function | Complexity |
| --- | --- |
| `template <class Mint> std::vector<Mint> multipoint_evaluate(const FormalPowerSeries<Mint>& polynomial, const std::vector<Mint>& points)` | $O(D \log D + N \log^2 N)$ |
| `template <class Mint> FormalPowerSeries<Mint> polynomial_interpolate(const std::vector<Mint>& points, const std::vector<Mint>& values)` | $O(N \log^2 N)$ |

## Newton basis conversion

For an ordered list of $N$ nodes $p_i$, convert between $a$ and $b$ in

$$
\sum_{i=0}^{N-1}a_i x^i =
\sum_{i=0}^{N-1}b_i\prod_{j=0}^{i-1}(x-p_j).
$$

Supply exactly $N$ coefficients. Nodes may repeat. The final node does
not affect the result. Omitting the nodes uses $p_j=j$, giving the falling
factorial basis $1,x,x(x-1),\ldots$. All calls preserve trailing zeroes,
return an empty result for $N=0$ and leave the inputs unchanged.

| Free function in `m1une::fps` | Time |
| --- | --- |
| `template <class Mint> std::vector<Mint> monomial_to_newton(const std::vector<Mint>& coefficients, const std::vector<Mint>& nodes)` | $O(N\log^2 N)$ |
| `template <class Mint> std::vector<Mint> monomial_to_newton(const std::vector<Mint>& coefficients)` | $O(N\log^2 N)$ |
| `template <class Mint> FormalPowerSeries<Mint> newton_to_monomial(const std::vector<Mint>& coefficients, const std::vector<Mint>& nodes)` | $O(N\log^2 N)$ |
| `template <class Mint> FormalPowerSeries<Mint> newton_to_monomial(const std::vector<Mint>& coefficients)` | $O(N\log^2 N)$ |

These calls require the modular arithmetic supported by
[`FormalPowerSeries`](https://m1une.github.io/m1une_library/math/fps/formal_power_series.hpp).
They use $O(N\log N)$ space including the tree. Conversion to Newton
coefficients uses a reversed series quotient and middle products.
Conversion back combines adjacent blocks as $f_L+P_L f_R$.

<!-- verify-run -->
```cpp
#include "math/fps/multipoint_evaluation.hpp"
#include <cassert>

int main() {
    using namespace m1une::fps;
    using Mint = m1une::math::modint998244353;
    std::vector<Mint> square = {0, 0, 1};
    std::vector<Mint> falling = {0, 1, 1};  // x^2 = x + x(x-1)
    assert(monomial_to_newton(square) == falling);
    assert(newton_to_monomial(falling) == square);

    SubproductTree<Mint> tree({2, 2, 2});
    std::vector<Mint> shifted = {4, 4, 1};  // in powers of (x-2)
    assert(tree.monomial_to_newton(square) == shifted);
    assert(tree.newton_to_monomial(shifted) == square);
}
```

## Reusing a Subproduct Tree

<!-- verify-run -->
```cpp
#include "math/fps/multipoint_evaluation.hpp"
#include "math/modint.hpp"

#include <cassert>
#include <vector>

using mint = m1une::math::modint998244353;
using Fps = m1une::fps::FormalPowerSeries<mint>;

int main() {
    Fps f = {3, 1, 4};
    std::vector<mint> points = {0, 2, 5};

    m1une::fps::SubproductTree<mint> tree(points);
    std::vector<mint> values = tree.evaluate(f);

    assert(values[0] == mint(3));
    assert(values[1] == mint(21));
    assert(values[2] == mint(108));

    Fps restored = tree.interpolate(values);
    assert(restored == f);
}
```

## One-Shot Multipoint Evaluation

Use `multipoint_evaluate` when the points are needed for only one polynomial.

<!-- verify-run -->
```cpp
#include "math/fps/multipoint_evaluation.hpp"
#include "math/modint.hpp"

#include <cassert>
#include <vector>

using mint = m1une::math::modint998244353;
using Fps = m1une::fps::FormalPowerSeries<mint>;

int main() {
    // f(x) = 2x^3 - x + 5
    Fps f = {5, -1, 0, 2};
    std::vector<mint> points = {-2, 0, 3};

    std::vector<mint> values =
        m1une::fps::multipoint_evaluate(f, points);

    assert(values[0] == mint(-9));
    assert(values[1] == mint(5));
    assert(values[2] == mint(56));
}
```

## One-Shot Polynomial Interpolation

Use `polynomial_interpolate` to recover the unique polynomial of degree less
than the number of distinct points.

<!-- verify-run -->
```cpp
#include "math/fps/multipoint_evaluation.hpp"
#include "math/modint.hpp"

#include <cassert>
#include <vector>

using mint = m1une::math::modint998244353;
using Fps = m1une::fps::FormalPowerSeries<mint>;

int main() {
    // The points lie on f(x) = x^2 + 2x + 3.
    std::vector<mint> points = {-1, 0, 2};
    std::vector<mint> values = {2, 3, 11};

    Fps f = m1une::fps::polynomial_interpolate(points, values);

    Fps expected = {3, 2, 1};
    assert(f == expected);
}
```

## Empty Inputs

Both free functions accept an empty point set.

<!-- verify-run -->
```cpp
#include "math/fps/multipoint_evaluation.hpp"
#include "math/modint.hpp"

#include <cassert>
#include <vector>

using mint = m1une::math::modint998244353;
using Fps = m1une::fps::FormalPowerSeries<mint>;

int main() {
    Fps f = {1, 2, 3};
    std::vector<mint> points;
    std::vector<mint> values;

    assert(m1une::fps::multipoint_evaluate(f, points).empty());
    assert(m1une::fps::polynomial_interpolate(points, values).empty());
}
```
