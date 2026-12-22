#!/usr/bin/env bash
# The verify programs run their deterministic boundary and differential tests
# before reading a judge case. All three wavelet matrices use the same format.
set -euo pipefail
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
compiler=("${CXX:-g++}" -std=gnu++20 -Wall -Wextra -I.)
case "${1:-sanitize}" in
    sanitize)
        compiler+=(-O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined -fno-sanitize-recover=all)
        check_case() {
            echo "Checking $1"
            "${compiler[@]}" "verify/$1.test.cpp" -o "$work/test"
            "$work/test" <<< "$2"
        }
        check_case algo/dp/knapsack '1 7 1 7'
        check_case algo/dp/zero_one_knapsack '1 1 7 1'
        check_case algo/dp/bounded_knapsack '1 1 7 1 1'
        check_case utilities/dynamic_bitset '1 7 1 7'
        check_case utilities/compressor '1 1 7 0 1 7'
        check_case utilities/shifted_array '1 9'
        check_case utilities/random_generators '1 2'
        check_case ds/rollback_counterparts '1 2'
        check_case ds/heap/double_ended_priority_queue '1 1 7 1'
        check_case math/matrix/bit_matrix_product '1 1 1 1 1'
        check_case ds/range_query/sqrt_decomposition '1 0 1 0'
        for name in cumulative_sum sparse_table linear_rmq fenwick_tree disjoint_sparse_table static_range_mex; do
            check_case "ds/range_query/$name" '1 0 0'
        done
        check_case ds/segtree/persistent_frequency_segtree '1 0 0'
        check_case ds/segtree/segment_tree_over_time '1 0 0'
        check_case ds/dynamic_connectivity/offline_dynamic_bipartiteness '1 0'
        check_case ds/dynamic_connectivity/dynamic_graph_vertex_add_component_sum '1 0 0'
        check_case graph/tree/linear_lca '1 0'
        check_case string/suffix_array 'banana'
        check_case string/longest_common_extension 'banana ananas'
        ;;
    simd)
        if ! grep -qw avx2 /proc/cpuinfo || ! grep -qw bmi2 /proc/cpuinfo; then
            echo "Skipping SIMD comparison (requires AVX2 and BMI2)"
            exit 0
        fi
        compiler+=(-O2)
        ;;
    *) exit 2 ;;
esac
python3 - > "$work/input" <<'PY'
import random
rng = random.Random(42)
n = 1025
print(n, 5000)
print(*(rng.randrange(1000000001) for _ in range(n)))
for _ in range(5000):
    l = rng.randrange(n)
    r = rng.randrange(l + 1, n + 1)
    print(l, r, rng.randrange(r - l))
PY
for name in wavelet_matrix wavelet_matrix_sum wavelet_matrix_2d; do
    source="verify/ds/wavelet_matrix/$name.test.cpp"
    "${compiler[@]}" "$source" -o "$work/test"
    "$work/test" < "$work/input" > "$work/scalar"
    if [[ ${1:-sanitize} == simd ]]; then
        "${compiler[@]}" -mavx2 -mbmi2 "$source" -o "$work/test"
        "$work/test" < "$work/input" > "$work/simd"
        cmp "$work/scalar" "$work/simd"
    fi
done
