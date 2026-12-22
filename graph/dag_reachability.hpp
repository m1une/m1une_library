#ifndef M1UNE_GRAPH_DAG_REACHABILITY_HPP
#define M1UNE_GRAPH_DAG_REACHABILITY_HPP 1

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <optional>
#include <utility>
#include <vector>

#include "../utilities/dynamic_bitset.hpp"
#include "graph.hpp"
#include "topological_sort.hpp"

namespace m1une {
namespace graph {

struct DagReachability {
    std::vector<utilities::DynamicBitset> reachable_vertices;
    std::vector<int> topological_order;

    int size() const {
        return int(reachable_vertices.size());
    }

    bool reachable(int from, int to) const {
        assert(0 <= from && from < size());
        assert(0 <= to && to < size());
        return reachable_vertices[from].test(to);
    }
};

template <class T>
std::optional<DagReachability> dag_reachability(const Graph<T>& g) {
    const int n = g.size();
    auto order = topological_sort(g);
    if (!order) return std::nullopt;

    DagReachability result;
    result.reachable_vertices.assign(n, utilities::DynamicBitset(n));
    result.topological_order = *order;
    for (int i = n - 1; i >= 0; i--) {
        int v = (*order)[i];
        result.reachable_vertices[v].set(v);
        for (const auto& e : g[v]) {
            if (e.alive) result.reachable_vertices[v] |= result.reachable_vertices[e.to];
        }
    }
    return result;
}

// Answer only the requested pairs. Each bit represents one distinct
// endpoint, propagated forward from sources or backward from targets.
template <class T>
std::optional<std::vector<char>> offline_dag_reachability(
    const Graph<T>& g, const std::vector<std::pair<int, int>>& queries
) {
    auto order = topological_sort(g);
    if (!order) return std::nullopt;
    if (queries.empty()) return std::vector<char>{};

    const int n = g.size();
    assert(queries.size() <= std::size_t(std::numeric_limits<int>::max()));
    std::vector<int> head(n, 0);
    int sources = 0, targets = 0;
    for (auto [from, to] : queries) {
        assert(0 <= from && from < n && 0 <= to && to < n);
        if (!(head[from] & 1)) ++sources;
        if (!(head[to] & 2)) ++targets;
        head[from] |= 1;
        head[to] |= 2;
    }
    const bool backward = targets < sources;
    if (backward) std::reverse(order->begin(), order->end());

    // Group by the smaller endpoint set and visit each query just once.
    std::fill(head.begin(), head.end(), -1);
    std::vector<int> next(queries.size()), endpoints;
    endpoints.reserve(std::min(sources, targets));
    for (int id = 0; id < int(queries.size()); ++id) {
        const int v = backward ? queries[id].second : queries[id].first;
        if (head[v] == -1) endpoints.push_back(v);
        next[id] = head[v];
        head[v] = id;
    }

    std::vector<char> answers(queries.size());
    std::vector<std::uint64_t> bits(n);
    for (std::size_t start = 0; start < endpoints.size(); start += 64) {
        const std::size_t count = std::min<std::size_t>(64, endpoints.size() - start);
        std::fill(bits.begin(), bits.end(), 0);
        for (std::size_t i = 0; i < count; ++i) {
            bits[endpoints[start + i]] = std::uint64_t(1) << i;
        }
        for (int v : *order) {
            if (!backward && !bits[v]) continue;
            for (const auto& e : g[v]) {
                if (!e.alive) continue;
                if (backward) bits[v] |= bits[e.to];
                else bits[e.to] |= bits[v];
            }
        }
        for (std::size_t i = 0; i < count; ++i) {
            for (int id = head[endpoints[start + i]]; id != -1; id = next[id]) {
                const int v = backward ? queries[id].first : queries[id].second;
                answers[id] = char((bits[v] >> i) & 1);
            }
        }
    }
    return answers;
}

template <class T>
struct DagTransitiveReductionResult {
    Graph<T> graph;
    std::vector<int> original_edge_ids;
};

template <class T>
std::optional<DagTransitiveReductionResult<T>> dag_transitive_reduction(const Graph<T>& g) {
    auto reachability = dag_reachability(g);
    if (!reachability) return std::nullopt;

    const int n = g.size();
    std::vector<int> position(n);
    for (int i = 0; i < n; i++) position[reachability->topological_order[i]] = i;

    std::vector<char> kept(g.edge_count(), false);
    for (int v = 0; v < n; v++) {
        std::vector<const Edge<T>*> outgoing;
        outgoing.reserve(g[v].size());
        for (const auto& e : g[v]) {
            if (e.alive) outgoing.push_back(&e);
        }
        std::stable_sort(outgoing.begin(), outgoing.end(), [&](const auto* lhs, const auto* rhs) {
            return position[lhs->to] < position[rhs->to];
        });

        utilities::DynamicBitset covered(n);
        for (const auto* e : outgoing) {
            if (covered.test(e->to)) continue;
            kept[e->id] = true;
            covered |= reachability->reachable_vertices[e->to];
        }
    }

    DagTransitiveReductionResult<T> result;
    result.graph = Graph<T>(n);
    for (int v = 0; v < n; v++) {
        for (const auto& e : g[v]) {
            if (!e.alive || !kept[e.id]) continue;
            result.graph.add_directed_edge(e.from, e.to, e.cost);
            result.original_edge_ids.push_back(e.id);
        }
    }
    return result;
}

}  // namespace graph
}  // namespace m1une

#endif  // M1UNE_GRAPH_DAG_REACHABILITY_HPP
