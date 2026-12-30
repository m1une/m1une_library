import assert from "node:assert/strict";
import { readFileSync } from "node:fs";
import { prepareIndex, search } from "../static/assets/js/search-engine.js";

const source = new URL("../static/assets/search-index.json", import.meta.url);
const pages = JSON.parse(readFileSync(source, "utf8"));
const index = prepareIndex(pages);
const paths = query => search(index, query).map(hit => hit.entry.path);

for (const [query, expected] of Object.entries({
    "色を除外": "algo/sequence/two_best_by_color.hpp",
    "長方形の周長": "geometry/rectangle_union_area.hpp",
    "異色最短路": "graph/colored_dijkstra.hpp",
    "木上いもす": "graph/tree/path_add.hpp",
    "区間和の個数": "algo/sequence/subarray_sum_count.hpp",
    "重複なし区間": "algo/sequence/distinct_subarray.hpp",
    "絶対偏差和": "ds/bst/ordered_multiset.hpp",
    "辺加算パス和": "graph/tree/path_sum.hpp",
    "パス上の中央値": "graph/tree/path_order_statistics.hpp",
    "動的直径": "graph/tree/active_vertices.hpp",
    "木上の距離和": "graph/tree/active_vertices.hpp",
    "頂点ランキング": "graph/tree/vertex_ranking.hpp",
    "subtree_xor_labels": "graph/tree/vertex_ranking.hpp",
    "永続二分トライ": "ds/binary_trie/persistent_binary_trie.hpp",
    "区間最小XOR": "ds/binary_trie/persistent_binary_trie.hpp",
    "辺削除後の連結性": "graph/removal_connectivity.hpp",
    "辞書順最小最短路": "graph/labeled_bfs.hpp",
    "部分文字列の順位": "string/distinct_substring_index.hpp",
    "区間最長回文": "string/range_longest_palindrome.hpp",
    "最小回文分割": "string/palindrome_partition.hpp",
    "疎なLCS": "string/longest_common_subsequence.hpp",
    "編集距離の復元": "string/levenshtein_distance.hpp",
    "動的アホコラ": "string/aho_corasick_weights.hpp",
    "個数制限付きナップサック復元": "algo/dp/knapsack.hpp",
    "出現位置": "algo/sequence/occurrence_index.hpp",
    "ランレングス圧縮": "algo/sequence/run_length_encoding.hpp",
    "区間平均": "algo/sequence/inversion_count.hpp",
    "多始点ダイクストラ": "graph/dijkstra.hpp",
    "同時合流": "graph/functional_graph.hpp",
    "RangeAddRangeMaxCount": "acted_monoid/range_add_range_max_count.hpp",
    "区間加算区間最大値と個数": "acted_monoid/range_add_range_max_count.hpp",
    "区間chmin区間最小値": "acted_monoid/range_chmin_range_min.hpp",
    "区間chmin区間最大値": "acted_monoid/range_chmin_range_max.hpp",
    "RangeChmaxRangeMin": "acted_monoid/range_chmax_range_min.hpp",
    "RangeChmaxRangeMax": "acted_monoid/range_chmax_range_max.hpp",
    "Ring": "utilities/ring.hpp",
    "円環配列": "utilities/ring.hpp",
    "円環距離": "utilities/ring_index.hpp",
    "最小値の出現回数": "acted_monoid/range_add_range_min_count.hpp",
    "longest_common_subsequence_dp": "string/longest_common_subsequence.hpp",
    "levenshtein_distance_dp": "string/levenshtein_distance.hpp",
    "zero_one_knapsack_with_restore": "algo/dp/knapsack.hpp",
    "zero_one_knapsack_by_value_with_restore": "algo/dp/knapsack.hpp",
    "ナップサックの復元": "algo/dp/knapsack.hpp",
    "stirling_numbers_first_kind_fixed_k": "math/combinatorial_sequences.hpp",
    "stirling_numbers_second_kind_fixed_k": "math/combinatorial_sequences.hpp",
    "product_of_polynomials": "math/fps/product_of_polynomials.hpp",
    "オンライン畳み込み": "math/fps/relaxed_convolution.hpp",
    "relaxed convolution": "math/fps/relaxed_convolution.hpp",
    "片側オンライン畳み込み": "math/fps/semi_relaxed_convolution.hpp",
    "middle_product": "math/fps/middle_product.hpp",
    "等間隔補間": "math/fps/lagrange_interpolation.hpp",
    "二項係数付き畳み込み": "math/fps/exponential_generating_function.hpp",
    "逆二項変換": "math/fps/exponential_generating_function.hpp",
    "有理関数の総和": "math/fps/rational_function.hpp",
    "重み付き冪和": "math/fps/rational_function.hpp",
    "多項式の剰余累乗": "math/fps/polynomial_pow_mod.hpp",
    "下降階乗基底": "math/fps/multipoint_evaluation.hpp",
    "二変数FPS": "math/fps/bivariate_formal_power_series.hpp",
    "集合冪級数の合成": "math/set_power_series.hpp",
    "set_power_series_power_projection": "math/set_power_series.hpp",
    "EGF": "math/fps/exponential_generating_function.hpp",
    "div_series": "math/fps/formal_power_series.hpp",
    "mul_binomial": "math/fps/formal_power_series.hpp",
    "多項式列の積": "math/fps/product_of_polynomials.hpp",
    "exponential_power_sum": "math/exponential_polynomial_sum.hpp",
    "exponential_polynomial_sum_limit": "math/exponential_polynomial_sum.hpp",
    "zero_one_knapsack_max_value_dp": "algo/dp/knapsack.hpp",
    "rerooting_dp_table": "graph/tree/rerooting_dp.hpp",
    "minimum_steiner_tree_dp": "graph/minimum_steiner_tree.hpp",
    "逐次最小全域森": "graph/incremental_minimum_spanning_forest.hpp",
    "BEST theorem": "graph/counting_eulerian_circuits.hpp",
    "floor_divmod": "math/integer_division.hpp",
    "整数除算": "math/integer_division.hpp",
    "taylor_shift": "math/fps/formal_power_series.hpp",
    "shift_sampling_points": "math/fps/shift_sampling_points.hpp",
    "標本点の移動": "math/fps/shift_sampling_points.hpp",
    "linear_recurrence_terms": "math/fps/linear_recurrence.hpp",
    "線形漸化式の連続項": "math/fps/linear_recurrence.hpp",
    "subset_sum_counts": "math/combinatorial_sequences.hpp",
    "部分和の個数": "math/combinatorial_sequences.hpp",
    "stirling_numbers_first_kind": "math/combinatorial_sequences.hpp",
    "第1種スターリング数": "math/combinatorial_sequences.hpp",
    "OfflineDynamicComponentSum": "ds/dynamic_connectivity/offline_dynamic_component_sum.hpp",
    "連結成分和": "ds/dynamic_connectivity/offline_dynamic_component_sum.hpp",
    "expander": "guide.html#submission-tools",
    "圧縮": "guide.html#submission-tools",
    "pch": "guide.html#contest-template",
    "template": "guide.html#contest-template",
    "Graph Algorithms": "graph/all.hpp",
    "二分探索": "algo/search/bisect.hpp",
    "二分法": "algo/search/bisect.hpp",
    "黄金分割探索": "algo/search/golden_section_search.hpp",
    "subset_sum_with_restore": "algo/dp/subset_sum.hpp",
    "単調スタック": "algo/sequence/monotone_stack.hpp",
    "previous_greater": "algo/sequence/monotone_stack.hpp",
    "色付き区間": "algo/sequence/interval_distinct_counts.hpp",
    "大小制約": "graph/order_constraints.hpp",
    "longest_common_subsequence_prefix_lengths": "string/longest_common_subsequence.hpp",
    "weighted_lis": "algo/sequence/lis.hpp",
    "lis_info": "algo/sequence/lis.hpp",
    "クラスカル再構成木": "graph/kruskal_reconstruction_tree.hpp",
    "connection_weight": "graph/kruskal_reconstruction_tree.hpp",
    "max_prefix": "graph/tree/path_product.hpp",
    "SubstringSearch": "string/substring_search.hpp",
    "kth_occurrence": "string/substring_search.hpp",
    "range_sum_mod_of_linear": "math/mod_of_linear.hpp",
    "sum_k_largest_mod_of_linear": "math/mod_of_linear.hpp",
    "prefix sum of polynomial": "math/bernoulli.hpp",
    "SubsetSum": "algo/dp/subset_sum.hpp",
    "部分和の復元": "algo/dp/subset_sum.hpp",
    "半分全列挙": "algo/sequence/subset_sum.hpp",
    "部分和": "algo/sequence/subset_sum.hpp",
    "母関数": "math/fps/all.hpp",
    "スターリング数": "math/combinatorial_sequences.hpp",
    "ベル数": "math/combinatorial_sequences.hpp",
    "分割数": "math/combinatorial_sequences.hpp",
    "カタラン数": "math/combinatorial_sequences.hpp",
    "完全順列": "math/combinatorial_sequences.hpp",
    "区間加算区間和": "acted_monoid/range_add_range_sum.hpp",
    "等差数列": "acted_monoid/range_linear_add_range_sum.hpp",
    "等差数列加算": "acted_monoid/range_linear_add_range_sum.hpp",
    "等差数列代入": "acted_monoid/range_linear_update_range_sum.hpp",
    "等差数列代入区間最小値": "acted_monoid/range_linear_update_range_min_max.hpp",
    "等差数列加算区間最小値": "ds/range_query/range_linear_add_range_min.hpp",
    "RangeLinearAddRangeSum": "acted_monoid/range_linear_add_range_sum.hpp",
    "segtree": "ds/segtree/segtree.hpp",
    "LazySegtree": "ds/segtree/lazy_segtree.hpp",
    "lazy_seg": "ds/segtree/lazy_segtree.hpp",
    "lazy seg": "ds/segtree/lazy_segtree.hpp",
    "lazy-segment-tree": "ds/segtree/lazy_segtree.hpp",
    "segTree lazy persistent": "ds/segtree/persistent_lazy_segtree.hpp",
    "persistent range sum": "ds/segtree/persistent_segtree.hpp",
    "動的二部グラフ判定": "ds/dynamic_connectivity/offline_dynamic_bipartiteness.hpp",
    "区間mex": "ds/range_query/static_range_mex.hpp",
    "永続度数セグ木": "ds/segtree/persistent_frequency_segtree.hpp",
    "時間軸セグ木": "ds/segtree/segment_tree_over_time.hpp",
    "ETT": "ds/dynamic_tree/euler_tour_tree.hpp",
    "オイラーツアー木": "ds/dynamic_tree/euler_tour_tree.hpp",
    "パスの共通部分": "graph/tree/lca.hpp",
    "巨大階乗": "math/factorial_large.hpp",
    "最小共通区間": "graph/tree/common_interval_decomposition_tree.hpp",
    "木幅2": "graph/tree_decomposition_width_2.hpp",
    "各頂点の最遠点": "geometry/all_furthest_neighbors.hpp",
    "共通区間分解木": "graph/tree/common_interval_decomposition_tree.hpp",
    "遅延パス積": "graph/tree/lazy_path_product.hpp",
    "一次式加算区間最小値": "ds/range_query/range_linear_add_range_min.hpp",
    "遅延KD木": "ds/range_query/lazy_kd_tree.hpp",
    "根変更LCA": "graph/tree/lca.hpp",
    "線形LCA": "graph/tree/lca.hpp",
    "SA-IS": "string/suffix_array.hpp",
    "線形RMQ": "ds/range_query/linear_rmq.hpp",
    "BIT": "ds/range_query/fenwick_tree.hpp",
    "unionfind": "ds/dsu/dsu.hpp",
    "HLD": "graph/tree/heavy_light_decomposition.hpp",
    "LCA": "graph/tree/lca.hpp",
    "min_of_mod_of_linear": "math/mod_of_linear.hpp",
    "ModOfLinear": "math/mod_of_linear.hpp",
    "kth_index_mod_of_linear": "math/mod_of_linear.hpp",
    "inversion_count_mod_of_linear": "math/mod_of_linear.hpp",
    "prefix_minima_mod_of_linear": "math/mod_of_linear.hpp",
    "剰余の累積最小値": "math/mod_of_linear.hpp",
    "kth_smallest_mod_of_linear": "math/mod_of_linear.hpp",
    "双方向モノイド": "monoid/bidirectional.hpp",
    "パス積": "graph/tree/path_product.hpp",
    "頂点加算経路和": "graph/tree/path_sum.hpp",
    "重み付き転倒数": "graph/tree/minimum_inversion_order.hpp",
    "区間加算区間和BIT": "ds/range_query/range_add_fenwick_tree.hpp",
    "DynamicModInt": "math/modint.hpp",
    "graph shortest": "graph/shortest_path.hpp",
    "dijsktra": "graph/dijkstra.hpp",
    "fenwik": "ds/range_query/fenwick_tree.hpp",
    "segtreee": "ds/segtree/segtree.hpp",
    "NTT": "math/fps/convolution.hpp",
    "ＦＦＴ": "math/fps/floating_point_convolution.hpp",
    "nCr": "math/combinatorics.hpp",
    "kth root": "math/integer_arithmetic.hpp",
    "modular kth root": "math/modular_kth_root.hpp",
    "longest common prefix": "string/longest_common_extension.hpp",
    "f.inv": "math/fps/formal_power_series.hpp",
    "FPS": "math/fps/formal_power_series.hpp",
    "遅延セグ木": "ds/segtree/lazy_segtree.hpp",
    "遅延ｾｸﾞ木": "ds/segtree/lazy_segtree.hpp",
    "形式的冪級数": "math/fps/formal_power_series.hpp",
    "全方位木ＤＰ": "graph/tree/rerooting_dp.hpp",
    "重み付きUnionFind": "ds/dsu/potentialized_dsu.hpp",
    "重み付き union find": "ds/dsu/potentialized_dsu.hpp",
    "中国剰余定理": "math/number_theory.hpp",
    "ベルマンフォード": "graph/bellman_ford.hpp",
    "最短経路": "graph/shortest_path.hpp",
    "最短経路ガイド": "graph/shortest_path.hpp#choosing-a-shortest-path-algorithm",
    "fps guide": "math/fps/all.hpp#choosing-an-fps-operation",
    "数学ガイド": "math/all.hpp#choosing-a-math-header",
    "モノイドガイド": "monoid/concept.hpp#choosing-a-monoid",
    "acted monoid guide": "acted_monoid/concept.hpp#choosing-an-acted-monoid",
    "線形漸化式ガイド": "math/fps/linear_recurrence.hpp#choosing-a-recurrence-algorithm",
    "組合せ数列ガイド": "math/combinatorial_sequences.hpp#choosing-a-counting-sequence",
    "number theory guide": "math/number_theory.hpp#choosing-a-number-theory-function",
    "power projection": "math/fps/power_projection.hpp",
    "パワープロジェクション": "math/fps/power_projection.hpp",
    "ガイド 畳み込み": "math/fps/all.hpp#choosing-a-convolution",
    "tree guide": "graph/tree/all.hpp#choosing-a-tree-algorithm",
    "dp optimization": "algo/dp/all.hpp#choosing-a-dp-optimization",
})) {
    assert.equal(paths(query)[0], expected, query);
}

const guides = search(index, "guide");
assert.equal(guides.length, 20);
assert(guides.every(hit => hit.guide && /\.hpp#|^guide\.html#/.test(hit.entry.path)));
assert.equal(new Set(paths("guide")).size, guides.length);
assert.deepEqual(paths("ガイド"), paths("guide"));
assert.deepEqual(paths("ガイド一覧"), paths("guide"));
assert(paths("matching").includes("graph/all.hpp#choosing-a-matching-algorithm"));
assert(paths("longest common prefix").includes("string/suffix_array.hpp"));
assert(!paths("nCr").includes("algo/sequence/lis.hpp"));
assert.deepEqual(paths("unmatchedword guide"), []);
for (const { entry } of guides) {
    for (const alias of entry.aliases) {
        assert.equal(paths(alias + " guide")[0], entry.path, alias);
    }
}

for (const page of pages) {
    if (!page.path.endsWith(".hpp")) continue;
    assert.equal(paths(page.path)[0], page.path);
    assert.doesNotMatch(page.path, /(^|\/)(verify|internal|detail)\//);
    for (const alias of page.aliases || []) {
        assert(paths(alias).includes(page.path), alias);
    }
}
assert(paths("部分和").includes("algo/dp/knapsack.hpp"));
assert(paths("部分和").includes("algo/dp/subset_sum.hpp"));
assert(paths("等差数列").includes("acted_monoid/range_linear_update_range_sum.hpp"));
assert(search(index, "expander")[0].guide);
const boundary = search(index, "max_right");
assert(boundary.every(hit => hit.reason.kind === "Method" && hit.reason.text === "max_right"));
assert(paths("パス上の二分探索").includes("graph/tree/lazy_path_product.hpp"));
assert(paths("tree max_right").includes("ds/segtree/rollback_dynamic_lazy_segtree.hpp"));
assert(paths("lca").includes("graph/tree/heavy_light_decomposition.hpp"));
assert(!paths("sort_unique").includes("ds/wavelet_matrix/wavelet_matrix_2d.hpp"));
assert(!paths("DijkstraHeap").includes("graph/dijkstra.hpp"));
assert(!paths("segtree").includes("monoid/add.hpp"));
assert.deepEqual(paths("  "), []);
assert.deepEqual(paths("segtree unmatchedword"), []);
console.log("Search checks passed for", pages.filter(p => p.path.endsWith(".hpp")).length, "pages and", guides.length, "guides.");
