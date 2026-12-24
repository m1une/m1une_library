---
title: DP Algorithms All
documentation_of: ../../../algo/dp/all.hpp
---

## Overview

`algo/dp/all.hpp` includes domain-neutral dynamic-programming helpers. The
public namespace is `m1une::algo`.

Convex DP optimizations live under `convex/`.

## Choosing a DP Optimization

First check whether every candidate on the right-hand side is already
known. A completed previous layer permits a different evaluation order
from a recurrence that reads its own earlier states.

Let $N$ count states, $H$ targets, $W$ sources and $U$ integer coordinates
in a line-query domain. Assume constant-time cost evaluation. Include the
linked `convex/` headers separately.

### Affine transitions

For $d_j=\min_{i<j}(a_i x_j+b_i)$, query before inserting line $j$.
The intercept may depend on $d_i$ as soon as that value is final.
Both line containers use signed integral inputs.

| Condition | Use | Time |
| --- | --- | --- |
| Slopes arrive in nondecreasing order, queries in any order | [`MinConvexHullTrick`](https://m1une.github.io/m1une_library/convex/convex_hull_trick.hpp) | Amortized $O(1)$ insertion, $O(\log N)$ query |
| Arbitrary slopes on a bounded integer domain | [`MinLiChaoTree`](https://m1une.github.io/m1une_library/convex/li_chao_tree.hpp) | $O(\log U)$ per insertion or query |
| Each line is valid only for $l\le x<r$ | [`MinLiChaoTree::add_segment`](https://m1une.github.io/m1une_library/convex/li_chao_tree.hpp) | $O(\log^2 U)$ insertion, $O(\log U)$ query |

For example, expanding $d_i+(x_j-x_i)^2$ gives slope $-2x_i$ and
intercept $d_i+x_i^2$, with $x_j^2$ added after the query. If $x_i$ is
increasing, insert slope $2x_i$ and query at $-x_j$ to satisfy the
nondecreasing-slope requirement.

### Structured costs

| Recurrence | Required structure | Use | Time |
| --- | --- | --- | --- |
| $g_j=\min_i(f_i+C(i,j))$ | Previous layer fixed, leftmost minimizing indices nondecreasing | [`monotone_transition`](https://m1une.github.io/m1une_library/convex/monge_transition.hpp) | $O(H+W\log H)$ |
| Same layer transition | Previous layer fixed, Monge cost matrix | [`monge_transition`](https://m1une.github.io/m1une_library/convex/monge_transition.hpp) | $O(H+W)$ |
| $d_j=\min_{i\le j-D}(d_i+C(i,j))$ | Forward Monge recurrence from $d_0=0$, minimum step $D\ge 1$ | [`monge_shortest_path`](https://m1une.github.io/m1une_library/convex/monge_shortest_path.hpp) | $O(N)$ |
| $d_{l,r}=w(l,r)+\min_{l<k<r}(d_{l,k}+d_{k,r})$ | Leftmost splits satisfy Knuth monotonicity | [`knuth_optimization`](https://m1une.github.io/m1une_library/algo/dp/knuth_optimization.hpp) | $O(N^2)$ |
| $c_k=\min_{i+j=k}(a_i+b_j)$ | Second sequence is discrete convex | [`min_plus_convolution_convex`](https://m1une.github.io/m1une_library/convex/min_plus_convolution.hpp) | Linear in the two input lengths |

For Knuth optimization, verify
$\operatorname{opt}(l,r-1)\le\operatorname{opt}(l,r)\le\operatorname{opt}(l+1,r)$.
For Monge inequalities, tie rules, anti-Monge costs and invalid transitions,
see the [Monge guide](https://m1une.github.io/m1une_library/convex/monge/all.hpp).

## Included Headers

| Header | Contents |
| --- | --- |
| [`algo/dp/knapsack.hpp`](https://m1une.github.io/m1une_library/algo/dp/knapsack.hpp) | Bitset subset sum, knapsack DP tables, bounded item counts and 0/1 reconstruction by weight or value. |
| [`algo/dp/knuth_optimization.hpp`](https://m1une.github.io/m1une_library/algo/dp/knuth_optimization.hpp) | Interval DP with monotone optimal splits, including optimal BST / adjacent merging. |
| [`algo/dp/subset_sum.hpp`](https://m1une.github.io/m1une_library/algo/dp/subset_sum.hpp) | Prefix reachability and recovery for all sums or a bounded target. |
