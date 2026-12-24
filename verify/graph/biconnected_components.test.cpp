#define PROBLEM "https://judge.yosupo.jp/problem/biconnected_components"

#include <algorithm>
#include <cassert>
#include "../../utilities/fast_io.hpp"
#include <random>
#include <vector>

#include "../../graph/biconnected_components.hpp"
#include "../../graph/removal_connectivity.hpp"

namespace {

#ifndef NDEBUG
bool connected_after_removal(
    const std::vector<std::vector<int>>& adjacent,
    int mask,
    int removed
) {
    mask &= ~(1 << removed);
    if (mask == 0) return true;
    const int start = __builtin_ctz(unsigned(mask));
    int reached = 0;
    std::vector<int> stack(1, start);
    reached |= 1 << start;
    while (!stack.empty()) {
        int vertex = stack.back();
        stack.pop_back();
        for (int to = 0; to < int(adjacent.size()); to++) {
            if (!adjacent[vertex][to] || !(mask >> to & 1) || (reached >> to & 1)) continue;
            reached |= 1 << to;
            stack.push_back(to);
        }
    }
    return reached == mask;
}

std::vector<int> brute_components(const std::vector<std::vector<int>>& adjacent) {
    const int n = int(adjacent.size());
    std::vector<int> candidate;
    for (int mask = 1; mask < (1 << n); mask++) {
        if (!connected_after_removal(adjacent, mask, n)) continue;
        bool biconnected = true;
        for (int vertex = 0; vertex < n; vertex++) {
            if ((mask >> vertex & 1) && !connected_after_removal(adjacent, mask, vertex)) {
                biconnected = false;
            }
        }
        if (biconnected) candidate.push_back(mask);
    }

    std::vector<int> maximal;
    for (int mask : candidate) {
        bool contained = false;
        for (int other : candidate) {
            if (mask != other && (mask & other) == mask) contained = true;
        }
        if (!contained) maximal.push_back(mask);
    }
    std::sort(maximal.begin(), maximal.end());
    return maximal;
}

void removal_test() {
    std::mt19937 rng(721);
    for (int rep = 0; rep < 200; ++rep) {
        int n = 1 + rng() % 10;
        m1une::graph::Graph<> g(n);
        for (int i = rng() % 24; i > 0; --i) {
            int id = g.add_edge(rng() % n, rng() % n);
            if (rng() % 6 == 0) g.erase_edge(id);
        }
        m1une::graph::VertexRemovalConnectivity index(g);
        for (int x = 0; x < n; ++x) {
            for (int s = 0; s < n; ++s) {
                std::vector<char> seen(n);
                std::vector<int> q;
                if (s != x) {
                    seen[s] = true;
                    q.push_back(s);
                }
                for (int i = 0; i < int(q.size()); ++i) {
                    for (auto e : g[q[i]]) {
                        if (!e.alive || e.to == x || seen[e.to]) continue;
                        seen[e.to] = true;
                        q.push_back(e.to);
                    }
                }
                for (int v = 0; v < n; ++v) {
                    assert(index.connected_without_vertex(s, v, x) == bool(seen[v]));
                }
            }
        }
    }
}

void randomized_test() {
    removal_test();
    std::mt19937 random(712367);
    for (int iteration = 0; iteration < 300; iteration++) {
        const int n = 1 + int(random() % 7);
        m1une::graph::Graph<> graph(n);
        std::vector<std::vector<int>> adjacent(n, std::vector<int>(n, 0));
        for (int first = 0; first < n; first++) {
            for (int second = first + 1; second < n; second++) {
                if (random() % 3 == 0) {
                    graph.add_edge(first, second);
                    adjacent[first][second] = adjacent[second][first] = 1;
                }
            }
        }

        auto result = m1une::graph::biconnected_components(graph);
        std::vector<int> actual;
        for (const std::vector<int>& component : result.components) {
            int mask = 0;
            for (int vertex : component) mask |= 1 << vertex;
            actual.push_back(mask);
        }
        std::sort(actual.begin(), actual.end());
        assert(actual == brute_components(adjacent));

        std::vector<int> edge_seen(graph.edge_count(), 0);
        for (int component = 0; component < result.component_count(); component++) {
            for (int edge_id : result.edge_components[component]) {
                assert(result.component_of_edge[edge_id] == component);
                edge_seen[edge_id]++;
            }
        }
        for (int count : edge_seen) assert(count == 1);
    }
}

void parallel_and_inactive_test() {
    m1une::graph::Graph<> graph(4);
    int first = graph.add_edge(0, 1);
    int second = graph.add_edge(0, 1);
    int erased = graph.add_edge(1, 2);
    graph.erase_edge(erased);

    auto result = m1une::graph::biconnected_components(graph);
    assert(result.component_count() == 3);
    assert(result.component_of_edge[first] == result.component_of_edge[second]);
    assert(result.component_of_edge[erased] == -1);
    assert(!result.is_articulation(0));
    assert(!result.is_articulation(1));
    assert(result.vertex_components[2].size() == 1);
    assert(result.vertex_components[3].size() == 1);
}
#endif

}  // namespace

int main() {
    m1une::utilities::FastInput fast_input;
    m1une::utilities::FastOutput fast_output;

#ifndef NDEBUG
    randomized_test();
    parallel_and_inactive_test();
#endif
    int vertex_count, edge_count;
    fast_input >> vertex_count >> edge_count;
    m1une::graph::Graph<> graph(vertex_count);
    for (int i = 0; i < edge_count; i++) {
        int first, second;
        fast_input >> first >> second;
        graph.add_edge(first, second);
    }

    auto result = m1une::graph::biconnected_components(graph);
#ifndef NDEBUG
    m1une::graph::VertexRemovalConnectivity index(m1une::graph::block_cut_tree(result));
    for (int u = 0; u < vertex_count; ++u) {
        for (auto e : graph[u]) {
            if (vertex_count < 3) continue;
            int x = 0;
            while (x == u || x == e.to) ++x;
            assert(index.connected_without_vertex(u, e.to, x));
        }
    }
#endif
    fast_output << result.component_count() << '\n';
    for (const std::vector<int>& component : result.components) {
        fast_output << component.size();
        for (int vertex : component) fast_output << ' ' << vertex;
        fast_output << '\n';
    }
}
