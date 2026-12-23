#define PROBLEM "https://judge.yosupo.jp/problem/vertex_add_path_sum"

#include "../../../graph/tree/path_sum.hpp"
#include "../../../graph/tree/path_product.hpp"
#include "../../../graph/tree/rooted_tree.hpp"
#include "../../../monoid/add.hpp"
#include "../../../utilities/fast_io.hpp"

#include <cassert>
#include <climits>
#include <random>
#include <vector>

using m1une::tree::TreePathSum;
using ll = long long;

void check_paths() {
    using Add = m1une::monoid::Add<ll>;
    static_assert(m1une::monoid::Bidirectional<Add>::commutative);
    std::mt19937 rng(541);
    for (int n = 1; n <= 50; ++n) {
        m1une::graph::Graph<> g(n);
        for (int i = 1; i < n; ++i) g.add_edge(i, rng() % i);
        int root = rng() % n;
        m1une::tree::RootedTree ref(g, root);
        std::vector<ll> a(n);
        for (auto& x : a) x = int(rng() % 1000) - 500;
        TreePathSum tree(g, a, root);
        m1une::tree::TreePathProduct<Add> prod(g, a, root);
        assert(tree.size() == n && tree.lca_data().root == root);
        for (int t = 0; t < 150; ++t) {
            int p = rng() % n, u = rng() % n, v = rng() % n;
            ll x = int(rng() % 1000) - 500;
            if (t & 1) {
                a[p] += x;
                tree.add(p, x);
            } else {
                a[p] = x;
                tree.set(p, x);
            }
            prod.set(p, a[p]);
            assert(tree.get(p) == a[p]);
            ll path = 0, prefix = 0;
            for (int i : ref.path(u, v)) path += a[i];
            for (int i : ref.path(root, v)) prefix += a[i];
            assert(tree.sum(u, v) == path && prod.prod(u, v) == path);
            assert(tree.sum(v) == prefix && tree.sum(p, p) == a[p]);
        }
    }
    m1une::graph::Graph<> g(3);
    g.add_edge(0, 1);
    g.add_edge(0, 2);
    m1une::tree::TreePathProduct<Add> prod(g, {2, 4, 6});
    auto fits = [](ll s) { return s <= 6; };
    assert(prod.max_prefix(1, 2, fits) == 2 && prod.first_false(1, 2, fits) == 2);
    assert(prod.max_prefix(2, 1, fits) == 1 && prod.first_false(2, 1, fits) == 0);
    TreePathSum<ll> tree(g, {LLONG_MAX, 1, LLONG_MIN});
    assert(tree.sum(1, 2) == 0 && tree.sum(1, 1) == 1);
    tree.set(2, LLONG_MAX);
    tree.add(0, LLONG_MIN);
    assert(tree.sum(1, 2) == LLONG_MAX);
}

int main() {
    check_paths();
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int n, q;
    in >> n >> q;
    std::vector<ll> a(n);
    in.read(a);
    m1une::graph::Graph<> graph(n);
    for (int i = 1; i < n; ++i) {
        int u, v;
        in >> u >> v;
        graph.add_edge(u, v);
    }
    TreePathSum tree(graph, a);
    while (q--) {
        int t, u, x;
        in >> t >> u >> x;
        if (t == 0) tree.add(u, x);
        else out << tree.sum(u, x) << '\n';
    }
}
