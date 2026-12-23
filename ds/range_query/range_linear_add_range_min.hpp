#ifndef M1UNE_DS_RANGE_LINEAR_ADD_RANGE_MIN_HPP
#define M1UNE_DS_RANGE_LINEAR_ADD_RANGE_MIN_HPP 1

#include <cassert>
#include <concepts>
#include <limits>
#include <utility>
#include <vector>

#include "sqrt_blocks.hpp"

namespace m1une::ds {

template <std::signed_integral T = long long>
class RangeLinearAddRangeMin {
    static_assert(sizeof(T) <= 8);
    using Wide = __int128_t;

    static T narrow(Wide x) {
        assert(std::numeric_limits<T>::lowest() <= x && x <= std::numeric_limits<T>::max());
        return T(x);
    }

    struct Block {
        Wide slope = 0, intercept = 0;
        std::vector<int> hull;

        T value(T raw, int i) const {
            return narrow(raw + slope * i + intercept);
        }

        void push(std::vector<T>& a, int l, int r) {
            if (slope == 0 && intercept == 0) return;
            for (int i = l; i < r; ++i) a[i] = value(a[i], i);
            slope = intercept = 0;
        }

        // A full-block linear addition preserves the lower hull of (i, a[i]).
        void build(const std::vector<T>& a, int l, int r) {
            hull.clear();
            hull.reserve(r - l);
            for (int i = l; i < r; ++i) {
                while (hull.size() >= 2) {
                    const int p = hull[hull.size() - 2], q = hull.back();
                    if ((Wide(a[q]) - a[p]) * (i - q) < (Wide(a[i]) - a[q]) * (q - p)) break;
                    hull.pop_back();
                }
                hull.push_back(i);
            }
        }

        int argmin(const std::vector<T>& a) const {
            int lo = 0, hi = int(hull.size()) - 1;
            while (lo < hi) {
                const int mid = lo + (hi - lo) / 2;
                const int p = hull[mid], q = hull[mid + 1];
                // Find the first nonnegative difference to break ties to the left.
                if (Wide(a[q]) - a[p] + slope * (q - p) < 0) lo = mid + 1;
                else hi = mid;
            }
            return hull[lo];
        }
    };

    SqrtBlocks<T, Block> _blocks;

    std::pair<T, int> minimum(int l, int r) const {
        assert(0 <= l && l < r && r <= size());
        const auto& a = _blocks.values();
        std::pair<T, int> best = {std::numeric_limits<T>::max(), l};
        auto consider = [&](int i, const Block& block) {
            const T x = block.value(a[i], i);
            if (x < best.first) best = {x, i};
        };
        _blocks.query_range(l, r, [&](int, const Block& block) {
            consider(block.argmin(a), block);
        }, [&](int left, int right, int, const Block& block) {
            for (int i = left; i < right; ++i) consider(i, block);
        });
        return best;
    }

   public:
    explicit RangeLinearAddRangeMin(std::vector<T> values, int block_size = -1) {
        assert(values.size() <= std::numeric_limits<int>::max());
        _blocks = SqrtBlocks<T, Block>(std::move(values), block_size);
    }

    int size() const { return _blocks.size(); }
    bool empty() const { return _blocks.empty(); }
    T get(int i) const { return _blocks.get(i); }
    void set(int i, T value) { _blocks.set(i, value); }

    // Add a*i + b using the original, zero-based index.
    void add(int l, int r, T a, T b) {
        _blocks.update_range(l, r, [&](int, Block& block) {
            block.slope += a;
            block.intercept += b;
        }, [&](int left, int right, int, std::vector<T>& values, Block&) {
            for (int i = left; i < right; ++i) values[i] = narrow(values[i] + Wide(a) * i + b);
        });
    }

    T min(int l, int r) const { return minimum(l, r).first; }
    int argmin(int l, int r) const { return minimum(l, r).second; }
};

}  // namespace m1une::ds

#endif  // M1UNE_DS_RANGE_LINEAR_ADD_RANGE_MIN_HPP
