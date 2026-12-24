#ifndef M1UNE_STRING_RANGE_LONGEST_PALINDROME_HPP
#define M1UNE_STRING_RANGE_LONGEST_PALINDROME_HPP 1

#include <cassert>
#include <utility>
#include <vector>

#include "../ds/range_query/linear_rmq.hpp"
#include "manacher.hpp"

namespace m1une::string {

class RangeLongestPalindrome {
    ds::LinearRMQ<int> odd, even;

    static std::vector<int> negate(std::vector<int> v) {
        for (int& x : v) x = -x;
        return v;
    }

    static int radius(const ds::LinearRMQ<int>& rmq, int l, int r, int parity) {
        int lo = 0, hi = (r - l + parity) / 2 + 1;
        while (hi - lo > 1) {
            int k = (lo + hi) / 2;
            // A radius k fits precisely at centers in this half-open interval.
            if (-rmq.prod(l + k - parity, r - k + 1) >= k) lo = k;
            else hi = k;
        }
        return lo;
    }

public:
    template <class Sequence>
    explicit RangeLongestPalindrome(const Sequence& text)
        : RangeLongestPalindrome(manacher(text)) {}

    explicit RangeLongestPalindrome(ManacherResult radii)
        : odd(negate(std::move(radii.odd))), even(negate(std::move(radii.even))) {}

    int size() const { return odd.size(); }

    bool is_palindrome(int l, int r) const {
        assert(0 <= l && l <= r && r <= size());
        if (l == r) return true;
        int d = r - l;
        return -(d & 1 ? odd : even).values()[l + d / 2] >= (d + 1) / 2;
    }

    std::pair<int, int> longest(int l, int r) const {
        assert(0 <= l && l <= r && r <= size());
        if (l == r) return {l, l};
        int a = radius(odd, l, r, 1), b = radius(even, l, r, 0);
        int parity = a > b, k = parity ? a : b;
        const auto& rmq = parity ? odd : even;
        // The maximum radius can lie to the right of the first feasible center.
        int start = l + k - parity, lo = start, hi = r - k;
        while (lo < hi) {
            int m = lo + (hi - lo) / 2;
            if (-rmq.prod(start, m + 1) >= k) hi = m;
            else lo = m + 1;
        }
        return {lo - k + parity, lo + k};
    }
};

}  // namespace m1une::string

#endif  // M1UNE_STRING_RANGE_LONGEST_PALINDROME_HPP
