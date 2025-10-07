#ifndef OPTIMIZED_RAY_TRIANGLE_INTERSECTION_H
#define OPTIMIZED_RAY_TRIANGLE_INTERSECTION_H

#include "geometry.h"

namespace geom {

/**
 * @brief Optimized ray-triangle intersection algorithm
 *
 * This implementation optimizes the standard Möller-Trumbore algorithm by:
 * 1. Early termination when t >= min_t (current best intersection)
 * 2. Delaying u-v parameter calculation until all rejection tests pass
 * 3. Reducing sqrt calls from 3 to 2 by using square_of_length where possible
 */
template<typename T, size_t Dim>
class OptimizedRayTriangleIntersection : public TriangleIntersectionPolicy<T, Dim> {
public:
    OptimizedRayTriangleIntersection() = default;

    /**
     * @brief Optimized intersection test for ray-triangle intersection
     *
     * @param triangle The triangle to test
     * @param ray The ray to test
     * @param min_t The current minimum t value (for early termination)
     * @return Intersection result with all details if intersection occurs
     */
    virtual Intersection<T, Dim> intersect(
        const Triangle<T, Dim>* triangle,
        const Ray<T, Dim>& ray,
        T min_t = std::numeric_limits<T>::max()
    ) const override;
};

// Typedefs for common types
typedef OptimizedRayTriangleIntersection<float, 2> OptimizedRayTriangleIntersection2f;
typedef OptimizedRayTriangleIntersection<float, 3> OptimizedRayTriangleIntersection3f;

} // end namespace

#endif // OPTIMIZED_RAY_TRIANGLE_INTERSECTION_H
