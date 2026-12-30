---
title: Binary Trie
documentation_of: ../../../ds/binary_trie/binary_trie.hpp
---

## Overview

`BinaryTrie` is a multiset of unsigned integers represented by their binary
digits. It supports insertion, deletion, order statistics, and minimum or
maximum xor queries in time proportional to the configured bit width.

Each leaf records the multiplicity of its value. `xor_all(value)` lazily applies xor to
every value already in the trie.

Use [PersistentBinaryTrie](https://m1une.github.io/m1une_library/ds/binary_trie/persistent_binary_trie.hpp)
to branch from a past multiset or query XOR results on array intervals.

## Template Parameters

* `UInt`: An unsigned integer type. Defaults to `std::uint32_t`.
* `BitWidth`: The number of low bits used by the trie. Defaults to all bits of
  `UInt`. Every inserted value and xor operand must fit in these bits.
* `ReuseNodes` defaults to `true`. Empty nodes are reused on later insertions.
  Use `BinaryTrie<std::uint32_t, 20, false>` to keep node IDs valid after erasure.

An exclusive `upper` bound may be larger than the largest representable
`BitWidth`-bit value when that bound fits in `UInt`. For example, with
`BitWidth == 30`, passing `1U << 30` includes every possible value.

## Methods

Let $B$ be `BitWidth` and $K$ be `node_count()`. Insertion costs are amortized.

| Method | Description | Complexity |
| --- | --- | --- |
| `BinaryTrie()` | Constructs an empty trie. | $O(1)$ |
| `BinaryTrie(std::initializer_list<UInt> init)` | Constructs a trie containing `init`. | $O(NB)$ |
| `BinaryTrie(Iterator first, Iterator last)` | Constructs a trie from a range. | $O(NB)$ |
| `int size() const` | Returns the number of values, including duplicates. | $O(1)$ |
| `bool empty() const` | Returns whether the trie is empty. | $O(1)$ |
| `node_id root() const` | Returns the root node handle. | $O(1)$ |
| `node_id find(UInt value) const` | Returns the leaf handle for `value`, or `null_node` if absent. | $O(B)$ |
| `const Node& node(node_id id) const` | Returns a read-only view of a node. | $O(1)$ |
| `std::size_t node_count() const` | Counts allocated slots, including the root and any free slots. | $O(1)$ |
| `void reserve(std::size_t node_capacity)` | Reserves space for at least `node_capacity` nodes. | $O(K)$ |
| `UInt xor_mask() const` | Returns the current lazy xor mask. | $O(1)$ |
| `void clear()` | Removes every value and resets the lazy xor. | $O(1)$ |
| `node_id insert(UInt value, int multiplicity = 1)` | Inserts copies of `value` and returns its leaf handle. | $O(B)$ |
| `bool erase_one(UInt value)`, `bool erase(UInt value)` | Removes one copy and returns whether one existed. | $O(B)$ |
| `int erase_all(UInt value)` | Removes every copy and returns the number removed. | $O(B)$ |
| `int count(UInt value) const` | Returns the multiplicity of `value`. | $O(B)$ |
| `bool contains(UInt value) const` | Returns whether `value` exists. | $O(B)$ |
| `void xor_all(UInt value)` | Applies xor with `value` to every stored value. | $O(1)$ |
| `UInt kth(int k) const` | Returns the zero-based `k`-th smallest stored value. | $O(B)$ |
| `UInt min() const`, `UInt max() const` | Returns the smallest or largest value. Requires a nonempty trie. | $O(B)$ |
| `UInt kth_xor(int k, UInt value) const` | Returns the zero-based `k`-th smallest result among `stored_value ^ value`. | $O(B)$ |
| `UInt min_xor(UInt value) const`, `UInt max_xor(UInt value) const` | Returns the minimum or maximum result among `stored_value ^ value`. Requires a nonempty trie. | $O(B)$ |
| `int order_of_key(UInt value) const`, `int count_less(UInt value) const` | Returns the number of stored values strictly less than `value`. | $O(B)$ |
| `int count_less_equal(UInt value) const` | Returns the number of stored values less than or equal to `value`. | $O(B)$ |
| `int count_greater(UInt value) const` | Returns the number of stored values strictly greater than `value`. | $O(B)$ |
| `int count_greater_equal(UInt value) const` | Returns the number of stored values greater than or equal to `value`. | $O(B)$ |
| `int count_xor_less(UInt value, UInt upper) const` | Counts stored values for which `(stored_value ^ value) < upper`. | $O(B)$ |
| `int count_xor_less_equal(UInt value, UInt upper) const` | Counts stored values for which `(stored_value ^ value) <= upper`. | $O(B)$ |
| `int count_xor_greater(UInt value, UInt lower) const` | Counts stored values for which `(stored_value ^ value) > lower`. | $O(B)$ |
| `int count_xor_greater_equal(UInt value, UInt lower) const` | Counts stored values for which `(stored_value ^ value) >= lower`. | $O(B)$ |
| `int count_xor_range(UInt value, UInt lower, UInt upper) const` | Counts stored values for which `lower <= (stored_value ^ value) < upper`. | $O(B)$ |
| `std::vector<UInt> to_vector() const` | Returns all values in sorted order, including duplicates. | $O(NB)$ |

`count_less_xor(value, upper)` is a compatibility alias for
`count_xor_less(value, upper)`.

### Node IDs and memory

`node_id` is an integer handle. `find` returns `null_node` for an absent key.
A `Node` exposes `child[2]` and `count`. Child links follow the physical bits.
`xor_all` preserves IDs and `find` accounts for the current xor mask.

| `ReuseNodes` | What happens on erasure |
| --- | --- |
| `true` (default) | IDs of nodes whose count drops to zero expire immediately and may be assigned to other paths. The root and all nonempty nodes keep their IDs. |
| `false` | IDs remain valid even when the count reaches zero. Use this mode for persistent per-node metadata. |

With reuse enabled, $K$ tracks the peak number of live nodes since the last
`clear()`. Erasing frees slots for later insertions without shrinking the vector.
In both modes `clear()` resets $K$ to one and invalidates all IDs except the root.
References returned by `node()` can also expire on `insert` or `reserve`.

## Example

<!-- verify-run -->
```cpp
#include "ds/binary_trie/binary_trie.hpp"

#include <cassert>
#include <cstdint>

int main() {
    m1une::ds::BinaryTrie<std::uint32_t, 20> trie;
    trie.insert(2);
    trie.insert(7);
    trie.insert(7);

    assert(trie.min_xor(5) == 2);  // min(2 ^ 5, 7 ^ 5)
    assert(trie.kth(1) == 7);

    trie.xor_all(3);
    assert(trie.min() == 1);
    assert(trie.count(4) == 2);
}
```
