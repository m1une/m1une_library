#ifndef M1UNE_GRAPH_TREE_PATH_ADD_HPP
#define M1UNE_GRAPH_TREE_PATH_ADD_HPP 1

#include <algorithm>
#include <cassert>
#include <vector>

#include "../../ds/detail/fenwick_value.hpp"
#include "lca.hpp"

namespace m1une::tree {

// Path updates are constant time. Collect all results in one bottom-up pass.
template <class T, class EdgeCost = int, bool EdgeValues = false>
class TreePathAdd {
    using Cell = typename m1une::ds::detail::FenwickValue<T>::type;
    Lca<EdgeCost> _lca;
    std::vector<Cell> _diff;

   public:
    explicit TreePathAdd(const m1une::graph::Graph<EdgeCost>& graph, int root = 0)
        : _lca(graph, root), _diff(graph.size()) {
        assert(graph.edge_count() == (size() ? size() - 1 : 0));
        assert(int(_lca.order.size()) == size());
    }

    int size() const { return _lca.size(); }
    const Lca<EdgeCost>& lca_data() const { return _lca; }

    void add_path(int u, int v, const T& delta) {
        int w = _lca.lca(u, v);
        _diff[u] += Cell(delta);
        _diff[v] += Cell(delta);
        _diff[w] -= Cell(delta);
        if constexpr (EdgeValues) _diff[w] -= Cell(delta);
        else if (_lca.parent[w] != -1) _diff[_lca.parent[w]] -= Cell(delta);
    }

    std::vector<T> values() const {
        auto d = _diff;
        std::vector<T> result(size() - int(EdgeValues && size() != 0));
        for (auto it = _lca.order.rbegin(); it != _lca.order.rend(); ++it) {
            int v = *it, p = _lca.parent[v];
            if (p != -1) d[p] += d[v];
            if constexpr (EdgeValues) {
                if (p != -1) result[_lca.parent_edge[v]] = T(d[v]);
            } else {
                result[v] = T(d[v]);
            }
        }
        return result;
    }

    void clear() { std::fill(_diff.begin(), _diff.end(), Cell{}); }
};

template <class T, class EdgeCost = int>
using TreeEdgePathAdd = TreePathAdd<T, EdgeCost, true>;

}  // namespace m1une::tree

#endif  // M1UNE_GRAPH_TREE_PATH_ADD_HPP
