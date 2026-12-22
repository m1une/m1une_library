#ifndef M1UNE_DS_PERSISTENT_FREQUENCY_SEGTREE_HPP
#define M1UNE_DS_PERSISTENT_FREQUENCY_SEGTREE_HPP 1

#include <cassert>
#include <limits>
#include <vector>

#include "../detail/persistent_point_index.hpp"

namespace m1une::ds {

// Version zero is empty. Compare two prefix histograms by descending both
// roots together. For selection the difference must be nonnegative at every key.
class PersistentFrequencySegtree {
    int _sigma;
    detail::PersistentPointIndex _tree;
    std::vector<int> _roots = {0};

    int root(int version) const {
        assert(0 <= version && version < version_count());
        return _roots[version];
    }

    int prefix(int a, int b, int upper) const {
        int l = 0, r = _sigma, result = 0;
        while (l < upper && a != b) {
            if (r <= upper) return result + (_tree[b].value - _tree[a].value);
            const int mid = l + (r - l) / 2;
            if (upper <= mid) {
                a = _tree[a].left;
                b = _tree[b].left;
                r = mid;
            } else {
                result += _tree[_tree[b].left].value - _tree[_tree[a].left].value;
                a = _tree[a].right;
                b = _tree[b].right;
                l = mid;
            }
        }
        return result;
    }

   public:
    explicit PersistentFrequencySegtree(int sigma) : _sigma(sigma) {
        assert(sigma >= 0);
    }

    PersistentFrequencySegtree(int sigma, const std::vector<int>& values)
        : PersistentFrequencySegtree(sigma) {
        _roots.reserve(values.size() + 1);
        for (int x : values) add(version_count() - 1, x);
    }

    int version_count() const { return int(_roots.size()); }
    int size(int version) const { return _tree[root(version)].value; }

    int add(int version, int x, int count = 1) {
        assert(0 <= x && x < _sigma);
        assert(0 < count && count <= std::numeric_limits<int>::max() - size(version));
        assert(version_count() < std::numeric_limits<int>::max());
        int id = _tree.update(root(version), 0, _sigma, x,
                              [count](int old) { return old + count; },
                              [](int a, int b) { return a + b; });
        _roots.push_back(id);
        return version_count() - 1;
    }

    int range_freq(int before, int after, int lower, int upper) const {
        assert(0 <= lower && lower <= upper && upper <= _sigma);
        const int a = root(before), b = root(after);
        return prefix(a, b, upper) - prefix(a, b, lower);
    }

    int kth_smallest(int before, int after, int k) const {
        int a = root(before), b = root(after);
        assert(0 <= k && k < _tree[b].value - _tree[a].value);
        int l = 0, r = _sigma;
        while (r - l > 1) {
            const int mid = l + (r - l) / 2;
            int left_a = _tree[a].left, left_b = _tree[b].left;
            const int count = _tree[left_b].value - _tree[left_a].value;
            if (k < count) {
                a = left_a;
                b = left_b;
                r = mid;
            } else {
                k -= count;
                a = _tree[a].right;
                b = _tree[b].right;
                l = mid;
            }
        }
        return l;
    }
};

}  // namespace m1une::ds

#endif  // M1UNE_DS_PERSISTENT_FREQUENCY_SEGTREE_HPP
