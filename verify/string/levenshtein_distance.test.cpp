#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/problems/DPL_1_E"

#include "../../string/levenshtein_distance.hpp"

#include <algorithm>
#include <cassert>
#include <cstdint>
#include "../../utilities/fast_io.hpp"
#include <random>
#include <string>
#include <vector>

namespace {

template <class Sequence1, class Sequence2>
int naive_distance(const Sequence1& first, const Sequence2& second) {
    int n = int(first.size());
    int m = int(second.size());
    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(m + 1));
    for (int i = 0; i <= n; i++) dp[i][0] = i;
    for (int j = 0; j <= m; j++) dp[0][j] = j;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            int substitution = dp[i - 1][j - 1] + (first[i - 1] == second[j - 1] ? 0 : 1);
            dp[i][j] = std::min({dp[i - 1][j] + 1, dp[i][j - 1] + 1, substitution});
        }
    }
    return dp[n][m];
}

template <class S>
void check_script(S s, const S& t, int expected) {
    using Type = m1une::string::LevenshteinEdit::Type;
    auto edits = m1une::string::levenshtein_edit_script(s, t);
    assert(int(edits.size()) == expected);
    int x = 0, y = 0;
    for (auto [type, i, j] : edits) {
        assert(x <= i && y <= j && i - x == j - y);
        if (type == Type::Erase) s.erase(s.begin() + j);
        if (type == Type::Insert) s.insert(s.begin() + j, t[j]);
        if (type == Type::Replace) s[j] = t[j];
        x = i + (type != Type::Insert);
        y = j + (type != Type::Erase);
    }
    assert(s == t);
}

void test_edge_cases() {
    std::mt19937 rng(319);
    for (int n : {1, 63, 64, 65, 127, 128, 129}) {
        for (int m : {63, 64, 65, 131, 313}) {
            std::string a(n, '\0'), b(m, '\0');
            for (int alphabet : {1, 2, 256}) {
                for (auto& c : a) c = char(rng() % alphabet);
                for (auto& c : b) c = char(rng() % alphabet);
                a[0] = char(255);
                int d = naive_distance(a, b);
                assert(m1une::string::levenshtein_distance(a, b) == d);
                assert(m1une::string::levenshtein_distance(b, a) == d);
                assert(m1une::string::levenshtein_distance(a, b, d) == d);
                if (m == 65) check_script(a, b, d);
            }
        }
    }
    std::vector<signed char> a = {-1};
    std::vector<unsigned char> b = {255};
    assert(m1une::string::levenshtein_distance(a, b) == 1);
    check_script(std::vector<int>{1, 2, 3}, std::vector<int>{3, 4}, 3);
    check_script(std::string("a\0b", 3), std::string(), 3);
    check_script(std::string(), std::string("abcd"), 4);
    using m1une::string::levenshtein_distance;
    assert(levenshtein_distance(std::string(), std::string()) == 0);
    assert(levenshtein_distance(std::string(), std::string("abc")) == 3);
    assert(levenshtein_distance(std::string("abc"), std::string()) == 3);
    assert(levenshtein_distance(std::string("kitten"), std::string("sitting")) == 3);
    assert(levenshtein_distance(std::string("kitten"), std::string("sitting"), 3) == 3);
    assert(levenshtein_distance(std::string("kitten"), std::string("sitting"), 2) == 3);
    assert(levenshtein_distance(std::string("flaw"), std::string("lawn")) == 2);
    assert(levenshtein_distance(std::string("same"), std::string("same"), 0) == 0);
    assert(levenshtein_distance(std::string("a"), std::string("bbbb"), 1) == 2);

    std::vector<int> first = {1, 2, 3};
    std::vector<int> second = {1, 3, 4};
    assert(levenshtein_distance(first, second) == 2);
    const auto dp = m1une::string::levenshtein_distance_dp(first, second);
    assert(dp[1][1] == 0 && dp[2][1] == 1 && dp[3][3] == 2);
    const auto literals = m1une::string::levenshtein_distance_dp("a\0", "");
    assert(literals.size() == 3 && literals.back().size() == 1 && literals.back()[0] == 2);

    std::string long_first(100000, 'a');
    std::string long_second = long_first;
    long_second.back() = 'b';
    assert(levenshtein_distance(long_first, long_second, 1) == 1);
}

void test_randomized() {
    std::uint64_t state = 123456789;
    auto random = [&]() {
        state ^= state << 7;
        state ^= state >> 9;
        return state;
    };

    for (int trial = 0; trial < 2000; trial++) {
        int n = int(random() % 16);
        int m = int(random() % 16);
        std::string first(n, 'a');
        std::string second(m, 'a');
        for (char& value : first) value = char('a' + random() % 4);
        for (char& value : second) value = char('a' + random() % 4);

        const auto dp = m1une::string::levenshtein_distance_dp(first, second);
        assert(int(dp.size()) == n + 1);
        for (int i = 0; i <= n; i++) {
            assert(int(dp[i].size()) == m + 1);
            for (int j = 0; j <= m; j++) {
                assert(dp[i][j] == m1une::string::levenshtein_distance(
                    first.substr(0, i), second.substr(0, j)));
            }
        }
        int expected = naive_distance(first, second);
        check_script(first, second, expected);
        check_script(second, first, expected);
        assert(dp.back().back() == expected);
        assert(m1une::string::levenshtein_distance(first, second) == expected);
        assert(m1une::string::levenshtein_distance(second, first) == expected);
        for (int max_distance = 0; max_distance <= 8; max_distance++) {
            [[maybe_unused]] int bounded_expected = std::min(expected, max_distance + 1);
            assert(m1une::string::levenshtein_distance(first, second, max_distance) ==
                   bounded_expected);
            assert(m1une::string::levenshtein_distance(second, first, max_distance) ==
                   bounded_expected);
        }
    }
}

}  // namespace

int main() {
    m1une::utilities::FastInput fast_input;
    m1une::utilities::FastOutput fast_output;

    test_edge_cases();
    test_randomized();

    std::string first, second;
    fast_input >> first >> second;
    check_script(first, second, m1une::string::levenshtein_distance(first, second));
    fast_output << m1une::string::levenshtein_distance(first, second) << '\n';
}
