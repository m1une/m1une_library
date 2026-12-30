#define PROBLEM "https://judge.yosupo.jp/problem/exp_of_formal_power_series"

#include "../../../math/fps/relaxed_convolution.hpp"
#include "../../../utilities/fast_io.hpp"

#include <algorithm>
#include <cassert>
#include <random>
#include <vector>

using m1une::fps::RelaxedConvolution;
using Mint = m1une::math::modint998244353;

template <class T>
void check_stream(int length) {
    std::mt19937 rng(321);
    RelaxedConvolution<T> product;
    for (int shared : {0, 103, length}) {
        assert(product.empty() && product.coefficients().empty());
        std::vector<T> a, b, expected;
        for (int k = 0; k < length; ++k) {
            // Both inputs can depend on previous outputs. An equal prefix
            // followed by distinct streams also exercises cached transforms.
            T last = k ? expected.back() : T(1);
            a.push_back(T(rng()) + last);
            b.push_back(k < shared ? a.back() : T(rng()) - last);
            T value = 0;
            for (int i = 0; i <= k; ++i) value += a[i] * b[k - i];
            expected.push_back(value);
            if (k == 63) product.reserve(length + 5);
            [[maybe_unused]] T actual = product.push(a[k], b[k]);
            assert(actual == value && product[k] == value);
            assert(product.size() == k + 1 && !product.empty());
            assert(product.coefficients().size() == expected.size());
        }
        assert(std::ranges::equal(product.coefficients(), expected));
        product.clear();
    }
}

int main() {
    check_stream<Mint>(1025);
    check_stream<m1une::math::ModInt<257>>(801);
    check_stream<m1une::math::modint1000000007>(801);
    using Dynamic = m1une::math::DynamicModInt<>;
    Dynamic::set_mod(1000000006);
    check_stream<Dynamic>(801);

    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int n;
    if (!in.read(n)) return 0;
    Mint f;
    in >> f;
    assert(f == Mint(0));

    // g = exp(f) satisfies g' = f' * g. Feed g[i-1] back into the product.
    RelaxedConvolution<Mint> product(n - 1);
    Mint g = 1;
    out << g;
    for (int i = 1; i < n; ++i) {
        in >> f;
        g = product.push(Mint(i) * f, g) / Mint(i);
        out << ' ' << g;
    }
    out << '\n';
}
