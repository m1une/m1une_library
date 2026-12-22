#define PROBLEM "https://judge.yosupo.jp/problem/lca"

#include "../../../graph/tree/linear_lca.hpp"
#include "../../../graph/tree/virtual_tree.hpp"
#include "../../../utilities/fast_io.hpp"

#include <cassert>
#include <random>
#include <vector>

using Lca = m1une::tree::LinearLca<int>;

void check() {
    std::mt19937 rng(42);
    Lca index;
    assert(index.empty());
    for (int n = 1; n <= 50; ++n) {
        m1une::graph::Graph<> g(n);
        for (int i = 1; i < n; ++i) g.add_edge(i, rng() % i, int(rng() % 31) - 15);
        int root = rng() % n;
        index.build(g, root);
        std::vector<int> parent(n, -1), cost(n), depth(n), queue = {root};
        for (int i = 0; i < n; ++i) {
            int v = queue[i];
            for (const auto& edge : g[v]) {
                if (edge.to == parent[v]) continue;
                parent[edge.to] = v;
                cost[edge.to] = cost[v] + edge.cost;
                depth[edge.to] = depth[v] + 1;
                queue.push_back(edge.to);
            }
        }
        assert(index.parent == parent && index.dist == cost);
        for (int u = 0; u < n; ++u) {
            for (int v = 0; v < n; ++v) {
                int a = u, b = v;
                while (a != b) {
                    if (depth[a] >= depth[b]) a = parent[a];
                    else b = parent[b];
                }
                assert(index.lca(u, v) == a);
                assert(index.is_ancestor(u, v) == (a == u));
                assert(index.dist_edges(u, v) == depth[u] + depth[v] - 2 * depth[a]);
                assert(index.dist_cost(u, v) == cost[u] + cost[v] - 2 * cost[a]);
            }
        }
        m1une::tree::VirtualTree<int, Lca> linear(g, root);
        m1une::tree::VirtualTree<> sparse(g, root);
        std::vector<int> keys;
        for (int i = 0; i < n; ++i) keys.push_back(rng() % n);
        auto x = linear.build(keys), y = sparse.build(keys);
        assert(x.vertex == y.vertex && x.parent == y.parent && x.parent_cost == y.parent_cost);
    }
    index.build(m1une::graph::Graph<>(0));
    assert(index.empty() && index.root == -1 && index.euler.empty());
}

int main() {
    check();
    m1une::utilities::FastInput input;
    m1une::utilities::FastOutput output;
    int n, q;
    if (!input.read(n, q)) return 0;
    m1une::graph::Graph<> g(n);
    for (int i = 1; i < n; ++i) {
        int p;
        input >> p;
        g.add_edge(p, i);
    }
    Lca index(g);
    while (q--) {
        int u, v;
        input >> u >> v;
        output.println(index.lca(u, v));
    }
}
