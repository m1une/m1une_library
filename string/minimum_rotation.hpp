#ifndef M1UNE_STRING_MINIMUM_ROTATION_HPP
#define M1UNE_STRING_MINIMUM_ROTATION_HPP 1

#include "detail/symbols.hpp"

namespace m1une {
namespace string {

// Returns the smallest starting index of a lexicographically minimum cyclic shift.
template <class Sequence>
int minimum_cyclic_shift(const Sequence& sequence) {
    const auto& text = detail::symbols(sequence);
    const std::size_t size = text.size();
    if (size == 0) return 0;

    auto less = [&](std::size_t left, std::size_t right) {
        return detail::symbol_less(text, left < size ? left : left - size,
                                   right < size ? right : right - size);
    };

    std::size_t answer = 0;
    std::size_t start = 0;
    while (start < size) {
        answer = start;
        std::size_t scan = start + 1;
        std::size_t matched = start;
        while (scan < 2 * size && !less(scan, matched)) {
            if (less(matched, scan)) {
                matched = start;
            } else {
                matched++;
            }
            scan++;
        }

        const std::size_t period = scan - matched;
        while (start <= matched) start += period;
    }
    return int(answer);
}

}  // namespace string
}  // namespace m1une

#endif  // M1UNE_STRING_MINIMUM_ROTATION_HPP
