#define PROBLEM "https://judge.yosupo.jp/problem/counting_eulerian_circuits"

#include "../../graph/counting_eulerian_circuits.hpp"
#include "../../utilities/fast_io.hpp"
#include "../../math/modint.hpp"

#include <algorithm>
#include <cassert>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

using mint = m1une::math::modint998244353;
using m1une::graph::count_eulerian_circuits;
using m1une::graph::Graph;

void test_small() {
    assert(count_eulerian_circuits<mint>(Graph<>(0)) == 1);
    std::mt19937 rng(19);
    for (int trial = 0; trial < 300; ++trial) {
        int n = 1 + rng() % 5, m = 1 + rng() % 8;
        Graph<> g(n);
        g.erase_edge(g.add_directed_edge(0, n - 1));
        std::vector<std::pair<int, int>> edges;
        for (int i = 0; i < m; i++) {
            int u = rng() % n, v = rng() % n;
            g.add_directed_edge(u, v, int(rng() % 10));
            edges.emplace_back(u, v);
        }
        std::vector<int> order(m);
        std::iota(order.begin(), order.end(), 0);
        int expected = 0;
        do {
            bool valid = true;
            for (int i = 0; i < m; i++) {
                valid &= edges[order[i]].second == edges[order[(i + 1) % m]].first;
            }
            expected += valid;
        } while (std::next_permutation(order.begin() + 1, order.end()));
        assert(count_eulerian_circuits<mint>(g) == mint(expected));
    }
}

int main() {
    test_small();
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int n, m;
    in >> n >> m;
    Graph<> g(n);
    while (m--) {
        int u, v;
        in >> u >> v;
        g.add_directed_edge(u, v);
    }
    out << count_eulerian_circuits<mint>(g).val() << '\n';
}
