#define PROBLEM "https://judge.yosupo.jp/problem/tree_diameter"

#include "../../../utilities/fast_io.hpp"

#include "../../../graph/graph.hpp"
#include "../../../graph/tree/diameter.hpp"

#include <cassert>
#include <limits>
#include <random>

void check_groups() {
    using namespace m1une;
    assert(tree::tree_diameter_groups(graph::Graph<>(0)).empty());
    std::mt19937 rng(482);
    for (int trial = 0; trial < 350; ++trial) {
        int n = 1 + rng() % 28;
        graph::Graph<int> g(n);
        std::vector<std::vector<int>> dist(n, std::vector<int>(n));
        int longest = 0;
        for (int i = 1; i < n; ++i) {
            int p = trial % 3 == 0 ? 0 : int(rng() % i);
            int w = rng() % (1 + trial % 6);
            g.add_edge(p, i, w);
            for (int v = 0; v < i; ++v) {
                dist[v][i] = dist[i][v] = dist[v][p] + w;
                longest = std::max(longest, dist[v][i]);
            }
        }
        g.erase_edge(g.add_edge(0, n - 1, 999));
        auto groups = tree::tree_diameter_groups(g);
        std::vector<int> id(n, -1);
        for (int i = 0; i < int(groups.size()); ++i) {
            assert(!groups[i].empty());
            for (int v : groups[i]) {
                assert(id[v] == -1);
                id[v] = i;
            }
        }
        for (int i = 0; i < n; ++i) {
            assert((id[i] != -1) == (*std::max_element(dist[i].begin(), dist[i].end()) == longest));
            for (int j = 0; j < i; ++j) {
                bool pair = id[i] != -1 && id[j] != -1 && id[i] != id[j];
                assert(pair == (dist[i][j] == longest));
            }
        }
    }
    graph::Graph<long long> g(3);
    g.add_edge(0, 1, std::numeric_limits<long long>::max() - 1);
    g.add_edge(1, 2, 1);
    assert(tree::tree_diameter_groups(g).size() == 2);
}

int main() {
    check_groups();
    m1une::utilities::FastInput fast_input;
    m1une::utilities::FastOutput fast_output;

    int vertex_count;
    fast_input >> vertex_count;
    m1une::graph::Graph<long long> graph(vertex_count);
    for (int i = 0; i + 1 < vertex_count; i++) {
        int first, second;
        long long cost;
        fast_input >> first >> second >> cost;
        graph.add_edge(first, second, cost);
    }

    m1une::tree::TreeDiameter<long long> diameter =
        m1une::tree::tree_diameter(graph);
    auto groups = m1une::tree::tree_diameter_groups(graph);
    int a = -1, b = -1;
    for (int i = 0; i < int(groups.size()); ++i) {
        for (int v : groups[i]) {
            if (v == diameter.from) a = i;
            if (v == diameter.to) b = i;
        }
    }
    assert(a != -1 && b != -1 && (diameter.from == diameter.to || a != b));
    fast_output << diameter.cost << ' ' << diameter.vertices.size() << '\n';
    for (int i = 0; i < int(diameter.vertices.size()); i++) {
        if (i > 0) fast_output << ' ';
        fast_output << diameter.vertices[i];
    }
    fast_output << '\n';
}
