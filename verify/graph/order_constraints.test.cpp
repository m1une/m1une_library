#define PROBLEM "https://judge.yosupo.jp/problem/cycle_detection"

#include "../../graph/cycle_detection.hpp"
#include "../../graph/order_constraints.hpp"
#include "../../utilities/fast_io.hpp"

#include <cassert>
#include <optional>
#include <random>
#include <utility>
#include <vector>

using namespace m1une::graph;

// Relax all inequalities from zero. A change in round n implies a positive cycle.
std::optional<std::vector<int>> naive(const Graph<>& g) {
    std::vector<int> x(g.size());
    for (int i = 0; i < g.size(); ++i) {
        bool changed = false;
        for (int u = 0; u < g.size(); ++u) {
            for (const auto& e : g[u]) {
                if (!e.alive || x[e.to] >= x[u] + e.cost) continue;
                x[e.to] = x[u] + e.cost;
                changed = true;
            }
        }
        if (!changed) break;
        if (i + 1 == g.size()) return std::nullopt;
    }
    return x;
}

void check_constraints() {
    Graph<> equal(3);
    equal.add_directed_edge(0, 1, 0);
    equal.add_directed_edge(1, 0, 0);
    equal.add_directed_edge(2, 1, 1);
    const std::vector<int> expected{1, 1, 0};
    assert(solve_order_constraints(equal) == expected);
    int id = equal.add_directed_edge(0, 1, 1);
    assert(!solve_order_constraints(equal));
    equal.set_edge_alive(id, false);
    assert(solve_order_constraints(equal) == expected);
    std::mt19937 rng(291);
    for (int t = 0; t < 1000; ++t) {
        int n = rng() % 18, m = n ? rng() % 50 : 0;
        Graph<> g(n);
        for (int i = 0; i < m; ++i) {
            int u = rng() % n, v = rng() % n;
            if (t % 2 && u > v) std::swap(u, v);
            int edge = g.add_directed_edge(u, v, rng() % 2);
            if (rng() % 4 == 0) g.set_edge_alive(edge, false);
        }
        assert(solve_order_constraints(g) == naive(g));
    }
}

int main() {
    check_constraints();
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int n, m;
    in >> n >> m;
    Graph<> g(n);
    while (m--) {
        int u, v;
        in >> u >> v;
        g.add_directed_edge(u, v, 1);
    }
    if (auto x = solve_order_constraints(g)) {
        for (int u = 0; u < n; ++u) {
            for (const auto& e : g[u]) assert((*x)[u] < (*x)[e.to]);
        }
        out.println(-1);
    } else {
        auto cycle = find_directed_cycle(g);
        assert(!cycle.empty());
        out.println(cycle.edge_ids.size());
        for (int id : cycle.edge_ids) out.println(id);
    }
}
