#ifndef M1UNE_GRAPH_TREE_ACTIVE_VERTICES_HPP
#define M1UNE_GRAPH_TREE_ACTIVE_VERTICES_HPP 1

#include <algorithm>
#include <cassert>
#include <iterator>
#include <limits>
#include <optional>
#include <set>
#include <utility>
#include <vector>

#include "centroid_decomposition.hpp"
#include "lca.hpp"

namespace m1une::tree {

namespace detail {
template <class T>
void check_active_tree(const m1une::graph::Graph<T>& g, const Lca<T>& lca) {
    assert(g.edge_count() == (g.size() ? g.size() - 1 : 0));
    assert(int(lca.order.size()) == g.size());
    (void)g;
    (void)lca;
}
}  // namespace detail

// The diameter of a union is attained by two of the four input endpoints.
template <class T = int>
class ActiveTreeDiameter {
   public:
    struct Diameter {
        int from = -1, to = -1;
        T cost{};
    };

   private:
    Lca<T> _lca;
    std::vector<Diameter> _seg;
    int _count = 0;

    Diameter merge(const Diameter& a, const Diameter& b) const {
        if (a.from == -1) return b;
        if (b.from == -1) return a;
        Diameter best = a.cost < b.cost ? b : a;
        for (int u : {a.from, a.to}) {
            for (int v : {b.from, b.to}) {
                T d = _lca.dist_cost(u, v);
                if (best.cost < d || best.from == best.to) best = {u, v, d};
                if (b.from == b.to) break;
            }
            if (a.from == a.to) break;
        }
        return best;
    }

    bool set_active(int v, bool active) {
        if (contains(v) == active) return false;
        _count += active ? 1 : -1;
        int i = _lca.size() + v;
        _seg[i] = active ? Diameter{v, v, T{}} : Diameter{};
        while ((i >>= 1) > 0) _seg[i] = merge(_seg[i * 2], _seg[i * 2 + 1]);
        return true;
    }

   public:
    explicit ActiveTreeDiameter(const m1une::graph::Graph<T>& g)
        : _lca(g), _seg(2 * g.size()) {
        detail::check_active_tree(g, _lca);
    }

    int size() const { return _count; }
    bool contains(int v) const {
        assert(0 <= v && v < _lca.size());
        return _seg[_lca.size() + v].from != -1;
    }
    bool insert(int v) { return set_active(v, true); }
    bool erase(int v) { return set_active(v, false); }

    std::optional<Diameter> diameter() const {
        if (!_count) return std::nullopt;
        return _seg[1];
    }

    std::optional<std::pair<T, int>> farthest(int v) const {
        assert(0 <= v && v < _lca.size());
        if (!_count) return std::nullopt;
        const auto& d = _seg[1];
        T x = _lca.dist_cost(v, d.from), y = _lca.dist_cost(v, d.to);
        if (x < y) return std::pair{y, d.to};
        return std::pair{x, d.from};
    }
};

// Each centroid has a min-heap for its decomposition subtree. An active
// vertex records one heap position for each ancestor, indexed by depth.
template <class T = int>
class NearestActiveVertex {
    using Entry = std::pair<T, int>;
    Lca<T> _lca;
    std::vector<int> _parent, _depth;
    std::vector<std::vector<Entry>> _heap;
    std::vector<std::vector<int>> _position;
    int _count = 0;

    void place(int c, int i, const Entry& x) {
        _heap[c][i] = x;
        _position[x.second][_depth[c]] = i;
    }

    void repair(int c, int i, const Entry& x) {
        auto& heap = _heap[c];
        if (i && x < heap[(i - 1) / 2]) {
            do {
                int p = (i - 1) / 2;
                place(c, i, heap[p]);
                i = p;
            } while (i && x < heap[(i - 1) / 2]);
        } else {
            while (i < int(heap.size()) / 2) {
                int child = 2 * i + 1;
                if (child + 1 < int(heap.size()) && heap[child + 1] < heap[child]) ++child;
                if (!(heap[child] < x)) break;
                place(c, i, heap[child]);
                i = child;
            }
        }
        place(c, i, x);
    }

   public:
    explicit NearestActiveVertex(const m1une::graph::Graph<T>& g)
        : _lca(g), _heap(g.size()), _position(g.size()) {
        detail::check_active_tree(g, _lca);
        CentroidDecomposition<T> cd(g);
        _parent = std::move(cd.parent);
        _depth = std::move(cd.depth);
    }

    int size() const { return _count; }
    bool contains(int v) const {
        assert(0 <= v && v < _lca.size());
        return !_position[v].empty();
    }

    bool insert(int v) {
        if (contains(v)) return false;
        _position[v].resize(_depth[v] + 1);
        ++_count;
        for (int c = v; c != -1; c = _parent[c]) {
            auto& heap = _heap[c];
            heap.emplace_back();
            repair(c, int(heap.size()) - 1, Entry{_lca.dist_cost(c, v), v});
        }
        return true;
    }

    bool erase(int v) {
        if (!contains(v)) return false;
        for (int c = v; c != -1; c = _parent[c]) {
            int i = _position[v][_depth[c]];
            auto& heap = _heap[c];
            Entry last = heap.back();
            heap.pop_back();
            if (i < int(heap.size())) repair(c, i, last);
        }
        _position[v].clear();
        --_count;
        return true;
    }

    std::optional<std::pair<T, int>> nearest(int v) const {
        assert(0 <= v && v < _lca.size());
        std::optional<Entry> best;
        for (int c = v; c != -1; c = _parent[c]) {
            if (_heap[c].empty()) continue;
            // A detour via c may overflow. Use the actual distance instead.
            int u = _heap[c].front().second;
            Entry candidate{_lca.dist_cost(u, v), u};
            if (!best || candidate < *best) best = candidate;
        }
        return best;
    }
};

// Sum distances to marked vertices. Each query counts a vertex at the first
// shared centroid, subtracting the branch containing the query vertex.
template <class T = int, class Sum = long long>
class ActiveTreeDistanceSum {
    Lca<T> _lca;
    std::vector<int> _parent, _count;
    std::vector<Sum> _sum, _to_parent;
    std::vector<char> _active;
    Sum _pairs{};
    int _size = 0;

    bool set_active(int v, bool active) {
        if (contains(v) == active) return false;
        int delta = active ? 1 : -1;
        _active[v] = active;
        _size += delta;
        int skip = 0;
        Sum excluded{};
        for (int c = v, child = -1; c != -1; child = c, c = _parent[c]) {
            Sum d = _lca.dist_cost(c, v);
            Sum contribution = (_sum[c] - excluded) + d * (_count[c] - skip);
            if (active) _pairs += contribution;
            else _pairs -= contribution;
            if (child != -1) {
                if (active) _to_parent[child] += d;
                else _to_parent[child] -= d;
            }
            // Carry the pre-update totals to the next ancestor.
            skip = _count[c];
            excluded = _to_parent[c];
            _count[c] += delta;
            if (active) _sum[c] += d;
            else _sum[c] -= d;
        }
        return true;
    }

   public:
    explicit ActiveTreeDistanceSum(const m1une::graph::Graph<T>& g)
        : _lca(g), _parent(CentroidDecomposition<T>(g).parent), _count(g.size()),
          _sum(g.size()), _to_parent(g.size()), _active(g.size()) {
        detail::check_active_tree(g, _lca);
    }

    int size() const { return _size; }
    bool contains(int v) const {
        assert(0 <= v && v < _lca.size());
        return _active[v];
    }
    bool insert(int v) { return set_active(v, true); }
    bool erase(int v) { return set_active(v, false); }
    Sum pair_sum() const { return _pairs; }

    Sum sum(int v) const {
        assert(0 <= v && v < _lca.size());
        Sum result{};
        for (int c = v, child = -1; c != -1; child = c, c = _parent[c]) {
            int k = _count[c] - (child == -1 ? 0 : _count[child]);
            result += _sum[c] - (child == -1 ? Sum{} : _to_parent[child]);
            result += Sum(_lca.dist_cost(c, v)) * k;
        }
        return result;
    }
};

// In cyclic preorder, the path between the two neighbors contains the
// attachment point of the new vertex to the old spanning subtree.
template <class T = int>
class ActiveSteinerTree {
    Lca<T> _lca;
    std::set<int> _order;
    T _weight{};

    T extra(int v, std::set<int>::const_iterator next) const {
        if (_order.empty()) return T{};
        if (next == _order.end()) next = _order.begin();
        auto prev = std::prev(next == _order.begin() ? _order.end() : next);
        int x = _lca.project(_lca.order[*prev], _lca.order[*next], v);
        return _lca.dist_cost(v, x);
    }

   public:
    explicit ActiveSteinerTree(const m1une::graph::Graph<T>& g) : _lca(g) {
        detail::check_active_tree(g, _lca);
    }

    int size() const { return int(_order.size()); }
    T weight() const { return _weight; }
    bool contains(int v) const {
        assert(0 <= v && v < _lca.size());
        return _order.contains(_lca.tin[v]);
    }

    bool insert(int v) {
        assert(0 <= v && v < _lca.size());
        int i = _lca.tin[v];
        auto it = _order.lower_bound(i);
        if (it != _order.end() && *it == i) return false;
        _weight += extra(v, it);
        _order.insert(it, i);
        return true;
    }

    bool erase(int v) {
        assert(0 <= v && v < _lca.size());
        auto it = _order.find(_lca.tin[v]);
        if (it == _order.end()) return false;
        _weight -= extra(v, _order.erase(it));
        return true;
    }
};

}  // namespace m1une::tree

#endif  // M1UNE_GRAPH_TREE_ACTIVE_VERTICES_HPP
