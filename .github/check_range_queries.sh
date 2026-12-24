#!/usr/bin/env bash
# The verify programs run their deterministic boundary and differential tests
# before reading a judge case. All three wavelet matrices use the same format.
set -euo pipefail
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
compiler=("${CXX:-g++}" -std=gnu++20 -Wall -Wextra -I.)
case "${1:-sanitize}" in
    bytes)
        compiler+=(-O2 -ftrapv)
        for char_flag in -fsigned-char -funsigned-char; do
            for name in utilities/template_fast_io utilities/fast_io string/aoj_alds1_14_b string/string_algorithms \
                        string/longest_common_subsequence string/longest_common_substring string/substring_search; do
                echo "Checking $name ($char_flag)"
                "${compiler[@]}" "$char_flag" "verify/$name.test.cpp" -o "$work/test"
                case "$name" in
                    utilities/template_fast_io|utilities/fast_io) "$work/test" <<< '1 1 2' ;;
                    string/substring_search) "$work/test" <<< 'banana 1 ana' ;;
                    string/longest_common_subsequence) "$work/test" <<< '1 abc bac' ;;
                    *) "$work/test" <<< '1 2' ;;
                esac
            done
        done
        exit 0
        ;;
    sanitize)
        compiler+=(-O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined -fno-sanitize-recover=all)
        check_case() {
            echo "Checking $1"
            "${compiler[@]}" "verify/$1.test.cpp" -o "$work/test"
            "$work/test" <<< "$2"
        }
        check_case algo/offline/parallel_binary_search '3 1 7 1 3 0 3 1'
        check_case monoid/commutative_flags '1 2'
        check_case graph/cow_game '2 1 0 1 0 1 7'
        check_case graph/graph_algorithms '1 2'
        check_case graph/kruskal_reconstruction_tree '2 1 0 1 7'
        check_case algo/sequence/longest_increasing_subsequence '4 1 3 2 4'
        check_case math/fps/product_of_polynomials '2 1 1 1 2 1 0 1'
        check_case math/stirling_number_of_the_first_kind_fixed_k '6 3'
        check_case math/stirling_number_of_the_second_kind_fixed_k '6 3'
        check_case math/exponential_polynomial_sum '2 3 50'
        check_case math/exponential_polynomial_sum_limit '2 3'
        check_case math/bernoulli_utilities '3 1 2 3'
        check_case ds/segtree/segtree '2 1 5 6 1 0 2'
        check_case string/substring_search 'banana 1 ana'
        check_case graph/tree/tree_algorithms '1 2'
        check_case graph/tree/minimum_inversion_order '3 0 0 0 1 2 0 2 1'
        check_case graph/tree/vertex_set_path_composite '2 1 2 1 3 0 0 1 1 0 1 7'
        check_case graph/tree/vertex_add_path_sum '2 1 2 3 0 1 1 0 1'
        check_case ds/range_query/range_add_fenwick_tree '2 2 0 1 2 3 1 1 2'
        check_case math/mod_of_linear '1 6 7 3 2'
        check_case graph/minimum_steiner_tree '2 1 0 1 3 2 0 1'
        check_case graph/doubling '1 0 7'
        check_case graph/functional_graph '1 0'
        check_case string/levenshtein_distance 'kitten sitting'
        check_case string/aoj_alds1_14_b 'abc bc'
        check_case utilities/fast_io '1 1 2'
        check_case string/longest_common_subsequence '1 abc bac'
        check_case string/longest_common_substring 'abc bac'
        check_case graph/dag_algorithms '2 1 0 1'
        check_case ds/range_query/fenwick_tree_2d '1 0 0 0 1'
        check_case string/lyndon_factorization 'banana'
        check_case string/minimum_rotation '1 2'
        check_case string/palindrome_lexicographical_order 'aba'
        check_case string/prefix_substring_lcs '1 abc bca 2 0 2'
        check_case utilities/bitstring '13'
        check_case algo/dp/knapsack '1 7 1 7'
        check_case algo/dp/subset_sum '3 2 3 4 2 5 10'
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
        check_case ds/dynamic_tree/euler_tour_tree '2 2 1 2 0 1 1 1 0 3 2 1 0'
        check_case graph/tree/common_interval_decomposition_tree '4 1 3 0 2'
        check_case graph/tree_decomposition_width_2 'p tw 4 4 1 2 2 3 3 4 4 1'
        check_case geometry/all_furthest_neighbors '1 4 0 0 4 0 4 3 0 3'
        check_case math/factorial_large '2 50000 998244352'
        check_case math/many_factorials '2 9999999 2048'
        check_case ds/segtree/lazy_segtree '2 2 1 3 0 0 2 2 1 1 0 2'
        check_case graph/tree/lazy_path_product '2 2 1 2 0 1 0 0 4 1 0 1'
        check_case ds/range_query/range_linear_add_range_min '3 2 4 2 3 0 1 3 -1 1 1 0 3'
        check_case ds/range_query/lazy_kd_tree '1 2 1 2 5 3 0 0 2 3 2 1 2 0 0 2 3'
        check_case graph/tree/lca '2 1 0 0 1'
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
