---
title: Dynamic Bitset
documentation_of: ../../utilities/dynamic_bitset.hpp
---

## Overview

`DynamicBitset` stores $N$ bits in $O(N/w)$ words of $w=64$ bits each.
Bit zero is the least significant bit. Padding in the last word is always zero.
Sizes and shift counts are nonnegative `int` values. A left shift moves bit
`i` to `i + k`. Both shifts keep the size fixed, discard bits outside
`[0, N)` and fill vacated positions with zero. Shifting by at least `N` clears
all bits, so `or_shift_left(k)` leaves the bitset unchanged in this case.

For one-shot subset sum queries see the
[knapsack helpers](https://m1une.github.io/m1une_library/algo/dp/knapsack.hpp).

## Methods

| Method | Description | Complexity |
| --- | --- | --- |
| `DynamicBitset()` | Initializes an empty bitset of size `0`. | $O(1)$ |
| `explicit DynamicBitset(int n, bool val = false)` | Initializes a bitset of size `n`. If `val` is `true`, all logical bits are set to `1`; otherwise they are set to `0`. | $O(N/w)$ |
| `int size() const` | Returns the logical number of bits. | $O(1)$ |
| `void resize(int n, bool val = false)` | Keeps the common prefix and fills new bits with `val`. Truncated bits are discarded. | $O(\max(N,n)/w)$ worst case |
| `bool test(int i) const` | Returns whether bit `i` is set. | $O(1)$ |
| `void set(int i)` | Sets bit `i` to `true`. | $O(1)$ |
| `void set()` | Sets all logical bits to `true`. | $O(N/w)$ |
| `void reset(int i)` | Sets bit `i` to `false`. | $O(1)$ |
| `void reset()` | Sets all bits to `false`. | $O(N/w)$ |
| `void flip(int i)` | Flips bit `i`. | $O(1)$ |
| `void flip()` | Flips all logical bits. | $O(N/w)$ |
| `int popcount() const` | Returns the number of set bits. | $O(N/w)$ |
| `int count(int l, int r) const` | Counts set bits in `[l, r)`. | $O((r-l)/w)$ |
| `int find_first() const` | Returns the first set index or `-1`. | $O(N/w)$ |
| `int find_next(int i) const` | Returns the next set index strictly after `i` or `-1`. Accepts `-1 <= i < N`. | $O((N-i)/w)$ |
| `int lowbit() const` | Returns the smallest index `i` such that bit `i` is set, or `-1` if no bit is set. | $O(N/w)$ |
| `int topbit() const` | Returns the largest index `i` such that bit `i` is set, or `-1` if no bit is set. | $O(N/w)$ |
| `bool any() const` | Returns `true` if at least one bit is set. | $O(N/w)$ |
| `bool all_set() const`, `bool all() const` | Returns `true` if all logical bits are set. For size `0`, this returns `true`. | $O(N/w)$ |
| `bool none() const` | Returns `true` if no bit is set. | $O(N/w)$ |
| `DynamicBitset& operator<<=(int k)`, `DynamicBitset& operator>>=(int k)` | Shifts in place. | $O(N/w)$ |
| `DynamicBitset operator<<(DynamicBitset bits, int k)`, `DynamicBitset operator>>(DynamicBitset bits, int k)` | Returns a shifted copy. | $O(N/w)$ |
| `DynamicBitset& or_shift_left(int k)` | Sets every bit reachable by shifting the original set bits left by `k`. Preserves the original set bits. | $O(N/w)$ time and $O(1)$ extra space |
| `operator&=`, `operator\|=`, `operator^=` | Performs an in-place bitwise operation with another bitset of the same size. | $O(N/w)$ |
| `operator&`, `operator\|`, `operator^`, `operator~` | Returns the result of a bitwise operation. | $O(N/w)$ |

## Notes

**Cost of a full scan.** At $N=10^6$, the bit array occupies 15,625
64-bit words (125,000 bytes). A full `popcount()` calls the population-count
builtin once per word. A smaller range can use `count(l, r)` to visit only
the words it intersects.

With the contest template's `all(v)` macro, use `bits.all_set()`. Both
spellings have the same behavior when the macro is absent.

- Use `popcount()` for the whole bitset and `count(l, r)` for a range.
- `lowbit()` and `topbit()` return bit indices, not bit masks.
- The implementation uses `__builtin_popcountll`, `__builtin_ctzll`, and `__builtin_clzll`, so it targets GCC/Clang-compatible competitive-programming environments.
- Unused high bits in the last 64-bit block are always cleared after operations that may touch them.

## Example

This subset sum DP uses each weight once. One update reads the old bits
even when the source and destination share a word.

<!-- verify-run -->
```cpp
#include "utilities/dynamic_bitset.hpp"
#include <cassert>
#include <vector>

int main() {
    m1une::utilities::DynamicBitset dp(70);
    dp.set(0);
    for (int w : {2, 3, 64}) dp.or_shift_left(w);
    assert(dp.test(69) && !dp.test(4));
    assert(dp.count(64, 70) == 4);

    std::vector<int> sums;
    for (int i = dp.find_first(); i != -1; i = dp.find_next(i)) {
        sums.push_back(i);
    }
    assert(sums.size() == 8);
    dp.resize(64);
    dp.resize(70);
    assert(dp.topbit() == 5);
}
```
