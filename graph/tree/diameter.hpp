#ifndef M1UNE_TREE_DIAMETER_HPP
#define M1UNE_TREE_DIAMETER_HPP 1

#include <algorithm>
#include <vector>

#include "../graph.hpp"

namespace m1une {
namespace tree {

template <class T = int>
struct TreeDiameter {
    T cost;
    int edge_count;
    int from;
    int to;
    std::vector<int> vertices;
    std::vector<int> edge_ids;

    bool empty() const {
        return vertices.empty();
    }
};

template <class T>
TreeDiameter<T> tree_diameter(const m1une::graph::Graph<T>& g) {
    int n = g.size();
    TreeDiameter<T> best;
    best.cost = T(0);
    best.edge_count = 0;
    best.from = -1;
    best.to = -1;
    if (n == 0) return best;

    // Each component gets two sweeps. Reuse the same storage across components.
    std::vector<char> seen(n, 0);
    std::vector<T> dist(n, T(0));
    std::vector<int> parent(n), parent_edge(n), stack;
    auto farthest = [&](int source, char sweep) {
        int far = source;
        stack.push_back(source);
        seen[source] = sweep;
        dist[source] = T(0);
        parent[source] = -1;
        while (!stack.empty()) {
            int v = stack.back();
            stack.pop_back();
            if (dist[far] < dist[v]) far = v;
            for (const auto& e : g[v]) {
                if (!e.alive || seen[e.to] == sweep) continue;
                seen[e.to] = sweep;
                dist[e.to] = dist[v] + e.cost;
                parent[e.to] = v;
                parent_edge[e.to] = e.id;
                stack.push_back(e.to);
            }
        }
        return far;
    };
    for (int start = 0; start < n; start++) {
        if (seen[start]) continue;
        int a = farthest(start, 1);
        int b = farthest(a, 2);
        T cost = dist[b];
        if (best.from != -1 && !(best.cost < cost)) continue;

        best.cost = cost;
        best.from = a;
        best.to = b;
        best.vertices.clear();
        best.edge_ids.clear();
        for (int v = b; v != -1; v = parent[v]) {
            best.vertices.push_back(v);
            if (v != a) best.edge_ids.push_back(parent_edge[v]);
        }
        std::reverse(best.vertices.begin(), best.vertices.end());
        std::reverse(best.edge_ids.begin(), best.edge_ids.end());
        best.edge_count = int(best.edge_ids.size());
    }

    return best;
}

}  // namespace tree
}  // namespace m1une

#endif  // M1UNE_TREE_DIAMETER_HPP
