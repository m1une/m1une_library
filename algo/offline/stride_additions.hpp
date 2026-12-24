#ifndef M1UNE_ALGO_OFFLINE_STRIDE_ADDITIONS_HPP
#define M1UNE_ALGO_OFFLINE_STRIDE_ADDITIONS_HPP 1

#include <algorithm>
#include <cassert>
#include <cmath>
#include <limits>
#include <type_traits>
#include <vector>

namespace m1une::algo {

template <class T>
struct StrideAddition {
    int left, right, step;
    T value;
};

// Add value at left, left + step, ... strictly before right.
template <class T>
std::vector<T> stride_additions(int n, const std::vector<StrideAddition<T>>& updates) {
    assert(n >= 0 && updates.size() <= std::size_t(std::numeric_limits<int>::max()));
    int limit = std::min(n, int(std::ceil(std::sqrt(updates.size()))));
    std::vector<std::vector<int>> groups(limit + 1);
    std::vector<long long> visits(limit + 1);
    // A cancellation can negate the minimum signed value. Accumulate modulo
    // the word size for built-in integers, including at the last update.
    using Cell = typename std::conditional_t<std::is_integral_v<T> && std::is_signed_v<T>,
                                              std::make_unsigned<T>, std::type_identity<T>>::type;
    std::vector<T> result(n);
    std::vector<Cell> diff;
    auto direct = [&](const StrideAddition<T>& u) {
        for (long long i = u.left; i < u.right; i += u.step) result[i] += Cell(u.value);
    };
    for (int i = 0; i < int(updates.size()); ++i) {
        const auto& u = updates[i];
        assert(0 <= u.left && u.left <= u.right && u.right <= n && u.step > 0);
        if (u.left == u.right) continue;
        if (u.step > limit) {
            direct(u);
        } else {
            groups[u.step].push_back(i);
            visits[u.step] += 1 + (u.right - u.left - 1) / u.step;
        }
    }
    for (int d = 1; d <= limit; ++d) {
        if (visits[d] <= n) {
            for (int i : groups[d]) direct(updates[i]);
            continue;
        }
        diff.assign(n, Cell{});
        for (int i : groups[d]) {
            const auto& u = updates[i];
            diff[u.left] += u.value;
            // Cancel at the first index in this progression outside the range.
            long long stop = u.left + (1LL + (u.right - u.left - 1) / d) * d;
            if (stop < n) diff[stop] -= u.value;
        }
        for (int i = 0; i < d; ++i) result[i] += diff[i];
        for (int i = d; i < n; ++i) {
            diff[i] += diff[i - d];
            result[i] += diff[i];
        }
    }
    return result;
}

}  // namespace m1une::algo

#endif  // M1UNE_ALGO_OFFLINE_STRIDE_ADDITIONS_HPP
