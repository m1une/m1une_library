#ifndef M1UNE_GRAPH_COUNTING_EULERIAN_CIRCUITS_HPP
#define M1UNE_GRAPH_COUNTING_EULERIAN_CIRCUITS_HPP 1

#include <utility>
#include <vector>

#include "matrix_tree_theorem.hpp"

namespace m1une {
namespace graph {

// Directed, edge-labelled circuits up to cyclic shift. Edge costs are ignored.
template <class Field, class Weight>
Field count_eulerian_circuits(const Graph<Weight>& graph) {
    matrix_tree_detail::assert_edge_incidence(graph, 1);
    const int n = graph.size();
    std::vector<int> in(n), out(n), index(n, -1);
    for (int v = 0; v < n; v++) {
        for (const auto& edge : graph[v]) {
            if (!edge.alive) continue;
            out[v]++;
            in[edge.to]++;
        }
    }

    // BEST theorem. Only vertices incident to live edges belong in the minor.
    int size = 0;
    Field ways(1);
    for (int v = 0; v < n; v++) {
        if (in[v] != out[v]) return Field(0);
        if (out[v] == 0) continue;
        index[v] = size++;
        for (int i = 2; i < out[v]; i++) ways *= Field(i);
    }
    if (size <= 1) return ways;

    matrix::Matrix<Field> minor(size - 1, size - 1);
    for (int v = 0; v < n; v++) {
        for (const auto& edge : graph[v]) {
            if (!edge.alive) continue;
            matrix_tree_detail::add_arc(minor, index[v], index[edge.to], 0, Field(1));
        }
    }
    return ways * matrix::determinant(std::move(minor));
}

}  // namespace graph
}  // namespace m1une

#endif  // M1UNE_GRAPH_COUNTING_EULERIAN_CIRCUITS_HPP
