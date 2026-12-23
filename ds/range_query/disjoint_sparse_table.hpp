#ifndef M1UNE_DISJOINT_SPARSE_TABLE_HPP
#define M1UNE_DISJOINT_SPARSE_TABLE_HPP 1

#include <algorithm>
#include <bit>
#include <cassert>
#include <concepts>
#include <utility>
#include <vector>

#include "../../monoid/concept.hpp"

namespace m1une {
namespace ds {

// A Disjoint Sparse Table for static range queries.
// It supports any associative monoid, including non-idempotent and non-commutative ones.
template <m1une::monoid::IsMonoid Monoid>
struct DisjointSparseTable {
    using T = typename Monoid::value_type;

   private:
    int _n;
    std::vector<std::vector<T>> _st;

    void build(std::vector<T> leaves) {
        if (_n == 0) return;
        const int levels = std::bit_width(unsigned(_n - 1));
        _st.reserve(std::max(1, levels));
        _st.push_back(std::move(leaves));
        // Level zero already holds the products of length one.
        for (int k = 1; k < levels; ++k) {
            const int half = 1 << k;
            const auto& values = _st[0];
            // A trailing unpaired half has no query crossing its midpoint.
            const int tail = unsigned(_n) % (2u * half);
            const int used = tail <= half ? _n - tail : _n;
            auto& row = _st.emplace_back(values.begin(), values.begin() + used);
            for (int start = 0; start < used; ) {
                const int mid = start + half;
                const int end = mid + std::min(half, used - mid);
                for (int i = mid - 2; i >= start; --i) {
                    row[i] = Monoid::op(values[i], row[i + 1]);
                }
                for (int i = mid + 1; i < end; ++i) {
                    row[i] = Monoid::op(row[i - 1], values[i]);
                }
                start = end;
            }
        }
    }

   public:
    DisjointSparseTable() : _n(0) {}

    explicit DisjointSparseTable(const std::vector<T>& v) : _n(int(v.size())) {
        build(v);
    }

    explicit DisjointSparseTable(std::vector<T>&& v) : _n(int(v.size())) {
        build(std::move(v));
    }

    // Constructs a disjoint sparse table from a vector of a different type U.
    // It automatically adapts to the Monoid's initialization requirements:
    // 1. Monoid::make(val) if it exists.
    // 2. Monoid::make(val, index) if the monoid requires global indices.
    // 3. static_cast<T>(val) as a fallback for simple monoids.
    template <typename U>
    requires (!std::same_as<U, T>) && (
        requires(U x) { Monoid::make(x); } ||
        requires(U x, int i) { Monoid::make(x, i); } ||
        std::convertible_to<U, T>
    )
    explicit DisjointSparseTable(const std::vector<U>& v) : _n(int(v.size())) {
        std::vector<T> leaves;
        leaves.reserve(_n);
        for (int i = 0; i < _n; i++) {
            if constexpr (requires(U x) { Monoid::make(x); }) {
                leaves.push_back(Monoid::make(v[i]));
            } else if constexpr (requires(U x, int idx) { Monoid::make(x, idx); }) {
                leaves.push_back(Monoid::make(v[i], i));
            } else {
                leaves.emplace_back(v[i]);
            }
        }
        build(std::move(leaves));
    }

    const std::vector<std::vector<T>>& table() const {
        return _st;
    }

    // Returns the product (result of the monoid operation) in the range [l, r) in O(1) time.
    T prod(int l, int r) const {
        assert(0 <= l && l <= r && r <= _n);
        if (l == r) return Monoid::id();

        r--;
        if (l == r) return _st[0][l];

        int k = std::bit_width((unsigned int)(l ^ r)) - 1;
        return Monoid::op(_st[k][l], _st[k][r]);
    }
};

}  // namespace ds
}  // namespace m1une

#endif  // M1UNE_DISJOINT_SPARSE_TABLE_HPP
