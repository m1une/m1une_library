#define PROBLEM "https://judge.yosupo.jp/problem/unionfind"

#include "../../../ds/dynamic_connectivity/offline_dynamic_bipartiteness.hpp"
#include "../../../utilities/fast_io.hpp"

#include <cassert>
#include <random>
#include <utility>
#include <vector>

using Graph = m1une::ds::OfflineDynamicBipartiteness;

bool naive(const std::vector<std::vector<int>>& edges) {
    int n = int(edges.size());
    std::vector<int> color(n, -1);
    for (int s = 0; s < n; ++s) {
        if (color[s] >= 0) continue;
        color[s] = 0;
        std::vector<int> queue = {s};
        for (int i = 0; i < int(queue.size()); ++i) {
            int u = queue[i];
            for (int v = 0; v < n; ++v) {
                if (!edges[u][v]) continue;
                if (color[v] == color[u]) return false;
                if (color[v] == -1) {
                    color[v] = color[u] ^ 1;
                    queue.push_back(v);
                }
            }
        }
    }
    return true;
}

void check() {
    Graph empty;
    assert(empty.solve().empty());
    empty.add_query();
    assert(empty.solve()[0]);
    std::mt19937 rng(42);
    for (int n = 1; n <= 16; ++n) {
        Graph g(n);
        std::vector<std::vector<int>> edges(n, std::vector<int>(n));
        std::vector<std::pair<int, int>> endpoints;
        std::vector<int> active;
        std::vector<bool> expected;
        for (int step = 0; step < 400; ++step) {
            if (active.empty() || rng() % 2) {
                int u = rng() % n, v = rng() % n;
                int id = g.add_edge(u, v);
                assert(id == int(endpoints.size()));
                endpoints.emplace_back(u, v);
                active.push_back(id);
                ++edges[u][v];
                ++edges[v][u];
            } else {
                std::swap(active.back(), active[rng() % active.size()]);
                int id = active.back();
                active.pop_back();
                auto [u, v] = endpoints[id];
                --edges[u][v];
                --edges[v][u];
                bool erased = g.erase_edge(id);
                assert(erased && !g.edge_alive(id));
                int t = g.operation_count();
                assert(!g.erase_edge(id) && g.operation_count() == t);
            }
            int q = g.add_query();
            assert(q == int(expected.size()));
            expected.push_back(naive(edges));
            if (step % 59 == 0) assert(g.solve() == expected);
        }
        assert(g.solve() == expected);
        assert(g.solve() == expected);
    }
}

int main() {
    check();
    m1une::utilities::FastInput input;
    m1une::utilities::FastOutput output;
    int n, q;
    if (!input.read(n, q)) return 0;
    // A union adds an even path, forcing the endpoints to have equal colors.
    // A temporary edge creates an odd cycle iff they are already connected.
    Graph graph(n + q);
    for (int i = 0; i < q; ++i) {
        int type, u, v;
        input.read(type, u, v);
        if (type == 0) {
            graph.add_edge(u, n + i);
            graph.add_edge(n + i, v);
        } else {
            int id = graph.add_edge(u, v);
            graph.add_query();
            graph.erase_edge(id);
        }
    }
    for (bool valid : graph.solve()) output.println(int(!valid));
}
