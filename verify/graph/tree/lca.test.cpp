#define PROBLEM "https://judge.yosupo.jp/problem/lca"

#include "../../../graph/tree/lca.hpp"
#include "../../../graph/tree/virtual_tree.hpp"
#include "../../../utilities/fast_io.hpp"

#include <cassert>
#include <random>
#include <vector>

using m1une::tree::Lca;

void check_reroot(const m1une::graph::Graph<>& g, const Lca<>& index) {
    const int n = int(index.order.size());
    for (int r : index.order) {
        std::vector<int> parent(g.size(), -1), depth(g.size()), size(g.size(), 1);
        std::vector<int> queue = {r};
        for (int i = 0; i < int(queue.size()); ++i) {
            int v = queue[i];
            for (const auto& e : g[v]) {
                if (!e.alive || e.to == parent[v]) continue;
                parent[e.to] = v;
                depth[e.to] = depth[v] + 1;
                queue.push_back(e.to);
            }
        }
        assert(int(queue.size()) == n);
        for (int i = n - 1; i > 0; --i) size[parent[queue[i]]] += size[queue[i]];
        for (int v : queue) {
            assert(index.parent_with_root(v, r) == parent[v]);
            assert(index.subtree_size_with_root(v, r) == size[v]);
            const auto [left, right] = index.subtree_ranges(v, r);
            const auto [l1, r1] = left;
            const auto [l2, r2] = right;
            assert(0 <= l1 && l1 <= r1 && r1 <= l2 && l2 <= r2 && r2 <= n);
            assert(r1 - l1 + r2 - l2 == size[v]);
            for (int u : queue) {
                int a = u, b = v;
                while (a != b) {
                    if (depth[a] >= depth[b]) a = parent[a];
                    else b = parent[b];
                }
                assert(index.lca(u, v, r) == a);
                assert(index.is_ancestor(v, u, r) == (a == v));
                assert(index.in_subtree(u, v, r) == (a == v));
                const int t = index.tin[u];
                assert(((l1 <= t && t < r1) || (l2 <= t && t < r2)) == (a == v));
            }
        }
    }
}

void check() {
    std::mt19937 rng(42);
    Lca<> index;
    assert(index.empty());
    for (int n = 1; n <= 50; ++n) {
        m1une::graph::Graph<> g(n);
        for (int i = 1; i < n; ++i) g.add_edge(i, rng() % i, int(rng() % 31) - 15);
        int root = rng() % n;
        index.build(g, root);
        if (n <= 18) check_reroot(g, index);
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
        std::vector<int> keys;
        std::vector<bool> is_key(n), keep(n);
        for (int i = 0; i < n; ++i) {
            keys.push_back(rng() % n);
            is_key[keys.back()] = true;
        }
        for (int u = 0; u < n; ++u) {
            for (int v = 0; v < n; ++v) {
                int a = u, b = v;
                while (a != b) {
                    if (depth[a] >= depth[b]) a = parent[a];
                    else b = parent[b];
                }
                assert(index.lca(u, v) == a);
                if (is_key[u] && is_key[v]) keep[a] = true;
                assert(index.is_ancestor(u, v) == (a == u));
                assert(index.dist_edges(u, v) == depth[u] + depth[v] - 2 * depth[a]);
                assert(index.dist_cost(u, v) == cost[u] + cost[v] - 2 * cost[a]);
            }
        }
        // The virtual tree contains the keys and all their pairwise LCAs.
        m1une::tree::VirtualTree<> builder(g, root);
        auto tree = builder.build(keys);
        std::vector<int> expected;
        for (int v : index.order) {
            if (keep[v]) expected.push_back(v);
        }
        assert(tree.vertex == expected);
        for (int i = 0; i < tree.size(); ++i) {
            int v = tree.vertex[i], p = parent[v];
            while (p != -1 && !keep[p]) p = parent[p];
            assert(tree.is_key[i] == is_key[v]);
            if (p == -1) {
                assert(tree.parent[i] == -1);
            } else {
                assert(0 <= tree.parent[i] && tree.parent[i] < i);
                assert(tree.vertex[tree.parent[i]] == p);
                assert(tree.parent_cost[i] == cost[v] - cost[p]);
                assert(tree.parent_edge_count[i] == depth[v] - depth[p]);
            }
        }
    }
    for (bool star : {false, true}) {
        m1une::graph::Graph<> g(32);
        for (int i = 1; i < 31; ++i) g.add_edge(star ? 0 : i - 1, i);
        g.erase_edge(g.add_edge(0, 31));
        index.build(g, 0);
        check_reroot(g, index);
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
    // Library Checker roots the tree at 0. Preprocess at another vertex.
    Lca index(g, n - 1);
    while (q--) {
        int u, v;
        input >> u >> v;
        output.println(index.lca(u, v, 0));
    }
}
