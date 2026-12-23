#define PROBLEM "https://judge.yosupo.jp/problem/longest_increasing_subsequence"

#include "../../../algo/sequence/lis.hpp"

#include "../../../utilities/fast_io.hpp"
#include <bit>
#include <cassert>
#include <climits>
#include <random>
#include <vector>

void check(const std::vector<int>& a, const std::vector<long long>& w, bool strict) {
    using namespace m1une::algo;
    const int n = int(a.size());
    auto ok = [&](int i, int j) { return strict ? a[i] < a[j] : a[i] <= a[j]; };
    std::vector<int> ending(n), starting(n);
    int length = 0, some = 0, all = 0;
    long long optimum = 0;
    for (int mask = 1; mask < (1 << n); ++mask) {
        int first = -1, last = -1;
        long long sum = 0;
        bool valid = true;
        for (int i = 0; i < n; ++i) if (mask >> i & 1) {
            if (last != -1 && !ok(last, i)) valid = false;
            if (first == -1) first = i;
            last = i;
            sum += w[i];
        }
        if (!valid) continue;
        int len = std::popcount(unsigned(mask));
        optimum = std::max(optimum, sum);
        ending[last] = std::max(ending[last], len);
        starting[first] = std::max(starting[first], len);
        if (len > length) {
            length = len;
            some = all = mask;
        } else if (len == length) {
            some |= mask;
            all &= mask;
        }
    }
    auto indices = [&](int mask) {
        std::vector<int> result;
        for (int i = 0; i < n; ++i) if (mask >> i & 1) result.push_back(i);
        return result;
    };
    auto info = lis_info(a, strict);
    assert(info.length == length && info.ending == ending && info.starting == starting);
    assert(info.candidates == indices(some) && info.required == indices(all));
    assert(lis_dp(a, strict) == ending && lis_candidates(a, strict) == indices(some));
    auto validate = [&](const std::vector<int>& path) {
        long long sum = 0;
        int last = -1;
        for (int i : path) {
            assert(i > last && i < n && (last == -1 || ok(last, i)));
            sum += w[i];
            last = i;
        }
        return sum;
    };
    auto path = lis(a, strict);
    assert(int(path.size()) == length);
    validate(path);
    auto weighted = weighted_lis(a, w, strict);
    assert(weighted.weight == optimum && validate(weighted.indices) == optimum);
}

int main() {
    std::mt19937 rng(17);
    for (bool strict : {true, false}) {
        check({INT_MIN, 0, 0, INT_MAX}, {-1, -2, -3, -4}, strict);
        for (int t = 0; t < 300; ++t) {
            std::vector<int> a(rng() % 11);
            std::vector<long long> w(a.size());
            for (auto& x : a) x = int(rng() % 6) - 3;
            for (auto& x : w) x = int(rng() % 21) - 10;
            check(a, w, strict);
        }
    }
    m1une::utilities::FastInput fast_input;
    m1une::utilities::FastOutput fast_output;

    int size;
    fast_input >> size;
    std::vector<int> values(size);
    for (int& value : values) fast_input >> value;

    std::vector<int> indices = m1une::algo::lis(values);
    fast_output << indices.size() << '\n';
    for (int i = 0; i < int(indices.size()); i++) {
        if (i != 0) fast_output << ' ';
        fast_output << indices[i];
    }
    fast_output << '\n';
}
