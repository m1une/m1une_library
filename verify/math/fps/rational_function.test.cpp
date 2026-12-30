#define PROBLEM "https://judge.yosupo.jp/problem/polynomial_interpolation"

#include "../../../math/fps/rational_function.hpp"
#include "../../../math/fps/multipoint_evaluation.hpp"
#include "../../../utilities/fast_io.hpp"

#include <cassert>
#include <random>
#include <utility>
#include <vector>

using Mint = m1une::math::modint998244353;
using namespace m1une::fps;

template <class T>
void check() {
    using Fps = FormalPowerSeries<T>;
    std::mt19937 rng(135);
    for (int trial = 0; trial < 42; ++trial) {
        std::vector<std::pair<Fps, Fps>> terms;
        Fps num, den{1};
        for (int k = 0; k < trial % 13; ++k) {
            Fps p(rng() % 12), q(1 + rng() % 10);
            for (auto& x : p) x = rng() % 6;
            for (auto& x : q) x = rng() % 4;
            if (q.back() == T(0)) q.back() = 1;
            if (k % 3 == 1) q.push_back(0);
            terms.emplace_back(p, q);
            num = Fps(convolution_naive(num, q)) + Fps(convolution_naive(den, p));
            den = convolution_naive(den, q);
        }
        num.shrink();
        den.shrink();
        auto [p, q] = sum_of_rational_functions(terms);
        assert(p == num && q == den);
        int size = trial == 0 ? 0 : rng() % 136;
        int count = trial == 1 ? 0 : rng() % 120;
        std::vector<T> bases(size), weights(size), expected(count);
        for (int i = 0; i < size; ++i) {
            bases[i] = rng() % 15;
            weights[i] = trial % 7 ? rng() % 12 : 0;
            T term = weights[i];
            for (T& x : expected) {
                x += term;
                term *= bases[i];
            }
        }
        assert(weighted_power_sums(bases, weights, count) == expected);
    }
    Fps p{1, 2}, q{0, 1};
    auto cancelled = sum_of_rational_functions<T>({std::pair(p, q), std::pair(-p, q)});
    assert(cancelled.first.empty() && cancelled.second == q * q);
}

int main() {
    check<Mint>();
    check<m1une::math::modint1000000007>();
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int n;
    if (!in.read(n)) return 0;
    std::vector<Mint> points(n), weights(n);
    in.read(points, weights);
    // Lagrange interpolation in reverse coefficient order:
    // rev(f) = rev(P) * sum_i (y_i/P'(x_i))/(1-x_i*t), P = product_i (x-x_i).
    SubproductTree<Mint> tree(points);
    auto derivative = tree.evaluate(tree.product().derivative());
    for (int i = 0; i < n; ++i) weights[i] /= derivative[i];
    FormalPowerSeries<Mint> sums = weighted_power_sums(points, weights, n);
    out.println(sums.mul_trunc(tree.product().reversed()).reversed());
}
