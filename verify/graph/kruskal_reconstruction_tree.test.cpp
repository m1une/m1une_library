#define PROBLEM "https://judge.yosupo.jp/problem/minimum_spanning_tree"

#include "../../graph/kruskal_reconstruction_tree.hpp"
#include "../../utilities/fast_io.hpp"

#include <cassert>
#include <optional>
#include <random>
#include <vector>

using namespace m1une::graph;

void check_components() {
    std::mt19937 rng(572);
    for (int t = 0; t < 200; ++t) {
        const int n = t % 18;
        Graph<> g(n);
        if (n) {
            const int m = rng() % (3 * n + 1);
            for (int i = 0; i < m; ++i) {
                int id = g.add_edge(rng() % n, rng() % n, int(rng() % 7) - 3);
                if (rng() % 5 == 0) g.erase_edge(id);
            }
        }
        KruskalReconstructionTree tree(g);
        assert(tree.size() == n);
        std::vector<std::vector<std::optional<int>>> when(n, std::vector<std::optional<int>>(n));
        for (int limit = -4; limit <= 4; ++limit) {
            std::vector<int> label(n);
            for (int v = 0; v < n; ++v) label[v] = v;
            for (auto e : g.edges()) if (e.cost <= limit) {
                const int from = label[e.from], to = label[e.to];
                for (int& x : label) if (x == from) x = to;
            }
            for (int v = 0; v < n; ++v) {
                auto [l, r] = tree.component_range(v, limit);
                assert(0 <= l && l < r && r <= n);
                assert(tree.component_size(v, limit) == r - l);
                for (int u = 0; u < n; ++u) {
                    const bool same = label[v] == label[u];
                    const int p = tree.position(u);
                    assert(tree.order()[p] == u);
                    assert(same == (l <= p && p < r));
                    assert(tree.connected(u, v, limit) == same);
                    if (same && u != v && !when[u][v]) when[u][v] = limit;
                }
            }
        }
        for (int u = 0; u < n; ++u) for (int v = 0; v < n; ++v) {
            assert(tree.connection_weight(u, v) == when[u][v]);
            const int node = tree.connection_node(u, v);
            if (!when[u][v]) assert(node == (u == v ? u : -1));
            else assert(tree.merges()[node - n].weight == *when[u][v]);
        }
    }
}

int main() {
    check_components();
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int n, m;
    in >> n >> m;
    Graph<long long> graph(n);
    while (m--) {
        int u, v;
        long long w;
        in >> u >> v >> w;
        graph.add_edge(u, v, w);
    }
    KruskalReconstructionTree tree(graph);
    long long cost = 0;
    for (const auto& merge : tree.merges()) cost += merge.weight;
    out << cost << '\n';
    for (int i = 0; i < int(tree.merges().size()); ++i) {
        if (i) out << ' ';
        out << tree.merges()[i].edge_id;
    }
    out << '\n';
}
