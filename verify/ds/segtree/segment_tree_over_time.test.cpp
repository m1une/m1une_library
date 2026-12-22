#define PROBLEM "https://judge.yosupo.jp/problem/point_add_range_sum"

#include "../../../ds/range_query/fenwick_tree.hpp"
#include "../../../ds/segtree/segment_tree_over_time.hpp"
#include "../../../utilities/fast_io.hpp"

#include <algorithm>
#include <cassert>
#include <random>
#include <utility>
#include <vector>

using Event = std::pair<int, long long>;
using Timeline = m1une::ds::SegmentTreeOverTime<Event>;

struct State {
    m1une::ds::FenwickTree<long long> bit;
    std::vector<Event> history;

    explicit State(const std::vector<long long>& a) : bit(a) {}
    int snapshot() const { return int(history.size()); }
    void rollback(int mark) {
        while (snapshot() > mark) {
            auto [p, x] = history.back();
            bit.add(p, -x);
            history.pop_back();
        }
    }
};

void apply_event(State& state, Event e) {
    state.history.push_back(e);
    state.bit.add(e.first, e.second);
}

void check() {
    std::mt19937 rng(42);
    for (int n = 0; n <= 65; ++n) {
        Timeline tree(n);
        std::vector<long long> expected(n, 7);
        for (int i = 0; i < 100; ++i) {
            int l = rng() % (n + 1), r = rng() % (n + 1);
            if (l > r) std::swap(l, r);
            int delta = int(rng() % 100) - 50;
            tree.add(l, r, {0, delta});
            for (int t = l; t < r; ++t) expected[t] += delta;
        }
        assert(tree.size() == n && tree.event_count() == 100);
        State state({7});
        for (int pass = 0; pass < 2; ++pass) {
            int count = 0;
            tree.run(state, apply_event, [&](const State& s, int t) {
                assert(t == count && expected[t] == s.bit.sum(1));
                ++count;
            });
            assert(count == n && state.history.empty() && state.bit.sum(1) == 7);
        }
    }
}

int main() {
    check();
    m1une::utilities::FastInput input;
    m1une::utilities::FastOutput output;
    int n, q;
    if (!input.read(n, q)) return 0;
    std::vector<long long> a(n);
    input.read(a);
    State state(a);
    Timeline tree(q);
    std::vector<std::pair<int, int>> queries(q);
    for (int t = 0; t < q; ++t) {
        int type, l, r;
        input.read(type, l, r);
        if (type == 0) tree.add(t, q, {l, r});
        else queries[t] = {l, r};
    }
    tree.run(state, apply_event, [&](const State& s, int t) {
        auto [l, r] = queries[t];
        if (l < r) output.println(s.bit.sum(l, r));
    });
}
