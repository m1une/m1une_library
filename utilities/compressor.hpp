#ifndef M1UNE_COMPRESSOR_HPP
#define M1UNE_COMPRESSOR_HPP 1

#include <algorithm>
#include <cassert>
#include <functional>
#include <initializer_list>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace m1une {
namespace utilities {

template <typename T, class Compare = std::less<T>>
struct Compressor {
   private:
    std::vector<T> _values;
    [[no_unique_address]] Compare _compare;
    bool _built = true;

   public:
    Compressor() = default;

    explicit Compressor(Compare compare) : _compare(std::move(compare)) {}

    explicit Compressor(std::vector<T> values, Compare compare = Compare{})
        : _values(std::move(values)), _compare(std::move(compare)) {
        build();
    }

    Compressor(std::initializer_list<T> values, Compare compare = Compare{})
        : _values(values), _compare(std::move(compare)) {
        build();
    }

    template <typename Iterator>
    Compressor(Iterator first, Iterator last, Compare compare = Compare{})
        : _values(first, last), _compare(std::move(compare)) {
        build();
    }

    void reserve(int n) {
        assert(n >= 0);
        _values.reserve(n);
    }

    void add(const T& value) {
        _values.push_back(value);
        _built = false;
    }

    void build() {
        std::sort(_values.begin(), _values.end(), _compare);
        auto equivalent = [this](const T& a, const T& b) {
            return !_compare(a, b) && !_compare(b, a);
        };
        _values.erase(std::unique(_values.begin(), _values.end(), equivalent), _values.end());
        _built = true;
    }

    std::optional<int> get_if(const T& value) const {
        const int i = lower_bound(value);
        if (i == size() || _compare(value, _values[i])) return std::nullopt;
        return i;
    }

    int get(const T& value) const {
        auto index = get_if(value);
        if (!index) throw std::out_of_range("value is not contained in Compressor");
        return *index;
    }

    std::vector<int> compress(const std::vector<T>& values) const {
        assert(_built);
        std::vector<int> result;
        result.reserve(values.size());
        for (const T& value : values) result.push_back(get(value));
        return result;
    }

    int lower_bound(const T& value) const {
        assert(_built);
        auto it = std::lower_bound(_values.begin(), _values.end(), value, _compare);
        return static_cast<int>(it - _values.begin());
    }

    int upper_bound(const T& value) const {
        assert(_built);
        auto it = std::upper_bound(_values.begin(), _values.end(), value, _compare);
        return static_cast<int>(it - _values.begin());
    }

    bool contains(const T& value) const {
        return get_if(value).has_value();
    }

    typename std::vector<T>::const_reference operator[](int index) const {
        assert(_built);
        return _values.at(index);
    }

    const std::vector<T>& values() const {
        assert(_built);
        return _values;
    }

    int size() const {
        return static_cast<int>(_values.size());
    }

    bool empty() const {
        return _values.empty();
    }
};

}  // namespace utilities
}  // namespace m1une

#endif  // M1UNE_COMPRESSOR_HPP
