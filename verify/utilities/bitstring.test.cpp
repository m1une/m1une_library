#define PROBLEM "https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ITP2_10_A"

#include "../../utilities/bitstring.hpp"
#include "../../utilities/fast_io.hpp"

#include <bitset>
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <string>

using m1une::utilities::to_bitstring;

void test_bitstring() {
    assert(to_bitstring(0) == "0");
    assert(to_bitstring(5) == "101");
    assert(to_bitstring(5, 8) == "00000101");
    assert(to_bitstring(13, 3) == "101");
    assert(to_bitstring(7, 0).empty());
    assert(to_bitstring(-2, 8) == "11111110");
    assert(to_bitstring(std::int8_t(-3)) == "11111101");
    assert(to_bitstring(-2, 80) == std::string(79, '1') + "0");
    assert(to_bitstring(std::numeric_limits<std::int64_t>::min()) == "1" + std::string(63, '0'));
    assert(to_bitstring((__uint128_t(1) << 127) + 1) == "1" + std::string(126, '0') + "1");
    assert(to_bitstring(__int128_t(-1)) == std::string(128, '1'));
    std::mt19937_64 rng(42);
    for (int i = 0; i < 1000; ++i) {
        const std::uint64_t x = rng();
        const auto digits = std::bitset<64>(x).to_string();
        const int width = rng() % 65;
        assert(to_bitstring(x, width) == digits.substr(64 - width));
        assert(to_bitstring(x) == (x == 0 ? "0" : digits.substr(digits.find('1'))));
    }
}

int main() {
    test_bitstring();
    m1une::utilities::FastInput input;
    m1une::utilities::FastOutput output;
    std::uint32_t x;
    input >> x;
    output << to_bitstring(x, 32) << '\n';
    output << to_bitstring(~x, 32) << '\n';
    output << to_bitstring(x << 1, 32) << '\n';
    output << to_bitstring(x >> 1, 32) << '\n';
}
