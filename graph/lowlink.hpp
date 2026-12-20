#ifndef M1UNE_GRAPH_LOWLINK_HPP
#define M1UNE_GRAPH_LOWLINK_HPP 1

#include <algorithm>
#include <vector>

#include "graph.hpp"

namespace m1une {
namespace graph {

template <class T>
struct LowLinkResult {
    std::vector<int> ord;
    std::vector<int> low;
    std::vector<int> articulation;
    std::vector<Edge<T>> bridges;
    std::vector<int> bridge_ids;
};

template <class T>
LowLinkResult<T> lowlink(const Graph<T>& g) {
    int n = g.size();
    LowLinkResult<T> result;
    result.ord.assign(n, -1);
    result.low.assign(n, -1);
    int now = 0;

    struct Frame {
        int vertex, parent_edge, next, children;
    };
    std::vector<Frame> stack;
    std::vector<char> articulation(n), bridge(g.edge_count());
    for (int root = 0; root < n; ++root) {
        if (result.ord[root] != -1) continue;
        result.ord[root] = result.low[root] = now++;
        stack.push_back({root, -1, 0, 0});
        while (!stack.empty()) {
            auto& frame = stack.back();
            const int v = frame.vertex;
            if (frame.next < int(g[v].size())) {
                const auto& e = g[v][frame.next++];
                if (!e.alive || e.id == frame.parent_edge) continue;
                const int to = e.to;
                if (result.ord[to] == -1) {
                    ++frame.children;
                    result.ord[to] = result.low[to] = now++;
                    stack.push_back({to, e.id, 0, 0});
                } else {
                    result.low[v] = std::min(result.low[v], result.ord[to]);
                }
                continue;
            }

            if (v == root) articulation[v] = frame.children >= 2;
            stack.pop_back();
            if (stack.empty()) continue;
            const auto& parent = stack.back();
            const int p = parent.vertex;
            result.low[p] = std::min(result.low[p], result.low[v]);
            if (p != root && result.ord[p] <= result.low[v]) articulation[p] = true;
            if (result.ord[p] < result.low[v]) {
                const auto& edge = g[p][parent.next - 1];
                result.bridges.push_back(edge);
                bridge[edge.id] = true;
            }
        }
    }
    for (int v = 0; v < n; ++v) {
        if (articulation[v]) result.articulation.push_back(v);
    }
    for (int id = 0; id < g.edge_count(); ++id) {
        if (bridge[id]) result.bridge_ids.push_back(id);
    }
    return result;
}

}  // namespace graph
}  // namespace m1une

#endif  // M1UNE_GRAPH_LOWLINK_HPP
