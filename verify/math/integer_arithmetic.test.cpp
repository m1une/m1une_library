#define PROBLEM "https://judge.yosupo.jp/problem/kth_root_integer"

#include "../../math/integer_arithmetic.hpp"
#include "../../utilities/fast_io.hpp"

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <optional>
#include <random>

namespace {

void test_division() {
    using m1une::math::ceil_div;
    using m1une::math::floor_div;
    using m1une::math::floor_divmod;
    static_assert(floor_div(-5, 2) == -3 && ceil_div(-5, 2) == -2);
    static_assert(floor_divmod(5, -2).second == -1);
    static_assert(ceil_div(~0ULL, 2ULL) == (1ULL << 63));
    static_assert(floor_divmod(__int128_t(1) << 100, __int128_t(-3)).second == -2);
    auto check = [](long long x, long long y) {
        if (!y || (x == std::numeric_limits<long long>::min() && y == -1)) return;
        auto [q, r] = floor_divmod(x, y);
        assert(__int128_t(q) * y + r == x);
        assert(y > 0 ? (0 <= r && r < y) : (y < r && r <= 0));
        assert(floor_div(x, y) == q);
        assert(ceil_div(x, y) == q + (r != 0));
    };
    constexpr long long lo = std::numeric_limits<long long>::min();
    constexpr long long hi = std::numeric_limits<long long>::max();
    for (auto x : {lo, lo + 1, -1LL, 0LL, 1LL, hi}) {
        for (auto y : {lo, -3LL, -1LL, 1LL, 3LL, hi}) check(x, y);
    }
    std::mt19937_64 random(41);
    for (int i = 0; i < 10000; ++i) check(random(), random());
}

template <class T>
void test_square_roots() {
    using U = std::make_unsigned_t<T>;
    U limit = std::min<std::uint64_t>(std::numeric_limits<T>::max(), 100000);
    for (U value = 0;; ++value) {
        T input = static_cast<T>(value);
        [[maybe_unused]] T floor = m1une::math::isqrt(input);
        [[maybe_unused]] T ceiling = m1une::math::ceil_sqrt(input);
        assert(floor <= input / (floor == 0 ? 1 : floor));
        assert(floor == 0 || floor + 1 > input / (floor + 1));
        assert(ceiling == floor || ceiling == floor + 1);
        assert(
            ceiling == floor
            ? floor * floor == input
            : floor * floor < input
        );
        if (value == limit) break;
    }
}

template <class T>
void check_root(T value) {
    [[maybe_unused]] const T r = m1une::math::isqrt(value);
    assert(r >= 0 && r < std::numeric_limits<T>::max());
    assert(r == 0 || r <= value / r);
    assert(r + 1 > value / (r + 1));
    assert(m1une::math::ceil_sqrt(value) == r + (r * r != value));
    assert(m1une::math::floor_sqrt(value) == r);
    assert(m1une::math::floor_kth_root(value, 2) == r);
}

template <class T>
void check_square(T root) {
    if (root != 0) check_root(root * root - 1);
    check_root(root * root);
    check_root(root * root + 1);
}

void test_large_square_roots() {
    // The floating-point estimate can round up across a square boundary.
    check_square(1000000000LL);
    check_square(3037000499LL);
    check_square(4294967295ULL);
    check_root(std::numeric_limits<long long>::max());
    check_root(std::numeric_limits<unsigned long long>::max());
    std::mt19937_64 rng(20261219);
    for (int i = 0; i < 10000; ++i) {
        check_root(rng());
        check_square(rng() >> 32);
    }
}

#if defined(__SIZEOF_INT128__)
void test_wide_square_roots() {
    using I = __int128_t;
    using U = __uint128_t;
    constexpr U max_root = (U(1) << 64) - 1;
    constexpr U maximum = std::numeric_limits<U>::max();
    static_assert(m1une::math::isqrt(maximum) == max_root);
    static_assert(m1une::math::ceil_sqrt(maximum) == max_root + 1);

    check_square(U(1) << 32);
    check_square(I(1) << 63);
    constexpr I signed_root = m1une::math::isqrt(std::numeric_limits<I>::max());
    check_square(signed_root);
    check_square(max_root);
    check_root(std::numeric_limits<I>::max());
    check_root(maximum);
    std::mt19937_64 rng(1234567);
    for (int i = 0; i < 10000; ++i) {
        const U value = (U(rng()) << 64) | rng();
        check_root(value);
        check_root(static_cast<I>(value >> 1));
        check_square(U(rng()));
    }
}
#endif

void test_boundaries() {
    constexpr std::uint64_t maximum =
        std::numeric_limits<std::uint64_t>::max();
    constexpr std::uint64_t root = 4294967295ULL;
    static_assert(m1une::math::isqrt(maximum) == root);
    static_assert(m1une::math::ceil_sqrt(maximum) == root + 1);
    static_assert(m1une::math::isqrt(root * root) == root);

    constexpr long long signed_maximum =
        std::numeric_limits<long long>::max();
    static_assert(m1une::math::isqrt(signed_maximum) == 3037000499LL);
    static_assert(m1une::math::ceil_sqrt(signed_maximum) == 3037000500LL);
}

template <class T>
void test_kth_root_boundaries() {
    using m1une::math::floor_kth_root;
    constexpr T maximum = std::numeric_limits<T>::max();
    constexpr int bits = std::numeric_limits<T>::digits;
    std::mt19937_64 rng(498231);
    for (int k = 3; k <= bits; ++k) {
        // Independent of the checked binary exponentiation in floor_kth_root.
        auto fits = [k](T base, T n) {
            const T limit = n / base;
            T product = 1;
            for (int i = 0; i < k; ++i) {
                if (product > limit) return false;
                product *= base;
            }
            return true;
        };
        const T largest = floor_kth_root(maximum, k);
        assert(fits(largest, maximum) && !fits(largest + 1, maximum));
        for (int i = 0; i < 32; ++i) {
            const T base = i == 0 ? largest : T(1 + rng() % largest);
            T power = 1;
            for (int j = 0; j < k; ++j) power *= base;
            assert(floor_kth_root(T(power - 1), k) == base - 1);
            assert(floor_kth_root(power, k) == base);
            if (power < maximum) assert(floor_kth_root(T(power + 1), k) == base);
        }
    }
}

void test_kth_roots() {
    using m1une::math::checked_ipow;
    using m1une::math::floor_kth_root;
    constexpr std::uint64_t maximum =
        std::numeric_limits<std::uint64_t>::max();

    static_assert(floor_kth_root(0ULL, 1) == 0);
    static_assert(floor_kth_root(1ULL, 64) == 1);
    static_assert(floor_kth_root(7ULL, 3) == 1);
    static_assert(floor_kth_root(8ULL, 3) == 2);
    static_assert(floor_kth_root(80ULL, 4) == 2);
    static_assert(floor_kth_root(81ULL, 4) == 3);
    static_assert(floor_kth_root(maximum, 1) == maximum);
    static_assert(floor_kth_root(maximum, 2) == 4294967295ULL);
    static_assert(floor_kth_root(maximum, 3) == 2642245ULL);
    static_assert(floor_kth_root(maximum, 64) == 1);
    static_assert(floor_kth_root(maximum, maximum) == 1);
    static_assert(floor_kth_root(81, 4) == 3);
    static_assert(floor_kth_root(243, 5) == 3);
    test_kth_root_boundaries<unsigned char>();
    test_kth_root_boundaries<long long>();
    test_kth_root_boundaries<unsigned long long>();
#if defined(__SIZEOF_INT128__)
    test_kth_root_boundaries<__int128_t>();
    test_kth_root_boundaries<__uint128_t>();
#endif
    static_assert(
        floor_kth_root(std::numeric_limits<long long>::max(), 3U)
        == 2097151LL
    );

    for (std::uint64_t value = 0; value <= 10000; value++) {
        for (unsigned degree = 1; degree <= 16; degree++) {
            std::uint64_t root = floor_kth_root(value, degree);
            std::optional<std::uint64_t> power = checked_ipow(root, degree);
            assert(power.has_value() && *power <= value);

            std::optional<std::uint64_t> next_power =
                checked_ipow(root + 1, degree);
            assert(!next_power.has_value() || value < *next_power);
        }
    }
}

void test_powers() {
    using m1une::math::checked_ipow;
    using m1une::math::ipow;

    static_assert(ipow(0LL, 0U) == 1);
    static_assert(ipow(2LL, 10U) == 1024);
    static_assert(ipow(-3LL, 3U) == -27);
    static_assert(ipow(-3LL, 4U) == 81);
    static_assert(
        ipow(-2LL, 63U) == std::numeric_limits<long long>::min()
    );
    static_assert(!checked_ipow(2LL, 63U).has_value());
    static_assert(!checked_ipow(-2LL, 64U).has_value());
    static_assert(!checked_ipow(10ULL, 20U).has_value());
    static_assert(checked_ipow(10ULL, 19U) == std::optional(10000000000000000000ULL));
    static_assert(
        checked_ipow(std::numeric_limits<long long>::min(), 1U)
        == std::optional(std::numeric_limits<long long>::min())
    );
    static_assert(
        !checked_ipow(std::numeric_limits<long long>::min(), 2U).has_value()
    );

    for (long long base = -20; base <= 20; ++base) {
        [[maybe_unused]] long long expected = 1;
        for (unsigned exponent = 0; exponent <= 8; ++exponent) {
            assert(ipow(base, exponent) == expected);
            expected *= base;
        }
    }
}

}  // namespace

int main() {
    m1une::utilities::FastInput fast_input;
    m1une::utilities::FastOutput fast_output;

    test_division();
    test_square_roots<signed char>();
    test_square_roots<unsigned char>();
    test_square_roots<short>();
    test_square_roots<unsigned short>();
    test_square_roots<int>();
    test_square_roots<unsigned int>();
    test_square_roots<long long>();
    test_square_roots<unsigned long long>();
    test_large_square_roots();
#if defined(__SIZEOF_INT128__)
    test_wide_square_roots();
#endif
    test_boundaries();
    test_kth_roots();
    test_powers();

    int test_count;
    fast_input >> test_count;
    while (test_count--) {
        std::uint64_t value;
        int degree;
        fast_input >> value >> degree;
        fast_output << m1une::math::floor_kth_root(value, degree) << '\n';
    }
}
