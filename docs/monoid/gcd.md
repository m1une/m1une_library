---
title: GCD Monoid
documentation_of: ../../monoid/gcd.hpp
---

## Overview

`Gcd<T>` combines **nonnegative integers** with `std::gcd`. The identity is
zero. The operation is associative, commutative and idempotent, so it also
works in a sparse table.

`T` must be an integer type other than `bool`. Normalize negative inputs with
`make` before building a structure or assigning a leaf. The absolute value
must fit in `T`. For example, widen an `int` to `long long` before normalizing
`INT_MIN`. Constructors taking `std::vector<T>` may store the values directly.
A negative leaf would violate the identity law and could give inconsistent
results for one-element ranges.

## Interface and Complexity

Let $V$ bound the stored values. The monoid uses `value_type = T`.

| Method | Description | Complexity |
| --- | --- | --- |
| `static constexpr T id()` | Returns zero. | $O(1)$ |
| `static constexpr T make(T value)` | Returns the magnitude. Asserts that a signed input is above the minimum of `T`. | $O(1)$ |
| `static constexpr T op(const T& a, const T& b)` | Returns the GCD of two nonnegative values. | $O(\log(V+2))$ |

## Example

<!-- verify-run -->
```cpp
#include "monoid/gcd.hpp"
#include "ds/segtree/segtree.hpp"
#include <cassert>
#include <vector>

int main() {
    using M = m1une::monoid::Gcd<int>;
    std::vector<int> a = {-6, 0, 9};
    for (int& x : a) x = M::make(x);
    m1une::ds::Segtree<M> tree(a);
    assert(tree.prod(0, 1) == 6);
    assert(tree.all_prod() == 3);
    tree.set(2, M::make(-12));
    assert(tree.all_prod() == 6);
}
```
