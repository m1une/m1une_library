#define PROBLEM "https://judge.yosupo.jp/problem/multipoint_evaluation_on_geometric_sequence"

#include <cassert>
#include <cstdint>
#include <vector>

#include "../../../math/fps/geometric_sequence_evaluation.hpp"
#include "../../../math/modint.hpp"
#include "../../../utilities/fast_io.hpp"

namespace {

using Mint = m1une::math::modint998244353;
using Fps = m1une::fps::FormalPowerSeries<Mint>;

uint64_t next_random(uint64_t& state) {
    state ^= state << 7;
    state ^= state >> 9;
    return state;
}

template <class T>
void check_middle_product() {
    uint64_t rng = 8117;
    for (int n : {0, 1, 31, 65, 127, 128, 129, 319}) {
        std::vector<T> values(n);
        for (auto& x : values) x = next_random(rng);
        for (int m : {0, 1, n / 2, 33, n, n + 1}) {
            std::vector<T> kernel(m);
            for (auto& y : kernel) y = next_random(rng);
            std::vector<T> expected(m <= n ? n - m + 1 : 0);
            for (int i = 0; i + m <= n; ++i) {
                for (int j = 0; j < m; ++j) expected[i] += values[i + j] * kernel[j];
            }
            assert(m1une::fps::middle_product(values, kernel) == expected);
        }
    }
}

void focused_tests() {
    check_middle_product<Mint>();
    check_middle_product<m1une::math::modint1000000007>();
    uint64_t random = 0x194e762a80bf53d1ULL;
    for (int iteration = 0; iteration < 200; ++iteration) {
        const int coefficient_count = 1 + next_random(random) % 25;
        const int point_count = next_random(random) % 25;
        const Mint initial = Mint(next_random(random) % Mint::mod());
        const Mint ratio = Mint(next_random(random) % Mint::mod());
        Fps polynomial(coefficient_count);
        for (Mint& coefficient : polynomial) {
            coefficient = Mint(next_random(random) % Mint::mod());
        }

        const std::vector<Mint> actual = m1une::fps::multipoint_evaluate_geometric(
            polynomial, initial, ratio, point_count);
        assert(int(actual.size()) == point_count);
        Mint point = initial;
        for (int i = 0; i < point_count; ++i) {
            assert(actual[i] == polynomial.evaluate(point));
            point *= ratio;
        }
    }
}

}  // namespace

int main() {
    m1une::utilities::FastInput input;
    m1une::utilities::FastOutput output;
    focused_tests();

    int coefficient_count, point_count;
    Mint initial, ratio;
    input >> coefficient_count >> point_count >> initial >> ratio;
    Fps polynomial(coefficient_count);
    for (Mint& coefficient : polynomial) input >> coefficient;
    const std::vector<Mint> result = m1une::fps::multipoint_evaluate_geometric(
        polynomial, initial, ratio, point_count);
    output << result << '\n';
}
