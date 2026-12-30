#define PROBLEM "https://judge.yosupo.jp/problem/inv_of_formal_power_series"

#include "../../../math/fps/semi_relaxed_convolution.hpp"
#include "../../../utilities/fast_io.hpp"

#include <algorithm>
#include <cassert>
#include <random>
#include <utility>
#include <vector>

using m1une::fps::SemiRelaxedConvolution;
using Mint = m1une::math::modint998244353;

template <class T>
void check(int m, int n) {
    std::mt19937 rng(787 + m);
    std::vector<T> kernel(m);
    for (auto& x : kernel) x = rng();
    SemiRelaxedConvolution<T> product(kernel);
    for (int run = 0; run < 2; ++run) {
        assert(product.empty() && product.coefficients().empty());
        std::vector<T> a, expected;
        for (int i = 0; i < n; ++i) {
            if (i == 73) product.reserve(n);
            a.push_back(T(rng()) + (i ? expected.back() : T(0)));
            T next = 0;
            for (int j = 0; j < std::min(m, i + 1); ++j) next += kernel[j] * a[i - j];
            expected.push_back(next);
            [[maybe_unused]] T value = product.push(a.back());
            assert(product.size() == i + 1 && product[i] == next && value == next);
            assert(product.coefficients().size() == expected.size());
        }
        assert(std::ranges::equal(product.coefficients(), expected));
        assert(product.kernel() == kernel);
        product.clear();
    }
}

int main() {
    for (int m : {0, 1, 31, 32, 33, 63, 64, 65, 257, 1025}) check<Mint>(m, 833);
    check<m1une::math::ModInt<257>>(300, 1025);
    check<m1une::math::modint1000000007>(267, 1600);

    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int n;
    if (!in.read(n)) return 0;
    Mint a0;
    in >> a0;
    std::vector<Mint> tail(n - 1);
    in.read(tail);
    // For g = 1/a, g[i+1] = -sum_{j=0}^i a[j+1]*g[i-j] / a[0].
    SemiRelaxedConvolution<Mint> product(std::move(tail), n - 1);
    Mint inverse = a0.inv(), g = inverse;
    out << g;
    for (int i = 1; i < n; ++i) {
        g = -product.push(g) * inverse;
        out << ' ' << g;
    }
    out << '\n';
}
