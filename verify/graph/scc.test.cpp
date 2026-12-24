#define PROBLEM "https://judge.yosupo.jp/problem/scc"

#include "../../utilities/fast_io.hpp"
#include <algorithm>
#include <cassert>
#include <random>
#include <utility>
#include <vector>

#include "../../graph/graph.hpp"
#include "../../graph/scc.hpp"

void check_condensation() {
    using namespace m1une::graph;
    std::mt19937 rng(173);
    for (int trial = 0; trial < 500; ++trial) {
        int n = rng() % 32;
        Graph<> g(n);
        int m = n ? rng() % 180 : 0;
        for (int i = 0; i < m; ++i) {
            int u = rng() % n, v = rng() % n;
            if (trial % 2 && u > v) std::swap(u, v);
            int id = g.add_directed_edge(u, v, i);
            if (rng() % 4 == 0) g.set_edge_alive(id, false);
        }
        auto s = strongly_connected_components(g);
        auto dag = s.dag(g);
        assert(dag.size() == s.count);
        std::vector<std::pair<int, int>> edges;
        for (int v = 0; v < n; ++v) {
            for (const auto& e : g[v]) {
                if (e.alive && !s.same(v, e.to)) edges.emplace_back(s.comp[v], s.comp[e.to]);
            }
        }
        std::sort(edges.begin(), edges.end());
        edges.erase(std::unique(edges.begin(), edges.end()), edges.end());
        assert(dag.edge_count() == int(edges.size()));
        int id = 0;
        for (int a = 0; a < dag.size(); ++a) {
            for (const auto& e : dag[a]) {
                assert(e.alive && e.id == id && e.cost == 1 && a < e.to);
                assert(edges[id] == std::make_pair(e.from, e.to));
                ++id;
            }
        }
        assert(id == dag.edge_count());
    }
}

int main() {
    check_condensation();
    m1une::utilities::FastInput fast_input;
    m1une::utilities::FastOutput fast_output;

    int vertex_count, edge_count;
    fast_input >> vertex_count >> edge_count;
    m1une::graph::Graph<int> graph(vertex_count);
    for (int i = 0; i < edge_count; i++) {
        int from, to;
        fast_input >> from >> to;
        graph.add_directed_edge(from, to);
    }

    m1une::graph::SccResult result =
        m1une::graph::strongly_connected_components(graph);
    fast_output << result.count << '\n';
    for (const std::vector<int>& group : result.groups) {
        fast_output << group.size();
        for (int vertex : group) fast_output << ' ' << vertex;
        fast_output << '\n';
    }
}
