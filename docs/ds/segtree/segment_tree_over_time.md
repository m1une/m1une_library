---
title: Segment Tree over Time
documentation_of: ../../../ds/segtree/segment_tree_over_time.hpp
---

## Overview

`m1une::ds::SegmentTreeOverTime<Event>` applies each recorded event for its
half-open lifetime `[l, r)`. A depth-first traversal visits every time in
increasing order. Rollback removes changes when the traversal exits a node.
Use this for offline deletions when the active set determines each answer.

## Requirements and behavior

There are $T$ times numbered `0` through `T - 1`. Recording an event does
not advance time. Ranges satisfy `0 <= l <= r <= T`. Empty intervals are
recorded and never applied. Each event is stored once and referenced by ID.
`Event` must be movable. The event count must fit in `int`.

Provide a state with `snapshot()` and `rollback(mark)`. The traversal calls
`apply(state, const_event)` for each active event on the path to a leaf,
then `visit(state, time)` at the leaf. Event order can differ from insertion
order. For example, component membership is independent of the order of
unions, but a DSU representative may change. Store answers outside the
rollback state. The traversal restores the initial state through its rollback
operations and leaves the event log available for another run.

## Methods

Let $M$ be the number of recorded events. Costs assume constant-time
moves and callbacks, including amortized rollback per applied event. For
other states add the actual costs of $O(M\log T)$ applications and $O(T)$
snapshots, rollbacks and visits. Auxiliary space is $O(T+M\log T)$ plus state history.

| Method | Description | Complexity |
| --- | --- | --- |
| `explicit SegmentTreeOverTime(int times)` | Creates a timeline of nonnegative length. | $O(1)$ |
| `int size() const` | Returns the number of times. | $O(1)$ |
| `int event_count() const` | Returns the number of recorded intervals. | $O(1)$ |
| `void add(int l, int r, Event event)` | Records one event. | Amortized $O(1)$ |
| `template <class State, class Apply, class Visit> void run(State& state, Apply apply, Visit visit) const` | Visits every time once, even with no active events. | $O(T+M\log T)$ |

## Example

<!-- verify-run -->
```cpp
#include "ds/dsu/rollback_dsu.hpp"
#include "ds/segtree/segment_tree_over_time.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    using Edge = std::pair<int, int>;
    m1une::ds::SegmentTreeOverTime<Edge> log(3);
    log.add(0, 2, {0, 1});
    log.add(1, 3, {1, 2});
    m1une::ds::RollbackDsu dsu(3);
    std::vector<bool> connected(3);
    log.run(dsu, [](auto& d, const Edge& e) { d.merge(e.first, e.second); },
            [&](const auto& d, int t) { connected[t] = d.same(0, 2); });
    assert(!connected[0] && connected[1] && !connected[2]);
    assert(!dsu.same(0, 1));
}
```
