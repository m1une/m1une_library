#ifndef M1UNE_STRING_SUBSTRING_SEARCH_HPP
#define M1UNE_STRING_SUBSTRING_SEARCH_HPP 1

#include <cassert>
#include <string>
#include <utility>

#include "../ds/wavelet_matrix/wavelet_matrix.hpp"
#include "longest_common_extension.hpp"

namespace m1une::string {

// Index the suffix starts by rank for occurrences fully contained in [l, r).
template <class Sequence = std::string>
class SubstringSearch {
    LongestCommonExtension<Sequence> _lce;
    m1une::ds::WaveletMatrix<int> _starts;

   public:
    explicit SubstringSearch(Sequence sequence)
        : _lce(std::move(sequence)), _starts(_lce.suffix_array()) {}

    int size() const { return _lce.size(); }
    const LongestCommonExtension<Sequence>& lce() const { return _lce; }

    template <class Pattern>
    std::pair<int, int> equal_range(const Pattern& pattern) const {
        return _lce.equal_range(pattern);
    }

    template <class Pattern>
    int count_occurrences(const Pattern& pattern) const {
        return _lce.count_occurrences(pattern);
    }

    template <class Pattern>
    int count_occurrences(const Pattern& pattern, int l, int r) const {
        assert(0 <= l && l <= r && r <= size());
        const int m = int(detail::symbols(pattern).size());
        if (!m) return r - l + 1;
        if (m > r - l) return 0;
        auto [a, b] = equal_range(pattern);
        return _starts.range_freq(a, b, l, r - m + 1);
    }

    // k is zero-based in text order, including overlapping matches.
    template <class Pattern>
    int kth_occurrence(const Pattern& pattern, int l, int r, int k) const {
        assert(0 <= l && l <= r && r <= size() && k >= 0);
        const int m = int(detail::symbols(pattern).size());
        if (m > r - l || k > r - l - m) return -1;
        if (!m) return l + k;
        auto [a, b] = equal_range(pattern);
        const int before = _starts.range_freq(a, b, l);
        if (k >= b - a - before) return -1;
        const int pos = _starts.kth_smallest(a, b, before + k);
        return pos <= r - m ? pos : -1;
    }

    template <class Pattern>
    int first_occurrence(const Pattern& pattern, int l, int r) const {
        return kth_occurrence(pattern, l, r, 0);
    }
};

SubstringSearch(const char*) -> SubstringSearch<std::string>;

}  // namespace m1une::string

#endif  // M1UNE_STRING_SUBSTRING_SEARCH_HPP
