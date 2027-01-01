---
title: Trie
documentation_of: ../../string/trie.hpp
---

## Overview

`m1une::string::Trie` is a multiset of strings represented by a prefix tree.
It supports duplicate insertion, deletion, exact lookup, counting strings with
a given prefix, and enumerating stored strings that are prefixes of a query.

Nodes are stored in one contiguous vector. The alphabet must be a contiguous
range of character codes, making transitions constant-time without maps or
per-edge allocations.

For byte strings, use `AlphabetSize = 256` and `FirstCharacter = 0`.
When `FirstCharacter >= 0`, plain `char` symbols are converted to unsigned
bytes. Explicitly signed integer symbols keep their numeric values.

## Template Parameters

* `AlphabetSize`: Number of symbols in the alphabet. Defaults to `26`.
* `FirstCharacter`: Character code corresponding to transition `0`. Defaults
  to `'a'`.
* `ReuseNodes` (default `true`) controls whether erased paths can be reused.

The default `Trie<>` accepts lowercase English letters. For decimal digits,
use `Trie<10, '0'>`.

Methods are generic over iterable sequences whose symbols can be converted to
integers, including `std::string`, `std::string_view`, and character vectors.
Every symbol must lie in the configured alphabet.

You can pass string literals directly. For a `char` array, only a final
null terminator is excluded. Use `std::string_view(data, length)` to specify
the exact length.

## Methods

Let $L$ be the sequence length.

| Method | Description | Complexity |
| --- | --- | --- |
| `int size()` | Returns the number of stored strings including duplicates. | $O(1)$ |
| `int distinct_size()` | Returns the number of distinct stored strings. | $O(1)$ |
| `bool empty()` | Returns whether no strings are stored. | $O(1)$ |
| `node_id root()` | Returns the root node handle. | $O(1)$ |
| `node_id find(sequence)` | Returns the node reached by an active path, or `null_node` if it is absent. | $O(L)$ |
| `const Node& node(node_id id)` | Returns a read-only view of a node. | $O(1)$ |
| `size_t node_count()` | Counts allocated slots, including the root and reusable slots. | $O(1)$ |
| `void reserve(size_t n)` | Reserves storage for approximately `n` nodes. | $O(K)$ |
| `void clear()` | Removes all strings. | $O(K)$ |
| `node_id insert(sequence, int multiplicity = 1)` | Inserts copies of `sequence` and returns its endpoint node handle. | $O(L)$ |
| `int count(sequence)` | Returns the sequence multiplicity. | $O(L)$ |
| `bool contains(sequence)` | Returns whether the sequence is stored. | $O(L)$ |
| `int prefix_count(prefix)` | Counts stored strings beginning with `prefix`, including duplicates. | $O(L)$ |
| `bool starts_with(prefix)` | Returns whether any stored string begins with `prefix`. | $O(L)$ |
| `bool erase_one(sequence)`, `bool erase(sequence)` | Erases one copy and reports success. | $O(L)$ |
| `int erase_all(sequence)` | Erases all copies and returns the number erased. | $O(L)$ |
| `void for_each_prefix(sequence, callback)` | Calls `callback(length, multiplicity)` for each stored string that is a prefix of `sequence`. | $O(L)$ |
| `int longest_prefix(sequence)` | Returns the longest stored prefix length, or `-1` if none exists. | $O(L)$ |

Here $K$ is the allocated node count. Each `Node` exposes `child`,
`subtree_count`, and `terminal_count`.

**Memory per node.** With 32-bit `int`, `child` takes 104 bytes for
26 letters or 1 KiB for 256 byte values, even at a leaf. For a large
alphabet with few outgoing edges per node, consider
[`MapTrie`](https://m1une.github.io/m1une_library/string/map_trie.hpp).

## Node IDs and erasure

`node_id` is an integer handle. `null_node` denotes a missing path.
By default, deleting the last string with a given prefix invalidates the
ID for that prefix. The next insertion can reuse the slot. IDs for prefixes
still in use remain valid. For example, if `"ab"` and `"ac"` are stored,
erasing `"ab"` preserves the ID of `"a"`.

Use `Trie<26, 'a', false>` to keep IDs and paths across erasures and
reinsertions. In both modes, `clear()` resets the slot count to one and
invalidates all IDs except the root. Insertion, `reserve()` and `clear()`
can invalidate references returned by `node()`.

The empty string is supported. When stored, it is reported by
`for_each_prefix` with length `0`, and `prefix_count("")` equals `size()`.

## Example

```cpp
#include "string/trie.hpp"

#include <iostream>
#include <string>

int main() {
    m1une::string::Trie<> trie;
    trie.insert(std::string("app"));
    trie.insert(std::string("apple"));
    trie.insert(std::string("app"));

    std::cout << trie.count(std::string("app")) << "\n";       // 2
    std::cout << trie.prefix_count(std::string("app")) << "\n"; // 3
    std::cout << trie.longest_prefix(std::string("apples")) << "\n"; // 5
}
```
