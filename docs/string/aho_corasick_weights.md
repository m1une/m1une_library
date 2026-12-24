---
title: Dynamic pattern weights for Aho-Corasick
documentation_of: ../../string/aho_corasick_weights.hpp
---

## Overview

Turn individual dictionary entries on or off or give them arbitrary weights. After [AhoCorasick](https://m1une.github.io/m1une_library/string/aho_corasick.hpp) construction, maintain an independent `AhoCorasickWeights<T = long long>` for the same pattern IDs and state numbering. Advance any number of streams with `ac.transition`. Updates affect subsequent queries immediately, even if the matched text began before the update.

All $P$ pattern weights start at zero. Duplicate entries are independent. An empty pattern matches at every state, including the root. A Fenwick tree on the failure tree uses $O(K+P)$ extra space for $K$ states. Weights support additive group operations with `T{}` as zero. Reported sums must fit `T`.

## Methods

| Signature | Behavior | Time |
| --- | --- | --- |
| `explicit AhoCorasickWeights(const AhoCorasick<A, F>& ac)` | Index a built dictionary. | $O(K+P)$ |
| `T get(int id) const` | Read the weight for an insertion ID. | $O(1)$ |
| `void set(int id, T value)` | Replace a weight. Use zero to disable the entry. | $O(\log(K+1))$ |
| `T sum(int state) const` | Sum the weights of all patterns ending at this state. | $O(\log(K+1))$ |

## Example

<!-- verify-run -->
```cpp
#include "string/aho_corasick_weights.hpp"
#include <cassert>
int main() {
    using namespace m1une::string;
    AhoCorasick<> ac;
    int a = ac.insert("a"), ba = ac.insert("ba");
    ac.build();
    AhoCorasickWeights<> active(ac);
    active.set(a, 1);
    active.set(ba, 4);
    int s = ac.transition(ac.root(), 'b');
    s = ac.transition(s, 'a');
    assert(active.sum(s) == 5);
    active.set(ba, 0);
    assert(active.sum(s) == 1);
}
```
