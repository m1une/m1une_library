#define PROBLEM "https://judge.yosupo.jp/problem/tree_decomposition_width_2"

#include "../../graph/tree_decomposition_width_2.hpp"
#include "../../utilities/fast_io.hpp"

#include <algorithm>
#include <bit>
#include <cassert>
#include <numeric>
#include <random>
#include <string>
#include <vector>

using m1une::graph::Graph;
using m1une::graph::tree_decomposition_width_2;

// Try every elimination order independently and measure its induced width.
int brute(const Graph<>& g) {
    const int n = g.size();
    std::vector<int> order(n), initial(n);
    std::iota(order.begin(), order.end(), 0);
    for (int v = 0; v < n; ++v) {
        for (const auto& e : g[v]) if (e.alive && v != e.to) initial[v] |= 1 << e.to;
    }
    int best = 3;
    do {
        auto adj = initial;
        int width = -1;
        for (int v : order) {
            const int mask = adj[v];
            width = std::max(width, std::popcount(unsigned(mask)));
            if (width >= best) break;
            for (int u = 0; u < n; ++u) {
                if (mask >> u & 1) adj[u] = (adj[u] | mask) & ~(1 << v) & ~(1 << u);
            }
        }
        best = std::min(best, width);
    } while (std::next_permutation(order.begin(), order.end()));
    return best;
}

void check(const Graph<>& g) {
    const int n = g.size(), width = brute(g);
    const auto d = tree_decomposition_width_2(g);
    assert(bool(d) == (width <= 2));
    if (!d) return;
    assert(d->width == width && int(d->bags.size()) == n);
    assert(d->tree().edge_count() == std::max(0, n - 1));
    assert(int(d->elimination_order.size()) == n);
    std::vector<int> pos(n, -1);
    for (int i = 0; i < n; ++i) {
        int v = d->elimination_order[i];
        assert(pos[v] == -1);
        pos[v] = i;
    }
    auto has = [&](int b, int v) {
        const auto& bag = d->bags[b];
        return std::find(bag.begin(), bag.end(), v) != bag.end();
    };
    for (int b = 0; b < n; ++b) {
        int p = d->parent[b];
        assert((p == -1) == (b == d->root));
        if (p != -1) assert(pos[b] < pos[p]);
        assert(has(b, b) && int(d->bags[b].size()) <= width + 1);
        for (int u : d->bags[b]) {
            // Every occurrence of u reaches bag u through bags containing u.
            if (u != b) assert(p != -1 && pos[u] > pos[b] && has(p, u));
        }
        for (const auto& e : g[b]) {
            if (e.alive && pos[b] < pos[e.to]) assert(has(b, e.to));
        }
    }
}

void check_small() {
    Graph<> path(3);
    path.add_edge(0, 2);
    path.add_edge(1, 2);
    check(path);
    std::mt19937 rng(1010);
    for (int n = 0; n <= 6; ++n) {
        for (int trial = 0; trial < 55; ++trial) {
            Graph<> g(n);
            for (int i = 0; i < n; ++i) {
                for (int j = 0; j <= i; ++j) {
                    if (rng() % 5 < unsigned(trial % 6)) g.add_edge(i, j);
                }
            }
            if (n > 1) {
                g.erase_edge(g.add_edge(0, 1));
                if (trial % 2 == 0) g.add_edge(0, 1);
            }
            check(g);
        }
    }
}

int main() {
    check_small();
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    std::string p, tw;
    int n, m;
    if (!in.read(p, tw, n, m)) return 0;
    Graph<> g(n);
    while (m--) {
        int u, v;
        in >> u >> v;
        g.add_edge(u - 1, v - 1);
    }
    const auto d = tree_decomposition_width_2(g);
    if (!d) {
        out.println(-1);
        return 0;
    }
    out.println("s td", n, d->width, n);
    for (int v = 0; v < n; ++v) {
        out << "b " << v + 1;
        for (int u : d->bags[v]) out << ' ' << u + 1;
        out << '\n';
    }
    for (int v = 0; v < n; ++v) {
        if (d->parent[v] != -1) out.println(v + 1, d->parent[v] + 1);
    }
}
