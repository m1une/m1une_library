#define PROBLEM "https://judge.yosupo.jp/problem/suffixarray"

#include "../../string/suffix_array.hpp"

#include "../../utilities/fast_io.hpp"
#include <algorithm>
#include <cassert>
#include <numeric>
#include <random>
#include <string>
#include <vector>

void check_suffixes() {
    using m1une::string::suffix_array;
    std::mt19937 rng(42);
    for (int n = 0; n <= 180; ++n) {
        for (int alphabet : {1, 2, 5, 256}) {
            std::vector<int> a(n), expected(n);
            for (int& x : a) x = rng() % alphabet;
            std::iota(expected.begin(), expected.end(), 0);
            std::sort(expected.begin(), expected.end(), [&](int i, int j) {
                return std::lexicographical_compare(a.begin() + i, a.end(), a.begin() + j, a.end());
            });
            assert(suffix_array(a, alphabet - 1) == expected);
            std::string bytes(a.begin(), a.end());
            assert(suffix_array(bytes) == expected);
            assert(suffix_array(std::string_view(bytes)) == expected);
            for (int& x : a) x = x * 100 - 10000;
            assert(suffix_array(a) == expected);
        }
    }
    const char buffer[] = {'a', 0, 'a', char(255)};
    assert(suffix_array(buffer) == std::vector<int>({1, 0, 2, 3}));
    assert(suffix_array("a\0a") == std::vector<int>({1, 2, 0}));
}

int main() {
    check_suffixes();
    m1une::utilities::FastInput fast_input;
    m1une::utilities::FastOutput fast_output;

    std::string text;
    fast_input >> text;
    std::vector<int> suffixes = m1une::string::suffix_array(text);
    for (int i = 0; i < int(suffixes.size()); i++) {
        if (i != 0) fast_output << ' ';
        fast_output << suffixes[i];
    }
    fast_output << '\n';
}
