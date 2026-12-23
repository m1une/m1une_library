#ifndef M1UNE_GRAPH_TREE_DECOMPOSITION_WIDTH_2_HPP
#define M1UNE_GRAPH_TREE_DECOMPOSITION_WIDTH_2_HPP 1

#include <algorithm>
#include <optional>
#include <set>
#include <vector>

#include "graph.hpp"

namespace m1une::graph {

struct TreeDecompositionWidth2 {
    int width = -1;
    int root = -1;
    std::vector<std::vector<int>> bags;
    std::vector<int> parent;
    std::vector<int> elimination_order;

    Graph<> tree() const {
        Graph<> result(int(bags.size()));
        for (int v : elimination_order) {
            if (parent[v] != -1) result.add_edge(v, parent[v]);
        }
        return result;
    }
};

// Each bag is indexed by the original vertex eliminated at that step.
template <class T>
std::optional<TreeDecompositionWidth2> tree_decomposition_width_2(const Graph<T>& g) {
    const int n = g.size();
    std::vector<std::set<int>> adj(n);
    std::vector<int> leaves, pairs;
    for (int v = 0; v < n; ++v) {
        for (const auto& e : g[v]) {
            if (e.alive && e.to != v) adj[v].insert(e.to);
        }
        if (adj[v].size() < 2) leaves.push_back(v);
        else if (adj[v].size() == 2) pairs.push_back(v);
    }
    TreeDecompositionWidth2 result;
    result.bags.resize(n);
    result.elimination_order.reserve(n);
    std::vector<int> rank(n);
    // Peel leaves first so a forest gets its optimal width of at most one.
    while (!leaves.empty() || !pairs.empty()) {
        auto& ready = leaves.empty() ? pairs : leaves;
        const int v = ready.back();
        ready.pop_back();
        if (!result.bags[v].empty()) continue;  // A queued pair became a leaf.
        rank[v] = int(result.elimination_order.size());
        result.elimination_order.push_back(v);
        auto& bag = result.bags[v];
        bag.reserve(adj[v].size() + 1);
        bag.push_back(v);
        bag.insert(bag.end(), adj[v].begin(), adj[v].end());
        result.width = std::max(result.width, int(adj[v].size()));

        // Suppressing a degree-two vertex is an edge contraction. A new
        // edge offsets both degree decreases, so no new vertex is ready.
        bool added = false;
        if (bag.size() == 3) {
            added = adj[bag[1]].insert(bag[2]).second;
            if (added) adj[bag[2]].insert(bag[1]);
        }
        for (int u : adj[v]) {
            adj[u].erase(v);
            if (!added) {
                if (adj[u].size() == 2) pairs.push_back(u);
                else if (adj[u].size() == 1) leaves.push_back(u);
            }
        }
        adj[v].clear();
    }
    if (int(result.elimination_order.size()) != n) return std::nullopt;
    if (!n) return result;

    // Remaining neighbors form a clique. The first of them eliminated
    // later has a bag containing the entire separator.
    result.root = result.elimination_order.back();
    result.parent.resize(n, -1);
    for (int v : result.elimination_order) {
        if (v == result.root) continue;
        int p = result.root;  // Connect roots of disjoint components.
        for (int u : result.bags[v]) {
            if (u != v && rank[u] < rank[p]) p = u;
        }
        result.parent[v] = p;
    }
    return result;
}

}  // namespace m1une::graph

#endif  // M1UNE_GRAPH_TREE_DECOMPOSITION_WIDTH_2_HPP
