#ifndef M1UNE_STRING_LONGEST_COMMON_EXTENSION_HPP
#define M1UNE_STRING_LONGEST_COMMON_EXTENSION_HPP 1

#include <algorithm>
#include <cassert>
#include <string>
#include <utility>
#include <vector>

#include "../ds/range_query/linear_rmq.hpp"
#include "suffix_array.hpp"

namespace m1une {
namespace string {

template <class Sequence = std::string>
struct LongestCommonExtension {
   private:
    Sequence _sequence;
    std::vector<int> _suffix_array;
    std::vector<int> _rank;
    m1une::ds::LinearRMQ<int> _lcp;

    void build() {
        int n = int(_sequence.size());
        _suffix_array = m1une::string::suffix_array(_sequence);
        _rank.assign(n, 0);
        for (int i = 0; i < n; i++) {
            _rank[_suffix_array[i]] = i;
        }

        _lcp = m1une::ds::LinearRMQ<int>(m1une::string::lcp_array(_sequence, _suffix_array));
    }

   public:
    LongestCommonExtension() = default;

    explicit LongestCommonExtension(const Sequence& sequence) : _sequence(sequence) {
        build();
    }

    explicit LongestCommonExtension(Sequence&& sequence) : _sequence(std::move(sequence)) {
        build();
    }

    int size() const {
        return int(_sequence.size());
    }

    bool empty() const {
        return _sequence.empty();
    }

    const Sequence& sequence() const {
        return _sequence;
    }

    const std::vector<int>& suffix_array() const {
        return _suffix_array;
    }

    const std::vector<int>& rank() const {
        return _rank;
    }

    const std::vector<int>& lcp_array() const {
        return _lcp.values();
    }

    int longest_common_extension(int i, int j) const {
        int n = size();
        assert(0 <= i && i <= n);
        assert(0 <= j && j <= n);
        if (i == j) return n - i;
        if (i == n || j == n) return 0;

        int left = _rank[i];
        int right = _rank[j];
        if (left > right) std::swap(left, right);
        return _lcp.prod(left, right);
    }

    int longest_common_extension(int i, int j, int limit) const {
        assert(0 <= limit);
        return std::min(longest_common_extension(i, j), limit);
    }

    int lcp(int i, int j) const {
        return longest_common_extension(i, j);
    }

    int operator()(int i, int j) const {
        return longest_common_extension(i, j);
    }

    int compare_suffix(int i, int j) const {
        int n = size();
        assert(0 <= i && i <= n);
        assert(0 <= j && j <= n);
        if (i == j) return 0;
        if (i == n) return -1;
        if (j == n) return 1;
        return _rank[i] < _rank[j] ? -1 : 1;
    }

    int compare(int l1, int r1, int l2, int r2) const {
        int n = size();
        assert(0 <= l1 && l1 <= r1 && r1 <= n);
        assert(0 <= l2 && l2 <= r2 && r2 <= n);
        int len1 = r1 - l1;
        int len2 = r2 - l2;
        int common = longest_common_extension(l1, l2, std::min(len1, len2));
        if (common == len1 && common == len2) return 0;
        if (common == len1) return -1;
        if (common == len2) return 1;
        // A mismatch inside both ranges has the same order as the full suffixes.
        return _rank[l1] < _rank[l2] ? -1 : 1;
    }
};

}  // namespace string
}  // namespace m1une

#endif  // M1UNE_STRING_LONGEST_COMMON_EXTENSION_HPP
