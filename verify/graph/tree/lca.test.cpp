#define PROBLEM "https://judge.yosupo.jp/problem/lca"

#include "../../../graph/tree/lca.hpp"
#include "../../../graph/tree/heavy_light_decomposition.hpp"
#include "../../../graph/tree/rooted_tree.hpp"
#include "../../../graph/tree/virtual_tree.hpp"
#include "../../../utilities/fast_io.hpp"

#include <cassert>
#include <random>
#include <vector>

using m1une::tree::Lca;

void check_reroot(const m1une::graph::Graph<>& g, const Lca<>& index) {
    const int n = int(index.order.size());
    const m1une::tree::HeavyLightDecomposition hld(g, index.root);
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
            assert(hld.parent_with_root(v, r) == parent[v]);
            assert(hld.subtree_size_with_root(v, r) == size[v]);
            for (bool edge : {false, true}) {
                int last = int(edge), count = 0;
                for (auto [l, end] : hld.subtree_ranges(v, r, edge)) {
                    assert(last <= l && l <= end && end <= n);
                    count += end - l;
                    last = end;
                }
                assert(count == size[v] - int(edge));
            }
            assert(index.subtree_size_with_root(v, r) == size[v]);
            const auto [left, right] = index.subtree_ranges(v, r);
            const auto [l1, r1] = left;
            const auto [l2, r2] = right;
            assert(0 <= l1 && l1 <= r1 && r1 <= l2 && l2 <= r2 && r2 <= n);
            assert(r1 - l1 + r2 - l2 == size[v]);
            std::vector<int> inside(g.size());
            for (int u : queue) inside[u] = u == v || (u != r && inside[parent[u]]);
            for (int u : queue) {
                int a = u, b = v;
                while (a != b) {
                    if (depth[a] >= depth[b]) a = parent[a];
                    else b = parent[b];
                }
                assert(index.lca(u, v, r) == a);
                assert(hld.lca(u, v, r) == a);
                for (bool edge : {false, true}) {
                    bool found = false;
                    for (auto [l, end] : hld.subtree_ranges(v, r, edge)) {
                        found |= l <= hld.tin[u] && hld.tin[u] < end;
                    }
                    const bool internal = u != index.root && inside[hld.parent[u]];
                    assert(found == (inside[u] && (!edge || internal)));
                }
                assert(index.is_ancestor(v, u, r) == (a == v));
                assert(index.in_subtree(u, v, r) == (a == v));
                const int t = index.tin[u];
                assert(((l1 <= t && t < r1) || (l2 <= t && t < r2)) == (a == v));
            }
        }
    }
}

void check_paths(const m1une::graph::Graph<>& g, const Lca<>& index) {
    const m1une::tree::RootedTree ref(g, index.root);
    const int n = g.size();
    for (int a = 0; a < n; ++a) for (int b = 0; b < n; ++b) {
        const auto path = ref.path(a, b);
        for (int c = 0; c < n; ++c) {
            int best = n, closest = -1;
            for (int x : path) {
                int dist = ref.dist_edges(c, x);
                if (dist < best) best = dist, closest = x;
            }
            assert(index.median(a, b, c) == closest);
            assert(index.project(a, b, c) == closest);
            assert(index.on_path(a, b, c) == (best == 0));
            assert(index.dist_to_path(a, b, c) == best);
            for (int d = 0; d < n; ++d) {
                std::vector<int> inside(n), common;
                for (int x : ref.path(c, d)) inside[x] = 1;
                for (int x : path) if (inside[x]) common.push_back(x);
                const auto segment = index.path_intersection(a, b, c, d);
                assert(bool(segment) == !common.empty());
                if (segment) assert(ref.path(segment->first, segment->second) == common);
            }
        }
    }
}

void check() {
    // Unbalanced branches and a disconnected vertex.
    m1une::graph::Graph<> forest(1032);
    for (int v = 1; v <= 1030; ++v) forest.add_edge(v < 800 ? v - 1 : v / 2, v);
    m1une::tree::RootedTree rooted(forest);
    for (int v : rooted.order) {
        int p = v;
        for (int k = 0; k <= rooted.depth[v]; ++k) {
            assert(rooted.kth_ancestor(v, k) == p);
            p = rooted.parent[p];
        }
        assert(rooted.kth_ancestor(v, rooted.depth[v] + 1) == -1);
        assert(rooted.kth_ancestor(v, 1 << 30) == -1);
    }
    std::mt19937 rng(42);
    Lca<> index;
    assert(index.empty());
    for (int n = 1; n <= 50; ++n) {
        m1une::graph::Graph<> g(n);
        for (int i = 1; i < n; ++i) g.add_edge(i, rng() % i, int(rng() % 31) - 15);
        int root = rng() % n;
        index.build(g, root);
        if (n <= 18) check_reroot(g, index);
        if (n <= 9) check_paths(g, index);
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
