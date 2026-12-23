#define PROBLEM "https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=DSL_2_G"

#include "../../../ds/range_query/range_add_fenwick_tree.hpp"
#include "../../../math/modint.hpp"
#include "../../../utilities/fast_io.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <numeric>
#include <random>
#include <vector>

using m1une::ds::RangeAddFenwickTree;
using ll = long long;

template <class T>
void check() {
    std::mt19937 rng(9532);
    for (int n = 0; n <= 60; ++n) {
        std::vector<T> a(n);
        for (auto& x : a) x = T(int(rng() % 201) - 100);
        RangeAddFenwickTree tree(a);
        assert(tree.size() == n && tree.empty() == a.empty());
        for (int i = 0; i < n; ++i) assert(tree.get(i) == a[i]);
        for (int t = 0; t < 150; ++t) {
            int l = rng() % (n + 1), r = rng() % (n + 1);
            if (l > r) std::swap(l, r);
            if (t & 1) {
                T x = T(int(rng() % 201) - 100);
                tree.add(l, r, x);
                for (int i = l; i < r; ++i) a[i] += x;
            } else {
                assert(tree.sum(l, r) == std::accumulate(a.begin() + l, a.begin() + r, T{}));
                assert(tree.sum(r) == std::accumulate(a.begin(), a.begin() + r, T{}));
                if (l < n) assert(tree.get(l) == a[l]);
            }
        }
    }
}

void test_boundaries() {
    RangeAddFenwickTree<ll> empty;
    empty.add(0, 0, 4);
    assert(empty.empty() && empty.sum(0) == 0);
    RangeAddFenwickTree<ll> tree({LLONG_MAX, LLONG_MIN, LLONG_MAX, 0});
    assert(tree.sum(0, 3) == LLONG_MAX - 1);
    tree.add(3, 4, LLONG_MIN);
    assert(tree.sum(2, 4) == -1 && tree.sum(4) == -2);
    tree.add(0, 1, LLONG_MIN);
    assert(tree.get(0) == -1 && tree.get(1) == LLONG_MIN);
    RangeAddFenwickTree<unsigned short> narrow(70000);
    narrow.add(69999, 70000, 65535);
    assert(narrow.sum(69999, 70000) == 65535);
}

int main() {
    test_boundaries();
    check<ll>();
    check<m1une::math::modint998244353>();
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int n, q;
    in >> n >> q;
    RangeAddFenwickTree<ll> tree(n);
    while (q--) {
        int type, l, r;
        in >> type >> l >> r;
        if (type == 0) {
            ll x;
            in >> x;
            tree.add(l - 1, r, x);
        } else {
            out << tree.sum(l - 1, r) << '\n';
        }
    }
}
