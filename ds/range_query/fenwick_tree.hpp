#ifndef M1UNE_DS_FENWICK_TREE_HPP
#define M1UNE_DS_FENWICK_TREE_HPP 1

#include <bit>
#include <cassert>
#include <cstddef>
#include <limits>
#include <vector>

#include "../detail/fenwick_value.hpp"

namespace m1une {
namespace ds {

template <typename T>
struct FenwickTree {
   private:
    using Cell = typename detail::FenwickValue<T>::type;
    // The unsuccessful lower_bound result n + 1 must fit in int.
    static int checked_size(std::size_t n) {
        assert(n < std::numeric_limits<int>::max());
        return int(n);
    }

    int _n;
    int _max_power;
    std::vector<Cell> _data;

    Cell prefix_sum(int r) const {
        Cell result{};
        const Cell* data = _data.data();
        while (r > 0) {
            result += data[r];
            r -= r & -r;
        }
        return result;
    }

   public:
    FenwickTree() : _n(0), _max_power(0) {}

    explicit FenwickTree(int n)
        : _n(checked_size(n)), _max_power(std::bit_floor(unsigned(_n))),
          _data(_n + 1, Cell{}) {}

    explicit FenwickTree(const std::vector<T>& a)
        : _n(checked_size(a.size())),
          _max_power(std::bit_floor(unsigned(_n))),
          _data(a.size() + 1, Cell{}) {
        for (unsigned i = 1; i <= unsigned(_n); ++i) {
            _data[i] += a[i - 1];
            const unsigned p = i + (i & -i);
            if (p <= unsigned(_n)) {
                _data[p] += _data[i];
            }
        }
    }

    int size() const {
        return _n;
    }

    bool empty() const {
        return _n == 0;
    }

    // Adds `x` to the element at zero-based index `p`.
    void add(int p, const T& x) {
        assert(0 <= p && p < _n);
        unsigned i = unsigned(p) + 1;
        Cell* data = _data.data();
        while (i <= unsigned(_n)) {
            data[i] += x;
            i += i & -i;
        }
    }

    // Returns the sum of elements in the range [0, r).
    T sum(int r) const {
        assert(0 <= r && r <= _n);
        return prefix_sum(r);
    }

    // Returns the sum of elements in the range [l, r).
    T sum(int l, int r) const {
        assert(0 <= l && l <= r && r <= _n);
        return prefix_sum(r) - prefix_sum(l);
    }

    // Returns the minimum index `r` such that the sum of [0, r) >= w.
    // Requires all elements in the tree to be non-negative.
    int lower_bound(T w) const {
        if (w <= 0) return 0;
        Cell target = w;
        int x = 0;
        const Cell* data = _data.data();
        for (int k = _max_power; k > 0; k >>= 1) {
            if (x + k <= _n && data[x + k] < target) {
                target -= data[x + k];
                x += k;
            }
        }
        return x + 1;
    }
};

}  // namespace ds
}  // namespace m1une

#endif  // M1UNE_DS_FENWICK_TREE_HPP
