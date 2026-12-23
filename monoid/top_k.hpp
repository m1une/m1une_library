#ifndef M1UNE_MONOID_TOP_K_HPP
#define M1UNE_MONOID_TOP_K_HPP 1

#include <algorithm>
#include <array>
#include <cassert>
#include <functional>
#include <vector>

namespace m1une {
namespace monoid {

// Monoid for finding the top/bottom K elements in a range.
// The elements must be stored in the order defined by the Compare functor.
// Default Compare is std::greater<T> (i.e., descending order for Top K).
template <typename T, int K, typename Compare = std::greater<T>>
struct TopK {
    static_assert(K >= 1);
    using value_type = std::vector<T>;
    static constexpr bool commutative = true;

    // The identity element is an empty vector.
    static constexpr value_type id() {
        return std::vector<T>();
    }

    // Merges two sorted vectors and keeps only the first K elements.
    static constexpr value_type op(const value_type& a, const value_type& b) {
        value_type res;
        res.reserve(std::min(K, (int)(a.size() + b.size())));

        int i = 0, j = 0;
        while (res.size() < (std::size_t)K && (i < (int)a.size() || j < (int)b.size())) {
            if (i == (int)a.size()) {
                res.push_back(b[j++]);
            } else if (j == (int)b.size()) {
                res.push_back(a[i++]);
            } else if (Compare()(a[i], b[j])) {
                res.push_back(a[i++]);
            } else {
                res.push_back(b[j++]);
            }
        }
        return res;
    }

    // Helper to securely create a leaf node from a single value.
    static constexpr value_type make(const T& val) {
        return {val};
    }
};

// Inline storage for small K. Only the prefix [0, size()) is active.
template <typename T, int K, typename Compare = std::greater<T>>
struct StaticTopK {
    static_assert(K >= 1);
    static constexpr bool commutative = true;

    struct value_type {
        std::array<T, K> data{};
        int count = 0;

        constexpr int size() const { return count; }
        constexpr bool empty() const { return count == 0; }
        constexpr auto begin() const { return data.begin(); }
        constexpr auto end() const { return data.begin() + count; }

        constexpr const T& operator[](int i) const {
            assert(0 <= i && i < count);
            return data[i];
        }
    };

    static constexpr value_type id() { return {}; }

    static constexpr value_type make(const T& value) {
        value_type result;
        result.data[0] = value;
        result.count = 1;
        return result;
    }

    static constexpr value_type op(const value_type& a, const value_type& b) {
        value_type result;
        int i = 0, j = 0;
        while (result.count < K && (i < a.size() || j < b.size())) {
            const bool left = j == b.size() || (i < a.size() && Compare()(a[i], b[j]));
            result.data[result.count++] = left ? a[i++] : b[j++];
        }
        return result;
    }
};

}  // namespace monoid
}  // namespace m1une

#endif  // M1UNE_MONOID_TOP_K_HPP
