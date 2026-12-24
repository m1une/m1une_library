#define PROBLEM "https://judge.yosupo.jp/problem/range_affine_range_sum"

#include "../../../utilities/fast_io.hpp"

#include "../../../ds/segtree/lazy_segtree.hpp"

#include <cassert>
#include <random>
#include <vector>

#include "../../../acted_monoid/range_affine_range_sum.hpp"
#include "../../../acted_monoid/range_linear_add_range_sum.hpp"
#include "../../../math/modint.hpp"

using mint = m1une::math::modint998244353;

using AM = m1une::acted_monoid::RangeAffineRangeSum<mint>;

using namespace std;
using ll = long long;

namespace {

struct CountedLinear : m1une::acted_monoid::RangeLinearAddRangeSum<ll> {
    static inline int calls = 0;

    static value_type mapping(const operator_type& f, const value_type& x, ll offset = 0) {
        ++calls;
        return RangeLinearAddRangeSum::mapping(f, x, offset);
    }
};

void test_bounded_search() {
    std::mt19937 rng(335);
    for (int n = 0; n <= 50; ++n) {
        vector<ll> a(n);
        m1une::ds::LazySegtree<CountedLinear> seg(a);
        for (int step = 0; step < 150; ++step) {
            int l = rng() % (n + 1), r = rng() % (n + 1);
            if (l > r) std::swap(l, r);
            const int slope = rng() % 4, offset = rng() % 9;
            seg.apply(l, r, {slope, offset});
            for (int i = l; i < r; ++i) a[i] += (i - l) * slope + offset;
            l = rng() % (n + 1);
            r = rng() % (n + 1);
            if (l > r) std::swap(l, r);
            ll sum = 0, target = rng() % 2000;
            if (step % 5 == 0) target = 1000000000;
            int end = l;
            while (end < r && sum + a[end] <= target) sum += a[end++];
            int start = r;
            sum = 0;
            while (l < start && sum + a[start - 1] <= target) sum += a[--start];
            auto fits = [&](const auto& x) {
                assert(x.size <= r - l);
                return x.sum <= target;
            };
            assert(seg.max_right(l, r, fits) == end);
            assert(seg.min_left(l, r, fits) == start);
        }
    }
}

void test_pending_updates() {
    m1une::ds::LazySegtree<CountedLinear> seg(vector<ll>(8, 0));
    seg.apply(0, 8, {2, 1});
    assert(seg.to_vector(8, 8).empty());
    auto part = seg.to_vector(1, 5);
    for (int i = 0; i < 4; ++i) assert(part[i].sum == 2 * i + 3);
    auto x = seg.get(2);
    assert(x.sum == 5);
    int calls = CountedLinear::calls;
    seg.set(2, CountedLinear::make(6));
    assert(seg.get(2).sum == 6);
    assert(CountedLinear::calls == calls);
    assert(seg.all_prod().sum == 65);
    assert(seg.max_right(0, [](auto s) { return s.sum <= 16; }) == 3);
    assert(seg.min_left(8, [](auto s) { return s.sum <= 28; }) == 6);
    assert(seg.prod(3, 7).sum == 40);

    auto values = seg.to_vector();
    for (int i = 0; i < 8; ++i) {
        assert(values[i].sum == (i == 2 ? 6 : 2 * i + 1));
    }
    calls = CountedLinear::calls;
    seg.to_vector();
    assert(CountedLinear::calls == calls);
}

}  // namespace

void solve(
    m1une::utilities::FastInput& fast_input,
    m1une::utilities::FastOutput& fast_output
) {
    ll N, Q;
    fast_input >> N >> Q;
    vector<ll> a(N);
    for (int i = 0; i < N; ++i) fast_input >> a[i];

    m1une::ds::LazySegtree<AM> seg(a);
    assert(seg.size() == N);
    assert(seg.empty() == (N == 0));
    auto values = seg.to_vector();
    assert(int(values.size()) == N);
    for (int i = 0; i < N; i++) {
        assert(values[i].sum == mint(a[i]));
        assert(seg[i].sum == mint(a[i]));
    }
    for (int q = 0; q < Q; ++q) {
        ll t;
        fast_input >> t;
        if (t == 0) {
            ll l, r, b, c;
            fast_input >> l >> r >> b >> c;
            seg.apply(l, r, {b, c});
        } else {
            ll l, r;
            fast_input >> l >> r;
            auto prd = seg.prod(l, r);
            fast_output << prd.sum << '\n';
        }
    }
}

int main() {
    test_pending_updates();
    test_bounded_search();
    m1une::utilities::FastInput fast_input;
    m1une::utilities::FastOutput fast_output;

    solve(fast_input, fast_output);
    return 0;
}
