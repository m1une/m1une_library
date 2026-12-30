#define PROBLEM "https://judge.yosupo.jp/problem/shift_of_sampling_points_of_polynomial"

#include <cassert>
#include <cstdint>
#include <random>
#include <vector>

#include "../../../math/fps/shift_sampling_points.hpp"
#include "../../../math/modint.hpp"
#include "../../../utilities/fast_io.hpp"

using Mint = m1une::math::modint998244353;

template <class T>
void check_samples(int n, int count, T start, std::mt19937& random) {
    std::vector<T> polynomial(n);
    for (T& x : polynomial) x = random();
    auto evaluate = [&](T x) {
        T y = 0;
        for (int i = n - 1; i >= 0; --i) y = y * x + polynomial[i];
        return y;
    };
    std::vector<T> values(n);
    for (int i = 0; i < n; ++i) values[i] = evaluate(T(i));
    auto result = m1une::fps::shift_sampling_points(values, start, count);
    assert(int(result.size()) == count);
    for (int i = 0; i < count; ++i) assert(result[i] == evaluate(start + T(i)));

    using m1une::fps::lagrange_interpolate;
    assert(lagrange_interpolate(values, start) == evaluate(start));
    assert(m1une::fps::shift_sampling_points(values, start, 1).front() == evaluate(start));
    T step = random();
    if (step == T(0)) step = -1;
    for (int i = 0; i < n; ++i) values[i] = evaluate(start + step * T(i));
    const T x = random();
    assert(lagrange_interpolate(values, x, start, step) == evaluate(x));
    assert(lagrange_interpolate(values, start, start, step) == values.front());
}

void focused_tests() {
    std::mt19937 random(63);
    for (int t = 0; t < 100; ++t) {
        const int n = 1 + random() % 83;
        const int count = random() % 120;
        check_samples(n, count, Mint(int(random() % 200) - 70), random);
    }
    using Small = m1une::math::ModInt<7>;
    for (int n = 1; n <= 7; ++n) check_samples(n, 27, Small(5), random);
    check_samples(5, 0, Mint(1), random);
    assert(m1une::fps::lagrange_interpolate(std::vector<Mint>{4, 2, 0}, -3, 4, -2) == Mint(-3));
}

int main() {
    focused_tests();
    m1une::utilities::FastInput input;
    m1une::utilities::FastOutput output;
    int n = 0, count = 0;
    Mint start;
    input.read(n, count, start);
    std::vector<Mint> values(n);
    input.read(values);
    output.println(m1une::fps::shift_sampling_points(values, start, count));
}
