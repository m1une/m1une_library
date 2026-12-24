#ifndef M1UNE_STRING_LEVENSHTEIN_DISTANCE_HPP
#define M1UNE_STRING_LEVENSHTEIN_DISTANCE_HPP 1

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <type_traits>
#include <vector>

#include "detail/hirschberg.hpp"
#include "detail/symbols.hpp"

namespace m1une {
namespace string {

namespace levenshtein_distance_detail {

template <class RowSequence, class ColumnSequence>
int solve(const RowSequence& rows, const ColumnSequence& columns) {
    int row_count = int(rows.size());
    int column_count = int(columns.size());
    std::vector<int> distance(column_count + 1);
    for (int column = 0; column <= column_count; column++) distance[column] = column;

    for (int row = 1; row <= row_count; row++) {
        int diagonal = distance[0];
        distance[0] = row;
        for (int column = 1; column <= column_count; column++) {
            int above = distance[column];
            int substitution = diagonal + (rows[row - 1] == columns[column - 1] ? 0 : 1);
            distance[column] =
                std::min({above + 1, distance[column - 1] + 1, substitution});
            diagonal = above;
        }
    }
    return distance[column_count];
}

template <class RowSequence, class ColumnSequence>
int solve_bounded(const RowSequence& rows, const ColumnSequence& columns,
                  int max_distance) {
    int row_count = int(rows.size());
    int column_count = int(columns.size());
    assert(column_count <= row_count);
    if (row_count - column_count > max_distance) return max_distance + 1;
    if (max_distance >= row_count) return solve(rows, columns);

    int infinity = max_distance + 1;
    int previous_left = 0;
    int previous_right = std::min(column_count, max_distance);
    std::vector<int> previous(previous_right + 1);
    for (int column = 0; column <= previous_right; column++) previous[column] = column;
    std::vector<int> current;

    for (int row = 1; row <= row_count; row++) {
        int current_left = std::max(0, row - max_distance);
        int current_right = int(std::min<long long>(column_count,
                                                    static_cast<long long>(row) + max_distance));
        current.assign(current_right - current_left + 1, infinity);

        for (int column = current_left; column <= current_right; column++) {
            int best = infinity;
            if (previous_left <= column && column <= previous_right) {
                best = std::min(best, previous[column - previous_left] + 1);
            }
            if (current_left < column) {
                best = std::min(best, current[column - current_left - 1] + 1);
            }
            if (0 < column && previous_left <= column - 1 && column - 1 <= previous_right) {
                int substitution = previous[column - 1 - previous_left] +
                                   (rows[row - 1] == columns[column - 1] ? 0 : 1);
                best = std::min(best, substitution);
            }
            current[column - current_left] = std::min(best, infinity);
        }

        previous.swap(current);
        previous_left = current_left;
        previous_right = current_right;
    }
    return previous[column_count - previous_left];
}

// Myers' bit-vector DP. Each bit stores the sign of a vertical
// difference. The horizontal difference at a word boundary is the
// incoming carry of the next word, including carries of -1.
template <class Text, class Pattern>
int byte_distance(const Text& text, const Pattern& pattern) {
    using Word = std::uint64_t;
    const int m = int(pattern.size());
    if (!m) return int(text.size());
    const int words = 1 + (m - 1) / 64;
    int row[256] = {};
    int rows = 1;  // Absent symbols share the all-zero mask.
    for (int i = 0; i < m; ++i) {
        int& index = row[static_cast<unsigned char>(pattern[i])];
        if (!index) index = rows++;
    }
    std::vector<Word> masks(std::size_t(rows) * words), positive(words, ~Word(0)), negative(words);
    for (int i = 0; i < m; ++i) {
        int index = row[static_cast<unsigned char>(pattern[i])];
        masks[std::size_t(index) * words + i / 64] |= Word(1) << (i % 64);
    }
    int score = m;
    for (int i = 0; i < int(text.size()); ++i) {
        int index = row[static_cast<unsigned char>(text[i])];
        const Word* mask = masks.data() + std::size_t(index) * words;
        int carry = 1;
        for (int j = 0; j < words; ++j) {
            Word p = positive[j], n = negative[j];
            Word vertical = mask[j] | n;
            Word eq = mask[j] | Word(carry < 0);
            Word horizontal = (((eq & p) + p) ^ p) | eq;
            Word plus = n | ~(horizontal | p), minus = p & horizontal;
            int high = j + 1 == words ? (m - 1) % 64 : 63;
            int next = int((plus >> high) & 1) - int((minus >> high) & 1);
            plus = (plus << 1) | Word(carry > 0);
            minus = (minus << 1) | Word(carry < 0);
            positive[j] = minus | ~(vertical | plus);
            negative[j] = plus & vertical;
            carry = next;
        }
        score += carry;
    }
    return score;
}

}  // namespace levenshtein_distance_detail

// Entry [i][j] compares the first i symbols of a with the first j of b.
template <class Sequence1, class Sequence2>
std::vector<std::vector<int>> levenshtein_distance_dp(const Sequence1& a, const Sequence2& b) {
    const auto& first = detail::symbols(a);
    const auto& second = detail::symbols(b);
    const int n = int(first.size()), m = int(second.size());
    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(m + 1));
    for (int j = 0; j <= m; j++) dp[0][j] = j;
    for (int i = 1; i <= n; i++) {
        dp[i][0] = i;
        for (int j = 1; j <= m; j++) {
            const int substitution = dp[i - 1][j - 1] + (first[i - 1] == second[j - 1] ? 0 : 1);
            dp[i][j] = std::min({dp[i - 1][j] + 1, dp[i][j - 1] + 1, substitution});
        }
    }
    return dp;
}

// Returns the minimum number of insertions, deletions, and substitutions
// needed to transform first into second.
template <class Sequence1, class Sequence2>
int levenshtein_distance(const Sequence1& a, const Sequence2& b) {
    const auto& first = detail::symbols(a);
    const auto& second = detail::symbols(b);
    using A = std::remove_cvref_t<decltype(first[0])>;
    using B = std::remove_cvref_t<decltype(second[0])>;
    if constexpr (std::is_same_v<A, B> && std::is_integral_v<A> && sizeof(A) == 1) {
        if (first.size() < second.size()) {
            return levenshtein_distance_detail::byte_distance(second, first);
        }
        return levenshtein_distance_detail::byte_distance(first, second);
    }
    if (first.size() < second.size()) {
        return levenshtein_distance_detail::solve(second, first);
    }
    return levenshtein_distance_detail::solve(first, second);
}

// Returns the exact distance when it is at most max_distance, and
// max_distance + 1 otherwise.
template <class Sequence1, class Sequence2>
int levenshtein_distance(const Sequence1& a, const Sequence2& b,
                         int max_distance) {
    assert(0 <= max_distance);
    const auto& first = detail::symbols(a);
    const auto& second = detail::symbols(b);
    if (first.size() < second.size()) {
        return levenshtein_distance_detail::solve_bounded(second, first, max_distance);
    }
    return levenshtein_distance_detail::solve_bounded(first, second, max_distance);
}

struct LevenshteinEdit {
    enum class Type { Insert, Erase, Replace };
    Type type;
    int i, j;  // Prefix lengths consumed in the original source and target.
};

template <class A, class B>
std::vector<LevenshteinEdit> levenshtein_edit_script(const A& first, const B& second) {
    const auto& a = detail::symbols(first);
    const auto& b = detail::symbols(second);
    using Type = LevenshteinEdit::Type;
    std::vector<LevenshteinEdit> edits;
    int i = 0, j = 0;
    auto gaps = [&](int x, int y) {
        while (i < x) edits.push_back({Type::Erase, i++, j});
        while (j < y) edits.push_back({Type::Insert, i, j++});
    };
    detail::hirschberg<true>(int(a.size()), int(b.size()),
        [&](int x, int y) { return a[x] == b[y]; },
        [&](int x, int y) {
            gaps(x, y);
            if (!(a[x] == b[y])) edits.push_back({Type::Replace, x, y});
            ++i;
            ++j;
        });
    gaps(int(a.size()), int(b.size()));
    return edits;
}

}  // namespace string
}  // namespace m1une

#endif  // M1UNE_STRING_LEVENSHTEIN_DISTANCE_HPP
