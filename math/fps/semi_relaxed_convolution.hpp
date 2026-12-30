#ifndef M1UNE_FPS_SEMI_RELAXED_CONVOLUTION_HPP
#define M1UNE_FPS_SEMI_RELAXED_CONVOLUTION_HPP 1

#include <algorithm>
#include <bit>
#include <cassert>
#include <span>
#include <utility>
#include <vector>

#include "convolution.hpp"
#include "internal/online_convolution.hpp"

namespace m1une::fps {

// Online product of a fixed, zero-extended kernel and a growing stream.
template <class Mint>
class SemiRelaxedConvolution {
    using Poly = std::vector<Mint>;
    static constexpr int block = internal::online_convolution_block<Mint>;
    Poly _kernel, _input, _output;
    std::vector<Poly> _prefix;
    int _max_width;

    // At the split n, transfer contributions from [n-w,n) into [n,n+w).
    // Once w covers the kernel, no still earlier input can reach this block.
    void prepare(int n) {
        const int w = std::min(n & -n, _max_width);
        const int len = std::min(2 * w, int(_kernel.size()));
        if (int(_output.size()) < n + w) _output.resize(n + w);
        if constexpr (internal::has_static_modulus<Mint>::value) {
            if ((Mint::mod() - 1) % (2 * w) == 0) {
                const int level = std::countr_zero(unsigned(w / block));
                if (level == int(_prefix.size())) {
                    auto& p = _prefix.emplace_back(2 * w);
                    std::copy_n(_kernel.begin(), len, p.begin());
                    internal::ntt(p, false);
                }
                // Only the low half of this cyclic product can wrap.
                auto a = internal::ntt_tail(_input, w);
                const auto& p = _prefix[level];
                for (int i = 0; i < 2 * w; ++i) a[i] *= p[i];
                internal::ntt(a, true);
                for (int i = 0; i < w; ++i) _output[n + i] += a[w + i];
                return;
            }
        }
        auto product = m1une::fps::convolution(
            Poly(_input.end() - w, _input.end()), Poly(_kernel.begin(), _kernel.begin() + len));
        for (int i = 0; i < std::min(w, len - 1); ++i) _output[n + i] += product[w + i];
    }

   public:
    explicit SemiRelaxedConvolution(std::vector<Mint> kernel, int capacity = 0)
        : _kernel(std::move(kernel)) {
        assert(_kernel.size() <= (1u << 30));
        _max_width = int(std::bit_ceil(unsigned(_kernel.size())));
        reserve(capacity);
    }

    int size() const { return int(_input.size()); }
    bool empty() const { return _input.empty(); }
    const std::vector<Mint>& kernel() const { return _kernel; }

    void reserve(int capacity) {
        assert(0 <= capacity && capacity <= (1 << 30));
        _input.reserve(capacity);
        _output.reserve(std::bit_ceil(unsigned(capacity)));
    }

    // The kernel and its transforms are valid for the next stream as well.
    void clear() {
        _input.clear();
        _output.clear();
    }

    Mint push(Mint value) {
        const int n = size();
        assert(n < (1 << 30));
        const bool small = _kernel.size() <= block;
        if (!small && n && n % block == 0) prepare(n);
        _input.push_back(value);
        if (int(_output.size()) == n) _output.emplace_back();
        const int count = small ? std::min(n + 1, int(_kernel.size())) : n % block + 1;
        Mint result = _output[n];
        for (int i = 0; i < count; ++i) result += _kernel[i] * _input[n - i];
        return _output[n] = result;
    }

    Mint operator[](int i) const {
        assert(0 <= i && i < size());
        return _output[i];
    }

    std::span<const Mint> coefficients() const { return {_output.data(), _input.size()}; }
};

}  // namespace m1une::fps

#endif  // M1UNE_FPS_SEMI_RELAXED_CONVOLUTION_HPP
