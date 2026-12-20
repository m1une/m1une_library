#define PROBLEM "https://judge.yosupo.jp/problem/consecutive_terms_of_linear_recurrent_sequence"

#include <cassert>
#include <cstdint>
#include <random>
#include <vector>

#include "../../../math/fps/linear_recurrence.hpp"
#include "../../../math/modint.hpp"
#include "../../../utilities/fast_io.hpp"

using Mint = m1une::math::modint998244353;

void focused_tests() {
    using m1une::fps::linear_recurrence_terms;
    std::mt19937 random(17);
    for (int t = 0; t < 90; ++t) {
        const int d = 1 + random() % 65;
        const int start = random() % 160, count = random() % 90;
        std::vector<Mint> initial(d), c(d);
        for (Mint& x : initial) x = random();
        for (Mint& x : c) x = random() % 5;
        if (t % 3 == 0) c.back() = 0;
        auto terms = initial;
        for (int i = d; i < start + count; ++i) {
            Mint next = 0;
            for (int j = 0; j < d; ++j) next += c[j] * terms[i - 1 - j];
            terms.push_back(next);
        }
        const auto result = linear_recurrence_terms(initial, c, start, count);
        assert(int(result.size()) == count);
        for (int i = 0; i < count; ++i) assert(result[i] == terms[start + i]);
    }
    std::vector<Mint> initial{0, 1}, c{2, -1};
    auto block = linear_recurrence_terms(initial, c, UINT64_MAX, 5);
    for (int i = 0; i < 5; ++i) assert(block[i] == Mint(UINT64_MAX) + Mint(i));
    assert(linear_recurrence_terms(initial, c, 0, 0).empty());
    assert(linear_recurrence_terms(initial, c, 0, 3)[2] == Mint(2));
    assert(linear_recurrence_terms<Mint>({3}, {2}, 80, 2)[1] == Mint(3) * Mint(2).pow(81));
}

int main() {
    focused_tests();
    m1une::utilities::FastInput input;
    m1une::utilities::FastOutput output;
    int d = 0, count = 0;
    uint64_t index = 0;
    input.read(d, index, count);
    std::vector<Mint> initial(d), recurrence(d);
    input.read(initial);
    input.read(recurrence);
    output.println(m1une::fps::linear_recurrence_terms(initial, recurrence, index, count));
}
