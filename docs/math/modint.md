---
title: ModInt
documentation_of: ../../math/modint.hpp
---

## Overview

A struct for automatic modular arithmetic. It wraps standard integer types to safely and automatically apply modulo operations during addition, subtraction, multiplication, and division. This is highly useful in competitive programming to prevent integer overflow and simplify code syntax.

Two integers represent the same modular value when their difference is
divisible by the modulus. For example, modulo `7`, the values `2`, `9`, and
`-5` are equivalent.

`ModInt<7>` stores all of them as the normalized representative `2`. Use
`DynamicModInt<id>` instead when the modulus is known only at runtime.

## Division and Modular Inverses

Let $M$ be the modulus. Dividing by `b` means multiplying by its modular
inverse `b.inv()`, which satisfies

$$
b \cdot b^{-1} \equiv 1 \pmod{M}.
$$

For example, $3^{-1} \equiv 4 \pmod{11}$ because $3 \cdot 4 = 12$ has
remainder $1$ modulo $11$.

An inverse exists only when the value and modulus are coprime. In particular,
with a prime modulus, every nonzero value has an inverse. This is why prime
moduli such as `998244353` and `1000000007` are common in counting problems.

For a fixed modulus, `b.inv()`, `a / b`, and `a /= b` use a compile-time
lookup table when $1 \le b \le 16$ after normalization. The table takes
64 bytes per modulus. All other values and all `DynamicModInt` inverses
use the extended Euclidean algorithm.

## Template Parameters

```cpp
template <uint32_t Modulus>
struct ModInt;

template <int Id = 0>
struct DynamicModInt;
```

The fixed modulus satisfies $1\le M\le 2^{32}-1$. Integer constructors
reduce the input before narrowing it, including signed and unsigned 128-bit
integers. For example, `modint998244353(__int128(1) << 64)` equals $932051910$.

`ModInt<Modulus>` is the value
type returned by arithmetic operators and by `pow`, `inv`, and `raw`.

`Id` distinguishes independent dynamic-modulus types. Every
`DynamicModInt<Id>` value shares one modulus, set by
`DynamicModInt<Id>::set_mod(modulus)`. Change it only when no existing value of
that type will be used again. The dynamic modulus must be in
`[1, 2^31]`.

## Type Aliases

For convenience, the library provides the following common type aliases:
* `using modint998244353 = ModInt<998244353>;`
* `using modint1000000007 = ModInt<1000000007>;`

## Construction

| Constructor | Description | Complexity |
| --- | --- | --- |
| `ModInt()` | Initializes the value to `0`. | $O(1)$ |
| `template<class Integer> ModInt(Integer v)` | Initializes from any standard integral type. Negative values are normalized, and wide unsigned values are reduced without narrowing first. | $O(1)$ |
| `DynamicModInt()` | Initializes the value to `0` under the current modulus. | $O(1)$ |
| `template<class Integer> DynamicModInt(Integer v)` | Initializes and normalizes an integer under the current modulus. | $O(1)$ |

The integral constructor accepts types such as `int`, `long long`,
`unsigned long`, and `std::mt19937::result_type` without ambiguous overloads.

## Methods

| Method | Description | Complexity |
| --- | --- | --- |
| `uint32_t val() const` | Returns the stored value in `[0, Modulus - 1]`. | $O(1)$ |
| `ModInt pow(long long n) const` | Computes the $n$-th power by binary exponentiation. | $O(\log \lvert n\rvert)$ plus one `inv()` if $n < 0$ |
| `ModInt inv() const` | Returns the modular inverse. The value and $M$ must be coprime. | $O(1)$ for stored values $1$ through $16$, otherwise $O(\log M)$ |
| `DynamicModInt inv() const` | Returns the modular inverse under the current modulus. The value and $M$ must be coprime. | $O(\log M)$ |
| `static uint32_t mod()` | Returns the modulus associated with this type. | $O(1)$ |
| `static ModInt raw(uint32_t v)` | Constructs directly from `v` without applying `% Modulus`. Use only when `v < Modulus`. | $O(1)$ |
| `static void DynamicModInt::set_mod(uint32_t modulus)` | Sets the modulus shared by this tagged dynamic type. | $O(1)$ |
| `static uint32_t DynamicModInt::mod()` | Returns the current dynamic modulus. | $O(1)$ |
| `static DynamicModInt DynamicModInt::raw(uint32_t v)` | Constructs directly from a normalized value. | $O(1)$ |

`DynamicModInt` provides the same `val`, `pow`, `inv`, arithmetic, comparison,
increment, decrement, and stream interfaces as `ModInt`.

A negative exponent requires the value to have a modular inverse. This includes
the full `long long` range, so `pow(LLONG_MIN)` is supported without signed
overflow.

## Operators

Binary arithmetic and comparison operators take another
`const ModInt<Modulus>&`. Compound assignment returns `ModInt<Modulus>&`;
ordinary arithmetic returns a new `ModInt<Modulus>` by value. Prefix increment
and decrement return a reference, while postfix increment and decrement return
the previous value.

| Operators | Description | Complexity |
| --- | --- | --- |
| `-a` | Returns the additive inverse, including zero for `a == 0`. | $O(1)$ |
| `+`, `-`, `*`, `+=`, `-=`, `*=` | Performs addition, subtraction, or multiplication with automatic modulo adjustment. | $O(1)$ |
| `/`, `/=` | Multiplies by the modular inverse of the right-hand side. | $O(1)$ for fixed moduli and normalized divisors $1$ through $16$, otherwise $O(\log M)$ |
| `++`, `--` | Increments or decrements while wrapping around `0` and `Modulus - 1`. | $O(1)$ |
| `==`, `!=` | Compares stored values. | $O(1)$ |
| `<<`, `>>` | Outputs the stored value or inputs a standard integer. | $O(1)$ |

## Example

<!-- verify-run -->
```cpp
#include <cassert>
#include "math/modint.hpp"
#include <iostream>

using mint = m1une::math::modint998244353;

int main() {
    mint a = 1000000000;
    mint b = 1000000000;
    assert(a + (-a) == 0);
    assert(mint(__int128(1) << 64) == mint(2).pow(64));

    // Automatic modulo arithmetic
    mint c = a * b; // Will not overflow and handles modulo automatically
    std::cout << "a * b = " << c << "\n";

    // Power
    mint d = a.pow(100);
    std::cout << "a^100 = " << d << "\n";

    mint inverse_cube = mint(5).pow(-3);
    std::cout << "5^-3 = " << inverse_cube << "\n";

    // Modular inverse & Division
    mint e = mint(5).inv();
    mint f = a / 5; // Equivalently uses a * mint(5).inv()
    std::cout << "Inverse of 5 = " << e << "\n";
    std::cout << "a / 5 = " << f << "\n";

    return 0;
}
```
