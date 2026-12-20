---
title: Range Order Statistics and Sums with Point Updates (Pre-registered Keys)
documentation_of: ../../../ds/range_query/offline_point_update_range_order_statistics_sum.hpp
---

## What needs to be known in advance?

Maintain a fixed-length array of **keys** and **weights**. In any subarray,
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
#include "ds/range_query/offline_point_update_range_order_statistics_sum.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    using Tree =
        m1une::ds::OfflinePointUpdateRangeOrderStatisticsSum<int>;
    std::vector<int> values = {4, 1, 7};
    std::vector<std::pair<int, int>> candidates;
    candidates.emplace_back(2, 5);
    candidates.emplace_back(2, 9);
    Tree tree(values, candidates);

    int median = tree.kth_smallest(0, 3, 1);  // 4
    tree.set(2, median < 5 ? 5 : 9);         // [4, 1, 5]
    assert(tree.sum_k_largest(0, 3, 2) == 9);

    tree.set_weight(2, 100);  // key 5 now has weight 100
    assert(tree.sum_k_largest(0, 3, 2) == 104);
    assert(tree.min_count_largest_sum_at_least(0, 3, 101) == 2);
}
```

Here `set(2, 7)` would restore the initial value. `set(0, 5)` is invalid
because the example registered $5$ only at position $2$. If new keys arrive
without warning or you need insertions and erasures, consider
[Dynamic Wavelet Matrix with Sums](https://m1une.github.io/m1une_library/ds/wavelet_matrix/dynamic_wavelet_matrix_sum.hpp)
for integral keys.

## Construction

```cpp
template <class T, class Sum = std::conditional_t<
    std::is_integral_v<T> && (sizeof(T) <= 4), long long, T>>
class OfflinePointUpdateRangeOrderStatisticsSum;
```

| Constructor | Initial weights |
| --- | --- |
| `OfflinePointUpdateRangeOrderStatisticsSum(const std::vector<T>& initial_values, const std::vector<std::pair<int, T>>& update_candidates)` | Each key converted to `Sum`. |
| `template <class Weight = Sum> OfflinePointUpdateRangeOrderStatisticsSum(const std::vector<T>& initial_keys, const std::vector<Weight>& initial_weights, const std::vector<std::pair<int, T>>& update_candidates)` | One weight per key, in the same order. |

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
| $H$ | Nodes on a root-to-leaf path, $1 + \lceil \log_2 \max(1,V) \rceil$. |

In the example, $N = 3$, $C = 2$, $M = 5$, $V = 5$ and $H = 4$.

Both constructors take $O((N+C)\log(N+C) + MH\log N)$ time and
$O(N+C+MH)$ memory. The first time term covers sorting and deduplication.
The second builds a path for each distinct pair. Logarithmic factors in
complexity bounds are at least one.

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

All updates take $O(H\log N)$ time and change the array in place.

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
| `int range_freq(int left, int right, T upper) const` | Count of keys below `upper`. | $O(H\log N)$ |
| `int range_freq(int left, int right, T lower, T upper) const` | Count of keys in `[lower, upper)`. | $O(H\log N)$ |
| `Sum range_sum(int left, int right) const` | Total weight. | $O(\log N)$ |
| `Sum range_sum(int left, int right, T upper) const` | Weight of keys below `upper`. | $O(H\log N)$ |
| `Sum range_sum(int left, int right, T lower, T upper) const` | Weight of keys in `[lower, upper)`. | $O(H\log N)$ |

`rank` first looks up the key among $V$ registered keys, then counts
positions in its leaf. Even a single position can have many candidate keys.

### Selection by key

Each method takes $O(H\log N)$ time. For a range of length $L$,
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
throughout the array**. Each takes $O(H\log N)$ time.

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
  Choose a type wide enough for intermediate sums. Overflow is unchecked.
* The key-only constructor and `set(position, key)` require implicit
  conversion from `T` to `Sum`.

## How registration speeds up updates

A segment tree over the compressed keys stores a Fenwick tree of counts and
weights at each node. Each Fenwick tree covers only the positions that can
reach that node. Registration precomputes the local index at every node on
each candidate's path. This takes $MH$ local indices. The compressed key
determines the leaf, so the tree can recover ancestor IDs during an update.

An update finds the candidate once, removes the old contribution and adds
the new one using those indices. Updates and queries allocate no memory.
Threshold searches descend the key tree once, then use a Fenwick prefix
search to break ties at the final leaf.
