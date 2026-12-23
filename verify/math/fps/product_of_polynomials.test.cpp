#define PROBLEM "https://judge.yosupo.jp/problem/product_of_polynomial_sequence"

#include "../../../math/fps/product_of_polynomials.hpp"
#include "../../../math/fps/formal_power_series.hpp"
#include "../../../math/modint.hpp"
#include "../../../utilities/fast_io.hpp"

#include <algorithm>
#include <cassert>
#include <random>
#include <utility>
#include <vector>

using Mint = m1une::math::modint998244353;
using Poly = std::vector<Mint>;
using m1une::fps::product_of_polynomials;

void check_products() {
    using Fps = m1une::fps::FormalPowerSeries<Mint>;
    std::vector<Fps> fps(3, Fps{1, 1});
    assert(product_of_polynomials(fps, 2) == Fps({1, 3, 3}));
    std::mt19937 rng(121);
    for (int trial = 0; trial < 200; ++trial) {
        std::vector<Poly> polys(rng() % 11);
        Poly expected{1};
        for (auto& poly : polys) {
            poly.resize(rng() % 16 + 1);
            if (trial % 13 == 0) poly.clear();
            for (auto& x : poly) x = rng() % 5;
            if (expected.empty() || poly.empty()) {
                expected.clear();
                continue;
            }
            Poly next(expected.size() + poly.size() - 1);
            for (int i = 0; i < int(expected.size()); ++i) {
                for (int j = 0; j < int(poly.size()); ++j) next[i + j] += expected[i] * poly[j];
            }
            expected.swap(next);
        }
        assert(product_of_polynomials(polys) == expected);
        for (int limit : {0, 1, 8, 32, 128}) {
            auto truncated = expected;
            truncated.resize(std::min(truncated.size(), std::size_t(limit) + 1));
            assert(product_of_polynomials(polys, limit) == truncated);
        }
    }
}

int main() {
    check_products();
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int n;
    in >> n;
    std::vector<Poly> polys(n);
    for (auto& poly : polys) {
        int d;
        in >> d;
        poly.resize(d + 1);
        in.read(poly);
    }
    auto product = product_of_polynomials(std::move(polys));
    for (int i = 0; i < int(product.size()); ++i) {
        if (i) out << ' ';
        out << product[i];
    }
    out << '\n';
}
