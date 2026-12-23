#ifndef M1UNE_TREE_LAZY_PATH_PRODUCT_HPP
#define M1UNE_TREE_LAZY_PATH_PRODUCT_HPP 1

#include <cassert>
#include <concepts>
#include <type_traits>
#include <utility>
#include <vector>

#include "../../ds/segtree/lazy_segtree.hpp"
#include "../../monoid/bidirectional.hpp"
#include "detail/path_search.hpp"
#include "heavy_light_decomposition.hpp"

namespace m1une::tree {

template <m1une::acted_monoid::IsActedMonoid AM, class EdgeCost = int, bool EdgeValues = false>
class LazyTreePathProduct {
   public:
    using value_type = typename AM::value_type;
    using operator_type = typename AM::operator_type;

   private:
    using F = operator_type;
    static constexpr bool shifted = requires(F f) { AM::op_shift(f, 0LL); };
    static_assert(!shifted || requires(F f) { AM::op_reverse(f, 1LL); },
                  "position-dependent path actions require op_reverse");

    struct Both : m1une::monoid::Bidirectional<AM> {
        using value_type = typename m1une::monoid::Bidirectional<AM>::value_type;
        using operator_type = F;
        static F op_id() { return AM::op_id(); }
        static F op_comp(const F& f, const F& g) { return AM::op_comp(f, g); }
        static F op_shift(const F& f, long long i) requires shifted {
            return AM::op_shift(f, i);
        }
        static value_type mapping(const F& f, const value_type& x) {
            if constexpr (shifted) {
                const auto len = [&] {
                    if constexpr (requires { AM::size(x.forward); }) return AM::size(x.forward);
                    else return x.forward.size;
                }();
                return {AM::mapping(f, x.forward), AM::mapping(AM::op_reverse(f, len), x.backward)};
            } else {
                return {AM::mapping(f, x.forward), AM::mapping(f, x.backward)};
            }
        }
    };

    using Stored = std::conditional_t<Both::commutative, AM, Both>;
    using Node = typename Stored::value_type;
    HeavyLightDecomposition<EdgeCost> _hld;
    std::vector<int> _edge_pos;
    m1une::ds::LazySegtree<Stored> _tree;

    int position(int i) const {
        assert(0 <= i && i < size());
        if constexpr (EdgeValues) return _edge_pos[i];
        else return _hld.tin[i];
    }

    template <class U>
    static Node make(const U& x, int i) {
        value_type value = [&]() -> value_type {
            if constexpr (std::same_as<U, value_type>) return x;
            else if constexpr (requires { AM::make(x); }) return AM::make(x);
            else if constexpr (requires { AM::make(x, i); }) return AM::make(x, i);
            else return static_cast<value_type>(x);
        }();
        if constexpr (Both::commutative) return value;
        else return Both::make(value);
    }

    static value_type read(Node node, bool reversed = false) {
        if constexpr (Both::commutative) return node;
        else return reversed ? std::move(node.backward) : std::move(node.forward);
    }

    // Offsets follow the requested traversal, even across chain boundaries.
    void apply_segment(int l, int r, bool reversed, const F& f, int offset) {
        if (l == r) return;
        if constexpr (shifted) {
            F tag = AM::op_shift(f, offset);
            if (reversed) tag = AM::op_reverse(tag, r - l);
            _tree.apply(l, r, tag);
        } else {
            _tree.apply(l, r, f);
        }
    }

   public:
    template <class U = value_type>
    explicit LazyTreePathProduct(const m1une::graph::Graph<EdgeCost>& graph,
                                 const std::vector<U>& values, int root = 0)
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
        for (int i = 0; i < size(); ++i) base[position(i)] = make(values[i], i);
        _tree = m1une::ds::LazySegtree<Stored>(std::move(base));
    }

    int size() const { return EdgeValues ? int(_edge_pos.size()) : _hld.size(); }
    const HeavyLightDecomposition<EdgeCost>& hld() const { return _hld; }

    template <class U = value_type>
    void set(int i, const U& value) {
        _tree.set(position(i), make(value, i));
    }

    value_type get(int i) { return read(_tree.get(position(i))); }
    void apply(int i, const F& f) { _tree.apply(position(i), f); }

    void apply(int u, int v, const F& f) {
        int offset = 0;
        _hld.for_each_path(u, v, [&](int l, int r, bool reversed) {
            apply_segment(l, r, reversed, f, offset);
            offset += r - l;
        }, EdgeValues);
    }

    value_type prod(int u, int v) {
        value_type result = AM::id();
        _hld.for_each_path(u, v, [&](int l, int r, bool reversed) {
            result = AM::op(result, read(_tree.prod(l, r), reversed));
        }, EdgeValues);
        return result;
    }

    template <class Pred>
    int max_prefix(int u, int v, Pred f) {
        return internal::search_path<EdgeValues, AM>(_hld, _tree, u, v, f, read).first;
    }

    template <class Pred>
    int first_false(int u, int v, Pred f) {
        return internal::search_path<EdgeValues, AM>(_hld, _tree, u, v, f, read).second;
    }

    void subtree_apply(int v, const F& f) {
        auto [l, r] = _hld.subtree_range(v, EdgeValues);
        apply_segment(l, r, false, f, 0);
    }

    void subtree_apply(int v, int root, const F& f) {
        int offset = 0;
        for (auto [l, r] : _hld.subtree_ranges(v, root, EdgeValues)) {
            apply_segment(l, r, false, f, offset);
            offset += r - l;
        }
    }

    value_type subtree_prod(int v) {
        auto [l, r] = _hld.subtree_range(v, EdgeValues);
        return read(_tree.prod(l, r));
    }

    value_type subtree_prod(int v, int root) {
        auto [a, b] = _hld.subtree_ranges(v, root, EdgeValues);
        auto result = read(_tree.prod(a.first, a.second));
        if (b.first == b.second) return result;
        return AM::op(result, read(_tree.prod(b.first, b.second)));
    }
};

template <m1une::acted_monoid::IsActedMonoid AM, class EdgeCost = int>
using LazyTreeEdgePathProduct = LazyTreePathProduct<AM, EdgeCost, true>;

}  // namespace m1une::tree

#endif  // M1UNE_TREE_LAZY_PATH_PRODUCT_HPP
