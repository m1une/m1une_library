#define PROBLEM "https://judge.yosupo.jp/problem/shortest_path"

#include "../../utilities/fast_io.hpp"
#include <vector>

#include "../../graph/dijkstra.hpp"
#include "../../graph/colored_dijkstra.hpp"
#include <random>
#include "../../graph/graph.hpp"

namespace {
void check_colors() {
    std::mt19937 rng(827);
    using namespace m1une::graph;
    for (int trial = 0; trial < 400; ++trial) {
        int n = 1 + rng() % 12;
        Graph<> g(n);
        std::vector<int> colors(n), sources;
        for (int& c : colors) c = int(rng() % 5) - 2;
        for (int i = rng() % 28; i > 0; --i) {
            int u = rng() % n, v = rng() % n, w = rng() % 4;
            int id = trial & 1 ? g.add_directed_edge(u, v, w) : g.add_edge(u, v, w);
            if (rng() % 5 == 0) g.erase_edge(id);
        }
        for (int i = rng() % 18; i > 0; --i) sources.push_back(rng() % n);
        auto best = dijkstra_by_color(g, sources, colors);
        std::vector<DijkstraResult<int>> distances;
        for (int s : sources) distances.push_back(dijkstra(g, s));
        for (int v = 0; v < n; ++v) {
            for (int c = -3; c <= 3; ++c) {
                std::optional<std::pair<int, int>> expected;
                for (int i = 0; i < int(sources.size()); ++i) {
                    int s = sources[i];
                    if (colors[s] == c || !distances[i].reachable(v)) continue;
                    auto p = std::pair(distances[i].dist[v], s);
                    if (!expected || p < *expected) expected = p;
                }
                auto got = best[v].excluding(c);
                assert(bool(got) == bool(expected));
                if (got) assert(got->value == *expected && got->color == colors[expected->second]);
            }
        }
        m1une::algo::TwoBestByColor<int, std::greater<int>> a, b;
        for (int i = 0; i < n; ++i) (i % 2 ? a : b).offer(colors[i], i);
        a.merge(b);
        assert(a.best()->value == n - 1);
        auto x = a.second();
        int j = n - 1;
        while (j >= 0 && colors[j] == colors.back()) --j;
        assert(j == -1 ? !x : x && x->value == j);
    }
}
}  // namespace

int main() {
    check_colors();
    m1une::utilities::FastInput fast_input;
    m1une::utilities::FastOutput fast_output;

    int vertex_count, edge_count, source, target;
    fast_input >> vertex_count >> edge_count >> source >> target;
    m1une::graph::Graph<long long> graph(vertex_count);
    for (int i = 0; i < edge_count; i++) {
        int from, to;
        long long cost;
        fast_input >> from >> to >> cost;
        graph.add_directed_edge(from, to, cost);
    }

    m1une::graph::DijkstraResult<long long> result =
        m1une::graph::dijkstra(graph, source);
#ifndef NDEBUG
    std::vector<int> color(vertex_count);
    color[target] = 1;
    auto best = m1une::graph::dijkstra_by_color(graph, {source, target}, color);
    for (int v = 0; v < vertex_count; ++v) {
        auto candidate = best[v].excluding(1 - color[source]);
        assert(bool(candidate) == result.reachable(v));
        if (candidate) assert(candidate->value == std::pair(result.dist[v], source));
    }
#endif
    if (!result.reachable(target)) {
        fast_output << -1 << '\n';
        return 0;
    }

    std::vector<int> path = result.path(target);
    fast_output << result.dist[target] << ' ' << path.size() - 1 << '\n';
    for (int i = 1; i < int(path.size()); i++) {
        fast_output << path[i - 1] << ' ' << path[i] << '\n';
    }
}
