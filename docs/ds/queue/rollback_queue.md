---
title: Rollback Queue
documentation_of: ../../../ds/queue/rollback_queue.hpp
---

## Overview

`RollbackQueue<T>` is a mutable FIFO queue with registered snapshots and rollback
support. Rollback values are retained only while snapshots are active.

## Methods

Constructors and read-only methods follow ordinary FIFO queue semantics.

| Method | Description | Complexity |
| --- | --- | --- |
| `RollbackQueue()` | Creates an empty container. | $O(1)$ |
| `int size() const`, `bool empty() const` | Reports the current size or emptiness. | $O(1)$ |
| `const T& front() const`, `const T& back() const` | Reads either end of a nonempty container. | $O(1)$ |
| `std::size_t node_count() const` | Counts live elements and elements retained for rollback. | $O(1)$ |
| `void push(T value)`, `void push_back(T value)` | Adds a value at the back. | $O(1)$ amortized |
| `void pop()`, `void pop_front()` | Removes the front. Requires a nonempty queue. | $O(1)$ amortized |
| `void clear()` | Removes all values. | Amortized $O(1)$ with snapshots, $O(N)$ otherwise |
| `int snapshot()` | Registers the current state and returns its token. | Amortized $O(1)$ |
| `int snapshot_count() const` | Returns the number of active snapshots. | $O(1)$ |
| `void reserve_snapshots(int count)` | Reserves snapshot tokens. | $O(H)$ |
| `void rollback(int state)` | Restores a snapshot. | $O(1+R)$ |
| `void clear_history()` | Forgets saved states. | $O(1+F)$ |
| `void release()` | Discards current and saved states. | $O(1+N+F)$ |

$N$ is the current size and $H$ counts snapshots. $R$ counts undone changes
and invalidated snapshots. $F$ counts all history entries, saved elements
and snapshot tokens. Each change records a tag and at most one removed
element. Only `clear()` saves a whole deque, by swapping it into a separate
stack. History and snapshot vectors can grow during updates.

## Snapshot Semantics

Updates made before the first `snapshot()` retain no rollback data. A snapshot token is positive and valid only on the current path. `rollback(state)` restores that registered state, keeps it active, and invalidates newer snapshots. `clear_history()` commits the current state and invalidates every token. No per-update reversal operation is provided.

## Example

<!-- verify-run -->
```cpp
#include "ds/queue/rollback_queue.hpp"
#include <cassert>

int main() {
    m1une::ds::RollbackQueue<int> queue;
    queue.push(1);
    int state = queue.snapshot();
    queue.push(2);
    queue.pop();
    queue.rollback(state);
    assert(queue.front() == 1);
}
```
