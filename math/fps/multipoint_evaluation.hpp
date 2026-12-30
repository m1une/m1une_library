#ifndef M1UNE_FPS_MULTIPOINT_EVALUATION_HPP
#define M1UNE_FPS_MULTIPOINT_EVALUATION_HPP 1

#include <algorithm>
#include <cassert>
#include <vector>

#include "formal_power_series.hpp"
#include "middle_product.hpp"

namespace m1une {
namespace fps {

template <class Mint>
struct SubproductTree {
    using Fps = FormalPowerSeries<Mint>;

   private:
    int point_count_;
    int leaf_count_;
    std::vector<Mint> points_;
    std::vector<Fps> product_;

   public:
    explicit SubproductTree(const std::vector<Mint>& points)
        : point_count_(points.size()), leaf_count_(1), points_(points) {
        while (leaf_count_ < point_count_) leaf_count_ <<= 1;
        product_.resize(leaf_count_ << 1);
        for (int i = 0; i < leaf_count_; i++) {
            if (i < point_count_) {
                product_[leaf_count_ + i].resize(2);
                product_[leaf_count_ + i][0] = Mint(0) - points_[i];
                product_[leaf_count_ + i][1] = Mint(1);
            } else {
                product_[leaf_count_ + i].resize(1, Mint(1));
            }
        }
        for (int node = leaf_count_ - 1; node > 0; node--) {
            product_[node] = product_[node << 1] * product_[node << 1 | 1];
        }
    }

    int size() const {
        return point_count_;
    }

    const Fps& product() const {
        return product_[1];
    }

    std::vector<Mint> evaluate(const Fps& polynomial) const {
        std::vector<Mint> result(point_count_);
        if (point_count_ == 0) return result;

        std::vector<Fps> remainder(leaf_count_ << 1);
        remainder[1] = polynomial % product_[1];
        for (int node = 1; node < leaf_count_; node++) {
            remainder[node << 1] = remainder[node] % product_[node << 1];
            remainder[node << 1 | 1] = remainder[node] % product_[node << 1 | 1];
        }
        for (int i = 0; i < point_count_; i++) {
            const Fps& value = remainder[leaf_count_ + i];
            result[i] = value.empty() ? Mint(0) : value[0];
        }
        return result;
    }

    Fps interpolate(const std::vector<Mint>& values) const {
        assert(int(values.size()) == point_count_);
        if (point_count_ == 0) return {};

        std::vector<Mint> derivative_values = evaluate(product_[1].derivative());
        std::vector<Fps> polynomial(leaf_count_ << 1);
        for (int i = 0; i < leaf_count_; i++) {
            polynomial[leaf_count_ + i].resize(1);
            if (i < point_count_) {
                assert(derivative_values[i] != Mint(0));
                polynomial[leaf_count_ + i][0] = values[i] / derivative_values[i];
            }
        }
        for (int node = leaf_count_ - 1; node > 0; node--) {
            polynomial[node] = polynomial[node << 1] * product_[node << 1 | 1] +
                               polynomial[node << 1 | 1] * product_[node << 1];
        }
        polynomial[1].resize(point_count_);
        return polynomial[1];
    }

    // b_i = [t^(n-1-i)] rev(f) / product_{j<=i} (1 - points[j] t).
    // Start with all factors in the denominator. For a left child cancel
    // its right sibling's factors. The right child is already correct.
    std::vector<Mint> monomial_to_newton(const std::vector<Mint>& coefficients) const {
        assert(int(coefficients.size()) == size());
        if (!size()) return {};
        Fps reversed(coefficients.rbegin(), coefficients.rend());
        auto result = reversed.div_series(product().reversed()).reversed();
        auto visit = [&](auto&& self, int node, int first, int count) -> void {
            if (count <= 32) {
                for (int last = first + count - 1; last > first; --last) {
                    for (int i = first; i < last; ++i) {
                        result[i] -= points_[last] * result[i + 1];
                    }
                }
                return;
            }
            const int left = int(product_[2 * node].size()) - 1;
            if (left < count) {
                auto begin = result.begin() + first;
                auto low = middle_product(std::vector<Mint>(begin, begin + count),
                                          product_[2 * node + 1].reversed());
                std::copy(low.begin(), low.end(), begin);
                self(self, 2 * node + 1, first + left, count - left);
            }
            self(self, 2 * node, first, left);
        };
        visit(visit, 1, 0, size());
        return result;
    }

    Fps newton_to_monomial(const std::vector<Mint>& coefficients) const {
        assert(int(coefficients.size()) == size());
        if (!size()) return {};
        auto build = [&](auto&& self, int node, int first, int count) -> Fps {
            if (count <= 32) {
                Fps result(count);
                for (int i = count - 1; i >= 0; --i) {
                    Mint a = points_[first + i];
                    for (int j = count - 1 - i; j > 0; --j) {
                        result[j] = result[j - 1] - a * result[j];
                    }
                    result[0] = coefficients[first + i] - a * result[0];
                }
                return result;
            }
            const int left = int(product_[2 * node].size()) - 1;
            Fps low = self(self, 2 * node, first, left);
            if (left == count) return low;
            Fps high = self(self, 2 * node + 1, first + left, count - left);
            Fps result = convolution(product_[2 * node], high);
            result += low;
            return result;
        };
        return build(build, 1, 0, size());
    }
};

template <class Mint>
std::vector<Mint> multipoint_evaluate(const FormalPowerSeries<Mint>& polynomial,
                                      const std::vector<Mint>& points) {
    return SubproductTree<Mint>(points).evaluate(polynomial);
}

template <class Mint>
FormalPowerSeries<Mint> polynomial_interpolate(const std::vector<Mint>& points,
                                               const std::vector<Mint>& values) {
    return SubproductTree<Mint>(points).interpolate(values);
}

namespace internal {

template <class Mint>
SubproductTree<Mint> falling_factorial_tree(int n) {
    std::vector<Mint> nodes(n);
    for (int i = 0; i < n; ++i) nodes[i] = Mint(i);
    return SubproductTree<Mint>(nodes);
}

}  // namespace internal

template <class Mint>
std::vector<Mint> monomial_to_newton(const std::vector<Mint>& coefficients,
                                      const std::vector<Mint>& nodes) {
    return SubproductTree<Mint>(nodes).monomial_to_newton(coefficients);
}

template <class Mint>
std::vector<Mint> monomial_to_newton(const std::vector<Mint>& coefficients) {
    return internal::falling_factorial_tree<Mint>(int(coefficients.size()))
        .monomial_to_newton(coefficients);
}

template <class Mint>
FormalPowerSeries<Mint> newton_to_monomial(const std::vector<Mint>& coefficients,
                                            const std::vector<Mint>& nodes) {
    return SubproductTree<Mint>(nodes).newton_to_monomial(coefficients);
}

template <class Mint>
FormalPowerSeries<Mint> newton_to_monomial(const std::vector<Mint>& coefficients) {
    return internal::falling_factorial_tree<Mint>(int(coefficients.size()))
        .newton_to_monomial(coefficients);
}

}  // namespace fps
}  // namespace m1une

#endif  // M1UNE_FPS_MULTIPOINT_EVALUATION_HPP
