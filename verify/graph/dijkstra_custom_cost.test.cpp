#define PROBLEM "https://judge.yosupo.jp/problem/shortest_path"

#include <algorithm>
#include <cassert>
#include <random>
#include <vector>

#include "../../graph/dijkstra.hpp"
#include "../../graph/graph.hpp"
#include "../../utilities/fast_io.hpp"

struct Cost {
    long long value = 0;

    Cost operator+(const Cost& other) const {
        return Cost{value + other.value};
    }

    friend bool operator<(const Cost& first, const Cost& second) {
        return first.value < second.value;
    }
};

void test_custom_cost() {
    m1une::graph::Graph<Cost> graph(6);
    graph.add_directed_edge(0, 1, Cost{8});
    graph.add_directed_edge(0, 2, Cost{2});
    graph.add_directed_edge(2, 1, Cost{3});
    graph.add_directed_edge(1, 3, Cost{4});
    graph.add_directed_edge(2, 3, Cost{20});
    graph.add_directed_edge(4, 3, Cost{1});

    auto result = m1une::graph::dijkstra(graph, 0);
    assert(result.reachable(0));
    assert(result.reachable(3));
    assert(!result.reachable(4));
    assert(!result.reachable(5));
    assert(result.dist[0].value == 0);
    assert(result.dist[1].value == 5);
    assert(result.dist[3].value == 9);
    assert((result.path(3) == std::vector<int>{0, 2, 1, 3}));

    auto multi = m1une::graph::dijkstra(
        graph, std::vector<int>{0, 4, 0});
    assert(multi.reachable(4));
    assert(multi.dist[3].value == 1);
    assert((multi.path(3) == std::vector<int>{4, 3}));

    std::vector<std::pair<int, Cost>> starts;
    starts.emplace_back(0, Cost{20});
    starts.emplace_back(4, Cost{6});
    starts.emplace_back(0, Cost{-5});
    starts.emplace_back(0, Cost{1});
    starts.emplace_back(1, Cost{2});
    auto seeded = m1une::graph::dijkstra_with_initial_distances(graph, starts);
    assert(seeded.dist[3].value == 4);
    assert((seeded.path(3) == std::vector<int>{0, 2, 1, 3}));
    assert(!seeded.reachable(5));
    assert(!m1une::graph::dijkstra_with_initial_distances(graph, {}).reachable(0));
}

void test_initial_distances() {
    std::mt19937 rng(2261);
    for (int trial = 0; trial < 100; ++trial) {
        int n = 1 + rng() % 14;
        m1une::graph::Graph<int> g(n);
        const int inf = 100000;
        std::vector<int> best(n, inf);
        std::vector<std::pair<int, int>> starts;
        for (int i = 0, k = rng() % (3 * n); i < k; ++i) {
            int s = rng() % n, cost = int(rng() % 51) - 25;
            starts.emplace_back(s, cost);
            best[s] = std::min(best[s], cost);
        }
        for (int i = 0; i < 2 * n; ++i) {
            int u = rng() % n, v = rng() % n;
            g.add_directed_edge(u, v, rng() % 10);
        }
        const auto result = m1une::graph::dijkstra_with_initial_distances(g, starts);
        for (int t = 1; t < n; ++t) {
            for (int u = 0; u < n; ++u) {
                for (const auto& e : g[u]) best[e.to] = std::min(best[e.to], best[u] + e.cost);
            }
        }
        for (int v = 0; v < n; ++v) {
            assert(result.reachable(v) == (best[v] != inf));
            if (!result.reachable(v)) continue;
            assert(result.dist[v] == best[v]);
            int s = result.path(v).front();
            assert(std::find(starts.begin(), starts.end(), std::make_pair(s, best[s])) != starts.end());
        }
    }
}

void test_explicit_sentinel_is_not_reachability() {
    m1une::graph::Graph<Cost> graph(3);
    graph.add_directed_edge(0, 1, Cost{99});

    auto result = m1une::graph::dijkstra(graph, 0, Cost{99});
    assert(result.inf.value == 99);
    assert(result.reachable(1));
    assert(result.dist[1].value == 99);
    assert(!result.reachable(2));
    assert(result.dist[2].value == 99);
}

int main() {
    test_custom_cost();
    test_explicit_sentinel_is_not_reachability();
    test_initial_distances();

    m1une::utilities::FastInput input;
    m1une::utilities::FastOutput output;
    int n, m, s, t;
    input >> n >> m >> s >> t;
    m1une::graph::Graph<Cost> g(n);
    // Use the first edges of paths from s as the initial distances.
    std::vector<std::pair<int, Cost>> starts;
    while (m--) {
        int u, v;
        long long w;
        input >> u >> v >> w;
        if (u == s) starts.emplace_back(v, Cost{w});
        else g.add_directed_edge(u, v, Cost{w});
    }
    if (s == t) {
        output << "0 0\n";
        return 0;
    }
    auto result = m1une::graph::dijkstra_with_initial_distances(g, starts);
    if (!result.reachable(t)) {
        output << -1 << '\n';
        return 0;
    }
    auto path = result.path(t);
    output << result.dist[t].value << ' ' << path.size() << '\n';
    output << s << ' ' << path.front() << '\n';
    for (int i = 1; i < int(path.size()); ++i) output << path[i - 1] << ' ' << path[i] << '\n';
}
