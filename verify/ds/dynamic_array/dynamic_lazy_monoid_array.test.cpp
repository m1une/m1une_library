#define PROBLEM "https://judge.yosupo.jp/problem/dynamic_sequence_range_affine_range_sum"

#include "../../../utilities/fast_io.hpp"

#include <bits/stdc++.h>
using namespace std;

#include "../../../acted_monoid/range_affine_range_sum.hpp"
#include "../../../ds/dynamic_array/dynamic_lazy_monoid_array.hpp"
#include "../../../math/modint.hpp"

using mint = m1une::math::modint998244353;
using AM = m1une::acted_monoid::RangeAffineRangeSum<mint>;
using Array = m1une::ds::DynamicLazyMonoidArray<AM>;

void test_redistribution() {
    // Exercise both directions with the destination at the end of storage.
    for (int n : {32, 64}) {
        for (int k : {1, 15}) {
            for (int pos : {0, n}) {
                Array a(n, AM::make(1));
                a.insert(pos, std::vector<AM::value_type>(k, AM::make(2)));
                assert(a.size() == n + k);
                assert(a.all_prod().sum == mint(n + 2 * k));
                for (int i = 0; i < a.size(); ++i) {
                    assert(a[i].sum == mint(pos <= i && i < pos + k ? 2 : 1));
                }
            }
        }
    }
}

int main() {
    test_redistribution();
    m1une::utilities::FastInput fast_input;
    m1une::utilities::FastOutput fast_output;

    // Empty aggregates still occupy positions in a dynamic sequence.
    Array empty_values(3);
    assert(empty_values.size() == 3);
    empty_values.set(1, AM::make(7));
    assert(empty_values.size() == 3 && empty_values.prod(1, 2).sum == mint(7));

    int N, Q;
    fast_input >> N >> Q;
    vector<int> a(N);
    for (int i = 0; i < N; ++i) fast_input >> a[i];
    Array ary(a);
    while (Q--) {
        int t;
        fast_input >> t;
        if (t == 0) {
            int i, x;
            fast_input >> i >> x;
            ary.insert(i, AM::make(x));
        } else if (t == 1) {
            int i;
            fast_input >> i;
            ary.erase(i);
        } else if (t == 2) {
            int l, r;
            fast_input >> l >> r;
            ary.reverse(l, r);
        } else if (t == 3) {
            int l, r, b, c;
            fast_input >> l >> r >> b >> c;
            ary.apply(l, r, {b, c});
        } else {
            int l, r;
            fast_input >> l >> r;
            fast_output << ary.prod(l, r).sum << '\n';
        }
    }
}
