---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/hash_table/hash_common.hpp
    title: ds/hash_table/hash_common.hpp
  - icon: ':heavy_check_mark:'
    path: ds/hash_table/hash_map.hpp
    title: Hash Map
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
    PROBLEM: https://judge.yosupo.jp/problem/associative_array
    links:
    - https://judge.yosupo.jp/problem/associative_array
  bundledCode: "#line 1 \"verify/ds/hash_table/hash_map.test.cpp\"\n#define PROBLEM\
    \ \"https://judge.yosupo.jp/problem/associative_array\"\n\n#line 1 \"ds/hash_table/hash_map.hpp\"\
    \n\n\n\n#line 1 \"ds/hash_table/hash_common.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <bit>\n#include <chrono>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <new>\n#include <type_traits>\n#include <utility>\n\nnamespace m1une {\nnamespace\
    \ ds {\nnamespace detail {\n\ninline std::uint64_t splitmix64(std::uint64_t x)\
    \ {\n    x += 0x9e3779b97f4a7c15;\n    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;\n\
    \    x = (x ^ (x >> 27)) * 0x94d049bb133111eb;\n    return x ^ (x >> 31);\n}\n\
    \ntemplate <typename Key, typename Hash>\nstd::size_t mixed_hash(const Key& key,\
    \ const Hash& hash) {\n    static const std::uint64_t fixed_random =\n       \
    \ std::chrono::steady_clock::now().time_since_epoch().count();\n    return static_cast<std::size_t>(splitmix64(static_cast<std::uint64_t>(hash(key))\
    \ + fixed_random));\n}\n\ninline std::size_t bit_ceil(std::size_t n) {\n    return\
    \ std::bit_ceil(n);\n}\n\ninline std::size_t bucket_count_for(std::size_t expected_size)\
    \ {\n    return bit_ceil(std::max<std::size_t>(16, expected_size * 10 / 7 + 1));\n\
    }\n\ntemplate <typename T>\nstruct Slot {\n    alignas(T) unsigned char storage[sizeof(T)];\n\
    \n    T* ptr() {\n        return std::launder(reinterpret_cast<T*>(storage));\n\
    \    }\n\n    const T* ptr() const {\n        return std::launder(reinterpret_cast<const\
    \ T*>(storage));\n    }\n\n    template <typename... Args>\n    void construct(Args&&...\
    \ args) {\n        ::new (static_cast<void*>(storage)) T(std::forward<Args>(args)...);\n\
    \    }\n\n    void destroy() {\n        if constexpr (!std::is_trivially_destructible_v<T>)\
    \ {\n            ptr()->~T();\n        }\n    }\n};\n\n}  // namespace detail\n\
    }  // namespace ds\n}  // namespace m1une\n\n\n#line 5 \"ds/hash_table/hash_map.hpp\"\
    \n\n#line 8 \"ds/hash_table/hash_map.hpp\"\n#include <functional>\n#include <initializer_list>\n\
    #include <stdexcept>\n#line 12 \"ds/hash_table/hash_map.hpp\"\n#include <vector>\n\
    \nnamespace m1une {\nnamespace ds {\n\ntemplate <typename Key, typename T, typename\
    \ Hash = std::hash<Key>, typename KeyEqual = std::equal_to<Key>>\nstruct HashMap\
    \ {\n   private:\n    struct Node {\n        Key key;\n        T value;\n\n  \
    \      template <typename K, typename V>\n        Node(K&& node_key, V&& node_value)\
    \ : key(std::forward<K>(node_key)), value(std::forward<V>(node_value)) {}\n  \
    \  };\n\n    static constexpr unsigned char EMPTY = 0;\n    static constexpr unsigned\
    \ char DELETED = 1;\n    static constexpr std::size_t npos = static_cast<std::size_t>(-1);\n\
    \n    std::vector<unsigned char> ctrl;\n    std::vector<detail::Slot<Node>> data;\n\
    \    std::size_t _size = 0;\n    std::size_t _deleted = 0;\n    Hash hasher;\n\
    \    KeyEqual key_equal;\n\n    std::size_t mask() const {\n        return ctrl.size()\
    \ - 1;\n    }\n\n    std::size_t make_hash(const Key& key) const {\n        return\
    \ detail::mixed_hash(key, hasher);\n    }\n\n    static unsigned char fingerprint(std::size_t\
    \ h) {\n        return static_cast<unsigned char>(2 + (h >> (sizeof(std::size_t)\
    \ * 8 - 7)));\n    }\n\n    static bool occupied(unsigned char c) {\n        return\
    \ c >= 2;\n    }\n\n    Node* node_at(std::size_t i) {\n        return data[i].ptr();\n\
    \    }\n\n    const Node* node_at(std::size_t i) const {\n        return data[i].ptr();\n\
    \    }\n\n    void destroy_all() {\n        for (std::size_t i = 0; i < ctrl.size();\
    \ i++) {\n            if (occupied(ctrl[i])) data[i].destroy();\n        }\n \
    \   }\n\n    void reset(std::size_t bucket_count) {\n        destroy_all();\n\
    \        bucket_count = detail::bit_ceil(std::max<std::size_t>(16, bucket_count));\n\
    \        ctrl.assign(bucket_count, EMPTY);\n        data.clear();\n        data.resize(bucket_count);\n\
    \        _size = 0;\n        _deleted = 0;\n    }\n\n    std::size_t find_index(const\
    \ Key& key) const {\n        if (_size == 0) return npos;\n        const std::size_t\
    \ h = make_hash(key);\n        const unsigned char fp = fingerprint(h);\n    \
    \    std::size_t i = h & mask();\n        while (true) {\n            const unsigned\
    \ char c = ctrl[i];\n            if (c == EMPTY) return npos;\n            if\
    \ (c == fp && key_equal(node_at(i)->key, key)) return i;\n            i = (i +\
    \ 1) & mask();\n        }\n    }\n\n    T* insert_existing(Node&& node, std::size_t\
    \ h) {\n        std::size_t i = h & mask();\n        while (occupied(ctrl[i]))\
    \ i = (i + 1) & mask();\n        ctrl[i] = fingerprint(h);\n        data[i].construct(std::move(node));\n\
    \        _size++;\n        return &node_at(i)->value;\n    }\n\n    void rebuild(std::size_t\
    \ bucket_count) {\n        std::vector<unsigned char> old_ctrl = std::move(ctrl);\n\
    \        std::vector<detail::Slot<Node>> old_data = std::move(data);\n\n     \
    \   ctrl.clear();\n        data.clear();\n        bucket_count = detail::bit_ceil(std::max<std::size_t>(16,\
    \ bucket_count));\n        ctrl.assign(bucket_count, EMPTY);\n        data.resize(bucket_count);\n\
    \        _size = 0;\n        _deleted = 0;\n\n        for (std::size_t i = 0;\
    \ i < old_ctrl.size(); i++) {\n            if (occupied(old_ctrl[i])) {\n    \
    \            Node* node = old_data[i].ptr();\n                insert_existing(std::move(*node),\
    \ make_hash(node->key));\n                old_data[i].destroy();\n           \
    \ }\n        }\n    }\n\n    template <typename K, typename V>\n    std::pair<T*,\
    \ bool> insert_impl(K&& key, V&& value) {\n        if (ctrl.empty()) reset(16);\n\
    \n        const std::size_t h = make_hash(key);\n        const unsigned char fp\
    \ = fingerprint(h);\n        std::size_t first_deleted = npos;\n        std::size_t\
    \ i = h & mask();\n        while (true) {\n            const unsigned char c =\
    \ ctrl[i];\n            if (occupied(c)) {\n                Node* node = node_at(i);\n\
    \                if (c == fp && key_equal(node->key, key)) return {&node->value,\
    \ false};\n            } else if (c == DELETED) {\n                if (first_deleted\
    \ == npos) first_deleted = i;\n            } else {\n                // Only a\
    \ new empty slot raises occupancy. Reuse the capacity\n                // if tombstones\
    \ account for much of the occupied space.\n                if (first_deleted ==\
    \ npos &&\n                    (_size + _deleted + 1) * 10 >= ctrl.size() * 7)\
    \ {\n                    // Either argument can be a reference into the old table.\n\
    \                    Node pending(std::forward<K>(key), std::forward<V>(value));\n\
    \                    rebuild(_size < ctrl.size() / 2 ? ctrl.size() : ctrl.size()\
    \ * 2);\n                    return {insert_existing(std::move(pending), h), true};\n\
    \                }\n                const std::size_t pos = first_deleted == npos\
    \ ? i : first_deleted;\n                if (first_deleted != npos) _deleted--;\n\
    \                ctrl[pos] = fp;\n                data[pos].construct(std::forward<K>(key),\
    \ std::forward<V>(value));\n                _size++;\n                return {&node_at(pos)->value,\
    \ true};\n            }\n            i = (i + 1) & mask();\n        }\n    }\n\
    \n   public:\n    HashMap() : hasher(Hash()), key_equal(KeyEqual()) {\n      \
    \  reset(16);\n    }\n\n    explicit HashMap(std::size_t reserve_count, Hash hash_fn\
    \ = Hash(), KeyEqual equal_fn = KeyEqual())\n        : hasher(std::move(hash_fn)),\
    \ key_equal(std::move(equal_fn)) {\n        reset(detail::bucket_count_for(reserve_count));\n\
    \    }\n\n    HashMap(std::initializer_list<std::pair<Key, T>> init, Hash hash_fn\
    \ = Hash(), KeyEqual equal_fn = KeyEqual())\n        : HashMap(init.size(), std::move(hash_fn),\
    \ std::move(equal_fn)) {\n        for (const auto& [key, value] : init) insert(key,\
    \ value);\n    }\n\n    template <typename Iterator>\n    HashMap(Iterator first,\
    \ Iterator last, Hash hash_fn = Hash(), KeyEqual equal_fn = KeyEqual())\n    \
    \    : HashMap(0, std::move(hash_fn), std::move(equal_fn)) {\n        while (first\
    \ != last) {\n            insert(first->first, first->second);\n            ++first;\n\
    \        }\n    }\n\n    HashMap(const HashMap& other) : hasher(other.hasher),\
    \ key_equal(other.key_equal) {\n        ctrl.assign(other.ctrl.size(), EMPTY);\n\
    \        data.resize(other.data.size());\n        for (std::size_t i = 0; i <\
    \ other.ctrl.size(); i++) {\n            ctrl[i] = other.ctrl[i];\n          \
    \  if (occupied(other.ctrl[i])) data[i].construct(other.node_at(i)->key, other.node_at(i)->value);\n\
    \        }\n        _size = other._size;\n        _deleted = other._deleted;\n\
    \    }\n\n    HashMap(HashMap&& other) noexcept\n        : ctrl(std::move(other.ctrl)),\n\
    \          data(std::move(other.data)),\n          _size(other._size),\n     \
    \     _deleted(other._deleted),\n          hasher(std::move(other.hasher)),\n\
    \          key_equal(std::move(other.key_equal)) {\n        other.ctrl.clear();\n\
    \        other.data.clear();\n        other._size = 0;\n        other._deleted\
    \ = 0;\n    }\n\n    HashMap& operator=(const HashMap& other) {\n        if (this\
    \ == &other) return *this;\n        HashMap copy(other);\n        *this = std::move(copy);\n\
    \        return *this;\n    }\n\n    HashMap& operator=(HashMap&& other) noexcept\
    \ {\n        if (this == &other) return *this;\n        destroy_all();\n     \
    \   ctrl = std::move(other.ctrl);\n        data = std::move(other.data);\n   \
    \     _size = other._size;\n        _deleted = other._deleted;\n        hasher\
    \ = std::move(other.hasher);\n        key_equal = std::move(other.key_equal);\n\
    \        other.ctrl.clear();\n        other.data.clear();\n        other._size\
    \ = 0;\n        other._deleted = 0;\n        return *this;\n    }\n\n    ~HashMap()\
    \ {\n        destroy_all();\n    }\n\n    int size() const {\n        return static_cast<int>(_size);\n\
    \    }\n\n    bool empty() const {\n        return _size == 0;\n    }\n\n    std::size_t\
    \ bucket_count() const {\n        return ctrl.size();\n    }\n\n    double load_factor()\
    \ const {\n        return ctrl.empty() ? 0.0 : static_cast<double>(_size) / ctrl.size();\n\
    \    }\n\n    void clear() {\n        reset(ctrl.size());\n    }\n\n    void reserve(std::size_t\
    \ count) {\n        const std::size_t target = detail::bucket_count_for(count);\n\
    \        if (target > ctrl.size() || _deleted > 0) rebuild(std::max(target, ctrl.size()));\n\
    \    }\n\n    std::pair<T*, bool> insert(const Key& key, const T& value) {\n \
    \       return insert_impl(key, value);\n    }\n\n    std::pair<T*, bool> insert(Key&&\
    \ key, T&& value) {\n        return insert_impl(std::move(key), std::move(value));\n\
    \    }\n\n    std::pair<T*, bool> insert(const std::pair<Key, T>& value) {\n \
    \       return insert_impl(value.first, value.second);\n    }\n\n    std::pair<T*,\
    \ bool> insert(std::pair<Key, T>&& value) {\n        return insert_impl(std::move(value.first),\
    \ std::move(value.second));\n    }\n\n    template <typename V>\n    T* insert_or_assign(const\
    \ Key& key, V&& value) {\n        auto result = insert_impl(key, std::forward<V>(value));\n\
    \        if (!result.second) *result.first = std::forward<V>(value);\n       \
    \ return result.first;\n    }\n\n    template <typename V>\n    T* insert_or_assign(Key&&\
    \ key, V&& value) {\n        auto result = insert_impl(std::move(key), std::forward<V>(value));\n\
    \        if (!result.second) *result.first = std::forward<V>(value);\n       \
    \ return result.first;\n    }\n\n    bool erase(const Key& key) {\n        const\
    \ std::size_t i = find_index(key);\n        if (i == npos) return false;\n   \
    \     data[i].destroy();\n        ctrl[i] = DELETED;\n        _size--;\n     \
    \   _deleted++;\n        return true;\n    }\n\n    T* find(const Key& key) {\n\
    \        const std::size_t i = find_index(key);\n        return i == npos ? nullptr\
    \ : &node_at(i)->value;\n    }\n\n    const T* find(const Key& key) const {\n\
    \        const std::size_t i = find_index(key);\n        return i == npos ? nullptr\
    \ : &node_at(i)->value;\n    }\n\n    bool contains(const Key& key) const {\n\
    \        return find_index(key) != npos;\n    }\n\n    int count(const Key& key)\
    \ const {\n        return contains(key) ? 1 : 0;\n    }\n\n    T& at(const Key&\
    \ key) {\n        T* p = find(key);\n        if (p == nullptr) throw std::out_of_range(\"\
    HashMap::at\");\n        return *p;\n    }\n\n    const T& at(const Key& key)\
    \ const {\n        const T* p = find(key);\n        if (p == nullptr) throw std::out_of_range(\"\
    HashMap::at\");\n        return *p;\n    }\n\n    T& operator[](const Key& key)\
    \ {\n        return *insert_impl(key, T()).first;\n    }\n\n    T& operator[](Key&&\
    \ key) {\n        return *insert_impl(std::move(key), T()).first;\n    }\n\n \
    \   std::vector<std::pair<Key, T>> to_vector() const {\n        std::vector<std::pair<Key,\
    \ T>> result;\n        result.reserve(_size);\n        for (std::size_t i = 0;\
    \ i < ctrl.size(); i++) {\n            if (occupied(ctrl[i])) result.emplace_back(node_at(i)->key,\
    \ node_at(i)->value);\n        }\n        return result;\n    }\n};\n\n}  // namespace\
    \ ds\n}  // namespace m1une\n\n\n#line 4 \"verify/ds/hash_table/hash_map.test.cpp\"\
    \n\n#include <cassert>\n#line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line 5 \"utilities/fast_io.hpp\"\
    \n#include <array>\n#include <cerrno>\n#include <charconv>\n#line 9 \"utilities/fast_io.hpp\"\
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
    \ m1une\n\n\n#line 8 \"verify/ds/hash_table/hash_map.test.cpp\"\n#include <unordered_map>\n\
    \nvoid test_rebuild() {\n    m1une::ds::HashMap<int, int> table;\n    for (int\
    \ i = 0; i < 11; ++i) table.insert(i, i + 100);\n    const auto before = table.bucket_count();\n\
    \    table.insert_or_assign(3, table.at(2));\n    assert(table.at(3) == 102 &&\
    \ table.bucket_count() == before);\n    // Both arguments refer to the old allocation\
    \ when the table grows.\n    auto added = table.insert(table.at(0), table.at(1));\n\
    \    assert(added.second && *added.first == 101 && table.at(100) == 101);\n  \
    \  assert(table.bucket_count() > before);\n\n    // Keep a single live key while\
    \ cycling through many temporary keys.\n    int calls = 0;\n    struct CountingHash\
    \ {\n        int* calls;\n        std::size_t operator()(int key) const {\n  \
    \          ++*calls;\n            return std::hash<int>{}(key);\n        }\n \
    \   };\n    m1une::ds::HashMap<int, int, CountingHash> sparse(4096, CountingHash{&calls});\n\
    \    sparse.insert(0, 0);\n    for (int i = 1; i <= 512; ++i) {\n        sparse.insert(i,\
    \ 0);\n        sparse.erase(i);\n    }\n    assert(calls < 1100 && sparse.size()\
    \ == 1 && sparse.contains(0));\n}\n\nvoid self_test() {\n    test_rebuild();\n\
    \    m1une::ds::HashMap<long long, std::string> mp;\n    assert(mp.empty());\n\
    \    auto inserted = mp.insert(5, std::string(\"five\"));\n    assert(inserted.second);\n\
    \    assert(*inserted.first == \"five\");\n    assert(!mp.insert(5, std::string(\"\
    ignored\")).second);\n    assert(mp.insert({6, \"six\"}).second);\n    assert(mp.at(6)\
    \ == \"six\");\n    assert(mp.at(5) == \"five\");\n\n    mp[7] = \"seven\";\n\
    \    mp.insert_or_assign(5, \"FIVE\");\n    assert(mp.at(5) == \"FIVE\");\n  \
    \  assert(mp.contains(7));\n    assert(mp.erase(7));\n    assert(!mp.contains(7));\n\
    \n    m1une::ds::HashMap<long long, int> large;\n    large.reserve(1000);\n  \
    \  for (int i = 0; i < 1000; i++) large[i * 1000000007LL] = i;\n    for (int i\
    \ = 0; i < 1000; i++) assert(large.at(i * 1000000007LL) == i);\n    for (int i\
    \ = 0; i < 500; i++) assert(large.erase(i * 1000000007LL));\n    for (int i =\
    \ 0; i < 500; i++) assert(!large.contains(i * 1000000007LL));\n    for (int i\
    \ = 500; i < 1000; i++) assert(large.at(i * 1000000007LL) == i);\n    auto copied_large\
    \ = large;\n    auto moved_large = std::move(copied_large);\n    assert(copied_large.empty()\
    \ && copied_large.load_factor() == 0.0);\n    assert(!copied_large.contains(0)\
    \ && !copied_large.erase(0));\n    copied_large.insert(42, 7);\n    assert(copied_large.contains(42));\n\
    \    for (int i = 500; i < 1000; i++) assert(moved_large.at(i * 1000000007LL)\
    \ == i);\n\n    m1une::ds::HashMap<int, int> tested;\n    std::unordered_map<int,\
    \ int> expected;\n    unsigned long long seed = 987654321;\n    for (int q = 0;\
    \ q < 10000; q++) {\n        seed = seed * 6364136223846793005ULL + 1442695040888963407ULL;\n\
    \        int x = static_cast<int>((seed >> 32) % 400) - 200;\n        int y =\
    \ static_cast<int>(seed & 1023);\n        int type = static_cast<int>(seed % 5);\n\
    \        if (type == 0) {\n            auto a = tested.insert(x, y);\n       \
    \     auto b = expected.insert({x, y});\n            assert(a.second == b.second);\n\
    \            assert(*a.first == b.first->second);\n        } else if (type ==\
    \ 1) {\n            tested.insert_or_assign(x, y);\n            expected[x] =\
    \ y;\n        } else if (type == 2) {\n            assert(tested.erase(x) == (expected.erase(x)\
    \ == 1));\n        } else if (type == 3) {\n            assert(tested.contains(x)\
    \ == (expected.find(x) != expected.end()));\n            assert(tested.count(x)\
    \ == static_cast<int>(expected.count(x)));\n        } else {\n            tested[x]\
    \ += y;\n            expected[x] += y;\n        }\n        assert(tested.size()\
    \ == static_cast<int>(expected.size()));\n        for (const auto& [key, value]\
    \ : expected) assert(tested.at(key) == value);\n    }\n}\n\nint main() {\n   \
    \ m1une::utilities::FastInput fast_input;\n    m1une::utilities::FastOutput fast_output;\n\
    \n    self_test();\n    int q;\n    fast_input >> q;\n    m1une::ds::HashMap<long\
    \ long, long long> map;\n    while (q--) {\n        int type;\n        long long\
    \ key;\n        fast_input >> type >> key;\n        if (type == 0) {\n       \
    \     long long value;\n            fast_input >> value;\n            map[key]\
    \ = value;\n        } else {\n            fast_output << map[key] << '\\n';\n\
    \        }\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/associative_array\"\n\n\
    #include \"../../../ds/hash_table/hash_map.hpp\"\n\n#include <cassert>\n#include\
    \ \"../../../utilities/fast_io.hpp\"\n#include <string>\n#include <unordered_map>\n\
    \nvoid test_rebuild() {\n    m1une::ds::HashMap<int, int> table;\n    for (int\
    \ i = 0; i < 11; ++i) table.insert(i, i + 100);\n    const auto before = table.bucket_count();\n\
    \    table.insert_or_assign(3, table.at(2));\n    assert(table.at(3) == 102 &&\
    \ table.bucket_count() == before);\n    // Both arguments refer to the old allocation\
    \ when the table grows.\n    auto added = table.insert(table.at(0), table.at(1));\n\
    \    assert(added.second && *added.first == 101 && table.at(100) == 101);\n  \
    \  assert(table.bucket_count() > before);\n\n    // Keep a single live key while\
    \ cycling through many temporary keys.\n    int calls = 0;\n    struct CountingHash\
    \ {\n        int* calls;\n        std::size_t operator()(int key) const {\n  \
    \          ++*calls;\n            return std::hash<int>{}(key);\n        }\n \
    \   };\n    m1une::ds::HashMap<int, int, CountingHash> sparse(4096, CountingHash{&calls});\n\
    \    sparse.insert(0, 0);\n    for (int i = 1; i <= 512; ++i) {\n        sparse.insert(i,\
    \ 0);\n        sparse.erase(i);\n    }\n    assert(calls < 1100 && sparse.size()\
    \ == 1 && sparse.contains(0));\n}\n\nvoid self_test() {\n    test_rebuild();\n\
    \    m1une::ds::HashMap<long long, std::string> mp;\n    assert(mp.empty());\n\
    \    auto inserted = mp.insert(5, std::string(\"five\"));\n    assert(inserted.second);\n\
    \    assert(*inserted.first == \"five\");\n    assert(!mp.insert(5, std::string(\"\
    ignored\")).second);\n    assert(mp.insert({6, \"six\"}).second);\n    assert(mp.at(6)\
    \ == \"six\");\n    assert(mp.at(5) == \"five\");\n\n    mp[7] = \"seven\";\n\
    \    mp.insert_or_assign(5, \"FIVE\");\n    assert(mp.at(5) == \"FIVE\");\n  \
    \  assert(mp.contains(7));\n    assert(mp.erase(7));\n    assert(!mp.contains(7));\n\
    \n    m1une::ds::HashMap<long long, int> large;\n    large.reserve(1000);\n  \
    \  for (int i = 0; i < 1000; i++) large[i * 1000000007LL] = i;\n    for (int i\
    \ = 0; i < 1000; i++) assert(large.at(i * 1000000007LL) == i);\n    for (int i\
    \ = 0; i < 500; i++) assert(large.erase(i * 1000000007LL));\n    for (int i =\
    \ 0; i < 500; i++) assert(!large.contains(i * 1000000007LL));\n    for (int i\
    \ = 500; i < 1000; i++) assert(large.at(i * 1000000007LL) == i);\n    auto copied_large\
    \ = large;\n    auto moved_large = std::move(copied_large);\n    assert(copied_large.empty()\
    \ && copied_large.load_factor() == 0.0);\n    assert(!copied_large.contains(0)\
    \ && !copied_large.erase(0));\n    copied_large.insert(42, 7);\n    assert(copied_large.contains(42));\n\
    \    for (int i = 500; i < 1000; i++) assert(moved_large.at(i * 1000000007LL)\
    \ == i);\n\n    m1une::ds::HashMap<int, int> tested;\n    std::unordered_map<int,\
    \ int> expected;\n    unsigned long long seed = 987654321;\n    for (int q = 0;\
    \ q < 10000; q++) {\n        seed = seed * 6364136223846793005ULL + 1442695040888963407ULL;\n\
    \        int x = static_cast<int>((seed >> 32) % 400) - 200;\n        int y =\
    \ static_cast<int>(seed & 1023);\n        int type = static_cast<int>(seed % 5);\n\
    \        if (type == 0) {\n            auto a = tested.insert(x, y);\n       \
    \     auto b = expected.insert({x, y});\n            assert(a.second == b.second);\n\
    \            assert(*a.first == b.first->second);\n        } else if (type ==\
    \ 1) {\n            tested.insert_or_assign(x, y);\n            expected[x] =\
    \ y;\n        } else if (type == 2) {\n            assert(tested.erase(x) == (expected.erase(x)\
    \ == 1));\n        } else if (type == 3) {\n            assert(tested.contains(x)\
    \ == (expected.find(x) != expected.end()));\n            assert(tested.count(x)\
    \ == static_cast<int>(expected.count(x)));\n        } else {\n            tested[x]\
    \ += y;\n            expected[x] += y;\n        }\n        assert(tested.size()\
    \ == static_cast<int>(expected.size()));\n        for (const auto& [key, value]\
    \ : expected) assert(tested.at(key) == value);\n    }\n}\n\nint main() {\n   \
    \ m1une::utilities::FastInput fast_input;\n    m1une::utilities::FastOutput fast_output;\n\
    \n    self_test();\n    int q;\n    fast_input >> q;\n    m1une::ds::HashMap<long\
    \ long, long long> map;\n    while (q--) {\n        int type;\n        long long\
    \ key;\n        fast_input >> type >> key;\n        if (type == 0) {\n       \
    \     long long value;\n            fast_input >> value;\n            map[key]\
    \ = value;\n        } else {\n            fast_output << map[key] << '\\n';\n\
    \        }\n    }\n}\n"
  dependsOn:
  - ds/hash_table/hash_map.hpp
  - ds/hash_table/hash_common.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/ds/hash_table/hash_map.test.cpp
  requiredBy: []
  timestamp: '2026-12-20 20:22:36+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/ds/hash_table/hash_map.test.cpp
layout: document
redirect_from:
- /verify/verify/ds/hash_table/hash_map.test.cpp
- /verify/verify/ds/hash_table/hash_map.test.cpp.html
title: verify/ds/hash_table/hash_map.test.cpp
---
