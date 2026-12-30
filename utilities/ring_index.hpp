#ifndef M1UNE_UTILITIES_RING_INDEX_HPP
#define M1UNE_UTILITIES_RING_INDEX_HPP 1

#include <algorithm>
#include <cassert>
#include <concepts>
#include <limits>
#include <utility>

namespace m1une::utilities {

// Positions 0,1,...,n-1 run clockwise. No array of elements is stored.
template <std::integral Index = int>
class RingIndex {
    Index _n, _head;

    constexpr bool valid(Index i) const {
        return 0 <= i && i < _n;
    }

   public:
    using Interval = std::pair<Index, Index>;

    // At most two nonempty half-open intervals, in traversal order.
    class Ranges {
        friend class RingIndex;
        Interval parts[2]{};
        int count = 0;

       public:
        constexpr int size() const { return count; }
        constexpr bool empty() const { return count == 0; }
        constexpr Interval operator[](int i) const {
            assert(0 <= i && i < count);
            return parts[i];
        }
        constexpr const Interval* begin() const { return parts; }
        constexpr const Interval* end() const { return parts + count; }
    };

    explicit constexpr RingIndex(Index n, Index head = 0) : _n(n), _head(head) {
        assert(n > 0 && n <= std::numeric_limits<long long>::max());
        assert(valid(head));
    }

    constexpr Index size() const { return _n; }

    constexpr Index normalize(long long i) const {
        const auto n = static_cast<long long>(_n);
        if (0 <= i && i < n) return Index(i);
        long long r = i % n;
        return Index(r < 0 ? r + n : r);
    }

    // Logical position i maps to position (*this)[i] in the original array.
    constexpr Index operator[](long long i) const { return advance(_head, i); }

    constexpr void rotate(long long steps) { _head = advance(_head, steps); }

    constexpr Index next(Index i) const {
        assert(valid(i));
        return i == _n - 1 ? 0 : i + 1;
    }

    constexpr Index prev(Index i) const {
        assert(valid(i));
        return i == 0 ? _n - 1 : i - 1;
    }

    // Reduce the offset first, then add without overflowing even at LLONG_MAX.
    constexpr Index advance(Index i, long long steps) const {
        assert(valid(i));
        const Index d = normalize(steps);
        const Index tail = _n - i;
        return d < tail ? i + d : d - tail;
    }

    constexpr Index cw_dist(Index from, Index to) const {
        assert(valid(from) && valid(to));
        return from <= to ? to - from : (_n - from) + to;
    }

    constexpr Index ccw_dist(Index from, Index to) const {
        return cw_dist(to, from);
    }

    constexpr Index dist(Index from, Index to) const {
        const Index d = cw_dist(from, to);
        return std::min(d, Index(_n - d));
    }

    // Clockwise [l,r). Equal endpoints mean empty. The right bound may be n.
    constexpr bool contains(Index l, Index r, Index x) const {
        assert(valid(l) && 0 <= r && r <= _n && valid(x));
        return l <= r ? l <= x && x < r : l <= x || x < r;
    }

    constexpr Ranges split(Index l, Index r) const {
        assert(valid(l) && 0 <= r && r <= _n);
        return split_length(l, l <= r ? r - l : (_n - l) + r);
    }

    // A length of n visits the whole ring beginning at start.
    constexpr Ranges split_length(Index start, Index length) const {
        assert(valid(start) && 0 <= length && length <= _n);
        Ranges result;
        if (!length) return result;
        const Index pos = (*this)[start];
        const Index first = std::min(length, Index(_n - pos));
        result.parts[result.count++] = {pos, pos + first};
        if (first < length) result.parts[result.count++] = {0, length - first};
        return result;
    }
};

}  // namespace m1une::utilities

#endif  // M1UNE_UTILITIES_RING_INDEX_HPP
