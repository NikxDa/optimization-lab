#include "optimized_ray_triangle_intersection.h"
#include "optimized_ray_triangle_intersection.cpp"

namespace geom {

// Explicit template instantiations for float and dimensions 2, 3
template class OptimizedRayTriangleIntersection<float, 2>;
template class OptimizedRayTriangleIntersection<float, 3>;

}
