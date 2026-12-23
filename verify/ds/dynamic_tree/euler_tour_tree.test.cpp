#define PROBLEM "https://judge.yosupo.jp/problem/dynamic_tree_subtree_add_subtree_sum"

#include "../../../acted_monoid/range_add_range_min.hpp"
#include "../../../acted_monoid/range_add_range_sum.hpp"
#include "../../../acted_monoid/range_affine_range_sum.hpp"
#include "../../../ds/dynamic_tree/euler_tour_tree.hpp"
#include "../../../utilities/fast_io.hpp"

#include <cassert>
#include <random>
#include <utility>
#include <vector>

using m1une::ds::EulerTourTree;
using AddSum = m1une::acted_monoid::RangeAddRangeSum<long long>;

#ifndef NDEBUG
void check_boundaries() {
    EulerTourTree<AddSum> empty(0);
    assert(empty.empty() && empty.edge_count() == 0);
    EulerTourTree<AddSum> t(5, AddSum::make(0));
    assert(!t.link(0, 0) && !t.cut(0, 1));
    t.link(0, 1);
    t.link(1, 2);
    t.link(3, 4);
    assert(!t.link(2, 0) && !t.cut(2, 0));
    t.subtree_apply(0, 1, 5);
    t.component_apply(3, 11);
    t.cut(2, 1);
    t.link(2, 3);
    assert(t.component_prod(1).sum == 5);
    assert(t.component_prod(4).sum == 27);
    assert(t.subtree_prod(3, 2).sum == 5 && t.subtree_prod(2, 3).sum == 22);

    // A commutative value monoid without inverses.
    using AddMin = m1une::acted_monoid::RangeAddRangeMin<int>;
    EulerTourTree<AddMin> m(std::vector<int>{3, 8, 2, 1});
    for (int x : {0, 2, 3}) m.link(1, x);
    m.subtree_apply(3, 1, -7);
    assert(m.subtree_prod(1, 3) == 1 && m.component_prod(3) == -5);
    m.cut(1, 2);
    assert(m.component_prod(1) == -4 && m.get(2) == -5);
}

void check_random() {
    using Affine = m1une::acted_monoid::RangeAffineRangeSum<long long>;
    std::mt19937 rng(6702);
    for (int n = 1; n <= 16; ++n) {
        std::vector<long long> a(n);
        std::vector<std::vector<int>> adj(n, std::vector<int>(n));
        std::vector<std::pair<int, int>> edges;
        EulerTourTree<Affine> t(a);
        auto collect = [&](int v, int p = -1) {
            std::vector<int> seen(n), q = {v};
            seen[v] = 1;
            if (p != -1) seen[p] = 1;
            for (int i = 0; i < int(q.size()); ++i) {
                for (int u = 0; u < n; ++u) {
                    if (adj[q[i]][u] && !seen[u]) {
                        seen[u] = 1;
                        q.push_back(u);
                    }
                }
            }
            return q;
        };
        auto sum = [&](const std::vector<int>& vs) {
            long long ans = 0;
            for (int x : vs) ans += a[x];
            return ans;
        };
        for (int step = 0; step < 800; ++step) {
            int u = rng() % n, v = rng() % n;
            const int op = rng() % 10;
            if (op <= 2) {
                bool connected = false;
                for (int x : collect(u)) connected |= x == v;
                assert(t.same(u, v) == connected);
                const bool ok = t.link(u, v);
                assert(ok == !connected);
                if (ok) {
                    edges.emplace_back(u, v);
                    adj[u][v] = adj[v][u] = 1;
                }
            } else if (op == 3) {
                if (!adj[u][v]) assert(!t.cut(u, v));
            } else {
                // Assignment, negation and addition exercise composition order.
                const int mul = int(rng() % 3) - 1, add = int(rng() % 31) - 15;
                if (op == 4) {
                    t.set(u, add);
                    a[u] = add;
                } else if (op == 5) {
                    t.apply(u, {mul, add});
                    a[u] = mul * a[u] + add;
                } else if (op == 6) {
                    t.component_apply(u, {mul, add});
                    for (int x : collect(u)) a[x] = mul * a[x] + add;
                } else if (!edges.empty()) {
                    int i = rng() % edges.size();
                    auto [p, w] = edges[i];
                    if (rng() & 1) std::swap(p, w);
                    if (op == 7) {
                        const bool ok = t.cut(p, w);
                        assert(ok);
                        adj[p][w] = adj[w][p] = 0;
                        edges[i] = edges.back();
                        edges.pop_back();
                    } else if (op == 8) {
                        t.subtree_apply(p, w, {mul, add});
                        for (int x : collect(w, p)) a[x] = mul * a[x] + add;
                    } else {
                        const auto side = collect(w, p);
                        assert(t.subtree_size(p, w) == int(side.size()));
                        assert(t.subtree_prod(p, w).sum == sum(side));
                        assert(t.subtree_prod(w, p).sum == sum(collect(p, w)));
                    }
                }
            }
            assert(t.edge_count() == int(edges.size()));
            if (step % 23 == 0 || step == 799) {
                for (int x = 0; x < n; ++x) {
                    const auto vs = collect(x);
                    assert(t.component_size(x) == int(vs.size()));
                    assert(t.component_prod(x).sum == sum(vs));
                    assert(t.get(x).sum == a[x]);
                }
            }
        }
    }
}

#endif

int main() {
#ifndef NDEBUG
    check_boundaries();
    check_random();
#endif
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int n, q;
    if (!in.read(n, q)) return 0;
    std::vector<long long> a(n);
    for (auto& x : a) in >> x;
    EulerTourTree<AddSum> tree(a);
    for (int i = 1; i < n; ++i) {
        int u, v;
        in >> u >> v;
        tree.link(u, v);
    }
    while (q--) {
        int type, v, p;
        in >> type >> v >> p;
        if (type == 0) {
            int w, x;
            in >> w >> x;
            tree.cut(v, p);
            tree.link(w, x);
        } else if (type == 1) {
            long long x;
            in >> x;
            tree.subtree_apply(p, v, x);
        } else {
            out.println(tree.subtree_prod(p, v).sum);
        }
    }
}
