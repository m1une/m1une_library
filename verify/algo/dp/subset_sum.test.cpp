#define PROBLEM "https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ALDS1_5_A"

#include "../../../algo/dp/subset_sum.hpp"
#include "../../../utilities/fast_io.hpp"

#include <cassert>
#include <climits>
#include <numeric>
#include <random>
#include <vector>

using m1une::algo::SubsetSum;

void check(const std::vector<int>& weights) {
    const int n = int(weights.size());
    const int total = std::accumulate(weights.begin(), weights.end(), 0);
    const SubsetSum ss(weights);
    assert(ss.size() == n && ss.total_sum() == total);
    std::vector<char> dp(total + 1);
    std::vector<int> first(total + 1, -1);
    dp[0] = 1;
    for (int length = 0; length <= n; ++length) {
        if (length > 0) {
            int w = weights[length - 1];
            for (int s = total; s >= w; --s) dp[s] |= dp[s - w];
        }
        for (int s = 0; s <= total; ++s) {
            assert(ss.reachable_prefix(length, s) == bool(dp[s]));
            if (dp[s] && first[s] == -1) first[s] = length;
        }
    }
    assert(ss.first_prefixes() == first);
    const int limit = total * 2 / 3;
    const auto bounded = m1une::algo::subset_sum_with_restore(weights, limit);
    assert(bounded.size() == n && bounded.limit() == limit);
    assert(bounded.first_prefixes() == std::vector<int>(first.begin(), first.begin() + limit + 1));
    assert(!bounded.reachable(limit + 1) && !bounded.restore(-1));
    for (int s = 0; s <= total; ++s) {
        assert(ss.first_prefix(s) == first[s]);
        assert(ss.reachable(s) == bool(dp[s]));
        const auto indices = ss.restore(s);
        if (s <= limit) {
            assert(bounded.restore(s) == indices);
            assert(bounded.reachable_prefix(n / 2, s) == ss.reachable_prefix(n / 2, s));
        }
        assert(indices.has_value() == bool(dp[s]));
        if (!indices) continue;
        int previous = -1, sum = 0;
        for (int i : *indices) {
            assert(previous < i && i < first[s]);
            sum += weights[i];
            previous = i;
        }
        assert(sum == s && previous + 1 == first[s]);
    }
    for (int s : {INT_MIN, -1, total + 1, INT_MAX}) {
        assert(!ss.reachable(s) && !ss.reachable_prefix(n, s));
        assert(ss.first_prefix(s) == -1 && !ss.restore(s));
    }
}

void test_subset_sum() {
    check({});
    check({0, 0, 0});
    check({7});
    check({2, 2, 2, 3});
    check({0, 5, 0, 5, 0, 2, 0});
    check({64, 32, 16, 8, 4, 2, 1});
    check({1, 2, 4, 8, 16, 32, 64});
    std::mt19937 rng(42);
    for (int trial = 0; trial < 250; ++trial) {
        std::vector<int> weights(rng() % 26);
        for (int& w : weights) w = rng() % 13;
        check(weights);
    }
    for (int limit : {0, 1, 62, 63, 64, 65, 127, 128, 129, 200}) {
        std::vector<long long> w = {LLONG_MAX, 64, 0, 63, 1, 1, LLONG_MAX};
        const auto bounded = m1une::algo::subset_sum_with_restore(w, limit);
        const SubsetSum ref({0, 64, 0, 63, 1, 1, 0});
        for (int s = 0; s <= limit; ++s) assert(bounded.restore(s) == ref.restore(s));
    }
    const int n = 20000;
    const SubsetSum ones(std::vector<int>(n, 1));
    assert(ones.first_prefix(n) == n);
    assert(ones.restore(n)->size() == n);
}

int main() {
    test_subset_sum();
    m1une::utilities::FastInput input;
    m1une::utilities::FastOutput output;
    int n;
    if (!input.read(n)) return 0;
    std::vector<int> weights(n);
    for (int& w : weights) input >> w;
    int q;
    input >> q;
    std::vector<int> targets(q);
    int limit = 0;
    for (int& target : targets) {
        input >> target;
        limit = std::max(limit, target);
    }
    const auto ss = m1une::algo::subset_sum_with_restore(weights, limit);
    const SubsetSum all(weights);
    for (int target : targets) {
        assert(ss.restore(target) == all.restore(target));
        output << (ss.reachable(target) ? "yes" : "no") << '\n';
    }
}
