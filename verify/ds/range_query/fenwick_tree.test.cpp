#define PROBLEM "https://judge.yosupo.jp/problem/point_add_range_sum"

#include <limits>
#include <cassert>
#include <random>
#include <vector>

#include "../../../ds/range_query/fenwick_tree.hpp"
#include "../../../utilities/fast_io.hpp"

void test_fenwick_tree() {
    const std::vector<long long> values = {1, 2, 3};
    m1une::ds::FenwickTree<long long> tree(values);

    assert(tree.size() == 3);
    assert(!tree.empty());
    assert(tree.sum(0) == 0);
    assert(tree.sum(3) == 6);
    assert(tree.sum(1, 3) == 5);
    assert(tree.lower_bound(0) == 0);
    assert(tree.lower_bound(1) == 1);
    assert(tree.lower_bound(3) == 2);
    assert(tree.lower_bound(6) == 3);
    assert(tree.lower_bound(7) == 4);

    m1une::ds::FenwickTree<long long> empty;
    assert(empty.empty());
    assert(empty.lower_bound(1) == 1);
}

template <class T>
void test_cancellation() {
    const T hi = std::numeric_limits<T>::max();
    m1une::ds::FenwickTree<T> tree(std::vector<T>{-hi, 0, 0, 0, hi, 0, hi});
    assert(tree.sum(7) == hi);
    assert(tree.sum(4, 6) == hi);
    m1une::ds::FenwickTree<T> updated(3);
    updated.add(0, hi);
    updated.add(1, hi);
    updated.add(2, -hi);
    assert(updated.sum(3) == hi && updated.sum(1, 3) == 0);
}

int main() {
    test_cancellation<int>();
    test_cancellation<long long>();
    test_fenwick_tree();
    std::mt19937 rng(42);
    for (int n = 1; n <= 129; ++n) {
        std::vector<int> a(n);
        m1une::ds::FenwickTree<int> bit(n);
        for (int step = 0; step < 100; ++step) {
            int p = rng() % n, delta = rng() % 10;
            a[p] += delta;
            bit.add(p, delta);
            int w = rng() % 500, r = 0, sum = 0;
            while (r < n && sum < w) sum += a[r++];
            assert(bit.sum(r) == sum);
            assert(bit.lower_bound(w) == (sum < w ? n + 1 : r));
        }
    }

    m1une::utilities::FastInput input;
    m1une::utilities::FastOutput output;

    int n, q;
    if (!input.read(n)) return 0;
    input.read(q);
    std::vector<long long> values(n);
    for (long long& value : values) {
        input.read(value);
    }

    m1une::ds::FenwickTree<long long> tree(values);
    for (int query = 0; query < q; ++query) {
        int type;
        input.read(type);
        if (type == 0) {
            int p;
            long long x;
            input.read(p);
            input.read(x);
            tree.add(p, x);
        } else {
            int l, r;
            input.read(l);
            input.read(r);
            output.println(tree.sum(l, r));
        }
    }
}
