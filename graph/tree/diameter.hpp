#ifndef M1UNE_TREE_DIAMETER_HPP
#define M1UNE_TREE_DIAMETER_HPP 1

#include <algorithm>
#include <cassert>
#include <utility>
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

// For a connected tree with nonnegative integral weights, two distinct
// vertices form a diameter exactly when they belong to different groups.
template <class T>
std::vector<std::vector<int>> tree_diameter_groups(const m1une::graph::Graph<T>& g) {
    std::vector<std::vector<int>> groups;
    if (g.empty()) return groups;
    const auto d = tree_diameter(g);
    if (d.cost == T(0)) {
        for (int v = 0; v < g.size(); ++v) groups.emplace_back(1, v);
        return groups;
    }

    // Collect the vertices at the specified distance in one branch.
    struct State {
        int v, parent;
        T remaining;
    };
    std::vector<State> stack;
    auto collect = [&](int start, int parent, T distance) {
        std::vector<int> ends;
        stack.push_back({start, parent, distance});
        while (!stack.empty()) {
            auto [v, p, rem] = stack.back();
            stack.pop_back();
            if (rem == T(0)) ends.push_back(v);
            for (const auto& e : g[v]) {
                if (!e.alive || e.to == p || rem < e.cost) continue;
                stack.push_back({e.to, v, T(rem - e.cost)});
            }
        }
        if (!ends.empty()) groups.push_back(std::move(ends));
    };

    // Compare the two remaining lengths without doubling any distance.
    T left = T(0);
    for (int i = 0; i < d.edge_count; ++i) {
        const int v = d.vertices[i];
        if (left == d.cost - left) {
            // Zero-weight edges can join multiple vertices at the center.
            std::vector<std::pair<int, int>> center;
            center.emplace_back(v, -1);
            while (!center.empty()) {
                auto [u, p] = center.back();
                center.pop_back();
                for (const auto& e : g[u]) {
                    if (!e.alive || e.to == p) continue;
                    if (e.cost == T(0)) center.emplace_back(e.to, u);
                    else if (e.cost <= left) collect(e.to, u, left - e.cost);
                }
            }
            return groups;
        }
        for (const auto& e : g[v]) {
            if (e.id != d.edge_ids[i]) continue;
            T next = left + e.cost;
            if (d.cost - next < next) {
                // The midpoint lies strictly inside this edge.
                collect(v, e.to, left);
                collect(e.to, v, d.cost - next);
                return groups;
            }
            left = next;
            break;
        }
    }
    assert(false);
    return groups;
}

}  // namespace tree
}  // namespace m1une

#endif  // M1UNE_TREE_DIAMETER_HPP
