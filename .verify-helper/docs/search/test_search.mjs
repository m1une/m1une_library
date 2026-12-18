import assert from "node:assert/strict";
import { readFileSync } from "node:fs";
import { prepareIndex, search } from "../static/assets/js/search-engine.js";

const source = new URL("../static/assets/search-index.json", import.meta.url);
const pages = JSON.parse(readFileSync(source, "utf8"));
const index = prepareIndex(pages);
const paths = query => search(index, query).map(hit => hit.entry.path);

for (const [query, expected] of Object.entries({
    "segtree": "ds/segtree/segtree.hpp",
    "LazySegtree": "ds/segtree/lazy_segtree.hpp",
    "lazy_seg": "ds/segtree/lazy_segtree.hpp",
    "lazy seg": "ds/segtree/lazy_segtree.hpp",
    "lazy-segment-tree": "ds/segtree/lazy_segtree.hpp",
    "segTree lazy persistent": "ds/segtree/persistent_lazy_segtree.hpp",
    "persistent range sum": "ds/segtree/persistent_segtree.hpp",
    "BIT": "ds/range_query/fenwick_tree.hpp",
    "unionfind": "ds/dsu/dsu.hpp",
    "HLD": "graph/tree/heavy_light_decomposition.hpp",
    "LCA": "graph/tree/sparse_table_lca.hpp",
    "DynamicModInt": "math/modint.hpp",
    "graph shortest": "graph/shortest_path.hpp",
    "dijsktra": "graph/dijkstra.hpp",
    "fenwik": "ds/range_query/fenwick_tree.hpp",
    "segtreee": "ds/segtree/segtree.hpp",
})) {
    assert.equal(paths(query)[0], expected, query);
}

for (const page of pages) {
    assert.equal(paths(page.path)[0], page.path);
    assert.doesNotMatch(page.path, /(^|\/)(verify|internal|detail)\//);
}
const boundary = search(index, "max_right");
assert(boundary.every(hit => hit.reason.kind === "Method" && hit.reason.text === "max_right"));
assert(paths("tree max_right").includes("ds/segtree/rollback_dynamic_lazy_segtree.hpp"));
assert(paths("lca").includes("graph/tree/heavy_light_decomposition.hpp"));
assert(!paths("sort_unique").includes("ds/wavelet_matrix/wavelet_matrix_2d.hpp"));
assert(!paths("DijkstraHeap").includes("graph/dijkstra.hpp"));
assert(!paths("segtree").includes("monoid/add.hpp"));
assert.deepEqual(paths("  "), []);
assert.deepEqual(paths("segtree unmatchedword"), []);
console.log("Search checks passed for", pages.length, "pages.");
