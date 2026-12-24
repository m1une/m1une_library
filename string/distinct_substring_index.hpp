#ifndef M1UNE_STRING_DISTINCT_SUBSTRING_INDEX_HPP
#define M1UNE_STRING_DISTINCT_SUBSTRING_INDEX_HPP 1

#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

#include "../ds/range_query/linear_rmq.hpp"
#include "suffix_array.hpp"

namespace m1une::string {

class DistinctSubstringIndex {
    std::vector<int> sa, pos;
    ds::LinearRMQ<int> lcp;
    std::vector<long long> prefix;

    int shared(int i) const { return i == 0 ? 0 : lcp.values()[i - 1]; }

    int first(int i, int len) const {
        int l = 0, r = i;
        while (l < r) {
            int m = l + (r - l) / 2;
            if (lcp.prod(m, i) >= len) r = m;
            else l = m + 1;
        }
        return l;
    }

public:
    template <class Sequence>
    explicit DistinctSubstringIndex(const Sequence& text)
        : sa(suffix_array(text)), pos(sa.size()), lcp(lcp_array(text, sa)),
          prefix(sa.size() + 1) {
        const int n = int(sa.size());
        for (int i = 0; i < n; ++i) {
            pos[sa[i]] = i;
            // Shorter prefixes have already occurred on a previous suffix.
            prefix[i + 1] = prefix[i] + (n - sa[i] - shared(i));
        }
    }

    long long size() const { return prefix.back(); }

    std::pair<int, int> kth(long long k) const {
        assert(0 <= k && k < size());
        int i = int(std::upper_bound(prefix.begin(), prefix.end(), k) - prefix.begin()) - 1;
        return {sa[i], sa[i] + shared(i) + int(k - prefix[i]) + 1};
    }

    long long rank(int l, int r) const {
        assert(0 <= l && l < r && r <= int(sa.size()));
        int i = first(pos[l], r - l);
        return prefix[i] + (r - l - shared(i) - 1);
    }

    int count_occurrences(int l, int r) const {
        assert(0 <= l && l < r && r <= int(sa.size()));
        int i = pos[l], lo = i, hi = int(sa.size());
        while (hi - lo > 1) {
            int m = lo + (hi - lo) / 2;
            if (lcp.prod(i, m) >= r - l) lo = m;
            else hi = m;
        }
        return hi - first(i, r - l);
    }
};

}  // namespace m1une::string

#endif  // M1UNE_STRING_DISTINCT_SUBSTRING_INDEX_HPP
