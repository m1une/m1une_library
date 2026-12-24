---
title: Two best candidates of distinct colors
documentation_of: ../../../algo/sequence/two_best_by_color.hpp
---

## Overview

Maintain the best candidate after excluding any one integer color. For example, in a DP where neighboring choices must have different labels, collect the current layer with `offer` and look up each transition with `excluding`.

`TwoBestByColor<T, Compare = std::less<T>>` keeps minima by default. Use `std::greater<T>` for maxima. `T` must be copyable and swappable with a strict weak ordering. `Entry` stores `int color` and `T value`. Ties may choose any color. All operations use constant space and assume constant-time value operations. Offers accumulate candidates and cannot withdraw a previous offer.

## Methods

| Signature | Behavior | Time |
| --- | --- | --- |
| `TwoBestByColor()` | Empty with a default comparator. | $O(1)$ |
| `explicit TwoBestByColor(Compare compare)` | Empty with a supplied comparator. | $O(1)$ |
| `bool offer(int color, const T& value)` | Incorporate one candidate and report whether the retained entries changed. | $O(1)$ |
| `void merge(const TwoBestByColor& rhs)` | Incorporate all candidates represented by `rhs` under the same ordering. | $O(1)$ |
| `std::optional<Entry> best() const` | Best entry, or empty if none. | $O(1)$ |
| `std::optional<Entry> second() const` | Best entry of a color different from the best, or empty. | $O(1)$ |
| `std::optional<Entry> excluding(int color) const` | Best eligible entry, or empty if none. | $O(1)$ |

## Example

<!-- verify-run -->
```cpp
#include "algo/sequence/two_best_by_color.hpp"
#include <cassert>
int main() {
    m1une::algo::TwoBestByColor<int, std::greater<int>> dp;
    dp.offer(4, 10);
    dp.offer(4, 9);
    assert(!dp.excluding(4));
    dp.offer(7, 6);
    assert(dp.excluding(4)->value == 6);
    assert(dp.excluding(0)->value == 10);
}
```
