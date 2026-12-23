#define PROBLEM "https://judge.yosupo.jp/problem/range_linear_add_range_min"

#include "../../../ds/range_query/range_linear_add_range_min.hpp"
#include "../../../utilities/fast_io.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <random>
#include <vector>

using m1une::ds::RangeLinearAddRangeMin;

void check() {
    RangeLinearAddRangeMin<> empty({});
    assert(empty.empty());
    empty.add(0, 0, 1, -1);
    RangeLinearAddRangeMin<> wide({LLONG_MAX, LLONG_MIN, LLONG_MAX, LLONG_MIN}, 4);
    assert(wide.argmin(0, 4) == 1 && wide.argmin(2, 3) == 2);
    wide.add(3, 4, LLONG_MAX, -LLONG_MAX);
    assert(wide.get(3) == LLONG_MAX - 1);
    RangeLinearAddRangeMin<> large({LLONG_MAX, 0, -LLONG_MAX}, 3);
    large.add(0, 3, LLONG_MAX, -LLONG_MAX);
    assert(large.min(0, 3) == 0 && large.argmin(0, 3) == 0);
    large.add(0, 3, LLONG_MAX, -LLONG_MAX);
    assert(large.min(0, 3) == -LLONG_MAX);
    large.set(1, 7);
    assert(large.get(2) == LLONG_MAX);

    std::mt19937 rng(711);
    for (int n = 1; n <= 40; ++n) for (int block : {-1, 1, 5, 17, 50}) {
        std::vector<long long> a(n);
        for (int i = 0; i < n; ++i) a[i] = i * i;
        RangeLinearAddRangeMin tree(a, block);
        for (int t = 0; t < 250; ++t) {
            int l = rng() % n, r = rng() % n;
            if (l > r) std::swap(l, r);
            ++r;
            if (t % 7 == 0) l = 0, r = n;
            int x = int(rng() % 41) - 20, y = int(rng() % 91) - 45;
            if (t % 11 == 0) tree.set(l, a[l] = y);
            else if (t % 2 == 0) {
                tree.add(l, r, x, y);
                for (int i = l; i < r; ++i) a[i] += x * i + y;
            }
            const int best = int(std::min_element(a.begin() + l, a.begin() + r) - a.begin());
            assert(tree.min(l, r) == a[best] && tree.argmin(l, r) == best);
            assert(tree.get(l) == a[l]);
        }
    }
}

int main() {
    check();
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int n, q;
    if (!in.read(n, q)) return 0;
    std::vector<long long> a(n);
    in.read(a);
    RangeLinearAddRangeMin tree(std::move(a));
    while (q--) {
        int t, l, r;
        in >> t >> l >> r;
        if (t == 0) {
            long long x, y;
            in >> x >> y;
            tree.add(l, r, x, y);
        } else out.println(tree.min(l, r));
    }
}
