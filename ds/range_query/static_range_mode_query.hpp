#ifndef M1UNE_DS_RANGE_QUERY_STATIC_RANGE_MODE_QUERY_HPP
#define M1UNE_DS_RANGE_QUERY_STATIC_RANGE_MODE_QUERY_HPP 1

#include <algorithm>
#include <cassert>
#include <cmath>
#include <utility>
#include <vector>

namespace m1une {
namespace ds {

// Static range modes with O(N sqrt N) preprocessing and O(sqrt N) queries.
template <class T>
struct StaticRangeModeQuery {
    using result_type = std::pair<T, int>;

   private:
    int _n;
    int _block_size;
    int _block_count;
    std::vector<T> _values;
    std::vector<int> _rank;
    // Positions are grouped by rank and sorted within each group.
    // _slot[i] is the index of i in the flat array _position.
    std::vector<int> _offset, _position, _slot;
    std::vector<std::vector<int>> _mode;
    std::vector<std::vector<int>> _mode_frequency;

    int block_start(int block) const {
        return block == _block_count ? _n : block * _block_size;
    }

    void build_positions() {
        _offset.assign(_values.size() + 1, 0);
        for (int value : _rank) ++_offset[value + 1];
        for (int v = 0; v < int(_values.size()); ++v) _offset[v + 1] += _offset[v];

        std::vector<int> next = _offset;
        _position.resize(_n);
        _slot.resize(_n);
        for (int i = 0; i < _n; ++i) {
            _slot[i] = next[_rank[i]]++;
            _position[_slot[i]] = i;
        }
    }

    void build_block_modes() {
        int value_count = int(_values.size());
        _mode.assign(
            _block_count,
            std::vector<int>(_block_count + 1, -1)
        );
        _mode_frequency.assign(
            _block_count,
            std::vector<int>(_block_count + 1, 0)
        );

        std::vector<int> frequency(value_count, 0);
        for (int first = 0; first < _block_count; first++) {
            std::fill(frequency.begin(), frequency.end(), 0);
            int best = -1;
            int best_frequency = 0;
            for (int last = first; last < _block_count; last++) {
                for (
                    int i = block_start(last);
                    i < block_start(last + 1);
                    i++
                ) {
                    int value = _rank[i];
                    frequency[value]++;
                    if (frequency[value] > best_frequency) {
                        best = value;
                        best_frequency = frequency[value];
                    }
                }
                _mode[first][last + 1] = best;
                _mode_frequency[first][last + 1] = best_frequency;
            }
        }
    }

   public:
    StaticRangeModeQuery()
        : _n(0),
          _block_size(1),
          _block_count(0) {}

    explicit StaticRangeModeQuery(const std::vector<T>& values)
        : _n(int(values.size())),
          _block_size(1),
          _block_count(0),
          _values(values) {
        if (_n == 0) return;

        _block_size = std::max(
            1,
            int(std::sqrt(static_cast<long double>(_n)))
        );
        while (1LL * _block_size * _block_size < _n) _block_size++;
        _block_count = 1 + (_n - 1) / _block_size;

        std::sort(_values.begin(), _values.end());
        _values.erase(
            std::unique(_values.begin(), _values.end()),
            _values.end()
        );
        _rank.resize(_n);
        for (int i = 0; i < _n; i++) {
            _rank[i] = int(
                std::lower_bound(_values.begin(), _values.end(), values[i])
                - _values.begin()
            );
        }

        build_positions();
        build_block_modes();
    }

    int size() const {
        return _n;
    }

    bool empty() const {
        return _n == 0;
    }

    int block_size() const {
        return _block_size;
    }

    // Returns {a mode, its frequency} for the nonempty range [left, right).
    result_type query(int left, int right) const {
        assert(0 <= left && left < right && right <= _n);

        int first_full = left / _block_size + (left % _block_size != 0);
        int last_full = right / _block_size;
        int left_end = std::min(right, block_start(first_full));
        int right_start = std::max(left_end, block_start(last_full));

        int answer = -1;
        int answer_frequency = 0;
        if (first_full < last_full) {
            answer = _mode[first_full][last_full];
            answer_frequency = _mode_frequency[first_full][last_full];
        }

        // Any improvement must have its first occurrence in the left fringe
        // or its last in the right fringe. Each successful step increases the
        // global best, at most once per element outside the complete blocks.
        for (int i = left; i < left_end; ++i) {
            const int v = _rank[i], slot = _slot[i];
            while (answer_frequency < _offset[v + 1] - slot &&
                   _position[slot + answer_frequency] < right) {
                answer = v;
                ++answer_frequency;
            }
        }
        for (int i = right_start; i < right; ++i) {
            const int v = _rank[i], slot = _slot[i];
            while (answer_frequency <= slot - _offset[v] &&
                   _position[slot - answer_frequency] >= left) {
                answer = v;
                ++answer_frequency;
            }
        }
        assert(answer != -1);
        return {_values[answer], answer_frequency};
    }

    result_type mode(int left, int right) const {
        return query(left, right);
    }
};

}  // namespace ds
}  // namespace m1une

#endif  // M1UNE_DS_RANGE_QUERY_STATIC_RANGE_MODE_QUERY_HPP
