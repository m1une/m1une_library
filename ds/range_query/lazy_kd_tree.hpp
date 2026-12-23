#ifndef M1UNE_DS_RANGE_QUERY_LAZY_KD_TREE_HPP
#define M1UNE_DS_RANGE_QUERY_LAZY_KD_TREE_HPP 1

#include <algorithm>
#include <array>
#include <cassert>
#include <concepts>
#include <cstddef>
#include <limits>
#include <numeric>
#include <vector>

#include "../../acted_monoid/concept.hpp"

namespace m1une::ds {

// Register coordinates once. Only active points participate in box operations.
template <m1une::acted_monoid::IsActedMonoid AM, class Coord = int, std::size_t K = 2>
class LazyKdTree {
   public:
    using point_type = std::array<Coord, K>;
    using T = typename AM::value_type;
    using F = typename AM::operator_type;

   private:
    static_assert(K > 0);
    static_assert([] {
        if constexpr (requires { AM::commutative; }) return bool(AM::commutative);
        return true;
    }(), "LazyKdTree requires a commutative value monoid");
    static_assert(!requires(F f) { AM::op_shift(f, 0LL); },
                  "LazyKdTree requires position-independent actions");

    struct Aggregate {
        T value = AM::id();
        int count = 0;
    };

    // Preorder numbering puts the left child immediately after its parent.
    struct Node {
        point_type lo, hi;
        Aggregate data;
        int parent = -1, right = -1;
        F lazy = AM::op_id();
        bool pending = false;
    };
    std::vector<Node> _nodes;
    std::vector<int> _leaf;

    template <class U>
    static T make(const U& x, int i) {
        if constexpr (std::same_as<T, U>) return x;
        else if constexpr (requires { AM::make(x); }) return AM::make(x);
        else if constexpr (requires { AM::make(x, i); }) return AM::make(x, i);
        else return static_cast<T>(x);
    }

    static Aggregate combine(const Aggregate& a, const Aggregate& b) {
        return {AM::op(a.value, b.value), a.count + b.count};
    }

    void pull(int t) {
        _nodes[t].data = combine(_nodes[t + 1].data, _nodes[_nodes[t].right].data);
    }

    template <class U>
    void build(int t, int l, int r, std::size_t axis, std::vector<int>& ids,
               const std::vector<point_type>& points, const std::vector<U>& values) {
        Node& node = _nodes[t];
        if (r - l == 1) {
            const int i = ids[l];
            _leaf[i] = t;
            node.lo = node.hi = points[i];
            if (i < int(values.size())) node.data = {make(values[i], i), 1};
            return;
        }
        const int mid = l + (r - l) / 2;
        std::nth_element(ids.begin() + l, ids.begin() + mid, ids.begin() + r, [&](int i, int j) {
            const auto& a = points[i][axis];
            const auto& b = points[j][axis];
            return a < b || (!(b < a) && i < j);
        });
        node.right = t + 2 * (mid - l);
        Node& left = _nodes[t + 1];
        Node& right = _nodes[node.right];
        left.parent = right.parent = t;
        build(t + 1, l, mid, (axis + 1) % K, ids, points, values);
        build(node.right, mid, r, (axis + 1) % K, ids, points, values);
        for (std::size_t j = 0; j < K; ++j) {
            node.lo[j] = std::min(left.lo[j], right.lo[j]);
            node.hi[j] = std::max(left.hi[j], right.hi[j]);
        }
        pull(t);
    }

    void apply_all(int t, const F& f) {
        Node& node = _nodes[t];
        if (!node.data.count) return;
        node.data.value = AM::mapping(f, node.data.value);
        if (node.right != -1) {
            node.lazy = node.pending ? AM::op_comp(f, node.lazy) : f;
            node.pending = true;
        }
    }

    void push(int t) {
        Node& node = _nodes[t];
        if (!node.pending) return;
        apply_all(t + 1, node.lazy);
        apply_all(node.right, node.lazy);
        node.pending = false;
    }

    void replace(int t, const Aggregate& data) {
        // Push before activation so past updates cannot reach the new point.
        int v = 0;
        while (v != t) {
            push(v);
            v = t < _nodes[v].right ? v + 1 : _nodes[v].right;
        }
        _nodes[t].data = data;
        for (v = _nodes[t].parent; v != -1; v = _nodes[v].parent) pull(v);
    }

    enum class Cover { None, Partial, Full };

    static Cover cover(const Node& node, const point_type& l, const point_type& r) {
        if (!node.data.count) return Cover::None;
        bool full = true;
        for (std::size_t j = 0; j < K; ++j) {
            if (node.hi[j] < l[j] || !(node.lo[j] < r[j])) return Cover::None;
            if (node.lo[j] < l[j] || !(node.hi[j] < r[j])) full = false;
        }
        return full ? Cover::Full : Cover::Partial;
    }

    void update(int t, const point_type& l, const point_type& r, const F& f) {
        const Cover c = cover(_nodes[t], l, r);
        if (c == Cover::None) return;
        if (c == Cover::Full) return apply_all(t, f);
        push(t);
        update(t + 1, l, r, f);
        update(_nodes[t].right, l, r, f);
        pull(t);
    }

    Aggregate query(int t, const point_type& l, const point_type& r) const {
        const Node& node = _nodes[t];
        const Cover c = cover(node, l, r);
        if (c == Cover::None) return {};
        if (c == Cover::Full) return node.data;
        auto result = combine(query(t + 1, l, r), query(node.right, l, r));
        // A pending parent action is newer than the actions below it.
        if (node.pending && result.count) result.value = AM::mapping(node.lazy, result.value);
        return result;
    }

    bool empty_box(const point_type& l, const point_type& r) const {
        bool skip = empty();
        for (std::size_t j = 0; j < K; ++j) {
            assert(!(r[j] < l[j]));
            if (!(l[j] < r[j])) skip = true;
        }
        return skip;
    }

    int leaf(int i) const {
        assert(0 <= i && i < size());
        return _leaf[i];
    }

   public:
    template <class U = T>
    explicit LazyKdTree(const std::vector<point_type>& points, const std::vector<U>& values = {}) {
        assert(points.size() <= std::numeric_limits<int>::max() / 2);
        assert(values.size() <= points.size());
        _leaf.resize(points.size());
        if (empty()) return;
        _nodes.resize(2 * size() - 1);
        std::vector<int> ids(size());
        std::iota(ids.begin(), ids.end(), 0);
        build(0, 0, size(), 0, ids, points, values);
    }

    int size() const { return int(_leaf.size()); }
    bool empty() const { return _leaf.empty(); }
    int active_count() const { return empty() ? 0 : _nodes[0].data.count; }
    bool active(int i) const { return _nodes[leaf(i)].data.count != 0; }

    template <class U = T>
    void set(int i, const U& value) {
        replace(leaf(i), {make(value, i), 1});
    }

    void erase(int i) { replace(leaf(i), {}); }

    T get(int i) const {
        const int t = leaf(i);
        if (!_nodes[t].data.count) return AM::id();
        T value = _nodes[t].data.value;
        for (int v = _nodes[t].parent; v != -1; v = _nodes[v].parent) {
            if (_nodes[v].pending) value = AM::mapping(_nodes[v].lazy, value);
        }
        return value;
    }

    void apply(const point_type& l, const point_type& r, const F& f) {
        if (!empty_box(l, r)) update(0, l, r, f);
    }

    T prod(const point_type& l, const point_type& r) const {
        return empty_box(l, r) ? AM::id() : query(0, l, r).value;
    }
};

}  // namespace m1une::ds

#endif  // M1UNE_DS_RANGE_QUERY_LAZY_KD_TREE_HPP
