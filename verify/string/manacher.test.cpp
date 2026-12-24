#define PROBLEM "https://judge.yosupo.jp/problem/enumerate_palindromes"

#include "../../string/manacher.hpp"
#include "../../string/range_longest_palindrome.hpp"
#include "../../utilities/fast_io.hpp"

#include <random>
#include <string>

void test_range() {
    std::mt19937 rng(2241);
    // Repeated palindromic prefixes cross several series and digit boundaries.
    std::string text = "a";
    for (int k = 0; k < 10; ++k) text = text + char('b' + k) + text;
    auto radii = m1une::string::manacher(text);
    const m1une::string::RangeLongestPalindrome index(radii);
    for (int t = 0; t < 500; ++t) {
        int l = int(rng() % text.size()), r = int(rng() % text.size()) + 1;
        if (l > r) std::swap(l, r);
        int left = l, best = 0;
        for (int c = 2 * l + 1; c < 2 * r; ++c) {
            int len = c % 2 ? 2 * radii.odd[c / 2] - 1 : 2 * radii.even[c / 2];
            len = std::min({len, c - 2 * l, 2 * r - c});
            if (len > best) best = len, left = (c - len) / 2;
        }
        assert(index.longest(l, r) == std::pair(left, left + best));
    }
    for (int t = 0; t < 250; ++t) {
        int n = t % 22;
        std::vector<int> a(n);
        for (int& x : a) x = rng() % (1 + t % 4);
        m1une::string::RangeLongestPalindrome index(a);
        for (int l = 0; l <= n; ++l) {
            for (int r = l; r <= n; ++r) {
                int left = l, length = 0;
                for (int i = l; i < r; ++i) {
                    for (int j = i + length + 1; j <= r; ++j) {
                        bool ok = true;
                        for (int k = 0; k < (j - i) / 2; ++k) ok &= a[i + k] == a[j - k - 1];
                        if (ok) left = i, length = j - i;
                    }
                }
                assert(index.longest(l, r) == std::pair(left, left + length));
                assert(index.is_palindrome(l, r) == (length == r - l));
            }
        }
    }
}

int main() {
    test_range();
    m1une::utilities::FastInput fast_input;
    m1une::utilities::FastOutput fast_output;

    std::string text;
    fast_input >> text;
    m1une::string::ManacherResult result = m1une::string::manacher(text);

#ifndef NDEBUG
    m1une::string::RangeLongestPalindrome index(result);
    auto [l, r] = index.longest(0, result.size());
    assert(r - l == result.longest_length() && result.is_palindrome(l, r));
#endif
    for (int center = 0; center < 2 * int(text.size()) - 1; center++) {
        if (center != 0) fast_output << ' ';
        if (center & 1) {
            fast_output << 2 * result.even[(center + 1) / 2];
        } else {
            fast_output << 2 * result.odd[center / 2] - 1;
        }
    }
    fast_output << '\n';
}
