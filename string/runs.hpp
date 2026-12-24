#ifndef M1UNE_STRING_RUNS_HPP
#define M1UNE_STRING_RUNS_HPP 1

#include <algorithm>
#include <set>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "detail/symbols.hpp"
#include "longest_common_extension.hpp"

namespace m1une {
namespace string {

struct Run {
    int period;
    int left;
    int right;

    bool operator==(const Run&) const = default;
};

namespace internal {

inline std::vector<Run> byte_runs(const std::string& s) {
    int n = int(s.size());
    if (n < 2) return {};
    LongestCommonExtension forward(s), backward(std::string(s.rbegin(), s.rend()));
    std::vector<Run> runs;
    std::vector<int> stack;
    for (int pass = 0; pass < 2; ++pass) {
        // Reverse the alphabet, keeping the empty suffix smallest.
        std::vector<int> inverse;
        if (pass) {
            std::string reversed = s;
            for (char& c : reversed) c = char(255 - static_cast<unsigned char>(c));
            auto sa = suffix_array(reversed);
            inverse.resize(n);
            for (int i = 0; i < n; ++i) inverse[sa[i]] = i;
        }
        const auto& rank = pass ? inverse : forward.rank();
        stack.clear();
        for (int i = n - 1; i >= 0; --i) {
            // The next smaller suffix bounds the longest Lyndon word at i.
            while (!stack.empty() && rank[stack.back()] > rank[i]) stack.pop_back();
            int j = stack.empty() ? n : stack.back();
            stack.push_back(i);
            int period = j - i;
            int left = backward.longest_common_extension(n - i, n - j);
            if (left >= period) continue;  // Already covered one period earlier.
            int right = forward.longest_common_extension(i, j);
            if (left + right >= period) runs.push_back({period, i - left, j + right});
        }
    }
    // Stable radix sort preserves the public (period, left, right) order.
    std::vector<Run> tmp(runs.size());
    std::vector<int> count(n + 2);
    for (auto key : {&Run::right, &Run::left, &Run::period}) {
        std::fill(count.begin(), count.end(), 0);
        for (const auto& run : runs) ++count[run.*key + 1];
        for (int i = 1; i <= n; ++i) count[i] += count[i - 1];
        for (const auto& run : runs) tmp[count[run.*key]++] = run;
        tmp.swap(runs);
    }
    runs.erase(std::unique(runs.begin(), runs.end()), runs.end());
    return runs;
}

template <class Sequence>
class RunEnumerator {
   private:
    const Sequence& _sequence;
    int _size;
    std::vector<std::vector<std::pair<int, int>>> _candidates;

    template <class Access>
    static std::vector<int> z_algorithm(int length, Access access) {
        std::vector<int> z(length + 1, 0);
        if (length == 0) return z;
        z[0] = length;
        int left = 0;
        int right = 0;
        for (int i = 1; i < length; i++) {
            if (i < right) z[i] = std::min(right - i, z[i - left]);
            while (
                i + z[i] < length &&
                access(z[i]) == access(i + z[i])
            ) {
                z[i]++;
            }
            if (right < i + z[i]) {
                left = i;
                right = i + z[i];
            }
        }
        return z;
    }

    decltype(auto) element(int index, bool reversed) const {
        int original_index = reversed ? _size - 1 - index : index;
        return _sequence[original_index];
    }

    void add_candidate(int period, int left, int right, bool reversed) {
        if (reversed) {
            left = _size - left;
            right = _size - right;
            std::swap(left, right);
        }
        _candidates[period].emplace_back(left, right);
    }

    void collect(int range_left, int range_right, int phase, bool reversed) {
        if (range_right - range_left <= 1) return;
        int middle = (range_left + range_right + phase) / 2;
        collect(range_left, middle, phase, reversed);
        collect(middle, range_right, phase, reversed);

        int left_length = middle - range_left;
        int right_length = range_right - middle;
        std::vector<int> left_z = z_algorithm(left_length, [&](int index) -> decltype(auto) {
            return element(middle - 1 - index, reversed);
        });

        int combined_length = right_length + range_right - range_left;
        std::vector<int> right_z = z_algorithm(combined_length, [&](int index) -> decltype(auto) {
            if (index < right_length) return element(middle + index, reversed);
            return element(range_left + index - right_length, reversed);
        });

        for (int start = middle - 1; start >= range_left; start--) {
            int period = middle - start;
            int extend_left = std::min(start - range_left, left_z[period]);
            int extend_right = std::min(
                range_right - middle,
                right_z[range_right - range_left - period]
            );
            int left = start - extend_left;
            int right = middle + extend_right;
            if (right - left >= 2 * period) {
                add_candidate(period, left, right, reversed);
            }
        }
    }

   public:
    explicit RunEnumerator(const Sequence& sequence)
        : _sequence(sequence),
          _size(int(sequence.size())),
          _candidates(_size / 2 + 1) {}

    std::vector<Run> enumerate() {
        collect(0, _size, 0, true);
        collect(0, _size, 1, false);

        std::set<std::pair<int, int>> used_intervals;
        std::vector<Run> result;
        for (int period = 1; period <= _size / 2; period++) {
            std::vector<std::pair<int, int>>& candidates = _candidates[period];
            std::sort(
                candidates.begin(),
                candidates.end(),
                [](const auto& first, const auto& second) {
                    if (first.first != second.first) {
                        return first.first < second.first;
                    }
                    return first.second > second.second;
                }
            );

            int farthest_right = -1;
            for (const auto& interval : candidates) {
                if (interval.second <= farthest_right) continue;
                farthest_right = interval.second;
                if (!used_intervals.insert(interval).second) continue;
                result.push_back(Run{period, interval.first, interval.second});
            }
        }
        return result;
    }
};

}  // namespace internal

// Returns all runs as (minimum period, maximal half-open interval),
// sorted lexicographically by (period, left, right).
template <class Sequence>
std::vector<Run> enumerate_runs(const Sequence& sequence) {
    const auto& s = detail::symbols(sequence);
    using T = std::remove_cvref_t<decltype(s[0])>;
    if constexpr (std::is_integral_v<T> && sizeof(T) == 1) {
        if constexpr (std::is_same_v<std::remove_cvref_t<decltype(s)>, std::string>) {
            return internal::byte_runs(s);
        } else {
            std::string bytes(s.size(), '\0');
            for (int i = 0; i < int(s.size()); ++i) bytes[i] = char(s[i]);
            return internal::byte_runs(bytes);
        }
    } else {
        return internal::RunEnumerator(s).enumerate();
    }
}

}  // namespace string
}  // namespace m1une

#endif  // M1UNE_STRING_RUNS_HPP
