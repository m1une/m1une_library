---
title: Geometry Bundle
documentation_of: ../../geometry/all.hpp
---

## Overview

`geometry/all.hpp` includes the complete 2D geometry module.

## Choosing a Geometry Algorithm

### Coordinate type

* For integer input, keep integer coordinates for orientation and squared
  distance comparisons. [`Point`](https://m1une.github.io/m1une_library/geometry/point.hpp) widens these
  computations to signed 128-bit arithmetic. Check that intermediate products
  and sums fit, especially across the full range of `long long`.
* For exact fractional coordinates, use [`Rational`](https://m1une.github.io/m1une_library/math/rational.hpp)
  where the API accepts exact coordinates. A function returning `long double`
  still gives an approximation.
* For measured coordinates or constructions involving angles, use floating
  point and choose the tolerance for the input scale. Near a boundary,
  check whether the operation returns a classification or a Boolean.

### Input shape and query count

Let $N$ count input points, boundary vertices or circles. The bounds count
scalar operations.

| Input and goal | Use | Time |
| --- | --- | --- |
| Unordered points, outer boundary | [`convex_hull`](https://m1une.github.io/m1une_library/geometry/convex_hull.hpp) | $O(N\log N)$. Set `include_collinear` to keep points along boundary edges. |
| Ordered simple polygon, possibly concave, classify a point | [`point_in_polygon`](https://m1une.github.io/m1une_library/geometry/polygon.hpp) | $O(N)$ per point |
| Ordered convex boundary, many containment queries | [`ConvexPolygon`](https://m1une.github.io/m1une_library/geometry/convex_polygon.hpp) | $O(N)$ build, $O(\log N)$ per `contains` |
| Closest or farthest pair in a point set | [`closest_pair`](https://m1une.github.io/m1une_library/geometry/closest_pair.hpp) or [`farthest_pair`](https://m1une.github.io/m1une_library/geometry/farthest_pair.hpp) | $O(N\log N)$ |
| A farthest vertex for every vertex of a strictly convex polygon | [`all_furthest_neighbors`](https://m1une.github.io/m1une_library/geometry/all_furthest_neighbors.hpp) | $O(N)$ |
| Squared diameter of an ordered convex polygon | [`convex_diameter2`](https://m1une.github.io/m1une_library/geometry/convex_polygon.hpp) | $O(N)$ |
| Minimum spanning tree under Manhattan or Euclidean distance | [`manhattan_mst`](https://m1une.github.io/m1une_library/geometry/manhattan_mst.hpp) or [`euclidean_mst`](https://m1une.github.io/m1une_library/geometry/euclidean_mst.hpp) | $O(N\log N)$. Both require exact coordinates. |
| Union area, perimeter and maximum overlap of axis-aligned rectangles | [`rectangle_union_stats`](https://m1une.github.io/m1une_library/geometry/rectangle_union_area.hpp#perimeter-and-maximum-overlap) | $O(N\log N)$ |
| Area covered by at least one disk or by exactly $k$ disks for every $k$ | [`circle_union_area`](https://m1une.github.io/m1une_library/geometry/circle_union_area.hpp) or [`circle_coverage_areas`](https://m1une.github.io/m1une_library/geometry/circle_coverage_areas.hpp) | $O(N^2\log N)$ |

Taking the convex hull of a concave polygon fills its indentations and
changes containment answers. For the original polygon, `point_in_polygon`
classifies against the enclosed region. The Boolean `contains` overload for
`Polygon` respects its `filled` flag.

## Included Headers

| Header | Contents |
| --- | --- |
| [`geometry/all_furthest_neighbors.hpp`](https://m1une.github.io/m1une_library/geometry/all_furthest_neighbors.hpp) | Farthest neighbor indices for all vertices of a strictly convex polygon in linear time. |
| [`geometry/angle_sort.hpp`](https://m1une.github.io/m1une_library/geometry/angle_sort.hpp) | Atan-free counterclockwise angle sorting around an arbitrary origin. |
| [`geometry/circle_coverage_areas.hpp`](https://m1une.github.io/m1une_library/geometry/circle_coverage_areas.hpp) | Areas covered by exactly $k$ enclosed circles for every $k$ in $O(N^2\log N)$. |
| [`geometry/circle_union_area.hpp`](https://m1une.github.io/m1une_library/geometry/circle_union_area.hpp) | Union area of enclosed circles in $O(N^2\log N)$. |
| [`geometry/point.hpp`](https://m1une.github.io/m1une_library/geometry/point.hpp) | Points with optional metadata, coordinate-only conversion, vectors, dot/cross products, exact orientation, distance, centroid, and rotation. |
| [`geometry/closest_pair.hpp`](https://m1une.github.io/m1une_library/geometry/closest_pair.hpp) | Euclidean closest pair with original indices in $O(N\log N)$. |
| [`geometry/convex_decomposition.hpp`](https://m1une.github.io/m1une_library/geometry/convex_decomposition.hpp) | Hertel--Mehlhorn approximate and Keil--Snoeyink minimum convex decompositions of a simple polygon. |
| [`geometry/convex_hull.hpp`](https://m1une.github.io/m1une_library/geometry/convex_hull.hpp) | Monotone-chain convex hull with optional boundary-collinear points. |
| [`geometry/convex_layers.hpp`](https://m1une.github.io/m1une_library/geometry/convex_layers.hpp) | Onion decomposition into successive convex-hull boundaries in $O(N\log^2 N)$. |
| [`geometry/convex_polygon.hpp`](https://m1une.github.io/m1une_library/geometry/convex_polygon.hpp) | Normalized convex-polygon queries, centroid, cuts, diameter, intersections, distance, and triangulation. |
| [`geometry/count_points_in_triangle.hpp`](https://m1une.github.io/m1une_library/geometry/count_points_in_triangle.hpp) | Preprocessed strict point counts for indexed triangle queries in $O(1)$ per query. |
| [`geometry/delaunay_triangulation.hpp`](https://m1une.github.io/m1une_library/geometry/delaunay_triangulation.hpp) | Exact Delaunay edges and counterclockwise triangular faces for integral points in $O(N\log N)$. |
| [`geometry/euclidean_mst.hpp`](https://m1une.github.io/m1une_library/geometry/euclidean_mst.hpp) | Euclidean minimum spanning tree for integral points in $O(N\log N)$. |
| [`geometry/farthest_pair.hpp`](https://m1une.github.io/m1une_library/geometry/farthest_pair.hpp) | Euclidean farthest pair with original indices in $O(N\log N)$. |
| [`geometry/half_plane_intersection.hpp`](https://m1une.github.io/m1une_library/geometry/half_plane_intersection.hpp) | Bounded intersection polygon of directed closed half-planes in $O(N\log N)$. |
| [`geometry/lattice_point_count.hpp`](https://m1une.github.io/m1une_library/geometry/lattice_point_count.hpp) | Exact lattice-point counting in a bounded intersection of integer linear inequalities. |
| [`geometry/manhattan_mst.hpp`](https://m1une.github.io/m1une_library/geometry/manhattan_mst.hpp) | Manhattan minimum spanning tree for integral points in $O(N\log N)$. |
| [`geometry/manhattan_segment_intersections.hpp`](https://m1une.github.io/m1une_library/geometry/manhattan_segment_intersections.hpp) | Counts or enumerates intersections of axis-aligned integral segments. |
| [`geometry/minimum_enclosing_circle.hpp`](https://m1une.github.io/m1une_library/geometry/minimum_enclosing_circle.hpp) | Randomized linear-time minimum enclosing circle with support indices. |
| [`geometry/minkowski_sum.hpp`](https://m1une.github.io/m1une_library/geometry/minkowski_sum.hpp) | Linear-time Minkowski sum of two ordered convex polygons. |
| [`geometry/linear.hpp`](https://m1une.github.io/m1une_library/geometry/linear.hpp) | Lines, segments, rays, classified linear intersections, projection, reflection, centroids, and distances. |
| [`geometry/perpendicular_bisector.hpp`](https://m1une.github.io/m1une_library/geometry/perpendicular_bisector.hpp) | Floating-point and lattice-point perpendicular bisectors of two distinct points. |
| [`geometry/rectangle_union_area.hpp`](https://m1une.github.io/m1une_library/geometry/rectangle_union_area.hpp) | Union area, perimeter and maximum overlap of axis-aligned rectangles in $O(N\log N)$. |
| [`geometry/steiner_convex_decomposition.hpp`](https://m1une.github.io/m1une_library/geometry/steiner_convex_decomposition.hpp) | Floating-point Steiner convex decomposition with an exact union and a strict 2-approximation piece count. |
| [`geometry/voronoi_diagram.hpp`](https://m1une.github.io/m1une_library/geometry/voronoi_diagram.hpp) | Exact-topology Euclidean Voronoi diagrams with segments, rays, lines, and per-site boundary edges in $O(N\log N)$. |
| [`geometry/polygon.hpp`](https://m1une.github.io/m1une_library/geometry/polygon.hpp) | Filled-or-boundary polygons, path clipping, area, centroids, triangulation, containment, intersections, and distance. |
| [`geometry/circle.hpp`](https://m1une.github.io/m1une_library/geometry/circle.hpp) | Filled-or-boundary circles, relations, intersections, closest points, areas, tangents, and reflection. |

Integral predicates promote to signed 128-bit arithmetic. Constructions that
may be non-integral return `Point<long double>`.

Core floating-point point, line, segment, and ray predicates use a
dimensionless scale-aware epsilon. Uniformly scaling a complete configuration
does not change their orientation, direction, containment, or intersection
classification. See the individual point, line, and ray pages for the exact
tolerance semantics.

## Centroid overloads

The bounded geometry types share the free function name `centroid`:

```cpp
template <Coordinate T>
Point<long double> centroid(const Point<T>& point);

template <Coordinate T>
Point<long double> centroid(const Segment<T>& segment);

template <Coordinate T>
Point<long double> centroid(
    const std::array<Point<T>, 3>& triangle
);

template <Coordinate T>
Point<long double> centroid(const Circle<T>& circle);

template <Coordinate T>
std::optional<Point<long double>> centroid(
    const std::vector<Point<T>>& polygon,
    long double eps = 1e-12L
);

template <Coordinate T>
std::optional<Point<long double>> centroid(
    const Polygon<T>& polygon,
    long double eps = 1e-12L
);

template <Coordinate T>
std::optional<Point<long double>> centroid(
    const ConvexPolygon<T>& polygon,
    long double eps = 1e-12L
);
```

Point, segment, triangle, and circle centroids take $O(1)$ time. Polygon
centroids take $O(N)$ and use uniform filled-area density. The vector overload
accepts any simple polygon, including concave and clockwise boundaries. It
returns `nullopt` for zero signed area; the convex query-object overload has
the same behavior for empty, point, or segment objects.

Infinite lines and rays are unbounded, so they intentionally have no centroid
overload.
