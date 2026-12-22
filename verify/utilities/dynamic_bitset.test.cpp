#define PROBLEM "https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ALDS1_5_A"

#include <algorithm>
#include <cassert>
#include <climits>
#include <numeric>
#include "../../utilities/fast_io.hpp"
#include <random>
#include <vector>

#include "../../utilities/dynamic_bitset.hpp"

using m1une::utilities::DynamicBitset;

void verify_state(const DynamicBitset& bits, const std::vector<int>& model) {
    const int n = static_cast<int>(model.size());
    assert(bits.size() == n);

    int count = 0;
    int low = -1;
    int top = -1;
    for (int i = 0; i < n; ++i) {
        assert(bits.test(i) == static_cast<bool>(model[i]));
        if (model[i]) {
            ++count;
            if (low == -1) low = i;
            top = i;
        }
    }

    assert(bits.popcount() == count);
    assert(bits.lowbit() == low);
    assert(bits.topbit() == top);
    assert(bits.any() == (count > 0));
    assert(bits.none() == (count == 0));
    assert(bits.all() == (count == n));
}

DynamicBitset make_bitset(const std::vector<int>& model) {
    DynamicBitset bits(static_cast<int>(model.size()));
    for (int i = 0; i < static_cast<int>(model.size()); ++i) {
        if (model[i]) bits.set(i);
    }
    return bits;
}

std::vector<int> bitwise_and_model(const std::vector<int>& lhs, const std::vector<int>& rhs) {
    std::vector<int> res(lhs.size());
    for (int i = 0; i < static_cast<int>(lhs.size()); ++i) res[i] = lhs[i] & rhs[i];
    return res;
}

std::vector<int> bitwise_or_model(const std::vector<int>& lhs, const std::vector<int>& rhs) {
    std::vector<int> res(lhs.size());
    for (int i = 0; i < static_cast<int>(lhs.size()); ++i) res[i] = lhs[i] | rhs[i];
    return res;
}

std::vector<int> bitwise_xor_model(const std::vector<int>& lhs, const std::vector<int>& rhs) {
    std::vector<int> res(lhs.size());
    for (int i = 0; i < static_cast<int>(lhs.size()); ++i) res[i] = lhs[i] ^ rhs[i];
    return res;
}

std::vector<int> bitwise_not_model(const std::vector<int>& model) {
    std::vector<int> res(model.size());
    for (int i = 0; i < static_cast<int>(model.size()); ++i) res[i] = model[i] ^ 1;
    return res;
}

void test_constructors() {
    const std::vector<int> sizes = {0, 1, 2, 3, 31, 32, 33, 63, 64, 65, 66,
                                    127, 128, 129, 130, 191, 192, 193, 257};

    DynamicBitset empty;
    verify_state(empty, std::vector<int>());

    for (int n : sizes) {
        DynamicBitset zero(n);
        verify_state(zero, std::vector<int>(n, 0));

        DynamicBitset one(n, true);
        verify_state(one, std::vector<int>(n, 1));
    }
}

void test_point_and_global_operations() {
    const std::vector<int> sizes = {0, 1, 5, 63, 64, 65, 129, 257};

    for (int n : sizes) {
        DynamicBitset bits(n);
        std::vector<int> model(n, 0);
        verify_state(bits, model);

        bits.set();
        std::fill(model.begin(), model.end(), 1);
        verify_state(bits, model);

        bits.reset();
        std::fill(model.begin(), model.end(), 0);
        verify_state(bits, model);

        bits.flip();
        for (int& x : model) x ^= 1;
        verify_state(bits, model);

        bits.flip();
        for (int& x : model) x ^= 1;
        verify_state(bits, model);

        for (int i = 0; i < n; ++i) {
            if (i % 3 == 0) {
                bits.set(i);
                model[i] = 1;
            }
        }
        verify_state(bits, model);

        for (int i = 0; i < n; ++i) {
            if (i % 5 == 0) {
                bits.reset(i);
                model[i] = 0;
            }
        }
        verify_state(bits, model);

        for (int i = 0; i < n; ++i) {
            if (i % 7 == 0) {
                bits.flip(i);
                model[i] ^= 1;
            }
        }
        verify_state(bits, model);
    }
}

void test_bitwise_operations() {
    const std::vector<int> sizes = {0, 1, 2, 63, 64, 65, 100, 127, 128, 129, 255};

    for (int n : sizes) {
        std::vector<int> lhs(n), rhs(n);
        for (int i = 0; i < n; ++i) {
            lhs[i] = ((i * 37 + n) % 5) < 2;
            rhs[i] = ((i * 19 + n * 3) % 7) < 3;
        }

        const DynamicBitset a = make_bitset(lhs);
        const DynamicBitset b = make_bitset(rhs);

        verify_state(a & b, bitwise_and_model(lhs, rhs));
        verify_state(a | b, bitwise_or_model(lhs, rhs));
        verify_state(a ^ b, bitwise_xor_model(lhs, rhs));
        verify_state(~a, bitwise_not_model(lhs));

        DynamicBitset c = a;
        c &= b;
        verify_state(c, bitwise_and_model(lhs, rhs));

        c = a;
        c |= b;
        verify_state(c, bitwise_or_model(lhs, rhs));

        c = a;
        c ^= b;
        verify_state(c, bitwise_xor_model(lhs, rhs));
    }
}

void test_randomized() {
    std::mt19937_64 rng(123456789);

    for (int trial = 0; trial < 200; ++trial) {
        int n;
        if (trial < 130) {
            n = trial;
        } else {
            n = static_cast<int>(rng() % 600);
        }

        DynamicBitset bits(n, (rng() & 1) != 0);
        std::vector<int> model(n, bits.all() ? 1 : 0);
        verify_state(bits, model);

        for (int step = 0; step < 400; ++step) {
            const int op = static_cast<int>(rng() % 10);
            if (op == 0) {
                bits.set();
                std::fill(model.begin(), model.end(), 1);
            } else if (op == 1) {
                bits.reset();
                std::fill(model.begin(), model.end(), 0);
            } else if (op == 2) {
                bits.flip();
                for (int& x : model) x ^= 1;
            } else if (op <= 5) {
                if (n == 0) continue;
                const int i = static_cast<int>(rng() % n);
                if (op == 3) {
                    bits.set(i);
                    model[i] = 1;
                } else if (op == 4) {
                    bits.reset(i);
                    model[i] = 0;
                } else {
                    bits.flip(i);
                    model[i] ^= 1;
                }
            } else {
                std::vector<int> other_model(n);
                for (int i = 0; i < n; ++i) other_model[i] = (rng() % 3) == 0;
                DynamicBitset other = make_bitset(other_model);

                if (op == 6) {
                    bits &= other;
                    model = bitwise_and_model(model, other_model);
                } else if (op == 7) {
                    bits |= other;
                    model = bitwise_or_model(model, other_model);
                } else if (op == 8) {
                    bits ^= other;
                    model = bitwise_xor_model(model, other_model);
                } else {
                    verify_state(bits & other, bitwise_and_model(model, other_model));
                    verify_state(bits | other, bitwise_or_model(model, other_model));
                    verify_state(bits ^ other, bitwise_xor_model(model, other_model));
                    verify_state(~bits, bitwise_not_model(model));
                }
            }
            verify_state(bits, model);
        }
    }
}

void test_shifts_and_resize() {
    std::mt19937 rng(42);
    DynamicBitset bits;
    std::vector<int> model;
    for (int trial = 0; trial < 500; ++trial) {
        const int n = trial < 200 ? trial : int(rng() % 400);
        const bool fill = rng() & 1;
        bits.resize(n, fill);
        model.resize(n, fill);
        verify_state(bits, model);
        for (int i = 0; i < n; ++i) {
            if (rng() % 3 == 0) {
                bits.flip(i);
                model[i] ^= 1;
            }
        }
        int next = bits.find_first();
        for (int i = 0; i < n; ++i) {
            if (!model[i]) continue;
            assert(next == i);
            next = bits.find_next(i);
        }
        assert(next == -1);
        assert(bits.count(0, n) == bits.popcount());
        for (int q = 0; q < 40; ++q) {
            int l = rng() % (n + 1), r = rng() % (n + 1);
            if (l > r) std::swap(l, r);
            assert(bits.count(l, r) == std::accumulate(model.begin() + l, model.begin() + r, 0));
            auto it = std::find(model.begin() + l, model.end(), 1);
            assert(bits.find_next(l - 1) == (it == model.end() ? -1 : int(it - model.begin())));
        }
        for (int k : {0, 1, 63, 64, 65, 127, 128, n, n + 1, int(rng() % 400), INT_MAX}) {
            std::vector<int> left(n), right(n);
            for (int i = k; i < n; ++i) {
                left[i] = model[i - k];
                right[i - k] = model[i];
            }
            verify_state(bits << k, left);
            verify_state(bits >> k, right);
            auto merged = bits;
            merged.or_shift_left(k);
            verify_state(merged, bitwise_or_model(model, left));
        }
        verify_state(bits, model);
    }
}

int main() {
    assert(m1une::utilities::DynamicBitset(65, true).all_set());
    m1une::utilities::FastInput fast_input;
    m1une::utilities::FastOutput fast_output;

    test_constructors();
    test_point_and_global_operations();
    test_bitwise_operations();
    test_randomized();

    test_shifts_and_resize();

    int n, q;
    fast_input >> n;
    std::vector<int> weights(n);
    for (int& weight : weights) fast_input >> weight;
    fast_input >> q;
    std::vector<int> targets(q);
    for (int& target : targets) fast_input >> target;
    if (targets.empty()) return 0;
    DynamicBitset reachable(*std::max_element(targets.begin(), targets.end()) + 1);
    reachable.set(0);
    for (int weight : weights) reachable.or_shift_left(weight);
    for (int target : targets) fast_output << (reachable.test(target) ? "yes" : "no") << '\n';
}
