#ifndef M1UNE_DS_LINEAR_RMQ_HPP
#define M1UNE_DS_LINEAR_RMQ_HPP 1

#include <bit>
#include <cassert>
#include <limits>
#include <utility>
#include <vector>

namespace m1une::ds {

template <class T>
class LinearRMQ {
    std::vector<T> _values;
    std::vector<unsigned> _mask;
    std::vector<std::vector<int>> _table;
    int _width = 1;

    // Candidates are passed in interval order. Keep the first on ties.
    int better(int a, int b) const {
        return _values[b] < _values[a] ? b : a;
    }

    // The stack at r contains exactly the suffix minima of its block up to r.
    int within(int base, int l, int r) const {
        return base + std::countr_zero(_mask[r] & (~0u << (l - base)));
    }

   public:
    LinearRMQ() = default;

    explicit LinearRMQ(std::vector<T> values) : _values(std::move(values)) {
        assert(_values.size() <= std::numeric_limits<int>::max());
        if (empty()) return;
        const int n = size();
        _width = std::bit_width(unsigned(n));
        _mask.resize(n);
        const int blocks = (n - 1) / _width + 1;
        const int levels = std::bit_width(unsigned(blocks));
        _table.reserve(levels);
        auto& minima = _table.emplace_back();
        minima.reserve(blocks);
        for (int base = 0; base < n; ) {
            unsigned stack = 0;
            int i = base;
            for (; i < n && i - base < _width; ++i) {
                while (stack) {
                    const int top = int(std::bit_width(stack)) - 1;
                    if (!(_values[i] < _values[base + top])) break;
                    stack ^= 1u << top;
                }
                stack |= 1u << (i - base);
                _mask[i] = stack;
            }
            minima.push_back(base + std::countr_zero(stack));
            base = i;
        }
        // A sparse table over O(n / log n) block minima takes O(n) words.
        for (int k = 1; k < levels; ++k) {
            const int half = 1 << (k - 1);
            const int count = blocks - (1 << k) + 1;
            const auto& prev = _table[k - 1];
            auto& row = _table.emplace_back();
            row.reserve(count);
            for (int i = 0; i < count; ++i) {
                row.push_back(better(prev[i], prev[i + half]));
            }
        }
    }

    int size() const { return int(_values.size()); }
    bool empty() const { return _values.empty(); }

    const std::vector<T>& values() const { return _values; }

    int argmin(int l, int r) const {
        assert(0 <= l && l < r && r <= size());
        const int a = l / _width, b = (r - 1) / _width;
        if (a == b) return within(a * _width, l, r - 1);
        int best = within(a * _width, l, (a + 1) * _width - 1);
        if (a + 1 < b) {
            const int k = int(std::bit_width(unsigned(b - a - 1))) - 1;
            const auto& row = _table[k];
            best = better(best, better(row[a + 1], row[b - (1 << k)]));
        }
        return better(best, within(b * _width, b * _width, r - 1));
    }

    T prod(int l, int r) const { return _values[argmin(l, r)]; }
};

}  // namespace m1une::ds

#endif  // M1UNE_DS_LINEAR_RMQ_HPP
