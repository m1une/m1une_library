---
title: Lyndon Factorization
documentation_of: ../../string/lyndon_factorization.hpp
---

## Overview

The Lyndon factorization decomposes a sequence into a lexicographically
non-increasing sequence of Lyndon words. It is useful in string ordering,
minimal rotations, runs, and suffix-related algorithms.

The implementation uses Duval's algorithm. Including this header also includes
`minimum_rotation.hpp` for compatibility, so `minimum_cyclic_shift` remains
available to existing users.

`std::string`, `std::string_view` and character arrays use unsigned byte order,
matching [suffix arrays](https://m1une.github.io/m1une_library/string/suffix_array.hpp).
Character arrays omit one trailing null if present and preserve embedded
zeroes. Other indexable sequences use their element type's `operator<`.

## Functions

| Function | Description | Complexity |
| --- | --- | --- |
| `std::vector<int> lyndon_factor_boundaries(const Sequence& sequence)` | Returns boundaries `0 = a[0] < a[1] < ... < a[k] = N`. | $O(N)$ |
| `std::vector<std::pair<int, int>> lyndon_factorization(const Sequence& sequence)` | Returns the factor intervals as half-open ranges `[left, right)`. | $O(N)$ |
| `int minimum_cyclic_shift(const Sequence& sequence)` | Compatibility re-export from `minimum_rotation.hpp`; returns the earliest minimum cyclic shift. | $O(N)$ |

For an empty sequence, `lyndon_factor_boundaries` returns `{0}`,
`lyndon_factorization` returns an empty vector, and `minimum_cyclic_shift`
returns `0`.

## Example

```cpp
#include "string/lyndon_factorization.hpp"

#include <iostream>
#include <string>

int main() {
    std::string text = "banana";
    auto factors = m1une::string::lyndon_factorization(text);

    for (auto [left, right] : factors) {
        std::cout << text.substr(left, right - left) << "\n";
    }

    int start = m1une::string::minimum_cyclic_shift(text);
    std::cout << text.substr(start) + text.substr(0, start) << "\n";
}
```
