#define PROBLEM "https://judge.yosupo.jp/problem/range_kth_smallest"

#include "../../../graph/tree/path_order_statistics.hpp"
#include "../../../graph/tree/rooted_tree.hpp"
#include "../../../utilities/fast_io.hpp"
#include <random>

using namespace m1une;

void check() {
    std::mt19937 rng(149);
    for (int n = 1; n < 60; ++n) {
        graph::Graph<> g(n);
        for (int i = 1; i < n; ++i) g.add_edge(rng() % i, i);
        std::vector<int> a(n);
        for (int& x : a) x = int(rng() % (1 + n % 12)) - 5;
        tree::RootedTree ref(g);
        tree::TreePathOrderStatistics idx(g, a, rng() % n);
        for (int j = 0; j < 150; ++j) {
            int u = rng() % n, v = rng() % n;
            std::vector<int> b;
            for (int x : ref.path(u, v)) b.push_back(a[x]);
            std::sort(b.begin(), b.end());
            int k = int(b.size());
            for (int i = 0; i < k; ++i) {
                assert(idx.kth_smallest(u, v, i) == b[i]);
                assert(idx.kth_largest(v, u, i) == b[k - i - 1]);
            }
            int x = int(rng() % 17) - 9, y = x + rng() % 9;
            auto l = std::lower_bound(b.begin(), b.end(), x);
            auto r = std::lower_bound(b.begin(), b.end(), y);
            assert(idx.range_freq(u, v, x, y) == r - l);
            assert(idx.range_freq(u, v, x) == l - b.begin());
            auto p = idx.prev_value(u, v, x), q = idx.next_value(u, v, x);
            assert(l == b.begin() ? !p : p == *(l - 1));
            assert(l == b.end() ? !q : q == *l);
        }
    }
}

int main() {
    check();
    utilities::FastInput in;
    utilities::FastOutput out;
    int n, q;
    in >> n >> q;
    std::vector<int> a(n);
    in.read(a);
    graph::Graph<> g(n);
    for (int i = 1; i < n; ++i) g.add_edge(i - 1, i);
    tree::TreePathOrderStatistics idx(g, a);
    while (q--) {
        int l, r, k;
        in >> l >> r >> k;
        out << idx.kth_smallest(l, r - 1, k) << '\n';
    }
}
