#define PROBLEM "https://judge.yosupo.jp/problem/point_set_range_composite_large_array"

#include "../../../ds/segtree/dynamic_segtree.hpp"
#include "../../../math/modint.hpp"
#include "../../../monoid/affine.hpp"
#include "../../../utilities/fast_io.hpp"

using mint = m1une::math::modint998244353;

struct Compose : m1une::monoid::Affine<mint> {
    static value_type op(const value_type& left, const value_type& right) {
        return Affine::op(right, left);
    }
};

int main() {
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int n, q;
    in >> n >> q;
    m1une::ds::DynamicSegtree<Compose, int> tree(n);
    while (q--) {
        int type;
        in >> type;
        if (type == 0) {
            int p;
            mint a, b;
            in >> p >> a >> b;
            tree.set(p, {a, b});
        } else {
            int l, r;
            mint x;
            in >> l >> r >> x;
            const auto [a, b] = tree.prod(l, r);
            out << a * x + b << '\n';
        }
    }
}
