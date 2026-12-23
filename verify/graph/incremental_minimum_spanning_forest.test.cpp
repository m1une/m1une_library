#define PROBLEM "https://judge.yosupo.jp/problem/incremental_minimum_spanning_forest"

#include "../../graph/incremental_minimum_spanning_forest.hpp"
#include "../../utilities/fast_io.hpp"

#include <algorithm>
#include <cassert>
#include <numeric>
#include <random>
#include <tuple>
#include <vector>

using Forest = m1une::graph::IncrementalMinimumSpanningForest<int>;

void test_small() {
    std::mt19937 rng(123);
    for (int trial = 0; trial < 100; trial++) {
        int n = 1 + rng() % 12;
        Forest forest(n);
        std::vector<std::tuple<int, int, int, int>> edges;
        std::vector<int> previous;
        for (int i = 0; i < 60; i++) {
            int u = rng() % n, v = rng() % n, w = int(rng() % 9) - 4;
            int removed = forest.add_edge(u, v, w);
            edges.emplace_back(w, i, u, v);
            std::sort(edges.begin(), edges.end());
            std::vector<int> label(n), used(i + 1);
            std::iota(label.begin(), label.end(), 0);
            int cost = 0, count = n;
            for (auto [weight, id, a, b] : edges) {
                if (label[a] == label[b]) continue;
                int from = label[a], to = label[b];
                std::replace(label.begin(), label.end(), from, to);
                used[id] = 1;
                cost += weight;
                count--;
            }
            previous.push_back(1);
            if (removed != -1) {
                assert(0 <= removed && removed <= i && previous[removed]);
                previous[removed] = 0;
            }
            assert(previous == used);
            assert(forest.cost() == cost && forest.component_count() == count);
            assert(forest.size() == n && forest.edge_count() == i + 1);
        }
    }
}

int main() {
    test_small();
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int n, m;
    in >> n >> m;
    Forest forest(n);
    while (m--) {
        int u, v, w;
        in >> u >> v >> w;
        out << forest.add_edge(u, v, w) << '\n';
    }
}
