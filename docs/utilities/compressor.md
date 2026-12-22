---
title: Compressor
documentation_of: ../../utilities/compressor.hpp
---

## Overview

`Compressor<T, Compare = std::less<T>>` maps coordinates to zero-based ranks
in the order defined by `Compare`. The comparator must define a strict weak
ordering. Two values share a rank when neither compares before the other.
The compressor keeps one representative per rank. No equality operator is
required.

A constructor taking values builds immediately. After `add`, call `build()`
before looking up or restoring coordinates. Rebuilding can change every rank.
The number of stored values must fit in `int`.

## Methods

Let $N$ be the number of stored values and $M$ the length of a batch.
Bounds assume constant-time comparisons and element operations.

| Method | Description | Complexity |
| --- | --- | --- |
| `Compressor()` | Creates an empty compressor. | $O(1)$ |
| `explicit Compressor(Compare compare)` | Creates an empty compressor with the supplied ordering. | $O(1)$ |
| `explicit Compressor(std::vector<T> values, Compare compare = Compare{})` | Builds from a vector. | $O(N \log N)$ |
| `Compressor(std::initializer_list<T> values, Compare compare = Compare{})` | Builds from an initializer list. | $O(N \log N)$ |
| `template<class Iterator> Compressor(Iterator first, Iterator last, Compare compare = Compare{})` | Builds from `[first, last)`. | $O(N \log N)$ |
| `void reserve(int n)` | Reserves room for at least `n` elements. | $O(N)$ worst case |
| `void add(const T& value)` | Appends one coordinate and invalidates the rank mapping. | Amortized $O(1)$ |
| `void build()` | Sorts and merges equivalent coordinates. | $O(N \log N)$ |
| `int get(const T& value) const` | Returns the rank or throws `std::out_of_range` if absent. | $O(\log N)$ |
| `std::optional<int> get_if(const T& value) const` | Returns the rank or `std::nullopt` if absent. | $O(\log N)$ |
| `std::vector<int> compress(const std::vector<T>& values) const` | Applies `get` in input order. A missing value throws `std::out_of_range`. | $O(M \log(N+1))$ time and $O(M)$ output |
| `int lower_bound(const T& value) const` | Returns the first rank that does not precede `value`, or `size()`. | $O(\log N)$ |
| `int upper_bound(const T& value) const` | Returns the first rank strictly after `value`, or `size()`. | $O(\log N)$ |
| `bool contains(const T& value) const` | Tests membership under the comparator. | $O(\log N)$ |
| `typename std::vector<T>::const_reference operator[](int index) const` | Returns a representative. An invalid rank throws `std::out_of_range`. | $O(1)$ |
| `const std::vector<T>& values() const` | Returns the ordered representatives. | $O(1)$ |
| `int size() const` | Counts stored entries, including duplicates before rebuilding. | $O(1)$ |
| `bool empty() const` | Tests whether any entries are stored. | $O(1)$ |

## Example

<!-- verify-run -->
```cpp
#include "utilities/compressor.hpp"
#include <cassert>
#include <functional>
#include <vector>

int main() {
    std::vector<int> xs = {100, -5, 100, 7};
    m1une::utilities::Compressor<int, std::greater<int>> comp(xs);
    const std::vector<int> expected = {0, 2, 0, 1};
    assert(comp.compress(xs) == expected);
    assert(!comp.get_if(8));

    comp.add(8);
    comp.build();
    assert(comp.get(8) == 1 && comp[2] == 7);
}
```
