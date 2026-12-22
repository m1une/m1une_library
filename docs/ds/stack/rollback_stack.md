---
title: Rollback Stack
documentation_of: ../../../ds/stack/rollback_stack.hpp
---

## Overview

`RollbackStack<T>` is a mutable LIFO stack. After the first snapshot, it
records changes so that a rollback can undo them in reverse order. A saved
`clear()` moves the current vector into the history.

## Methods

Let $N$ be the live size, $H$ the number of snapshots, $E$ the number of
recorded updates, and $S$ the number of saved elements outside the live stack.
Bounds assume constant-time element operations. Vector growth is amortized.

| Method | Description | Complexity |
| --- | --- | --- |
| `RollbackStack()` | Constructs an empty stack. | $O(1)$ |
| `int size() const` | Counts live elements. | $O(1)$ |
| `bool empty() const` | Tests whether the stack is empty. | $O(1)$ |
| `std::size_t node_count() const` | Counts live and saved elements, $N+S$. | $O(1)$ |
| `typename std::vector<T>::const_reference top() const` | Reads the top of a nonempty stack. Returns `const T&` for ordinary types. | $O(1)$ |
| `void push(T value)` | Pushes `value`. | Amortized $O(1)$ |
| `template<class... Args> void emplace(Args&&... args)` | Constructs and pushes a value. | Amortized $O(1)$ |
| `void pop()` | Removes the top of a nonempty stack. | Amortized $O(1)$ |
| `void clear()` | Removes all live values. | $O(N)$ without snapshots, amortized $O(1)$ otherwise |
| `int snapshot()` | Registers the current state and returns a positive token. | Amortized $O(1)$ |
| `int snapshot_count() const` | Counts active snapshots. | $O(1)$ |
| `void reserve_snapshots(int count)` | Reserves space for tokens. | $O(H)$ worst case |
| `void rollback(int state)` | Restores a snapshot, undoing $U$ updates and dropping $D$ later tokens. | $O(1+U+D)$ |
| `void clear_history()` | Forgets saved states without changing the stack. | $O(1+H+E+S)$ |
| `void release()` | Clears the stack and its history. | $O(1+N+H+E+S)$ |

## Snapshot Semantics

Updates before the first `snapshot()` retain no rollback data. Each token
is valid only on the current history path. `rollback(state)` keeps the target
active and invalidates newer snapshots. `clear_history()` commits the current
state and invalidates every token.

## Example

<!-- verify-run -->
```cpp
#include "ds/stack/rollback_stack.hpp"
#include <cassert>

int main() {
    m1une::ds::RollbackStack<int> stack;
    stack.push(1);
    int state = stack.snapshot();
    stack.push(2);
    stack.rollback(state);
    assert(stack.top() == 1);
}
```
