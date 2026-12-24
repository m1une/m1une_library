#ifndef M1UNE_DS_DENSE_FENWICK_TREE_2D_HPP
#define M1UNE_DS_DENSE_FENWICK_TREE_2D_HPP 1

#include <cassert>
#include <cstddef>
#include <vector>

#include "../detail/fenwick_value.hpp"

namespace m1une::ds {

// Online point additions and half-open rectangle sums on a dense grid.
template <class T>
class DenseFenwickTree2D {
    using Cell = typename detail::FenwickValue<T>::type;
    int _h = 0, _w = 0;
    std::vector<Cell> _data;

    std::size_t row(int i) const { return std::size_t(i) * _w; }

    Cell prefix(int x, int y) const {
        Cell result{};
        for (int i = x; i; i &= i - 1) {
            for (int j = y; j; j &= j - 1) result += _data[row(i - 1) + j - 1];
        }
        return result;
    }

   public:
    using value_type = T;

    DenseFenwickTree2D() = default;

    DenseFenwickTree2D(int h, int w) : _h(h), _w(w) {
        assert(h >= 0 && w >= 0);
        assert(!w || std::size_t(h) <= _data.max_size() / w);
        _data.resize(row(h));
    }

    explicit DenseFenwickTree2D(const std::vector<std::vector<T>>& a)
        : DenseFenwickTree2D(int(a.size()), a.empty() ? 0 : int(a[0].size())) {
        // Finish the horizontal Fenwick transform before propagating rows.
        for (int i = 0; i < _h; ++i) {
            assert(a[i].size() == std::size_t(_w));
            for (int j = 0; j < _w; ++j) {
                _data[row(i) + j] += a[i][j];
                int parent = j | (j + 1);
                if (parent < _w) _data[row(i) + parent] += _data[row(i) + j];
            }
        }
        for (int i = 0; i < _h; ++i) {
            int parent = i | (i + 1);
            if (parent >= _h) continue;
            for (int j = 0; j < _w; ++j) _data[row(parent) + j] += _data[row(i) + j];
        }
    }

    int height() const { return _h; }
    int width() const { return _w; }
    bool empty() const { return _data.empty(); }

    void add(int x, int y, const T& delta) {
        assert(0 <= x && x < _h && 0 <= y && y < _w);
        for (int i = x; i < _h; i |= i + 1) {
            for (int j = y; j < _w; j |= j + 1) _data[row(i) + j] += delta;
        }
    }

    T sum(int x, int y) const {
        assert(0 <= x && x <= _h && 0 <= y && y <= _w);
        return prefix(x, y);
    }

    T sum(int x1, int x2, int y1, int y2) const {
        assert(0 <= x1 && x1 <= x2 && x2 <= _h);
        assert(0 <= y1 && y1 <= y2 && y2 <= _w);
        return prefix(x2, y2) - prefix(x1, y2) - prefix(x2, y1) + prefix(x1, y1);
    }
};

}  // namespace m1une::ds

#endif  // M1UNE_DS_DENSE_FENWICK_TREE_2D_HPP
