#ifndef M1UNE_DS_RANGE_ADD_FENWICK_TREE_HPP
#define M1UNE_DS_RANGE_ADD_FENWICK_TREE_HPP 1

#include <cassert>
#include <limits>
#include <type_traits>
#include <vector>

#include "fenwick_tree.hpp"

namespace m1une::ds {

template <class T>
class RangeAddFenwickTree {
    using Cell = typename detail::FenwickValue<T>::type;

    // Store the two Fenwick trees together so each endpoint takes one walk.
    struct Node {
        Cell delta{}, moment{};
        Node& operator+=(const Node& other) {
            delta += other.delta;
            moment += other.moment;
            return *this;
        }
    };
    FenwickTree<Node> _tree;

    static Cell times(const Cell& value, int i) {
        // Unsigned multiplication also avoids signed promotions for narrow T.
        if constexpr (std::is_integral_v<Cell>) return Cell(value * unsigned(i));
        else return value * i;
    }

    static Node change(int i, const Cell& delta) {
        return {delta, times(delta, i)};
    }

    // For d[i] = a[i] - a[i-1], the prefix sum is sum_{i<r} (r-i)*d[i].
    Cell prefix(int r) const {
        const Node x = _tree.sum(r);
        return times(x.delta, r) - x.moment;
    }

   public:
    RangeAddFenwickTree() = default;
    explicit RangeAddFenwickTree(int n) : _tree(n) {}

    explicit RangeAddFenwickTree(const std::vector<T>& values) {
        assert(values.size() < std::numeric_limits<int>::max());
        std::vector<Node> diff;
        diff.reserve(values.size());
        Cell previous{};
        for (int i = 0; i < int(values.size()); ++i) {
            const Cell x = Cell(values[i]);
            diff.push_back(change(i, x - previous));
            previous = x;
        }
        _tree = FenwickTree<Node>(diff);
    }

    int size() const { return _tree.size(); }
    bool empty() const { return _tree.empty(); }

    void add(int l, int r, const T& x) {
        assert(0 <= l && l <= r && r <= size());
        if (l == r) return;
        _tree.add(l, change(l, Cell(x)));
        if (r < size()) _tree.add(r, change(r, Cell{} - Cell(x)));
    }

    T get(int i) const {
        assert(0 <= i && i < size());
        return T(_tree.sum(i + 1).delta);
    }

    T sum(int r) const { return T(prefix(r)); }

    T sum(int l, int r) const {
        assert(0 <= l && l <= r && r <= size());
        return T(prefix(r) - prefix(l));
    }
};

}  // namespace m1une::ds

#endif  // M1UNE_DS_RANGE_ADD_FENWICK_TREE_HPP
