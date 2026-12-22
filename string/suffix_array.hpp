#ifndef M1UNE_STRING_SUFFIX_ARRAY_HPP
#define M1UNE_STRING_SUFFIX_ARRAY_HPP 1

#include <algorithm>
#include <cassert>
#include <limits>
#include <numeric>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

#include "detail/symbols.hpp"

namespace m1une {
namespace string {
namespace detail {

// Input ends in a unique 0. All other symbols lie in [1, alphabet).
inline std::vector<int> induced_suffix_array(const std::vector<int>& s, int alphabet) {
    assert(s.size() <= std::numeric_limits<int>::max());
    const int n = int(s.size());
    std::vector<int> sa(n);
    if (n <= 40) {
        std::iota(sa.begin(), sa.end(), 0);
        if (n <= 10) {
            std::sort(sa.begin(), sa.end(), [&](int a, int b) {
                if (a == b) return false;
                while (s[a] == s[b]) ++a, ++b;
                return s[a] < s[b];
            });
            return sa;
        }
        std::vector<int> rank = s, next(n);
        for (int width = 1; width < n; width *= 2) {
            auto key = [&](int i) {
                return std::pair(rank[i], i + width < n ? rank[i + width] : -1);
            };
            std::sort(sa.begin(), sa.end(), [&](int a, int b) { return key(a) < key(b); });
            next[sa[0]] = 0;
            for (int i = 1; i < n; ++i) {
                next[sa[i]] = next[sa[i - 1]] + (key(sa[i]) != key(sa[i - 1]));
            }
            rank.swap(next);
            if (rank[sa.back()] == n - 1) break;
        }
        return sa;
    }

    std::vector<unsigned char> small(n);
    small.back() = 1;
    for (int i = n - 2; i >= 0; --i) {
        small[i] = s[i] == s[i + 1] ? small[i + 1] : s[i] < s[i + 1];
    }
    auto is_lms = [&](int i) { return i > 0 && small[i] && !small[i - 1]; };
    std::vector<int> lms;
    lms.reserve(n / 2);
    for (int i = 1; i < n; ++i) {
        if (is_lms(i)) lms.push_back(i);
    }
    std::vector<int> end(alphabet), cursor(alphabet);
    for (int c : s) ++end[c];
    std::partial_sum(end.begin(), end.end(), end.begin());
    auto induce = [&](const std::vector<int>& seeds) {
        std::fill(sa.begin(), sa.end(), -1);
        cursor = end;
        for (auto it = seeds.rbegin(); it != seeds.rend(); ++it) {
            sa[--cursor[s[*it]]] = *it;
        }
        // Induce L predecessors at bucket heads and S predecessors at tails.
        cursor[0] = 0;
        std::copy(end.begin(), end.end() - 1, cursor.begin() + 1);
        for (int i = 0; i < n; ++i) {
            int j = sa[i] - 1;
            if (j >= 0 && !small[j]) sa[cursor[s[j]]++] = j;
        }
        cursor = end;
        for (int i = n - 1; i >= 0; --i) {
            int j = sa[i] - 1;
            if (j >= 0 && small[j]) sa[--cursor[s[j]]] = j;
        }
    };
    induce(lms);

    // Each LMS substring includes the next LMS position. Adjacent comparisons
    // scan each substring at most twice. LMS positions are never adjacent.
    const int m = int(lms.size());
    std::vector<int> sorted;
    sorted.reserve(m);
    for (int i : sa) {
        if (is_lms(i)) sorted.push_back(i);
    }
    auto equal = [&](int a, int b) {
        for (int k = 0; ; ++k) {
            if (s[a + k] != s[b + k] || small[a + k] != small[b + k]) return false;
            if (k && (is_lms(a + k) || is_lms(b + k))) return is_lms(a + k) && is_lms(b + k);
        }
    };
    std::vector<int> name(n / 2);
    int classes = 1;
    for (int i = 0; i < m; ++i) {
        if (i && !equal(sorted[i - 1], sorted[i])) ++classes;
        name[(sorted[i] - 1) / 2] = classes - 1;
    }
    if (classes < m) {
        std::vector<int> reduced(m);
        for (int i = 0; i < m; ++i) reduced[i] = name[(lms[i] - 1) / 2];
        auto order = induced_suffix_array(reduced, classes);
        for (int i = 0; i < m; ++i) sorted[i] = lms[order[i]];
    }
    induce(sorted);
    return sa;
}

inline std::vector<int> suffixes_without_sentinel(const std::vector<int>& keys, int alphabet) {
    auto sa = induced_suffix_array(keys, alphabet);
    sa.erase(sa.begin());
    return sa;
}

}  // namespace detail

// Dense integer alphabet [0, upper], with no coordinate compression.
inline std::vector<int> suffix_array(const std::vector<int>& sequence, int upper) {
    assert(0 <= upper && upper <= std::numeric_limits<int>::max() - 2);
    std::vector<int> keys(sequence.size() + 1);
    for (std::size_t i = 0; i < sequence.size(); ++i) {
        assert(0 <= sequence[i] && sequence[i] <= upper);
        keys[i] = sequence[i] + 1;
    }
    return detail::suffixes_without_sentinel(keys, upper + 2);
}

template <class Sequence>
std::vector<int> suffix_array(const Sequence& sequence) {
    using Value = std::remove_cvref_t<decltype(sequence[0])>;
    std::vector<Value> sorted(sequence.begin(), sequence.end());
    std::sort(sorted.begin(), sorted.end());
    sorted.erase(std::unique(sorted.begin(), sorted.end()), sorted.end());
    std::vector<int> keys(sequence.size() + 1);
    for (std::size_t i = 0; i < sequence.size(); ++i) {
        auto it = std::lower_bound(sorted.begin(), sorted.end(), sequence[i]);
        keys[i] = int(it - sorted.begin()) + 1;
    }
    return detail::suffixes_without_sentinel(keys, int(sorted.size()) + 1);
}

inline std::vector<int> suffix_array(std::string_view text) {
    std::vector<int> keys(text.size() + 1);
    for (std::size_t i = 0; i < text.size(); ++i) keys[i] = static_cast<unsigned char>(text[i]) + 1;
    return detail::suffixes_without_sentinel(keys, 257);
}

inline std::vector<int> suffix_array(const std::string& text) {
    return suffix_array(std::string_view(text));
}

template <std::size_t N>
std::vector<int> suffix_array(const char (&text)[N]) {
    return suffix_array(detail::symbols(text));
}

template <class Sequence>
std::vector<int> lcp_array(const Sequence& sequence, const std::vector<int>& suffixes) {
    int n = int(detail::symbols(sequence).size());
    assert(int(suffixes.size()) == n);
    if (n == 0) return {};

    std::vector<int> rank(n);
    for (int i = 0; i < n; i++) {
        assert(0 <= suffixes[i] && suffixes[i] < n);
        rank[suffixes[i]] = i;
    }

    std::vector<int> lcp(n - 1);
    int common = 0;
    for (int i = 0; i < n; i++) {
        int position = rank[i];
        if (position == n - 1) {
            common = 0;
            continue;
        }
        int j = suffixes[position + 1];
        while (
            i + common < n &&
            j + common < n &&
            sequence[i + common] == sequence[j + common]
        ) {
            common++;
        }
        lcp[position] = common;
        if (common > 0) common--;
    }
    return lcp;
}

}  // namespace string
}  // namespace m1une

#endif  // M1UNE_STRING_SUFFIX_ARRAY_HPP
