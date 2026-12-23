#ifndef M1UNE_TREE_PATH_PRODUCT_HPP
#define M1UNE_TREE_PATH_PRODUCT_HPP 1

#include <cassert>
#include <type_traits>
#include <utility>
#include <vector>

#include "../../ds/segtree/segtree.hpp"
#include "../../monoid/bidirectional.hpp"
#include "heavy_light_decomposition.hpp"

namespace m1une::tree {

template <m1une::monoid::IsMonoid Monoid, class EdgeCost = int, bool EdgeValues = false>
class TreePathProduct {
   public:
    using value_type = typename Monoid::value_type;

   private:
    using Both = m1une::monoid::Bidirectional<Monoid>;
    // No reverse aggregate is needed for a commutative monoid.
    using Stored = std::conditional_t<Both::commutative, Monoid, Both>;
    using Node = typename Stored::value_type;
    HeavyLightDecomposition<EdgeCost> _hld;
    std::vector<int> _edge_pos;
    m1une::ds::Segtree<Stored> _tree;

    static Node make(const value_type& value) {
        if constexpr (Both::commutative) return value;
        else return Both::make(value);
    }

    int position(int i) const {
        assert(0 <= i && i < size());
        if constexpr (EdgeValues) return _edge_pos[i];
        else return _hld.tin[i];
    }

    static value_type read(Node node, bool reversed) {
        if constexpr (Both::commutative) return node;
        else return reversed ? std::move(node.backward) : std::move(node.forward);
    }

    template <class F>
    std::pair<int, int> search_path(int u, int v, F& f) const {
        value_type prefix = Monoid::id();
        assert(f(prefix));
        int length = 0, failure = -1;
        _hld.for_each_path(u, v, [&](int l, int r, bool reversed) {
            if (failure != -1) return;
            auto next = Monoid::op(prefix, read(_tree.prod(l, r), reversed));
            if (f(next)) {
                prefix = std::move(next);
                length += r - l;
                return;
            }
            // The predicate is monotone only along this path. Restrict even
            // speculative products to this chain segment.
            auto fits = [&](const Node& node) {
                return f(Monoid::op(prefix, read(node, reversed)));
            };
            const int pos = reversed ? _tree.min_left(l, r, fits) - 1
                                     : _tree.max_right(l, r, fits);
            length += reversed ? r - 1 - pos : pos - l;
            failure = _hld.order[pos];
            if constexpr (EdgeValues) failure = _hld.parent_edge[failure];
        }, EdgeValues);
        return {length, failure};
    }

   public:
    explicit TreePathProduct(const m1une::graph::Graph<EdgeCost>& graph,
                             const std::vector<value_type>& values, int root = 0)
        : _hld(graph, root) {
        const int n = graph.size();
        assert(graph.edge_count() == (n ? n - 1 : 0));
        assert(int(_hld.order.size()) == n);
        if constexpr (EdgeValues) {
            _edge_pos.resize(graph.edge_count());
            for (int v : _hld.order) {
                if (v != root) _edge_pos[_hld.parent_edge[v]] = _hld.tin[v];
            }
        }
        assert(int(values.size()) == size());
        std::vector<Node> base(n, Stored::id());
        for (int i = 0; i < size(); ++i) base[position(i)] = make(values[i]);
        _tree = m1une::ds::Segtree<Stored>(std::move(base));
    }

    int size() const { return EdgeValues ? int(_edge_pos.size()) : _hld.size(); }
    const HeavyLightDecomposition<EdgeCost>& hld() const { return _hld; }
    void set(int i, const value_type& value) { _tree.set(position(i), make(value)); }
    value_type get(int i) const { return read(_tree.get(position(i)), false); }

    // Append segments in traversal order without allocating a segment list.
    value_type prod(int u, int v) const {
        value_type result = Monoid::id();
        _hld.for_each_path(u, v, [&](int l, int r, bool reversed) {
            result = Monoid::op(result, read(_tree.prod(l, r), reversed));
        }, EdgeValues);
        return result;
    }

    // f must accept the identity and be monotone on prefixes from u to v.
    template <class F>
    int max_prefix(int u, int v, F f) const {
        return search_path(u, v, f).first;
    }

    // Original vertex or edge ID, or -1 if the entire path is accepted.
    template <class F>
    int first_false(int u, int v, F f) const {
        return search_path(u, v, f).second;
    }

    value_type subtree_prod(int v) const {
        const auto [l, r] = _hld.subtree_range(v, EdgeValues);
        return read(_tree.prod(l, r), false);
    }

    value_type subtree_prod(int v, int root) const {
        auto [a, b] = _hld.subtree_ranges(v, root, EdgeValues);
        auto result = read(_tree.prod(a.first, a.second), false);
        if (b.first == b.second) return result;
        return Monoid::op(result, read(_tree.prod(b.first, b.second), false));
    }
};

template <m1une::monoid::IsMonoid Monoid, class EdgeCost = int>
using TreeEdgePathProduct = TreePathProduct<Monoid, EdgeCost, true>;

}  // namespace m1une::tree

#endif  // M1UNE_TREE_PATH_PRODUCT_HPP
