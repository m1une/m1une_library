#ifndef M1UNE_STRING_DETAIL_HIRSCHBERG_HPP
#define M1UNE_STRING_DETAIL_HIRSCHBERG_HPP 1

#include <algorithm>
#include <cstddef>
#include <type_traits>
#include <vector>

namespace m1une::string::detail {

// Compute just the final row, overwriting a reusable buffer.
template <bool Edit, class Equal>
void alignment_row(std::vector<int>& dp, int h, int w, Equal equal) {
    for (int j = 0; j <= w; ++j) dp[j] = Edit ? j : 0;
    for (int i = 0; i < h; ++i) {
        int diag = dp[0];
        if constexpr (Edit) ++dp[0];
        for (int j = 0; j < w; ++j) {
            int up = dp[j + 1];
            if (equal(i, j)) dp[j + 1] = diag + !Edit;
            else if constexpr (Edit) dp[j + 1] = 1 + std::min({diag, up, dp[j]});
            else dp[j + 1] = std::max(up, dp[j]);
            diag = up;
        }
    }
}

// Enumerate diagonal steps of one optimal alignment in increasing order.
// Reuse both rows throughout the recursion, including on unbalanced splits.
template <bool Edit, class Equal, class Emit, class FastRow = std::nullptr_t>
void hirschberg(int n, int m, Equal equal, Emit emit, FastRow fast_row = nullptr) {
    const bool flip = n < m;
    if (flip) std::swap(n, m);
    if (!m) return;
    auto same = [&](int i, int j) { return flip ? equal(j, i) : equal(i, j); };
    auto diagonal = [&](int i, int j) {
        if (flip) emit(j, i);
        else emit(i, j);
    };
    std::vector<int> front(m + 1), back(m + 1);
    auto row = [&](std::vector<int>& dp, int i0, int j0, int h, int w, int step) {
        if constexpr (!std::is_same_v<FastRow, std::nullptr_t>) {
            if (fast_row(dp, i0, j0, h, w, step)) return;
        }
        alignment_row<Edit>(dp, h, w, [&](int i, int j) {
            return same(i0 + i * step, j0 + j * step);
        });
    };
    auto solve = [&](auto& self, int i, int r, int j, int t) -> void {
        while (i < r && j < t && same(i, j)) diagonal(i++, j++);
        if (i == r || j == t) return;
        if (r - i == 1 || t - j == 1) {
            for (int x = i; x < r; ++x) {
                for (int y = j; y < t; ++y) if (same(x, y)) {
                    diagonal(x, y);
                    return;
                }
            }
            if constexpr (Edit) diagonal(i, j);
            return;
        }
        int mid = i + (r - i) / 2, w = t - j;
        row(front, i, j, mid - i, w, 1);
        row(back, r - 1, t - 1, r - mid, w, -1);
        int cut = 0;
        for (int k = 1; k <= w; ++k) {
            int a = front[k] + back[w - k], b = front[cut] + back[w - cut];
            if (Edit ? a < b : a > b) cut = k;
        }
        self(self, i, mid, j, j + cut);
        self(self, mid, r, j + cut, t);
    };
    solve(solve, 0, n, 0, m);
}

}  // namespace m1une::string::detail

#endif  // M1UNE_STRING_DETAIL_HIRSCHBERG_HPP
