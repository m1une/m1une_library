#ifndef M1UNE_ALGO_SEQUENCE_OCCURRENCE_INDEX_HPP
#define M1UNE_ALGO_SEQUENCE_OCCURRENCE_INDEX_HPP 1

#include <algorithm>
#include <cassert>
#include <limits>
#include <numeric>
#include <span>
#include <vector>

namespace m1une::algo {

// Positions are stored contiguously in (value, index) order.
template <class T>
class OccurrenceIndex {
    std::vector<T> _keys;
    std::vector<int> _offset;
    std::vector<int> _positions;

   public:
    template <class Sequence>
    explicit OccurrenceIndex(const Sequence& values) {
        assert(values.size() <= std::numeric_limits<int>::max());
        _positions.resize(values.size());
        std::iota(_positions.begin(), _positions.end(), 0);
        std::sort(_positions.begin(), _positions.end(), [&](int i, int j) {
            if (values[i] < values[j]) return true;
            if (values[j] < values[i]) return false;
            return i < j;
        });
        for (int i = 0; i < size(); ++i) {
            const auto& x = values[_positions[i]];
            if (_keys.empty() || _keys.back() < x) {
                _keys.push_back(x);
                _offset.push_back(i);
            }
        }
        _offset.push_back(size());
    }

    int size() const { return int(_positions.size()); }

    std::span<const int> positions(const T& x) const {
        auto it = std::lower_bound(_keys.begin(), _keys.end(), x);
        if (it == _keys.end() || x < *it) return {};
        int k = int(it - _keys.begin());
        return std::span<const int>(_positions).subspan(_offset[k], _offset[k + 1] - _offset[k]);
    }

    std::span<const int> positions(int l, int r, const T& x) const {
        assert(0 <= l && l <= r && r <= size());
        auto p = positions(x);
        if (p.empty()) return {};
        auto first = l == 0 ? p.begin() : std::lower_bound(p.begin(), p.end(), l);
        auto last = r == size() ? p.end() : std::lower_bound(first, p.end(), r);
        return {first, last};
    }

    int count(int l, int r, const T& x) const {
        return int(positions(l, r, x).size());
    }

    int next(int l, const T& x) const {
        auto p = positions(l, size(), x);
        return p.empty() ? size() : p.front();
    }

    int prev(int r, const T& x) const {
        auto p = positions(0, r, x);
        return p.empty() ? -1 : p.back();
    }
};

template <class Sequence>
OccurrenceIndex(const Sequence&) -> OccurrenceIndex<typename Sequence::value_type>;

}  // namespace m1une::algo

#endif  // M1UNE_ALGO_SEQUENCE_OCCURRENCE_INDEX_HPP
