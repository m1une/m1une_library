---
title: Integer to Bit String
documentation_of: ../../utilities/bitstring.hpp
---

## Overview

`m1une::utilities::to_bitstring` formats an integer as a string of `0` and
`1` characters, most significant bit first. The
[contest template](https://m1une.github.io/m1une_library/guide.html#contest-template) also makes
`to_bitstring` available without a namespace prefix.

## Interface and Complexity

| Method | Description | Complexity |
| --- | --- | --- |
| `template<class Integer> std::string to_bitstring(Integer value, int width = -1)` | Returns the digits without a prefix or separators. | $O(1+W)$ time, $O(W)$ output, $O(1)$ auxiliary space |

$W$ is the number of output characters. The input can be a built-in integer,
including signed and unsigned 128-bit integers on GCC and Clang.

* With the default `width = -1`, zero becomes `"0"` and positive values have
  no leading zeroes. A negative input uses its type's full two's-complement
  representation.
* For `width >= 0`, the result contains **exactly** `width` bits. A narrower
  width keeps the low bits. A wider width pads nonnegative values with zeroes
  and negative values with ones. Width zero returns an empty string.
* Values of `width` below `-1` are invalid.

For base-$b$ digits as integers, see
[Base-N conversion](https://m1une.github.io/m1une_library/math/base_n.hpp).

## Example

<!-- verify-run -->
```cpp
#include "utilities/bitstring.hpp"
#include <cassert>

int main() {
    using m1une::utilities::to_bitstring;
    assert(to_bitstring(5) == "101");
    assert(to_bitstring(5, 8) == "00000101");
    assert(to_bitstring(13, 3) == "101");
    assert(to_bitstring(-2, 8) == "11111110");
}
```
