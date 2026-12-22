#ifndef M1UNE_DS_STATIC_RANGE_MEX_HPP
#define M1UNE_DS_STATIC_RANGE_MEX_HPP 1

#include <algorithm>
#include <cassert>
#include <concepts>
#include <limits>
#include <utility>
#include <vector>

#include "../detail/persistent_point_index.hpp"

namespace m1une::ds {

class StaticRangeMex {
    detail::PersistentPointIndex _tree;
    std::vector<int> _roots = {0};
    int _limit = 0;

   public:
    StaticRangeMex() = default;

    template <std::integral T>
    explicit StaticRangeMex(const std::vector<T>& values, int required = 1) {
        assert(required >= 1 && values.size() < std::numeric_limits<int>::max());
        const int n = int(values.size());
        _limit = n / required;
        _roots.reserve(n + 1);
        std::vector<std::vector<int>> positions(required == 1 ? 0 : _limit);
        for (int i = 0; i < n; ++i) {
            int root = _roots.back();
            // Values >= limit cannot affect the answer by pigeonhole.
            if (values[i] >= 0 && std::cmp_less(+values[i], _limit)) {
                const int x = int(values[i]);
                int last = i + 1;
                if (required > 1) {
                    auto& seen = positions[x];
                    seen.push_back(last);
                    last = int(seen.size()) < required ? 0 : seen[seen.size() - required];
                }
                if (last) {
                    root = _tree.update(root, 0, _limit, x,
                                        [last](int) { return last; },
                                        [](int a, int b) { return std::min(a, b); });
                }
            }
            _roots.push_back(root);
        }
    }

    int size() const { return int(_roots.size()) - 1; }
    bool empty() const { return size() == 0; }

    int mex(int l, int r) const {
        assert(0 <= l && l <= r && r <= size());
        int id = _roots[r];
        // Positions are one-based, with 0 for insufficient occurrences.
        if (_tree[id].value > l) return _limit;
        int low = 0, high = _limit;
        while (high - low > 1) {
            const int mid = low + (high - low) / 2;
            const int left = _tree[id].left;
            if (_tree[left].value <= l) {
                id = left;
                high = mid;
            } else {
                id = _tree[id].right;
                low = mid;
            }
        }
        return low;
    }
};

}  // namespace m1une::ds

#endif  // M1UNE_DS_STATIC_RANGE_MEX_HPP
