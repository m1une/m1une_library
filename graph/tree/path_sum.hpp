#ifndef M1UNE_TREE_PATH_SUM_HPP
#define M1UNE_TREE_PATH_SUM_HPP 1

#include <cassert>
#include <type_traits>
#include <vector>

#include "../../ds/range_query/fenwick_tree.hpp"
#include "lca.hpp"

namespace m1une::tree {

// A vertex contributes to the root path of exactly its preorder subtree.
template <class T, class EdgeCost = int, bool EdgeValues = false>
class TreePathSum {
    using Cell = typename m1une::ds::detail::FenwickValue<T>::type;
    Lca<EdgeCost> _lca;
    std::vector<Cell> _values;
    m1une::ds::FenwickTree<Cell> _diff;

    // In edge mode an update is attached to the deeper endpoint.
    struct NoIndex {};
    [[no_unique_address]] std::conditional_t<EdgeValues, std::vector<int>, NoIndex> _child;

    int vertex(int id) const {
        assert(0 <= id && id < int(_values.size()));
        if constexpr (EdgeValues) return _child[id];
        return id;
    }

    Cell prefix(int v) const { return _diff.sum(_lca.tin[v] + 1); }

    void update(int id, Cell delta) {
        int v = vertex(id);
        _values[id] += delta;
        _diff.add(_lca.tin[v], delta);
        if (_lca.tout[v] < size()) _diff.add(_lca.tout[v], Cell{} - delta);
    }

   public:
    explicit TreePathSum(const m1une::graph::Graph<EdgeCost>& graph,
                         const std::vector<T>& values, int root = 0)
        : _lca(graph, root), _values(values.begin(), values.end()) {
        const int n = graph.size();
        assert(graph.edge_count() == (n ? n - 1 : 0));
        assert(int(_lca.order.size()) == n);
        assert(int(values.size()) == (EdgeValues ? graph.edge_count() : n));
        if constexpr (EdgeValues) {
            _child.resize(graph.edge_count());
            for (int v = 0; v < n; ++v) {
                if (v != root) _child[_lca.parent_edge[v]] = v;
            }
        }
        std::vector<Cell> diff(n);
        for (int id = 0; id < int(values.size()); ++id) {
            int v = vertex(id);
            diff[_lca.tin[v]] += _values[id];
            if (_lca.tout[v] < n) diff[_lca.tout[v]] -= _values[id];
        }
        _diff = m1une::ds::FenwickTree<Cell>(diff);
    }

    int size() const { return _lca.size(); }
    const Lca<EdgeCost>& lca_data() const { return _lca; }

    T get(int v) const {
        assert(0 <= v && v < int(_values.size()));
        return T(_values[v]);
    }

    void add(int v, const T& delta) {
        assert(0 <= v && v < int(_values.size()));
        update(v, Cell(delta));
    }

    void set(int v, const T& value) {
        assert(0 <= v && v < int(_values.size()));
        update(v, Cell(value) - _values[v]);
    }

    T sum(int v) const {
        assert(0 <= v && v < size());
        return T(prefix(v));
    }

    T sum(int u, int v) const {
        const int w = _lca.lca(u, v);
        const Cell common = prefix(w);
        Cell result = (prefix(u) - common) + (prefix(v) - common);
        if constexpr (!EdgeValues) result += _values[w];
        return T(result);
    }
};

template <class T, class EdgeCost = int>
using TreeEdgePathSum = TreePathSum<T, EdgeCost, true>;

}  // namespace m1une::tree

#endif  // M1UNE_TREE_PATH_SUM_HPP
