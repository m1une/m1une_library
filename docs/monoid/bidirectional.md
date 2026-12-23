---
title: Bidirectional Monoid
documentation_of: ../../monoid/bidirectional.hpp
---

## Overview

`m1une::monoid::Bidirectional<M>` stores the product of a sequence in
both directions. For a product `q` over `[l, r)`, `q.forward` folds from
`l` to `r - 1` and `q.backward` folds from `r - 1` to `l`. Reversing the
order leaves the individual values unchanged.

`M` must satisfy [`IsMonoid`](https://m1une.github.io/m1une_library/monoid/concept.hpp).
`T` is `M::value_type`. The wrapper's `value_type` contains two fields
of type `T`. Its `commutative` flag follows `M::commutative` when present
and defaults to `false`. The bounds assume constant-time operations on `T`.

## Methods

| Method | Description | Time |
| --- | --- | --- |
| `static constexpr value_type make(const T& x)` | Makes a leaf with `x` in both directions. | $O(1)$ |
| `static constexpr value_type id()` | Returns the identity in both directions. | $O(1)$ |
| `static constexpr value_type op(const value_type& left, const value_type& right)` | Concatenates two intervals, combining the backward products in reverse order. | $O(1)$ |

## Example

[`Affine`](https://m1une.github.io/m1une_library/monoid/affine.hpp) composes
the right operand first. Use `backward` to apply the maps in array order.
For paths on a tree, [`TreePathProduct`](https://m1une.github.io/m1une_library/graph/tree/path_product.hpp)
handles the directions automatically.

<!-- verify-run -->
```cpp
#include "ds/segtree/segtree.hpp"
#include "monoid/affine.hpp"
#include "monoid/bidirectional.hpp"
#include <cassert>
#include <vector>

int main() {
    using F = m1une::monoid::Affine<long long>;
    using Both = m1une::monoid::Bidirectional<F>;
    std::vector<F::value_type> a = {F::make_add(1), F::make_mul(3)};
    m1une::ds::Segtree<Both> tree(a);
    auto q = tree.prod(0, 2);
    assert(q.forward.second == 1);   // 3x + 1
    assert(q.backward.second == 3);  // 3x + 3
}
```
