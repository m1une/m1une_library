#define PROBLEM "https://judge.yosupo.jp/problem/stirling_number_of_the_first_kind"

#include <cassert>
#include <cstdint>
#include <random>
#include <vector>

#include "../../math/combinatorial_sequences.hpp"
#include "../../math/modint.hpp"
#include "../../utilities/fast_io.hpp"

using Mint = m1une::math::modint998244353;

void focused_tests() {
    std::vector<Mint> row{1};
    for (int n = 0; n <= 160; ++n) {
        assert(m1une::math::stirling_numbers_first_kind<Mint>(n) == row);
        row.emplace_back(0);
        for (int j = n + 1; j >= 0; --j) {
            row[j] = (j ? row[j - 1] : Mint(0)) - Mint(n) * row[j];
        }
    }
}

int main() {
    focused_tests();
    m1une::utilities::FastInput input;
    m1une::utilities::FastOutput output;
    int n = 0;
    input.read(n);
    output.println(m1une::math::stirling_numbers_first_kind<Mint>(n));
}
