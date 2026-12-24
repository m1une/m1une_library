#define PROBLEM "https://judge.yosupo.jp/problem/many_aplusb"

#include "../../template.hpp"

#include <cassert>
#include <cstdio>
#include <string>
#include <unistd.h>
#include <vector>

std::FILE* helper_output = std::tmpfile();
m1une::utilities::FastOutput fastout;

void test_output_helpers() {
    assert(helper_output != nullptr);
    const int saved_stdout = ::dup(::fileno(stdout));
    assert(saved_stdout != -1);
    assert(::dup2(::fileno(helper_output), ::fileno(stdout)) != -1);

    print();
    print(1, "two");

    std::vector<int> values(3);
    values[0] = 3;
    values[1] = 4;
    values[2] = 5;
    print(values);

    const std::pair<int, int> edge(6, 7);
    print(edge);

    fastout.set_fixed(20);
    print(1.25, -0.5);
    fastout.set_general();

    m1une::template_io::output().set_range_separator('\n');
    print(values);
    m1une::template_io::output().set_range_separator(' ');

    const std::vector<std::vector<int>> matrix = { {1, -20}, {300, 4} };
    print_aligned(matrix);
    print(matrix);

    YESNO(true);
    YESNO(false);
    YesNo(true);
    YesNo(false);
    YES();
    NO();
    Yes();
    No();
    m1une::template_io::output().flush();
    std::fflush(stdout);
    assert(::dup2(saved_stdout, ::fileno(stdout)) != -1);
    ::close(saved_stdout);

    std::rewind(helper_output);
    char buffer[256];
    const std::size_t length = std::fread(buffer, 1, sizeof(buffer), helper_output);
    const std::string result(buffer, buffer + length);
    assert(
        result
        == "\n1 two\n3 4 5\n6 7\n"
           "1.25000000000000000000 -0.50000000000000000000\n3\n4\n5\n"
           "  1 -20\n300   4\n1 -20\n300 4\n"
           "YES\nNO\nYes\nNo\nYES\nNO\nYes\nNo\n"
    );
}

void test_division() {
    assert(ceil(INT_MAX, 2) == INT_MAX / 2 + 1);
    assert(bmod(INT_MIN, 3) == 1 && divmod(INT_MIN, 3).second == 1);
    for (int a = -25; a <= 25; ++a) {
        for (int b = -10; b <= 10; ++b) {
            if (b == 0) continue;
            auto [q, r] = divmod(a, b);
            assert(q == std::floor(double(a) / b) && r == a - b * q);
            assert(ceil(a, b) == std::ceil(double(a) / b));
        }
    }
}

void test_masks() {
    static_assert(infty<long> > 0 && infty<size_t> > 0 && infty<float> > 0);
    static_assert(infty<u128> == u128(infty<i128>));
    static_assert(infty<int> == 1'000'000'000 && infty<ll> == 2'000'000'000'000'000'000LL);
    static_assert(topbit(size_t(0)) == -1 && lowbit(0UL) == -1);
    static_assert(popcnt(-1) == 32 && popcnt(u128(-1)) == 128);
    static_assert(topbit(u128(1) << 127) == 127 && lowbit(u128(1) << 75) == 75);
    std::vector<int> v(6);
    assert(topbit(v.size()) == 2 && lowbit(v.size()) == 1);
    assert(popcnt(v.size()) == 2 && popcnt_mod_2(v.size()) == 0);
    for (int i : {1, 31, 40, 63}) {
        u64 mask = (1ULL << i) | 1;
        int calls = 0;
        std::vector<u64> actual, expected{mask, mask - 1, 1, 0};
        FOR_subset(t, (++calls, mask)) actual.push_back(t);
        assert(calls == 1 && actual == expected);
    }
    int count = 0;
    FOR_subset(t, 0u) {
        assert(t == 0);
        ++count;
        continue;
    }
    assert(count == 1);
    FOR_subset(t, 7) {
        if (t > 4) continue;
        assert(t == 4);
        ++count;
        break;
    }
    assert(count == 2);
}

void test_helpers() {
    int calls = 0;
    std::vector<int> a{3, 1, 3, 5};
    auto get = [&]() -> auto& { ++calls; return a; };
    UNIQUE(get());
    assert(calls == 1 && a == std::vector<int>({1, 3, 5}));
    assert(LB(get(), 3LL) == 1 && UB(get(), 3LL) == 2 && calls == 3);
    auto values = [] { return std::vector<int>{1, 3, 3, 5}; };
    assert(LB(values(), 3) == 1 && UB(values(), 3) == 3);
    assert(cumsum<int>(values(), 0).back() == 12);

    volatile int base = 50000;
    assert(POW<int>(base, 1) == 50000);
    assert(POW<int>(base, 0) == 1);
    assert(POW<int>(-2, 5) == -32);
    static_assert(min(3, 2, 1) == 1 && max(3, 2, 1) == 3);
    static_assert(min(1, 2, -3LL) == -3 && max(1, 2LL, 3, 4) == 4);
    static_assert(min(1, 2, std::greater<int>()) == 2);
    static_assert(max(1, 2, [](int x, int y) { return x > y; }) == 1);
    int n = 8;
    unsigned zero = 0;
    FOR(i, n & 7) assert(false);
    FORI(i, n & 7) assert(false);
    FOR_R(i, zero) assert(false);
    FORI_R(i, zero) assert(false);
    int sum = 0;
    FOR_R(i, n & 7, n | 1) sum += i;
    FORI(i, n & 7, n | 1, 2) sum += i;
    assert(sum == 36 + 20);
}

int main() {
    test_masks();
    test_helpers();
    test_division();
    test_output_helpers();

    int t;
    if (!scan(t)) return 1;
    while (t--) {
        long long a, b;
        if (!scan(a, b)) return 1;
        print(a + b);
    }
}
