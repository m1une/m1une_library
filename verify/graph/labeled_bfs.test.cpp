#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/problems/ALDS1_11_C"

#include "../../graph/labeled_bfs.hpp"

#include <cassert>
#include <iostream>
#include <random>

using namespace m1une::graph;

void test() {
    std::mt19937 rng(481);
    for (int trial = 0; trial < 400; ++trial) {
        int n = 1 + rng() % 10, s = rng() % n;
        Graph<> g(n);
        for (int i = rng() % 40; i > 0; --i) {
            int u = rng() % n, v = rng() % n, c = int(rng() % 4) - 2;
            int id = trial % 2 ? g.add_edge(u, v, c) : g.add_directed_edge(u, v, c);
            if (rng() % 7 == 0) g.erase_edge(id);
        }
        auto a = lexicographic_bfs(g, s);
        auto b = alternating_color_bfs(g, s);
        assert(b.dist == alternating_color_distances(g, s));
        auto dist = bfs(g, s).dist;
        assert(a.dist == dist);
        std::vector<std::vector<int>> words(n);
        for (int d = 0; d < n; ++d) {
            for (int u = 0; u < n; ++u) if (dist[u] == d) {
                for (auto e : g[u]) if (e.alive && dist[e.to] == d + 1) {
                    auto z = words[u];
                    z.push_back(e.cost);
                    auto& best = words[e.to];
                    if (best.empty() || z < best) best = z;
                }
            }
        }
        std::vector<std::vector<int>> dp(n, std::vector<int>(5, -1));
        std::vector<std::pair<int, int>> q;
        dp[s][4] = 0;
        q.emplace_back(s, 4);
        for (int i = 0; i < int(q.size()); ++i) {
            auto [u, last] = q[i];
            for (auto e : g[u]) {
                int c = e.cost + 2;
                if (!e.alive || c == last || dp[e.to][c] != -1) continue;
                dp[e.to][c] = dp[u][last] + 1;
                q.emplace_back(e.to, c);
            }
        }
        assert(a.order.size() == std::size_t(n - std::count(dist.begin(), dist.end(), -1)));
        int prev = -1;
        for (int v : a.order) {
            std::vector<int> word;
            for (int u : a.path(v)) if (u != s) word.push_back(a.last_label[u]);
            assert(word == words[v]);
            if (prev != -1 && dist[prev] == dist[v]) {
                assert(words[prev] <= words[v]);
                assert(a.rank[v] == a.rank[prev] + (words[prev] != words[v]));
            } else {
                assert(a.rank[v] == 0 && (prev == -1 || dist[prev] < dist[v]));
            }
            prev = v;
        }
        for (int v = 0; v < n; ++v) {
            int best = -1;
            for (int d : dp[v]) if (d >= 0 && (best == -1 || d < best)) best = d;
            assert(b.dist[v] == best);
            if (best < 0) continue;
            auto path = b.path(v), ids = b.edge_path(v);
            assert(path.front() == s && path.back() == v && int(ids.size()) == best);
            int last = 4;
            for (int i = 0; i < best; ++i) {
                bool found = false;
                for (auto e : g[path[i]]) if (e.id == ids[i] && e.to == path[i + 1]) {
                    assert(e.alive && e.cost != last);
                    last = e.cost;
                    found = true;
                    break;
                }
                assert(found);
            }
        }
    }
}

int main() {
    test();
    int n;
    std::cin >> n;
    Graph<> g(n);
    for (int i = 0; i < n; ++i) {
        int u, k;
        std::cin >> u >> k;
        while (k--) {
            int v;
            std::cin >> v;
            g.add_directed_edge(u - 1, v - 1, v);
        }
    }
    auto d = lexicographic_bfs(g, 0).dist;
    assert(d == alternating_color_distances(g, 0));
    for (int i = 0; i < n; ++i) std::cout << i + 1 << ' ' << d[i] << '\n';
}
