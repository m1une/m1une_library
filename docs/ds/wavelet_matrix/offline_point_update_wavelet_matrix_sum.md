---
title: Offline Point Update Wavelet Matrix with Sums
documentation_of: ../../../ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.hpp
---

## Overview

`m1une::ds::OfflinePointUpdateWaveletMatrixSum<T, Sum>` maintains a fixed-length array of **keys** and **weights**. In any subarray,
you can find the $k$-th smallest key, sum the weights of the $k$ smallest
keys, or count how many keys you need to reach a target weight.

**Register possible keys offline, then update and query online.** For each
position, list the keys you might assign there. The initial key is always
allowed. You can decide which update to make after seeing a query result.
Weights and query bounds can be chosen freely at runtime.

If the keys are the values you want to sum, use the two-argument constructor
and `set(position, key)`. Both use the key as its own weight.

## Quick start

<!-- verify-run -->
```cpp
#include "ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    using WM = m1une::ds::OfflinePointUpdateWaveletMatrixSum<int>;
    std::vector<int> values = {4, 1, 7};
    std::vector<std::pair<int, int>> candidates;
    candidates.emplace_back(2, 5);
    candidates.emplace_back(2, 9);
    WM wm(values, candidates);

    int median = wm.kth_smallest(0, 3, 1);  // 4
    wm.set(2, median < 5 ? 5 : 9);         // [4, 1, 5]
    assert(wm.sum_k_largest(0, 3, 2) == 9);

    wm.set_weight(2, 100);  // key 5 now has weight 100
    assert(wm.sum_k_largest(0, 3, 2) == 104);
    assert(wm.min_count_largest_sum_at_least(0, 3, 101) == 2);
}
```

Here `set(2, 7)` would restore the initial value. `set(0, 5)` is invalid
because the example registered $5$ only at position $2$. If new keys arrive
without warning or you need insertions and erasures, consider
[Dynamic Wavelet Matrix with Sums](https://m1une.github.io/m1une_library/ds/wavelet_matrix/dynamic_wavelet_matrix_sum.hpp)
for integral keys. See [Choosing a Wavelet Matrix](https://m1une.github.io/m1une_library/data-structures.html#choosing-a-wavelet-matrix) for the static and dynamic alternatives.

## Construction

```cpp
template <class T, class Sum = std::conditional_t<
    std::is_integral_v<T> && (sizeof(T) <= 4), long long, T>>
class OfflinePointUpdateWaveletMatrixSum;
```

| Constructor | Initial weights |
| --- | --- |
| `OfflinePointUpdateWaveletMatrixSum(const std::vector<T>& initial_values, const std::vector<std::pair<int, T>>& update_candidates)` | Each key converted to `Sum`. |
| `template <class Weight = Sum> OfflinePointUpdateWaveletMatrixSum(const std::vector<T>& initial_keys, const std::vector<Weight>& initial_weights, const std::vector<std::pair<int, T>>& update_candidates)` | One weight per key, in the same order. |

`Sum` defaults to `long long` for integral keys of at most four bytes and
to `T` otherwise. `Weight` defaults to `Sum`. When `T` is an integral type of at most four
bytes and `Sum` is `long long`, the constructor also accepts `std::vector<T>`
for weights. For example, you can pass two `std::vector<int>` arrays and
still get `long long` sums.

Pass candidates as `(position, key)` pairs in any order. Duplicates are
allowed. Positions are zero-based and all ranges are half-open. Invalid
positions and unregistered assignments trigger assertions in debug builds.

### Complexity

| Symbol | Meaning |
| --- | --- |
| $N$ | Array length, fixed at construction. |
| $C$ | Number of supplied candidate pairs, including duplicates. |
| $M$ | Number of distinct position–key pairs, including the initial pairs. |
| $V$ | Number of distinct keys across all $M$ pairs. |
| $H$ | Number of levels, $O(\log V)$. This is the bit width of $V-1$ for $V>1$ and one otherwise. |

In the example, $N = 3$, $C = 2$, $M = 5$, $V = 5$ and $H = 3$.
Count logarithmic factors as at least one. $M$ must fit in `int`.

Both constructors take $O((N+C)\log(N+C) + MH)$ time. Sorting, deduplication
and coordinate compression account for the first term. Each level takes
$O(M)$ time, including linear Fenwick construction. Peak space is
$O(N+C+MH)$ and the finished structure occupies $O(MH)$ space for nonempty
arrays. Updates and queries use $O(1)$ auxiliary space.

## Access and point updates

All accessors take $O(1)$ time.

| Method | Result |
| --- | --- |
| `int size() const` | Array length. |
| `bool empty() const` | Whether the array is empty. |
| `T access(int position) const` | Current key. |
| `T operator[](int position) const` | Same as `access(position)`. |
| `Sum weight(int position) const` | Current weight. |
| `std::pair<T, Sum> get(int position) const` | Current `(key, weight)` pair. |

All updates take $O(H\log M)$ time and change the array in place.

| Method | New key | New weight |
| --- | --- | --- |
| `void set(int position, T key)` | `key` | `key` converted to `Sum` |
| `void set(int position, T key, const Sum& new_weight)` | `key` | `new_weight` |
| `void set_value(int position, T key)` | `key` | Unchanged |
| `void set_weight(int position, const Sum& new_weight)` | Unchanged | `new_weight` |
| `void add_weight(int position, const Sum& delta)` | Unchanged | Old weight plus `delta` |

For signed integer weights, `set_weight` can replace a weight even when
the difference between the new and old weights would overflow `Sum`.
The weights and aggregate sums must still fit in `Sum`.

## Range queries

All queries below use `[left, right)` unless stated otherwise. Query keys
and bounds need no registration.

### Counts and sums

| Method | Result | Time |
| --- | --- | --- |
| `int rank(T key, int right) const` | Count of `key` in `[0, right)`. | $O(\log V + \log N)$ |
| `int rank(T key, int left, int right) const` | Count of `key`. | $O(\log V + \log N)$ |
| `int range_freq(int left, int right, T upper) const` | Count of keys below `upper`. | $O(H\log M)$ |
| `int range_freq(int left, int right, T lower, T upper) const` | Count of keys in `[lower, upper)`. | $O(H\log M)$ |
| `Sum range_sum(int left, int right) const` | Total weight. | $O(\log N)$ |
| `Sum range_sum(int left, int right, T upper) const` | Weight of keys below `upper`. | $O(H\log M)$ |
| `Sum range_sum(int left, int right, T lower, T upper) const` | Weight of keys in `[lower, upper)`. | $O(H\log M)$ |

`rank` looks up the compressed key. With at most six levels, it maps
both endpoints through the routing bit vectors. For deeper matrices it
binary-searches a sorted list of positions in the corresponding leaf.
Each leaf contains at most $N$ candidates, at most one per position.
Other queries may visit blocks with multiple candidates per position.

### Selection by key

Each method takes $O(H\log M)$ time. For a range of length $L$,
`kth_smallest` and `kth_largest` take a zero-based rank $0 \le k < L$.
`sum_k_smallest` and `sum_k_largest` take a count $0 \le k \le L$.

| Method | Result |
| --- | --- |
| `T kth_smallest(int left, int right, int k) const` | Key at rank $k$ in ascending order. |
| `T kth_largest(int left, int right, int k) const` | Key at rank $k$ in descending order. |
| `Sum sum_k_smallest(int left, int right, int k) const` | Total weight of the first $k$ entries in ascending order. |
| `Sum sum_k_largest(int left, int right, int k) const` | Total weight of the first $k$ entries in descending order. |
| `std::optional<T> prev_value(int left, int right, T upper) const` | Greatest key below `upper`, or `std::nullopt`. |
| `std::optional<T> next_value(int left, int right, T lower) const` | Smallest key at least `lower`, or `std::nullopt`. |

Equal keys use increasing position for ascending order and decreasing
position for descending order. This matters when their weights differ.

### Minimum count to reach a target

These two methods require a **positive target** and **nonnegative weights
throughout the array**. Each takes $O(H\log M)$ time.

| Method | Result |
| --- | --- |
| `std::optional<int> min_count_smallest_sum_at_least(int left, int right, const Sum& target) const` | Shortest prefix whose weight reaches `target` in ascending key order. |
| `std::optional<int> min_count_largest_sum_at_least(int left, int right, const Sum& target) const` | Shortest prefix whose weight reaches `target` in descending key order. |

The result is the prefix length, including any zero-weight entries before
the threshold. Both methods return `std::nullopt` if the total is too small.

## Type requirements

* `T` must be copyable and ordered by `operator<`. Two keys are equivalent
  if neither compares less than the other. The ordering must be a strict weak ordering.
* `Sum{}` must represent zero. `Sum` must support copying, addition and
  subtraction. Threshold searches also require comparison by `operator<`.
  Equality is optional. When available, it lets the structure skip
  assignments that leave both the key and weight unchanged.
* Signed integral sums use unsigned internal arithmetic so that intermediate
  differences and Fenwick updates can cross the signed limits safely.
  Weights and requested results must fit in `Sum`. Threshold searches need
  representable, monotone prefix sums. For other types, choose sufficient
  precision for intermediate operations.
* The key-only constructor and `set(position, key)` require implicit
  conversion from `T` to `Sum`.

## How the matrix works

Sort and deduplicate all `(position, key)` pairs, including the initial
ones. Each position owns a contiguous slice of the resulting sequence.
A query on positions starts at the two slice boundaries. A static wavelet
matrix routes the compressed keys from the highest bit to the lowest.

After each stable partition, candidates with the same processed key prefix
form a contiguous block. Each block has its own Fenwick tree, with separate
count and sum arrays shared across the level. Only the current candidate
of each position contributes one count and its weight. The root needs just
a sum tree over the original positions. Selection descends by count or
weight and uses a Fenwick prefix search inside the final leaf to break ties.

### Why one rank suffices on a shared path

The bit width of the XOR of the old and new compressed keys gives the
number of levels from their first difference to the leaves. Above that
point the two states have the same key prefix. All intervening states
belong to the same position and their keys lie between the endpoints.
A fixed prefix describes an interval of compressed keys, so every state
in this slice follows the same branch. Stable partition moves the entire
slice together and preserves the signed distance between the endpoints.
Repeating this argument at each shared level lets one rank computation
locate both states.

In a shared block, advance the smaller of the two Fenwick update indices
until the paths meet or leave the block. After they meet, the count
changes cancel and only the weight difference remains. If the weight
is unchanged, the update stops there. Below the split the two candidates
use separate blocks and both positions are mapped independently.
