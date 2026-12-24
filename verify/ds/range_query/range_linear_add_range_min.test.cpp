#define PROBLEM "https://judge.yosupo.jp/problem/range_linear_add_range_min"

#include "../../../ds/range_query/range_linear_add_range_min.hpp"
#include "../../../utilities/fast_io.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <random>
#include <vector>

using m1une::ds::RangeLinearAddRangeMin;

template <class T>
void check_ranges(const RangeLinearAddRangeMin<T>& tree, const std::vector<T>& a) {
    assert(tree.size() == int(a.size()));
    for (int l = 0; l < tree.size(); ++l) {
        assert(tree.get(l) == a[l]);
        int best = l;
        for (int r = l + 1; r <= tree.size(); ++r) {
            if (a[r - 1] < a[best]) best = r - 1;
            assert(tree.argmin(l, r) == best && tree.min(l, r) == a[best]);
        }
    }
}

void check() {
    RangeLinearAddRangeMin<> empty({});
    assert(empty.empty());
    empty.add(0, 0, 1, -1);
    RangeLinearAddRangeMin<> wide({LLONG_MAX, LLONG_MIN, LLONG_MAX, LLONG_MIN});
    assert(wide.argmin(0, 4) == 1 && wide.argmin(2, 3) == 2);
    wide.add(3, 4, LLONG_MAX, -LLONG_MAX);
    assert(wide.get(3) == LLONG_MAX - 1);
    wide.set(1, LLONG_MAX);
    wide.set(2, LLONG_MIN);
    check_ranges<long long>(wide, {LLONG_MAX, LLONG_MAX, LLONG_MIN, LLONG_MAX - 1});
    RangeLinearAddRangeMin<> large({LLONG_MAX, 0, -LLONG_MAX});
    large.add(0, 3, LLONG_MAX, -LLONG_MAX);
    assert(large.min(0, 3) == 0 && large.argmin(0, 3) == 0);
    large.add(0, 3, LLONG_MAX, -LLONG_MAX);
    assert(large.min(0, 3) == -LLONG_MAX);
    large.set(1, 7);
    assert(large.get(2) == LLONG_MAX);

    std::mt19937 rng(711);
    for (int n = 1; n <= 40; ++n) for (int shape = 0; shape < 5; ++shape) {
        std::vector<long long> a(n);
        for (int i = 0; i < n; ++i) {
            if (shape == 1) a[i] = i * i;
            if (shape == 2) a[i] = -i * i;
            if (shape == 3) a[i] = int(rng() % 5);
            if (shape == 4) a[i] = 7 * i - 5;
        }
        RangeLinearAddRangeMin tree(a);
        check_ranges(tree, a);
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
        check_ranges(tree, a);
    }

    // Collinear bridges at several heights, including a non-power-of-two size.
    std::vector<int> flat(65);
    RangeLinearAddRangeMin tree(flat);
    for (int i = 0; i < 65; ++i) {
        tree.add(0, 65, 1, -32);
        tree.add(i, i, INT_MAX, INT_MIN);
        tree.add(i, i + 1, 0, -1);
        tree.set(i, i - 32);
        tree.add(0, 65, -1, 32);
        check_ranges(tree, flat);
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
