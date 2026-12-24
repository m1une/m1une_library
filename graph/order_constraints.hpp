#ifndef M1UNE_GRAPH_ORDER_CONSTRAINTS_HPP
#define M1UNE_GRAPH_ORDER_CONSTRAINTS_HPP 1

#include <algorithm>
#include <cassert>
#include <optional>
#include <vector>

#include "scc.hpp"

namespace m1une::graph {

// Each active edge u -> v encodes x[u] + cost <= x[v], with cost 0 or 1.
// Return the componentwise least nonnegative integer solution, if it exists.
inline std::optional<std::vector<int>> solve_order_constraints(const Graph<int>& g) {
    const auto scc = strongly_connected_components(g);
    std::vector<int> lower(scc.count), answer(g.size());
    // Components are already topologically ordered. No condensed graph needed.
    for (int c = 0; c < scc.count; ++c) {
        for (int u : scc.groups[c]) {
            answer[u] = lower[c];
            for (const auto& e : g[u]) {
                if (!e.alive) continue;
                assert(e.cost == 0 || e.cost == 1);
                const int d = scc.comp[e.to];
                if (c == d) {
                    if (e.cost == 1) return std::nullopt;
                } else {
                    lower[d] = std::max(lower[d], lower[c] + e.cost);
                }
            }
        }
    }
    return answer;
}

}  // namespace m1une::graph

#endif  // M1UNE_GRAPH_ORDER_CONSTRAINTS_HPP
