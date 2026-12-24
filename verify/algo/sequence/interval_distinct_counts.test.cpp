#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/problems/DSL_5_A"

#include "../../../algo/sequence/interval_distinct_counts.hpp"
#include "../../../utilities/fast_io.hpp"

#include <algorithm>
#include <cassert>
#include <random>
#include <set>
#include <utility>
#include <vector>

using namespace m1une::algo;

void check_colors() {
    std::mt19937 rng(167);
    for (int trial = 0; trial < 500; ++trial) {
        int n = rng() % 40, q = rng() % 70;
        std::vector<ColoredInterval<long long>> intervals;
        std::vector<std::set<long long>> colors(n);
        while (q--) {
            int l = rng() % (n + 1), r = rng() % (n + 1);
            if (l > r) std::swap(l, r);
            long long c = (int(rng() % 7) - 3) * (1LL << 40);
            intervals.push_back({l, r, c});
            for (int x = l; x < r; ++x) colors[x].insert(c);
        }
        const auto counts = interval_distinct_counts(n, intervals);
        assert(int(counts.size()) == n);
        for (int x = 0; x < n; ++x) assert(counts[x] == int(colors[x].size()));
    }
}

int main() {
    check_colors();
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int q, n;
    in >> q >> n;
    std::vector<ColoredInterval<>> intervals(q);
    for (int i = 0; i < q; ++i) {
        in >> intervals[i].l >> intervals[i].r;
        intervals[i].color = i;
    }
    auto counts = interval_distinct_counts(n, std::move(intervals));
    out.println(*std::max_element(counts.begin(), counts.end()));
}
