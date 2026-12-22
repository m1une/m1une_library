#define PROBLEM "https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=DPL_1_G"

#include "../../../algo/dp/knapsack.hpp"
#include "../../../utilities/fast_io.hpp"

#include <vector>

int main() {
    m1une::utilities::FastInput input;
    m1une::utilities::FastOutput output;
    int n, capacity;
    input >> n >> capacity;
    std::vector<int> weights(n), counts(n);
    std::vector<long long> values(n);
    for (int i = 0; i < n; ++i) input >> values[i] >> weights[i] >> counts[i];
    const auto best = m1une::algo::bounded_knapsack_max_value(weights, values, counts, capacity);
    output << best[capacity] << '\n';
}
