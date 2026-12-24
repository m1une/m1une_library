#ifndef M1UNE_GRAPH_TREE_PATH_ORDER_STATISTICS_HPP
#define M1UNE_GRAPH_TREE_PATH_ORDER_STATISTICS_HPP 1

#include <algorithm>
#include <array>
#include <cassert>
#include <optional>
#include <vector>

#include "../../ds/detail/persistent_point_index.hpp"
#include "lca.hpp"

namespace m1une::tree {

// A histogram for each root-to-vertex path. Four roots describe any path.
template <class T, class EdgeCost = int>
class TreePathOrderStatistics {
    using Roots = std::array<int, 4>;
    Lca<EdgeCost> _lca;
    std::vector<T> _keys;
    std::vector<int> _roots;
    m1une::ds::detail::PersistentPointIndex _tree;

    int rank(const T& x) const {
        return int(std::lower_bound(_keys.begin(), _keys.end(), x) - _keys.begin());
    }

    Roots path(int u, int v) const {
        int w = _lca.lca(u, v), p = _lca.parent[w];
        return {_roots[u], _roots[v], _roots[w], p == -1 ? 0 : _roots[p]};
    }

    int count(const Roots& r) const {
        return (_tree[r[0]].value - _tree[r[2]].value) +
               (_tree[r[1]].value - _tree[r[3]].value);
    }

    Roots left(Roots r) const {
        for (int& id : r) id = _tree[id].left;
        return r;
    }

    void right(Roots& r) const {
        for (int& id : r) id = _tree[id].right;
    }

    int prefix(Roots r, int end) const {
        int l = 0, h = int(_keys.size()), result = 0;
        while (l < end) {
            if (h <= end) return result + count(r);
            int mid = l + (h - l) / 2;
            if (end <= mid) {
                r = left(r);
                h = mid;
            } else {
                result += count(left(r));
                right(r);
                l = mid;
            }
        }
        return result;
    }

    T select(Roots r, int k) const {
        assert(0 <= k && k < count(r));
        int l = 0, h = int(_keys.size());
        while (h - l > 1) {
            int mid = l + (h - l) / 2;
            Roots a = left(r);
            int c = count(a);
            if (k < c) {
                h = mid;
                r = a;
            } else {
                l = mid;
                k -= c;
                right(r);
            }
        }
        return _keys[l];
    }

   public:
    explicit TreePathOrderStatistics(const m1une::graph::Graph<EdgeCost>& graph,
                                     const std::vector<T>& values, int root = 0)
        : _lca(graph, root), _keys(values), _roots(graph.size()) {
        assert(graph.edge_count() == (size() ? size() - 1 : 0));
        assert(int(values.size()) == size() && int(_lca.order.size()) == size());
        std::sort(_keys.begin(), _keys.end());
        _keys.erase(std::unique(_keys.begin(), _keys.end(), [](const T& a, const T& b) {
            return !(a < b) && !(b < a);
        }), _keys.end());
        for (int v : _lca.order) {
            int p = _lca.parent[v];
            _roots[v] = _tree.update(p == -1 ? 0 : _roots[p], 0, int(_keys.size()),
                                     rank(values[v]), [](int x) { return x + 1; },
                                     [](int x, int y) { return x + y; });
        }
    }

    int size() const { return _lca.size(); }
    const Lca<EdgeCost>& lca_data() const { return _lca; }

    T kth_smallest(int u, int v, int k) const { return select(path(u, v), k); }
    T kth_largest(int u, int v, int k) const {
        Roots r = path(u, v);
        assert(0 <= k && k < count(r));
        return select(r, count(r) - 1 - k);
    }

    int range_freq(int u, int v, const T& upper) const {
        return prefix(path(u, v), rank(upper));
    }
    int range_freq(int u, int v, const T& lower, const T& upper) const {
        assert(!(upper < lower));
        Roots r = path(u, v);
        return prefix(r, rank(upper)) - prefix(r, rank(lower));
    }

    std::optional<T> prev_value(int u, int v, const T& upper) const {
        Roots r = path(u, v);
        int k = prefix(r, rank(upper));
        if (!k) return std::nullopt;
        return select(r, k - 1);
    }
    std::optional<T> next_value(int u, int v, const T& lower) const {
        Roots r = path(u, v);
        int k = prefix(r, rank(lower));
        if (k == count(r)) return std::nullopt;
        return select(r, k);
    }
};

}  // namespace m1une::tree

#endif  // M1UNE_GRAPH_TREE_PATH_ORDER_STATISTICS_HPP
