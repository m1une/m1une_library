#define PROBLEM "https://judge.yosupo.jp/problem/range_affine_point_get"

#include "../../../utilities/fast_io.hpp"

#include "../../../ds/segtree/dual_segtree.hpp"

#include <array>
#include <cassert>
#include <vector>

#include "../../../math/modint.hpp"
#include "../../../monoid/affine.hpp"

using mint = m1une::math::modint998244353;
using Affine = m1une::monoid::Affine<mint>;

using namespace std;
using ll = long long;

namespace {

struct CountedAdd {
    struct Item {
        int value;
    };
    // Comparing the array would require an unavailable Item::operator==.
    using value_type = array<Item, 1>;
    static inline int calls = 0;

    static value_type id() { return {}; }
    static value_type op(const value_type& a, const value_type& b) {
        ++calls;
        return {Item{a[0].value + b[0].value}};
    }
};

void test_pending_updates() {
    m1une::ds::DualSegtree<CountedAdd> seg(8);
    seg.apply(0, 8, {CountedAdd::Item{3}});
    assert(seg.to_vector(8, 8).empty());
    auto part = seg.to_vector(2, 5);
    for (int i = 0; i < 3; ++i) assert(part[i][0].value == 3);
    auto x = seg.get(2);
    assert(x[0].value == 3);
    int calls = CountedAdd::calls;
    seg.set(2, {CountedAdd::Item{5}});
    assert(CountedAdd::calls == calls);

    seg.apply(3, 8, {CountedAdd::Item{2}});
    calls = CountedAdd::calls;
    seg.set(2, {CountedAdd::Item{7}});
    assert(CountedAdd::calls == calls);
    auto values = seg.to_vector();
    for (int i = 0; i < 8; ++i) {
        assert(values[i][0].value == (i < 2 ? 3 : i == 2 ? 7 : 5));
    }
}

}  // namespace

void solve(
    m1une::utilities::FastInput& fast_input,
    m1une::utilities::FastOutput& fast_output
) {
    ll N, Q;
    fast_input >> N >> Q;
    vector<Affine::value_type> a(N);
    for (int i = 0; i < N; ++i) {
        ll x;
        fast_input >> x;
        a[i] = {0, x};
    }

    m1une::ds::DualSegtree<Affine> seg(a);
    assert(seg.size() == N);
    assert(seg.empty() == (N == 0));
    auto values = seg.to_vector();
    assert(int(values.size()) == N);
    for (int i = 0; i < N; i++) {
        assert(values[i].second == a[i].second);
    }
    for (int q = 0; q < Q; ++q) {
        ll t;
        fast_input >> t;
        if (t == 0) {
            ll l, r, b, c;
            fast_input >> l >> r >> b >> c;
            seg.apply(l, r, {b, c});
        } else {
            ll i;
            fast_input >> i;
            fast_output << seg.get(i).second << '\n';
        }
    }
}

int main() {
    test_pending_updates();
    m1une::utilities::FastInput fast_input;
    m1une::utilities::FastOutput fast_output;

    solve(fast_input, fast_output);
    return 0;
}
