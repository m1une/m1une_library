#define PROBLEM "https://judge.yosupo.jp/problem/vertex_add_path_sum"

#include "../../../graph/tree/path_add.hpp"
#include "../../../graph/tree/path_sum.hpp"
#include "../../../graph/tree/rooted_tree.hpp"
#include "../../../utilities/fast_io.hpp"
#include <climits>
#include <random>

using namespace m1une;
using ll = long long;

void check() {
    graph::Graph<> empty;
    assert(tree::TreeEdgePathAdd<int>(empty).values().empty());
    std::mt19937 rng(824);
    for (int n = 1; n <= 45; ++n) {
        graph::Graph<> g(n);
        int root = rng() % n;
        std::vector<std::pair<int, int>> edges;
        for (int i = 1; i < n; ++i) edges.emplace_back(i, rng() % i);
        std::shuffle(edges.begin(), edges.end(), rng);
        for (auto [u, v] : edges) g.add_edge(u, v);
        tree::RootedTree ref(g, root);
        std::vector<ll> a(n), b(n - 1), c(n - 1);
        for (ll& x : c) x = rng() % 80;
        tree::TreePathAdd<ll> va(g, root);
        tree::TreeEdgePathAdd<ll> ea(g, root);
        tree::TreeEdgePathSum<ll> es(g, c, root);
        for (int t = 0; t < 200; ++t) {
            int u = rng() % n, v = rng() % n;
            ll x = int(rng() % 100) - 50;
            if (n > 1) {
                int id = rng() % (n - 1);
                if (t & 1) { es.set(id, x); c[id] = x; }
                else { es.add(id, x); c[id] += x; }
                assert(es.get(id) == c[id]);
            }
            if (t == 100) {
                va.clear();
                ea.clear();
                std::fill(a.begin(), a.end(), 0);
                std::fill(b.begin(), b.end(), 0);
            }
            va.add_path(u, v, x);
            ea.add_path(u, v, x);
            auto path = ref.path(u, v);
            ll sum = 0;
            for (int i = 0; i < int(path.size()); ++i) {
                int w = path[i];
                a[w] += x;
                if (!i) continue;
                for (auto e : g[w]) if (e.to == path[i - 1]) {
                    sum += c[e.id];
                    b[e.id] += x;
                }
            }
            assert(es.sum(u, v) == sum && es.sum(u) == es.sum(root, u));
            assert(va.values() == a && ea.values() == b);
        }
    }
    graph::Graph<> g(2);
    g.add_edge(0, 1);
    tree::TreeEdgePathAdd<ll> edges(g);
    edges.add_path(0, 1, LLONG_MIN);
    assert(edges.values()[0] == LLONG_MIN);
}

int main() {
    check();
    utilities::FastInput in;
    utilities::FastOutput out;
    int n, q;
    in >> n >> q;
    std::vector<ll> a(n);
    in.read(a);
    graph::Graph<> g(n);
    for (int i = 1; i < n; ++i) {
        int u, v;
        in >> u >> v;
        g.add_edge(u, v);
    }
    // Each non-root value lives on the edge entering its vertex.
    tree::TreePathAdd<ll> initial(g);
    const auto& meta = initial.lca_data();
    for (int i = 0; i < n; ++i) initial.add_path(i, i, a[i]);
    auto values = initial.values();
    std::vector<ll> b(n - 1);
    for (int i = 1; i < n; ++i) b[meta.parent_edge[i]] = values[i];
    tree::TreeEdgePathSum<ll> sums(g, b);
    while (q--) {
        int op, u, v;
        in >> op >> u >> v;
        if (!op) {
            a[u] += v;
            if (u) sums.add(meta.parent_edge[u], v);
        } else out << sums.sum(u, v) + a[meta.lca(u, v)] << '\n';
    }
}
