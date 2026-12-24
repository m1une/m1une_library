#ifndef M1UNE_ALGO_SEQUENCE_TWO_BEST_BY_COLOR_HPP
#define M1UNE_ALGO_SEQUENCE_TWO_BEST_BY_COLOR_HPP 1

#include <functional>
#include <optional>
#include <utility>

namespace m1une::algo {

template <class T, class Compare = std::less<T>>
class TwoBestByColor {
   public:
    struct Entry {
        int color;
        T value;
    };

   private:
    [[no_unique_address]] Compare better;
    std::optional<Entry> first, other;

   public:
    TwoBestByColor() = default;
    explicit TwoBestByColor(Compare compare) : better(std::move(compare)) {}

    bool offer(int color, const T& value) {
        if (!first || color == first->color) {
            if (first && !better(value, first->value)) return false;
            first = Entry{color, value};
            return true;
        }
        if (other && !better(value, other->value)) return false;
        other = Entry{color, value};
        if (better(other->value, first->value)) std::swap(first, other);
        return true;
    }

    void merge(const TwoBestByColor& rhs) {
        if (rhs.first) offer(rhs.first->color, rhs.first->value);
        if (rhs.other) offer(rhs.other->color, rhs.other->value);
    }

    std::optional<Entry> best() const { return first; }
    std::optional<Entry> second() const { return other; }
    std::optional<Entry> excluding(int color) const {
        return first && first->color == color ? other : first;
    }
};

}  // namespace m1une::algo

#endif  // M1UNE_ALGO_SEQUENCE_TWO_BEST_BY_COLOR_HPP
