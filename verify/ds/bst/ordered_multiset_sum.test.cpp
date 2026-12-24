#define PROBLEM "https://judge.yosupo.jp/problem/double_ended_priority_queue"

#include "../../../ds/bst/ordered_multiset.hpp"
#include "../../../utilities/fast_io.hpp"
#include <algorithm>
#include <climits>
#include <random>

using m1une::ds::OrderedMultisetSum;

void check() {
    OrderedMultisetSum<long long, __int128_t> wide = {LLONG_MIN, LLONG_MAX, 0};
    assert(wide.min_abs_diff_sum() == __int128_t(LLONG_MAX) - LLONG_MIN);
    OrderedMultisetSum<long long> large = {LLONG_MIN, -1, 1, LLONG_MAX};
    assert(large.sum() == -1 && large.sum_k_smallest(3) == LLONG_MIN);
    std::mt19937 rng(277);
    OrderedMultisetSum<int> tree;
    std::vector<int> a;
    for (int t = 0; t < 800; ++t) {
        int x = int(rng() % 29) - 14;
        int k = 1 + rng() % 4;
        if (rng() % 3 == 0) {
            tree.insert(x, k);
            a.insert(std::lower_bound(a.begin(), a.end(), x), k, x);
        } else if (rng() % 2 == 0) {
            auto it = std::find(a.begin(), a.end(), x);
            bool erased = tree.erase_one(x);
            assert(erased == (it != a.end()));
            if (erased) a.erase(it);
        } else {
            int erased = tree.erase_all(x);
            assert(erased == std::count(a.begin(), a.end(), x));
            a.erase(std::remove(a.begin(), a.end(), x), a.end());
        }
        if (t % 17 == 0) {
            auto copy = tree;
            auto [l, r] = std::move(copy).split(x);
            assert(l.sum() + r.sum() == tree.sum());
            tree = std::move(l).merge(std::move(r));
        }
        long long sum = 0, cost = 0, best = 0;
        int n = int(a.size());
        assert(tree.size() == n && tree.sum_k_smallest(0) == 0);
        for (int i = 0; i < n; ++i) {
            assert(tree.sum_k_largest(n - i) == tree.sum() - sum);
            sum += a[i];
            cost += std::abs(a[i] - x);
            best += std::abs(a[i] - a[(n - 1) / 2]);
            assert(tree.sum_k_smallest(i + 1) == sum);
        }
        assert(tree.sum() == sum && tree.sum_abs_diff(x) == cost);
        assert(tree.min_abs_diff_sum() == best && tree.sum_k_largest(0) == 0);
        if (n) assert(tree.median() == a[(n - 1) / 2]);
    }
}

int main() {
    check();
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int n, q, x;
    in >> n >> q;
    OrderedMultisetSum<int> s;
    while (n--) { in >> x; s.insert(x); }
    while (q--) {
        int op;
        in >> op;
        if (!op) { in >> x; s.insert(x); }
        else {
            int v = int(op == 1 ? s.sum_k_smallest(1) : s.sum_k_largest(1));
            out << v << '\n';
            s.erase_one(v);
        }
    }
}
