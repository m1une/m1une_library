#ifndef M1UNE_FPS_RATIONAL_FUNCTION_HPP
#define M1UNE_FPS_RATIONAL_FUNCTION_HPP 1

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <queue>
#include <utility>
#include <vector>

#include "formal_power_series.hpp"

namespace m1une::fps {

// Exact numerator and product denominator. No coprimality or nonzero
// constant term is required, and common factors are not cancelled.
template <class Mint>
std::pair<FormalPowerSeries<Mint>, FormalPowerSeries<Mint>> sum_of_rational_functions(
    std::vector<std::pair<FormalPowerSeries<Mint>, FormalPowerSeries<Mint>>> terms
) {
    using Fps = FormalPowerSeries<Mint>;
    if (terms.empty()) return {Fps(), Fps{1}};
    // The sum of the leaf sizes bounds both degrees after a merge. Combine
    // the two lightest groups first to avoid repeated large products.
    using Item = std::pair<std::size_t, std::size_t>;
    std::vector<Item> items;
    items.reserve(terms.size());
    for (std::size_t i = 0; i < terms.size(); ++i) {
        auto& [p, q] = terms[i];
        p.shrink();
        q.shrink();
        assert(!q.empty());
        items.emplace_back(std::max(p.size(), q.size()), i);
    }
    auto greater = [](Item a, Item b) { return a > b; };
    std::priority_queue<Item, std::vector<Item>, decltype(greater)> queue(greater, std::move(items));
    while (queue.size() > 1) {
        auto [a, i] = queue.top();
        queue.pop();
        auto [b, j] = queue.top();
        queue.pop();
        auto& [p, q] = terms[i];
        const auto& [r, s] = terms[j];
        p = convolution(p, s);
        p += Fps(convolution(r, q));
        p.shrink();
        q = convolution(q, s);
        terms[j] = {};
        queue.emplace(a + b, i);
    }
    return std::move(terms[queue.top().second]);
}

// [x^k] sum_i weights[i]/(1 - bases[i]*x), for k in [0,count).
template <class Mint>
std::vector<Mint> weighted_power_sums(const std::vector<Mint>& bases,
                                      const std::vector<Mint>& weights, int count) {
    assert(bases.size() == weights.size() && count >= 0);
    using Fps = FormalPowerSeries<Mint>;
    std::vector<Mint> result(count);
    if (!count) return result;
    if (count <= 32 || bases.size() <= 32) {
        for (std::size_t i = 0; i < bases.size(); ++i) {
            Mint term = weights[i];
            for (auto& value : result) {
                value += term;
                term *= bases[i];
            }
        }
        return result;
    }
    // A short requested prefix should not require a denominator as long
    // as the entire input. Each block contributes its own prefix.
    for (std::size_t first = 0; first < bases.size(); first += count) {
        const std::size_t end = std::min(bases.size(), first + count);
        std::vector<std::pair<Fps, Fps>> terms;
        terms.reserve(end - first);
        for (std::size_t i = first; i < end; ++i) {
            if (weights[i] != Mint(0)) terms.emplace_back(Fps{weights[i]}, Fps{1, -bases[i]});
        }
        if (terms.empty()) continue;
        auto [p, q] = sum_of_rational_functions(std::move(terms));
        auto block = p.div_series(q, count);
        for (int k = 0; k < count; ++k) result[k] += block[k];
    }
    return result;
}

}  // namespace m1une::fps

#endif  // M1UNE_FPS_RATIONAL_FUNCTION_HPP
