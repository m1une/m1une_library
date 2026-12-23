#define PROBLEM "https://judge.yosupo.jp/problem/many_factorials"

#include "../../math/factorial_large.hpp"
#include "../../math/lucas.hpp"
#include "../../math/modint.hpp"
#include "../../utilities/fast_io.hpp"

#include <cassert>
#include <climits>
#include <random>

using m1une::math::LargeFactorial;
using mint = m1une::math::modint998244353;

template <class Mint>
void check() {
    const LargeFactorial<Mint> table;
    const m1une::math::Lucas<Mint> lucas;
    Mint value = 1;
    for (int i = 0; i < int(Mint::mod()); ++i) {
        if (i) value *= Mint(i);
        assert(table.factorial(i) == value);
        assert(table.inverse_factorial(i) * value == Mint(1));
    }
    assert(table.factorial(Mint::mod()) == Mint(0));
    assert(table.binom(2, -1) == Mint(0) && table.binom(2, 3) == Mint(0));
    std::mt19937_64 rng(310);
    for (int t = 0; t < 600; ++t) {
        const long long n = rng() & LLONG_MAX;
        const long long k = rng() % (1ULL + n);
        assert(table.binom(n, k) == lucas.binom(n, k));
    }
}

int main() {
    check<m1une::math::ModInt<2>>();
    check<m1une::math::ModInt<31>>();
    check<m1une::math::ModInt<10007>>();
    const LargeFactorial<mint> table;
    const long long p = mint::mod();
    assert(table.binom(p * p + 6 * p + 4, p + 2) == mint(36));
    assert(table.binom(p, 1) == mint(0));
    assert(table.binom(p - 1, 2049) == mint(-1));
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int t;
    if (!in.read(t)) return 0;
    while (t--) {
        int n;
        in >> n;
        out.println(table.factorial(n));
    }
}
