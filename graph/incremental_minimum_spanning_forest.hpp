#ifndef M1UNE_GRAPH_INCREMENTAL_MINIMUM_SPANNING_FOREST_HPP
#define M1UNE_GRAPH_INCREMENTAL_MINIMUM_SPANNING_FOREST_HPP 1

#include <cassert>
#include <limits>
#include <type_traits>
#include <utility>
#include <vector>

#include "../ds/dynamic_tree/path_link_cut_tree.hpp"

namespace m1une {
namespace graph {

template <class T, class Sum = std::common_type_t<T, long long>>
class IncrementalMinimumSpanningForest {
    struct MaxEdge {
        struct value_type {
            T cost{};
            int id = -1;
            int node = -1;
        };

        static value_type id() { return {}; }

        static value_type op(const value_type& a, const value_type& b) {
            if (a.id == -1) return b;
            if (b.id == -1) return a;
            if (a.cost < b.cost) return b;
            if (b.cost < a.cost) return a;
            return a.id < b.id ? b : a;
        }
    };

    int _n;
    int _edge_count = 0;
    Sum _cost{};
    ds::PathLinkCutTree<MaxEdge> _tree;
    std::vector<std::pair<int, int>> _endpoints;

public:
    explicit IncrementalMinimumSpanningForest(int n) : _n(n), _tree(n) {}

    int size() const { return _n; }
    int edge_count() const { return _edge_count; }
    int component_count() const { return _n - int(_endpoints.size()); }
    Sum cost() const { return _cost; }

    // Returns the discarded edge ID (possibly the new edge itself), or -1.
    int add_edge(int u, int v, const T& cost) {
        assert(0 <= u && u < _n && 0 <= v && v < _n);
        assert(_edge_count < std::numeric_limits<int>::max());
        const int id = _edge_count++;
        if (u == v) return id;

        int removed = -1;
        int node;
        if (_tree.connected(u, v)) {
            const auto heaviest = _tree.prod(u, v);
            if (!(cost < heaviest.cost)) return id;
            // Reuse the removed edge node so space depends only on vertex count.
            removed = heaviest.id;
            node = heaviest.node;
            const auto [a, b] = _endpoints[node - _n];
            _tree.cut(a, node);
            _tree.cut(b, node);
            _tree.set(node, {cost, id, node});
            _endpoints[node - _n] = {u, v};
            _cost -= Sum(heaviest.cost);
        } else {
            node = _tree.size();
            _tree.add_vertex({cost, id, node});
            _endpoints.emplace_back(u, v);
        }
        _tree.link(u, node);
        _tree.link(node, v);
        _cost += Sum(cost);
        return removed;
    }
};

}  // namespace graph
}  // namespace m1une

#endif  // M1UNE_GRAPH_INCREMENTAL_MINIMUM_SPANNING_FOREST_HPP
