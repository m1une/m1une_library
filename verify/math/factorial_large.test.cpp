#define PROBLEM "https://judge.yosupo.jp/problem/factorial"

#include "../../math/factorial_large.hpp"
#include "../../math/modint.hpp"
#include "../../utilities/fast_io.hpp"

#include <cassert>
#include <climits>

using m1une::math::factorial_large;
using mint = m1une::math::modint998244353;

template <class Mint>
void check() {
    const long long p = Mint::mod();
    Mint value = 1;
    for (int i = 0; i <= 20000 && i < p; ++i) {
        if (i) value *= Mint(i);
        if (i <= 30 || i % 1999 == 0 || i == 4095 || i == 4096 || i == 16384) {
            assert(factorial_large<Mint>(i) == value);
            const Mint opposite = factorial_large<Mint>(p - 1 - i);
            assert(opposite * value == Mint(i % 2 ? 1 : -1));
        }
    }
    assert(factorial_large<Mint>(p) == Mint(0));
    assert(factorial_large<Mint>(LLONG_MAX) == Mint(0));
}

int main() {
    check<m1une::math::ModInt<2>>();
    check<m1une::math::ModInt<17>>();
    check<m1une::math::ModInt<1000000007>>();
    check<mint>();
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int t;
    if (!in.read(t)) return 0;
    while (t--) {
        int n;
        in >> n;
        out.println(factorial_large<mint>(n));
    }
}
