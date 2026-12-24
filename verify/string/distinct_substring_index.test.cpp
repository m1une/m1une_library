#define PROBLEM "https://judge.yosupo.jp/problem/number_of_substrings"

#include "../../string/distinct_substring_index.hpp"
#include "../../utilities/fast_io.hpp"

#include <map>
#include <random>
#include <string>

using m1une::string::DistinctSubstringIndex;

template <class S>
void check(const S& a) {
    DistinctSubstringIndex index(a);
    std::map<S, int> count;
    int n = int(a.size());
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j <= n; ++j) ++count[S(a.begin() + i, a.begin() + j)];
    }
    assert(index.size() == static_cast<long long>(count.size()));
    long long k = 0;
    for (const auto& [key, cnt] : count) {
        auto [l, r] = index.kth(k);
        assert(S(a.begin() + l, a.begin() + r) == key);
        assert(index.rank(l, r) == k);
        ++k;
        assert(index.count_occurrences(l, r) == cnt);
    }
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j <= n; ++j) {
            auto [l, r] = index.kth(index.rank(i, j));
            assert(S(a.begin() + l, a.begin() + r) == S(a.begin() + i, a.begin() + j));
        }
    }
}

int main() {
    std::mt19937 rng(767);
    for (int t = 0; t < 200; ++t) {
        std::vector<int> a(t % 16);
        for (int& x : a) x = int(rng() % 5) - 2;
        check(a);
        check(std::string(a.begin(), a.end()));
    }
    assert(DistinctSubstringIndex("a\0a").size() == 5);
    m1une::utilities::FastInput input;
    m1une::utilities::FastOutput output;
    std::string s;
    input >> s;
    DistinctSubstringIndex index(s);
    if (index.size()) {
        auto [l, r] = index.kth(index.size() - 1);
        assert(index.rank(l, r) == index.size() - 1);
    }
    output << index.size() << '\n';
}
