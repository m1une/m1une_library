#ifndef M1UNE_DS_RANGE_QUERY_MERGE_SORT_TREE_HPP
#define M1UNE_DS_RANGE_QUERY_MERGE_SORT_TREE_HPP 1

#include <algorithm>
#include <cassert>
#include <concepts>
#include <cstddef>
#include <iterator>
#include <limits>
#include <optional>
#include <type_traits>
#include <utility>
#include <vector>

namespace m1une {
namespace ds {

// Static range counting, sums, and order statistics for arbitrary ordered values.
template <class T, class Sum = std::conditional_t<std::is_integral_v<T> && (sizeof(T) <= 4), long long, T>>
class MergeSortTree {
   private:
    static constexpr bool supports_sum = requires(Sum left, Sum right, const T& value) {
        Sum{};
        static_cast<Sum>(value);
        { left + right } -> std::convertible_to<Sum>;
        { left - right } -> std::convertible_to<Sum>;
    };

    // Each level consists of consecutive sorted runs of the same width,
    // with a possibly shorter final run. Level zero is the original input.
    using StoredSum = std::conditional_t<supports_sum, Sum, unsigned char>;
    using Iterator = typename std::vector<T>::const_iterator;
    struct Level {
        std::vector<T> values;
        std::vector<StoredSum> prefix;
    };

    struct Node {
        const Level& level;
        int offset, length;

        Iterator begin() const { return level.values.begin() + offset; }
        Iterator end() const { return begin() + length; }

        // Inclusive prefixes restart at each run, with no extra zero slot.
        Sum prefix(int count) const requires(supports_sum) {
            if (count == 0) return Sum{};
            if (length == 1) return static_cast<Sum>(level.values[offset]);
            return level.prefix[offset + count - 1];
        }
    };

    int _n;
    std::vector<Level> _levels;
    std::vector<T> _sorted_values;
    std::vector<StoredSum> _original_prefix_sum;

    template <class Callback>
    void visit(int left, int right, Callback&& callback) const {
        int height = 0;
        while (left < right) {
            int width = 1 << height;
            if (left & 1) callback(Node{_levels[height], left++ * width, width});
            if (right & 1) callback(Node{_levels[height], --right * width, width});
            left >>= 1;
            right >>= 1;
            ++height;
        }
    }

    static bool equivalent(const T& left, const T& right) {
        return !(left < right) && !(right < left);
    }

   public:
    MergeSortTree() : MergeSortTree(std::vector<T>()) {}

    explicit MergeSortTree(const std::vector<T>& values) : _n(int(values.size())) {
        assert(values.size() <= std::size_t(std::numeric_limits<int>::max()));
        if constexpr (supports_sum) {
            _original_prefix_sum.reserve(values.size() + 1);
            _original_prefix_sum.push_back(Sum{});
            for (const T& value : values) {
                _original_prefix_sum.push_back(_original_prefix_sum.back() + static_cast<Sum>(value));
            }
        }

        const std::size_t n = values.size();
        // Singletons use the input values directly for filtered sums.
        _levels.push_back(Level{values, {}});
        for (std::size_t half = 1; half < n; half *= 2) {
            const auto width = 2 * half;
            auto& row = _levels.emplace_back();
            const auto& prev = _levels[_levels.size() - 2].values;
            row.values.reserve(n);
            for (std::size_t start = 0; start < n; start += width) {
                auto mid = prev.begin() + std::min(n, start + half);
                auto last = prev.begin() + std::min(n, start + width);
                std::merge(prev.begin() + start, mid, mid, last, std::back_inserter(row.values));
            }
            if constexpr (supports_sum) {
                row.prefix.reserve(n);
                for (std::size_t start = 0; start < n; start += width) {
                    Sum total{};
                    const auto last = std::min(n, start + width);
                    for (std::size_t i = start; i < last; ++i) {
                        total = total + static_cast<Sum>(row.values[i]);
                        row.prefix.push_back(total);
                    }
                }
            }
        }
        const auto& sorted = _levels.back().values;
        std::unique_copy(sorted.begin(), sorted.end(), std::back_inserter(_sorted_values), equivalent);
    }

    int size() const {
        return _n;
    }

    bool empty() const {
        return _n == 0;
    }

    typename std::vector<T>::const_reference get(int position) const {
        assert(0 <= position && position < _n);
        return _levels.front().values[position];
    }

    typename std::vector<T>::const_reference operator[](int position) const {
        return get(position);
    }

    int count_less(int left, int right, const T& upper) const {
        assert(0 <= left && left <= right && right <= _n);
        int result = 0;
        visit(left, right, [&](const Node& node) {
            result += int(std::lower_bound(node.begin(), node.end(), upper) - node.begin());
        });
        return result;
    }

    int count_less_equal(int left, int right, const T& upper) const {
        assert(0 <= left && left <= right && right <= _n);
        int result = 0;
        visit(left, right, [&](const Node& node) {
            result += int(std::upper_bound(node.begin(), node.end(), upper) - node.begin());
        });
        return result;
    }

    int count(int left, int right, const T& value) const {
        assert(0 <= left && left <= right && right <= _n);
        int result = 0;
        visit(left, right, [&](const Node& node) {
            auto range = std::equal_range(node.begin(), node.end(), value);
            result += int(range.second - range.first);
        });
        return result;
    }

    int count(int left, int right, const T& lower, const T& upper) const {
        assert(0 <= left && left <= right && right <= _n);
        if (!(lower < upper)) return 0;
        int result = 0;
        visit(left, right, [&](const Node& node) {
            auto first = std::lower_bound(node.begin(), node.end(), lower);
            auto last = std::lower_bound(node.begin(), node.end(), upper);
            result += int(last - first);
        });
        return result;
    }

    Sum range_sum(int left, int right) const requires(supports_sum) {
        assert(0 <= left && left <= right && right <= _n);
        return _original_prefix_sum[right] - _original_prefix_sum[left];
    }

    Sum sum_less(int left, int right, const T& upper) const requires(supports_sum) {
        assert(0 <= left && left <= right && right <= _n);
        Sum result{};
        visit(left, right, [&](const Node& node) {
            auto iterator = std::lower_bound(node.begin(), node.end(), upper);
            int position = int(iterator - node.begin());
            result = result + node.prefix(position);
        });
        return result;
    }

    Sum sum_less_equal(int left, int right, const T& upper) const requires(supports_sum) {
        assert(0 <= left && left <= right && right <= _n);
        Sum result{};
        visit(left, right, [&](const Node& node) {
            auto iterator = std::upper_bound(node.begin(), node.end(), upper);
            int position = int(iterator - node.begin());
            result = result + node.prefix(position);
        });
        return result;
    }

    Sum sum(int left, int right, const T& value) const requires(supports_sum) {
        assert(0 <= left && left <= right && right <= _n);
        Sum result{};
        visit(left, right, [&](const Node& node) {
            auto range = std::equal_range(node.begin(), node.end(), value);
            int first = int(range.first - node.begin());
            int last = int(range.second - node.begin());
            result = result + (node.prefix(last) - node.prefix(first));
        });
        return result;
    }

    Sum sum(int left, int right, const T& lower, const T& upper) const
        requires(supports_sum) {
        assert(0 <= left && left <= right && right <= _n);
        if (!(lower < upper)) return Sum{};
        Sum result{};
        visit(left, right, [&](const Node& node) {
            auto first_iterator = std::lower_bound(node.begin(), node.end(), lower);
            auto last_iterator = std::lower_bound(node.begin(), node.end(), upper);
            int first = int(first_iterator - node.begin());
            int last = int(last_iterator - node.begin());
            result = result + (node.prefix(last) - node.prefix(first));
        });
        return result;
    }

    T kth_smallest(int left, int right, int k) const {
        assert(0 <= left && left <= right && right <= _n);
        assert(0 <= k && k < right - left);
        int low = 0;
        int high = int(_sorted_values.size()) - 1;
        while (low < high) {
            int middle = low + (high - low) / 2;
            if (count_less_equal(left, right, _sorted_values[middle]) > k) {
                high = middle;
            } else {
                low = middle + 1;
            }
        }
        return _sorted_values[low];
    }

    T kth_largest(int left, int right, int k) const {
        assert(0 <= left && left <= right && right <= _n);
        assert(0 <= k && k < right - left);
        return kth_smallest(left, right, right - left - 1 - k);
    }

    std::optional<T> prev_value(int left, int right, const T& upper) const {
        assert(0 <= left && left <= right && right <= _n);
        std::optional<T> result;
        visit(left, right, [&](const Node& node) {
            auto iterator = std::lower_bound(node.begin(), node.end(), upper);
            if (iterator == node.begin()) return;
            --iterator;
            if (!result || *result < *iterator) result = *iterator;
        });
        return result;
    }

    std::optional<T> next_value(int left, int right, const T& lower) const {
        assert(0 <= left && left <= right && right <= _n);
        std::optional<T> result;
        visit(left, right, [&](const Node& node) {
            auto iterator = std::lower_bound(node.begin(), node.end(), lower);
            if (iterator == node.end()) return;
            if (!result || *iterator < *result) result = *iterator;
        });
        return result;
    }
};

}  // namespace ds
}  // namespace m1une

#endif  // M1UNE_DS_RANGE_QUERY_MERGE_SORT_TREE_HPP
