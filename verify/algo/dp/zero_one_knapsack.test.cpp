#define PROBLEM "https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=DPL_1_B"

#include "../../../algo/dp/knapsack.hpp"
#include "../../../utilities/fast_io.hpp"

#include <vector>

int main() {
    m1une::utilities::FastInput input;
    m1une::utilities::FastOutput output;
    int n, capacity;
    input >> n >> capacity;
    std::vector<int> weights(n);
    std::vector<long long> values(n);
    for (int i = 0; i < n; ++i) input >> values[i] >> weights[i];
    const auto best = m1une::algo::zero_one_knapsack_max_value(weights, values, capacity);
    output << best[capacity] << '\n';
}
