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

// Bit i records whether extending the prefix to i + 1 raises the DP value.
inline int byte_lcs_length(std::string_view a, std::string_view b) {
    if (a.size() > b.size()) std::swap(a, b);
    using Word = std::uint64_t;
    const std::size_t words = (a.size() + 63) / 64;
    std::array<int, 256> row;
    row.fill(-1);
    int alphabet = 0;
    for (unsigned char c : a) {
        if (row[c] == -1) row[c] = alphabet++;
    }
    std::vector<Word> matches(alphabet * words), dp(words);
    for (std::size_t i = 0; i < a.size(); i++) {
        int r = row[static_cast<unsigned char>(a[i])];
        matches[r * words + i / 64] |= Word(1) << (i % 64);
    }
    for (unsigned char c : b) {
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
    int length = 0;
    for (Word word : dp) length += std::popcount(word);
    return length;
}

}  // namespace detail

template <class FirstSequence, class SecondSequence>
int longest_common_subsequence_length(const FirstSequence& first, const SecondSequence& second) {
    const auto& a = detail::symbols(first);
    const auto& b = detail::symbols(second);
    const int n = int(a.size());
    const int m = int(b.size());
    if (n == 0 || m == 0) return 0;
    if constexpr (detail::is_byte_string<std::remove_cvref_t<decltype(a)>> &&
                  detail::is_byte_string<std::remove_cvref_t<decltype(b)>>) {
        if (std::min(n, m) >= 64) {
            return detail::byte_lcs_length(a, b);
        }
    }
    if (m <= n) {
        std::vector<int> dp(m + 1, 0);
        for (int i = 0; i < n; i++) {
            int diagonal = 0;
            for (int j = 0; j < m; j++) {
                int up = dp[j + 1];
                if (first[i] == second[j]) {
                    dp[j + 1] = diagonal + 1;
                } else {
                    dp[j + 1] = std::max(dp[j + 1], dp[j]);
                }
                diagonal = up;
            }
        }
        return dp[m];
    } else {
        std::vector<int> dp(n + 1, 0);
        for (int j = 0; j < m; j++) {
            int diagonal = 0;
            for (int i = 0; i < n; i++) {
                int up = dp[i + 1];
                if (first[i] == second[j]) {
                    dp[i + 1] = diagonal + 1;
                } else {
                    dp[i + 1] = std::max(dp[i + 1], dp[i]);
                }
                diagonal = up;
            }
        }
        return dp[n];
    }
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

}  // namespace string
}  // namespace m1une

#endif  // M1UNE_STRING_LONGEST_COMMON_SUBSEQUENCE_HPP
