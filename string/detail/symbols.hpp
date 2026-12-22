#ifndef M1UNE_STRING_DETAIL_SYMBOLS_HPP
#define M1UNE_STRING_DETAIL_SYMBOLS_HPP 1

#include <cstddef>
#include <string>
#include <string_view>
#include <type_traits>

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

// Match std::string and suffix_array for byte strings. Generic sequences
// retain their element ordering, including vectors of signed characters.
template <class Sequence>
constexpr bool symbol_less(const Sequence& text, std::size_t i, std::size_t j) {
    if constexpr (std::is_same_v<Sequence, std::string> ||
                  std::is_same_v<Sequence, std::string_view>) {
        return static_cast<unsigned char>(text[i]) < static_cast<unsigned char>(text[j]);
    } else {
        return text[i] < text[j];
    }
}

}  // namespace m1une::string::detail

#endif  // M1UNE_STRING_DETAIL_SYMBOLS_HPP
