#ifndef MOLLER_TRUMBORE_INTERSECTION_H
#define MOLLER_TRUMBORE_INTERSECTION_H

#include "geometry.h"

namespace geom {

/**
 * @brief Möller-Trumbore ray-triangle intersection algorithm
 *
 * This implementation uses the Möller-Trumbore algorithm which:
 * 1. Computes barycentric coordinates directly without computing the plane equation
 * 2. Uses cross products and dot products for efficient computation
 * 3. Includes early rejection tests to avoid unnecessary calculations
 * 4. Ensures u and v parameters match the vertex ordering of the original implementation
 */
template<typename T, size_t Dim>
class MollerTrumboreIntersection : public TriangleIntersectionPolicy<T, Dim> {
public:
    MollerTrumboreIntersection() = default;

    /**
     * @brief Möller-Trumbore intersection test for ray-triangle intersection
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
typedef MollerTrumboreIntersection<float, 2> MollerTrumboreIntersection2f;
typedef MollerTrumboreIntersection<float, 3> MollerTrumboreIntersection3f;

} // end namespace

#endif // MOLLER_TRUMBORE_INTERSECTION_H
