#ifndef M1UNE_FPS_PRODUCT_OF_POLYNOMIALS_HPP
#define M1UNE_FPS_PRODUCT_OF_POLYNOMIALS_HPP 1

#include <cassert>
#include <cstddef>
#include <queue>
#include <utility>
#include <vector>

#include "convolution.hpp"

namespace m1une::fps {

// Multiply shortest factors first. A nonnegative limit includes that degree.
// Pass std::move(polys) to consume the input buffers.
template <class Polynomial>
Polynomial product_of_polynomials(std::vector<Polynomial> polys, int degree_limit = -1) {
    assert(degree_limit >= -1);
    using Mint = typename Polynomial::value_type;
    const auto truncate = [&](Polynomial& poly) {
        if (degree_limit >= 0 && poly.size() > std::size_t(degree_limit) + 1) {
            poly.resize(std::size_t(degree_limit) + 1);
        }
    };
    Mint scalar = 1;
    std::vector<std::size_t> indices;
    indices.reserve(polys.size());
    for (std::size_t i = 0; i < polys.size(); ++i) {
        if (polys[i].empty()) return {};
        truncate(polys[i]);
        if (polys[i].size() == 1) scalar *= polys[i][0];
        else indices.push_back(i);
    }
    if (indices.empty()) return Polynomial{scalar};

    auto longer = [&](std::size_t i, std::size_t j) { return polys[i].size() > polys[j].size(); };
    std::priority_queue<std::size_t, std::vector<std::size_t>, decltype(longer)>
        queue(longer, std::move(indices));
    while (queue.size() > 1) {
        const auto i = queue.top();
        queue.pop();
        const auto j = queue.top();
        queue.pop();
        polys[i] = convolution(polys[i], polys[j]);
        polys[j] = Polynomial();
        truncate(polys[i]);
        queue.push(i);
    }
    auto& result = polys[queue.top()];
    if (scalar != Mint(1)) for (auto& x : result) x *= scalar;
    return std::move(result);
}

}  // namespace m1une::fps

#endif  // M1UNE_FPS_PRODUCT_OF_POLYNOMIALS_HPP
