#ifndef M1UNE_DS_SEGMENT_TREE_OVER_TIME_HPP
#define M1UNE_DS_SEGMENT_TREE_OVER_TIME_HPP 1

#include <bit>
#include <cassert>
#include <cstddef>
#include <limits>
#include <utility>
#include <vector>

namespace m1une::ds {

namespace internal {

// Read intervals directly from the caller's log, including open edge lifetimes.
// Each node gets a contiguous slice of ids. Events themselves stay in the log.
template <class Interval, class State, class Apply, class Visit>
void traverse_time_intervals(int times, int count, Interval interval,
                             State& state, Apply apply, Visit visit) {
    if (!times) return;
    const std::size_t base = std::bit_ceil(std::size_t(times));
    auto distribute = [&](auto append) {
        for (int id = 0; id < count; ++id) {
            auto [l, r] = interval(id);
            std::size_t left = base + l, right = base + r;
            while (left < right) {
                if (left & 1) append(left++, id);
                if (right & 1) append(--right, id);
                left /= 2;
                right /= 2;
            }
        }
    };
    std::vector<std::size_t> offset(2 * base + 1);
    distribute([&](std::size_t node, int) { ++offset[node + 1]; });
    for (std::size_t i = 1; i <= 2 * base; ++i) offset[i] += offset[i - 1];
    std::vector<int> ids(offset.back());
    // Fill from the start, then shift the end offsets back by one slot.
    distribute([&](std::size_t node, int id) { ids[offset[node]++] = id; });
    for (std::size_t i = 2 * base; i > 0; --i) offset[i] = offset[i - 1];

    auto dfs = [&](auto&& self, std::size_t node, std::size_t left, std::size_t width) -> void {
        if (left >= std::size_t(times)) return;
        auto mark = state.snapshot();
        for (auto i = offset[node]; i < offset[node + 1]; ++i) apply(state, ids[i]);
        if (width == 1) {
            visit(state, int(left));
        } else {
            self(self, 2 * node, left, width / 2);
            self(self, 2 * node + 1, left + width / 2, width / 2);
        }
        state.rollback(mark);
    };
    dfs(dfs, 1, 0, base);
}

}  // namespace internal

template <class Event>
class SegmentTreeOverTime {
    struct Entry {
        int l, r;
        Event event;
    };
    int _times;
    std::vector<Entry> _events;

   public:
    explicit SegmentTreeOverTime(int times) : _times(times) { assert(times >= 0); }

    int size() const { return _times; }
    int event_count() const { return int(_events.size()); }

    void add(int l, int r, Event event) {
        assert(0 <= l && l <= r && r <= _times);
        assert(_events.size() < std::numeric_limits<int>::max());
        _events.push_back({l, r, std::move(event)});
    }

    // The active set is exact, but event order across nodes is unspecified.
    template <class State, class Apply, class Visit>
    void run(State& state, Apply apply, Visit visit) const {
        auto interval = [&](int id) { return std::pair(_events[id].l, _events[id].r); };
        auto apply_id = [&](State& current, int id) { apply(current, _events[id].event); };
        internal::traverse_time_intervals(_times, event_count(), interval, state, apply_id, visit);
    }
};

}  // namespace m1une::ds

#endif  // M1UNE_DS_SEGMENT_TREE_OVER_TIME_HPP
