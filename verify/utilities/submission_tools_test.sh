#!/usr/bin/env bash
# Keep the compressor regressions together and check template include order separately.
set -euo pipefail

root=$(cd "$(dirname "$0")/../.." && pwd)
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT

# Model the optional local dependency without installing it on the runner.
mkdir -p "$work/cpp-dump"
echo '#define cpp_dump(x) static_assert(x)' > "$work/cpp-dump/cpp-dump.hpp"
printf '#include "pch.hpp"\nint main() { dump(true); }\n' | \
    "${CXX:-g++}" -std=gnu++20 -DLOCAL -I"$work" -I"$root" -fsyntax-only -x c++ -

# A short name seen only in a preprocessor directive must not be generated.
python3 - "$root" <<'PYTHON'
import sys
sys.path.insert(0, sys.argv[1])
from compressor import minify

_, names = minify("#define a(x, y) x+y\nint long_identifier(int argument) {return argument;}")
assert names and "a" not in names.values()
PYTHON

# Compare the selected branches without building more executables.
cat > "$work/shared.hpp" <<'CPP'
#pragma once
constexpr int shared = 42;
CPP
echo 'constexpr int extra_value = 3;' > "$work/extra.hpp"
mkdir "$work/standalone"
# Text resembling directives inside comments and literals must remain inert.
cat > "$work/literals.cpp" <<'CPP'
/*
#include "shared.hpp"
#ifdef LOCAL
*/
/* helper */ #include "shared.hpp"
/* another
   helper */ # /* separator */ include /* path */ "extra.hpp"
/* local */ #ifdef LOCAL /*
#endif
*/
#include "debug_only.hpp"
#endif
#if defined(\
LOCAL)
#include "debug_only.hpp"
#endif
constexpr char text[] = R"tag(
#pragma once
#ifdef LOCAL
#include "missing.hpp"
#endif
)tag";
static_assert(shared == 42 && extra_value == 3);
static_assert(sizeof(text) == sizeof("\n#pragma once\n#ifdef LOCAL\n#include \"missing.hpp\"\n#endif\n"));
int main() {}
CPP
for mode in plain compressed; do
    options=("$work/literals.cpp")
    if [ "$mode" = compressed ]; then options+=(--compress); fi
    python3 "$root/expander.py" "${options[@]}" \
        > "$work/standalone/literals-$mode.cpp" 2> "$work/literals-$mode.log"
    if grep -q 'include not found' "$work/literals-$mode.log"; then
        cat "$work/literals-$mode.log" >&2
        exit 1
    fi
    "${CXX:-g++}" -std=gnu++20 -fsyntax-only "$work/standalone/literals-$mode.cpp"
done

cat > "$work/flags.cpp" <<'CPP'
#ifndef FALLBACK
#define FALLBACK 2
#endif
#ifdef MY_DEBUG
#include "debug_only.hpp"
#elif defined(ONLINE_JUDGE)
#include "shared.hpp"
constexpr int mode = 1;
#else
#include "shared.hpp"
constexpr int mode = FALLBACK;
#endif
#include "shared.hpp"
#if defined(MY_DEBUG) || defined(LOCAL)
constexpr int extra = 3;
#endif
CPP
python3 "$root/expander.py" --local-macro MY_DEBUG "$work/flags.cpp" \
    > "$work/flags-expanded.cpp" 2> "$work/flags.log"
if grep -q 'warning' "$work/flags.log"; then
    cat "$work/flags.log" >&2
    exit 1
fi
if grep -q 'debug_only.hpp' "$work/flags-expanded.cpp"; then
    echo "The local-only include survived expansion" >&2
    exit 1
fi
for flag in -UONLINE_JUDGE -DONLINE_JUDGE -DLOCAL; do
    "${CXX:-g++}" -E -P "$flag" "$work/flags.cpp" | awk 'NF' > "$work/expected"
    "${CXX:-g++}" -E -P "$flag" -DMY_DEBUG "$work/flags-expanded.cpp" | awk 'NF' > "$work/actual"
    diff -u "$work/expected" "$work/actual"
done

cat > "$work/nested.hpp" <<'CPP'
#include <vector>
#include "missing.hpp"
CPP
echo '#include "nested.hpp"' > "$work/missing.cpp"
python3 "$root/expander.py" "$work/missing.cpp" > "$work/missing-expanded.cpp" 2> "$work/missing.log"
grep -Fq 'nested.hpp:2: warning: include not found: "missing.hpp"' "$work/missing.log"
grep -Fxq '#include "missing.hpp"' "$work/missing-expanded.cpp"
if grep -q 'warning' "$work/missing-expanded.cpp"; then
    exit 1
fi

cat > "$work/main.cpp" <<'CPP'
// 日本語も UTF-8 のバイト数で数える。
#ifdef LOCAL
#error This branch must be removed.
#elif !defined(LOCAL)
#include "ds/segtree/segtree.hpp"
#endif

// Exercise the reverse of the template-first include order below.
#include "utilities/dynamic_bitset.hpp"
#include "pch.hpp"
#include "ds/segtree/lazy_segtree.hpp"
#include "monoid/add.hpp"
#include "acted_monoid/range_add_range_sum.hpp"
#include <vector>
#include <type_traits>
#include <concepts>
#include <set>
#include <utility>
#include <functional>

using namespace std;
static_assert(greater<int>()(2, 1));
static_assert(std::greater<int>()(2, 1));

struct Number {};
namespace std {
template <floating_point Real>
struct common_type<Number, Real> { using type = Real; };
}

struct Holder {
    using Container = std::set<int>;
    using const_iterator = Container::const_iterator;
    int value;
    bool greater(int n) const { return value > n; }
    void swap(Holder& other) {
        using std::swap;
        swap(value, other.value);
    }
    template <class Result>
    Result integer() const { return Result(value); }
};

template <class Integer>
Integer twice(Integer n) {
    auto add = [](Integer a) -> Integer { return a + a; };
    return add(n);
}

template <class Container>
typename Container::size_type element_count(const Container& values) {
    return values.size();
}

int main() {
    const std::vector<long long> values{2, 4, 6};
    m1une::utilities::DynamicBitset bits(65, true);
    if (!bits.all_set() || !(bits.all)()) return 4;
    if (!std::is_sorted(all(values))) return 5;
    if (to_bitstring(5, 4) != "0101") return 6;
    if (popcnt(values.size()) != 2 || lowbit(values.size()) != 0) return 7;
    int visited = 0;
    FOR_subset(mask, (1ULL << 40) | 1) {
        if (topbit(mask) == 40) ++visited;
    }
    if (visited != 2 || infty<long> <= 0) return 8;
    // The local alias must not change the name of std::vector's member.
    using size_type = int;
    const size_type n = element_count(values);
    using Sum = m1une::monoid::Add<long long>;
    m1une::ds::Segtree<Sum> seg(values);
    seg.set(1, 10);
    if (seg.prod(0, 2) != 12) return 1;

    using RangeSum = m1une::acted_monoid::RangeAddRangeSum<long long>;
    m1une::ds::LazySegtree<RangeSum> lazy(values);
    lazy.apply(0, 2, 3);
    if (lazy.prod(0, n).sum != 18) return 2;
    Holder first{1}, second{2};
    first.swap(second);
    static_assert(std::is_same_v<std::common_type_t<Number, double>, double>);
    if (twice(first.integer<int>()) != 4) return 3;
}
CPP

python3 "$root/expander.py" "$work/main.cpp" > "$work/combined.cpp" 2> "$work/expand.log"
python3 "$root/compressor.py" "$work/combined.cpp" -o "$work/reference.cpp"
python3 "$root/expander.py" --compress "$work/main.cpp" > "$work/submission.cpp" 2> "$work/compress.log"
cmp "$work/reference.cpp" "$work/submission.cpp"
python3 "$root/compressor.py" --no-rename "$work/combined.cpp" -o "$work/kept.cpp"
python3 "$root/expander.py" --compress --no-rename "$work/main.cpp" > "$work/plain.cpp"
cmp "$work/kept.cpp" "$work/plain.cpp"
printf 'Expanded %d bytes\n' "$(wc -c < "$work/combined.cpp")" > "$work/sizes"
diff -u "$work/sizes" "$work/expand.log"
printf 'Compressed %d bytes\n' "$(wc -c < "$work/submission.cpp")" >> "$work/sizes"
diff -u "$work/sizes" "$work/compress.log"
"${CXX:-g++}" -std=c++20 -DLOCAL "$work/submission.cpp" -o "$work/submission"
"$work/submission"

# A template-first submission used to break DynamicBitset::all and geometry.
cat > "$work/template.cpp" <<'CPP'
#include "pch.hpp"
#include "graph/all.hpp"
#include "geometry/all.hpp"
#include "algo/all.hpp"
int main() {
    std::vector<int> a{3, 1};
    std::sort(all(a));
    return !m1une::utilities::DynamicBitset(65, true).all_set() || a.front() != 1;
}
CPP
python3 "$root/expander.py" "$work/template.cpp" > "$work/menu.cpp"
"${CXX:-g++}" -std=gnu++20 "$work/menu.cpp" -o "$work/menu"
"$work/menu"
