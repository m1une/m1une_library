---
title: Optimization All
documentation_of: ../../optimization/all.hpp
---

## Overview

`optimization/all.hpp` includes optimization algorithms whose public interface
is not naturally a graph, data structure, or algebraic object.
The public namespace is `m1une::opt`.

Convex tools such as CHT, Li Chao tree, slope trick, Alien Trick, and Monge
routines live under `convex/`.

## Included Headers

| Header | Contents |
| --- | --- |
| [`optimization/hungarian.hpp`](https://m1une.github.io/m1une_library/optimization/hungarian.hpp) | Hungarian algorithm for minimum-cost and maximum-cost rectangular assignment. |
| [`optimization/integer_lp.hpp`](https://m1une.github.io/m1une_library/optimization/integer_lp.hpp) | Branch-and-bound solver for integer linear programming in standard inequality form. |
| [`optimization/k_project_selection.hpp`](https://m1une.github.io/m1une_library/optimization/k_project_selection.hpp) | Minimum-cut solver for ordered k-valued project selection with unary and supermodular pairwise gains. |
| [`optimization/project_selection.hpp`](https://m1une.github.io/m1une_library/optimization/project_selection.hpp) | Minimum-cut solver for binary project selection with gains, implication penalties, and hard constraints. |
| [`optimization/simplex.hpp`](https://m1une.github.io/m1une_library/optimization/simplex.hpp) | Two-phase simplex algorithm for linear programming in standard inequality form. |
