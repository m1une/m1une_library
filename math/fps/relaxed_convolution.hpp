#ifndef M1UNE_FPS_RELAXED_CONVOLUTION_HPP
#define M1UNE_FPS_RELAXED_CONVOLUTION_HPP 1

#include <algorithm>
#include <bit>
#include <cassert>
#include <span>
#include <vector>

#include "convolution.hpp"

namespace m1une::fps {

// Online Cauchy product. The next input pair can depend on all earlier outputs.
template <class Mint>
class RelaxedConvolution {
    using Poly = std::vector<Mint>;
    // Direct products stay cheaper for longer when convolution needs CRT.
    static constexpr int block = [] {
        if constexpr (internal::has_static_modulus<Mint>::value) {
            if ((Mint::mod() - 1) % 64 == 0) return 32;
        }
        return 256;
    }();

    Poly _a, _b, _c;
    // Level k stores the transformed prefixes of length block * 2^k.
    // Equal prefixes share a transform, even if the streams later diverge.
    struct Prefix {
        Poly a, b;
        const Poly& second() const { return b.empty() ? a : b; }
    };
    std::vector<Prefix> _prefix;

    // At a power of two, circular convolution folds the high half onto
    // the already known low half. Keep the transforms for later blocks.
    void extend_ntt(int n) {
        auto& p = _prefix.emplace_back();
        p.a = _a;
        internal::ntt(p.a, false);
        if (_a != _b) {
            p.b = _b;
            internal::ntt(p.b, false);
        }
        Poly product(n);
        const auto& b = p.second();
        for (int i = 0; i < n; ++i) product[i] = p.a[i] * b[i];
        internal::ntt(product, true);
        for (int i = 0; i < n; ++i) _c[n + i] = product[i] - _c[i];
    }

    // Multiply the last w entries by the opposite prefix of length 2w.
    // In a cyclic product of length 2w only the discarded low half wraps.
    void add_middle_ntt(int n, int w) {
        const int level = std::countr_zero(unsigned(2 * w / block));
        const auto& p = _prefix[level];
        auto transform = [w](const Poly& a) {
            Poly f(2 * w);
            std::copy(a.end() - w, a.end(), f.begin());
            internal::ntt(f, false);
            return f;
        };
        auto x = transform(_a);
        if (p.b.empty() && std::equal(_a.end() - w, _a.end(), _b.end() - w)) {
            for (int i = 0; i < 2 * w; ++i) x[i] *= p.a[i] + p.a[i];
        } else {
            auto y = transform(_b);
            const auto& b = p.second();
            for (int i = 0; i < 2 * w; ++i) x[i] = x[i] * b[i] + y[i] * p.a[i];
        }
        internal::ntt(x, true);
        for (int i = 0; i < w; ++i) _c[n + i] += x[w + i];
    }

    // Account for terms with max(i,j) in [n-w,n) and i+j in [n,n+w).
    // Each pair in different blocks has exactly one such dyadic split.
    // When n > w the other index is below 2w <= n-w.
    void prepare(int n) {
        const int w = n & -n;
        if (n == w) _c.resize(2 * n);
        if constexpr (internal::has_static_modulus<Mint>::value) {
            if ((Mint::mod() - 1) % (n == w ? n : 2 * w) == 0) {
                if (n == w) extend_ntt(n);
                else add_middle_ntt(n, w);
                return;
            }
        }

        // Let the ordinary convolution choose its CRT or blocked fallback.
        if (n == w) {
            auto product = m1une::fps::convolution(_a, _b);
            std::copy(product.begin() + n, product.end(), _c.begin() + n);
        } else {
            auto add = [&](const Poly& a, const Poly& b) {
                auto product = m1une::fps::convolution(
                    Poly(a.end() - w, a.end()), Poly(b.begin(), b.begin() + 2 * w));
                for (int i = 0; i < w; ++i) _c[n + i] += product[w + i];
            };
            add(_a, _b);
            add(_b, _a);
        }
    }

   public:
    RelaxedConvolution() = default;
    explicit RelaxedConvolution(int capacity) { reserve(capacity); }

    int size() const { return int(_a.size()); }
    bool empty() const { return _a.empty(); }

    void reserve(int capacity) {
        assert(0 <= capacity && capacity <= (1 << 30));
        _a.reserve(capacity);
        _b.reserve(capacity);
        _c.reserve(std::bit_ceil(unsigned(capacity)));
    }

    void clear() {
        _a.clear();
        _b.clear();
        _c.clear();
        _prefix.clear();
    }

    // Append a[n], b[n] and return the now final coefficient c[n].
    Mint push(Mint a, Mint b) {
        const int n = size();
        assert(n < (1 << 30));
        if (n >= block && n % block == 0) prepare(n);
        _a.push_back(a);
        _b.push_back(b);
        // Only terms with the later input in the current block remain.
        if (n < block) {
            Mint value = 0;
            for (int i = 0; i <= n; ++i) value += _a[i] * _b[n - i];
            _c.push_back(value);
        } else {
            Mint value = _c[n];
            for (int i = 0; i <= n % block; ++i) {
                value += _a[i] * _b[n - i] + _b[i] * _a[n - i];
            }
            _c[n] = value;
        }
        return _c[n];
    }

    Mint operator[](int i) const {
        assert(0 <= i && i < size());
        return _c[i];
    }

    std::span<const Mint> coefficients() const { return {_c.data(), _a.size()}; }
};

}  // namespace m1une::fps

#endif  // M1UNE_FPS_RELAXED_CONVOLUTION_HPP
