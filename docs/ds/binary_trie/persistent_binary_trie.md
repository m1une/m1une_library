---
title: Persistent Binary Trie
documentation_of: ../../../ds/binary_trie/persistent_binary_trie.hpp
---

## Overview

`m1une::ds::PersistentBinaryTrie` stores versions of an unsigned integer
multiset. Each update returns a new version ID. Any version can serve as the
base for another update. A whole-version XOR shares the same root and changes
only the mask.

Construct from a vector to use version `i` for the prefix `[0, i)`. Passing
`l, r` to a two-version query then selects the subarray `[l, r)`. For a single
mutable multiset, [BinaryTrie](https://m1une.github.io/m1une_library/ds/binary_trie/binary_trie.hpp)
can reuse nodes after erasure.

## Example

<!-- verify-run -->
```cpp
#include "ds/binary_trie/persistent_binary_trie.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<unsigned> a = {7, 2, 5, 2};
    m1une::ds::PersistentBinaryTrie<unsigned, 30> t(a);
    assert(t.min_xor(1, 4, 4) == 1);  // 5 ^ 4
    assert(t.kth(1, 4, 1) == 2);      // sorted values 2, 2, 5

    int v = t.insert(2, 3);          // branch from {7, 2}
    int w = t.xor_all(v, 1);         // {6, 3, 2}
    int u = t.erase_one(w, 2);       // {6, 3}
    assert(t.min(u) == 3 && t.min(w) == 2);
    assert(t.size(2) == 2 && t.count(4, 2) == 2);
}
```

## Requirements and storage

`UInt` defaults to `std::uint32_t` and must be an unsigned integer type other
than `bool`. The width $B$ is `BitWidth` and defaults to
`std::numeric_limits<UInt>::digits`. Choose a width between one and the number
of value bits of `UInt`. Keys and XOR operands must fit in $B$ bits. A count
bound may exceed the largest $B$-bit key if representable in `UInt`.

Each insertion copies $B+1$ nodes. An erasure copies at most that many.
Nodes are shared with older versions and retained for the object's lifetime.
Each node stores three `int` values. With 4-byte `int` and $B=30$, a single
insertion takes 372 bytes of node data, plus one version entry. The number
of versions, the number of nodes, and the size of each version must fit in
`int`. All update times below are amortized. Queries allocate no nodes.

## Construction and updates

Version 0 is empty. Every update appends one version, even when erasing an
absent key. The returned `int` is the new version ID.

| Signature | Behavior | Time |
| --- | --- | --- |
| `PersistentBinaryTrie()` | Create version 0. | $O(1)$ |
| `explicit PersistentBinaryTrie(const std::vector<UInt>& values)` | Create the $N+1$ prefix versions, including the empty prefix. | $O(1+NB)$ |
| `int version_count() const` | Number of versions, including version 0. | $O(1)$ |
| `int size(int id) const` | Count entries including duplicates. | $O(1)$ |
| `bool empty(int id) const` | Check whether the version is empty. | $O(1)$ |
| `int insert(int id, UInt value, int multiplicity = 1)` | Insert a positive number of copies. | $O(B)$ |
| `int erase_one(int id, UInt value)`, `int erase(int id, UInt value)` | Remove one copy if present. | $O(B)$ |
| `int erase_all(int id, UInt value)` | Remove every copy. | $O(B)$ |
| `int xor_all(int id, UInt value)` | XOR every current key with `value`. Future insertions use their supplied keys. | $O(1)$ |

## Queries

Ranks start at zero and include duplicates. Require `0 <= k < size`, and a
nonempty multiset for extrema. XOR selection returns the **XOR result**.
XOR it with `value` again to recover the selected key. Count ranges are
half-open and require `lower <= upper`.

| Signature | Behavior | Time |
| --- | --- | --- |
| `int count(int id, UInt value) const` | Multiplicity of `value`. | $O(B)$ |
| `bool contains(int id, UInt value) const` | Check membership. | $O(B)$ |
| `UInt kth(int id, int k) const` | Select the key of rank `k`. | $O(B)$ |
| `UInt min(int id) const`, `UInt max(int id) const` | Smallest or largest key. | $O(B)$ |
| `UInt kth_xor(int id, int k, UInt value) const` | Select rank `k` among `key ^ value`. | $O(B)$ |
| `UInt min_xor(int id, UInt value) const`, `UInt max_xor(int id, UInt value) const` | Smallest or largest XOR result. | $O(B)$ |
| `int count_less(int id, UInt upper) const` | Count keys below `upper`. | $O(B)$ |
| `int count_xor_less(int id, UInt value, UInt upper) const` | Count XOR results below `upper`. | $O(B)$ |
| `int count_xor_range(int id, UInt value, UInt lower, UInt upper) const` | Count XOR results in `[lower, upper)`. | $O(B)$ |

## Differences between versions

The following overloads subtract the multiplicities in `before` from those
in `after`, accounting for each version's own XOR mask. **Selection requires
a nonnegative difference for every key.** This holds for prefix versions
with `before <= after`. Branching, erasing or applying a global XOR can
break the condition. Count queries work on any two versions and return
signed differences.

| Signature | Behavior | Time |
| --- | --- | --- |
| `UInt kth(int before, int after, int k) const` | Key of rank `k` in the difference. | $O(B)$ |
| `UInt kth_xor(int before, int after, int k, UInt value) const` | XOR result of rank `k`. | $O(B)$ |
| `UInt min_xor(int before, int after, UInt value) const`, `UInt max_xor(int before, int after, UInt value) const` | Smallest or largest XOR result. | $O(B)$ |
| `int count_less(int before, int after, UInt upper) const` | Difference in counts below `upper`. | $O(B)$ |
| `int count_xor_less(int before, int after, UInt value, UInt upper) const` | Difference in counts of XOR results below `upper`. | $O(B)$ |
| `int count_xor_range(int before, int after, UInt value, UInt lower, UInt upper) const` | Difference in counts of XOR results in `[lower, upper)`. | $O(B)$ |

## Node access

`node_id` is `int`. The empty node `null_node` has ID zero, count zero and
two links to itself. A `Node` has fields `node_id child[2]` and `int count`.
Child directions follow the bits of `key ^ xor_mask(id)` from high to low.
Node IDs stay valid across updates. Reacquire references after an update.

| Signature | Behavior | Time |
| --- | --- | --- |
| `node_id root(int id) const` | Root node of a version. | $O(1)$ |
| `UInt xor_mask(int id) const` | Lazy XOR mask of a version. | $O(1)$ |
| `node_id find(int id, UInt value) const` | Leaf for the given key, or `null_node` if absent. | $O(B)$ |
| `const Node& node(node_id i) const` | Inspect a stored node. | $O(1)$ |
| `std::size_t node_count() const` | Total allocated nodes including the empty node. | $O(1)$ |
