#ifndef M1UNE_STRING_DETAIL_SYMBOLS_HPP
#define M1UNE_STRING_DETAIL_SYMBOLS_HPP 1

#include <cstddef>
#include <string_view>

namespace m1une::string::detail {

template <class Sequence>
constexpr const Sequence& symbols(const Sequence& sequence) {
    return sequence;
}

// A literal includes a trailing null in its array extent. Keep embedded nulls
// and all characters in non-terminated buffers.
template <std::size_t N>
constexpr std::string_view symbols(const char (&text)[N]) {
    return {text, N - (text[N - 1] == '\0')};
}

}  // namespace m1une::string::detail

#endif  // M1UNE_STRING_DETAIL_SYMBOLS_HPP
