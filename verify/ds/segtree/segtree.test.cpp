#define PROBLEM "https://judge.yosupo.jp/problem/point_add_range_sum"

#include "../../../ds/segtree/segtree.hpp"
#include "../../../math/bit_ceil.hpp"
#include "../../../monoid/add.hpp"
#include "../../../utilities/fast_io.hpp"

#include <algorithm>
#include <cassert>
#include <vector>

void test_search_boundaries() {
    using m1une::math::bit_ceil;
    static_assert(bit_ceil(-1) == 1 && bit_ceil(0U) == 1);
    static_assert(bit_ceil((1ULL << 62) + 1) == (1ULL << 63));
    int padded = 1;
    for (int n = 0; n <= 65; ++n) {
        if (n > padded) padded *= 2;
        assert(bit_ceil(n) == padded);
        m1une::ds::Segtree<m1une::monoid::Add<int>> seg(std::vector<int>(n, 1));
        for (int i = 0; i <= n; ++i) {
            for (int limit : {0, 1, n / 2, n}) {
                auto fits = [limit](int sum) { return sum <= limit; };
                assert(seg.max_right(i, fits) == std::min(n, i + limit));
                assert(seg.min_left(i, fits) == std::max(0, i - limit));
                for (int r = i; r <= n; ++r) {
                    auto bounded = [&](int sum) {
                        assert(0 <= sum && sum <= r - i);
                        return fits(sum);
                    };
                    assert(seg.max_right(i, r, bounded) == std::min(r, i + limit));
                    assert(seg.min_left(i, r, bounded) == std::max(i, r - limit));
                }
            }
        }
    }
}

int main() {
    test_search_boundaries();
    m1une::utilities::FastInput fast_input;
    m1une::utilities::FastOutput fast_output;

    int n, q;
    fast_input >> n >> q;

    std::vector<long long> a(n);
    for (int i = 0; i < n; i++) {
        fast_input >> a[i];
    }

    m1une::ds::Segtree<m1une::monoid::Add<long long>> seg(a);
    assert(seg.size() == n);
    assert(seg.empty() == (n == 0));
    assert(seg.to_vector() == a);
    for (int i = 0; i < n; i++) assert(seg[i] == a[i]);

    for (int i = 0; i < q; i++) {
        int type;
        fast_input >> type;
        if (type == 0) {
            int p;
            long long x;
            fast_input >> p >> x;
            seg.set(p, seg.get(p) + x);
        } else {
            int l, r;
            fast_input >> l >> r;
            fast_output << seg.prod(l, r) << "\n";
        }
    }

    return 0;
}
