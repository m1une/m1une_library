---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/ds/rollback_counterparts.test.cpp
    title: verify/ds/rollback_counterparts.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"ds/stack/rollback_stack.hpp\"\n\n\n\n#include <cassert>\n\
    #include <optional>\n#include <utility>\n#include <vector>\n\nnamespace m1une\
    \ {\nnamespace ds {\n\ntemplate <class T>\nstruct RollbackStack {\n   private:\n\
    \    enum class Kind { push, pop, clear };\n    struct Entry {\n        Kind kind;\n\
    \        std::optional<T> value;\n        std::vector<T> values;\n    };\n\n \
    \   std::vector<T> _values;\n    std::vector<Entry> _history;\n    std::vector<std::size_t>\
    \ _checkpoints;\n    std::size_t _stored_values = 0;\n\n   public:\n    RollbackStack()\
    \ = default;\n\n    int size() const { return int(_values.size()); }\n    bool\
    \ empty() const { return _values.empty(); }\n    std::size_t node_count() const\
    \ { return _stored_values; }\n\n    typename std::vector<T>::const_reference top()\
    \ const {\n        assert(!empty());\n        return _values.back();\n    }\n\n\
    \    void push(T value) {\n        if (!_checkpoints.empty()) _history.push_back(Entry{Kind::push,\
    \ std::nullopt, {}});\n        _values.push_back(std::move(value));\n        ++_stored_values;\n\
    \    }\n\n    template <class... Args>\n    void emplace(Args&&... args) {\n \
    \       if (!_checkpoints.empty()) _history.push_back(Entry{Kind::push, std::nullopt,\
    \ {}});\n        _values.emplace_back(std::forward<Args>(args)...);\n        ++_stored_values;\n\
    \    }\n\n    void pop() {\n        assert(!empty());\n        if (_checkpoints.empty())\
    \ {\n            _values.pop_back();\n            --_stored_values;\n        }\
    \ else {\n            Entry entry{Kind::pop, std::nullopt, {}};\n            entry.value.emplace(std::move(_values.back()));\n\
    \            _values.pop_back();\n            _history.push_back(std::move(entry));\n\
    \        }\n    }\n\n    void clear() {\n        if (_checkpoints.empty()) {\n\
    \            _stored_values -= _values.size();\n            _values.clear();\n\
    \        } else {\n            Entry entry{Kind::clear, std::nullopt, {}};\n \
    \           entry.values = std::move(_values);\n            _values.clear();\n\
    \            _history.push_back(std::move(entry));\n        }\n    }\n\n    int\
    \ snapshot() {\n        _checkpoints.push_back(_history.size());\n        return\
    \ int(_checkpoints.size());\n    }\n    int snapshot_count() const { return int(_checkpoints.size());\
    \ }\n\n    void reserve_snapshots(int count) {\n        assert(0 <= count);\n\
    \        _checkpoints.reserve(count);\n    }\n\n   private:\n    void restore_one()\
    \ {\n        Entry entry = std::move(_history.back());\n        _history.pop_back();\n\
    \        if (entry.kind == Kind::push) {\n            _values.pop_back();\n  \
    \          --_stored_values;\n        } else if (entry.kind == Kind::pop) {\n\
    \            _values.push_back(std::move(*entry.value));\n        } else {\n \
    \           _values = std::move(entry.values);\n        }\n    }\n\n   public:\n\
    \    void rollback(int state) {\n        assert(1 <= state && state <= snapshot_count());\n\
    \        while (_history.size() > _checkpoints[state - 1]) restore_one();\n  \
    \      _checkpoints.resize(state);\n    }\n\n    void clear_history() {\n    \
    \    for (const Entry& entry : _history) {\n            if (entry.value) --_stored_values;\n\
    \            _stored_values -= entry.values.size();\n        }\n        _history.clear();\n\
    \        _checkpoints.clear();\n    }\n\n    void release() {\n        _values.clear();\n\
    \        _history.clear();\n        _checkpoints.clear();\n        _stored_values\
    \ = 0;\n    }\n};\n\n}  // namespace ds\n}  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_DS_STACK_ROLLBACK_STACK_HPP\n#define M1UNE_DS_STACK_ROLLBACK_STACK_HPP\
    \ 1\n\n#include <cassert>\n#include <optional>\n#include <utility>\n#include <vector>\n\
    \nnamespace m1une {\nnamespace ds {\n\ntemplate <class T>\nstruct RollbackStack\
    \ {\n   private:\n    enum class Kind { push, pop, clear };\n    struct Entry\
    \ {\n        Kind kind;\n        std::optional<T> value;\n        std::vector<T>\
    \ values;\n    };\n\n    std::vector<T> _values;\n    std::vector<Entry> _history;\n\
    \    std::vector<std::size_t> _checkpoints;\n    std::size_t _stored_values =\
    \ 0;\n\n   public:\n    RollbackStack() = default;\n\n    int size() const { return\
    \ int(_values.size()); }\n    bool empty() const { return _values.empty(); }\n\
    \    std::size_t node_count() const { return _stored_values; }\n\n    typename\
    \ std::vector<T>::const_reference top() const {\n        assert(!empty());\n \
    \       return _values.back();\n    }\n\n    void push(T value) {\n        if\
    \ (!_checkpoints.empty()) _history.push_back(Entry{Kind::push, std::nullopt, {}});\n\
    \        _values.push_back(std::move(value));\n        ++_stored_values;\n   \
    \ }\n\n    template <class... Args>\n    void emplace(Args&&... args) {\n    \
    \    if (!_checkpoints.empty()) _history.push_back(Entry{Kind::push, std::nullopt,\
    \ {}});\n        _values.emplace_back(std::forward<Args>(args)...);\n        ++_stored_values;\n\
    \    }\n\n    void pop() {\n        assert(!empty());\n        if (_checkpoints.empty())\
    \ {\n            _values.pop_back();\n            --_stored_values;\n        }\
    \ else {\n            Entry entry{Kind::pop, std::nullopt, {}};\n            entry.value.emplace(std::move(_values.back()));\n\
    \            _values.pop_back();\n            _history.push_back(std::move(entry));\n\
    \        }\n    }\n\n    void clear() {\n        if (_checkpoints.empty()) {\n\
    \            _stored_values -= _values.size();\n            _values.clear();\n\
    \        } else {\n            Entry entry{Kind::clear, std::nullopt, {}};\n \
    \           entry.values = std::move(_values);\n            _values.clear();\n\
    \            _history.push_back(std::move(entry));\n        }\n    }\n\n    int\
    \ snapshot() {\n        _checkpoints.push_back(_history.size());\n        return\
    \ int(_checkpoints.size());\n    }\n    int snapshot_count() const { return int(_checkpoints.size());\
    \ }\n\n    void reserve_snapshots(int count) {\n        assert(0 <= count);\n\
    \        _checkpoints.reserve(count);\n    }\n\n   private:\n    void restore_one()\
    \ {\n        Entry entry = std::move(_history.back());\n        _history.pop_back();\n\
    \        if (entry.kind == Kind::push) {\n            _values.pop_back();\n  \
    \          --_stored_values;\n        } else if (entry.kind == Kind::pop) {\n\
    \            _values.push_back(std::move(*entry.value));\n        } else {\n \
    \           _values = std::move(entry.values);\n        }\n    }\n\n   public:\n\
    \    void rollback(int state) {\n        assert(1 <= state && state <= snapshot_count());\n\
    \        while (_history.size() > _checkpoints[state - 1]) restore_one();\n  \
    \      _checkpoints.resize(state);\n    }\n\n    void clear_history() {\n    \
    \    for (const Entry& entry : _history) {\n            if (entry.value) --_stored_values;\n\
    \            _stored_values -= entry.values.size();\n        }\n        _history.clear();\n\
    \        _checkpoints.clear();\n    }\n\n    void release() {\n        _values.clear();\n\
    \        _history.clear();\n        _checkpoints.clear();\n        _stored_values\
    \ = 0;\n    }\n};\n\n}  // namespace ds\n}  // namespace m1une\n\n#endif  // M1UNE_DS_STACK_ROLLBACK_STACK_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: ds/stack/rollback_stack.hpp
  requiredBy: []
  timestamp: '2026-12-22 21:39:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/rollback_counterparts.test.cpp
documentation_of: ds/stack/rollback_stack.hpp
layout: document
title: Rollback Stack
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
