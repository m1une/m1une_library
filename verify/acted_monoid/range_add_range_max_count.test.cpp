#define PROBLEM "https://judge.yosupo.jp/problem/area_of_union_of_rectangles"

#include <algorithm>
#include <cassert>
#include <vector>

#include "../../acted_monoid/range_add_range_max_count.hpp"
#include "../../ds/segtree/lazy_segtree.hpp"
#include "../../utilities/fast_io.hpp"

using AM = m1une::acted_monoid::RangeAddRangeMaxCount<int>;

struct Event {
    int x, lo, hi, delta;
};

int main() {
    m1une::utilities::FastInput input;
    m1une::utilities::FastOutput output;
    int n;
    input.read(n);
    std::vector<Event> events;
    std::vector<int> ys;
    events.reserve(2 * n);
    ys.reserve(2 * n);
    for (int i = 0; i < n; ++i) {
        int l, d, r, u;
        input.read(l, d, r, u);
        events.push_back({l, d, u, -1});
        events.push_back({r, d, u, 1});
        ys.push_back(d);
        ys.push_back(u);
    }
    std::sort(events.begin(), events.end(), [](auto a, auto b) { return a.x < b.x; });
    std::sort(ys.begin(), ys.end());
    ys.erase(std::unique(ys.begin(), ys.end()), ys.end());

    // Store negative coverage. The weight of a zero maximum is the uncovered length.
    std::vector<AM::value_type> leaves(ys.size() - 1);
    for (int i = 0; i < int(leaves.size()); ++i) leaves[i] = AM::make(0, ys[i + 1] - ys[i]);
    m1une::ds::LazySegtree<AM> seg(leaves);
    long long area = 0;
    int prev = events.front().x;
    for (auto [x, lo, hi, delta] : events) {
        auto [maximum, width] = seg.all_prod();
        assert(maximum <= 0);
        long long covered = ys.back() - ys.front() - (maximum == 0 ? width : 0);
        area += covered * (x - prev);
        int l = std::lower_bound(ys.begin(), ys.end(), lo) - ys.begin();
        int r = std::lower_bound(ys.begin(), ys.end(), hi) - ys.begin();
        seg.apply(l, r, delta);
        prev = x;
    }
    output.println(area);
}
