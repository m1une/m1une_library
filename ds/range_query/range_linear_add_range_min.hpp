#ifndef M1UNE_DS_RANGE_LINEAR_ADD_RANGE_MIN_HPP
#define M1UNE_DS_RANGE_LINEAR_ADD_RANGE_MIN_HPP 1

#include <cassert>
#include <concepts>
#include <limits>
#include <utility>
#include <vector>

namespace m1une::ds {

// Segment tree of lower hulls. Only the edge crossing each split is stored.
template <std::signed_integral T = long long>
class RangeLinearAddRangeMin {
    static_assert(sizeof(T) <= 8);
    using Wide = __int128_t;

    static T narrow(Wide x) {
        assert(std::numeric_limits<T>::lowest() <= x && x <= std::numeric_limits<T>::max());
        return T(x);
    }

    struct Line {
        Wide slope = 0, intercept = 0;

        void add(Line f) {
            slope += f.slope;
            intercept += f.intercept;
        }

        T apply(int i, T y) const { return narrow(y + slope * i + intercept); }
    };

    struct Point {
        int x;
        T y;
    };

    struct Node {
        // Coordinates before this node's lazy addition.
        Point a, b;
        Line lazy;
    };

    // A non-leaf [l,r) is identified by its unique split m in [1,n).
    struct Range {
        int l, r;
        bool leaf() const { return r - l == 1; }
        int mid() const { return l + (r - l) / 2; }
        Range left() const { return {l, mid()}; }
        Range right() const { return {mid(), r}; }
    };

    std::vector<T> _values;
    std::vector<Node> _nodes;

    // A cursor on a child hull, with all inherited additions included.
    struct Cursor {
        Range range;
        Line shift;
        Point a, b;
    };

    void load(Cursor& cur, Range range) const {
        cur.range = range;
        if (range.leaf()) {
            int i = range.l;
            cur.a = cur.b = {i, cur.shift.apply(i, _values[i])};
            return;
        }
        const auto& node = _nodes[range.mid()];
        cur.shift.add(node.lazy);
        cur.a = {node.a.x, cur.shift.apply(node.a.x, node.a.y)};
        cur.b = {node.b.x, cur.shift.apply(node.b.x, node.b.y)};
    }

    // Positive if c lies above the oriented line ab.
    static Wide turn(Point a, Point b, Point c) {
        return (Wide(c.y) - a.y) * (b.x - a.x) - (Wide(b.y) - a.y) * (c.x - a.x);
    }

    // Rebuild after pushing. Descend one of the two hulls at each step
    // until the two remaining points form their lower common tangent.
    void pull(Range range) {
        const int m = range.mid();
        Cursor left, right;
        load(left, range.left());
        load(right, range.right());
        while (!left.range.leaf() || !right.range.leaf()) {
            const auto a = left.a, b = left.b, c = right.a, d = right.b;
            const Wide gap = turn(a, b, c);
            if (gap < 0) {
                load(left, left.range.left());
            } else if (turn(b, c, d) < 0) {
                load(right, right.range.right());
            } else if (left.range.leaf()) {
                load(right, right.range.left());
            } else if (right.range.leaf()) {
                load(left, left.range.right());
            } else {
                // The supporting lines meet between b and c (or coincide).
                // Compare their heights at x=m, using integer interpolation
                // of the signed vertical gaps at c and d.
                if (gap * (d.x - m) > turn(a, b, d) * (c.x - m)) {
                    load(left, left.range.right());
                } else {
                    load(right, right.range.left());
                }
            }
        }
        _nodes[m].a = left.a;
        _nodes[m].b = right.a;
    }

    void build(Range range) {
        if (range.leaf()) return;
        build(range.left());
        build(range.right());
        pull(range);
    }

    void apply(Range range, Line f) {
        if (range.leaf()) _values[range.l] = f.apply(range.l, _values[range.l]);
        else _nodes[range.mid()].lazy.add(f);
    }

    void update(Range range, int l, int r, Line f) {
        if (l <= range.l && range.r <= r) {
            apply(range, f);
            return;
        }
        const int m = range.mid();
        auto& lazy = _nodes[m].lazy;
        if (lazy.slope || lazy.intercept) {
            apply(range.left(), lazy);
            apply(range.right(), lazy);
            lazy = {};
        }
        if (l < m) update(range.left(), l, r, f);
        if (m < r) update(range.right(), l, r, f);
        pull(range);
    }

    // A horizontal or ascending bridge puts the leftmost minimum on
    // the left. Only the slope affects this choice.
    Point minimum(Range range, int l, int r, Line shift) const {
        while (!range.leaf()) {
            int m = range.mid();
            const auto& node = _nodes[m];
            shift.add(node.lazy);
            if (l <= range.l && range.r <= r) {
                Wide dy = Wide(node.b.y) - node.a.y + shift.slope * (node.b.x - node.a.x);
                range = dy < 0 ? range.right() : range.left();
            } else if (r <= m) {
                range = range.left();
            } else if (l >= m) {
                range = range.right();
            } else {
                Point a = minimum(range.left(), l, r, shift);
                Point b = minimum(range.right(), l, r, shift);
                return a.y <= b.y ? a : b;
            }
        }
        return {range.l, shift.apply(range.l, _values[range.l])};
    }

    Point minimum(int l, int r) const {
        assert(0 <= l && l < r && r <= size());
        return minimum({0, size()}, l, r, {});
    }

   public:
    explicit RangeLinearAddRangeMin(std::vector<T> values) : _values(std::move(values)) {
        assert(_values.size() <= std::numeric_limits<int>::max());
        if (empty()) return;
        _nodes.resize(size());
        build({0, size()});
    }

    int size() const { return int(_values.size()); }
    bool empty() const { return _values.empty(); }

    T get(int i) const {
        assert(0 <= i && i < size());
        return minimum(i, i + 1).y;
    }

    void set(int i, T value) {
        assert(0 <= i && i < size());
        update({0, size()}, i, i + 1, {0, Wide(value) - get(i)});
    }

    // Add a*i + b using the original, zero-based index.
    void add(int l, int r, T a, T b) {
        assert(0 <= l && l <= r && r <= size());
        if (l != r) update({0, size()}, l, r, {a, b});
    }

    T min(int l, int r) const { return minimum(l, r).y; }
    int argmin(int l, int r) const { return minimum(l, r).x; }
};

}  // namespace m1une::ds

#endif  // M1UNE_DS_RANGE_LINEAR_ADD_RANGE_MIN_HPP
