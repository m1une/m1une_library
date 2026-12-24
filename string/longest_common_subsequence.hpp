#ifndef M1UNE_STRING_LONGEST_COMMON_SUBSEQUENCE_HPP
#define M1UNE_STRING_LONGEST_COMMON_SUBSEQUENCE_HPP 1

#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cstdint>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

#include "../algo/sequence/occurrence_index.hpp"
#include "detail/hirschberg.hpp"
#include "detail/symbols.hpp"

namespace m1une {
namespace string {

struct LongestCommonSubsequence {
    std::vector<std::pair<int, int>> matches;

    int length() const {
        return int(matches.size());
    }

    bool empty() const {
        return matches.empty();
    }

    std::vector<int> first_indices() const {
        std::vector<int> result;
        result.reserve(matches.size());
        for (auto [i, j] : matches) {
            (void)j;
            result.push_back(i);
        }
        return result;
    }

    std::vector<int> second_indices() const {
        std::vector<int> result;
        result.reserve(matches.size());
        for (auto [i, j] : matches) {
            (void)i;
            result.push_back(j);
        }
        return result;
    }

    template <class Sequence>
    std::vector<std::remove_cv_t<std::remove_reference_t<decltype(std::declval<const Sequence&>()[0])>>>
    values_from_first(const Sequence& first) const {
        using Value = std::remove_cv_t<std::remove_reference_t<decltype(std::declval<const Sequence&>()[0])>>;
        std::vector<Value> result;
        result.reserve(matches.size());
        for (auto [i, j] : matches) {
            (void)j;
            result.push_back(first[i]);
        }
        return result;
    }

    template <class Sequence>
    std::vector<std::remove_cv_t<std::remove_reference_t<decltype(std::declval<const Sequence&>()[0])>>>
    values_from_second(const Sequence& second) const {
        using Value = std::remove_cv_t<std::remove_reference_t<decltype(std::declval<const Sequence&>()[0])>>;
        std::vector<Value> result;
        result.reserve(matches.size());
        for (auto [i, j] : matches) {
            (void)i;
            result.push_back(second[j]);
        }
        return result;
    }
};

namespace detail {

// Bit j records whether extending the column prefix to j + 1 raises the
// value. A step of -1 computes the suffix row without reversing either input.
inline std::vector<std::uint64_t> byte_lcs_bits(
    const char* rows, int h, const char* columns, int w, int step = 1
) {
    using Word = std::uint64_t;
    const std::size_t words = (std::size_t(w) + 63) / 64;
    std::array<int, 256> row;
    row.fill(-1);
    int alphabet = 0;
    for (int j = 0; j < w; ++j) {
        unsigned char c = columns[j * step];
        if (row[c] == -1) row[c] = alphabet++;
    }
    std::vector<Word> matches(alphabet * words), dp(words);
    for (int j = 0; j < w; ++j) {
        int r = row[static_cast<unsigned char>(columns[j * step])];
        matches[r * words + j / 64] |= Word(1) << (j % 64);
    }
    for (int k = 0; k < h; ++k) {
        unsigned char c = rows[k * step];
        if (row[c] == -1) continue;
        const Word* mask = matches.data() + row[c] * words;
        // x & ~(x - ((dp << 1) | 1)), with carry and borrow across words.
        Word carry = 1, borrow = 0;
        for (std::size_t i = 0; i < words; i++) {
            const Word x = dp[i] | mask[i];
            const Word y = (dp[i] << 1) | carry;
            carry = dp[i] >> 63;
            const Word diff = x - y - borrow;
            borrow = x < y || (x == y && borrow);
            dp[i] = x & ~diff;
        }
    }
    return dp;
}

inline void byte_lcs_row(std::vector<int>& dp, const char* rows, int h,
                         const char* columns, int w, int step = 1) {
    const auto bits = byte_lcs_bits(rows, h, columns, w, step);
    dp[0] = 0;
    for (int j = 0; j < w; ++j) {
        dp[j + 1] = dp[j] + int((bits[j / 64] >> (j % 64)) & 1);
    }
}

template <class A, class B>
inline constexpr bool byte_lcs_inputs = is_byte_string<std::remove_cvref_t<A>> &&
                                        is_byte_string<std::remove_cvref_t<B>>;

}  // namespace detail

template <class FirstSequence, class SecondSequence>
int longest_common_subsequence_length(const FirstSequence& first, const SecondSequence& second) {
    const auto& a = detail::symbols(first);
    const auto& b = detail::symbols(second);
    const int n = int(a.size());
    const int m = int(b.size());
    if (n == 0 || m == 0) return 0;
    if constexpr (detail::byte_lcs_inputs<decltype(a), decltype(b)>) {
        if (std::min(n, m) >= 64) {
            const auto bits = n >= m ? detail::byte_lcs_bits(a.data(), n, b.data(), m)
                                     : detail::byte_lcs_bits(b.data(), m, a.data(), n);
            int length = 0;
            for (auto word : bits) length += std::popcount(word);
            return length;
        }
    }
    std::vector<int> dp(std::min(n, m) + 1);
    if (m <= n) {
        detail::alignment_row<false>(dp, n, m, [&](int i, int j) { return a[i] == b[j]; });
    } else {
        detail::alignment_row<false>(dp, m, n, [&](int i, int j) { return a[j] == b[i]; });
    }
    return dp.back();
}

// Entry j is LCS(first, second[0, j)). The column sequence stays fixed.
template <class A, class B>
std::vector<int> longest_common_subsequence_prefix_lengths(const A& first, const B& second) {
    const auto& a = detail::symbols(first);
    const auto& b = detail::symbols(second);
    const int n = int(a.size()), m = int(b.size());
    std::vector<int> dp(m + 1);
    if (!n || !m) return dp;
    if constexpr (detail::byte_lcs_inputs<decltype(a), decltype(b)>) {
        if (m >= 64 && n >= 16) {
            detail::byte_lcs_row(dp, a.data(), n, b.data(), m);
            return dp;
        }
    }
    detail::alignment_row<false>(dp, n, m, [&](int i, int j) { return a[i] == b[j]; });
    return dp;
}

// dp[i][j] is the LCS length of first[0, i) and second[0, j).
template <class FirstSequence, class SecondSequence>
std::vector<std::vector<int>> longest_common_subsequence_dp(
    const FirstSequence& first,
    const SecondSequence& second
) {
    int n = int(detail::symbols(first).size());
    int m = int(detail::symbols(second).size());
    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(m + 1, 0));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (first[i] == second[j]) {
                dp[i + 1][j + 1] = dp[i][j] + 1;
            } else {
                dp[i + 1][j + 1] = std::max(dp[i][j + 1], dp[i + 1][j]);
            }
        }
    }
    return dp;
}

template <class FirstSequence, class SecondSequence>
LongestCommonSubsequence longest_common_subsequence(
    const FirstSequence& first,
    const SecondSequence& second
) {
    const auto dp = longest_common_subsequence_dp(first, second);
    int i = int(dp.size()) - 1;
    int j = int(dp.front().size()) - 1;
    LongestCommonSubsequence result;
    result.matches.reserve(dp[i][j]);
    while (i > 0 && j > 0) {
        if (first[i - 1] == second[j - 1]) {
            result.matches.emplace_back(i - 1, j - 1);
            i--;
            j--;
        } else if (dp[i - 1][j] >= dp[i][j - 1]) {
            i--;
        } else {
            j--;
        }
    }
    std::reverse(result.matches.begin(), result.matches.end());
    return result;
}

template <class A, class B>
LongestCommonSubsequence longest_common_subsequence_linear_space(const A& first, const B& second) {
    const auto& a = detail::symbols(first);
    const auto& b = detail::symbols(second);
    LongestCommonSubsequence result;
    auto equal = [&](int i, int j) { return a[i] == b[j]; };
    auto emit = [&](int i, int j) { result.matches.emplace_back(i, j); };
    if constexpr (detail::byte_lcs_inputs<decltype(a), decltype(b)>) {
        // Match Hirschberg's orientation so the work buffers use the shorter side.
        std::string_view rows = a, columns = b;
        if (rows.size() < columns.size()) std::swap(rows, columns);
        auto fast_row = [&](std::vector<int>& dp, int i, int j, int h, int w, int step) {
            if (w < 128 || h < 16) return false;
            detail::byte_lcs_row(dp, rows.data() + i, h, columns.data() + j, w, step);
            return true;
        };
        detail::hirschberg<false>(int(a.size()), int(b.size()), equal, emit, fast_row);
    } else {
        detail::hirschberg<false>(int(a.size()), int(b.size()), equal, emit);
    }
    return result;
}

namespace detail {

template <bool Restore, class A, class B>
auto sparse_lcs(const A& a, const B& b) {
    using Key = std::common_type_t<decltype(a[0]), decltype(b[0])>;
    auto index = [&] {
        if constexpr (std::is_same_v<Key, std::remove_cvref_t<decltype(b[0])>>) {
            return algo::OccurrenceIndex<Key>(b);
        } else {
            return algo::OccurrenceIndex<Key>(std::vector<Key>(b.begin(), b.end()));
        }
    }();
    struct Match {
        int i, j;
        std::size_t previous;
    };
    std::vector<Match> history;
    std::vector<std::size_t> head;
    std::vector<int> tails;
    for (int i = 0; i < int(a.size()); ++i) {
        auto positions = index.positions(a[i]);
        // Descending order prevents using a[i] twice in one subsequence.
        for (auto it = positions.rbegin(); it != positions.rend(); ++it) {
            int j = *it;
            auto at = std::lower_bound(tails.begin(), tails.end(), j);
            if (at != tails.end() && *at == j) continue;
            std::size_t k = at - tails.begin();
            if (at == tails.end()) tails.push_back(j);
            else *at = j;
            if constexpr (Restore) {
                history.push_back({i, j, k ? head[k - 1] : 0});
                if (k == head.size()) head.push_back(0);
                head[k] = history.size() - 1;
            }
        }
    }
    if constexpr (Restore) {
        LongestCommonSubsequence result;
        result.matches.resize(tails.size());
        std::size_t at = head.empty() ? 0 : head.back();
        for (std::size_t k = tails.size(); k > 0; --k) {
            const auto& match = history[at];
            result.matches[k - 1] = {match.i, match.j};
            at = match.previous;
        }
        return result;
    } else {
        return int(tails.size());
    }
}

}  // namespace detail

template <class A, class B>
int sparse_longest_common_subsequence_length(const A& first, const B& second) {
    return detail::sparse_lcs<false>(detail::symbols(first), detail::symbols(second));
}

template <class A, class B>
LongestCommonSubsequence sparse_longest_common_subsequence(const A& first, const B& second) {
    return detail::sparse_lcs<true>(detail::symbols(first), detail::symbols(second));
}

}  // namespace string
}  // namespace m1une

#endif  // M1UNE_STRING_LONGEST_COMMON_SUBSEQUENCE_HPP
