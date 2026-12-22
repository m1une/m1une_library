---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: math/matrix/determinant_mod.hpp
    title: Determinant Modulo a Composite Modulus
  - icon: ':heavy_check_mark:'
    path: math/matrix/matrix.hpp
    title: Dense Matrix
  - icon: ':heavy_check_mark:'
    path: utilities/fast_io.hpp
    title: Fast IO
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/matrix_det_arbitrary_mod
    links:
    - https://judge.yosupo.jp/problem/matrix_det_arbitrary_mod
  bundledCode: "#line 1 \"verify/math/matrix/matrix_det_arbitrary_mod.test.cpp\"\n\
    #define PROBLEM \"https://judge.yosupo.jp/problem/matrix_det_arbitrary_mod\"\n\
    \n#include <algorithm>\n#include <cassert>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <vector>\n\n#line 1 \"math/matrix/determinant_mod.hpp\"\
    \n\n\n\n#line 6 \"math/matrix/determinant_mod.hpp\"\n#include <type_traits>\n\n\
    #line 1 \"math/matrix/matrix.hpp\"\n\n\n\n#line 5 \"math/matrix/matrix.hpp\"\n\
    #include <cstddef>\n#line 8 \"math/matrix/matrix.hpp\"\n#include <utility>\n#line\
    \ 10 \"math/matrix/matrix.hpp\"\n\nnamespace m1une {\nnamespace matrix {\n\ntemplate\
    \ <class T>\nclass Matrix {\n   private:\n    static_assert(!std::is_same_v<T,\
    \ bool>, \"Use BitMatrix for matrices over GF(2)\");\n    int _rows;\n    int\
    \ _cols;\n    std::vector<T> _data;\n\n    static std::size_t storage_size(int\
    \ rows, int cols) {\n        assert(rows >= 0);\n        assert(cols >= 0);\n\
    \        return std::size_t(rows) * std::size_t(cols);\n    }\n\n   public:\n\
    \    using value_type = T;\n\n    Matrix() : _rows(0), _cols(0) {}\n\n    Matrix(int\
    \ rows, int cols, const T& value = T())\n        : _rows(rows), _cols(cols), _data(storage_size(rows,\
    \ cols), value) {}\n\n    Matrix(int rows, int cols, std::vector<T> values)\n\
    \        : _rows(rows), _cols(cols), _data(std::move(values)) {\n        assert(rows\
    \ >= 0);\n        assert(cols >= 0);\n        assert(_data.size() == std::size_t(rows)\
    \ * std::size_t(cols));\n    }\n\n    explicit Matrix(const std::vector<std::vector<T>>&\
    \ values)\n        : _rows(int(values.size())), _cols(values.empty() ? 0 : int(values[0].size())),\n\
    \          _data(storage_size(_rows, _cols)) {\n        for (int row = 0; row\
    \ < _rows; row++) {\n            assert(int(values[std::size_t(row)].size()) ==\
    \ _cols);\n            for (int col = 0; col < _cols; col++) {\n             \
    \   (*this)[row][col] = values[std::size_t(row)][std::size_t(col)];\n        \
    \    }\n        }\n    }\n\n    int rows() const {\n        return _rows;\n  \
    \  }\n\n    int cols() const {\n        return _cols;\n    }\n\n    bool empty()\
    \ const {\n        return _rows == 0 || _cols == 0;\n    }\n\n    std::vector<T>&\
    \ data() {\n        return _data;\n    }\n\n    const std::vector<T>& data() const\
    \ {\n        return _data;\n    }\n\n    T* operator[](int row) {\n        assert(0\
    \ <= row && row < _rows);\n        return _data.data() + std::size_t(row) * std::size_t(_cols);\n\
    \    }\n\n    const T* operator[](int row) const {\n        assert(0 <= row &&\
    \ row < _rows);\n        return _data.data() + std::size_t(row) * std::size_t(_cols);\n\
    \    }\n\n    T& operator()(int row, int col) {\n        assert(0 <= col && col\
    \ < _cols);\n        return (*this)[row][col];\n    }\n\n    const T& operator()(int\
    \ row, int col) const {\n        assert(0 <= col && col < _cols);\n        return\
    \ (*this)[row][col];\n    }\n\n    static Matrix identity(int size) {\n      \
    \  assert(size >= 0);\n        Matrix result(size, size);\n        for (int i\
    \ = 0; i < size; i++) result[i][i] = T(1);\n        return result;\n    }\n\n\
    \    Matrix transposed() const {\n        Matrix result(_cols, _rows);\n     \
    \   for (int row = 0; row < _rows; row++) {\n            for (int col = 0; col\
    \ < _cols; col++) {\n                result[col][row] = (*this)[row][col];\n \
    \           }\n        }\n        return result;\n    }\n\n    void swap_rows(int\
    \ first, int second) {\n        assert(0 <= first && first < _rows);\n       \
    \ assert(0 <= second && second < _rows);\n        if (first == second) return;\n\
    \        for (int col = 0; col < _cols; col++) {\n            std::swap((*this)[first][col],\
    \ (*this)[second][col]);\n        }\n    }\n\n    Matrix& operator+=(const Matrix&\
    \ rhs) {\n        assert(_rows == rhs._rows && _cols == rhs._cols);\n        for\
    \ (std::size_t i = 0; i < _data.size(); i++) _data[i] += rhs._data[i];\n     \
    \   return *this;\n    }\n\n    Matrix& operator-=(const Matrix& rhs) {\n    \
    \    assert(_rows == rhs._rows && _cols == rhs._cols);\n        for (std::size_t\
    \ i = 0; i < _data.size(); i++) _data[i] -= rhs._data[i];\n        return *this;\n\
    \    }\n\n    Matrix& operator*=(const T& scalar) {\n        for (T& value : _data)\
    \ value *= scalar;\n        return *this;\n    }\n\n    Matrix& operator/=(const\
    \ T& scalar) {\n        for (T& value : _data) value /= scalar;\n        return\
    \ *this;\n    }\n\n    Matrix& operator*=(const Matrix& rhs) {\n        return\
    \ *this = *this * rhs;\n    }\n\n    Matrix operator+() const {\n        return\
    \ *this;\n    }\n\n    Matrix operator-() const {\n        Matrix result = *this;\n\
    \        for (T& value : result._data) value = T() - value;\n        return result;\n\
    \    }\n\n    friend Matrix operator+(Matrix lhs, const Matrix& rhs) {\n     \
    \   return lhs += rhs;\n    }\n\n    friend Matrix operator-(Matrix lhs, const\
    \ Matrix& rhs) {\n        return lhs -= rhs;\n    }\n\n    friend Matrix operator*(Matrix\
    \ lhs, const T& rhs) {\n        return lhs *= rhs;\n    }\n\n    friend Matrix\
    \ operator*(const T& lhs, Matrix rhs) {\n        return rhs *= lhs;\n    }\n\n\
    \    friend Matrix operator/(Matrix lhs, const T& rhs) {\n        return lhs /=\
    \ rhs;\n    }\n\n    friend Matrix operator*(const Matrix& lhs, const Matrix&\
    \ rhs) {\n        assert(lhs._cols == rhs._rows);\n        Matrix result(lhs._rows,\
    \ rhs._cols);\n        for (int row = 0; row < lhs._rows; row++) {\n         \
    \   T* output = result[row];\n            for (int middle = 0; middle < lhs._cols;\
    \ middle++) {\n                const T coefficient = lhs[row][middle];\n     \
    \           if (coefficient == T()) continue;\n                const T* input\
    \ = rhs[middle];\n                for (int col = 0; col < rhs._cols; col++) {\n\
    \                    output[col] += coefficient * input[col];\n              \
    \  }\n            }\n        }\n        return result;\n    }\n\n    friend std::vector<T>\
    \ operator*(const Matrix& lhs, const std::vector<T>& rhs) {\n        assert(lhs._cols\
    \ == int(rhs.size()));\n        std::vector<T> result(std::size_t(lhs._rows));\n\
    \        for (int row = 0; row < lhs._rows; row++) {\n            T value = T();\n\
    \            for (int col = 0; col < lhs._cols; col++) {\n                value\
    \ += lhs[row][col] * rhs[std::size_t(col)];\n            }\n            result[std::size_t(row)]\
    \ = value;\n        }\n        return result;\n    }\n\n    friend std::vector<T>\
    \ operator*(const std::vector<T>& lhs, const Matrix& rhs) {\n        assert(int(lhs.size())\
    \ == rhs._rows);\n        std::vector<T> result(std::size_t(rhs._cols));\n   \
    \     for (int row = 0; row < rhs._rows; row++) {\n            if (lhs[std::size_t(row)]\
    \ == T()) continue;\n            for (int col = 0; col < rhs._cols; col++) {\n\
    \                result[std::size_t(col)] += lhs[std::size_t(row)] * rhs[row][col];\n\
    \            }\n        }\n        return result;\n    }\n\n    bool operator==(const\
    \ Matrix& rhs) const {\n        return _rows == rhs._rows && _cols == rhs._cols\
    \ && _data == rhs._data;\n    }\n\n    bool operator!=(const Matrix& rhs) const\
    \ {\n        return !(*this == rhs);\n    }\n\n    Matrix pow(std::uint64_t exponent)\
    \ const {\n        assert(_rows == _cols);\n        Matrix result = identity(_rows);\n\
    \        Matrix base = *this;\n        while (exponent > 0) {\n            if\
    \ (exponent & 1) result *= base;\n            exponent >>= 1;\n            if\
    \ (exponent > 0) base *= base;\n        }\n        return result;\n    }\n};\n\
    \n}  // namespace matrix\n}  // namespace m1une\n\n\n#line 9 \"math/matrix/determinant_mod.hpp\"\
    \n\nnamespace m1une {\nnamespace matrix {\n\nnamespace detail {\n\ninline std::uint64_t\
    \ determinant_multiply_mod(std::uint64_t lhs,\n                              \
    \                std::uint64_t rhs,\n                                        \
    \      std::uint64_t modulus) {\n    return std::uint64_t(static_cast<unsigned\
    \ __int128>(lhs) * rhs % modulus);\n}\n\ninline std::uint64_t determinant_subtract_product_mod(\n\
    \    std::uint64_t value, std::uint64_t lhs, std::uint64_t rhs,\n    std::uint64_t\
    \ modulus) {\n    const std::uint64_t product = determinant_multiply_mod(lhs,\
    \ rhs, modulus);\n    return std::uint64_t((static_cast<unsigned __int128>(value)\
    \ + modulus - product) %\n                         modulus);\n}\n\ninline std::uint64_t\
    \ determinant_add_products_mod(\n    std::uint64_t first_lhs, std::uint64_t first_rhs,\n\
    \    std::uint64_t second_lhs, std::uint64_t second_rhs,\n    std::uint64_t modulus)\
    \ {\n    const std::uint64_t first =\n        determinant_multiply_mod(first_lhs,\
    \ first_rhs, modulus);\n    const std::uint64_t second =\n        determinant_multiply_mod(second_lhs,\
    \ second_rhs, modulus);\n    return std::uint64_t((static_cast<unsigned __int128>(first)\
    \ + second) % modulus);\n}\n\ntemplate <class Integer>\nstd::uint64_t determinant_normalize(Integer\
    \ value, std::uint64_t modulus) {\n    static_assert(std::is_integral_v<Integer>);\n\
    \    static_assert(sizeof(Integer) <= sizeof(std::uint64_t));\n    if constexpr\
    \ (std::is_signed_v<Integer>) {\n        __int128 residue = static_cast<__int128>(value)\
    \ % static_cast<__int128>(modulus);\n        if (residue < 0) residue += modulus;\n\
    \        return std::uint64_t(residue);\n    } else {\n        return std::uint64_t(static_cast<unsigned\
    \ __int128>(value) % modulus);\n    }\n}\n\n}  // namespace detail\n\ntemplate\
    \ <class Integer>\nstd::uint64_t determinant_mod(const Matrix<Integer>& matrix,\n\
    \                              std::uint64_t modulus) {\n    static_assert(std::is_integral_v<Integer>);\n\
    \    assert(matrix.rows() == matrix.cols());\n    assert(modulus > 0);\n    const\
    \ int size = matrix.rows();\n    if (size == 0) return std::uint64_t(1) % modulus;\n\
    \n    Matrix<std::uint64_t> reduced(size, size);\n    for (int row = 0; row <\
    \ size; row++) {\n        for (int col = 0; col < size; col++) {\n           \
    \ reduced[row][col] =\n                detail::determinant_normalize(matrix[row][col],\
    \ modulus);\n        }\n    }\n\n    std::uint64_t result = std::uint64_t(1) %\
    \ modulus;\n    bool negate = false;\n    for (int col = 0; col < size; col++)\
    \ {\n        int pivot = col;\n        while (pivot < size && reduced[pivot][col]\
    \ == 0) pivot++;\n        if (pivot == size) return 0;\n        if (pivot != col)\
    \ {\n            reduced.swap_rows(pivot, col);\n            negate = !negate;\n\
    \        }\n\n        for (int row = col + 1; row < size; row++) {\n         \
    \   std::uint64_t upper = reduced[col][col];\n            std::uint64_t lower\
    \ = reduced[row][col];\n            if (lower == 0) continue;\n\n            std::uint64_t\
    \ upper_upper = 1 % modulus;\n            std::uint64_t upper_lower = 0;\n   \
    \         std::uint64_t lower_upper = 0;\n            std::uint64_t lower_lower\
    \ = 1 % modulus;\n            while (upper != 0 && lower != 0) {\n           \
    \     if (upper < lower) {\n                    const std::uint64_t quotient =\
    \ lower / upper;\n                    lower -= quotient * upper;\n           \
    \         lower_upper = detail::determinant_subtract_product_mod(\n          \
    \              lower_upper, quotient, upper_upper, modulus);\n               \
    \     lower_lower = detail::determinant_subtract_product_mod(\n              \
    \          lower_lower, quotient, upper_lower, modulus);\n                } else\
    \ {\n                    const std::uint64_t quotient = upper / lower;\n     \
    \               upper -= quotient * lower;\n                    upper_upper =\
    \ detail::determinant_subtract_product_mod(\n                        upper_upper,\
    \ quotient, lower_upper, modulus);\n                    upper_lower = detail::determinant_subtract_product_mod(\n\
    \                        upper_lower, quotient, lower_lower, modulus);\n     \
    \           }\n            }\n\n            for (int index = col; index < size;\
    \ index++) {\n                const std::uint64_t old_upper = reduced[col][index];\n\
    \                const std::uint64_t old_lower = reduced[row][index];\n      \
    \          reduced[col][index] = detail::determinant_add_products_mod(\n     \
    \               upper_upper, old_upper, upper_lower, old_lower, modulus);\n  \
    \              reduced[row][index] = detail::determinant_add_products_mod(\n \
    \                   lower_upper, old_upper, lower_lower, old_lower, modulus);\n\
    \            }\n            if (upper == 0) {\n                reduced.swap_rows(col,\
    \ row);\n                negate = !negate;\n            }\n        }\n\n     \
    \   result = detail::determinant_multiply_mod(\n            result, reduced[col][col],\
    \ modulus);\n        if (result == 0) return 0;\n    }\n    return negate ? modulus\
    \ - result : result;\n}\n\n}  // namespace matrix\n}  // namespace m1une\n\n\n\
    #line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line 5 \"utilities/fast_io.hpp\"\n#include\
    \ <array>\n#include <cerrno>\n#include <charconv>\n#line 9 \"utilities/fast_io.hpp\"\
    \n#include <cstdio>\n#include <cstdlib>\n#line 12 \"utilities/fast_io.hpp\"\n\
    #include <cstring>\n#include <iterator>\n#include <string>\n#include <sys/stat.h>\n\
    #line 18 \"utilities/fast_io.hpp\"\n#include <unistd.h>\n#line 20 \"utilities/fast_io.hpp\"\
    \n\nnamespace m1une {\nnamespace utilities {\n\nstruct FastOutput;\n\nnamespace\
    \ internal {\n\n// Shared with the convenience helpers in template.hpp.\ninline\
    \ FastOutput* standard_output_instance = nullptr;\n\n// Detect std::begin(x),\
    \ std::end(x).\ntemplate <class T, class = void>\nstruct is_range : std::false_type\
    \ {};\n\ntemplate <class T>\nstruct is_range<T, std::void_t<\n    decltype(std::begin(std::declval<T&>())),\n\
    \    decltype(std::end(std::declval<T&>()))\n>> : std::true_type {};\n\ntemplate\
    \ <class T>\ninline constexpr bool is_range_v = is_range<T>::value;\n\ntemplate\
    \ <class T>\nusing range_reference_t = decltype(*std::begin(std::declval<T&>()));\n\
    \ntemplate <class T>\nusing range_value_t = std::remove_cv_t<std::remove_reference_t<range_reference_t<T>>>;\n\
    \ntemplate <class T, class = void>\nstruct range_stored_value {\n    using type\
    \ = range_value_t<T>;\n};\n\ntemplate <class T>\nstruct range_stored_value<T,\
    \ std::void_t<typename std::remove_cv_t<std::remove_reference_t<T>>::value_type>>\
    \ {\n    using type = typename std::remove_cv_t<std::remove_reference_t<T>>::value_type;\n\
    };\n\ntemplate <class T>\nusing range_stored_value_t = typename range_stored_value<T>::type;\n\
    \n// Treat strings and C strings as scalar output objects, not as ranges.\ntemplate\
    \ <class T>\nstruct is_char_array : std::false_type {};\n\ntemplate <class T,\
    \ std::size_t N>\nstruct is_char_array<T[N]>\n    : std::bool_constant<std::is_same_v<std::remove_cv_t<T>,\
    \ char>> {};\n\ntemplate <class T>\nstruct is_string_like\n    : std::bool_constant<\n\
    \          std::is_same_v<std::decay_t<T>, std::string>\n          || std::is_same_v<std::decay_t<T>,\
    \ const char*>\n          || std::is_same_v<std::decay_t<T>, char*>\n        \
    \  || is_char_array<std::remove_reference_t<T>>::value\n      > {};\n\ntemplate\
    \ <class T>\ninline constexpr bool is_string_like_v = is_string_like<T>::value;\n\
    \n// ModInt-like type: x.val() is printable, and x can be assigned from long long.\n\
    template <class T, class = void>\nstruct has_val_method : std::false_type {};\n\
    \ntemplate <class T>\nstruct has_val_method<T, std::void_t<decltype(std::declval<const\
    \ T&>().val())>>\n    : std::true_type {};\n\ntemplate <class T>\ninline constexpr\
    \ bool has_val_method_v = has_val_method<T>::value;\n\ntemplate <class T, class\
    \ = void>\nstruct has_static_mod_raw : std::false_type {};\n\ntemplate <class\
    \ T>\nstruct has_static_mod_raw<\n    T, std::void_t<decltype(T::mod()), decltype(T::raw(std::declval<uint32_t>()))>>\n\
    \    : std::true_type {};\n\ntemplate <class T>\ninline constexpr bool has_static_mod_raw_v\
    \ = has_static_mod_raw<T>::value;\n\n// libstdc++ before GCC 16 does not classify\
    \ __int128 as an integral type in\n// strict ISO modes such as -std=c++23. Keep\
    \ the fast-I/O interface independent\n// of that implementation detail.\ntemplate\
    \ <class T>\ninline constexpr bool is_integral_v =\n    std::is_integral_v<T>\n\
    \    || std::is_same_v<std::remove_cv_t<T>, __int128_t>\n    || std::is_same_v<std::remove_cv_t<T>,\
    \ __uint128_t>;\n\ntemplate <class T>\ninline constexpr bool is_signed_v =\n \
    \   std::is_signed_v<T>\n    || std::is_same_v<std::remove_cv_t<T>, __int128_t>;\n\
    \ntemplate <class T>\nstruct make_unsigned {\n    using type = std::make_unsigned_t<T>;\n\
    };\n\ntemplate <>\nstruct make_unsigned<__int128_t> {\n    using type = __uint128_t;\n\
    };\n\ntemplate <>\nstruct make_unsigned<__uint128_t> {\n    using type = __uint128_t;\n\
    };\n\ntemplate <class T>\nusing make_unsigned_t = typename make_unsigned<std::remove_cv_t<T>>::type;\n\
    \n}  // namespace internal\n\nstruct FastInput {\n    static constexpr int buffer_size\
    \ = 1 << 20;\n\n   private:\n    std::FILE* _stream;\n    char _buffer[buffer_size];\n\
    \    int _position;\n    int _length;\n    int _file_descriptor;\n    bool _streaming;\n\
    \n    bool refill() {\n        _position = 0;\n        if (_streaming) {\n   \
    \         ssize_t length;\n            do {\n                length = ::read(_file_descriptor,\
    \ _buffer, buffer_size);\n            } while (length < 0 && errno == EINTR);\n\
    \            if (length <= 0) {\n                _length = 0;\n              \
    \  return false;\n            }\n            _length = int(length);\n        }\
    \ else {\n            _length = int(std::fread(_buffer, 1, buffer_size, _stream));\n\
    \        }\n        return _length != 0;\n    }\n\n    template <class T>\n  \
    \  bool read_integer_from_stream(T& value) {\n        if (!skip_spaces()) return\
    \ false;\n        int c = read_char_raw();\n\n        bool negative = false;\n\
    \        if (c == '-') {\n            negative = true;\n            c = read_char_raw();\n\
    \        }\n\n        if constexpr (internal::is_signed_v<T>) {\n            T\
    \ result = 0;\n            while ('0' <= c && c <= '9') {\n                result\
    \ = negative ? result * 10 - (c - '0')\n                                  : result\
    \ * 10 + (c - '0');\n                c = read_char_raw();\n            }\n   \
    \         value = result;\n        } else {\n            T result = 0;\n     \
    \       while ('0' <= c && c <= '9') {\n                result = result * 10 +\
    \ T(c - '0');\n                c = read_char_raw();\n            }\n         \
    \   value = negative ? T(0) - result : result;\n        }\n        return true;\n\
    \    }\n\n    bool prepare_number() {\n        if (_length - _position >= 64)\
    \ return true;\n        const int remaining = _length - _position;\n        if\
    \ (remaining > 0) std::memmove(_buffer, _buffer + _position, remaining);\n   \
    \     const int added = int(std::fread(_buffer + remaining, 1, buffer_size - remaining,\
    \ _stream));\n        _position = 0;\n        _length = remaining + added;\n \
    \       if (_length < buffer_size) _buffer[_length] = '\\0';\n        return _length\
    \ != 0;\n    }\n\n   public:\n    explicit FastInput(std::FILE* stream = stdin)\n\
    \        : _stream(stream),\n          _position(0),\n          _length(0),\n\
    \          _file_descriptor(::fileno(stream)),\n          _streaming([&] {\n \
    \             struct stat status;\n              return _file_descriptor >= 0\n\
    \                     && ::fstat(_file_descriptor, &status) == 0\n           \
    \          && !S_ISREG(status.st_mode);\n          }()) {}\n\n    FastInput(const\
    \ FastInput&) = delete;\n    FastInput& operator=(const FastInput&) = delete;\n\
    \n    int read_char_raw() {\n        if (_position == _length && !refill()) return\
    \ EOF;\n        return _buffer[_position++];\n    }\n\n    bool skip_spaces()\
    \ {\n        int c = read_char_raw();\n        while (c != EOF && c <= ' ') c\
    \ = read_char_raw();\n        if (c == EOF) return false;\n        --_position;\n\
    \        return true;\n    }\n\n    bool read(char& value) {\n        if (!skip_spaces())\
    \ return false;\n        value = char(read_char_raw());\n        return true;\n\
    \    }\n\n    bool read(std::string& value) {\n        if (!skip_spaces()) return\
    \ false;\n        value.clear();\n        while (true) {\n            const int\
    \ begin = _position;\n            while (_position < _length &&\n            \
    \       static_cast<unsigned char>(_buffer[_position]) > ' ') {\n            \
    \    ++_position;\n            }\n            value.append(_buffer + begin, _position\
    \ - begin);\n            if (_position < _length) {\n                ++_position;\n\
    \                return true;\n            }\n            if (!refill()) return\
    \ true;\n        }\n    }\n\n    bool read(bool& value) {\n        int x;\n  \
    \      if (!read(x)) return false;\n        value = x != 0;\n        return true;\n\
    \    }\n\n    template <class T>\n    std::enable_if_t<\n        internal::is_integral_v<T>\n\
    \            && !std::is_same_v<std::remove_cv_t<T>, bool>\n            && !std::is_same_v<std::remove_cv_t<T>,\
    \ char>,\n        bool\n    >\n    read(T& value) {\n        if (_streaming) return\
    \ read_integer_from_stream(value);\n        if (!prepare_number()) return false;\n\
    \        int c = static_cast<unsigned char>(_buffer[_position++]);\n        while\
    \ (c <= ' ') c = static_cast<unsigned char>(_buffer[_position++]);\n\n       \
    \ bool negative = false;\n        if (c == '-') {\n            negative = true;\n\
    \            c = static_cast<unsigned char>(_buffer[_position++]);\n        }\n\
    \n        if constexpr (internal::is_signed_v<T>) {\n            T result = 0;\n\
    \            while ('0' <= c && c <= '9') {\n                const int first =\
    \ c - '0';\n                const int second = static_cast<unsigned char>(_buffer[_position])\
    \ - '0';\n                if (0 <= second && second <= 9) {\n                \
    \    result = negative ? result * 100 - (first * 10 + second)\n              \
    \                        : result * 100 + (first * 10 + second);\n           \
    \         ++_position;\n                } else {\n                    result =\
    \ negative ? result * 10 - first : result * 10 + first;\n                }\n \
    \               c = static_cast<unsigned char>(_buffer[_position++]);\n      \
    \      }\n            value = result;\n        } else {\n            T result\
    \ = 0;\n            while ('0' <= c && c <= '9') {\n                const unsigned\
    \ first = unsigned(c - '0');\n                const int second = static_cast<unsigned\
    \ char>(_buffer[_position]) - '0';\n                if (0 <= second && second\
    \ <= 9) {\n                    result = result * 100 + T(first * 10 + unsigned(second));\n\
    \                    ++_position;\n                } else {\n                \
    \    result = result * 10 + T(first);\n                }\n                c =\
    \ static_cast<unsigned char>(_buffer[_position++]);\n            }\n         \
    \   value = negative ? T(0) - result : result;\n        }\n        if (_position\
    \ > _length) _position = _length;\n        return true;\n    }\n\n    template\
    \ <class T>\n    std::enable_if_t<std::is_floating_point_v<T>, bool>\n    read(T&\
    \ value) {\n        if (!skip_spaces()) return false;\n        int c = read_char_raw();\n\
    \        bool negative = false;\n        if (c == '-' || c == '+') {\n       \
    \     negative = c == '-';\n            c = read_char_raw();\n        }\n\n  \
    \      long double result = 0;\n        while ('0' <= c && c <= '9') {\n     \
    \       result = result * 10 + (c - '0');\n            c = read_char_raw();\n\
    \        }\n        if (c == '.') {\n            long double place = 0.1L;\n \
    \           c = read_char_raw();\n            while ('0' <= c && c <= '9') {\n\
    \                result += (c - '0') * place;\n                place *= 0.1L;\n\
    \                c = read_char_raw();\n            }\n        }\n        if (c\
    \ == 'e' || c == 'E') {\n            c = read_char_raw();\n            bool exponent_negative\
    \ = false;\n            if (c == '-' || c == '+') {\n                exponent_negative\
    \ = c == '-';\n                c = read_char_raw();\n            }\n         \
    \   int exponent = 0;\n            while ('0' <= c && c <= '9') {\n          \
    \      exponent = exponent * 10 + (c - '0');\n                c = read_char_raw();\n\
    \            }\n            long double scale = 1;\n            long double power\
    \ = 10;\n            while (exponent > 0) {\n                if (exponent & 1)\
    \ scale *= power;\n                power *= power;\n                exponent >>=\
    \ 1;\n            }\n            result = exponent_negative ? result / scale :\
    \ result * scale;\n        }\n        value = static_cast<T>(negative ? -result\
    \ : result);\n        return true;\n    }\n\n    template <class T>\n    std::enable_if_t<\n\
    \        internal::has_val_method_v<T>\n            && !internal::is_integral_v<T>\n\
    \            && !internal::is_range_v<T>,\n        bool\n    >\n    read(T& value)\
    \ {\n        long long x;\n        if (!read(x)) return false;\n        if constexpr\
    \ (internal::has_static_mod_raw_v<T>) {\n            if (x >= 0 && uint64_t(x)\
    \ < uint64_t(T::mod())) {\n                value = T::raw(uint32_t(x));\n    \
    \        } else {\n                value = T(x);\n            }\n        } else\
    \ {\n            value = T(x);\n        }\n        return true;\n    }\n\n   \
    \ template <class First, class Second>\n    bool read(std::pair<First, Second>&\
    \ value) {\n        if (!read(value.first)) return false;\n        return read(value.second);\n\
    \    }\n\n    template <class Range>\n    std::enable_if_t<\n        internal::is_range_v<Range>\n\
    \            && !internal::is_string_like_v<Range>,\n        bool\n    >\n   \
    \ read(Range& range) {\n        using StoredValue = internal::range_stored_value_t<Range>;\n\
    \        constexpr bool nested = internal::is_range_v<StoredValue>\n         \
    \                       && !internal::is_string_like_v<StoredValue>;\n\n     \
    \   for (auto&& value : range) {\n            if constexpr (std::is_same_v<StoredValue,\
    \ bool> && !nested) {\n                bool x;\n                if (!read(x))\
    \ return false;\n                value = x;\n            } else {\n          \
    \      if (!read(value)) return false;\n            }\n        }\n        return\
    \ true;\n    }\n\n    template <class First, class Second, class... Rest>\n  \
    \  bool read(First& first, Second& second, Rest&... rest) {\n        if (!read(first))\
    \ return false;\n        return read(second, rest...);\n    }\n\n    template\
    \ <class T>\n    FastInput& operator>>(T& value) {\n        if (!read(value))\
    \ std::abort();\n        return *this;\n    }\n};\n\nstruct FastOutput {\n   \
    \ static constexpr int buffer_size = 1 << 20;\n\n   private:\n    inline static\
    \ const auto digit_quads = [] {\n        std::array<char, 40000> result{};\n \
    \       for (int i = 0; i < 10000; i++) {\n            int value = i;\n      \
    \      for (int j = 3; j >= 0; j--) {\n                result[4 * i + j] = char('0'\
    \ + value % 10);\n                value /= 10;\n            }\n        }\n   \
    \     return result;\n    }();\n\n    std::FILE* _stream;\n    char _buffer[buffer_size];\n\
    \    int _position;\n    int _precision;\n    std::chars_format _float_format;\n\
    \    char _range_separator;\n    std::string* _capture = nullptr;\n\n    template\
    \ <class T>\n    std::string format_cell(const T& value) {\n        std::string\
    \ result;\n        struct CaptureGuard {\n            std::string*& target;\n\
    \            std::string* previous;\n            ~CaptureGuard() { target = previous;\
    \ }\n        } guard{_capture, _capture};\n        _capture = &result;\n     \
    \   write(value);\n        return result;\n    }\n\n    template <class Matrix>\n\
    \    void write_aligned_matrix(const Matrix& matrix) {\n        std::vector<std::vector<std::string>>\
    \ rows;\n        std::vector<std::size_t> widths;\n        for (const auto& row\
    \ : matrix) {\n            auto& cells = rows.emplace_back();\n            std::size_t\
    \ column = 0;\n            for (const auto& value : row) {\n                cells.push_back(format_cell(value));\n\
    \                if (column == widths.size()) widths.push_back(0);\n         \
    \       widths[column] = std::max(widths[column], cells.back().size());\n    \
    \            ++column;\n            }\n        }\n        bool first = true;\n\
    \        for (const auto& row : rows) {\n            if (!first) write_char('\\\
    n');\n            first = false;\n            for (std::size_t column = 0; column\
    \ < row.size(); ++column) {\n                if (column != 0) write_char(_range_separator);\n\
    \                for (std::size_t padding = row[column].size();\n            \
    \         padding < widths[column]; ++padding) {\n                    write_char('\
    \ ');\n                }\n                write(row[column]);\n            }\n\
    \        }\n    }\n\n   public:\n    explicit FastOutput(std::FILE* stream = stdout)\n\
    \        : _stream(stream),\n          _position(0),\n          _precision(6),\n\
    \          _float_format(std::chars_format::general),\n          _range_separator('\
    \ ') {\n        if (_stream == stdout\n            && internal::standard_output_instance\
    \ == nullptr) {\n            internal::standard_output_instance = this;\n    \
    \    }\n    }\n\n    FastOutput(const FastOutput&) = delete;\n    FastOutput&\
    \ operator=(const FastOutput&) = delete;\n\n    ~FastOutput() {\n        flush();\n\
    \        if (internal::standard_output_instance == this) {\n            internal::standard_output_instance\
    \ = nullptr;\n        }\n    }\n\n    void flush() {\n        if (_position !=\
    \ 0) {\n            std::fwrite(_buffer, 1, _position, _stream);\n           \
    \ _position = 0;\n        }\n        std::fflush(_stream);\n    }\n\n    void\
    \ write_char(char c) {\n        if (_capture != nullptr) {\n            _capture->push_back(c);\n\
    \            return;\n        }\n        if (_position == buffer_size) flush();\n\
    \        _buffer[_position++] = c;\n    }\n\n    void write(const char* s) {\n\
    \        while (*s != '\\0') write_char(*s++);\n    }\n\n    void write(const\
    \ std::string& s) {\n        if (_capture != nullptr) {\n            _capture->append(s);\n\
    \            return;\n        }\n        std::size_t position = 0;\n        while\
    \ (position < s.size()) {\n            if (_position == buffer_size) flush();\n\
    \            const std::size_t copied =\n                std::min<std::size_t>(buffer_size\
    \ - _position, s.size() - position);\n            std::memcpy(_buffer + _position,\
    \ s.data() + position, copied);\n            _position += int(copied);\n     \
    \       position += copied;\n        }\n    }\n\n    void write(char c) {\n  \
    \      write_char(c);\n    }\n\n    void write(bool value) {\n        write_char(value\
    \ ? '1' : '0');\n    }\n\n    template <class T>\n    std::enable_if_t<std::is_floating_point_v<T>>\n\
    \    write(T value) {\n        char digits[128];\n        auto [end, error] =\
    \ std::to_chars(\n            digits,\n            digits + sizeof(digits),\n\
    \            value,\n            _float_format,\n            _precision\n    \
    \    );\n        if (error != std::errc()) std::abort();\n        for (const char*\
    \ pointer = digits; pointer != end; pointer++) {\n            write_char(*pointer);\n\
    \        }\n    }\n\n    template <class T>\n    std::enable_if_t<\n        internal::is_integral_v<T>\n\
    \            && !std::is_same_v<std::remove_cv_t<T>, bool>\n            && !std::is_same_v<std::remove_cv_t<T>,\
    \ char>\n    >\n    write(T value) {\n        using Raw = std::remove_cv_t<T>;\n\
    \        using Unsigned = internal::make_unsigned_t<Raw>;\n\n        Unsigned\
    \ magnitude;\n        if constexpr (internal::is_signed_v<Raw>) {\n          \
    \  if (value < 0) {\n                write_char('-');\n                magnitude\
    \ = Unsigned(0) - Unsigned(value);\n            } else {\n                magnitude\
    \ = Unsigned(value);\n            }\n        } else {\n            magnitude =\
    \ value;\n        }\n\n        if (magnitude == 0) {\n            write_char('0');\n\
    \            return;\n        }\n\n        unsigned chunks[16];\n        int count\
    \ = 0;\n        while (magnitude >= 10000) {\n            const Unsigned quotient\
    \ = magnitude / 10000;\n            chunks[count++] = unsigned(magnitude - quotient\
    \ * 10000);\n            magnitude = quotient;\n        }\n        if (_capture\
    \ == nullptr && _position > buffer_size - 64) flush();\n        char captured[64];\n\
    \        char* const begin = _capture != nullptr ? captured : _buffer + _position;\n\
    \        char* destination = begin;\n        const unsigned leading = unsigned(magnitude);\n\
    \        const char* first = digit_quads.data() + 4 * leading;\n        int skip\
    \ = leading < 10 ? 3 : leading < 100 ? 2 : leading < 1000 ? 1 : 0;\n        for\
    \ (; skip < 4; skip++) *destination++ = first[skip];\n        while (count--)\
    \ {\n            const char* digits = digit_quads.data() + 4 * chunks[count];\n\
    \            std::memcpy(destination, digits, 4);\n            destination +=\
    \ 4;\n        }\n        if (_capture != nullptr) {\n            _capture->append(begin,\
    \ destination - begin);\n        } else {\n            _position += int(destination\
    \ - begin);\n        }\n    }\n\n    template <class T>\n    std::enable_if_t<\n\
    \        internal::has_val_method_v<T>\n            && !internal::is_integral_v<T>\n\
    \            && !internal::is_range_v<T>\n    >\n    write(const T& value) {\n\
    \        write(value.val());\n    }\n\n    template <class First, class Second>\n\
    \    void write(const std::pair<First, Second>& value) {\n        write(value.first);\n\
    \        write_char(' ');\n        write(value.second);\n    }\n\n    template\
    \ <class Range>\n    std::enable_if_t<\n        internal::is_range_v<Range>\n\
    \            && !internal::is_string_like_v<Range>\n    >\n    write(const Range&\
    \ range) {\n        using StoredValue = internal::range_stored_value_t<const Range>;\n\
    \        constexpr bool nested = internal::is_range_v<StoredValue>\n         \
    \                       && !internal::is_string_like_v<StoredValue>;\n\n     \
    \   bool first = true;\n        for (const auto& value : range) {\n          \
    \  if (!first) write_char(nested ? '\\n' : _range_separator);\n            first\
    \ = false;\n            if constexpr (std::is_same_v<StoredValue, bool> && !nested)\
    \ {\n                write(static_cast<bool>(value));\n            } else {\n\
    \                write(value);\n            }\n        }\n    }\n\n    template\
    \ <class First, class... Rest>\n    void print(const First& first, const Rest&...\
    \ rest) {\n        write(first);\n        ((write_char(' '), write(rest)), ...);\n\
    \    }\n\n    void println() {\n        write_char('\\n');\n    }\n\n    void\
    \ set_precision(int precision) {\n        _precision = precision;\n    }\n\n \
    \   void set_fixed(int precision = 6) {\n        _float_format = std::chars_format::fixed;\n\
    \        _precision = precision;\n    }\n\n    void set_general(int precision\
    \ = 6) {\n        _float_format = std::chars_format::general;\n        _precision\
    \ = precision;\n    }\n\n    void set_range_separator(char separator) {\n    \
    \    _range_separator = separator;\n    }\n\n    template <class Matrix>\n   \
    \ void write_aligned(const Matrix& matrix) {\n        using Row = internal::range_stored_value_t<const\
    \ Matrix>;\n        using Cell = internal::range_stored_value_t<const Row>;\n\
    \        static_assert(internal::is_range_v<Row> && !internal::is_string_like_v<Row>,\n\
    \                      \"write_aligned requires a two-dimensional range\");\n\
    \        static_assert(!internal::is_range_v<Cell> || internal::is_string_like_v<Cell>,\n\
    \                      \"write_aligned requires scalar cells\");\n        write_aligned_matrix(matrix);\n\
    \    }\n\n    template <class Matrix>\n    void println_aligned(const Matrix&\
    \ matrix) {\n        write_aligned(matrix);\n        write_char('\\n');\n    }\n\
    \n    template <class... Args>\n    void println(const Args&... args) {\n    \
    \    print(args...);\n        write_char('\\n');\n    }\n\n    template <class\
    \ T>\n    FastOutput& operator<<(const T& value) {\n        write(value);\n  \
    \      return *this;\n    }\n};\n\n}  // namespace utilities\n}  // namespace\
    \ m1une\n\n\n#line 12 \"verify/math/matrix/matrix_det_arbitrary_mod.test.cpp\"\
    \n\nnamespace {\n\ntemplate <class Integer>\nstd::uint64_t naive_determinant_mod(const\
    \ m1une::matrix::Matrix<Integer>& matrix,\n                                  \
    \  std::uint64_t modulus) {\n    const int size = matrix.rows();\n    std::vector<int>\
    \ permutation(size);\n    std::iota(permutation.begin(), permutation.end(), 0);\n\
    \    std::uint64_t result = 0;\n    do {\n        std::uint64_t product = std::uint64_t(1)\
    \ % modulus;\n        int inversions = 0;\n        for (int row = 0; row < size;\
    \ row++) {\n            product = std::uint64_t(\n                static_cast<unsigned\
    \ __int128>(product) *\n                m1une::matrix::detail::determinant_normalize(\n\
    \                    matrix[row][permutation[row]], modulus) %\n             \
    \   modulus);\n            for (int previous = 0; previous < row; previous++)\
    \ {\n                inversions += permutation[previous] > permutation[row];\n\
    \            }\n        }\n        if (inversions & 1) {\n            result =\
    \ std::uint64_t(\n                (static_cast<unsigned __int128>(result) + modulus\
    \ - product) %\n                modulus);\n        } else {\n            result\
    \ = std::uint64_t(\n                (static_cast<unsigned __int128>(result) +\
    \ product) % modulus);\n        }\n    } while (std::next_permutation(permutation.begin(),\
    \ permutation.end()));\n    return result;\n}\n\nstd::uint64_t next_random(std::uint64_t&\
    \ state) {\n    state ^= state << 7;\n    state ^= state >> 9;\n    return state;\n\
    }\n\nvoid focused_tests() {\n    using Matrix = m1une::matrix::Matrix<long long>;\n\
    \    assert(m1une::matrix::determinant_mod(Matrix(0, 0), 12) == 1);\n    assert(m1une::matrix::determinant_mod(Matrix(0,\
    \ 0), 1) == 0);\n\n    Matrix nonunit(2, 2);\n    nonunit[0][0] = 2;\n    nonunit[0][1]\
    \ = 3;\n    nonunit[1][0] = 4;\n    nonunit[1][1] = 5;\n    assert(m1une::matrix::determinant_mod(nonunit,\
    \ 12) == 10);\n\n    m1une::matrix::Matrix<std::uint64_t> wide(2, 2);\n    wide[0][0]\
    \ = std::numeric_limits<std::uint64_t>::max();\n    wide[0][1] = std::numeric_limits<std::uint64_t>::max()\
    \ - 1;\n    wide[1][0] = std::numeric_limits<std::uint64_t>::max() - 2;\n    wide[1][1]\
    \ = std::numeric_limits<std::uint64_t>::max() - 3;\n    constexpr std::uint64_t\
    \ wide_modulus = 18446744073709551557ULL;\n    assert(m1une::matrix::determinant_mod(wide,\
    \ wide_modulus) ==\n           naive_determinant_mod(wide, wide_modulus));\n\n\
    \    std::uint64_t random = 0xa7b4c39580ed162fULL;\n    for (int iteration = 0;\
    \ iteration < 400; iteration++) {\n        const int size = int(next_random(random)\
    \ % 7);\n        const std::uint64_t modulus = 1 + next_random(random) % 200;\n\
    \        Matrix matrix(size, size);\n        for (long long& value : matrix.data())\
    \ {\n            value = static_cast<long long>(next_random(random) % 201) - 100;\n\
    \        }\n        assert(m1une::matrix::determinant_mod(matrix, modulus) ==\n\
    \               naive_determinant_mod(matrix, modulus));\n    }\n}\n\n}  // namespace\n\
    \nint main() {\n    m1une::utilities::FastInput input;\n    m1une::utilities::FastOutput\
    \ output;\n    focused_tests();\n\n    int size;\n    std::uint64_t modulus;\n\
    \    input >> size >> modulus;\n    m1une::matrix::Matrix<std::uint64_t> matrix(size,\
    \ size);\n    for (std::uint64_t& value : matrix.data()) input >> value;\n   \
    \ output << m1une::matrix::determinant_mod(matrix, modulus) << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/matrix_det_arbitrary_mod\"\
    \n\n#include <algorithm>\n#include <cassert>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <vector>\n\n#include \"../../../math/matrix/determinant_mod.hpp\"\
    \n#include \"../../../utilities/fast_io.hpp\"\n\nnamespace {\n\ntemplate <class\
    \ Integer>\nstd::uint64_t naive_determinant_mod(const m1une::matrix::Matrix<Integer>&\
    \ matrix,\n                                    std::uint64_t modulus) {\n    const\
    \ int size = matrix.rows();\n    std::vector<int> permutation(size);\n    std::iota(permutation.begin(),\
    \ permutation.end(), 0);\n    std::uint64_t result = 0;\n    do {\n        std::uint64_t\
    \ product = std::uint64_t(1) % modulus;\n        int inversions = 0;\n       \
    \ for (int row = 0; row < size; row++) {\n            product = std::uint64_t(\n\
    \                static_cast<unsigned __int128>(product) *\n                m1une::matrix::detail::determinant_normalize(\n\
    \                    matrix[row][permutation[row]], modulus) %\n             \
    \   modulus);\n            for (int previous = 0; previous < row; previous++)\
    \ {\n                inversions += permutation[previous] > permutation[row];\n\
    \            }\n        }\n        if (inversions & 1) {\n            result =\
    \ std::uint64_t(\n                (static_cast<unsigned __int128>(result) + modulus\
    \ - product) %\n                modulus);\n        } else {\n            result\
    \ = std::uint64_t(\n                (static_cast<unsigned __int128>(result) +\
    \ product) % modulus);\n        }\n    } while (std::next_permutation(permutation.begin(),\
    \ permutation.end()));\n    return result;\n}\n\nstd::uint64_t next_random(std::uint64_t&\
    \ state) {\n    state ^= state << 7;\n    state ^= state >> 9;\n    return state;\n\
    }\n\nvoid focused_tests() {\n    using Matrix = m1une::matrix::Matrix<long long>;\n\
    \    assert(m1une::matrix::determinant_mod(Matrix(0, 0), 12) == 1);\n    assert(m1une::matrix::determinant_mod(Matrix(0,\
    \ 0), 1) == 0);\n\n    Matrix nonunit(2, 2);\n    nonunit[0][0] = 2;\n    nonunit[0][1]\
    \ = 3;\n    nonunit[1][0] = 4;\n    nonunit[1][1] = 5;\n    assert(m1une::matrix::determinant_mod(nonunit,\
    \ 12) == 10);\n\n    m1une::matrix::Matrix<std::uint64_t> wide(2, 2);\n    wide[0][0]\
    \ = std::numeric_limits<std::uint64_t>::max();\n    wide[0][1] = std::numeric_limits<std::uint64_t>::max()\
    \ - 1;\n    wide[1][0] = std::numeric_limits<std::uint64_t>::max() - 2;\n    wide[1][1]\
    \ = std::numeric_limits<std::uint64_t>::max() - 3;\n    constexpr std::uint64_t\
    \ wide_modulus = 18446744073709551557ULL;\n    assert(m1une::matrix::determinant_mod(wide,\
    \ wide_modulus) ==\n           naive_determinant_mod(wide, wide_modulus));\n\n\
    \    std::uint64_t random = 0xa7b4c39580ed162fULL;\n    for (int iteration = 0;\
    \ iteration < 400; iteration++) {\n        const int size = int(next_random(random)\
    \ % 7);\n        const std::uint64_t modulus = 1 + next_random(random) % 200;\n\
    \        Matrix matrix(size, size);\n        for (long long& value : matrix.data())\
    \ {\n            value = static_cast<long long>(next_random(random) % 201) - 100;\n\
    \        }\n        assert(m1une::matrix::determinant_mod(matrix, modulus) ==\n\
    \               naive_determinant_mod(matrix, modulus));\n    }\n}\n\n}  // namespace\n\
    \nint main() {\n    m1une::utilities::FastInput input;\n    m1une::utilities::FastOutput\
    \ output;\n    focused_tests();\n\n    int size;\n    std::uint64_t modulus;\n\
    \    input >> size >> modulus;\n    m1une::matrix::Matrix<std::uint64_t> matrix(size,\
    \ size);\n    for (std::uint64_t& value : matrix.data()) input >> value;\n   \
    \ output << m1une::matrix::determinant_mod(matrix, modulus) << '\\n';\n}\n"
  dependsOn:
  - math/matrix/determinant_mod.hpp
  - math/matrix/matrix.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/math/matrix/matrix_det_arbitrary_mod.test.cpp
  requiredBy: []
  timestamp: '2026-12-22 21:39:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/math/matrix/matrix_det_arbitrary_mod.test.cpp
layout: document
redirect_from:
- /verify/verify/math/matrix/matrix_det_arbitrary_mod.test.cpp
- /verify/verify/math/matrix/matrix_det_arbitrary_mod.test.cpp.html
title: verify/math/matrix/matrix_det_arbitrary_mod.test.cpp
---
