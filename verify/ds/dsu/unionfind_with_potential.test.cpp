#define PROBLEM "https://judge.yosupo.jp/problem/unionfind_with_potential"

#include "../../../ds/dsu/potentialized_dsu.hpp"
#include "../../../math/modint.hpp"
#include "../../../monoid/add.hpp"
#include "../../../utilities/fast_io.hpp"

using mint = m1une::math::modint998244353;

int main() {
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int n, q;
    in >> n >> q;
    m1une::ds::PotentializedDsu<m1une::monoid::Add<mint>> dsu(n);
    while (q--) {
        int type, u, v;
        in >> type >> u >> v;
        if (type == 0) {
            mint x;
            in >> x;
            out << int(dsu.merge(v, u, x)) << '\n';
        } else if (dsu.same(u, v)) {
            out << dsu.diff(v, u) << '\n';
        } else {
            out << -1 << '\n';
        }
    }
}
