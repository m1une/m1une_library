#define PROBLEM "https://judge.yosupo.jp/problem/staticrmq"

#include "../../acted_monoid/range_chmax_range_max.hpp"
#include "../../acted_monoid/range_chmax_range_min.hpp"
#include "../../acted_monoid/range_chmin_range_max.hpp"
#include "../../acted_monoid/range_chmin_range_min.hpp"
#include "../../ds/segtree/lazy_segtree.hpp"
#include "../../utilities/fast_io.hpp"

#include <algorithm>
#include <cassert>
#include <random>
#include <vector>

using namespace m1une::acted_monoid;
using m1une::ds::LazySegtree;

namespace {

template <class AM, bool Chmin, bool Min>
void check() {
    static_assert(IsActedMonoid<AM> && AM::commutative && AM::operator_commutative);
    static_assert(AM::mapping(5, AM::id()) == AM::id());
    static_assert(AM::mapping(AM::op_id(), 7) == 7);
    static_assert(AM::op_comp(2, 4) == (Chmin ? 2 : 4));
    static_assert(AM::op(2, 4) == (Min ? 2 : 4));
    std::mt19937 rng(781);
    auto sample = [&] { return int(rng() % 101) - 50; };
    for (int n : {0, 1, 5, 16, 29, 53}) {
        std::vector<int> a(n);
        for (int& x : a) x = sample();
        LazySegtree<AM> seg(a);
        for (int t = 0; t < 500; ++t) {
            int l = rng() % (n + 1), r = rng() % (n + 1);
            if (l > r) std::swap(l, r);
            int f = sample(), g = sample(), x = sample(), y = sample();
            assert(AM::mapping(AM::op_comp(f, g), x) == AM::mapping(f, AM::mapping(g, x)));
            assert(AM::mapping(f, AM::op(x, y)) == AM::op(AM::mapping(f, x), AM::mapping(f, y)));
            if (t % 7 == 0 && l < n) {
                seg.set(l, f);
                a[l] = f;
            } else if (t % 3) {
                seg.apply(l, r, f);
                for (int i = l; i < r; ++i) a[i] = Chmin ? std::min(a[i], f) : std::max(a[i], f);
            } else {
                int expected = AM::id();
                for (int i = l; i < r; ++i) expected = Min ? std::min(expected, a[i]) : std::max(expected, a[i]);
                assert(seg.prod(l, r) == expected);
            }
        }
        assert(seg.to_vector() == a);
    }
}

}  // namespace

int main() {
    check<RangeChminRangeMin<int, 100>, true, true>();
    check<RangeChminRangeMax<int, -100>, true, false>();
    check<RangeChmaxRangeMin<int, 100>, false, true>();
    check<RangeChmaxRangeMax<int, -100>, false, false>();

    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int n, q;
    if (!in.read(n, q)) return 0;
    std::vector<int> a(n), head(n + 1, -1), next(q), left(q), ans(q);
    in.read(a);
    for (int i = 0; i < q; ++i) {
        int r;
        in.read(left[i], r);
        next[i] = head[r];
        head[r] = i;
    }

    // At right endpoint r, position i < r stores min(a[i..r)) or its negative.
    // The minima are nondecreasing in i, so the answer at l can be read
    // as the minimum on [l,r) or the maximum on [0,l+1).
    LazySegtree<RangeChminRangeMin<int>> low(a);
    LazySegtree<RangeChminRangeMax<int>> high(a);
    std::vector<int> neg(n);
    for (int i = 0; i < n; ++i) neg[i] = -a[i];
    LazySegtree<RangeChmaxRangeMax<int>> neg_high(neg);
    LazySegtree<RangeChmaxRangeMin<int>> neg_low(neg);
    for (int r = 1; r <= n; ++r) {
        low.apply(0, r, a[r - 1]);
        high.apply(0, r, a[r - 1]);
        neg_high.apply(0, r, -a[r - 1]);
        neg_low.apply(0, r, -a[r - 1]);
        for (int i = head[r]; i != -1; i = next[i]) {
            int l = left[i];
            ans[i] = low.prod(l, r);
            assert(ans[i] == high.prod(0, l + 1));
            assert(ans[i] == -neg_high.prod(l, r));
            assert(ans[i] == -neg_low.prod(0, l + 1));
        }
    }
    for (int x : ans) out.println(x);
}
