#define PROBLEM "https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ALDS1_10_C"

#include "../../string/longest_common_subsequence.hpp"

#include <algorithm>
#include <cassert>
#include <cstdint>
#include "../../utilities/fast_io.hpp"
#include <random>
#include <string>
#include <string_view>
#include <vector>

namespace {

template <class FirstSequence, class SecondSequence>
int independent_lcs_length(const FirstSequence& first, const SecondSequence& second) {
    int n = int(first.size());
    int m = int(second.size());
    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(m + 1, 0));
    for (int i = n - 1; i >= 0; i--) {
        for (int j = m - 1; j >= 0; j--) {
            if (first[i] == second[j]) {
                dp[i][j] = dp[i + 1][j + 1] + 1;
            } else {
                dp[i][j] = std::max(dp[i + 1][j], dp[i][j + 1]);
            }
        }
    }
    return dp[0][0];
}

template <class FirstSequence, class SecondSequence>
void check_result(const FirstSequence& first, const SecondSequence& second) {
    auto result = m1une::string::longest_common_subsequence(first, second);
    int expected = independent_lcs_length(first, second);
    auto verify = [&](const auto& sub) {
        assert(sub.length() == expected);
        int x = -1, y = -1;
        for (auto [i, j] : sub.matches) {
            assert(x < i && y < j && first[i] == second[j]);
            x = i;
            y = j;
        }
    };
    verify(m1une::string::longest_common_subsequence_linear_space(first, second));
    verify(m1une::string::sparse_longest_common_subsequence(first, second));
    assert(m1une::string::sparse_longest_common_subsequence_length(first, second) == expected);
    const auto dp = m1une::string::longest_common_subsequence_dp(first, second);
    assert(m1une::string::longest_common_subsequence_prefix_lengths(first, second) == dp.back());
    assert(dp.size() == first.size() + 1);
    for (const auto& row : dp) {
        assert(row.size() == second.size() + 1 && row[0] == 0);
    }
    for (int value : dp[0]) assert(value == 0);
    assert(dp.back().back() == expected);
    if (first.size() <= 10 && second.size() <= 10) {
        for (int i = 0; i <= int(first.size()); i++) {
            for (int j = 0; j <= int(second.size()); j++) {
                using A = typename FirstSequence::value_type;
                using B = typename SecondSequence::value_type;
                std::vector<A> a(first.begin(), first.begin() + i);
                std::vector<B> b(second.begin(), second.begin() + j);
                assert(dp[i][j] == independent_lcs_length(a, b));
            }
        }
    }
    assert(result.length() == expected);
    assert(result.empty() == (expected == 0));
    assert(
        m1une::string::longest_common_subsequence_length(first, second) ==
        expected
    );

    std::vector<int> first_indices = result.first_indices();
    std::vector<int> second_indices = result.second_indices();
    assert(int(first_indices.size()) == expected);
    assert(int(second_indices.size()) == expected);

    for (int k = 0; k < expected; k++) {
        int i = result.matches[k].first;
        int j = result.matches[k].second;
        assert(i == first_indices[k]);
        assert(j == second_indices[k]);
        assert(0 <= i && i < int(first.size()));
        assert(0 <= j && j < int(second.size()));
        assert(first[i] == second[j]);
        if (k > 0) {
            assert(result.matches[k - 1].first < i);
            assert(result.matches[k - 1].second < j);
        }
    }
}

void test_bytes() {
    std::mt19937 rng(701);
    for (int length : {63, 64, 65, 127, 128, 129, 257}) {
        for (int alphabet : {1, 2, 5, 256}) {
            std::string a(length, '\0'), b(length + 61, '\0');
            for (char& c : a) c = char(255 - rng() % alphabet);
            for (char& c : b) c = char(255 - rng() % alphabet);
            a[length / 2] = b[64] = '\0';
            check_result(a, b);
            check_result(std::string_view(b), std::string_view(a));
        }
    }
}

void test_fixed() {
    const auto literal = m1une::string::longest_common_subsequence_dp("a\0b", "\0ab");
    assert(m1une::string::longest_common_subsequence_prefix_lengths("a\0b", "\0ab") == literal.back());
    assert(literal.size() == 4 && literal[0].size() == 4);
    assert(literal[1][1] == 0 && literal[2][1] == 1 && literal[3][3] == 2);
    check_result(std::string(), std::string());
    check_result(std::string("abc"), std::string());
    check_result(std::string(), std::string("abc"));
    check_result(std::string("abc"), std::string("def"));
    check_result(std::string("abcbdab"), std::string("bdcaba"));
    check_result(std::string("aaaa"), std::string("aa"));

    std::string first = "abcbdab";
    std::string second = "bdcaba";
    auto result = m1une::string::longest_common_subsequence(first, second);
    assert(result.length() == 4);
    assert(result.values_from_first(first) == result.values_from_second(second));

    std::vector<int> first_values;
    first_values.push_back(1);
    first_values.push_back(3);
    first_values.push_back(2);
    first_values.push_back(4);
    first_values.push_back(3);
    std::vector<int> second_values;
    second_values.push_back(3);
    second_values.push_back(1);
    second_values.push_back(2);
    second_values.push_back(3);
    check_result(first_values, second_values);
    std::vector<long long> large(130, 1LL << 45);
    large[64] = -7;
    auto shifted = large;
    std::reverse(shifted.begin(), shifted.end());
    check_result(large, shifted);
    check_result(first_values, std::vector<long long>{1, 2, 3});
    auto vector_result = m1une::string::longest_common_subsequence(first_values, second_values);
    assert(vector_result.values_from_first(first_values) == vector_result.values_from_second(second_values));
}

void test_randomized() {
    std::uint64_t state = 20260709;
    auto random = [&state]() {
        state ^= state << 7;
        state ^= state >> 9;
        return state;
    };

    for (int trial = 0; trial < 2000; trial++) {
        int n = int(random() % 30);
        int m = int(random() % 30);
        std::string first(n, 'a');
        std::string second(m, 'a');
        for (char& character : first) character = char('a' + random() % 5);
        for (char& character : second) character = char('a' + random() % 5);
        check_result(first, second);

        std::vector<int> first_values(n);
        std::vector<int> second_values(m);
        for (int& value : first_values) value = int(random() % 7) - 3;
        for (int& value : second_values) value = int(random() % 7) - 3;
        check_result(first_values, second_values);
    }
}

}  // namespace

int main() {
    m1une::utilities::FastInput fast_input;
    m1une::utilities::FastOutput fast_output;

    assert(m1une::string::longest_common_subsequence_linear_space("a\0b", "a\0").length() == 2);
    check_result(std::vector<long long>{1LL << 40, 2}, std::vector<int>{0, 2});
    test_fixed();
    test_bytes();
    std::mt19937 rng(7291);
    for (int t = 0; t < 80; ++t) {
        int sigma = 2 + rng() % 255;
        std::string a(120 + rng() % 190, ' '), b(120 + rng() % 190, ' ');
        for (char& c : a) c = char(rng() % sigma);
        for (char& c : b) c = char(rng() % sigma);
        auto fast = m1une::string::longest_common_subsequence_linear_space(a, b);
        auto scalar = m1une::string::longest_common_subsequence_linear_space(
            std::vector<char>(a.begin(), a.end()), std::vector<char>(b.begin(), b.end()));
        assert(fast.matches == scalar.matches);
        assert(m1une::string::longest_common_subsequence_prefix_lengths(a, b) ==
               m1une::string::longest_common_subsequence_dp(a, b).back());
    }
    test_randomized();
    int q;
    fast_input >> q;
    while (q--) {
        std::string first, second;
        fast_input >> first >> second;
        auto result = m1une::string::longest_common_subsequence_linear_space(first, second);
        assert(result.length() == m1une::string::longest_common_subsequence_length(first, second));
        assert(result.length() == m1une::string::sparse_longest_common_subsequence_length(first, second));
        fast_output << result.length() << '\n';
    }
}
