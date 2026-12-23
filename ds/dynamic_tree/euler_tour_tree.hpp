#ifndef M1UNE_EULER_TOUR_TREE_HPP
#define M1UNE_EULER_TOUR_TREE_HPP 1

#include <cassert>
#include <concepts>
#include <limits>
#include <map>
#include <utility>
#include <vector>

#include "../../acted_monoid/concept.hpp"

namespace m1une::ds {

// Each tree is a cyclic tour with one marker per vertex and two per edge.
// Only vertex markers carry values. Subtree operations take (parent, vertex).
template <m1une::acted_monoid::IsActedMonoid ActedMonoid>
struct EulerTourTree {
    using T = typename ActedMonoid::value_type;
    using F = typename ActedMonoid::operator_type;

    static_assert([] {
        if constexpr (requires { ActedMonoid::commutative; }) return bool(ActedMonoid::commutative);
        return true;
    }(), "EulerTourTree requires a commutative value monoid");
    static_assert(!requires(F f) { ActedMonoid::op_shift(f, 0LL); },
                  "EulerTourTree requires position-independent actions");

   private:
    struct Node {
        int child[2] = {};
        int parent = 0;
        int count = 0;
        T prod = ActedMonoid::id();
        F lazy = ActedMonoid::op_id();
        bool pending = false;
    };

    // 0 is the empty sequence. Vertex v has marker v + 1.
    std::vector<Node> _nodes;
    std::vector<T> _values;
    std::vector<int> _path, _free;
    // For u < v, the two markers are _edges[{u, v}] and its successor.
    std::map<std::pair<int, int>, int> _edges;

    void init(int n) {
        assert(0 <= n && n <= std::numeric_limits<int>::max() / 3);
        _nodes.reserve(n == 0 ? 1 : 3 * n - 1);
        _nodes.resize(n + 1);
        _values.reserve(n);
    }

    void init_vertex(const T& value) {
        _values.push_back(value);
        Node& node = _nodes[size()];
        node.count = 1;
        node.prod = value;
    }

    template <class U>
    static T make_value(const U& value, int i) {
        if constexpr (std::same_as<U, T>) return value;
        else if constexpr (requires { ActedMonoid::make(value); }) return ActedMonoid::make(value);
        else if constexpr (requires { ActedMonoid::make(value, i); }) return ActedMonoid::make(value, i);
        else return static_cast<T>(value);
    }

    int marker(int v) const {
        assert(0 <= v && v < size());
        return v + 1;
    }

    void pull(int x) {
        Node& t = _nodes[x];
        const Node& l = _nodes[t.child[0]];
        const Node& r = _nodes[t.child[1]];
        t.count = l.count + r.count + (x <= size());
        t.prod = ActedMonoid::op(l.prod, r.prod);
        if (x <= size()) t.prod = ActedMonoid::op(t.prod, _values[x - 1]);
    }

    void apply_all(int x, const F& f) {
        Node& t = _nodes[x];
        if (!t.count) return;
        t.prod = ActedMonoid::mapping(f, t.prod);
        if (x <= size()) _values[x - 1] = ActedMonoid::mapping(f, _values[x - 1]);
        if (!t.child[0] && !t.child[1]) return;
        t.lazy = t.pending ? ActedMonoid::op_comp(f, t.lazy) : f;
        t.pending = true;
    }

    void push(int x) {
        Node& t = _nodes[x];
        if (!t.pending) return;
        apply_all(t.child[0], t.lazy);
        apply_all(t.child[1], t.lazy);
        t.pending = false;
    }

    void attach(int x, int dir, int child) {
        _nodes[x].child[dir] = child;
        if (child) _nodes[child].parent = x;
    }

    int detach(int x, int dir) {
        const int child = _nodes[x].child[dir];
        if (child) {
            _nodes[child].parent = 0;
            _nodes[x].child[dir] = 0;
            pull(x);
        }
        return child;
    }

    int side(int x) const {
        return _nodes[_nodes[x].parent].child[1] == x;
    }

    void rotate(int x) {
        const int y = _nodes[x].parent, z = _nodes[y].parent;
        const int dir = side(x);
        if (z) attach(z, side(y), x);
        else _nodes[x].parent = 0;
        attach(y, dir, _nodes[x].child[dir ^ 1]);
        attach(x, dir ^ 1, y);
        pull(y);
        pull(x);
    }

    void splay(int x) {
        _path.clear();
        for (int y = x; y; y = _nodes[y].parent) _path.push_back(y);
        for (auto it = _path.rbegin(); it != _path.rend(); ++it) push(*it);
        while (int y = _nodes[x].parent) {
            if (_nodes[y].parent) rotate(side(x) == side(y) ? y : x);
            rotate(x);
        }
    }

    // Move the prefix before x to the end. Lazy actions never change order.
    int make_first(int x) {
        splay(x);
        const int prefix = detach(x, 0);
        if (!prefix) return x;
        int last = x;
        while (_nodes[last].child[1]) last = _nodes[last].child[1];
        splay(last);
        attach(last, 1, prefix);
        pull(last);
        return last;
    }

    static std::pair<int, int> key(int u, int v) {
        if (u > v) std::swap(u, v);
        return {u, v};
    }

    int allocate_edge() {
        if (_free.empty()) {
            const int x = int(_nodes.size());
            _nodes.resize(x + 2);
            return x;
        }
        const int x = _free.back();
        _free.pop_back();
        return x;
    }

    // Start at parent -> v and splay v -> parent. Its left child now
    // contains exactly the v side, plus the weightless opening marker.
    int expose(int parent, int v) {
        const auto it = _edges.find(key(parent, v));
        assert(it != _edges.end());
        const int x = it->second;
        make_first(x + (parent > v));
        const int y = x + (parent < v);
        splay(y);
        return y;
    }

   public:
    explicit EulerTourTree(int n, const T& value = ActedMonoid::id()) {
        init(n);
        for (int v = 0; v < n; ++v) init_vertex(value);
    }

    template <class U>
    explicit EulerTourTree(const std::vector<U>& values) {
        assert(values.size() <= std::numeric_limits<int>::max() / 3);
        init(int(values.size()));
        for (int v = 0; v < int(values.size()); ++v) init_vertex(make_value(values[v], v));
    }

    int size() const { return int(_values.size()); }
    bool empty() const { return _values.empty(); }
    int edge_count() const { return int(_edges.size()); }

    bool connected(int u, int v) {
        const int x = marker(u), y = marker(v);
        if (x == y) return true;
        splay(x);
        splay(y);
        return _nodes[x].parent != 0;
    }

    bool same(int u, int v) { return connected(u, v); }

    bool link(int u, int v) {
        if (connected(u, v)) return false;
        const int a = make_first(marker(u)), b = make_first(marker(v));
        const int first = allocate_edge();
        _edges.emplace(key(u, v), first);
        const int x = first + (u > v), y = first + (u < v);
        // Concatenate tour(u), u -> v, tour(v), v -> u.
        attach(x, 0, a);
        attach(x, 1, b);
        pull(x);
        attach(y, 0, x);
        pull(y);
        return true;
    }

    bool cut(int u, int v) {
        assert(0 <= u && u < size() && 0 <= v && v < size());
        const auto it = _edges.find(key(u, v));
        if (it == _edges.end()) return false;
        // Split [x, one side, y, other side] and recycle both edge markers.
        const int x = it->second, y = x + 1;
        make_first(x);
        splay(y);
        detach(y, 1);
        detach(y, 0);
        splay(x);
        detach(x, 1);
        _edges.erase(it);
        _free.push_back(x);
        return true;
    }

    T get(int v) {
        splay(marker(v));
        return _values[v];
    }

    void set(int v, const T& value) {
        const int x = marker(v);
        splay(x);
        _values[v] = value;
        pull(x);
    }

    template <class U>
    requires (!std::same_as<U, T>)
    void set(int v, const U& value) {
        set(v, make_value(value, v));
    }

    void apply(int v, const F& f) {
        const int x = marker(v);
        splay(x);
        _values[v] = ActedMonoid::mapping(f, _values[v]);
        pull(x);
    }

    int component_size(int v) {
        const int x = marker(v);
        splay(x);
        return _nodes[x].count;
    }

    T component_prod(int v) {
        const int x = marker(v);
        splay(x);
        return _nodes[x].prod;
    }

    void component_apply(int v, const F& f) {
        const int x = marker(v);
        splay(x);
        apply_all(x, f);
    }

    int subtree_size(int parent, int v) {
        const int y = expose(parent, v);
        return _nodes[_nodes[y].child[0]].count;
    }

    T subtree_prod(int parent, int v) {
        const int y = expose(parent, v);
        return _nodes[_nodes[y].child[0]].prod;
    }

    void subtree_apply(int parent, int v, const F& f) {
        const int y = expose(parent, v);
        apply_all(_nodes[y].child[0], f);
        pull(y);
    }
};

}  // namespace m1une::ds

#endif  // M1UNE_EULER_TOUR_TREE_HPP
