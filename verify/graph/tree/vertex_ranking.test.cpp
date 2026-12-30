#define PROBLEM "https://judge.yosupo.jp/problem/tree_diameter"

#include "../../../graph/tree/vertex_ranking.hpp"
#include "../../../graph/tree/lca.hpp"
#include "../../../utilities/fast_io.hpp"

#include <algorithm>
#include <bit>
#include <cassert>
#include <random>
#include <utility>
#include <vector>

using m1une::graph::Graph;
using m1une::tree::VertexRanking;
using Mode = VertexRanking::Mode;

// Find the component of the lowest set bit in an induced subgraph.
int component(int mask, const std::vector<int>& adj) {
    int reached = 0, todo = mask & -mask;
    while (todo) {
        int v = std::countr_zero(unsigned(todo));
        reached |= 1 << v;
        todo = (todo | adj[v]) & mask & ~reached;
    }
    return reached;
}

void check(const Graph<>& g) {
    int n = g.size();
    std::vector<int> adj(n);
    for (int v = 0; v < n; ++v) {
        for (auto e : g[v]) if (e.alive) adj[v] |= 1 << e.to;
    }
    // Try every possible first separator to compute the minimum height.
    std::vector<int> best(1 << n, n);
    best[0] = 0;
    for (int s = 1; s < 1 << n; ++s) {
        int t = component(s, adj);
        if (t != s) {
            best[s] = std::max(best[t], best[s ^ t]);
            continue;
        }
        for (int v = 0; v < n; ++v) {
            if (s >> v & 1) best[s] = std::min(best[s], 1 + best[s ^ (1 << v)]);
        }
    }
    const auto label = m1une::tree::subtree_xor_labels(g);
    VertexRanking tree;
    for (Mode mode : {Mode::SubtreeXor, Mode::MinimumHeight}) {
        tree.build(g, mode);
        assert(tree.size() == n && tree.empty() == (n == 0));
        assert(tree.root() == (n ? tree.order.front() : -1));
        assert(tree.height() <= int(std::bit_width(unsigned(n))));
        if (mode == Mode::MinimumHeight) assert(tree.height() == best.back());
        std::vector<int> seen(n), roots;
        int height = 0;
        for (int v : tree.order) {
            assert(!seen[v]);
            seen[v] = 1;
            int p = tree.parent[v];
            if (p < 0) roots.push_back(v);
            else assert(seen[p] && tree.rank[p] > tree.rank[v]);
            assert(tree.depth[v] == (p < 0 ? 0 : tree.depth[p] + 1));
            height = std::max(height, tree.depth[v] + 1);
            if (mode == Mode::SubtreeXor) {
                assert(tree.rank[v] == int(std::bit_width(unsigned(label[v]))) - 1);
            }
        }
        assert(int(tree.order.size()) == n && tree.roots == roots && tree.height() == height);

        // Rebuild by removing the unique maximum in each connected set.
        auto verify = [&](auto&& self, int mask, int p) -> void {
            while (mask) {
                int part = component(mask, adj);
                mask ^= part;
                int c = -1;
                for (int v = 0; v < n; ++v) {
                    if ((part >> v & 1) && (c < 0 || tree.rank[v] > tree.rank[c])) c = v;
                }
                assert(tree.parent[c] == p);
                for (int v = 0; v < n; ++v) {
                    if ((part >> v & 1) && v != c) assert(tree.rank[v] < tree.rank[c]);
                }
                self(self, part ^ (1 << c), c);
            }
        };
        verify(verify, (1 << n) - 1, -1);
        if (mode == Mode::SubtreeXor && roots.size() == 1) {
            m1une::tree::Lca lca(g);
            VertexRanking reused(lca);
            assert(reused.rank == tree.rank && reused.parent == tree.parent);
        }
    }
}

void test_small() {
    Graph<> path(8);
    for (int i = 1; i < 8; ++i) path.add_edge(i - 1, i);
    const std::vector<int> expected = {15, 1, 3, 1, 7, 1, 3, 1};
    assert(m1une::tree::subtree_xor_labels(path) == expected);
    check(path);
    std::mt19937 rng(9431);
    for (int trial = 0; trial < 400; ++trial) {
        int n = trial % 12;
        Graph<> g(n);
        for (int i = 1; i < n; ++i) {
            int edge = g.add_edge(i, trial % 5 ? rng() % i : 0);
            if (trial % 2 && rng() % 4 == 0) g.erase_edge(edge);
        }
        check(g);
    }
}

int main() {
    test_small();
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int n;
    if (!in.read(n)) return 0;
    Graph<long long> g(n);
    for (int i = 1; i < n; ++i) {
        int u = 0, v = 0;
        long long w = 0;
        in.read(u, v, w);
        g.add_edge(u, v, w);
    }

    // For each separator, combine two different branches of its component.
    const VertexRanking ranking(g, Mode::MinimumHeight);
    struct State { int v, p; long long dist; };
    std::vector<State> stack;
    int a = 0, b = 0;
    long long best = 0;
    for (int c = 0; c < n; ++c) {
        std::pair<long long, int> longest{0, c};
        for (auto e : g[c]) {
            if (ranking.rank[e.to] >= ranking.rank[c]) continue;
            std::pair<long long, int> branch{e.cost, e.to};
            stack.push_back({e.to, c, e.cost});
            while (!stack.empty()) {
                auto [v, p, dist] = stack.back();
                stack.pop_back();
                branch = std::max(branch, std::pair(dist, v));
                for (auto f : g[v]) {
                    if (f.to == p || ranking.rank[f.to] >= ranking.rank[c]) continue;
                    stack.push_back({f.to, v, dist + f.cost});
                }
            }
            if (longest.first + branch.first > best) {
                best = longest.first + branch.first;
                a = longest.second;
                b = branch.second;
            }
            longest = std::max(longest, branch);
        }
    }
    std::vector<int> parent(n, -1), order = {b};
    for (int i = 0; i < n; ++i) {
        int u = order[i];
        for (auto e : g[u]) if (e.to != parent[u]) {
            parent[e.to] = u;
            order.push_back(e.to);
        }
    }
    std::vector<int> path;
    for (int v = a; v != -1; v = parent[v]) path.push_back(v);
    out.println(best, path.size());
    for (int v : path) out << v << ' ';
    out << '\n';
}
